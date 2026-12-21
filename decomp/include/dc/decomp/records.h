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
#include <type_traits>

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

    // A member of an object of a view's type (T: its name in dc::decomp) at any guest address (a method's this, a
    // pointer the code holds): the member's own bytes, through Ptr as a byte/half/word/dword access there is, typed as
    // the member (tools/memview.py).
#define DC_FIELD(T, f, ram, addr)                                                                                      \
    (*::dc::decomp::Ptr<std::remove_reference_t<decltype(::dc::decomp::T::f)>>{                                          \
        (ram), static_cast<uint32_t>((addr) + offsetof(::dc::decomp::T, f))})
    // The same member reached at its own address as the original forms it (a register pointing inside the object plus an
    // offset: tools/memflow.py): the address unchanged, the member named and typed.
#define DC_MEMBER(T, f, ram, addr) \
    (*::dc::decomp::Ptr<std::remove_reference_t<decltype(::dc::decomp::T::f)>>{(ram), static_cast<uint32_t>(addr)})
    // An element of an array member, at an index the text doesn't show (the address a register holds: the array's
    // start plus an index times the element's size, tools/memflow.py), the address unchanged.
#define DC_ELEMENT(T, f, ram, addr) \
    (*::dc::decomp::Ptr<std::remove_extent_t<decltype(::dc::decomp::T::f)>>{(ram), static_cast<uint32_t>(addr)})

    // <views>
    // <view FVector>
    // The program's 16-byte float vectors (sceVu0FVECTOR: x, y, z, w) at fixed addresses: a typed view.
    struct FVector
    {
        uint32_t x; // + 0x00: x (float bits)
        uint32_t y; // + 0x04: y (float bits)
        uint32_t z; // + 0x08: z (float bits)
        uint32_t w; // + 0x0C: w (float bits)
    };
    static_assert(sizeof(FVector) == 0x10);
    static_assert(offsetof(FVector, x) == 0x0);
    static_assert(offsetof(FVector, y) == 0x4);
    static_assert(offsetof(FVector, z) == 0x8);
    static_assert(offsetof(FVector, w) == 0xC);
    // FVector by its fields, each looked up on its own: an object across a native region's end (above).
    struct FVectorFields
    {
        uint32_t &x;
        uint32_t &y;
        uint32_t &z;
        uint32_t &w;
    };
    // the town editor's cursor place
    constexpr uint32_t kNowCursorPos = 0x1D35C40;
    inline FVector &nowCursorPos(uint8_t *ram) { return *Ptr<FVector>{ram, kNowCursorPos}; }
    // the town editor's parts cursor place
    constexpr uint32_t kNowPartsCursorPos = 0x1D359C0;
    inline FVector &nowPartsCursorPos(uint8_t *ram) { return *Ptr<FVector>{ram, kNowPartsCursorPos}; }
    // the opening's default ambient colour (MGSetAmbient's)
    constexpr uint32_t kAmbientLight = 0x251C00;
    inline FVector &ambientLight(uint8_t *ram) { return *Ptr<FVector>{ram, kAmbientLight}; }
    // the player's knock-back vector
    constexpr uint32_t kBlowVelo = 0x1DC2570; // in the dungeon overlay
    inline FVector &blowVelo(uint8_t *ram) { return *Ptr<FVector>{ram, kBlowVelo}; }
    // the fishing hook's place
    constexpr uint32_t kFishhook = 0x1D56440;
    inline FVector &fishhook(uint8_t *ram) { return *Ptr<FVector>{ram, kFishhook}; }
    // the town editor character's held place
    constexpr uint32_t kFixCharaPos = 0x1D35950;
    inline FVector &fixCharaPos(uint8_t *ram) { return *Ptr<FVector>{ram, kFixCharaPos}; }
    // the town editor character's held rotation
    constexpr uint32_t kFixCharaRot = 0x1D35960;
    inline FVector &fixCharaRot(uint8_t *ram) { return *Ptr<FVector>{ram, kFixCharaRot}; }
    // the lock-on marker's place
    constexpr uint32_t kIventPos = 0x1EB6410; // in the dungeon overlay
    inline FVector &iventPos(uint8_t *ram) { return *Ptr<FVector>{ram, kIventPos}; }
    // the dungeon floor's ambient light (set from TEIGI_AMBIENT by TEIGIMdsLoad)
    constexpr uint32_t kMainAmbientLight = 0x1DF8730; // in the dungeon overlay
    inline FVector &mainAmbientLight(uint8_t *ram) { return *Ptr<FVector>{ram, kMainAmbientLight}; }
    // the world map's marker's step per frame (mapmovev)
    constexpr uint32_t kMapMoveStep = 0x2936D0;
    inline FVector &mapMoveStep(uint8_t *ram) { return *Ptr<FVector>{ram, kMapMoveStep}; }
    // the world map's marker position (mapo)
    constexpr uint32_t kMapMovePos = 0x2936C0;
    inline FVector &mapMovePos(uint8_t *ram) { return *Ptr<FVector>{ram, kMapMovePos}; }
    // the unit vector (mgUnitVector)
    constexpr uint32_t kMgUnitVector = 0x1C7A6D0;
    inline FVector &mgUnitVector(uint8_t *ram) { return *Ptr<FVector>{ram, kMgUnitVector}; }
    // the unit vector with w 0 (mgUnitVector2)
    constexpr uint32_t kMgUnitVector2 = 0x1C7A6E0;
    inline FVector &mgUnitVector2(uint8_t *ram) { return *Ptr<FVector>{ram, kMgUnitVector2}; }
    // the zero vector (mgZeroVector)
    constexpr uint32_t kMgZeroVector = 0x1C7A6C0;
    inline FVector &mgZeroVector(uint8_t *ram) { return *Ptr<FVector>{ram, kMgZeroVector}; }
    // the zero vector with w 1 (mgZeroVector2)
    constexpr uint32_t kMgZeroVector2 = 0x1C7A6F0;
    inline FVector &mgZeroVector2(uint8_t *ram) { return *Ptr<FVector>{ram, kMgZeroVector2}; }
    // the player's position change after MoveCheck
    constexpr uint32_t kRefOff = 0x1F068A0; // in the dungeon overlay
    inline FVectorFields refOff(uint8_t *ram)
    {
        const uint32_t o = kRefOff;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // MoveChara's static camera reference vector
    constexpr uint32_t kMoveCharaReference = 0x1DC2760; // in the dungeon overlay
    inline FVector &moveCharaReference(uint8_t *ram) { return *Ptr<FVector>{ram, kMoveCharaReference}; }
    // EdMoveChara's static reference vector (its y a height the pad moves)
    constexpr uint32_t kEdMoveReference = 0x266E90;
    inline FVector &edMoveReference(uint8_t *ram) { return *Ptr<FVector>{ram, kEdMoveReference}; }
    // the fishing rod's tip
    constexpr uint32_t kRodTop = 0x1D56430;
    inline FVector &rodTop(uint8_t *ram) { return *Ptr<FVector>{ram, kRodTop}; }
    // the point Ruby's magic shot starts from
    constexpr uint32_t kRubyEffectPos = 0x1F068B0; // in the dungeon overlay
    inline FVectorFields rubyEffectPos(uint8_t *ram)
    {
        const uint32_t o = kRubyEffectPos;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // the dungeon floor's second ambient light (set from TEIGI_URA_AMBIENT by TEIGIMdsLoad)
    constexpr uint32_t kSubAmbientLight = 0x1DF87C0; // in the dungeon overlay
    inline FVector &subAmbientLight(uint8_t *ram) { return *Ptr<FVector>{ram, kSubAmbientLight}; }
    // the right stick's x and y turned by the camera's horizontal angle
    constexpr uint32_t kVelo2 = 0x1DC2560; // in the dungeon overlay
    inline FVector &velo2(uint8_t *ram) { return *Ptr<FVector>{ram, kVelo2}; }
    // the player's previous velocity
    constexpr uint32_t kVeloOld = 0x1F00140; // in the dungeon overlay
    inline FVector &veloOld(uint8_t *ram) { return *Ptr<FVector>{ram, kVeloOld}; }
    // the event coordinates' turn (SetWorldCoord; only its y is used)
    constexpr uint32_t kWorldCoordTurn = 0x1D3EEF0;
    inline FVector &worldCoordTurn(uint8_t *ram) { return *Ptr<FVector>{ram, kWorldCoordTurn}; }
    // the character's fixed rotation, the town walk's copy (fix_chara_rot in editin)
    constexpr uint32_t kEditInFixCharaRot = 0x1D4D5E0;
    inline FVector &editInFixCharaRot(uint8_t *ram) { return *Ptr<FVector>{ram, kEditInFixCharaRot}; }
    // </view FVector>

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
        uint8_t gap0BC[0x54];
        uint32_t lightDir00; // + 0x110: row 0, column 0 of MGSetPLight's direction matrix at + 0x110 (float bits; CVisualShadow::CreateVUdataShadowCLIP takes column 0 as its light)
        uint8_t gap114[0xC];
        uint32_t lightDir10; // + 0x120: row 1, column 0 of that matrix (float bits)
        uint8_t gap124[0xC];
        uint32_t lightDir20; // + 0x130: row 2, column 0 of that matrix (float bits)
        uint8_t gap134[0x1C];
        uint32_t light0ColorR; // + 0x150: the first parallel light's red (float bits; row 0 of MGSetPLight's colour matrix at + 0x150): DrawVu1 adds it, times gp - 0x7F84, to the ambient for a frame with its + 0xE1 set
        uint32_t light0ColorG; // + 0x154: the first parallel light's green (float bits)
        uint32_t light0ColorB; // + 0x158: the first parallel light's blue (float bits)
        uint8_t gap15C[0x34];
        uint32_t ambientR; // + 0x190: the ambient colour's red (float bits; MGSetAmbient's vector at + 0x190): DrawVu1 saves it around a frame, lightens it for frames with + 0xE1 and sets the frame's + 0xD0 colour for frames with + 0xC4
        uint32_t ambientG; // + 0x194: the ambient colour's green (float bits)
        uint32_t ambientB; // + 0x198: the ambient colour's blue (float bits)
        uint8_t gap19C[0x4];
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
        uint32_t drawFlags; // + 0x310: CFrameVu1::DrawVu1 sets it per frame: 1 its matrix is new (the first 8 frames, or the frame's visual changed, + 0xBA), 2 scissoring (+ 0x314), 4 the frame's byte + 0xBB; cleared at start-up
        uint32_t scissor; // + 0x314: CFrameVu1::DrawVu1 sets it per frame: 1 when the frame is scissored (its + 0xB8 above 0 or MGScisioringForce on, in its first 8 frames); cleared at start-up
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
        uint8_t gap33B[0x1];
        uint32_t frameAttrM; // + 0x33C: the drawn frame's M attribute (the CFrame's int16 at + 0x106, 1 for a name with the M letter): CFrameVu1::DrawVu1 sets it, CVisualVu1::DrawVu1 writes it into the VU1 packet's header
        uint32_t skyFlag; // + 0x340: 1 while the sky is drawn (EdDrawSky; the opening's OpD_DrawProcess in its mode 8), else 0
        uint8_t gap344[0xC];
    };
    static_assert(sizeof(MgRenderInfo) == 0x350);
    static_assert(offsetof(MgRenderInfo, projection) == 0x0);
    static_assert(offsetof(MgRenderInfo, viewMat02) == 0x98);
    static_assert(offsetof(MgRenderInfo, viewMat12) == 0xA8);
    static_assert(offsetof(MgRenderInfo, viewMat22) == 0xB8);
    static_assert(offsetof(MgRenderInfo, lightDir00) == 0x110);
    static_assert(offsetof(MgRenderInfo, lightDir10) == 0x120);
    static_assert(offsetof(MgRenderInfo, lightDir20) == 0x130);
    static_assert(offsetof(MgRenderInfo, light0ColorR) == 0x150);
    static_assert(offsetof(MgRenderInfo, light0ColorG) == 0x154);
    static_assert(offsetof(MgRenderInfo, light0ColorB) == 0x158);
    static_assert(offsetof(MgRenderInfo, ambientR) == 0x190);
    static_assert(offsetof(MgRenderInfo, ambientG) == 0x194);
    static_assert(offsetof(MgRenderInfo, ambientB) == 0x198);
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
    static_assert(offsetof(MgRenderInfo, drawFlags) == 0x310);
    static_assert(offsetof(MgRenderInfo, scissor) == 0x314);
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
    static_assert(offsetof(MgRenderInfo, frameAttrM) == 0x33C);
    static_assert(offsetof(MgRenderInfo, skyFlag) == 0x340);
    // MgRenderInfo by its fields, each looked up on its own: an object across a native region's end (above).
    struct MgRenderInfoFields
    {
        uint32_t &projection;
        uint32_t &viewMat02;
        uint32_t &viewMat12;
        uint32_t &viewMat22;
        uint32_t &light0ColorR;
        uint32_t &light0ColorG;
        uint32_t &light0ColorB;
        uint32_t &ambientR;
        uint32_t &ambientG;
        uint32_t &ambientB;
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
        uint32_t &drawFlags;
        uint32_t &scissor;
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
        uint32_t &frameAttrM;
        uint32_t &skyFlag;
    };
    constexpr uint32_t kMgRenderInfo = 0x1C75520;
    inline MgRenderInfoFields mgRenderInfo(uint8_t *ram)
    {
        const uint32_t o = kMgRenderInfo;
        if (uint8_t *p = viewWhole(ram, o, 0x350))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x98), *reinterpret_cast<uint32_t *>(p + 0xA8), *reinterpret_cast<uint32_t *>(p + 0xB8), *reinterpret_cast<uint32_t *>(p + 0x150), *reinterpret_cast<uint32_t *>(p + 0x154), *reinterpret_cast<uint32_t *>(p + 0x158), *reinterpret_cast<uint32_t *>(p + 0x190), *reinterpret_cast<uint32_t *>(p + 0x194), *reinterpret_cast<uint32_t *>(p + 0x198), *reinterpret_cast<uint32_t *>(p + 0x1A0), *reinterpret_cast<uint32_t *>(p + 0x1A4), *reinterpret_cast<uint32_t *>(p + 0x1A8), *reinterpret_cast<uint32_t *>(p + 0x1B0), *reinterpret_cast<uint32_t *>(p + 0x1B4), *reinterpret_cast<uint32_t *>(p + 0x1B8), *reinterpret_cast<uint32_t *>(p + 0x1C0), *reinterpret_cast<uint32_t *>(p + 0x1C4), *reinterpret_cast<uint32_t *>(p + 0x1C8), *reinterpret_cast<uint32_t *>(p + 0x1D0), *reinterpret_cast<uint32_t *>(p + 0x1D4), *reinterpret_cast<uint32_t *>(p + 0x1D8), *reinterpret_cast<uint32_t *>(p + 0x1E0), *reinterpret_cast<uint32_t *>(p + 0x1E4), *reinterpret_cast<uint32_t *>(p + 0x1E8), *reinterpret_cast<uint32_t *>(p + 0x1EC), *reinterpret_cast<uint32_t *>(p + 0x200), *reinterpret_cast<uint32_t *>(p + 0x204), *reinterpret_cast<uint32_t *>(p + 0x210), *reinterpret_cast<uint32_t *>(p + 0x214), *reinterpret_cast<uint32_t *>(p + 0x218), *reinterpret_cast<uint32_t *>(p + 0x21C), *reinterpret_cast<uint32_t *>(p + 0x220), *reinterpret_cast<uint32_t *>(p + 0x224), *reinterpret_cast<uint32_t *>(p + 0x228), *reinterpret_cast<uint32_t *>(p + 0x22C), *reinterpret_cast<uint32_t *>(p + 0x270), *reinterpret_cast<uint32_t *>(p + 0x284), *reinterpret_cast<uint32_t *>(p + 0x298), *reinterpret_cast<uint32_t *>(p + 0x2A0), *reinterpret_cast<uint32_t *>(p + 0x2A4), *reinterpret_cast<uint32_t *>(p + 0x2A8), *reinterpret_cast<uint32_t *>(p + 0x2AC), *reinterpret_cast<uint32_t *>(p + 0x310), *reinterpret_cast<uint32_t *>(p + 0x314), *reinterpret_cast<uint32_t *>(p + 0x318), *reinterpret_cast<uint32_t *>(p + 0x31C), *reinterpret_cast<uint32_t *>(p + 0x320), *reinterpret_cast<uint32_t *>(p + 0x324), *reinterpret_cast<uint32_t *>(p + 0x328), *reinterpret_cast<uint32_t *>(p + 0x32C), *reinterpret_cast<uint32_t *>(p + 0x330), *reinterpret_cast<uint32_t *>(p + 0x334), *reinterpret_cast<uint8_t *>(p + 0x338), *reinterpret_cast<uint8_t *>(p + 0x339), *reinterpret_cast<uint8_t *>(p + 0x33A), *reinterpret_cast<uint32_t *>(p + 0x33C), *reinterpret_cast<uint32_t *>(p + 0x340)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x98}, *Ptr<uint32_t>{ram, o + 0xA8}, *Ptr<uint32_t>{ram, o + 0xB8}, *Ptr<uint32_t>{ram, o + 0x150}, *Ptr<uint32_t>{ram, o + 0x154}, *Ptr<uint32_t>{ram, o + 0x158}, *Ptr<uint32_t>{ram, o + 0x190}, *Ptr<uint32_t>{ram, o + 0x194}, *Ptr<uint32_t>{ram, o + 0x198}, *Ptr<uint32_t>{ram, o + 0x1A0}, *Ptr<uint32_t>{ram, o + 0x1A4}, *Ptr<uint32_t>{ram, o + 0x1A8}, *Ptr<uint32_t>{ram, o + 0x1B0}, *Ptr<uint32_t>{ram, o + 0x1B4}, *Ptr<uint32_t>{ram, o + 0x1B8}, *Ptr<uint32_t>{ram, o + 0x1C0}, *Ptr<uint32_t>{ram, o + 0x1C4}, *Ptr<uint32_t>{ram, o + 0x1C8}, *Ptr<uint32_t>{ram, o + 0x1D0}, *Ptr<uint32_t>{ram, o + 0x1D4}, *Ptr<uint32_t>{ram, o + 0x1D8}, *Ptr<uint32_t>{ram, o + 0x1E0}, *Ptr<uint32_t>{ram, o + 0x1E4}, *Ptr<uint32_t>{ram, o + 0x1E8}, *Ptr<uint32_t>{ram, o + 0x1EC}, *Ptr<uint32_t>{ram, o + 0x200}, *Ptr<uint32_t>{ram, o + 0x204}, *Ptr<uint32_t>{ram, o + 0x210}, *Ptr<uint32_t>{ram, o + 0x214}, *Ptr<uint32_t>{ram, o + 0x218}, *Ptr<uint32_t>{ram, o + 0x21C}, *Ptr<uint32_t>{ram, o + 0x220}, *Ptr<uint32_t>{ram, o + 0x224}, *Ptr<uint32_t>{ram, o + 0x228}, *Ptr<uint32_t>{ram, o + 0x22C}, *Ptr<uint32_t>{ram, o + 0x270}, *Ptr<uint32_t>{ram, o + 0x284}, *Ptr<uint32_t>{ram, o + 0x298}, *Ptr<uint32_t>{ram, o + 0x2A0}, *Ptr<uint32_t>{ram, o + 0x2A4}, *Ptr<uint32_t>{ram, o + 0x2A8}, *Ptr<uint32_t>{ram, o + 0x2AC}, *Ptr<uint32_t>{ram, o + 0x310}, *Ptr<uint32_t>{ram, o + 0x314}, *Ptr<uint32_t>{ram, o + 0x318}, *Ptr<uint32_t>{ram, o + 0x31C}, *Ptr<uint32_t>{ram, o + 0x320}, *Ptr<uint32_t>{ram, o + 0x324}, *Ptr<uint32_t>{ram, o + 0x328}, *Ptr<uint32_t>{ram, o + 0x32C}, *Ptr<uint32_t>{ram, o + 0x330}, *Ptr<uint32_t>{ram, o + 0x334}, *Ptr<uint8_t>{ram, o + 0x338}, *Ptr<uint8_t>{ram, o + 0x339}, *Ptr<uint8_t>{ram, o + 0x33A}, *Ptr<uint32_t>{ram, o + 0x33C}, *Ptr<uint32_t>{ram, o + 0x340}};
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

    // <view IconPlace>
    // A menu icon's place (8 bytes: MenuIconPos's six, BtlMenuIconPos's eight).
    struct IconPlace
    {
        uint32_t x; // + 0x00: its x (float bits)
        uint32_t y; // + 0x04: its y (float bits)
    };
    static_assert(sizeof(IconPlace) == 0x8);
    static_assert(offsetof(IconPlace, x) == 0x0);
    static_assert(offsetof(IconPlace, y) == 0x4);
    // </view IconPlace>

    // <view ChangeMenu>
    // The dungeon's quick character change menu (ChangeMenu, 0x1DA8D30..0x1DA8D90 in .bss; src/charachange.cpp): a typed view.
    struct ChangeMenu
    {
        uint8_t cursor; // + 0x00: the cursor's character (0..count-1, wraps; also stored into the dungeon status)
        uint8_t cursorRow; // + 0x01: the cursor's row in the window (24 pixels per row)
        uint8_t charCount; // + 0x02: the number of characters to choose from (the ring's size)
        uint8_t step; // + 0x03: the menu's step (0..6): 1 after the cursor moved, 2 opening, 3 cancelled, 5 character chosen, 6 loading
        uint32_t stepTimer; // + 0x04: frames since the step began (float; the closing step ends at 21.0)
        IconPlace ringPos[6]; // + 0x08: the characters' places on the ring (cos and sin times the ring's radius; StartQuickChange, CharaChangeDraw)
        uint16_t ringSlot[6]; // + 0x38: each character's place on the ring (i - cursor, wrapped by charCount; CharaChangeKey turns them by one)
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
    static_assert(offsetof(ChangeMenu, ringPos) == 0x8);
    static_assert(offsetof(ChangeMenu, ringSlot) == 0x38);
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
        uint16_t categoryCounts[3]; // + 0x0E: the items in each category (the board's cursor stays below its category's; TrushItem's loops run to it)
        uint32_t equipWeapon; // + 0x14: pointer to the character's equipped weapon's data (status + 0x450C + chara x 0xAA8 + slot x 248)
        uint16_t step; // + 0x18: the main key's step (0..6; ItemMenuMainKey switches on it)
        uint8_t gap01A[0x2];
        uint32_t stepFrames; // + 0x1C: frames since the step began
        uint8_t gap020[0x4];
        uint32_t itemCategory; // + 0x24: the item category (the personal board's kind: 0 goods, 1 attachments, 2 weapons)
        uint32_t boardPage; // + 0x28: the personal board's page (1 or 2; 1 from InitPersonalBoardMode)
        uint32_t boardCursor; // + 0x2C: the cursor's index in the category's list
        uint32_t boardListY; // + 0x30: the personal board's list Y (a float: 127 - 40 x the scroll row)
        uint32_t boardBarY; // + 0x34: the list's scroll bar's Y (a float: 140 + 114 x the scroll row / the rows; InitItemMode)
        uint32_t boardScroll; // + 0x38: the list's first visible row
        uint16_t half3C; // + 0x3C: int16 set to 1 by ItemMenuMainKey when IsEnableTrushThrow allows the throw (with + 0x40 cleared)
        uint8_t gap03E[0x2];
        uint32_t word40; // + 0x40: cleared with + 0x3C set
        uint8_t gap044[0x1C];
        uint16_t heldItem; // + 0x60: the item being moved (int16; MenuDataSwap trades it with an ItemPack entry; items 1..80 are the common ones)
        uint8_t gap062[0x2];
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
    static_assert(offsetof(ItemMenuMode, categoryCounts) == 0xE);
    static_assert(offsetof(ItemMenuMode, equipWeapon) == 0x14);
    static_assert(offsetof(ItemMenuMode, step) == 0x18);
    static_assert(offsetof(ItemMenuMode, stepFrames) == 0x1C);
    static_assert(offsetof(ItemMenuMode, itemCategory) == 0x24);
    static_assert(offsetof(ItemMenuMode, boardPage) == 0x28);
    static_assert(offsetof(ItemMenuMode, boardCursor) == 0x2C);
    static_assert(offsetof(ItemMenuMode, boardListY) == 0x30);
    static_assert(offsetof(ItemMenuMode, boardBarY) == 0x34);
    static_assert(offsetof(ItemMenuMode, boardScroll) == 0x38);
    static_assert(offsetof(ItemMenuMode, half3C) == 0x3C);
    static_assert(offsetof(ItemMenuMode, word40) == 0x40);
    static_assert(offsetof(ItemMenuMode, heldItem) == 0x60);
    static_assert(offsetof(ItemMenuMode, haveWepNo) == 0x64);
    static_assert(offsetof(ItemMenuMode, attachMsgItem) == 0x15E);
    static_assert(offsetof(ItemMenuMode, word17C) == 0x17C);
    static_assert(offsetof(ItemMenuMode, nowEquipKind) == 0x184);
    static_assert(offsetof(ItemMenuMode, nowEquipNumber) == 0x186);
    constexpr uint32_t kItemMenuMode = 0x1D9EBF0;
    inline ItemMenuMode &itemMenuMode(uint8_t *ram) { return *Ptr<ItemMenuMode>{ram, kItemMenuMode}; }
    // </view ItemMenuMode>

    // <view BtObjHandle>
    // One of the dungeon script's object handles (12 bytes, 32 at 0x1D56800 in .bss, after BtEventInfo: GetObjHDL's
    // result, or 0 past 31; cleared at the event's start; _GET_NPC_OBJHDL points one at a floor NPC).
    struct BtObjHandle
    {
        uint32_t frame; // + 0x00: a frame (CFrame *) the script's SET_POS moves (CFrame::SetPosition) when kind is 0
        uint32_t npc; // + 0x04: a floor NPC (DngNpc *, 0 when its character has no root frame) moved through its virtual + 0x18 when kind is 1
        uint32_t kind; // + 0x08: 0 a frame, 1 an NPC (_GET_NPC_OBJHDL)
    };
    static_assert(sizeof(BtObjHandle) == 0xC);
    static_assert(offsetof(BtObjHandle, frame) == 0x0);
    static_assert(offsetof(BtObjHandle, npc) == 0x4);
    static_assert(offsetof(BtObjHandle, kind) == 0x8);
    constexpr uint32_t kBtObjHandles = 0x1D56800; // 32 of them
    // </view BtObjHandle>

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
        uint32_t npcCollisionOf[16]; // + 0x74: each villager's own collision switch (_NPC_COL with its number; -1 sets npcCollision; VillagerCollision; 0 from EdInitEventParamSimple)
        uint32_t npcDrawOf[16]; // + 0xB4: each villager's own draw switch (_NPC_DRAW; MainDraw, Draw_MainUnitShadow; _LOAD_CHARA sets it, _DELETE_CHARA clears it; 1 from EdInitEventParamSimple)
        uint32_t npcDrawShadowOf[16]; // + 0xF4: each villager's own shadow switch (_NPC_DRAW_SHADOW; Draw_MainUnitShadow; _LOAD_CHARA, _DELETE_CHARA; 1 from EdInitEventParamSimple)
        uint32_t npcFootSoundOf[16]; // + 0x134: each villager's own footstep switch (_SET_NPC_FOOT_SOUND; VillagerCollision; 1 from EdInitEventParamSimple)
        uint32_t npcStopOf[16]; // + 0x174: each villager's own stop switch (_NPC_STOP; EdEventNPCStep, motionDrive; 0 from EdInitEventParamSimple)
        uint32_t npcDrawBefore[16]; // + 0x1B4: each villager's _NPC_DRAW_BEFORE switch (0 from EdInitEventParamSimple)
        uint32_t charaBlockBase; // + 0x1F4: the first texture block for the characters the script loads (0x36)
        uint32_t villagerCount; // + 0x1F8: the number of villagers (10)
        uint32_t villagerInfo; // + 0x1FC: the table of the town's villager records (GetVillagerInfo)
        uint32_t mesWin[8]; // + 0x200: the message windows (ClsMes *): 0 and 1 the town's (EditInit), 1 also the script's message buffer owner, 1 and 2 the dungeon's (btsystemscript), 4 EditInit's fifth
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
        uint32_t itemFrames[1]; // + 0x25C: the event's item frames (CFrame *; a table of one: EdInitEventParamSimple clears it in a loop to 0, _LOAD_ITEM sets it from LoadMDSFile; GetItemFrame)
        uint32_t talkNpc; // + 0x260: the index of the villager being talked to
        uint32_t talkMes[16]; // + 0x264: the talk's message numbers (-1 ends the list; _SET_TALK_MES fills them, EdTalkModeInit and EdTalkMode read them)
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
        uint32_t iArg1; // + 0x404: the event's second integer argument (GET_I_ARG 1; EdInitHashigo: the event point's + 0x1C)
        uint32_t iArg2; // + 0x408: the event's third integer argument (GET_I_ARG 2; EdInitHashigo: the event point's + 0x20)
        uint8_t gap40C[0x14];
        uint32_t fArg; // + 0x420: the event's float arguments, the first (GET_F_ARG; EdInitHashigo stores an int there: the event point's + 0x6C made an int)
        uint8_t gap424[0x1C];
        uint32_t fadeoutEvent; // + 0x440: the event to run after the fade out (FADEOUT_TO_EVENT, -1 none)
        uint32_t nextEvent; // + 0x444: the next event the script asked for (NEXT_EVENT, -1 none)
        uint32_t result; // + 0x448: the event's result (8 a map jump)
        uint32_t exitCode; // + 0x44C: the exit code the script set (EXIT_CODE)
    };
    static_assert(sizeof(EdEventInfo) == 0x450);
    static_assert(offsetof(EdEventInfo, npcCollisionOf) == 0x74);
    static_assert(offsetof(EdEventInfo, mesWin) == 0x200);
    static_assert(offsetof(EdEventInfo, npcDrawOf) == 0xB4);
    static_assert(offsetof(EdEventInfo, npcDrawShadowOf) == 0xF4);
    static_assert(offsetof(EdEventInfo, npcFootSoundOf) == 0x134);
    static_assert(offsetof(EdEventInfo, npcStopOf) == 0x174);
    static_assert(offsetof(EdEventInfo, npcDrawBefore) == 0x1B4);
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
    static_assert(offsetof(EdEventInfo, itemFrames) == 0x25C);
    static_assert(offsetof(EdEventInfo, talkNpc) == 0x260);
    static_assert(offsetof(EdEventInfo, talkMes) == 0x264);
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
    static_assert(offsetof(EdEventInfo, iArg1) == 0x404);
    static_assert(offsetof(EdEventInfo, iArg2) == 0x408);
    static_assert(offsetof(EdEventInfo, fArg) == 0x420);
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
    constexpr uint32_t kDngMessMan = 0x1EA7690; // in the dungeon overlay
    inline DngMessMan &dngMessMan(uint8_t *ram) { return *Ptr<DngMessMan>{ram, kDngMessMan}; }
    // </view DngMessMan>

    // <view MidiState>
    // The sound library's MIDI state (midi_state, 0x1CE8240..0x1CE8640 in .bss; src/csound.cpp, motion.cpp): eight sound banks of 0x80 bytes and the channels' fades: a typed view.
    struct MidiState
    {
        uint32_t bankAData; // + 0x00: IOP heap address of bank A's loaded data (freed when it is reloaded)
        uint32_t bankAOffset; // + 0x04: bank A's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint32_t bankAIop[10]; // + 0x8: bank A's entries' IOP addresses (LoadSeq_* writes them, LoadHdBd_* frees them)
        uint32_t bankAEe[10]; // + 0x30: bank A's entries' EE data (LoadSoundFileFromPack; SQ_Play reads their + 0xC)
        uint32_t bankACount; // + 0x58: number of entries loaded in bank A (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint32_t fadeCh0On; // + 0x5C: channel 0x0's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeCh0Target; // + 0x60: channel 0x0's fade target volume (int)
        uint32_t fadeCh0Volume; // + 0x64: channel 0x0's current fade volume (float, from ezMidi at the start)
        uint32_t fadeCh0Step; // + 0x68: channel 0x0's volume step per frame (float)
        uint8_t gap06C[0x14];
        uint32_t bankCData; // + 0x80: IOP heap address of bank C's loaded data (freed when it is reloaded)
        uint32_t bankCOffset; // + 0x84: bank C's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint32_t bankCIop[10]; // + 0x88: bank C's entries' IOP addresses (LoadSeq_* writes them, LoadHdBd_* frees them)
        uint32_t bankCEe[10]; // + 0xB0: bank C's entries' EE data (LoadSoundFileFromPack; SQ_Play reads their + 0xC)
        uint32_t bankCCount; // + 0xD8: number of entries loaded in bank C (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint8_t gap0DC[0x10];
        uint32_t fadeChFOn; // + 0xEC: channel 0xF's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeChFTarget; // + 0xF0: channel 0xF's fade target volume (int)
        uint32_t fadeChFVolume; // + 0xF4: channel 0xF's current fade volume (float, from ezMidi at the start)
        uint32_t fadeChFStep; // + 0xF8: channel 0xF's volume step per frame (float)
        uint8_t gap0FC[0x4];
        uint32_t bankEData; // + 0x100: IOP heap address of bank E's loaded data (freed when it is reloaded)
        uint32_t bankEOffset; // + 0x104: bank E's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint32_t bankEIop[10]; // + 0x108: bank E's entries' IOP addresses (LoadSeq_* writes them, LoadHdBd_* frees them)
        uint32_t bankEEe[10]; // + 0x130: bank E's entries' EE data (LoadSoundFileFromPack; SQ_Play reads their + 0xC)
        uint32_t bankECount; // + 0x158: number of entries loaded in bank E (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint32_t fadeCh1On; // + 0x15C: channel 0x1's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeCh1Target; // + 0x160: channel 0x1's fade target volume (int)
        uint32_t fadeCh1Volume; // + 0x164: channel 0x1's current fade volume (float, from ezMidi at the start)
        uint32_t fadeCh1Step; // + 0x168: channel 0x1's volume step per frame (float)
        uint8_t gap16C[0x14];
        uint32_t bankGData; // + 0x180: IOP heap address of bank G's loaded data (freed when it is reloaded)
        uint32_t bankGOffset; // + 0x184: bank G's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint32_t bankGIop[10]; // + 0x188: bank G's entries' IOP addresses (LoadSeq_* writes them, LoadHdBd_* frees them)
        uint32_t bankGEe[10]; // + 0x1B0: bank G's entries' EE data (LoadSoundFileFromPack; SQ_Play reads their + 0xC)
        uint32_t bankGCount; // + 0x1D8: number of entries loaded in bank G (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint8_t gap1DC[0x10];
        uint32_t fadeChAOn; // + 0x1EC: channel 0xA's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeChATarget; // + 0x1F0: channel 0xA's fade target volume (int)
        uint32_t fadeChAVolume; // + 0x1F4: channel 0xA's current fade volume (float, from ezMidi at the start)
        uint32_t fadeChAStep; // + 0x1F8: channel 0xA's volume step per frame (float)
        uint8_t gap1FC[0x4];
        uint32_t bankIData; // + 0x200: IOP heap address of bank I's loaded data (freed when it is reloaded)
        uint32_t bankIOffset; // + 0x204: bank I's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint32_t bankIIop[10]; // + 0x208: bank I's entries' IOP addresses (LoadSeq_* writes them, LoadHdBd_* frees them)
        uint32_t bankIEe[10]; // + 0x230: bank I's entries' EE data (LoadSoundFileFromPack; SQ_Play reads their + 0xC)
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
        uint32_t bankMIop[10]; // + 0x288: bank M's entries' IOP addresses (LoadSeq_* writes them, LoadHdBd_* frees them)
        uint32_t bankMEe[10]; // + 0x2B0: bank M's entries' EE data (LoadSoundFileFromPack; SQ_Play reads their + 0xC)
        uint32_t bankMCount; // + 0x2D8: number of entries loaded in bank M (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint8_t gap2DC[0x10];
        uint32_t fadeChDOn; // + 0x2EC: channel 0xD's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeChDTarget; // + 0x2F0: channel 0xD's fade target volume (int)
        uint32_t fadeChDVolume; // + 0x2F4: channel 0xD's current fade volume (float, from ezMidi at the start)
        uint32_t fadeChDStep; // + 0x2F8: channel 0xD's volume step per frame (float)
        uint8_t gap2FC[0x4];
        uint32_t bankQData; // + 0x300: IOP heap address of bank Q's loaded data (freed when it is reloaded)
        uint32_t bankQOffset; // + 0x304: bank Q's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint32_t bankQIop[10]; // + 0x308: bank Q's entries' IOP addresses (LoadSeq_* writes them, LoadHdBd_* frees them)
        uint32_t bankQEe[10]; // + 0x330: bank Q's entries' EE data (LoadSoundFileFromPack; SQ_Play reads their + 0xC)
        uint32_t bankQCount; // + 0x358: number of entries loaded in bank Q (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint8_t gap35C[0x10];
        uint32_t fadeChCOn; // + 0x36C: channel 0xC's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeChCTarget; // + 0x370: channel 0xC's fade target volume (int)
        uint32_t fadeChCVolume; // + 0x374: channel 0xC's current fade volume (float, from ezMidi at the start)
        uint32_t fadeChCStep; // + 0x378: channel 0xC's volume step per frame (float)
        uint8_t gap37C[0x4];
        uint32_t bankSData; // + 0x380: IOP heap address of bank S's loaded data (freed when it is reloaded)
        uint32_t bankSOffset; // + 0x384: bank S's offset value passed to TransHdBd (derived from the neighbouring bank's and the loaded size + 0x10)
        uint32_t bankSIop[10]; // + 0x388: bank S's entries' IOP addresses (LoadSeq_* writes them, LoadHdBd_* frees them)
        uint32_t bankSEe[10]; // + 0x3B0: bank S's entries' EE data (LoadSoundFileFromPack; SQ_Play reads their + 0xC)
        uint32_t bankSCount; // + 0x3D8: number of entries loaded in bank S (its lists at +8 and +0x30; bounds SQ_Play's index)
        uint8_t gap3DC[0x10];
        uint32_t fadeChBOn; // + 0x3EC: channel 0xB's fade flag (set by Fade, cleared when the target is reached)
        uint32_t fadeChBTarget; // + 0x3F0: channel 0xB's fade target volume (int)
        uint32_t fadeChBVolume; // + 0x3F4: channel 0xB's current fade volume (float, from ezMidi at the start)
        uint32_t fadeChBStep; // + 0x3F8: channel 0xB's volume step per frame (float)
        uint8_t gap3FC[0x4];
    };
    static_assert(offsetof(MidiState, bankAIop) == 0x8);
    static_assert(offsetof(MidiState, bankCIop) == 0x88);
    static_assert(offsetof(MidiState, bankEIop) == 0x108);
    static_assert(offsetof(MidiState, bankGIop) == 0x188);
    static_assert(offsetof(MidiState, bankIIop) == 0x208);
    static_assert(offsetof(MidiState, bankMIop) == 0x288);
    static_assert(offsetof(MidiState, bankQIop) == 0x308);
    static_assert(offsetof(MidiState, bankSIop) == 0x388);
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

    // An entry of a message window's size table (8 bytes; ClsMes's 700 from + 0xC4: InitMesWinTbl clears them,
    // SetMesWinTbl adds one, State reads them back): a typed view.
    struct MesWinEntry
    {
        uint16_t code; // + 0x00: the entry's code (SetMesWinTbl's first int, + 0x1000 when its second is 1; State takes one under 4096 as a glyph)
        uint16_t offsetX; // + 0x2: SetMesWinTbl's first short: DrawMesWin adds it to the window's x for the glyph (int16)
        uint16_t offsetY; // + 0x4: SetMesWinTbl's second short: DrawMesWin divides it by the line height for the line whose place (MesLinePos) it takes (int16)
        uint8_t colour; // + 0x06: the text's colour then (clutDefault's low byte, from SetMesWinTbl)
        uint8_t wait; // + 0x07: frames to wait after it (SetMesWinTbl's -512..-257 codes add to the last entry's; State copies it to waitFrames)
    };
    static_assert(sizeof(MesWinEntry) == 0x8);
    static_assert(offsetof(MesWinEntry, offsetY) == 0x4);
    static_assert(offsetof(MesWinEntry, offsetX) == 0x2);
    static_assert(offsetof(MesWinEntry, code) == 0x0);
    static_assert(offsetof(MesWinEntry, colour) == 0x6);
    static_assert(offsetof(MesWinEntry, wait) == 0x7);
    // A message window line's place override (8 bytes; ClsMes's 10 from + 0x1750): a typed view.
    struct MesLinePos
    {
        uint32_t x; // + 0x00: the line's x override (-1 none)
        uint32_t y; // + 0x04: the line's y override (-1 none; DrawMesWin uses the pair only when both are 0 or more)
    };
    static_assert(sizeof(MesLinePos) == 0x8);
    static_assert(offsetof(MesLinePos, x) == 0x0);
    static_assert(offsetof(MesLinePos, y) == 0x4);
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
        uint32_t balloonShape; // + 0x38: the balloon outline's style (0 by MakeMesWin, which builds its random outline by it; a message's style code sets it; MakeFukidashi_sub draws by it)
        uint32_t centerX; // + 0x3C: the balloon frame's centre x (frameX + frameWidth / 2; AutoSet)
        uint32_t centerY; // + 0x40: the balloon frame's centre y (frameY + frameHeight / 2; AutoSet)
        uint32_t frameX; // + 0x44: the balloon frame's left x (screen px; AbsFukidashiIn keeps it between 16 and 624 - width; the text's x at +0x00 is this plus 5 x cellW)
        uint32_t frameY; // + 0x48: the balloon frame's top y (screen px; the text's y at +0x04 is this plus 1.5 x cellH)
        uint32_t frameWidth; // + 0x4C: the balloon frame's width in px (cellW x maxCols by the constructor)
        uint32_t frameHeight; // + 0x50: the balloon frame's height in px (cellH x maxRows by the constructor)
        uint32_t anchorMode; // + 0x54: the screen-anchor mode for GetPos_AbsPosSet (0 none, 1..9 positions the window on the screen)
        uint32_t tailOn; // + 0x58: flag: the balloon's tail follows its target (Step computes the tail's corners)
        uint32_t tailTargetX; // + 0x5C: x of the point the balloon's tail points at (screen px; AutoSet sets it when tailOn; 320 by the constructor)
        uint32_t tailTargetY; // + 0x60: y of the point the tail points at (screen px; 200 by the constructor)
        uint32_t tailBaseX; // + 0x64: the tail's base x on the frame (AutoSet keeps it between a quarter and three quarters of the width; 300 by the constructor)
        uint32_t tailBaseY; // + 0x68: the tail's base y on the frame (200 by the constructor)
        uint32_t tailHalfWidth; // + 0x6C: half the tail's base width in px (8 by the constructor; Step turns the base corners by the tail's angle)
        uint32_t tailLength; // + 0x70: the tail's length in px toward its target (64 by the constructor; Step)
        uint32_t tailCorner0X; // + 0x74: the tail's first base corner's x (Step; MakeFukidashi_sub draws the tail from three points at +0x74, +0x7C, +0x84)
        uint32_t tailCorner0Y; // + 0x78: the tail's first base corner's y (Step)
        uint32_t tailCorner1X; // + 0x7C: the tail's second base corner's x (Step)
        uint32_t tailCorner1Y; // + 0x80: the tail's second base corner's y (Step)
        uint32_t tailTipX; // + 0x84: the tail's tip x: the base plus tailLength toward the target (Step)
        uint32_t tailTipY; // + 0x88: the tail's tip y (Step)
        uint32_t fadeStep; // + 0x8C: the fade's step per frame (float bits)
        uint32_t fade; // + 0x90: the window's fade level 0..1 (float bits; 1 fully shown)
        uint32_t fadeIn; // + 0x94: fade direction: 1 fading in, 0 fading out
        uint32_t fitToText; // + 0x98: flag: the window is sized from its text (minimum at +0x9C/+0xA0) and placed by the anchor mode
        uint32_t minWidth; // + 0x9C: the window's least width in px when sized from its text (fitToText; DrawMesWin; 0 by the constructor)
        uint32_t minHeight; // + 0xA0: the window's least height in px when sized from its text (DrawMesWin; 0 by the constructor)
        uint32_t textSpeed; // + 0xA4: the text's current speed in characters per frame (float bits; 0 shows all at once)
        uint32_t textSpeedNormal; // + 0xA8: the text's normal speed in characters per frame (float bits; 0.5 by constructor)
        uint32_t pageEnd; // + 0xAC: flag: the page's end was reached and the window waits for a key
        uint32_t autoPage; // + 0xB0: flag: the page turns by itself once pageFrames reaches pageAutoFrames (GoNextPage; Preset sets it for one kind)
        uint32_t shownChars; // + 0xB4: the characters shown so far (float bits; the typewriter's position)
        uint32_t entriesDone; // + 0xB8: the text-table entries processed so far (the typewriter's line index)
        uint32_t pageStart; // + 0xBC: the text-table entry the current page starts at
        uint32_t pageLast; // + 0xC0: the text-table entry the current page ended at
        MesWinEntry winTbl[700]; // + 0xC4: the window size table (winTblCount entries used)
        uint32_t winTblCount; // + 0x16A4: the window size table's entry count (8-byte entries at +0xC4; InitMesWinTbl clears it, SetMesWinTbl adds to it)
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
        uint32_t word16D0; // + 0x16D0: used by Preset, SetMesFukidashi, __ct (each sets 0 or 1; nothing in src/ reads it)
        uint32_t alpha; // + 0x16D4: the window's alpha (128 by constructor)
        uint32_t glyphWidthMode; // + 0x16D8: special-glyph width mode (1 or 2; others use the narrow rule when cellW < 11)
        uint32_t shiftPunct; // + 0x16DC: flag: two punctuation glyphs are drawn 3 px to the left
        uint32_t textVars[10]; // + 0x16E0: the text variables, printed by codes 0xFE, 0xFD, 0xFC, 0xFB, 0xF2, 0xF1, 0xF0, 0xEF, 0xEE, 0xED (-1 none; the constructor and EdMenuLoop set all 10 to -1)
        uint32_t numbers[8]; // + 0x1708: the message's number arguments (printed by the number codes; EdMenuLoop clears all 8)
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
        MesLinePos lines[10]; // + 0x1750: the lines' place overrides (the constructor and EdMenuLoop set all 10 pairs to -1)
        uint32_t textBuf; // + 0x17A0: pointer to the message data (set by SetBuff)
        uint32_t systemText; // + 0x17A4: the system text's buffer (int16 *; SetBuff_system sets it; 0 none: the _system functions return -1)
        uint32_t messageData; // + 0x17A8: the message data's address (its int16 at + 2 read too; LoadMessage sets it)
        uint32_t systemTextData; // + 0x17AC: the system text's data: the buffer plus the int16 at its +2 (SetBuff_system)
        uint32_t glyphBuf; // + 0x17B0: pointer to the window's 256-byte glyph work buffer (cleared by MyTextureMake_InitAll)
        uint32_t blinkClut; // + 0x17B4: a palette buffer DrawMesWin loads with SetClut, its colour at +0x190 switched every 28 frames of pageFrames (0 none)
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
    static_assert(offsetof(ClsMes, balloonShape) == 0x38);
    static_assert(offsetof(ClsMes, centerX) == 0x3C);
    static_assert(offsetof(ClsMes, centerY) == 0x40);
    static_assert(offsetof(ClsMes, frameX) == 0x44);
    static_assert(offsetof(ClsMes, frameY) == 0x48);
    static_assert(offsetof(ClsMes, frameWidth) == 0x4C);
    static_assert(offsetof(ClsMes, frameHeight) == 0x50);
    static_assert(offsetof(ClsMes, anchorMode) == 0x54);
    static_assert(offsetof(ClsMes, tailOn) == 0x58);
    static_assert(offsetof(ClsMes, tailTargetX) == 0x5C);
    static_assert(offsetof(ClsMes, tailTargetY) == 0x60);
    static_assert(offsetof(ClsMes, tailBaseX) == 0x64);
    static_assert(offsetof(ClsMes, tailBaseY) == 0x68);
    static_assert(offsetof(ClsMes, tailHalfWidth) == 0x6C);
    static_assert(offsetof(ClsMes, tailLength) == 0x70);
    static_assert(offsetof(ClsMes, tailCorner0X) == 0x74);
    static_assert(offsetof(ClsMes, tailCorner0Y) == 0x78);
    static_assert(offsetof(ClsMes, tailCorner1X) == 0x7C);
    static_assert(offsetof(ClsMes, tailCorner1Y) == 0x80);
    static_assert(offsetof(ClsMes, tailTipX) == 0x84);
    static_assert(offsetof(ClsMes, tailTipY) == 0x88);
    static_assert(offsetof(ClsMes, fadeStep) == 0x8C);
    static_assert(offsetof(ClsMes, fade) == 0x90);
    static_assert(offsetof(ClsMes, fadeIn) == 0x94);
    static_assert(offsetof(ClsMes, fitToText) == 0x98);
    static_assert(offsetof(ClsMes, minWidth) == 0x9C);
    static_assert(offsetof(ClsMes, minHeight) == 0xA0);
    static_assert(offsetof(ClsMes, textSpeed) == 0xA4);
    static_assert(offsetof(ClsMes, textSpeedNormal) == 0xA8);
    static_assert(offsetof(ClsMes, pageEnd) == 0xAC);
    static_assert(offsetof(ClsMes, autoPage) == 0xB0);
    static_assert(offsetof(ClsMes, shownChars) == 0xB4);
    static_assert(offsetof(ClsMes, entriesDone) == 0xB8);
    static_assert(offsetof(ClsMes, pageStart) == 0xBC);
    static_assert(offsetof(ClsMes, pageLast) == 0xC0);
    static_assert(offsetof(ClsMes, winTbl) == 0xC4);
    static_assert(offsetof(ClsMes, winTblCount) == 0x16A4);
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
    static_assert(offsetof(ClsMes, word16D0) == 0x16D0);
    static_assert(offsetof(ClsMes, alpha) == 0x16D4);
    static_assert(offsetof(ClsMes, glyphWidthMode) == 0x16D8);
    static_assert(offsetof(ClsMes, shiftPunct) == 0x16DC);
    static_assert(offsetof(ClsMes, textVars) == 0x16E0);
    static_assert(offsetof(ClsMes, numbers) == 0x1708);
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
    static_assert(offsetof(ClsMes, lines) == 0x1750);
    static_assert(offsetof(ClsMes, textBuf) == 0x17A0);
    static_assert(offsetof(ClsMes, systemText) == 0x17A4);
    static_assert(offsetof(ClsMes, messageData) == 0x17A8);
    static_assert(offsetof(ClsMes, systemTextData) == 0x17AC);
    static_assert(offsetof(ClsMes, glyphBuf) == 0x17B0);
    static_assert(offsetof(ClsMes, blinkClut) == 0x17B4);
    // the system message window (item-get and other notices)
    constexpr uint32_t kSystemMessage = 0x1CFB630;
    inline ClsMes &systemMessage(uint8_t *ram) { return *Ptr<ClsMes>{ram, kSystemMessage}; }
    // a message window the town's EditInit builds (the name-entry window)
    constexpr uint32_t kNameMes = 0x1D3A090;
    inline ClsMes &nameMes(uint8_t *ram) { return *Ptr<ClsMes>{ram, kNameMes}; }
    // the dungeon's standby message window
    constexpr uint32_t kDngMesStb = 0x1EB93A0; // in the dungeon overlay
    inline ClsMes &dngMesStb(uint8_t *ram) { return *Ptr<ClsMes>{ram, kDngMesStb}; }
    // the dungeon's second message window
    constexpr uint32_t kDngMes2 = 0x1EB7BE0; // in the dungeon overlay
    inline ClsMes &dngMes2(uint8_t *ram) { return *Ptr<ClsMes>{ram, kDngMes2}; }
    // the dungeon's first message window
    constexpr uint32_t kDngMes1 = 0x1EB6420; // in the dungeon overlay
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
    constexpr uint32_t kBtEventMes1 = 0x1EBC320; // in the dungeon overlay
    inline ClsMes &btEventMes1(uint8_t *ram) { return *Ptr<ClsMes>{ram, kBtEventMes1}; }
    // the battle event script's first message window
    constexpr uint32_t kBtEventMes0 = 0x1EBAB60; // in the dungeon overlay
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
    // the opening's subtitle message window
    constexpr uint32_t kOpMes1 = 0x1E0CDF0; // in the title overlay
    inline ClsMes &opMes1(uint8_t *ram) { return *Ptr<ClsMes>{ram, kOpMes1}; }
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
        uint16_t half1A8; // + 0x1A8: cleared when the menu's background file starts loading (LoadFileBG in InitMenuAtora1)
        uint8_t gap1AA[0x2];
    };
    static_assert(offsetof(MenuAtoraSel, half1A8) == 0x1A8);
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
        uint8_t maxAtla[0x64]; // + 0x11: each floor's Atla (CDngStatusData::GetMaxAtraNum, by InitDunEnterMenu; the board draws the ones left to find)
        uint8_t atla[0x64]; // + 0x75: each floor's Atla found (CDngStatusData::GetAtraNum)
        uint8_t gap0D9[0x1];
        uint16_t kills[0x64]; // + 0xDA: each floor's kills (CDngStatusData::ChkKills, at most 999)
        uint8_t gap1A2[0x2];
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
    static_assert(offsetof(DEnterMenu, maxAtla) == 0x11);
    static_assert(offsetof(DEnterMenu, atla) == 0x75);
    static_assert(offsetof(DEnterMenu, kills) == 0xDA);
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

    // <view EdEventParam>
    // The town event an event point started: its kind, its map object, three vectors (+ 0x10, + 0x20, + 0x30) and the point (EdGetEvent, EdSearchEvent fill it).
    struct EdEventParam
    {
        uint32_t kind; // + 0x00: the event's kind (the event point's + 0x10; EdInitHashigo swaps its two vectors for 4)
        uint32_t partsObject; // + 0x04: the event point's map object (its + 0xC; CEditGround::GetPartsObject's index, negative none)
        uint8_t gap008[0x48];
        uint32_t point; // + 0x50: the ED_EVENT_POINT found (0x90 bytes each; EdInitHashigo reads its + 0x1C, + 0x20, + 0x6C, EdInitGotoInterior its + 0x24)
    };
    static_assert(sizeof(EdEventParam) == 0x54);
    static_assert(offsetof(EdEventParam, kind) == 0x0);
    static_assert(offsetof(EdEventParam, partsObject) == 0x4);
    static_assert(offsetof(EdEventParam, point) == 0x50);
    // </view EdEventParam>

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
        uint8_t gap02C[0x4];
        EdEventParam eventParam; // + 0x30: the event EdGetEvent found (MoveChara: its point's name compared, its kind 1 a door, its point's + 0x24 positive an interior through EdInitGotoInterior, else GotoInterior)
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
    static_assert(offsetof(EdMoveCharaInfo, eventParam) == 0x30);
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

    // <view CDataAlloc6000>
    // The fixed data allocator CDataAlloc<1,6000> (6000 blocks of 16 bytes, then the count handed out: Alloc gives
    // this + used * 16 and stops at printf when a request passes 6000; Align64 rounds the count; the constructor clears
    // it; src/misc.cpp).
    struct CDataAlloc6000
    {
        uint8_t blocks[0x17700]; // + 0x00: the blocks (16 bytes each)
        uint32_t used; // + 0x17700: the blocks handed out so far
    };
    static_assert(sizeof(CDataAlloc6000) == 0x17704);
    static_assert(offsetof(CDataAlloc6000, used) == 0x17700);
    // </view CDataAlloc6000>

    // <view CDataAlloc2>
    // The data allocators CDataAlloc2<1> (16 bytes each; 40 instances in .bss: the town's, the menus', the shops', the dungeon's and the battle's model, script, message and work buffers; SetDataBuffer gives each its area, CDataAlloc2<1>::Alloc hands out 16-byte blocks from it): a typed view.
    struct CDataAlloc2
    {
        uint32_t base; // + 0x00: the area's start (SetDataBuffer)
        uint32_t word04; // + 0x04: 0 from the constructor, which also starts base from it (given a size 0 or more)
        uint32_t used; // + 0x08: the 16-byte blocks handed out so far (0 when emptied)
        uint32_t size; // + 0x0C: the area's size (SetDataBuffer)
    };
    static_assert(offsetof(CDataAlloc2, word04) == 0x4);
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
    // the dungeon's monster units' data allocators (CMonstorUnit's allocs; the dungeon's init gives each 0x753 blocks)
    constexpr uint32_t kMonstorAllocs = 0x1F066E0; // 16 of them, in the dun overlay
    inline CDataAlloc2 &monstorAllocs(uint8_t *ram, uint32_t i) { return *Ptr<CDataAlloc2>{ram, kMonstorAllocs + i * 0x10}; }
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
    constexpr uint32_t kDummyDataBuffer = 0x1E50AE0; // in the title overlay
    inline CDataAlloc2 &dummyDataBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kDummyDataBuffer}; }
    // the title overlay's
    constexpr uint32_t kPathDataBuffer = 0x1E50AC0; // in the title overlay
    inline CDataAlloc2 &pathDataBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kPathDataBuffer}; }
    // the title overlay's
    constexpr uint32_t kCharaDataBuffer = 0x1E3D020; // in the title overlay
    inline CDataAlloc2 &charaDataBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kCharaDataBuffer}; }
    // the title overlay's
    constexpr uint32_t kWaterBuffer = 0x1E50AD0; // in the title overlay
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
    constexpr uint32_t kDummyBuffer = 0x1DEFE70; // in the title overlay
    inline CDataAlloc2 &dummyBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kDummyBuffer}; }
    constexpr uint32_t kBtCashBuffer = 0x1F06850; // in the dungeon overlay
    inline CDataAlloc2Fields btCashBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtCashBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtSteebMesBuffer = 0x1F066B0; // in the dungeon overlay
    inline CDataAlloc2Fields btSteebMesBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtSteebMesBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtSystemScriptFileBuffer = 0x1F06870; // in the dungeon overlay
    inline CDataAlloc2Fields btSystemScriptFileBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtSystemScriptFileBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtScriptBuffer = 0x1F06860; // in the dungeon overlay
    inline CDataAlloc2Fields btScriptBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtScriptBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtScriptWorkBuffer = 0x1F06840; // in the dungeon overlay
    inline CDataAlloc2Fields btScriptWorkBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtScriptWorkBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtStartLogoBuffer = 0x1F066C0; // in the dungeon overlay
    inline CDataAlloc2Fields btStartLogoBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtStartLogoBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kBtMesBuffer = 0x1F066A0; // in the dungeon overlay
    inline CDataAlloc2Fields btMesBuffer(uint8_t *ram)
    {
        const uint32_t o = kBtMesBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kCharaModelBuffer = 0x1F06660; // in the dungeon overlay
    inline CDataAlloc2Fields charaModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kCharaModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // the title overlay's
    constexpr uint32_t kMapDataBuffer = 0x1DEFEB0; // in the title overlay
    inline CDataAlloc2 &mapDataBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kMapDataBuffer}; }
    constexpr uint32_t kMapModelBuffer = 0x1F06650; // in the dungeon overlay
    inline CDataAlloc2Fields mapModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kMapModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kMasekiModelBuffer = 0x1F06690; // in the dungeon overlay
    inline CDataAlloc2Fields masekiModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kMasekiModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kMainModelBuffer = 0x1F06640; // in the dungeon overlay
    inline CDataAlloc2Fields mainModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kMainModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kMenuExCashBuffer = 0x1D90410;
    inline CDataAlloc2 &menuExCashBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kMenuExCashBuffer}; }
    constexpr uint32_t kMonstorModelBuffer = 0x1F066D0; // in the dungeon overlay
    inline CDataAlloc2Fields monstorModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kMonstorModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // the title overlay's
    constexpr uint32_t kWaterBuffer2 = 0x1DEFEC0; // in the title overlay
    inline CDataAlloc2 &waterBuffer2(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kWaterBuffer2}; }
    constexpr uint32_t kWeaponModelBuffer = 0x1F06670; // in the dungeon overlay
    inline CDataAlloc2Fields weaponModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kWeaponModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    constexpr uint32_t kWEffectModelBuffer = 0x1F06680; // in the dungeon overlay
    inline CDataAlloc2Fields wEffectModelBuffer(uint8_t *ram)
    {
        const uint32_t o = kWEffectModelBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // the title overlay's
    constexpr uint32_t kTestBuffer = 0x1DEFED0; // in the title overlay
    inline CDataAlloc2 &testBuffer(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kTestBuffer}; }
    // the town's active data buffer 0 (ActiveData0; areas from 0x2AB080's allocator)
    constexpr uint32_t kActiveData0 = 0x2AB060;
    inline CDataAlloc2 &activeData0(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kActiveData0}; }
    // the town's active data buffer 1 (ActiveData1; areas from 0x2AB080's allocator)
    constexpr uint32_t kActiveData1 = 0x2AB070;
    inline CDataAlloc2 &activeData1(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kActiveData1}; }
    // the opening's character data allocators (an array of 7, indexed by LoadCharaData)
    constexpr uint32_t kOpCharaDataBuffer = 0x1DEFE00; // 7 of them, in the title overlay
    inline CDataAlloc2 &opCharaDataBuffer(uint8_t *ram, uint32_t i) { return *Ptr<CDataAlloc2>{ram, kOpCharaDataBuffer + i * 0x10}; }
    // the town's parts info buffer (EPartsInfoBuff; LoadObjectParts' EdInitToEPInfo blocks)
    constexpr uint32_t kEPartsInfoBuff = 0x1D331B0;
    inline CDataAlloc2 &ePartsInfoBuff(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kEPartsInfoBuff}; }
    // the motion data's buffer
    constexpr uint32_t kMotionData = 0x2AB020;
    inline CDataAlloc2 &motionData(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kMotionData}; }
    // the town's texture data buffer (TextureData; areas from 0x2AB080's allocator)
    constexpr uint32_t kTextureData = 0x2AB030;
    inline CDataAlloc2 &textureData(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kTextureData}; }
    // the town's visual data buffer (VisualData; areas from 0x2AB080's allocator)
    constexpr uint32_t kVisualData = 0x2AB010;
    inline CDataAlloc2 &visualData(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kVisualData}; }
    // the town's water data buffer (WaterData; areas from 0x2AB080's allocator)
    constexpr uint32_t kWaterData = 0x2AB040;
    inline CDataAlloc2 &waterData(uint8_t *ram) { return *Ptr<CDataAlloc2>{ram, kWaterData}; }
    // the town's work buffer (workbuffer; world().workBuffer points to it)
    constexpr uint32_t kPacketWorkBuffer = 0x1C74990;
    inline CDataAlloc2Fields packetWorkBuffer(uint8_t *ram)
    {
        const uint32_t o = kPacketWorkBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // </view CDataAlloc2>

    // A character's foot sound on its motion (0x14 bytes; CCharacter's 6 from + 0xD60: SetFootSound fills two free
    // ones, Step plays them): a typed view.
    struct CharaFootSound
    {
        uint32_t frame; // + 0x00: the motion frame it sounds on (SetFootSound's float, as an int; -1 free: Initialize clears all 6)
        uint8_t gap004[0x4];
        uint32_t foot; // + 0x08: 0 for SetFootSound's first frame, 1 for its second (SndPlayFootSound's second argument)
        uint32_t motion; // + 0x0C: SetFootSound's int (Step plays the sound only when it matches the motion's, from GetMotionParam)
        uint8_t gap010[0x4];
    };
    static_assert(sizeof(CharaFootSound) == 0x14);
    static_assert(offsetof(CharaFootSound, frame) == 0x0);
    static_assert(offsetof(CharaFootSound, foot) == 0x8);
    static_assert(offsetof(CharaFootSound, motion) == 0xC);
    // One of 16 records after a character's sound events (CCharacter + 0x1068, 20 bytes each): Initialize clears them
    // (-1, -1.0f, 0); the character copies (memcheck's, the monster unit's) carry them; nothing else reads them.
    struct CharaSlot1068
    {
        uint32_t id; // + 0x00: -1 from Initialize
        uint32_t time; // + 0x04: -1.0f from Initialize (float bits)
        uint32_t word08; // + 0x08
        uint32_t word0C; // + 0x0C: 0 from Initialize
        uint32_t word10; // + 0x10
    };
    static_assert(sizeof(CharaSlot1068) == 0x14);
    static_assert(offsetof(CharaSlot1068, id) == 0x0);
    static_assert(offsetof(CharaSlot1068, time) == 0x4);
    static_assert(offsetof(CharaSlot1068, word0C) == 0xC);
    // A character's sound event on its motion (0x14 bytes; CCharacter's 32 from + 0xDE8: SetEvent fills a free one,
    // ClearEvent frees them, Step plays them): a typed view.
    struct CharaEvent
    {
        uint32_t frame; // + 0x00: the motion frame it happens on (SetEvent's float, as an int; -1 free)
        uint32_t kind; // + 0x04: SetEvent's first int: 0 a foot sound (when foot sounds are on), 1 a sound effect (SndSePlay)
        uint32_t sound; // + 0x08: SetEvent's second int: the foot sound's second argument or the sound effect's number (-1 from ClearEvent)
        uint32_t motion; // + 0x0C: SetEvent's third int (Step plays it only when it matches the motion's; ClearEvent frees one motion's or, given a negative, all)
        uint32_t word10; // + 0x10: 0 from ClearEvent
    };
    static_assert(sizeof(CharaEvent) == 0x14);
    static_assert(offsetof(CharaEvent, frame) == 0x0);
    static_assert(offsetof(CharaEvent, kind) == 0x4);
    static_assert(offsetof(CharaEvent, sound) == 0x8);
    static_assert(offsetof(CharaEvent, motion) == 0xC);
    static_assert(offsetof(CharaEvent, word10) == 0x10);
    // <view CFakePointLight>
    // A character's fake point light (CFakePointLight, 0x30 bytes: two in each CCharacter from + 0xD00, its place, colour and reach; set by CCharacter::SetPointLight, src/character.cpp): a typed view.
    struct CFakePointLight
    {
        FVector position; // + 0x00: its place (SetPointLight copies the vector given; Draw measures the distance from it)
        uint32_t colorR; // + 0x10: the colour's red (float bits; 128.0 from the constructor), scaled by the falloff when drawn
        uint32_t colorG; // + 0x14: the colour's green (float bits; 128.0), scaled by the falloff
        uint32_t colorB; // + 0x18: the colour's blue (float bits; 128.0), scaled by the falloff
        uint32_t colorA; // + 0x1C: the colour's fourth value (float bits; 128.0), not scaled
        uint32_t nearDist; // + 0x20: the distance within which the light is full (float bits; 10.0 from the constructor)
        uint32_t farDist; // + 0x24: the distance past which the light gives nothing (float bits; 70.0): between, 1 - (d - near) / (far - near)
        uint32_t active; // + 0x28: the light's in-use flag (0 from the constructor and CCharacter::ClearPointLight, 1 from CCharacter::SetPointLight)
        uint32_t positionW; // + 0x2C: the given vector's fourth word again (SetPointLight)
    };
    static_assert(sizeof(CFakePointLight) == 0x30);
    static_assert(offsetof(CFakePointLight, position) == 0x0);
    static_assert(offsetof(CFakePointLight, colorR) == 0x10);
    static_assert(offsetof(CFakePointLight, colorG) == 0x14);
    static_assert(offsetof(CFakePointLight, colorB) == 0x18);
    static_assert(offsetof(CFakePointLight, colorA) == 0x1C);
    static_assert(offsetof(CFakePointLight, nearDist) == 0x20);
    static_assert(offsetof(CFakePointLight, farDist) == 0x24);
    static_assert(offsetof(CFakePointLight, active) == 0x28);
    static_assert(offsetof(CFakePointLight, positionW) == 0x2C);
    // </view CFakePointLight>

    // <view CCharacter>
    // The characters and models (CCharacter, 4,528 bytes): the dungeon's main character and its hand, the menus' character model, the town's scene model, the title overlay's cast (23), logo, clouds and effect: a typed view.
    struct CCharacter
    {
        uint32_t mass; // + 0x0: its mass (float bits; CObject's SetMass, Initialize's argument)
        uint8_t gap004[0xC];
        uint32_t posX; // + 0x10: the position's x (float bits; CObject's base member, set by SetPosition, given to the model's frame)
        uint32_t posY; // + 0x14: the position's y (float bits; CObject's)
        uint32_t posZ; // + 0x18: the position's z (float bits; CObject's)
        uint32_t posW; // + 0x1C: the position's w (float bits; set to 1.0 by ClothStep before the frame's world position)
        FVector velocity; // + 0x20: its velocity (CObject's)
        FVector acceleration; // + 0x30: its acceleration (CObject's)
        FVector gravity; // + 0x40: its gravity (CObject's)
        FVector moment; // + 0x50: its moment (CObject's; 1.0 each from Initialize)
        uint32_t rotX; // + 0x60: the rotation's x (float bits, radians; CObject's base member, given to the model's frame)
        uint32_t rotY; // + 0x64: the rotation's y (float bits, radians; CObject's)
        uint32_t rotZ; // + 0x68: the rotation's z (float bits, radians; CObject's)
        uint32_t rotW; // + 0x6C: its rotation's w (CObject's)
        FVector rotVelocity; // + 0x70: its rotation's velocity (CObject's)
        FVector rotAcceleration; // + 0x80: its rotation's acceleration (CObject's)
        uint32_t scaleX; // + 0x90: the scale's x (float bits; CObject's base member, given to the model's and shadow's frames)
        uint32_t scaleY; // + 0x94: the scale's y (float bits; CObject's)
        uint32_t scaleZ; // + 0x98: the scale's z (float bits; CObject's)
        uint32_t scaleW; // + 0x9C: its scale's w (CObject's)
        uint32_t vtable; // + 0xA0: the derived class's vtable pointer (0x2A12B0), set by the static constructor
        uint8_t gap0A4[0xC];
        uint32_t bodyRadius; // + 0xB0: the body's radius (float bits; BODY_SIZE's second value, 7.0 at reset; PickUpPoly's reach, at least 2.0)
        uint32_t shopTalkScale; // + 0xB4: a float the shop talk message position is scaled by (SetShopTalkMsgPos)
        uint32_t bodySizeC; // + 0xB8: the body size's third value (float bits; BODY_SIZE's third, 60.0 at reset)
        uint32_t rootFrame; // + 0xBC: the model's root CFrame pointer (parts are searched by name in it; the motion's target)
        uint32_t partFrame; // + 0xC0: a second CFrame pointer, searched by name in motionDrive
        uint32_t texName0; // + 0xC4: the first of the four texture names (pointers, +0xC4..+0xD0, from the info file's IMG_END); the one DeleteExtendTexture reloads into the block
        uint32_t texName1; // + 0xC8: the second texture name (pointer; 0 none)
        uint32_t texName2; // + 0xCC: the third texture name (pointer; 0 none)
        uint32_t texName3; // + 0xD0: the fourth texture name (pointer; 0 none)
        uint32_t infoCopy; // + 0xD4: a copy of the character's info file (pointer, from the model's allocator; 0 none); its texture animations are read again from it
        uint32_t infoSize; // + 0xD8: the info file copy's size in bytes
        uint8_t gap0DC[0x1F0];
        uint32_t frameData; // + 0x2CC: the model's animation frame data (AnimeDataInit's, made at the first MOTION; each motion's +0x60)
        uint32_t shadowFrameData; // + 0x2D0: the shadow model's animation frame data (made at the first SHADOW_MOTION)
        uint8_t gap2D4[0x1C];
        uint32_t motionFrame; // + 0x2F0: the motion's current frame (float bits; the opening starts at 5.0, 10.0, 60.0, 75.0, 160.0; held back by the motion's last frame)
        uint8_t gap2F4[0x4];
        uint32_t motionSpeed; // + 0x2F8: the motion's step per frame (float bits; 1.0 or the script's speed, cleared while held)
        uint8_t gap2FC[0x8];
        uint32_t stepMotion; // + 0x304: the motion number the motion block is stepping (0 at set-up; 1 on the opening's second model)
        uint32_t lastMotion; // + 0x308: the motion number last stepped (a change from stepMotion restarts the motion)
        uint32_t word30C; // + 0x30C: the motion block's word at +0x2C; used by no title routine (only a stack local of TitleInit has this offset)
        uint32_t motionCamera; // + 0x310: the camera its motion moves (CCamera *; the motion state at + 0x2F0's camera, MotionState + 0x20: the opening's camera rigs point it at OP_MainCamera)
        uint32_t frameHeld; // + 0x314: 1 while motionDrive holds the main character's named frame (target set, no weapon flag), else 0
        uint32_t heldFrame; // + 0x318: the main character's frame (CFrame pointer) found by name for frameHeld
        uint8_t gap31C[0x14];
        uint32_t heldMode; // + 0x330: set to 2 together with frameHeld; used by motionDrive
        uint8_t gap334[0xC];
        uint32_t motion0Data; // + 0x340: motion 0's block (at +0x2E0) word +0x60: its frame data (0 at reset)
        uint32_t keyData; // + 0x344: pointer to the key data record passed to keyCtrl (its fields are read as ints turned to float)
        uint32_t word348; // + 0x348: motion 0's block (at +0x2E0) word +0x68, zeroed at reset; used by Initialize
        uint32_t word34C; // + 0x34C: motion 0's block (at +0x2E0) word +0x6C, zeroed at reset; used by Initialize
        uint32_t word350; // + 0x350: motion 0's block (at +0x2E0) word +0x70, zeroed at reset; used by Initialize
        uint32_t word354; // + 0x354: motion 0's block (at +0x2E0) word +0x74, zeroed at reset; used by Initialize
        uint32_t word358; // + 0x358: motion 0's block (at +0x2E0) word +0x78, zeroed at reset; used by Initialize
        uint8_t gap35C[0x64];
        uint32_t shadowMotion0Data; // + 0x3C0: motion 0's shadow block (at +0x360) word +0x60: its frame data (0 at reset)
        uint8_t gap3C4[0x1C];
        uint32_t motionKeyStart[8]; // + 0x3E0: the motions' first key frames (one per motion slot; -1 none, motion 0's 0 at reset)
        uint32_t motionKeyEnd[8]; // + 0x400: the motions' last key frames (-1 none, motion 0's 0x100 at reset); a frame below it falls in that motion
        uint8_t gap420[0x800];
        uint32_t motionTypes[8]; // + 0xC20: the motion slots' blocks (slot 0 the built-in block at +0x2E0, the others +0x420 + 0x80n)
        uint32_t shadowMotionTypes[8]; // + 0xC40: the shadow's motion blocks (slot 0 the block at +0x360, the others +0x820 + 0x80n)
        uint32_t motionOverride; // + 0xC60: a float written to the motion entry's +8 when above 0 (-1.0 = none)
        uint32_t motionFlags; // + 0xC64: motion flags checked by Step (bit 1: clear the entry's step values; 2: clear them past a limit; 4: restart, cleared after use)
        uint32_t motionNo; // + 0xC68: the motion number played (negative = none), set from the battle action (0x1DC448C)
        uint32_t wordC6C; // + 0xC6C: used by Initialize, __as
        uint32_t motionState; // + 0xC70: the motion's state set by Step (0 none, 1 changed, 2 playing, 3 in its last stretch); MenuMoveKey tests 3
        uint32_t cloths; // + 0xC74: the cloths (pointer to 4 CCloth pointers, normally its own at +0xC78; drawn and stepped when not 0)
        uint8_t gapC78[0x20];
        uint32_t clothWind; // + 0xC98: the wind (CWind pointer, 0x1E2AC90 in the title) the cloth is blown by; copied into each cloth entry's +0x50
        uint32_t lightDim; // + 0xC9C: 1 while the light scale (+0xCF0) runs down to its floor (+0xCFC), 0 while it runs back to 1.0 (the edit map's light kind 2)
        uint32_t tintTarget; // + 0xCA0: the colour the tint (+0xCD0) moves to: 0 or 1 picks the vector at +0xCB0 or +0xCC0 (10 a frame); else the tint fades to 0
        uint8_t gapCA4[0xC];
        uint32_t tintColors[8]; // + 0xCB0: the two colours the tint moves to (tintTarget 0 or 1: four words each, r, g, b and a fourth; float bits): Step steps each of the tint's words toward the chosen one's
        uint32_t tint[4]; // + 0xCD0: the tint added to the ambient light (float bits: r, g, b and a fourth word copied with them)
        uint32_t ambientAddR; // + 0xCE0: an extra amount added to the ambient light's r (float bits; a vector with +0xCE4, +0xCE8; the debug menu sets all three)
        uint32_t ambientAddG; // + 0xCE4: the extra ambient's g (float bits)
        uint32_t ambientAddB; // + 0xCE8: the extra ambient's b (float bits)
        uint32_t ambientAlpha; // + 0xCEC: the ambient light's alpha when 0 or more (float bits; -1.0 = keep the scene's; villagers fade it 0..128)
        uint32_t lightScale; // + 0xCF0: the light scale (float bits; below 1.0 the ambient and point lights are scaled by it; 1.0 at reset)
        uint32_t wordCF4; // + 0xCF4: used by Initialize, __as
        uint32_t wordCF8; // + 0xCF8: used by Initialize, __as
        uint32_t lightScaleMin; // + 0xCFC: the light scale's floor while dimmed (float bits; a constant at reset)
        CFakePointLight pointLights[2]; // + 0xD00: its two fake point lights (SetPointLight takes the first not active, ClearPointLight clears both, Draw lights the model by them)
        CharaFootSound footSounds[6]; // + 0xD60: the foot sounds on the motion
        uint32_t footSoundId; // + 0xDD8: the foot sound's kind (SetFootSoundID; SndPlayFootSound's first argument; negative = none)
        uint32_t footSoundOn; // + 0xDDC: 1 while foot sounds play (FootSoundEnable; 1 at reset)
        uint32_t footSoundWait; // + 0xDE0: frames before the next foot sound (5 after one plays; counts down to 0)
        uint32_t eventsOn; // + 0xDE4: 1 while the motion's events play (EventEnable; 1 at reset)
        CharaEvent events[32]; // + 0xDE8: the sound events on the motion
        CharaSlot1068 slots1068[16]; // + 0x1068: records Initialize clears (-1, -1.0f, 0); no reader found
        uint8_t gap11A8[0x8];
    };
    static_assert(offsetof(CCharacter, slots1068) == 0x1068);
    static_assert(sizeof(CCharacter) == 0x11B0);
    static_assert(offsetof(CCharacter, scaleW) == 0x9C);
    static_assert(offsetof(CCharacter, rotAcceleration) == 0x80);
    static_assert(offsetof(CCharacter, rotVelocity) == 0x70);
    static_assert(offsetof(CCharacter, rotW) == 0x6C);
    static_assert(offsetof(CCharacter, moment) == 0x50);
    static_assert(offsetof(CCharacter, gravity) == 0x40);
    static_assert(offsetof(CCharacter, acceleration) == 0x30);
    static_assert(offsetof(CCharacter, velocity) == 0x20);
    static_assert(offsetof(CCharacter, mass) == 0x0);
    static_assert(offsetof(CCharacter, motionCamera) == 0x310);
    static_assert(offsetof(CCharacter, posX) == 0x10);
    static_assert(offsetof(CCharacter, posY) == 0x14);
    static_assert(offsetof(CCharacter, posZ) == 0x18);
    static_assert(offsetof(CCharacter, posW) == 0x1C);
    static_assert(offsetof(CCharacter, rotX) == 0x60);
    static_assert(offsetof(CCharacter, rotY) == 0x64);
    static_assert(offsetof(CCharacter, rotZ) == 0x68);
    static_assert(offsetof(CCharacter, scaleX) == 0x90);
    static_assert(offsetof(CCharacter, scaleY) == 0x94);
    static_assert(offsetof(CCharacter, scaleZ) == 0x98);
    static_assert(offsetof(CCharacter, vtable) == 0xA0);
    static_assert(offsetof(CCharacter, bodyRadius) == 0xB0);
    static_assert(offsetof(CCharacter, shopTalkScale) == 0xB4);
    static_assert(offsetof(CCharacter, bodySizeC) == 0xB8);
    static_assert(offsetof(CCharacter, rootFrame) == 0xBC);
    static_assert(offsetof(CCharacter, partFrame) == 0xC0);
    static_assert(offsetof(CCharacter, texName0) == 0xC4);
    static_assert(offsetof(CCharacter, texName1) == 0xC8);
    static_assert(offsetof(CCharacter, texName2) == 0xCC);
    static_assert(offsetof(CCharacter, texName3) == 0xD0);
    static_assert(offsetof(CCharacter, infoCopy) == 0xD4);
    static_assert(offsetof(CCharacter, infoSize) == 0xD8);
    static_assert(offsetof(CCharacter, frameData) == 0x2CC);
    static_assert(offsetof(CCharacter, shadowFrameData) == 0x2D0);
    static_assert(offsetof(CCharacter, motionFrame) == 0x2F0);
    static_assert(offsetof(CCharacter, motionSpeed) == 0x2F8);
    static_assert(offsetof(CCharacter, stepMotion) == 0x304);
    static_assert(offsetof(CCharacter, lastMotion) == 0x308);
    static_assert(offsetof(CCharacter, word30C) == 0x30C);
    static_assert(offsetof(CCharacter, frameHeld) == 0x314);
    static_assert(offsetof(CCharacter, heldFrame) == 0x318);
    static_assert(offsetof(CCharacter, heldMode) == 0x330);
    static_assert(offsetof(CCharacter, motion0Data) == 0x340);
    static_assert(offsetof(CCharacter, keyData) == 0x344);
    static_assert(offsetof(CCharacter, word348) == 0x348);
    static_assert(offsetof(CCharacter, word34C) == 0x34C);
    static_assert(offsetof(CCharacter, word350) == 0x350);
    static_assert(offsetof(CCharacter, word354) == 0x354);
    static_assert(offsetof(CCharacter, word358) == 0x358);
    static_assert(offsetof(CCharacter, shadowMotion0Data) == 0x3C0);
    static_assert(offsetof(CCharacter, motionKeyStart) == 0x3E0);
    static_assert(offsetof(CCharacter, motionKeyEnd) == 0x400);
    static_assert(offsetof(CCharacter, motionTypes) == 0xC20);
    static_assert(offsetof(CCharacter, shadowMotionTypes) == 0xC40);
    static_assert(offsetof(CCharacter, motionOverride) == 0xC60);
    static_assert(offsetof(CCharacter, motionFlags) == 0xC64);
    static_assert(offsetof(CCharacter, motionNo) == 0xC68);
    static_assert(offsetof(CCharacter, wordC6C) == 0xC6C);
    static_assert(offsetof(CCharacter, motionState) == 0xC70);
    static_assert(offsetof(CCharacter, cloths) == 0xC74);
    static_assert(offsetof(CCharacter, clothWind) == 0xC98);
    static_assert(offsetof(CCharacter, lightDim) == 0xC9C);
    static_assert(offsetof(CCharacter, tintTarget) == 0xCA0);
    static_assert(offsetof(CCharacter, tintColors) == 0xCB0);
    static_assert(offsetof(CCharacter, tint) == 0xCD0);
    static_assert(offsetof(CCharacter, ambientAddR) == 0xCE0);
    static_assert(offsetof(CCharacter, ambientAddG) == 0xCE4);
    static_assert(offsetof(CCharacter, ambientAddB) == 0xCE8);
    static_assert(offsetof(CCharacter, ambientAlpha) == 0xCEC);
    static_assert(offsetof(CCharacter, lightScale) == 0xCF0);
    static_assert(offsetof(CCharacter, wordCF4) == 0xCF4);
    static_assert(offsetof(CCharacter, wordCF8) == 0xCF8);
    static_assert(offsetof(CCharacter, lightScaleMin) == 0xCFC);
    static_assert(offsetof(CCharacter, pointLights) == 0xD00);
    static_assert(offsetof(CCharacter, footSounds) == 0xD60);
    static_assert(offsetof(CCharacter, footSoundId) == 0xDD8);
    static_assert(offsetof(CCharacter, footSoundOn) == 0xDDC);
    static_assert(offsetof(CCharacter, footSoundWait) == 0xDE0);
    static_assert(offsetof(CCharacter, eventsOn) == 0xDE4);
    static_assert(offsetof(CCharacter, events) == 0xDE8);
    // the dungeon's main character
    constexpr uint32_t kCharaMain = 0x1EA1D20; // in the dungeon overlay
    inline CCharacter &charaMain(uint8_t *ram) { return *Ptr<CCharacter>{ram, kCharaMain}; }
    // the dungeon's main character's hand
    constexpr uint32_t kCharaHand = 0x1EA2ED0; // in the dungeon overlay
    inline CCharacter &charaHand(uint8_t *ram) { return *Ptr<CCharacter>{ram, kCharaHand}; }
    // the menus' character model
    constexpr uint32_t kMenuCharaFrame = 0x1D90480;
    inline CCharacter &menuCharaFrame(uint8_t *ram) { return *Ptr<CCharacter>{ram, kMenuCharaFrame}; }
    // the title overlay's characters (Chara, 23 of them: the opening's cast)
    constexpr uint32_t kOpChara = 0x1DEFEE0; // 23 of them, in the title overlay
    inline CCharacter &opChara(uint8_t *ram, uint32_t i) { return *Ptr<CCharacter>{ram, kOpChara + i * 0x11B0}; }
    // the opening's camera rigs (opening.cpp's Cam: a model whose frames carry the camera, one per dancer scene)
    constexpr uint32_t kOpCam = 0x1E098D0; // 3 of them, in the title overlay
    inline CCharacter &opCam(uint8_t *ram, uint32_t i) { return *Ptr<CCharacter>{ram, kOpCam + i * 0x11B0}; }
    // the title scenes' camera rigs (titlescenea.cpp's Cam: one per scene slot, world().titleSceneSlot)
    constexpr uint32_t kTitleCam = 0x1E4C3F0; // 4 of them, in the title overlay
    inline CCharacter &titleCam(uint8_t *ram, uint32_t i) { return *Ptr<CCharacter>{ram, kTitleCam + i * 0x11B0}; }
    // the title screen's logo
    constexpr uint32_t kTitleLogo = 0x1E52D90; // in the title overlay
    inline CCharacter &titleLogo(uint8_t *ram) { return *Ptr<CCharacter>{ram, kTitleLogo}; }
    // the title screen's cloud
    constexpr uint32_t kTitleCloud = 0x1E51BE0; // in the title overlay
    inline CCharacter &titleCloud(uint8_t *ram) { return *Ptr<CCharacter>{ram, kTitleCloud}; }
    // the title's sky clouds
    constexpr uint32_t kTitleCloudSky = 0x1E1E4C0; // in the title overlay
    inline CCharacter &titleCloudSky(uint8_t *ram) { return *Ptr<CCharacter>{ram, kTitleCloudSky}; }
    // the title's effect model
    constexpr uint32_t kTitleEffect = 0x1E2D2E0; // in the title overlay
    inline CCharacter &titleEffect(uint8_t *ram) { return *Ptr<CCharacter>{ram, kTitleEffect}; }
    // the town's scene model (SceneData)
    constexpr uint32_t kSceneData = 0x1D48FB0;
    inline CCharacter &sceneData(uint8_t *ram) { return *Ptr<CCharacter>{ram, kSceneData}; }
    // the opening's props model (komono)
    constexpr uint32_t kOpKomono = 0x1E28FC0; // in the title overlay
    inline CCharacter &opKomono(uint8_t *ram) { return *Ptr<CCharacter>{ram, kOpKomono}; }
    // the dungeon's broken weapon model (CrashWeapon)
    constexpr uint32_t kCrashWeapon = 0x1EA63E0; // in the dungeon overlay
    inline CCharacter &crashWeapon(uint8_t *ram) { return *Ptr<CCharacter>{ram, kCrashWeapon}; }
    // the dungeon's default weapon model (DefaultWeapon)
    constexpr uint32_t kDunDefaultWeapon = 0x1EA5230; // in the dungeon overlay
    inline CCharacter &dunDefaultWeapon(uint8_t *ram) { return *Ptr<CCharacter>{ram, kDunDefaultWeapon}; }
    // the escape effect's model ("info.cfg" from its pack), placed and turned as the player
    constexpr uint32_t kEscapeEffect = 0x1EB2900; // in the dungeon overlay
    inline CCharacter &escapeEffect(uint8_t *ram) { return *Ptr<CCharacter>{ram, kEscapeEffect}; }
    // the dungeon's main weapon model (MainWeapon)
    constexpr uint32_t kMainWeapon = 0x1EA4080; // in the dungeon overlay
    inline CCharacter &mainWeapon(uint8_t *ram) { return *Ptr<CCharacter>{ram, kMainWeapon}; }
    // the dungeon's character change effect model
    constexpr uint32_t kNewChangeFx = 0x1EB3AD0; // in the dungeon overlay
    inline CCharacter &newChangeFx(uint8_t *ram) { return *Ptr<CCharacter>{ram, kNewChangeFx}; }
    // the town's rod model (Rod)
    constexpr uint32_t kTownRod = 0x1D54C80;
    inline CCharacter &townRod(uint8_t *ram) { return *Ptr<CCharacter>{ram, kTownRod}; }
    // the dungeon's trap circle model
    constexpr uint32_t kTrapCircle = 0x1EB11D0; // in the dungeon overlay
    inline CCharacter &trapCircle(uint8_t *ram) { return *Ptr<CCharacter>{ram, kTrapCircle}; }
    // the healing water's splash model
    constexpr uint32_t kWaterSplash = 0x1EB0020; // in the dungeon overlay
    inline CCharacter &waterSplash(uint8_t *ram) { return *Ptr<CCharacter>{ram, kWaterSplash}; }
    // Atla's model in the short Atla-found scene ("info.cfg")
    constexpr uint32_t kShortAtraEffect = 0x1EB4CA0; // in the dungeon overlay
    inline CCharacter &shortAtraEffect(uint8_t *ram) { return *Ptr<CCharacter>{ram, kShortAtraEffect}; }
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
    // CDebugFont by its fields, each looked up on its own: an object across a native region's end (above).
    struct CDebugFontFields
    {
        uint32_t &x;
        uint32_t &y;
        uint32_t &boxW;
        uint32_t &boxH;
        uint32_t &texName;
        uint32_t &texAlpha;
        uint32_t &textLen;
    };
    // the dungeon's debug font
    constexpr uint32_t kDbgMsg = 0x1EB60D0; // in the dungeon overlay
    inline CDebugFont &dbgMsg(uint8_t *ram) { return *Ptr<CDebugFont>{ram, kDbgMsg}; }
    // the town's debug font
    constexpr uint32_t kDebugFont = 0x1D32F70;
    inline CDebugFont &debugFont(uint8_t *ram) { return *Ptr<CDebugFont>{ram, kDebugFont}; }
    // the dungeon loader menu's debug print buffer
    constexpr uint32_t kDunLoaderFont = 0x1F068E0;
    inline CDebugFontFields dunLoaderFont(uint8_t *ram)
    {
        const uint32_t o = kDunLoaderFont;
        if (uint8_t *p = viewWhole(ram, o, 0x21C))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC), *reinterpret_cast<uint32_t *>(p + 0x10), *reinterpret_cast<uint32_t *>(p + 0x14), *reinterpret_cast<uint32_t *>(p + 0x18)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}, *Ptr<uint32_t>{ram, o + 0x10}, *Ptr<uint32_t>{ram, o + 0x14}, *Ptr<uint32_t>{ram, o + 0x18}};
    }
    // the main program's debug font (DebugFont, set up by MenuInit; MemCheckLoop clears its text)
    constexpr uint32_t kMenuDebugFont = 0x1CE7340;
    inline CDebugFontFields menuDebugFont(uint8_t *ram)
    {
        const uint32_t o = kMenuDebugFont;
        if (uint8_t *p = viewWhole(ram, o, 0x21C))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC), *reinterpret_cast<uint32_t *>(p + 0x10), *reinterpret_cast<uint32_t *>(p + 0x14), *reinterpret_cast<uint32_t *>(p + 0x18)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}, *Ptr<uint32_t>{ram, o + 0x10}, *Ptr<uint32_t>{ram, o + 0x14}, *Ptr<uint32_t>{ram, o + 0x18}};
    }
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
        if (uint8_t *p = viewWhole(ram, o, 0x1330))
            return {*reinterpret_cast<uint32_t *>(p + 0x1C0), *reinterpret_cast<uint32_t *>(p + 0xD90), *reinterpret_cast<uint32_t *>(p + 0x12D4), *reinterpret_cast<uint16_t *>(p + 0x12DE), *reinterpret_cast<uint8_t *>(p + 0x12E0), *reinterpret_cast<uint8_t *>(p + 0x12E1), *reinterpret_cast<uint16_t *>(p + 0x12E2), *reinterpret_cast<uint32_t *>(p + 0x12E4), *reinterpret_cast<uint16_t *>(p + 0x12E8), *reinterpret_cast<uint16_t *>(p + 0x1300), *reinterpret_cast<uint16_t *>(p + 0x1302), *reinterpret_cast<uint32_t *>(p + 0x1310), *reinterpret_cast<uint16_t *>(p + 0x1314), *reinterpret_cast<uint16_t *>(p + 0x1316), *reinterpret_cast<uint16_t *>(p + 0x1318)};
        return {*Ptr<uint32_t>{ram, o + 0x1C0}, *Ptr<uint32_t>{ram, o + 0xD90}, *Ptr<uint32_t>{ram, o + 0x12D4}, *Ptr<uint16_t>{ram, o + 0x12DE}, *Ptr<uint8_t>{ram, o + 0x12E0}, *Ptr<uint8_t>{ram, o + 0x12E1}, *Ptr<uint16_t>{ram, o + 0x12E2}, *Ptr<uint32_t>{ram, o + 0x12E4}, *Ptr<uint16_t>{ram, o + 0x12E8}, *Ptr<uint16_t>{ram, o + 0x1300}, *Ptr<uint16_t>{ram, o + 0x1302}, *Ptr<uint32_t>{ram, o + 0x1310}, *Ptr<uint16_t>{ram, o + 0x1314}, *Ptr<uint16_t>{ram, o + 0x1316}, *Ptr<uint16_t>{ram, o + 0x1318}};
    }
    // </view MenuWepLevelUp>

    // <view McCardInfo>
    // A memory card slot's card (0x24 bytes: McAccess's two, McCheckMCPs2 fills them).
    struct McCardInfo
    {
        uint32_t present; // + 0x00: a card is in (nonzero)
        uint32_t type; // + 0x04: its type (2 a PS2 card: SaveMenuKeyCheckMcType)
        uint32_t formatted; // + 0x08: read by SaveMenuKeyUnFormat (its format state, uncertain)
        uint8_t gap00C[0x18];
    };
    static_assert(sizeof(McCardInfo) == 0x24);
    static_assert(offsetof(McCardInfo, present) == 0x0);
    static_assert(offsetof(McCardInfo, type) == 0x4);
    static_assert(offsetof(McCardInfo, formatted) == 0x8);
    // </view McCardInfo>

    // <view McFileInfo>
    // A save file on the card (0x38 bytes: McAccess's twelve; DrawMenuSave, SaveMenuKeyFileSelect, SaveMenuKeyLoadDecide).
    struct McFileInfo
    {
        uint32_t used; // + 0x00: the file is there (0: an empty slot, DrawNewFileTemplete; GetSaveFileInfoFromMc sets 1 once read)
        uint32_t number; // + 0x04: its number shown (the slot + 1)
        uint8_t charaName[0x20]; // + 0x08: the main character's name (CSaveData::GetCharaName, 0x20 bytes copied)
        uint32_t playTime; // + 0x28: the play time (float bits of CSaveData::GetPlayTime)
        uint8_t partySize; // + 0x2C: the party's size (the save's CDngStatusData.partySize)
        uint8_t gap02D[0x3];
        uint32_t mapNo; // + 0x30: the map it was saved on (CSaveData.mapNo)
        uint32_t questSum; // + 0x34: the seven dungeons' quest states summed (CSaveData::QuestDungeon of 0 to 6, at most 9999)
    };
    static_assert(sizeof(McFileInfo) == 0x38);
    static_assert(offsetof(McFileInfo, used) == 0x0);
    static_assert(offsetof(McFileInfo, number) == 0x4);
    static_assert(offsetof(McFileInfo, charaName) == 0x8);
    static_assert(offsetof(McFileInfo, playTime) == 0x28);
    static_assert(offsetof(McFileInfo, partySize) == 0x2C);
    static_assert(offsetof(McFileInfo, mapNo) == 0x30);
    static_assert(offsetof(McFileInfo, questSum) == 0x34);
    // </view McFileInfo>

    // <view McAccess>
    // The memory card access state (McAccess, CMemoryCardAccess, 0x1DA8280..0x1DA8A40 in .bss; src/saveusers.cpp, src/savemenu.cpp): a typed view.
    struct McAccess
    {
        uint32_t slot; // + 0x00: the memory card slot being accessed (0/1; indexes the 36-byte card records at +0x4d4, shown as slot+1)
        uint32_t savedSlot; // + 0x04: the card slot chosen for the save/load (also stored in the config data's +0x44)
        uint32_t result; // + 0x08: the access's result (1 done: MenuSaveKey then takes its + 0xC, + 0x14 here, into wordC4)
        uint8_t gap00C[0x4];
        uint32_t messageNumber; // + 0x10: the number shown in common message 0x12b
        uint8_t gap014[0xB0];
        uint32_t wordC4; // + 0xC4: copy of the access result's +0xc value, reset to 0 when 50 or more; used by MenuSaveKey
        uint8_t gap0C8[0x40C];
        McCardInfo cards[2]; // + 0x4D4: the two slots' cards (McCheckMCPs2 fills them; indexed by slot)
        McFileInfo files[12]; // + 0x51C: the card's save files (indexed by the save menu's slot)
        uint8_t gap7BC[0x4];
    };
    static_assert(sizeof(McAccess) == 0x7C0);
    static_assert(offsetof(McAccess, result) == 0x8);
    static_assert(offsetof(McAccess, cards) == 0x4D4);
    static_assert(offsetof(McAccess, files) == 0x51C);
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
    constexpr uint32_t kWeaponFx = 0x1E58F40; // in the dungeon overlay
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
    constexpr uint32_t kEnemyLifeGage = 0x1E58F20; // in the dungeon overlay
    inline EnemyLifeGage &enemyLifeGage(uint8_t *ram) { return *Ptr<EnemyLifeGage>{ram, kEnemyLifeGage}; }
    // </view EnemyLifeGage>

    // <view ActiveItem>
    // The dungeon's usable-item state (activeItem, 0x1EC7870..0x1EC78AC in .bss; src/dunbattle.cpp BattleActionDrink, BattleActionThlow, src/dunmove.cpp MoveChara): a typed view.
    struct ActiveItem
    {
        uint32_t selectedSlot; // + 0x00: the selected item slot (1..3); indexes the per-slot arrays at +4 (item ids) and +0x14 (throw model ids)
        uint32_t itemIds[4]; // + 0x04: the slots' items (1 to 3 used; BattleActionDrink takes the selected one's)
        uint32_t slotModels[4]; // + 0x14: the slots' thrown models' handles (-1 none: GameInit; CMainItemModel::SetCashModel's; BtSetActiveItemModel, BattleActionThlow)
        uint32_t slotFlags[4]; // + 0x24: a flag each slot (cleared on load)
        uint32_t modelHandle; // + 0x34: the item model's handle (-1 none), freed by CMainItemModel::DeleteModel
        uint32_t modelMan; // + 0x38: the item model manager (CMainItemModel at 0x1EC5060) the handle belongs to
    };
    static_assert(sizeof(ActiveItem) == 0x3C);
    static_assert(offsetof(ActiveItem, selectedSlot) == 0x0);
    static_assert(offsetof(ActiveItem, itemIds) == 0x4);
    static_assert(offsetof(ActiveItem, slotModels) == 0x14);
    static_assert(offsetof(ActiveItem, slotFlags) == 0x24);
    static_assert(offsetof(ActiveItem, modelHandle) == 0x34);
    static_assert(offsetof(ActiveItem, modelMan) == 0x38);
    // the item slots' selection and the thrown or drunk item's model
    constexpr uint32_t kActiveItem = 0x1EC7870; // in the dungeon overlay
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
    constexpr uint32_t kVelo = 0x1DC2550; // in the dungeon overlay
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
    constexpr uint32_t kRogoAlphaA = 0x1EB3AB0; // in the dungeon overlay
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
    constexpr uint32_t kBombInfo = 0x1EB62F0; // in the dungeon overlay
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
    constexpr uint32_t kRubyEffectVec = 0x1F068C0; // in the dungeon overlay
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
    // the fishing line's points the step before (FishLineStep: velocity = point - old, then old = point; FishLineInit sets them to the points)
    constexpr uint32_t kFishLineOld = 0x1D55FB0; // 24 of them
    inline FVector &fishLineOld(uint8_t *ram, uint32_t i) { return *Ptr<FVector>{ram, kFishLineOld + i * 0x10}; }
    // the fishing line's points' velocities (FishLineStep adds gravity to y, clamps at the water and damps them)
    constexpr uint32_t kFishLineVel = 0x1D56130; // 24 of them
    inline FVector &fishLineVel(uint8_t *ram, uint32_t i) { return *Ptr<FVector>{ram, kFishLineVel + i * 0x10}; }
    // the hook points the step before (as fishLineOld)
    constexpr uint32_t kHookOld = 0x1D562E0; // 3 of them
    inline FVector &hookOld(uint8_t *ram, uint32_t i) { return *Ptr<FVector>{ram, kHookOld + i * 0x10}; }
    // the hook points' velocities (as fishLineVel)
    constexpr uint32_t kHookVel = 0x1D56310; // 3 of them
    inline FVector &hookVel(uint8_t *ram, uint32_t i) { return *Ptr<FVector>{ram, kHookVel + i * 0x10}; }
    // the float's points the step before (as fishLineOld)
    constexpr uint32_t kUkiOld = 0x1D56390; // 4 of them
    inline FVector &ukiOld(uint8_t *ram, uint32_t i) { return *Ptr<FVector>{ram, kUkiOld + i * 0x10}; }
    // the float's points' velocities (as fishLineVel; y lifted by the float's buoyancy)
    constexpr uint32_t kUkiVel = 0x1D563D0; // 4 of them
    inline FVector &ukiVel(uint8_t *ram, uint32_t i) { return *Ptr<FVector>{ram, kUkiVel + i * 0x10}; }
    // </view Ukip>

    // <view BuildMapCell>
    // A cell of the random dungeon's 20 x 20 build grid (BUILD_MAP_INFO, 0x4C bytes; buildRandomMap, buildRoom, joinRoom,
    // setStair, mapPartsFilter, GetRoomLinkInfo in src/dunmap.cpp and src/dunwater.cpp; copyMapInfo copies the grid but
    // + 0x04): buildMapDat, the map built, and buildMapWork, joinRoom's copy.
    struct BuildMapCell
    {
        uint32_t kind; // + 0x00: what the cell holds (-1: nothing, which buildRoom requires around a new room; 0x11 from buildRoom for a room's cells)
        uint32_t word04; // + 0x04: read by buildRandomMap, mapPartsFilter, setStair and setUnderDungeonStart (copyMapInfo leaves it)
        uint32_t rooms[16]; // + 0x08: one per room number: buildRoom sets 1 in its room's cells; joinRoom puts the corridor's direction (1, 2, 4 or 8) in the cell at a room's edge
        uint32_t flags; // + 0x48: the cell's bits: joinRoom sets 4 at a corridor's end; mapPartsFilter tests 2 (and its neighbours' 5 and 0x180)
    };
    static_assert(sizeof(BuildMapCell) == 0x4C);
    static_assert(offsetof(BuildMapCell, kind) == 0x0);
    static_assert(offsetof(BuildMapCell, word04) == 0x4);
    static_assert(offsetof(BuildMapCell, rooms) == 0x8);
    static_assert(offsetof(BuildMapCell, flags) == 0x48);
    // buildMapDat: the random map built (row-major, 20 a row)
    constexpr uint32_t kBuildMapDat = 0x1D56DA0; // 400 of them
    inline BuildMapCell &buildMapDat(uint8_t *ram, uint32_t i) { return *Ptr<BuildMapCell>{ram, kBuildMapDat + i * 0x4C}; }
    // buildMapWork: joinRoom's copy of it
    constexpr uint32_t kBuildMapWork = 0x1D5E460; // 400 of them
    inline BuildMapCell &buildMapWork(uint8_t *ram, uint32_t i) { return *Ptr<BuildMapCell>{ram, kBuildMapWork + i * 0x4C}; }
    // </view BuildMapCell>

    // <view RoomRect>
    // A room of the random dungeon (roomStack, 16 bytes each: buildRandomMap places them, joinRoom joins two, setRoomDivid
    // and setRoomObject fill them; src/dunmap.cpp): its cells on the build grid.
    struct RoomRect
    {
        uint32_t x; // + 0x00: its first column (joinRoom measures from one room's to another's)
        uint32_t z; // + 0x04: its first row
        uint32_t width; // + 0x08: its width in cells (joinRoom takes the middle, x + width / 2)
        uint32_t depth; // + 0x0C: its depth in cells
    };
    static_assert(sizeof(RoomRect) == 0x10);
    static_assert(offsetof(RoomRect, x) == 0x0);
    static_assert(offsetof(RoomRect, z) == 0x4);
    static_assert(offsetof(RoomRect, width) == 0x8);
    static_assert(offsetof(RoomRect, depth) == 0xC);
    // roomStack: the random map's rooms
    constexpr uint32_t kRoomStack = 0x1D65B20; // 16 of them
    inline RoomRect &roomStack(uint8_t *ram, uint32_t i) { return *Ptr<RoomRect>{ram, kRoomStack + i * 0x10}; }
    // </view RoomRect>

    // <view TeigiEntry>
    // A dungeon floor definition's entry (argValBuff, 0x90 bytes each: TEIGIAnalyz fills one per definition line, its
    // keyword's numbers and arguments; TEIGIMdsLoad, TEIGIImgLoad and the other TEIGI loaders read them; src/teigi.cpp).
    struct TeigiEntry
    {
        uint32_t values[36]; // + 0x00: the line's values (float bits): a keyword's number (keywords 11 and 12, at + 0x00) or its arguments (checkArg's), by keyword
    };
    static_assert(sizeof(TeigiEntry) == 0x90);
    static_assert(offsetof(TeigiEntry, values) == 0x0);
    // argValBuff: the definition's entries (world().teigiEntry the one being filled)
    constexpr uint32_t kArgValBuff = 0x1D6B620; // 640 of them
    inline TeigiEntry &argValBuff(uint8_t *ram, uint32_t i) { return *Ptr<TeigiEntry>{ram, kArgValBuff + i * 0x90}; }
    // </view TeigiEntry>

    // <view OpDefEntry>
    // An entry of the opening's model definitions (the title overlay's argValBuff, 0x100 bytes each; OPMdsLoad reads one
    // per model: its place, turn and the like as floats; src/opening.cpp).
    struct OpDefEntry
    {
        uint32_t values[64]; // + 0x00: the line's values (float bits), by keyword (OPMdsLoad: + 0x04 to + 0x1C its place, turn and scale)
    };
    static_assert(sizeof(OpDefEntry) == 0x100);
    static_assert(offsetof(OpDefEntry, values) == 0x0);
    // argValBuff (the title overlay's): the opening's definition entries
    constexpr uint32_t kOpArgValBuff = 0x1E12440; // 128 of them, in the title overlay
    inline OpDefEntry &opArgValBuff(uint8_t *ram, uint32_t i) { return *Ptr<OpDefEntry>{ram, kOpArgValBuff + i * 0x100}; }
    // </view OpDefEntry>

    // <view ScanRoomInfoWork>
    // CDungeonMap::GetRoomLinkInfo's scan grid (scanRoomInfoWork, 16 x 16 words, row-major; src/dunmap.cpp).
    struct ScanRoomInfoWork
    {
        uint32_t cells[256]; // + 0x00: the cells' marks: -1 from the start of GetRoomLinkInfo; 9 at the cell it picks (whose build cell's flags get 0x400), 0 and 1 at the neighbours it pairs
    };
    static_assert(sizeof(ScanRoomInfoWork) == 0x400);
    static_assert(offsetof(ScanRoomInfoWork, cells) == 0x0);
    constexpr uint32_t kScanRoomInfoWork = 0x1D569A0;
    inline ScanRoomInfoWork &scanRoomInfoWork(uint8_t *ram) { return *Ptr<ScanRoomInfoWork>{ram, kScanRoomInfoWork}; }
    // </view ScanRoomInfoWork>

    // <view SysCharaSlot>
    // A place on the main menu's character ring (SysChara, 12 bytes each, .data; InitMenuChara sets them, DrawCharaSelect
    // turns them; src/mainmenu.cpp).
    struct SysCharaSlot
    {
        uint8_t chara; // + 0x00: the character at this place (its index)
        uint8_t slot; // + 0x01: its place on the ring counted from the current character's (a signed byte, wrapped into 0..count-1)
        uint8_t gap002[0x2];
        uint32_t x; // + 0x04: its place's x (float bits; DrawCharaSelect: the ring's radius x cos of its angle)
        uint32_t y; // + 0x08: its place's y (float bits; the radius x sin)
    };
    static_assert(sizeof(SysCharaSlot) == 0xC);
    static_assert(offsetof(SysCharaSlot, chara) == 0x0);
    static_assert(offsetof(SysCharaSlot, slot) == 0x1);
    static_assert(offsetof(SysCharaSlot, x) == 0x4);
    static_assert(offsetof(SysCharaSlot, y) == 0x8);
    // SysChara: the ring's places, one per character
    constexpr uint32_t kSysChara = 0x292B50; // 6 of them
    inline SysCharaSlot &sysChara(uint8_t *ram, uint32_t i) { return *Ptr<SysCharaSlot>{ram, kSysChara + i * 0xC}; }
    // </view SysCharaSlot>

    // <view BtShotEffect>
    // A battle shot effect's definition (BT_SHOT_EFFECT, 0x70 bytes: the dungeon overlay's .data from 0x1DC1B60, 0x70
    // apart; MyEffectEntryTbl's, the monsters' through the table at 0x27FA70): CSHOT_EFFECT::Entry, Entry2 and ReEntry
    // keep it (CShotEffect.shotData); Set and Step play its steps, 0 to 3 (src/shotfirebar.cpp).
    struct BtShotEffect
    {
        char name[0x10]; // + 0x00: the model's base name (Entry formats the file names from it)
        uint32_t fixed; // + 0x10: non-zero: Set leaves the part's direction alone (else it aims it at the target, times the step's speed)
        uint32_t faceShot; // + 0x14: non-zero: the model is turned along the shot (LookAtMatrixZ; when no frame is given)
        uint32_t speeds[4]; // + 0x18: each step's speed (float bits; Set and Step scale the direction by it)
        uint32_t radii[4]; // + 0x28: each step's hit radius (float bits; 0 or less: no hit; checkCollision, CCollisionData::Set)
        uint32_t word38; // + 0x38: Set copies it to the effect's per-part word at + 0x9FD0; no reader seen
        uint32_t damage; // + 0x3C: the hit's damage (Set copies it to the part's)
        uint32_t attribute; // + 0x40: the hit's attribute (CCollisionData::Set: the collision entry's attribute)
        uint32_t hitKind; // + 0x44: the hit's kind (the collision entry's + 0x4C; 3: a knock-back along the shot)
        uint32_t targetMask; // + 0x48: what it hits (the collision entry's targetMask; checkCollision's, SetBombEffect's)
        uint16_t motions[4]; // + 0x4C: each step's motion number (int16; -1 ends the steps)
        uint16_t endAction; // + 0x54: what the end does (int16; 100: a bomb, SetBombEffect)
        uint8_t gap56[0x2];
        uint32_t bombScale; // + 0x58: the bomb's scale (float bits; SetBombEffect's)
        uint32_t bombDamage; // + 0x5C: the bomb's damage (SetBombEffect's, on to CCollisionData::Set)
        uint32_t sounds[4]; // + 0x60: each step's sound (SndSePlay; -1 none; not when the part's noSound is set)
    };
    static_assert(sizeof(BtShotEffect) == 0x70);
    static_assert(offsetof(BtShotEffect, name) == 0x0);
    static_assert(offsetof(BtShotEffect, fixed) == 0x10);
    static_assert(offsetof(BtShotEffect, faceShot) == 0x14);
    static_assert(offsetof(BtShotEffect, speeds) == 0x18);
    static_assert(offsetof(BtShotEffect, radii) == 0x28);
    static_assert(offsetof(BtShotEffect, word38) == 0x38);
    static_assert(offsetof(BtShotEffect, damage) == 0x3C);
    static_assert(offsetof(BtShotEffect, attribute) == 0x40);
    static_assert(offsetof(BtShotEffect, hitKind) == 0x44);
    static_assert(offsetof(BtShotEffect, targetMask) == 0x48);
    static_assert(offsetof(BtShotEffect, motions) == 0x4C);
    static_assert(offsetof(BtShotEffect, endAction) == 0x54);
    static_assert(offsetof(BtShotEffect, bombScale) == 0x58);
    static_assert(offsetof(BtShotEffect, bombDamage) == 0x5C);
    static_assert(offsetof(BtShotEffect, sounds) == 0x60);
    // </view BtShotEffect>

    // <view CDungeonParts>
    // A dungeon map part (CDungeonParts: a room or corridor piece's frames, direction, sub-parts and heal zone; 0x1D0 bytes each in the dungeon map; src/mapobject.cpp): a typed view.
    struct CDungeonParts
    {
        uint16_t half000; // + 0x00: DrawMiniMap adds it to the cell's + 0x04 for the minimap's index
        uint8_t gap002[0x2];
        uint32_t extraFrame; // + 0x04: a further frame GetSearchFrame searches, after the others (CFrame *)
        uint16_t half008; // + 0x8: set by TEIGIMdsLoad with extraFrame: a float of its table (fptosi) made a half
        uint8_t gap00A[0x2];
        uint32_t mainFrame; // + 0x0C: the part's main frame (CFrame *)
        uint16_t mainTurns; // + 0x10: the main frame's quarter turns (int16)
        uint16_t pointCount; // + 0x12: the points set (int16, up to 6): TEIGIMdsLoad adds one (its place a vector at + 0x20 + 16 i, a byte 2 at + 0x80 + i); DrawFire, DrawFireFreeStyle and DrawRaster loop over them
        uint8_t gap014[0xC];
        FVector points[6]; // + 0x20: the points' places (TEIGIMdsLoad sets the next, pointCount of them; DrawFire, DrawFireFreeStyle and DrawRaster draw there)
        uint8_t pointKinds[6]; // + 0x80: the points' kinds (byte; TEIGIMdsLoad puts 2)
        uint8_t gap086[0xA];
        uint32_t waterSet; // + 0x90: 1 once TEIGIMdsLoad has set the part's water box (+ 0xA0 on); CheckHealingWater takes the part while it is set
        uint8_t gap094[0xC];
        FVector waterCorners[4]; // + 0xA0: the water box's four corners (TEIGIMdsLoad copies them in; CheckHealingWater tests the place against the first's x, y, z and the fourth's x, z)
        uint32_t waterR; // + 0xE0: a colour's red (TEIGIMdsLoad: the definition's float made a byte)
        uint32_t waterG; // + 0xE4: its green (as waterR)
        uint32_t waterB; // + 0xE8: its blue (as waterR)
        uint32_t wordEC; // + 0xEC: 0 from TEIGIMdsLoad, with the colour
        uint32_t posX; // + 0xF0: the part's place's x (float bits; DrawMap and DrawMapCalc: 160 x the cell's column)
        uint32_t posY; // + 0xF4: its y (float bits; 0)
        uint32_t posZ; // + 0xF8: its z (float bits; 160 x the cell's row)
        uint32_t posW; // + 0xFC: its w (float bits; 1.0)
        uint16_t turns; // + 0x100: the part's direction in quarter turns (int16)
        uint8_t gap102[0xE];
        FVector subOffsets[6]; // + 0x110: the sub-parts' offsets from the part's position (float bits; TEIGIMdsLoad sets one per sub-part, its table's place x 10; DrawCalc adds the first to the main frame's)
        uint32_t subTurns[6]; // + 0x170: the sub-parts' extra quarter turns (float bits; DrawCalc turns the main frame by the first; initalize clears them)
        uint8_t gap188[0x8];
        FVector healZonePos; // + 0x190: the heal zone's centre (SetHealZone's vector)
        uint32_t healZoneWidth; // + 0x1A0: the heal zone's size along x (float bits; centred on healZonePos)
        uint32_t healZoneDepth; // + 0x1A4: the heal zone's size along z (float bits)
        uint32_t hasHealZone; // + 0x1A8: flag: the part has a heal zone (SetHealZone sets 1; CheckHealZone reads it)
        uint8_t gap1AC[0x4];
        uint32_t subFrames[6]; // + 0x1B0: the sub-parts' frames (CFrame *; TEIGIMdsLoad's LoadMDSFile results; initalize clears them): the dungeon map's parts end at the first whose first is 0 (DrawMapCalc, DrawMapFreeStyle, SetupEvent, setCollisionData, autoCamTrial, MoveChara)
        uint8_t gap1C8[0x8];
    };
    static_assert(sizeof(CDungeonParts) == 0x1D0);
    static_assert(offsetof(CDungeonParts, pointCount) == 0x12);
    static_assert(offsetof(CDungeonParts, half008) == 0x8);
    static_assert(offsetof(CDungeonParts, extraFrame) == 0x4);
    static_assert(offsetof(CDungeonParts, mainFrame) == 0xC);
    static_assert(offsetof(CDungeonParts, mainTurns) == 0x10);
    static_assert(offsetof(CDungeonParts, turns) == 0x100);
    static_assert(offsetof(CDungeonParts, subOffsets) == 0x110);
    static_assert(offsetof(CDungeonParts, subTurns) == 0x170);
    static_assert(offsetof(CDungeonParts, healZonePos) == 0x190);
    static_assert(offsetof(CDungeonParts, healZoneWidth) == 0x1A0);
    static_assert(offsetof(CDungeonParts, subFrames) == 0x1B0);
    static_assert(offsetof(CDungeonParts, healZoneDepth) == 0x1A4);
    static_assert(offsetof(CDungeonParts, hasHealZone) == 0x1A8);
    static_assert(offsetof(CDungeonParts, half000) == 0x0);
    static_assert(offsetof(CDungeonParts, points) == 0x20);
    static_assert(offsetof(CDungeonParts, pointKinds) == 0x80);
    static_assert(offsetof(CDungeonParts, waterSet) == 0x90);
    static_assert(offsetof(CDungeonParts, waterCorners) == 0xA0);
    static_assert(offsetof(CDungeonParts, waterR) == 0xE0);
    static_assert(offsetof(CDungeonParts, waterG) == 0xE4);
    static_assert(offsetof(CDungeonParts, waterB) == 0xE8);
    static_assert(offsetof(CDungeonParts, wordEC) == 0xEC);
    static_assert(offsetof(CDungeonParts, posX) == 0xF0);
    static_assert(offsetof(CDungeonParts, posY) == 0xF4);
    static_assert(offsetof(CDungeonParts, posZ) == 0xF8);
    static_assert(offsetof(CDungeonParts, posW) == 0xFC);
    // </view CDungeonParts>

    // A dungeon map's event (0x50 bytes; DngMap's 48 from + 0x8D50: buildEventData, SetTreasureBox and SetAtraBoll take a
    // free one, GetActiveIvent finds the one near a place): a typed view.
    struct DngEvent
    {
        uint32_t cellX; // + 0x00: the place's x made an int (fptosi; SetTreasureBox)
        uint32_t cellZ; // + 0x04: the place's z made an int (fptosi; SetTreasureBox)
        uint32_t kind; // + 0x08: -1 = free (initalize, BtCleatRandomMap: the setters take the first such; GetActiveIvent skips it), 2 a treasure box, 3 an Atla ball
        uint32_t word0C; // + 0xC: cleared by the setters (SetTreasureBox, SetAtraBoll, SetMimicEvent, buildEventData)
        uint32_t posX; // + 0x10: the place's x (float bits; a vector at + 0x10: GetActiveIvent's DistVector)
        uint32_t posY; // + 0x14: the place's y (float bits)
        uint32_t posZ; // + 0x18: the place's z (float bits)
        uint8_t gap01C[0x8];
        uint32_t radius; // + 0x24: the reach (float bits; 8 for a box, 13 for an Atla ball): GetActiveIvent takes the event within it
        uint32_t index; // + 0x28: the treasure box's or Atla ball's index (the count when it was set; MoveChara opens that box, BtAtraGetShort_Loop takes that ball)
        uint32_t word2C; // + 0x2C: cleared by initalize, initSubmap and buildRandomMap
        uint8_t gap030[0x20];
    };
    static_assert(sizeof(DngEvent) == 0x50);
    static_assert(offsetof(DngEvent, word2C) == 0x2C);
    static_assert(offsetof(DngEvent, word0C) == 0xC);
    static_assert(offsetof(DngEvent, cellX) == 0x0);
    static_assert(offsetof(DngEvent, cellZ) == 0x4);
    static_assert(offsetof(DngEvent, kind) == 0x8);
    static_assert(offsetof(DngEvent, posX) == 0x10);
    static_assert(offsetof(DngEvent, posY) == 0x14);
    static_assert(offsetof(DngEvent, posZ) == 0x18);
    static_assert(offsetof(DngEvent, radius) == 0x24);
    static_assert(offsetof(DngEvent, index) == 0x28);
    // A dungeon map's cell (0x10 bytes; DngMap's 400, a 20 x 20 grid, from + 0x9C50): a typed view.
    struct DngCell
    {
        uint32_t part; // + 0x00: the map part on the cell (its index in the parts from + 0x490, 0x1D0 bytes each; -1 = none: initalize; DrawMiniMap draws the part's shape)
        uint32_t word04; // + 0x4: set by buildRandomMap; DrawMiniMap adds it to the part's half000 and keeps the low 3 bits for the shape it draws
        uint32_t word08; // + 0x8: set by initalize and initSubmap
        uint32_t word0C; // + 0xC: cleared by initalize and initSubmap
    };
    static_assert(sizeof(DngCell) == 0x10);
    static_assert(offsetof(DngCell, part) == 0x0);
    static_assert(offsetof(DngCell, word04) == 0x4);
    static_assert(offsetof(DngCell, word08) == 0x8);
    static_assert(offsetof(DngCell, word0C) == 0xC);
    static_assert(offsetof(DngCell, word08) == 0x8);
    static_assert(offsetof(DngCell, word04) == 0x4);
    static_assert(offsetof(DngCell, part) == 0x0);
    // A random floor's room (0x10 bytes; DngMap's 16 from + 0xB550, roomCount of them): a typed view.
    struct DngRoom
    {
        uint32_t x; // + 0x00: the room's first cell column (checkMask: a place is in the room from x to x + width)
        uint32_t y; // + 0x04: the room's first cell row
        uint32_t width; // + 0x08: the room's cells across
        uint32_t height; // + 0x0C: the room's cells down
    };
    static_assert(sizeof(DngRoom) == 0x10);
    static_assert(offsetof(DngRoom, x) == 0x0);
    static_assert(offsetof(DngRoom, y) == 0x4);
    static_assert(offsetof(DngRoom, width) == 0x8);
    static_assert(offsetof(DngRoom, height) == 0xC);
    // A dungeon map's treasure box (0x40 bytes; DngMap's 24 from + 0xB660; SetTreasureBox sets the first free one): a typed view.
    struct DngTreasureBox
    {
        uint32_t used; // + 0x00: 1 while the box is set (SetTreasureBox takes one at 0; cleared by initalize and when the box is opened, MoveChara)
        uint8_t gap004[0xC];
        uint32_t posX; // + 0x10: the box's x (float bits; a vector at + 0x10, SetTreasureBox's place; DrawMiniMap marks it)
        uint32_t posY; // + 0x14: the box's y (float bits)
        uint32_t posZ; // + 0x18: the box's z (float bits)
        uint8_t gap01C[0x4];
        uint32_t unit; // + 0x20: a monster unit (SetTreasureBox's second int; 0..16, else none): opening the box sets that unit's slot + 0xD4 to 1 (MoveChara)
        uint32_t closed; // + 0x24: 1 from SetTreasureBox, cleared by the script's SET_IBOX_FINISH: DrawMiniMap marks the box while it is set
        uint32_t type; // + 0x28: the box's type (SetTreasureBox's third int; 0 or 1: picks the ibox_ or iboxs_ models)
        uint32_t angle; // + 0x2C: the box's angle (float bits; 0 from SetTreasureBox; the script's SET_IBOX_ANGLE sets it, SET_IBOX_FINISH -30)
        uint32_t itemTrap; // + 0x30: the box's item or trap (SetTreasureBox's fourth int; the script's GET_ITEM_TRAPID returns it, RESET_ITEM_TRAP clears it)
        uint8_t gap034[0xC];
    };
    static_assert(sizeof(DngTreasureBox) == 0x40);
    static_assert(offsetof(DngTreasureBox, used) == 0x0);
    static_assert(offsetof(DngTreasureBox, posX) == 0x10);
    static_assert(offsetof(DngTreasureBox, posY) == 0x14);
    static_assert(offsetof(DngTreasureBox, posZ) == 0x18);
    static_assert(offsetof(DngTreasureBox, unit) == 0x20);
    static_assert(offsetof(DngTreasureBox, closed) == 0x24);
    static_assert(offsetof(DngTreasureBox, type) == 0x28);
    static_assert(offsetof(DngTreasureBox, angle) == 0x2C);
    static_assert(offsetof(DngTreasureBox, itemTrap) == 0x30);
    // A dungeon map's Atla ball (0x20 bytes; DngMap's 8 from + 0xBC80, atlaBallCount of them; buildEventData sets them): a typed view.
    struct DngAtlaBall
    {
        uint32_t posX; // + 0x00: the ball's x (float bits; a vector at + 0x00: DrawAtraBoll draws the ball there when it is near)
        uint32_t posY; // + 0x04: the ball's y (float bits; DrawAtraBoll adds the sine of the bob to it)
        uint32_t posZ; // + 0x08: the ball's z (float bits)
        uint8_t gap00C[0x4];
        uint32_t atlaNo; // + 0x10: the ball's Atla number (SetAtraBoll's int, buildEventData's; -1 none): MoveChara looks it up in the dungeon's Atla table (the dungeon status' 12-byte entries from + 0x2078) for getAtraToSaveData
        uint32_t active; // + 0x14: 1 from buildEventData (cleared by initalize): CheckAtra, CreateCollision, DrawAtraBoll and DrawMiniMap take the ball while it is set
        uint32_t bob; // + 0x18: the bob's angle (float bits; 0 from buildEventData): DrawAtraBoll adds its sine to the height and moves it on, back to 0 past 360
        uint8_t gap01C[0x4];
    };
    static_assert(sizeof(DngAtlaBall) == 0x20);
    static_assert(offsetof(DngAtlaBall, atlaNo) == 0x10);
    static_assert(offsetof(DngAtlaBall, posX) == 0x0);
    static_assert(offsetof(DngAtlaBall, posY) == 0x4);
    static_assert(offsetof(DngAtlaBall, posZ) == 0x8);
    static_assert(offsetof(DngAtlaBall, active) == 0x14);
    static_assert(offsetof(DngAtlaBall, bob) == 0x18);
    // A dungeon map's NPC (0x1330 bytes; DngMap's 4 from + 0xBDF0: a character, then its draw reservations): a typed view.
    struct DngNpc
    {
        CCharacter chara; // + 0x00: the NPC's character (initalize calls its vtable's + 0xC4 entry; NPCSetMotion sets its motion; the script's SET_NPC_ON_OFF its root frame)
        uint8_t gap11B0[0x20];
        uint32_t word11D0; // + 0x11D0: DrawMap and DrawMapFreeStyle compare it with a word they hold and go on with the NPC when the two agree
        uint32_t setUp; // + 0x11D4: set once SetNPC has set the NPC up (SetNPC does nothing while it is set; cleared by initalize): StepNPC and ReservNPC_Draw take the NPC while it is set
        uint32_t on; // + 0x11D8: the script's switch (SET_NPC_ON_OFF's second int, while the NPC has a root frame): StepNPC and ReservNPC_Draw take the NPC only while it is set
        uint32_t word11DC; // + 0x11DC: StepNPC steps the character (its vtable's + 8 entry) only while it is not -1
        uint8_t gap11E0[0x140];
        uint32_t drawCount; // + 0x1320: the draws reserved this frame (ReservNPC_Draw adds one, its place in the vectors from + 0x11E0; ClearNPC_Cash clears it; DrawNPCDraw draws them)
        uint8_t gap1324[0xC];
    };
    static_assert(sizeof(DngNpc) == 0x1330);
    static_assert(offsetof(DngNpc, word11DC) == 0x11DC);
    static_assert(offsetof(DngNpc, on) == 0x11D8);
    static_assert(offsetof(DngNpc, word11D0) == 0x11D0);
    static_assert(offsetof(DngNpc, chara) == 0x0);
    static_assert(offsetof(DngNpc, setUp) == 0x11D4);
    static_assert(offsetof(DngNpc, drawCount) == 0x1320);
    // A dungeon map's trap circle (MAP_TRAP_CIRCLE, 0x20 bytes; DngMap's 3 from + 0x10AB0): a typed view.
    struct DngTrapCircle
    {
        uint32_t posX; // + 0x00: the circle's x (float bits; a vector at + 0x00, SetupTrapCircle's place: CheckTrapCircle's DistVector)
        uint32_t posY; // + 0x04: the circle's y (float bits)
        uint32_t posZ; // + 0x08: the circle's z (float bits; DrawMiniMap marks the circle at x, z)
        uint8_t gap00C[0x4];
        uint32_t active; // + 0x10: 1 once SetupTrapCircle sets the circle up (it takes the first at 0; cleared by initTrapCircle): checked, drawn and marked while set
        uint32_t kind; // + 0x14: a random 0..9 (SetupTrapCircle)
        uint32_t angle; // + 0x18: an angle (float bits; cleared by SetupTrapCircle): DrawTrapCircle draws the circle by its sin
        uint8_t gap01C[0x4];
    };
    static_assert(sizeof(DngTrapCircle) == 0x20);
    static_assert(offsetof(DngTrapCircle, angle) == 0x18);
    static_assert(offsetof(DngTrapCircle, posX) == 0x0);
    static_assert(offsetof(DngTrapCircle, posY) == 0x4);
    static_assert(offsetof(DngTrapCircle, posZ) == 0x8);
    static_assert(offsetof(DngTrapCircle, active) == 0x10);
    static_assert(offsetof(DngTrapCircle, kind) == 0x14);
    // A random floor's room link (0x18 bytes; DngMap's 4 from + 0xBD8C: GetRoomLinkInfo picks a cell and sets a treasure box there): a typed view.
    struct DngRoomLink
    {
        uint32_t cellX; // + 0x00: the picked cell's column (GetRoomLinkInfo; the cell grids index it with cellZ, 16 or 20 a row)
        uint32_t cellZ; // + 0x04: the picked cell's row (GetRoomLinkInfo): GetRoomLinkInfo sets that DngMap cell's part once the treasure box is set
        uint32_t boxCellX; // + 0x08: the treasure box's x in cells (float bits: (x + 80) / 160; GetRoomLinkInfo after SetTreasureBox)
        uint32_t boxCellZ; // + 0x0C: the treasure box's z in cells (float bits: (z + 80) / 160)
        uint32_t boxSet; // + 0x10: cleared for all 4 when GetRoomLinkInfo starts, 1 once it has set the treasure box
        uint32_t word14; // + 0x14: cleared by GetRoomLinkInfo
    };
    static_assert(sizeof(DngRoomLink) == 0x18);
    static_assert(offsetof(DngRoomLink, cellX) == 0x0);
    static_assert(offsetof(DngRoomLink, cellZ) == 0x4);
    static_assert(offsetof(DngRoomLink, boxCellX) == 0x8);
    static_assert(offsetof(DngRoomLink, boxCellZ) == 0xC);
    static_assert(offsetof(DngRoomLink, boxSet) == 0x10);
    static_assert(offsetof(DngRoomLink, word14) == 0x14);
    // <view DngMap>
    // The dungeon map record (DngMap, 68368 bytes: MainDungeonMap at 0x1DC4BE0 and UraDungeonMap at 0x1DD56F0 in .bss; src/dunmain.cpp BtCleatRandomMap, BtCleatFreeMap): a typed view.
    struct DngMap
    {
        uint32_t word00; // + 0x00: copied by BtCleatRandomMap's assignment of the map; no routine reads it through the map's pointer
        uint32_t word04; // + 0x04: copied by the map's assignment, as word00
        uint32_t roomsSeen[16]; // + 0x8: the rooms marked on the minimap (checkMask sets one the first time the player stands in it and marks its cells in cellMarks; FlushCheckMask clears them)
        uint8_t gap048[0x28];
        uint32_t fireX; // + 0x70: the fire's x (float bits; the position, 4 floats, of the CFireOmni at + 0x50 (its + 0x20): DrawFire, DrawFireFreeStyle and DrawRaster set it to 10 x the place they work out before CFireOmni::DrawFire / DrawRaster)
        uint32_t fireY; // + 0x74: the fire's y (float bits; as fireX)
        uint32_t fireZ; // + 0x78: the fire's z (float bits; as fireX)
        uint32_t fireW; // + 0x7C: the fire position's fourth float (1.0, set with fireX)
        uint8_t gap080[0x330];
        uint32_t viewLevel; // + 0x3B0: the view level (float bits; TEIGI_VIEW_LEVEL sets it, GameInit too)
        uint32_t bgModelCount; // + 0x3B4: the BG models loaded (TEIGI_BG_MODEL: up to 6, their frames from + 0x478)
        uint32_t dummyModelCount; // + 0x3B8: the dummy models loaded (TEIGI_DUMMY_MODEL: up to 3, their frames: dummyModels)
        uint8_t gap3BC[0x4];
        FVector dummyPlaces[8]; // + 0x3C0: the dummy models' places (buildDummyModel copies each from the floor's cells)
        uint32_t dummyKinds[8]; // + 0x440: which dummy model each draws (an index into dummyModels; buildDummyModel)
        uint32_t dummyCount; // + 0x460: the dummy models placed (buildDummyModel adds one, up to 8; DrawDummyModel draws them near the camera; 0 when the map is set up)
        uint32_t gateKeyNo; // + 0x464: the floor's gate key's number (_GET_GATEKEY_NO)
        uint32_t randomSeed; // + 0x468: the random floor's seed (srand's argument; the debug page prints it)
        uint32_t dummyModels[3]; // + 0x46C: the dummy models' frames (TEIGI_DUMMY_MODEL: dummyModelCount of them)
        uint32_t bgModels[6]; // + 0x478: the BG models' frames (cleared by initalize; DrawBGModel draws them, bgModelCount of them)
        CDungeonParts parts[72]; // + 0x490: the floor's map parts (a cell's part indexes them: DrawMiniMap, CheckHealingWater)
        uint32_t cellMarks[400]; // + 0x8710: the 20 x 20 cells' minimap marks (FlushCheckMask and initalize clear them; DrawMiniMap reads each cell's)
        DngEvent events[48]; // + 0x8D50: the floor's events (treasure boxes, Atla balls)
        DngCell cells[400]; // + 0x9C50: the floor's 20 x 20 cells
        DngRoom rooms[16]; // + 0xB550: the random floor's rooms
        uint32_t roomCount; // + 0xB650: the random floor's rooms (buildRandomMap: randomMapCount; their x, y, width, height from + 0xB550, 16 bytes each, up to 16)
        uint8_t gapB654[0xC];
        DngTreasureBox treasureBoxes[24]; // + 0xB660: the treasure boxes
        uint32_t treasureBoxCount; // + 0xBC60: the treasure boxes set (SetTreasureBox adds one; up to 24 from + 0xB660, 0x40 bytes each)
        uint32_t treasureBoxTop0; // + 0xBC64: ibox_t.mds's frame: a type-0 box's top, drawn at the box + (0, 8, -5) turned by the box's angle (DrawItemBox)
        uint32_t treasureBoxModel0; // + 0xBC68: ibox_0.mds's frame: a type-0 box, drawn at the box's place (BtMapJumpLoad loads it, DrawItemBox)
        uint32_t treasureBoxCollision; // + 0xBC6C: ibox_a.mds's collision frame: set at each box for its polygons (setCollisionData, MoveChara), for both box types
        uint32_t treasureBoxTop1; // + 0xBC70: iboxs_t.mds's frame: a type-1 box's top, drawn at the box + (0, 3, -3) turned by the box's angle
        uint32_t treasureBoxModel1; // + 0xBC74: iboxs_0.mds's frame: a type-1 box, drawn at the box's place
        uint32_t treasureBoxCollision1; // + 0xBC78: iboxs_a.mds's collision frame (BtMapJumpLoad); nothing reads it: both box types collide with + 0xBC6C
        uint32_t nearWaterModel; // + 0xBC7C: a frame DrawWater draws at the nearest water cell (160 x column, 0, 160 x row) when its water + 0x5C is set; only ever cleared (initalize, initSubmap)
        DngAtlaBall atlaBalls[8]; // + 0xBC80: the Atla balls
        uint32_t atlaBallCount; // + 0xBD80: the Atla balls set (SetAtraBoll adds one; their place, flag and turn from + 0xBC80, 32 bytes each)
        uint32_t atlaBallModel; // + 0xBD84: dun/etc/atr.mds's frame (LoadData): every Atla ball drawn with it, bobbing by a sine (DrawAtraBoll)
        uint32_t atlaBallCollision; // + 0xBD88: dun/etc/atrcol.mds's collision frame (LoadData): set at each Atla ball within 400 for its polygons (CreateCollision)
        DngRoomLink roomLinks[4]; // + 0xBD8C: the random floor's room links (GetRoomLinkInfo; buildRandomMap, BtCleatRandomMap and DebugInfomationIF clear their boxSet too)
        uint32_t mapNumber; // + 0xBDEC: the dungeon's map number (set from the script; passed to buildEventData, DrawMapCalc and SetupEvent)
        DngNpc npcs[4]; // + 0xBDF0: the floor's NPCs (SetNPC, StepNPC, NPCSetMotion take one by its index)
        DngTrapCircle trapCircles[3]; // + 0x10AB0: the trap circles
    };
    static_assert(sizeof(DngMap) == 0x10B10);
    static_assert(offsetof(DngMap, roomsSeen) == 0x8);
    static_assert(offsetof(DngMap, word00) == 0x0);
    static_assert(offsetof(DngMap, word04) == 0x4);
    static_assert(offsetof(DngMap, fireX) == 0x70);
    static_assert(offsetof(DngMap, fireY) == 0x74);
    static_assert(offsetof(DngMap, fireZ) == 0x78);
    static_assert(offsetof(DngMap, fireW) == 0x7C);
    static_assert(offsetof(DngMap, viewLevel) == 0x3B0);
    static_assert(offsetof(DngMap, bgModelCount) == 0x3B4);
    static_assert(offsetof(DngMap, dummyModelCount) == 0x3B8);
    static_assert(offsetof(DngMap, dummyPlaces) == 0x3C0);
    static_assert(offsetof(DngMap, dummyKinds) == 0x440);
    static_assert(offsetof(DngMap, dummyCount) == 0x460);
    static_assert(offsetof(DngMap, gateKeyNo) == 0x464);
    static_assert(offsetof(DngMap, randomSeed) == 0x468);
    static_assert(offsetof(DngMap, dummyModels) == 0x46C);
    static_assert(offsetof(DngMap, bgModels) == 0x478);
    static_assert(offsetof(DngMap, parts) == 0x490);
    static_assert(offsetof(DngMap, cellMarks) == 0x8710);
    static_assert(offsetof(DngMap, events) == 0x8D50);
    static_assert(offsetof(DngMap, cells) == 0x9C50);
    static_assert(offsetof(DngMap, rooms) == 0xB550);
    static_assert(offsetof(DngMap, treasureBoxes) == 0xB660);
    static_assert(offsetof(DngMap, atlaBalls) == 0xBC80);
    static_assert(offsetof(DngMap, npcs) == 0xBDF0);
    static_assert(offsetof(DngMap, trapCircles) == 0x10AB0);
    static_assert(offsetof(DngMap, roomCount) == 0xB650);
    static_assert(offsetof(DngMap, treasureBoxCount) == 0xBC60);
    static_assert(offsetof(DngMap, treasureBoxTop0) == 0xBC64);
    static_assert(offsetof(DngMap, treasureBoxModel0) == 0xBC68);
    static_assert(offsetof(DngMap, treasureBoxCollision) == 0xBC6C);
    static_assert(offsetof(DngMap, treasureBoxTop1) == 0xBC70);
    static_assert(offsetof(DngMap, treasureBoxModel1) == 0xBC74);
    static_assert(offsetof(DngMap, treasureBoxCollision1) == 0xBC78);
    static_assert(offsetof(DngMap, nearWaterModel) == 0xBC7C);
    static_assert(offsetof(DngMap, atlaBallCount) == 0xBD80);
    static_assert(offsetof(DngMap, atlaBallModel) == 0xBD84);
    static_assert(offsetof(DngMap, atlaBallCollision) == 0xBD88);
    static_assert(offsetof(DngMap, roomLinks) == 0xBD8C);
    static_assert(offsetof(DngMap, mapNumber) == 0xBDEC);
    // DngMap by its fields, each looked up on its own: an object across a native region's end (above).
    struct DngMapFields
    {
        uint32_t &word00;
        uint32_t &word04;
        uint32_t &fireX;
        uint32_t &fireY;
        uint32_t &fireZ;
        uint32_t &fireW;
        uint32_t &viewLevel;
        uint32_t &bgModelCount;
        uint32_t &dummyModelCount;
        uint32_t &dummyCount;
        uint32_t &gateKeyNo;
        uint32_t &randomSeed;
        uint32_t &dummyModel0; // (dummyModels[0], [1], [2]: an array has no reference here)
        uint32_t &dummyModel1;
        uint32_t &dummyModel2;
        uint32_t &roomCount;
        uint32_t &treasureBoxCount;
        uint32_t &treasureBoxTop0;
        uint32_t &treasureBoxModel0;
        uint32_t &treasureBoxCollision;
        uint32_t &treasureBoxTop1;
        uint32_t &treasureBoxModel1;
        uint32_t &treasureBoxCollision1;
        uint32_t &nearWaterModel;
        uint32_t &atlaBallCount;
        uint32_t &atlaBallModel;
        uint32_t &atlaBallCollision;
        uint32_t &mapNumber;
    };
    // the current floor's map, built by BtCleatRandomMap and BtCleatFreeMap and used as the current map (nowDngMap) while playing
    constexpr uint32_t kMainDungeonMap = 0x1DC4BE0; // in the dungeon overlay
    inline DngMapFields mainDungeonMap(uint8_t *ram)
    {
        const uint32_t o = kMainDungeonMap;
        if (uint8_t *p = viewWhole(ram, o, 0x10B10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x70), *reinterpret_cast<uint32_t *>(p + 0x74), *reinterpret_cast<uint32_t *>(p + 0x78), *reinterpret_cast<uint32_t *>(p + 0x7C), *reinterpret_cast<uint32_t *>(p + 0x3B0), *reinterpret_cast<uint32_t *>(p + 0x3B4), *reinterpret_cast<uint32_t *>(p + 0x3B8), *reinterpret_cast<uint32_t *>(p + 0x460), *reinterpret_cast<uint32_t *>(p + 0x464), *reinterpret_cast<uint32_t *>(p + 0x468), *reinterpret_cast<uint32_t *>(p + 0x46c), *reinterpret_cast<uint32_t *>(p + 0x470), *reinterpret_cast<uint32_t *>(p + 0x474), *reinterpret_cast<uint32_t *>(p + 0xB650), *reinterpret_cast<uint32_t *>(p + 0xBC60), *reinterpret_cast<uint32_t *>(p + 0xBC64), *reinterpret_cast<uint32_t *>(p + 0xBC68), *reinterpret_cast<uint32_t *>(p + 0xBC6C), *reinterpret_cast<uint32_t *>(p + 0xBC70), *reinterpret_cast<uint32_t *>(p + 0xBC74), *reinterpret_cast<uint32_t *>(p + 0xBC78), *reinterpret_cast<uint32_t *>(p + 0xBC7C), *reinterpret_cast<uint32_t *>(p + 0xBD80), *reinterpret_cast<uint32_t *>(p + 0xBD84), *reinterpret_cast<uint32_t *>(p + 0xBD88), *reinterpret_cast<uint32_t *>(p + 0xBDEC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x70}, *Ptr<uint32_t>{ram, o + 0x74}, *Ptr<uint32_t>{ram, o + 0x78}, *Ptr<uint32_t>{ram, o + 0x7C}, *Ptr<uint32_t>{ram, o + 0x3B0}, *Ptr<uint32_t>{ram, o + 0x3B4}, *Ptr<uint32_t>{ram, o + 0x3B8}, *Ptr<uint32_t>{ram, o + 0x460}, *Ptr<uint32_t>{ram, o + 0x464}, *Ptr<uint32_t>{ram, o + 0x468}, *Ptr<uint32_t>{ram, o + 0x46c}, *Ptr<uint32_t>{ram, o + 0x470}, *Ptr<uint32_t>{ram, o + 0x474}, *Ptr<uint32_t>{ram, o + 0xB650}, *Ptr<uint32_t>{ram, o + 0xBC60}, *Ptr<uint32_t>{ram, o + 0xBC64}, *Ptr<uint32_t>{ram, o + 0xBC68}, *Ptr<uint32_t>{ram, o + 0xBC6C}, *Ptr<uint32_t>{ram, o + 0xBC70}, *Ptr<uint32_t>{ram, o + 0xBC74}, *Ptr<uint32_t>{ram, o + 0xBC78}, *Ptr<uint32_t>{ram, o + 0xBC7C}, *Ptr<uint32_t>{ram, o + 0xBD80}, *Ptr<uint32_t>{ram, o + 0xBD84}, *Ptr<uint32_t>{ram, o + 0xBD88}, *Ptr<uint32_t>{ram, o + 0xBDEC}};
    }
    // the ura (back) dungeon's map: a field-by-field copy of the main map made by BtCleatRandomMap, then rebuilt with its own events
    constexpr uint32_t kUraDungeonMap = 0x1DD56F0; // in the dungeon overlay
    inline DngMap &uraDungeonMap(uint8_t *ram) { return *Ptr<DngMap>{ram, kUraDungeonMap}; }
    // </view DngMap>

    // <view ObjAnimeSeq>
    // The map objects' animation sequences (OBJ_ANIME_SEQ, 144 bytes; src/objanime.cpp plays them: the value at + 0x50 applied to the frame at + 0x60): the opening's windmill (2), door and torches (12), in the title overlay: a typed view.
    struct ObjAnimeSeq
    {
        uint8_t frameName; // + 0x00: the animated frame's name's first byte (a C string, strcpy'd from EPARTS_FUNC_DATA + 0x30; InitObjAnime looks it up with CFrame::SearchFrame; empty: none)
        uint8_t gap001[0xF];
        uint32_t type; // + 0x10: the sequence's type: 0 a rotation, 1 the position, 2 the scale, 3 the matrix vector (< 0 off; -1 from Initialize)
        uint32_t mode; // + 0x14: how the value moves (0 by speed, 1 wrapping, 2 bouncing, 3 to the end, 4..7 random; InitObjAnime: the parts function data's + 0x44 as an int)
        uint8_t gap018[0x8];
        uint32_t start[4]; // + 0x20: the start (float bits): x, y, z (w unused; the axes indexed by 4 each)
        uint32_t end[4]; // + 0x30: the end (float bits): x, y, z (w unused; the axes indexed by 4 each)
        uint32_t speed[4]; // + 0x40: the speed per frame (float bits): x, y, z (w unused; the axes indexed by 4 each)
        uint32_t value[4]; // + 0x50: the value now (float bits; moved from the start toward the end by the mode, applied to the frames): x, y, z (w unused; the axes indexed by 4 each)
        uint32_t frames[10]; // + 0x60: the frames it moves (CFrame pointers; 0 none): the first's position, scale and rotation go to the others
        uint32_t word88; // + 0x88: InitObjAnime copies a parts function's map flag here (EPARTS_FUNC_DATA + 0x24; 0 from Initialize); MainEditMode reads it
        uint8_t gap08C[0x4];
    };
    static_assert(sizeof(ObjAnimeSeq) == 0x90);
    static_assert(offsetof(ObjAnimeSeq, frameName) == 0x0);
    static_assert(offsetof(ObjAnimeSeq, type) == 0x10);
    static_assert(offsetof(ObjAnimeSeq, mode) == 0x14);
    static_assert(offsetof(ObjAnimeSeq, start) == 0x20);
    static_assert(offsetof(ObjAnimeSeq, end) == 0x30);
    static_assert(offsetof(ObjAnimeSeq, speed) == 0x40);
    static_assert(offsetof(ObjAnimeSeq, value) == 0x50);
    static_assert(offsetof(ObjAnimeSeq, frames) == 0x60);
    static_assert(offsetof(ObjAnimeSeq, word88) == 0x88);
    // the opening's windmill, its two sequences
    constexpr uint32_t kOpFuusya = 0x1E2A200; // 2 of them, in the title overlay
    inline ObjAnimeSeq &opFuusya(uint8_t *ram, uint32_t i) { return *Ptr<ObjAnimeSeq>{ram, kOpFuusya + i * 0x90}; }
    // the opening's door
    constexpr uint32_t kOpDoor = 0x1E2A170; // in the title overlay
    inline ObjAnimeSeq &opDoor(uint8_t *ram) { return *Ptr<ObjAnimeSeq>{ram, kOpDoor}; }
    // the opening's torches, their twelve sequences
    constexpr uint32_t kOpTaimatsu = 0x1E2ACF0; // 12 of them, in the title overlay
    inline ObjAnimeSeq &opTaimatsu(uint8_t *ram, uint32_t i) { return *Ptr<ObjAnimeSeq>{ram, kOpTaimatsu + i * 0x90}; }
    // the opening's object animations (OPMdsLoad's OBJ_ANIME tags fill them, opObjAnimeCount of them)
    constexpr uint32_t kOpObjAnimes = 0x1E1C520; // 32 of them, in the title overlay
    inline ObjAnimeSeq &opObjAnimes(uint8_t *ram, uint32_t i) { return *Ptr<ObjAnimeSeq>{ram, kOpObjAnimes + i * 0x90}; }
    // the dungeon floor's object animations (TEIGIMdsLoad's GLIGHT, ROT and SCALE tags; the battle's motionDrive plays them)
    constexpr uint32_t kTeigiObjAnimes = 0x1D81F20; // 48 of them
    inline ObjAnimeSeq &teigiObjAnimes(uint8_t *ram, uint32_t i) { return *Ptr<ObjAnimeSeq>{ram, kTeigiObjAnimes + i * 0x90}; }
    // the opening's scene C's two map animations (OpC_InitProcess, OpC_InitProcess5; OpC_MotionProcess plays them)
    constexpr uint32_t kOpCMapAnimes = 0x1E2AB70; // 2 of them, in the title overlay
    inline ObjAnimeSeq &opCMapAnimes(uint8_t *ram, uint32_t i) { return *Ptr<ObjAnimeSeq>{ram, kOpCMapAnimes + i * 0x90}; }
    // </view ObjAnimeSeq>

    // <view OpFires>
    // The opening's fires (0x900 bytes at 0x1E1D720 in the title overlay: OPMdsLoad's FIRE tags (teigiFire's tag) add one
    // each, opObjCount of them, the scenes' inits clear the count; each frame OpA_DrawProcess and the others draw each
    // with opFireC's CFireOmni at its position times 10).
    struct OpFires
    {
        FVector pos[96]; // + 0x00: the fires' positions (the tag's first three values)
        uint32_t size[96]; // + 0x600: the fires' sizes (float bits: the tag's fourth value; DrawFire's scale)
        uint32_t kind[96]; // + 0x780: the fires' kinds (the tag's fifth value made an int)
    };
    static_assert(sizeof(OpFires) == 0x900);
    static_assert(offsetof(OpFires, pos) == 0x0);
    static_assert(offsetof(OpFires, size) == 0x600);
    static_assert(offsetof(OpFires, kind) == 0x780);
    // the opening's fires
    constexpr uint32_t kOpFires = 0x1E1D720; // in the title overlay
    inline OpFires &opFires(uint8_t *ram) { return *Ptr<OpFires>{ram, kOpFires}; }
    // </view OpFires>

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
    constexpr uint32_t kTitleFire = 0x1E2E980; // in the title overlay
    inline CFire &titleFire(uint8_t *ram) { return *Ptr<CFire>{ram, kTitleFire}; }
    // the opening's scene C fire (OpC_DrawProcess)
    constexpr uint32_t kOpFireA = 0x1E2AB30; // in the title overlay
    inline CFire &opFireA(uint8_t *ram) { return *Ptr<CFire>{ram, kOpFireA}; }
    // the opening's scene B fire (OpB_DrawProcess)
    constexpr uint32_t kOpFireB = 0x1E28F80; // in the title overlay
    inline CFire &opFireB(uint8_t *ram) { return *Ptr<CFire>{ram, kOpFireB}; }
    // the opening's scene A fire (OpA_DrawProcess)
    constexpr uint32_t kOpFireC = 0x1E1E020; // in the title overlay
    inline CFire &opFireC(uint8_t *ram) { return *Ptr<CFire>{ram, kOpFireC}; }
    // the town editor's effect fire (DrawEditEffect)
    constexpr uint32_t kEditFire = 0x1D18EF0;
    inline CFire &editFire(uint8_t *ram) { return *Ptr<CFire>{ram, kEditFire}; }
    // </view CFire>

    // <view CharaTexOp>
    // The opening's table of texture slots, one byte per character slot (CharaTexOp, 0x1E095B0..0x1E095C6 in .bss; src/opening.cpp): a typed view.
    struct CharaTexOp
    {
        uint8_t texSlot[21]; // + 0x00: the texture slot (CTextureManager id) reloaded before drawing each opening character slot, 0..18 (the DrawProcesses read slot i's), 19 and 20 the dancers' (DrawDancer; set by OpC_InitProcess); set per scene by LoadTexture, OpB_InitProcess, OpC_InitProcess
        uint8_t gap015[0x2];
    };
    static_assert(sizeof(CharaTexOp) == 0x17);
    static_assert(offsetof(CharaTexOp, texSlot) == 0x0);
    // the opening scenes' per-character texture slots
    constexpr uint32_t kOpCharaTex = 0x1E095B0; // in the title overlay
    inline CharaTexOp &opCharaTex(uint8_t *ram) { return *Ptr<CharaTexOp>{ram, kOpCharaTex}; }
    // </view CharaTexOp>

    // <view CharaTexLoad>
    // The title scenes' table of texture slots, one byte per character (CharaTexLoad, 0x1E3D010..0x1E3D018 in .bss; src/titlescenea.cpp, src/titleload.cpp): a typed view.
    struct CharaTexLoad
    {
        uint8_t texSlot[9]; // + 0x00: the texture slot reloaded before drawing each title-scene character (set by the scenes' InitProc routines; DrawProcA..H read them)
    };
    static_assert(sizeof(CharaTexLoad) == 0x9);
    static_assert(offsetof(CharaTexLoad, texSlot) == 0x0);
    // the title scenes' per-character texture slots
    constexpr uint32_t kTitleCharaTex = 0x1E3D010; // in the title overlay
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
    constexpr uint32_t kOpCharaF = 0x1E2D270; // in the title overlay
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
        uint32_t eyeLastCell; // + 0x24: the blink's last eye cell (compared with the actor's eyeCell)
        uint32_t blinkState; // + 0x28: the blink (0 none, 1 closing, 2 opening)
    };
    static_assert(sizeof(Face) == 0x2C);
    static_assert(offsetof(Face, eyeLastCell) == 0x24);
    static_assert(offsetof(Face, blinkState) == 0x28);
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
    constexpr uint32_t kTitleFace = 0x1DDB0F0; // in the title overlay
    inline Face &titleFace(uint8_t *ram) { return *Ptr<Face>{ram, kTitleFace}; }
    // the opening's faces (FaceChange's argument picks one)
    constexpr uint32_t kOpFaces = 0x1DD67F0; // 8 of them, in the title overlay
    inline Face &opFaces(uint8_t *ram, uint32_t i) { return *Ptr<Face>{ram, kOpFaces + i * 0x2C}; }
    // the opening's scene B's faces (titletex.cpp's FaceChange; room for 21 before the next table)
    constexpr uint32_t kOpBFaces = 0x1DD77C0; // 21 of them, in the title overlay
    inline Face &opBFaces(uint8_t *ram, uint32_t i) { return *Ptr<Face>{ram, kOpBFaces + i * 0x2C}; }
    // the opening's scene C's faces (its FaceChange, for OpC_DrawProcess's actors; room for 21 before the next table)
    constexpr uint32_t kOpCFaces = 0x1DDA9C0; // 21 of them, in the title overlay
    inline Face &opCFaces(uint8_t *ram, uint32_t i) { return *Ptr<Face>{ram, kOpCFaces + i * 0x2C}; }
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
    constexpr uint32_t kOpFogRate = 0x1DD5C30; // in the title overlay
    inline OpFogRate &opFogRate(uint8_t *ram) { return *Ptr<OpFogRate>{ram, kOpFogRate}; }
    // the dungeon's fog arguments (the main map)
    constexpr uint32_t kMainFogRate = 0x1DC24A0; // in the dungeon overlay
    inline OpFogRate &mainFogRate(uint8_t *ram) { return *Ptr<OpFogRate>{ram, kMainFogRate}; }
    // the dungeon's fog arguments (the sub map)
    constexpr uint32_t kSubFogRate = 0x1DC24B0; // in the dungeon overlay
    inline OpFogRate &subFogRate(uint8_t *ram) { return *Ptr<OpFogRate>{ram, kSubFogRate}; }
    // </view OpFogRate>

    // <view CCursol>
    // The title menu's cursor (CCursol, 0x1E5DF40..0x1E5DF63 in .bss; src/title.cpp, CCursol::Init/Move/Set): a typed view.
    struct CCursol
    {
        uint32_t posY; // + 0x00: the cursor's place (float bits; 288.0 from Init; Move brings it a quarter of the way to targetY each frame, onto it within 1.0; GetPos returns it as an int)
        uint32_t targetY; // + 0x04: the place the cursor moves to (float bits; 288.0 from Init; Set)
        uint32_t rowLevel0; // + 0x08: the first row's level (5 ints in a row, one per row: Move raises the selected row's by 8 while under 127, lowers the others by 8 to 0)
        uint32_t rowLevel1; // + 0x0C: the second row's level (as rowLevel0)
        uint32_t rowLevel2; // + 0x10: the third row's level (as rowLevel0)
        uint32_t rowLevel3; // + 0x14: the fourth row's level (as rowLevel0)
        uint32_t rowLevel4; // + 0x18: the fifth row's level (as rowLevel0)
        uint32_t selected; // + 0x1C: the menu's selected row (0..2, wrapped by the pad's up/down)
        uint8_t arrived; // + 0x20: a byte Move sets to 1 when the cursor reaches targetY, else 0
        uint8_t gap021[0x3];
    };
    static_assert(sizeof(CCursol) == 0x24);
    static_assert(offsetof(CCursol, posY) == 0x0);
    static_assert(offsetof(CCursol, targetY) == 0x4);
    static_assert(offsetof(CCursol, rowLevel0) == 0x8);
    static_assert(offsetof(CCursol, rowLevel1) == 0xC);
    static_assert(offsetof(CCursol, rowLevel2) == 0x10);
    static_assert(offsetof(CCursol, rowLevel3) == 0x14);
    static_assert(offsetof(CCursol, rowLevel4) == 0x18);
    static_assert(offsetof(CCursol, selected) == 0x1C);
    static_assert(offsetof(CCursol, arrived) == 0x20);
    // the title menu's cursor
    constexpr uint32_t kTitleCursol = 0x1E5DF40; // in the title overlay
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
    constexpr uint32_t kTeigiAddCrd = 0x1DD5F50; // in the title overlay
    inline TeigiTag &teigiAddCrd(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiAddCrd}; }
    // TEIGI_AMBIENT
    constexpr uint32_t kTeigiAmbient = 0x1DD5D40; // in the title overlay
    inline TeigiTag &teigiAmbient(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiAmbient}; }
    // TEIGI_AnimeSpeed
    constexpr uint32_t kTeigiAnimeSpeed = 0x1DD5ED0; // in the title overlay
    inline TeigiTag &teigiAnimeSpeed(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiAnimeSpeed}; }
    // TEIGI_BGCOL
    constexpr uint32_t kTeigiBgCol = 0x1DD5DC0; // in the title overlay
    inline TeigiTag &teigiBgCol(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiBgCol}; }
    // TEIGI_BGCOL2
    constexpr uint32_t kTeigiBgCol2 = 0x1DD5DA0; // in the title overlay
    inline TeigiTag &teigiBgCol2(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiBgCol2}; }
    // TEIGI_BLD
    constexpr uint32_t kTeigiBld = 0x1DD5CB0; // in the title overlay
    inline TeigiTag &teigiBld(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiBld}; }
    // TEIGI_CRD
    constexpr uint32_t kTeigiCrd = 0x1DD5CE8; // in the title overlay
    inline TeigiTag &teigiCrd(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiCrd}; }
    // TEIGI_DebugFlag
    constexpr uint32_t kTeigiDebugFlag = 0x1DD5EB8; // in the title overlay
    inline TeigiTag &teigiDebugFlag(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiDebugFlag}; }
    // TEIGI_EDITFOG
    constexpr uint32_t kTeigiEditFog = 0x1DD5E00; // in the title overlay
    inline TeigiTag &teigiEditFog(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiEditFog}; }
    // TEIGI_FARCLIP
    constexpr uint32_t kTeigiFarClip = 0x1DD5D88; // in the title overlay
    inline TeigiTag &teigiFarClip(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiFarClip}; }
    // TEIGI_FIRE
    constexpr uint32_t kTeigiFire = 0x1DD5FF0; // in the title overlay
    inline TeigiTag &teigiFire(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiFire}; }
    // TEIGI_FOG
    constexpr uint32_t kTeigiFog = 0x1DD5D10; // in the title overlay
    inline TeigiTag &teigiFog(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiFog}; }
    // TEIGI_GRD
    constexpr uint32_t kTeigiGrd = 0x1DD5C80; // in the title overlay
    inline TeigiTag &teigiGrd(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiGrd}; }
    // TEIGI_LEVELFAR
    constexpr uint32_t kTeigiLevelFar = 0x1DD5EA0; // in the title overlay
    inline TeigiTag &teigiLevelFar(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiLevelFar}; }
    // TEIGI_LIGHTCOL
    constexpr uint32_t kTeigiLightCol = 0x1DD5D60; // in the title overlay
    inline TeigiTag &teigiLightCol(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiLightCol}; }
    // TEIGI_NORMALCLIPOFF
    constexpr uint32_t kTeigiNormalClipOff = 0x1DD5DD8; // in the title overlay
    inline TeigiTag &teigiNormalClipOff(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiNormalClipOff}; }
    // TEIGI_OBJROT
    constexpr uint32_t kTeigiObjRot = 0x1DD5FC0; // in the title overlay
    inline TeigiTag &teigiObjRot(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiObjRot}; }
    // TEIGI_PLIGHT
    constexpr uint32_t kTeigiPLight = 0x1DD5F20; // in the title overlay
    inline TeigiTag &teigiPLight(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiPLight}; }
    // TEIGI_PROJECTION
    constexpr uint32_t kTeigiProjection = 0x1DD5FA8; // in the title overlay
    inline TeigiTag &teigiProjection(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiProjection}; }
    // TEIGI_RUNSPEED
    constexpr uint32_t kTeigiRunSpeed = 0x1DD5DE8; // in the title overlay
    inline TeigiTag &teigiRunSpeed(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiRunSpeed}; }
    // TEIGI_SKY
    constexpr uint32_t kTeigiSky = 0x1DD5D00; // in the title overlay
    inline TeigiTag &teigiSky(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiSky}; }
    // TEIGI_SVOLUME
    constexpr uint32_t kTeigiSVolume = 0x1DD5F80; // in the title overlay
    inline TeigiTag &teigiSVolume(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiSVolume}; }
    // TEIGI_UPER
    constexpr uint32_t kTeigiUper = 0x1DD5EE0; // in the title overlay
    inline TeigiTag &teigiUper(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiUper}; }
    // TEIGI_WATERPARAM
    constexpr uint32_t kTeigiWaterParam = 0x1DD5E70; // in the title overlay
    inline TeigiTag &teigiWaterParam(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiWaterParam}; }
    // TEIGI_WATERRGB
    constexpr uint32_t kTeigiWaterRgb = 0x1DD5E50; // in the title overlay
    inline TeigiTag &teigiWaterRgb(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiWaterRgb}; }
    // TEIGI_WATERSET
    constexpr uint32_t kTeigiWaterSet = 0x1DD5E30; // in the title overlay
    inline TeigiTag &teigiWaterSet(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kTeigiWaterSet}; }
    // TEIGI_AMBIENT: the dungeon floor definitions' tag for the ambient light: its three values into main_ambientlight
    constexpr uint32_t kDunTeigiAmbient = 0x27A130;
    inline TeigiTag &dunTeigiAmbient(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiAmbient}; }
    // TEIGI_BG_COL: the dungeon floor definitions' tag for the background colour: dunBgColour, MGSetBGColor
    constexpr uint32_t kDunTeigiBgCol = 0x27A180;
    inline TeigiTag &dunTeigiBgCol(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiBgCol}; }
    // TEIGI_BG_MODEL: the dungeon floor definitions' tag for the background model: loaded from the pack (GetPackFile, LoadMDSFile)
    constexpr uint32_t kDunTeigiBgModel = 0x27A370;
    inline TeigiTag &dunTeigiBgModel(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiBgModel}; }
    // TEIGI_DRANS_COLS: the dungeon floor definitions' tag for the dran map field's collision (CDranMapField::LoadCollision)
    constexpr uint32_t kDunTeigiDranCols = 0x27A1E8;
    inline TeigiTag &dunTeigiDranCols(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiDranCols}; }
    // TEIGI_DRANS_PARTS: the dungeon floor definitions' tag for the dran map field's model (CDranMapField::LoadModel)
    constexpr uint32_t kDunTeigiDranParts = 0x27A1D8;
    inline TeigiTag &dunTeigiDranParts(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiDranParts}; }
    // TEIGI_DRAW_FLAG: the dungeon floor definitions' tag for a draw flag: its frame found (CDungeonMap::GetFrameSearch)
    constexpr uint32_t kDunTeigiDrawFlag = 0x27A3B0;
    inline TeigiTag &dunTeigiDrawFlag(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiDrawFlag}; }
    // TEIGI_DUMMY_MODEL: the dungeon floor definitions' tag for a dummy model: loaded (LoadMDSFile), its attributes set (C::SetAttr, SetFrameAttr)
    constexpr uint32_t kDunTeigiDummyModel = 0x27A380;
    inline TeigiTag &dunTeigiDummyModel(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiDummyModel}; }
    // TEIGI_DebugFlag: the dungeon floor definitions' tag for the debug value (teigiDebug, printed)
    constexpr uint32_t kDunTeigiDebugFlag = 0x27A1A8;
    inline TeigiTag &dunTeigiDebugFlag(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiDebugFlag}; }
    // TEIGI_FIRE_IMG: the dungeon floor definitions' tag for the fire's image: a texture block loaded from the pack
    constexpr uint32_t kDunTeigiFireImg = 0x27A0C0;
    inline TeigiTag &dunTeigiFireImg(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiFireImg}; }
    // TEIGI_FOG: the dungeon floor definitions' tag for the fog: its colour into dunFogColour
    constexpr uint32_t kDunTeigiFog = 0x27A100;
    inline TeigiTag &dunTeigiFog(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiFog}; }
    // TEIGI_GRD_IMG: the dungeon floor definitions' tag for the ground image: a texture block and its texture animation (CTextureAnime)
    constexpr uint32_t kDunTeigiGrdImg = 0x27A0B0;
    inline TeigiTag &dunTeigiGrdImg(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiGrdImg}; }
    // TEIGI_LIGHT_C: the dungeon floor definitions' tag for a light: its direction (normalized) and colour into the floor's light tables (0x1DF86B0..)
    constexpr uint32_t kDunTeigiLightC = 0x27A150;
    inline TeigiTag &dunTeigiLightC(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiLightC}; }
    // TEIGI_MINIMAP_IMG: the dungeon floor definitions' tag for the mini map's image: a texture block loaded from the pack
    constexpr uint32_t kDunTeigiMinimapImg = 0x27A298;
    inline TeigiTag &dunTeigiMinimapImg(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiMinimapImg}; }
    // TEIGI_PT_BASE: the dungeon floor definitions' tag for a part: its model loaded (teigiPartsCount, teigiFilePathCount)
    constexpr uint32_t kDunTeigiPtBase = 0x27A2B0;
    inline TeigiTag &dunTeigiPtBase(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtBase}; }
    // TEIGI_PT_CAM: the dungeon floor definitions' tag for a part's camera collision (LoadCollisionFile, teigiColCount)
    constexpr uint32_t kDunTeigiPtCam = 0x27A2E0;
    inline TeigiTag &dunTeigiPtCam(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtCam}; }
    // TEIGI_PT_COLS: the dungeon floor definitions' tag for a part's collision (LoadCollisionFile, teigiColCount)
    constexpr uint32_t kDunTeigiPtCols = 0x27A2D0;
    inline TeigiTag &dunTeigiPtCols(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtCols}; }
    // TEIGI_PT_DRAW_FLAG: the dungeon floor definitions' tag for a part's draw flag: its frame found (CFrame::SearchFrame)
    constexpr uint32_t kDunTeigiPtDrawFlag = 0x27A3A0;
    inline TeigiTag &dunTeigiPtDrawFlag(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtDrawFlag}; }
    // TEIGI_PT_FIRE: the dungeon floor definitions' tag for a part's fire: a point (kind 3) added to the part's list (at most 6)
    constexpr uint32_t kDunTeigiPtFire = 0x27A2F0;
    inline TeigiTag &dunTeigiPtFire(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtFire}; }
    // TEIGI_PT_GLIGHT: the dungeon floor definitions' tag for a frame animation (InitObjAnime, teigiFrameAnimCount)
    constexpr uint32_t kDunTeigiPtGlight = 0x27A328;
    inline TeigiTag &dunTeigiPtGlight(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtGlight}; }
    // TEIGI_PT_HEAL_ZONE: the dungeon floor definitions' tag for a part's heal zone (CDungeonParts::SetHealZone)
    constexpr uint32_t kDunTeigiPtHealZone = 0x27A450;
    inline TeigiTag &dunTeigiPtHealZone(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtHealZone}; }
    // TEIGI_PT_HIT_MARKER: the dungeon floor definitions' tag for a hit marker: an event slot (CDungeonEventMan::SearchSlot) by the ruby's element
    constexpr uint32_t kDunTeigiPtHitMarker = 0x27A470;
    inline TeigiTag &dunTeigiPtHitMarker(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtHitMarker}; }
    // TEIGI_PT_LIGHT: the dungeon floor definitions' tag for a part's light: a point added to the part's list
    constexpr uint32_t kDunTeigiPtLight = 0x27A310;
    inline TeigiTag &dunTeigiPtLight(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtLight}; }
    // TEIGI_PT_MARKER: the dungeon floor definitions' tag for a marker: an event slot (CDungeonEventMan::SearchSlot) and its frame
    constexpr uint32_t kDunTeigiPtMarker = 0x27A3C0;
    inline TeigiTag &dunTeigiPtMarker(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtMarker}; }
    // TEIGI_PT_NPC: the dungeon floor definitions' tag for an NPC: its model from the pack, set (CDungeonMap::SetNPC)
    constexpr uint32_t kDunTeigiPtNpc = 0x27A3F0;
    inline TeigiTag &dunTeigiPtNpc(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtNpc}; }
    // TEIGI_PT_ROT: the dungeon floor definitions' tag for a turning frame animation (OBJ_ANIME_SEQ::Initialize, InitObjAnime)
    constexpr uint32_t kDunTeigiPtRot = 0x27A420;
    inline TeigiTag &dunTeigiPtRot(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtRot}; }
    // TEIGI_PT_SCALE: the dungeon floor definitions' tag for a scaling frame animation (OBJ_ANIME_SEQ::Initialize, InitObjAnime)
    constexpr uint32_t kDunTeigiPtScale = 0x27A4A0;
    inline TeigiTag &dunTeigiPtScale(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtScale}; }
    // TEIGI_PT_WATER: the dungeon floor definitions' tag for a part's water: its values and colour
    constexpr uint32_t kDunTeigiPtWater = 0x27A340;
    inline TeigiTag &dunTeigiPtWater(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiPtWater}; }
    // TEIGI_RUN_SPEED: the dungeon floor definitions' tag for the run speed: its value into dunMoveScale
    constexpr uint32_t kDunTeigiRunSpeed = 0x27A198;
    inline TeigiTag &dunTeigiRunSpeed(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiRunSpeed}; }
    // TEIGI_SET_PATH: the dungeon floor definitions' tag for the files' path (strcpy'd for the loads)
    constexpr uint32_t kDunTeigiSetPath = 0x27A1B8;
    inline TeigiTag &dunTeigiSetPath(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiSetPath}; }
    // TEIGI_URA_AMBIENT: the dungeon floor definitions' tag for the second ambient light: its three values into sub_ambientlight
    constexpr uint32_t kDunTeigiUraAmbient = 0x27A200;
    inline TeigiTag &dunTeigiUraAmbient(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiUraAmbient}; }
    // TEIGI_URA_BG_COL: the dungeon floor definitions' tag for the second background colour: dunBgColour2
    constexpr uint32_t kDunTeigiUraBgCol = 0x27A280;
    inline TeigiTag &dunTeigiUraBgCol(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiUraBgCol}; }
    // TEIGI_URA_FOG: the dungeon floor definitions' tag for the second fog: its colour into dunFogColour2
    constexpr uint32_t kDunTeigiUraFog = 0x27A250;
    inline TeigiTag &dunTeigiUraFog(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiUraFog}; }
    // TEIGI_URA_LIGHT_C: the dungeon floor definitions' tag for a second light: its direction (normalized) and colour into the second light tables
    constexpr uint32_t kDunTeigiUraLightC = 0x27A220;
    inline TeigiTag &dunTeigiUraLightC(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiUraLightC}; }
    // TEIGI_VIEWLEVEL: the dungeon floor definitions' tag for the view level: its value into the dungeon map's +0x3B0
    constexpr uint32_t kDunTeigiViewLevel = 0x27A1C8;
    inline TeigiTag &dunTeigiViewLevel(uint8_t *ram) { return *Ptr<TeigiTag>{ram, kDunTeigiViewLevel}; }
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
    constexpr uint32_t kBeemPos = 0x1DDA990; // in the title overlay
    inline TitleVec4 &beemPos(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kBeemPos}; }
    // the Majin's beam's end (GetLWMatrix)
    constexpr uint32_t kBeemPos2 = 0x1DDA9A0; // in the title overlay
    inline TitleVec4 &beemPos2(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kBeemPos2}; }
    // the title model's rotation (y stepped each frame)
    constexpr uint32_t kTitleRot = 0x1DDBCF0; // in the title overlay
    inline TitleVec4 &titleRot(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kTitleRot}; }
    // the opening's water's place
    constexpr uint32_t kOpWaterPos = 0x1E0E600; // in the title overlay
    inline TitleVec4 &opWaterPos(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpWaterPos}; }
    // the water's corner 1 (x, z = ± half its width, depth)
    constexpr uint32_t kOpWaterV1 = 0x1E0E5C0; // in the title overlay
    inline TitleVec4 &opWaterV1(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpWaterV1}; }
    // the water's corner 2
    constexpr uint32_t kOpWaterV2 = 0x1E0E5D0; // in the title overlay
    inline TitleVec4 &opWaterV2(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpWaterV2}; }
    // the water's corner 3
    constexpr uint32_t kOpWaterV3 = 0x1E0E5E0; // in the title overlay
    inline TitleVec4 &opWaterV3(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpWaterV3}; }
    // the water's corner 4
    constexpr uint32_t kOpWaterV4 = 0x1E0E5F0; // in the title overlay
    inline TitleVec4 &opWaterV4(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpWaterV4}; }
    // the opening's ambient light (w ramps 0..128)
    constexpr uint32_t kOpAmbient = 0x1DD6640; // in the title overlay
    inline TitleVec4 &opAmbient(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpAmbient}; }
    // the fog rates TEIGI_EDITFOG sets
    constexpr uint32_t kOpEditFogRate = 0x1DD6120; // in the title overlay
    inline TitleVec4 &opEditFogRate(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpEditFogRate}; }
    // the level-of-detail distances TEIGI_LEVELFAR sets
    constexpr uint32_t kOpLevelOfDetailZ = 0x1DD6130; // in the title overlay
    inline TitleVec4 &opLevelOfDetailZ(uint8_t *ram) { return *Ptr<TitleVec4>{ram, kOpLevelOfDetailZ}; }
    // the dancer's position keys (35)
    constexpr uint32_t kOpDancerPos = 0x1E1E060; // 35 of them, in the title overlay
    inline TitleVec4 &opDancerPos(uint8_t *ram, uint32_t i) { return *Ptr<TitleVec4>{ram, kOpDancerPos + i * 0x10}; }
    // the dancer's rotation keys (35)
    constexpr uint32_t kOpDancerRot = 0x1E1E290; // 35 of them, in the title overlay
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
    constexpr uint32_t kOpMotionInfo = 0x1E0CDE0; // in the title overlay
    inline TitleMotionInfo &opMotionInfo(uint8_t *ram) { return *Ptr<TitleMotionInfo>{ram, kOpMotionInfo}; }
    // the title scenes' (MotionInfo)
    constexpr uint32_t kTitleMotionInfo = 0x1E50AB0; // in the title overlay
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
    constexpr uint32_t kOpNoroiMotion = 0x1DD6140; // 10 of them, in the title overlay
    inline TitleMotionTable &opNoroiMotion(uint8_t *ram, uint32_t i) { return *Ptr<TitleMotionTable>{ram, kOpNoroiMotion + i * 0x10}; }
    // dancer (0x1DD61E0): feeds the partner's motion
    constexpr uint32_t kOpDancerMotion = 0x1DD61E0; // 10 of them, in the title overlay
    inline TitleMotionTable &opDancerMotion(uint8_t *ram, uint32_t i) { return *Ptr<TitleMotionTable>{ram, kOpDancerMotion + i * 0x10}; }
    // </view TitleMotionTable>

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
    constexpr uint32_t kTitleSprite = 0x1E5DE70; // in the title overlay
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
    constexpr uint32_t kSeireiKing = 0x1E2E490; // in the title overlay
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
    constexpr uint32_t kTaimatsuFrames = 0x1E2ACC0; // in the title overlay
    inline TaimatsuFrames &taimatsuFrames(uint8_t *ram) { return *Ptr<TaimatsuFrames>{ram, kTaimatsuFrames}; }
    // </view TaimatsuFrames>

    // <view CScriptActor>
    // A character's entry in the title overlay's script (CScript + 0x30, 0x34 bytes each, 23 of them: CScript::Load sets
    // them up, CheckScript's commands set them by the character's number, the acts' MotionProcess and FaceChange play
    // them; src/opening.cpp, titlerush.cpp, titletex.cpp, titlescenea.cpp).
    struct CScriptActor
    {
        uint8_t on; // + 0x00: the character is shown and moved (Load sets 1; a command sets it from its argument, 1.0 on)
        uint8_t gap01[0x3];
        uint32_t motion; // + 0x04: the motion playing (copied to the character's motionNo; a command sets it; Load 0)
        uint32_t nextMotion; // + 0x08: the motion queued after it (-1 none): when the motion's frame passes its end it becomes motion
        uint32_t dancerPart; // + 0x0C: set with onDancer from the command's argument (Load 0); no reader seen
        uint8_t onDancer; // + 0x10: the character stands at its part of the dancer's model (OpA_MotionProcess; MoveDancers)
        uint8_t gap11[0x3];
        uint32_t eyeCell; // + 0x14: the eyes' texture cell (0 open; FaceChange blinks it up and back down, a command sets it)
        uint32_t eyeTime; // + 0x18: the eyes' timer (float bits; the motion speed taken off each frame; below it a blink may start)
        uint32_t mouthCell; // + 0x1C: the mouth's texture cell (a command sets it; while talking a random 0..3 every 6 hundredths)
        uint32_t talkTime; // + 0x20: the mouth's timer (float bits; set with the message's time; the motion speed taken off each frame)
        uint8_t talking; // + 0x24: the mouth flaps (the message command sets 1; cleared when talkTime runs out)
        uint8_t gap25[0x3];
        uint32_t loadPack; // + 0x28: the data to load for it (its CDataAlloc2 slot at 0x1DEFE00 + 16 x it, LoadCharaData; -1 none)
        uint32_t loadState; // + 0x2C: the load's state (0 to read, 1 reading, 2 read: set up, then -1)
        uint32_t motionSpeed; // + 0x30: its motion's speed (float bits; copied to the character's motionSpeed)
    };
    static_assert(sizeof(CScriptActor) == 0x34);
    static_assert(offsetof(CScriptActor, on) == 0x0);
    static_assert(offsetof(CScriptActor, motion) == 0x4);
    static_assert(offsetof(CScriptActor, nextMotion) == 0x8);
    static_assert(offsetof(CScriptActor, dancerPart) == 0xC);
    static_assert(offsetof(CScriptActor, onDancer) == 0x10);
    static_assert(offsetof(CScriptActor, eyeCell) == 0x14);
    static_assert(offsetof(CScriptActor, eyeTime) == 0x18);
    static_assert(offsetof(CScriptActor, mouthCell) == 0x1C);
    static_assert(offsetof(CScriptActor, talkTime) == 0x20);
    static_assert(offsetof(CScriptActor, talking) == 0x24);
    static_assert(offsetof(CScriptActor, loadPack) == 0x28);
    static_assert(offsetof(CScriptActor, loadState) == 0x2C);
    static_assert(offsetof(CScriptActor, motionSpeed) == 0x30);
    // </view CScriptActor>

    // <view CScript>
    // The title overlay's script interpreter object (CScript, 0x1DE1B00..0x1DEFEE0 and 0x1E2E9C0 in .bss; src/opening.cpp, titlerush.cpp, titlescenea.cpp, titledraw.cpp, titleload.cpp, ...): the step, act, fade, data loads, 52-byte entry table, scene motion read, subtitle message and sound requests: a typed view.
    struct CScript
    {
        uint32_t step; // + 0x00: the script's step (the scene's number the cues, sounds and draws switch on; the opening's and the title scenes')
        uint32_t word04; // + 0x04: a step number compared with the step (the rush's MotionProcess moves its scene slot on while they differ); -1 at Load; used by Load, MotionProcess
        uint32_t fadeRequest; // + 0x08: the fade the script asks for (1 in, 2 out, 3 and 4 the same at once; cleared once started)
        uint32_t fadeTime; // + 0x0C: the requested fade's time (float bits)
        uint8_t halted; // + 0x10: non-zero: Step runs nothing (a script command sets 1; Load clears it); also tested by OpA_DrawProcess and the title rush's draw
        uint8_t gap011[0x3];
        uint32_t cue; // + 0x14: a cue value the script sets (1: a flash or music ease, 2: the title's cloud rises, 3 and 5 other scene cues; the instructions' page number)
        uint32_t act; // + 0x18: the act's number (0..9; the opening's table of OpA..OpD, the title scenes' draw mode DrawProcA..I)
        uint32_t dataLoad; // + 0x1C: the act or mode whose background data is to be read next (-1 none)
        uint32_t initAct; // + 0x20: the act or mode whose set-up (InitProc) is to run next (-1 none)
        uint32_t waiting; // + 0x24: 1 while the script waits for a key (the subtitles' time runs at twice the speed; the title's WaitKeyProcess)
        uint32_t waitTime; // + 0x28: the script's wait (float bits): Step runs commands only while it is below 1.0, else takes motionSpeed (+0x4E4) off; held at 1.0 + speed while +0x24 is set; a command sets it
        uint8_t byte2C; // + 0x2C: cleared by Load; no other use seen
        uint8_t gap02D[0x3];
        CScriptActor actors[23]; // + 0x30: the cast's 23 entries, one per character (the opening's Chara: opChara); Load sets them up
        uint32_t motionStart; // + 0x4DC: the scene motion read's first frame (kept at 0x1E0CDE0)
        uint32_t motionEnd; // + 0x4E0: the scene motion read's frame count (the last is one less)
        uint32_t motionSpeed; // + 0x4E4: the scene motion's speed (float bits)
        uint8_t motionReading; // + 0x4E8: 1 while a scene's motion is being read in (cleared once read)
        uint8_t gap4E9[0x3];
        uint32_t message; // + 0x4EC: the subtitle message the script asks for (0 none; cleared once shown)
        uint32_t messageTime; // + 0x4F0: the message's time left (float bits; runs down by the speed)
        uint32_t messageX; // + 0x4F4: the message window's x
        uint32_t messageY; // + 0x4F8: the message window's y
        uint32_t word4FC; // + 0x4FC: a message command's argument (CheckScript sets it from the argument, or -1)
        uint32_t pointerX; // + 0x500: the message window's pointer tail x (0 = none)
        uint32_t pointerY; // + 0x504: the message window's pointer tail y
        uint32_t messageAutoFrames; // + 0x508: the message window's page auto-advance frames (40 at Load; a command sets it; DrawMess copies it to the window's pageAutoFrames, 0x1E0E4A8)
        uint8_t gap50C[0x4];
        uint32_t clearIndex; // + 0x510: the index of the table entry (at +0x550) OpC_DrawProcess clears
        uint8_t clearPending; // + 0x514: 1 when that entry is to be cleared (cleared once done)
        uint8_t gap515[0x4B];
        uint32_t beamPoint; // + 0x560: the demon beam's current body point (0..5)
        uint8_t beamOn; // + 0x564: 1 while the demon beam is on
        uint8_t byte565; // + 0x565: 1 when a command's argument is -1.0, else 0 (CheckScript); MajinBeemProcess tests it before the beam's points are copied
        uint8_t gap566[0x6A];
        uint32_t seKind; // + 0x5D0: the sound effect asked for (0: SE 14, 1: SE 12)
        uint32_t seArg; // + 0x5D4: the sound effect's argument (OpPlayVolSE's, SE_Stop's)
        uint32_t sePlay; // + 0x5D8: the sound effect's play request (non-zero; cleared once started; SE_Stop's last argument)
        uint32_t fadeArg; // + 0x5DC: the music fade's argument (CSound::Fade's last)
        uint32_t seStop; // + 0x5E0: 1 when the sound effect is to be stopped (cleared once done)
        uint32_t musicFadeOut; // + 0x5E4: the music's fade-out time (non-zero asks it; cleared once done; the title's fade request too)
        uint32_t scriptSize; // + 0x5E8: the script's size in bytes (LoadFile's size output; CScript::SkipSpace stops at it)
        uint8_t gap5EC[0xDAD4]; // the script's text from + 0x600 (LoadFile reads it there)
        uint32_t text; // + 0xE0C0: the script text's address (this + 0x600, set by Load; Step and CheckScript read from it)
        uint32_t textPos; // + 0xE0C4: the read position in the text (0 at Load; SkipSpace and CheckScript move it on; -1 at its end)
        uint32_t arg0; // + 0xE0C8: the command's first argument (float bits; CheckArg parses up to 128 from + 0xE0C8, Load zeroes them): an entry number for most commands
        uint32_t arg1; // + 0xE0CC: the command's second argument (float bits)
        uint32_t arg2; // + 0xE0D0: the command's third argument (float bits)
        uint32_t arg3; // + 0xE0D4: the command's fourth argument (float bits)
        uint32_t arg4; // + 0xE0D8: the command's fifth argument (float bits): CheckScript makes it an int for messageY or pointerX, or copies it to a beam point's + 0x5A4
        uint32_t arg5; // + 0xE0DC: the command's sixth argument (float bits): CheckScript makes it an int for pointerX or pointerY, or copies it to a beam point's + 0x5A8
        uint32_t arg6; // + 0xE0E0: the command's seventh argument (float bits): CheckScript makes it an int for pointerY
        uint8_t gapE0E4[0x21C]; // the rest of the 128 arguments
    };
    static_assert(sizeof(CScript) == 0xE300);
    static_assert(offsetof(CScript, actors) == 0x30);
    static_assert(offsetof(CScript, step) == 0x0);
    static_assert(offsetof(CScript, word04) == 0x4);
    static_assert(offsetof(CScript, fadeRequest) == 0x8);
    static_assert(offsetof(CScript, fadeTime) == 0xC);
    static_assert(offsetof(CScript, halted) == 0x10);
    static_assert(offsetof(CScript, cue) == 0x14);
    static_assert(offsetof(CScript, act) == 0x18);
    static_assert(offsetof(CScript, dataLoad) == 0x1C);
    static_assert(offsetof(CScript, initAct) == 0x20);
    static_assert(offsetof(CScript, waiting) == 0x24);
    static_assert(offsetof(CScript, waitTime) == 0x28);
    static_assert(offsetof(CScript, byte2C) == 0x2C);
    static_assert(offsetof(CScript, motionStart) == 0x4DC);
    static_assert(offsetof(CScript, motionEnd) == 0x4E0);
    static_assert(offsetof(CScript, motionSpeed) == 0x4E4);
    static_assert(offsetof(CScript, motionReading) == 0x4E8);
    static_assert(offsetof(CScript, message) == 0x4EC);
    static_assert(offsetof(CScript, messageTime) == 0x4F0);
    static_assert(offsetof(CScript, messageX) == 0x4F4);
    static_assert(offsetof(CScript, messageY) == 0x4F8);
    static_assert(offsetof(CScript, word4FC) == 0x4FC);
    static_assert(offsetof(CScript, pointerX) == 0x500);
    static_assert(offsetof(CScript, pointerY) == 0x504);
    static_assert(offsetof(CScript, messageAutoFrames) == 0x508);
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
    static_assert(offsetof(CScript, scriptSize) == 0x5E8);
    static_assert(offsetof(CScript, text) == 0xE0C0);
    static_assert(offsetof(CScript, textPos) == 0xE0C4);
    static_assert(offsetof(CScript, arg0) == 0xE0C8);
    static_assert(offsetof(CScript, arg1) == 0xE0CC);
    static_assert(offsetof(CScript, arg2) == 0xE0D0);
    static_assert(offsetof(CScript, arg3) == 0xE0D4);
    static_assert(offsetof(CScript, arg4) == 0xE0D8);
    static_assert(offsetof(CScript, arg5) == 0xE0DC);
    static_assert(offsetof(CScript, arg6) == 0xE0E0);
    // the opening's script (its steps, acts, motions, subtitles and sound requests)
    constexpr uint32_t kOpScript = 0x1DE1B00; // in the title overlay
    inline CScript &opScript(uint8_t *ram) { return *Ptr<CScript>{ram, kOpScript}; }
    // the title scenes' script (the scene's step and mode, its characters' on flags and motion reads)
    constexpr uint32_t kTitleScript = 0x1E2E9C0; // in the title overlay
    inline CScript &titleScript(uint8_t *ram) { return *Ptr<CScript>{ram, kTitleScript}; }
    // </view CScript>

    // <view ActItemNoInit>
    // DngActItemModelBuild's three active item numbers' initial values (@1674, 0x2942C0 in .data, copied to its stack; src/itemmenu.cpp): a typed view.
    struct ActItemNoInit
    {
        uint8_t gap000[0x8];
        uint32_t item2; // + 0x08: the third item's number (0; replaced by the status's half at +0x4366)
    };
    static_assert(sizeof(ActItemNoInit) == 0xC);
    static_assert(offsetof(ActItemNoInit, item2) == 0x8);
    // DngActItemModelBuild's active item numbers' initial values (@1674)
    constexpr uint32_t kActItemNoInit = 0x2942C0;
    inline ActItemNoInit &actItemNoInit(uint8_t *ram) { return *Ptr<ActItemNoInit>{ram, kActItemNoInit}; }
    // </view ActItemNoInit>

    // <view BaseTexData>
    // The dungeon's base texture list (texdata, 12-byte entries ended by a null name, 0x1DC2580 in the dungeon overlay's .data; src/dunmain.cpp LoadBaseTexture): a typed view.
    struct BaseTexData
    {
        uint8_t gap000[0x18];
        uint32_t name2; // + 0x18: the third entry's name (a buffer LoadBaseTexture prints the dungeon's number into)
        uint8_t gap01C[0xF8];
    };
    static_assert(sizeof(BaseTexData) == 0x114);
    static_assert(offsetof(BaseTexData, name2) == 0x18);
    // the dungeon's base texture list (12-byte entries)
    constexpr uint32_t kBaseTexData = 0x1DC2580; // in the dungeon overlay
    inline BaseTexData &baseTexData(uint8_t *ram) { return *Ptr<BaseTexData>{ram, kBaseTexData}; }
    // </view BaseTexData>

    // <view BtlWeaponCharaTex>
    // The battle weapon menu's texture names by character (@2250, 6 words at 0x2932A0 in .bss/.data; src/weaponmenu.cpp BtlWeaponDraw): a typed view.
    struct BtlWeaponCharaTex
    {
        uint8_t gap000[0x10];
        uint64_t chara4And5; // + 0x10: characters 4 and 5's texture name pointers (GetTexture's names)
    };
    static_assert(sizeof(BtlWeaponCharaTex) == 0x18);
    static_assert(offsetof(BtlWeaponCharaTex, chara4And5) == 0x10);
    // the texture name pointer of each character (wepMenu.character)
    constexpr uint32_t kBtlWeaponCharaTex = 0x2932A0;
    inline BtlWeaponCharaTex &btlWeaponCharaTex(uint8_t *ram) { return *Ptr<BtlWeaponCharaTex>{ram, kBtlWeaponCharaTex}; }
    // </view BtlWeaponCharaTex>

    // <view BuildUpSelectMesOffsets>
    // The build-up weapon select's help offsets by language (@3968, 7 pairs of signed bytes at 0x293358 in .bss/.data; src/weaponmenu.cpp DrawBuildUpWeaponSelect): a typed view.
    struct BuildUpSelectMesOffsets
    {
        uint8_t gap000[0x8];
        uint32_t lang4And5; // + 0x08: languages 4 and 5's x and y offsets
        uint16_t lang6; // + 0x0C: language 6's x and y offsets
    };
    static_assert(sizeof(BuildUpSelectMesOffsets) == 0x10); // the object is 0xE bytes: the rest is tail padding
    static_assert(offsetof(BuildUpSelectMesOffsets, lang4And5) == 0x8);
    static_assert(offsetof(BuildUpSelectMesOffsets, lang6) == 0xC);
    // the x and y offsets (signed bytes) of the help window per menuLanguage
    constexpr uint32_t kBuildUpSelectMesOffsets = 0x293358;
    inline BuildUpSelectMesOffsets &buildUpSelectMesOffsets(uint8_t *ram) { return *Ptr<BuildUpSelectMesOffsets>{ram, kBuildUpSelectMesOffsets}; }
    // </view BuildUpSelectMesOffsets>

    // <view BuyMoneyCheckTable>
    // A three-word table of the shop's money check (@1465, 0x2927A0 in .bss/.data; src/itemshop.cpp BuyMoneyCheck2): a typed view.
    struct BuyMoneyCheckTable
    {
        uint8_t gap000[0x8];
        uint32_t word08; // + 0x08: used by BuyMoneyCheck2: copied to the stack with the rest of the table and not read there
    };
    static_assert(sizeof(BuyMoneyCheckTable) == 0xC);
    static_assert(offsetof(BuyMoneyCheckTable, word08) == 0x8);
    // a three-word table copied to BuyMoneyCheck2's stack
    constexpr uint32_t kBuyMoneyCheckTable = 0x2927A0;
    inline BuyMoneyCheckTable &buyMoneyCheckTable(uint8_t *ram) { return *Ptr<BuyMoneyCheckTable>{ram, kBuyMoneyCheckTable}; }
    // </view BuyMoneyCheckTable>

    // <view CCameraFollow>
    // The town's follow camera (EditCamera, 0x1D34840 in .bss; a CCameraFollow, 752 bytes; src/editinit.cpp): a typed view.
    struct CCameraFollow
    {
        uint8_t gap000[0x2A8];
        uint32_t speed; // + 0x2A8: the camera's speed (float bits; CCamera's constructor argument, 1.0 when 0 or less): Step turns angle toward angleTarget by speed / 2 (at most all the way), and at once under gp - 0x7F0C
        uint32_t angleH; // + 0x2AC: the horizontal angle CCamera::Step works out (float bits): when following is off, Step copies it into angleTarget and angle
        uint8_t gap2B0[0x4];
        uint32_t word2B4; // + 0x2B4: a float the CCamera constructor sets (gp - 0x7F34); 1.0 from EditInit; used by EditInit
        uint32_t vtable; // + 0x2B8: the vtable pointer (CCameraFollow's, 0x2A1090; CCamera's 0x2A10B0 before; set by __ct and __dt)
        uint8_t gap2BC[0x4];
        uint32_t followX; // + 0x2C0: the point followed's x (float bits; a 4-float vector from + 0x2C0: SetFollow; the eye is placed around it at distance and angle, and looked at)
        uint32_t followY; // + 0x2C4: the point followed's y (float bits; the eye's y is it + height)
        uint32_t followZ; // + 0x2C8: the point followed's z (float bits)
        uint32_t followW; // + 0x2CC: the point followed's fourth float (copied by __as; Stay copies the camera's next look-at point (+ 0x290) into the 4 floats while following)
        uint32_t distance; // + 0x2D0: the distance from the point followed (float bits; SetDistance, AddDistance, the constructor's first float)
        uint32_t height; // + 0x2D4: the height above the point followed (float bits; SetHeight, AddHeight, the constructor's second float)
        uint32_t angleTarget; // + 0x2D8: the angle around the point followed that Step turns to (float bits; SetAngle, AddAngle, the constructor's third float)
        uint32_t angle; // + 0x2DC: the angle around the point followed it is at (float bits; SetAngleSoon sets both, GetAngle returns it)
        uint32_t following; // + 0x2E0: whether it follows the point (1 from the constructor and FollowOn, 0 from FollowOff): Step and Stay place the camera only then
        uint8_t gap2E4[0xC];
    };
    static_assert(sizeof(CCameraFollow) == 0x2F0);
    static_assert(offsetof(CCameraFollow, speed) == 0x2A8);
    static_assert(offsetof(CCameraFollow, angleH) == 0x2AC);
    static_assert(offsetof(CCameraFollow, word2B4) == 0x2B4);
    static_assert(offsetof(CCameraFollow, vtable) == 0x2B8);
    static_assert(offsetof(CCameraFollow, followX) == 0x2C0);
    static_assert(offsetof(CCameraFollow, followY) == 0x2C4);
    static_assert(offsetof(CCameraFollow, followZ) == 0x2C8);
    static_assert(offsetof(CCameraFollow, followW) == 0x2CC);
    static_assert(offsetof(CCameraFollow, distance) == 0x2D0);
    static_assert(offsetof(CCameraFollow, height) == 0x2D4);
    static_assert(offsetof(CCameraFollow, angleTarget) == 0x2D8);
    static_assert(offsetof(CCameraFollow, angle) == 0x2DC);
    static_assert(offsetof(CCameraFollow, following) == 0x2E0);
    // the town's follow camera (EditCamera)
    constexpr uint32_t kEditCamera = 0x1D34840;
    inline CCameraFollow &editCamera(uint8_t *ram) { return *Ptr<CCameraFollow>{ram, kEditCamera}; }
    // </view CCameraFollow>

    // <view CHitMark>
    // The dungeon's weapon crash effect (WeaponCrashEffect, 0x1EBDAE0 in the dungeon overlay's .bss; a CHitMark, 1,632 bytes; src/overlaystatics.cpp): a typed view.
    struct CHitMark
    {
        uint32_t mass; // + 0x0: its mass (float bits; CObject's SetMass, Initialize's argument)
        uint8_t gap004[0xC];
        FVector position; // + 0x10: its position (CObject's: the setters write x, y, z)
        FVector velocity; // + 0x20: its velocity (CObject's)
        FVector acceleration; // + 0x30: its acceleration (CObject's)
        FVector gravity; // + 0x40: its gravity (CObject's)
        FVector moment; // + 0x50: its moment (CObject's; 1.0 each from Initialize)
        FVector rotation; // + 0x60: its rotation (CObject's: Euler angles, radians)
        FVector rotVelocity; // + 0x70: its rotation's velocity (CObject's)
        FVector rotAcceleration; // + 0x80: its rotation's acceleration (CObject's)
        FVector scale; // + 0x90: its scale (CObject's: 1.0 each from Initialize)
        uint32_t vtable; // + 0xA0: the vtable pointer (CHitMark's, 0x2A1720), set by the static constructor
        uint8_t gap0A4[0xC];
        FVector sparkPos[32]; // + 0xB0: the sparks' places (Set starts them; Step adds the velocity each step and tests this y plus the y of the vector at + 0x10 against floorY)
        FVector sparkVel[32]; // + 0x2B0: the sparks' velocities (Set sets them; Step adds them to the places and takes fallAccel off the y)
        uint32_t sparkLife[32]; // + 0x4B0: the sparks' lives (float bits; Set sets them; Step takes fadeStep off; a spark ends at 0.1 or less)
        uint8_t gap530[0x90];
        uint32_t fadeStep; // + 0x5C0: taken off each spark's life (+0x4B0) every step; a spark ends at 0.1 or less (Set's 2nd float, float bits)
        uint32_t spread; // + 0x5C4: the sparks' random velocity spread (Set's 1st float; Step takes gp-0x7F00 off it each step; float bits)
        uint32_t fallAccel; // + 0x5C8: taken off each spark's y velocity (+0x2B4) every step (Set's 3rd float; float bits)
        uint32_t speed; // + 0x5CC: scales the normalized direction the sparks fly in (Set's 4th float; float bits)
        uint32_t word5D0; // + 0x5D0: 32 (Initialize sets it)
        uint32_t sparkOn[32]; // + 0x5D4: flag per spark: it is live (Initialize clears them, Set sets them; Step clears one when its life runs out)
        uint32_t sparkCount; // + 0x654: the sparks Step and Draw run through (Set sets 32; Step takes 1 off as each ends)
        uint32_t kind; // + 0x658: the mark's kind (Set's int; Draw picks its sprite by 2, 3, 4 or other)
        uint32_t floorY; // + 0x65C: the floor's y: a spark at or below it has its y velocity scaled by gp-0x7F04 (Set's 5th float; float bits)
    };
    static_assert(sizeof(CHitMark) == 0x660);
    static_assert(offsetof(CHitMark, scale) == 0x90);
    static_assert(offsetof(CHitMark, rotAcceleration) == 0x80);
    static_assert(offsetof(CHitMark, rotVelocity) == 0x70);
    static_assert(offsetof(CHitMark, rotation) == 0x60);
    static_assert(offsetof(CHitMark, moment) == 0x50);
    static_assert(offsetof(CHitMark, gravity) == 0x40);
    static_assert(offsetof(CHitMark, acceleration) == 0x30);
    static_assert(offsetof(CHitMark, velocity) == 0x20);
    static_assert(offsetof(CHitMark, position) == 0x10);
    static_assert(offsetof(CHitMark, mass) == 0x0);
    static_assert(offsetof(CHitMark, vtable) == 0xA0);
    static_assert(offsetof(CHitMark, sparkPos) == 0xB0);
    static_assert(offsetof(CHitMark, sparkVel) == 0x2B0);
    static_assert(offsetof(CHitMark, sparkLife) == 0x4B0);
    static_assert(offsetof(CHitMark, fadeStep) == 0x5C0);
    static_assert(offsetof(CHitMark, word5D0) == 0x5D0);
    static_assert(offsetof(CHitMark, sparkOn) == 0x5D4);
    static_assert(offsetof(CHitMark, spread) == 0x5C4);
    static_assert(offsetof(CHitMark, fallAccel) == 0x5C8);
    static_assert(offsetof(CHitMark, speed) == 0x5CC);
    static_assert(offsetof(CHitMark, sparkCount) == 0x654);
    static_assert(offsetof(CHitMark, kind) == 0x658);
    static_assert(offsetof(CHitMark, floorY) == 0x65C);
    // the dungeon's weapon crash effect (WeaponCrashEffect)
    constexpr uint32_t kWeaponCrashEffect = 0x1EBDAE0; // in the dungeon overlay
    inline CHitMark &weaponCrashEffect(uint8_t *ram) { return *Ptr<CHitMark>{ram, kWeaponCrashEffect}; }
    // </view CHitMark>

    // <view CHitPointMark>
    // The dungeon's hit marks (MyHitPointMark, 16 CHitPointMark of 32 bytes at 0x1EC4940 in the dungeon overlay's .bss/.data; src/dunbattle.cpp BtCheckDamageProc): a typed view.
    struct CHitPointMark
    {
        uint8_t gap000[0x10];
        uint32_t timer; // + 0x10: frames left to show (16 when set by BtCheckDamageProc; Step hides the mark at 0)
        uint32_t blink; // + 0x14: the blink: toggled every fourth frame by Step; the sprite is drawn while 1
        uint32_t shown; // + 0x18: 1 while the mark is shown (set by BtCheckDamageProc)
        uint8_t gap01C[0x1E4];
    };
    static_assert(sizeof(CHitPointMark) == 0x200);
    static_assert(offsetof(CHitPointMark, timer) == 0x10);
    static_assert(offsetof(CHitPointMark, blink) == 0x14);
    static_assert(offsetof(CHitPointMark, shown) == 0x18);
    // the dungeon's hit point marks (16 of 32 bytes; this view is the first)
    constexpr uint32_t kMyHitPointMark = 0x1EC4940; // in the dungeon overlay
    inline CHitPointMark &myHitPointMark(uint8_t *ram) { return *Ptr<CHitPointMark>{ram, kMyHitPointMark}; }
    // </view CHitPointMark>

    // <view CMainChara>
    // The town's main character (MainChara, 0x1D331C0 in .bss; a CMainChara, 4,768 bytes; src/editinit.cpp, src/statics.cpp): a typed view.
    struct CMainChara
    {
        CCharacter chara; // + 0x00: its character (CCharacter: the vtable CCharacter's (0x2A12B0), then CMainChara's (0x2A11E0), set by the static constructor; EdLoadMainChara gives the root frame attribute 4; GotoInterior, EditLoop and TalkMode set the motion; MainEditMode the cloth's wind)
        uint32_t word11B0; // + 0x11B0: zeroed by Initialize after CCharacter::Initialize; used by Initialize
        uint32_t word11B4; // + 0x11B4: zeroed by Initialize; used by Initialize
        uint32_t word11B8; // + 0x11B8: zeroed by Initialize; used by Initialize
        uint8_t gap11BC[0x4];
        uint32_t word11C0; // + 0x11C0: zeroed by Initialize; used by Initialize
        uint32_t word11C4; // + 0x11C4: zeroed by Initialize; used by Initialize
        uint32_t word11C8; // + 0x11C8: zeroed by Initialize; used by Initialize
        uint32_t word11CC; // + 0x11CC: zeroed by Initialize; used by Initialize
        uint32_t word11D0; // + 0x11D0: used by EditLoop, EditInLoop: when nonzero the event at + 0x1220 is run (EditLoop) or taken as the start event (EditInLoop)
        uint8_t gap11D4[0x4C];
        uint16_t eventNo; // + 0x1220: an event number (int16): run by EditLoop (RunEvent) when + 0x11D0 is set and above 0, then cleared; EditInLoop's start event
        uint16_t townFootSound; // + 0x1222: the foot sound's id (int16; EdMoveChara passes it to CCharacter::SetFootSoundID)
        uint8_t gap1224[0xC];
        uint32_t word1230; // + 0x1230: a flag: when set, EdMoveChara checks + 0x1284 for 0xA
        uint8_t gap1234[0x50];
        uint16_t half1284; // + 0x1284: an int16 EdMoveChara compares with 0xA while + 0x1230 is set
        uint8_t gap1286[0x1A];
    };
    static_assert(sizeof(CMainChara) == 0x12A0);
    static_assert(offsetof(CMainChara, half1284) == 0x1284);
    static_assert(offsetof(CMainChara, word1230) == 0x1230);
    static_assert(offsetof(CMainChara, townFootSound) == 0x1222);
    static_assert(offsetof(CMainChara, chara) == 0x0);
    static_assert(offsetof(CMainChara, word11B0) == 0x11B0);
    static_assert(offsetof(CMainChara, word11B4) == 0x11B4);
    static_assert(offsetof(CMainChara, word11B8) == 0x11B8);
    static_assert(offsetof(CMainChara, word11C0) == 0x11C0);
    static_assert(offsetof(CMainChara, word11C4) == 0x11C4);
    static_assert(offsetof(CMainChara, word11C8) == 0x11C8);
    static_assert(offsetof(CMainChara, word11CC) == 0x11CC);
    static_assert(offsetof(CMainChara, word11D0) == 0x11D0);
    static_assert(offsetof(CMainChara, eventNo) == 0x1220);
    // the town's main character (MainChara; world().edChara points to it)
    constexpr uint32_t kTownMainChara = 0x1D331C0;
    inline CMainChara &townMainChara(uint8_t *ram) { return *Ptr<CMainChara>{ram, kTownMainChara}; }
    // </view CMainChara>

    // <view TownPartsFile>
    // The town's parts as saved (CEditGround::Save writes it to a file, Load reads it back; the save data keeps only the
    // records, CSaveData::GetParts): an 8-byte header, then 16-byte TownPartsRecords from recordsOffset, -1 ending them.
    struct TownPartsFile
    {
        uint16_t count; // + 0x00: the records (int16)
        uint16_t size; // + 0x02: the file's size in bytes, the end record included
        uint16_t recordsOffset; // + 0x04: where the records start (8)
        uint8_t gap006[0x2];
    };
    static_assert(sizeof(TownPartsFile) == 0x8);
    static_assert(offsetof(TownPartsFile, count) == 0x0);
    static_assert(offsetof(TownPartsFile, size) == 0x2);
    static_assert(offsetof(TownPartsFile, recordsOffset) == 0x4);
    // </view TownPartsFile>

    // <view TownPartsRecord>
    // A placed part of the town as saved (16 bytes; CEditGround::Save, Load: SetMapParts puts it back).
    struct TownPartsRecord
    {
        uint16_t partsNo; // + 0x00: the part's number (int16: the CMapParts' index, or the table part of its kind; -1 ends the records)
        uint16_t turns; // + 0x02: its quarter turns (int16; CMapParts.turns)
        uint32_t x; // + 0x04: its position's x (float bits; Load adds 1.0 back)
        uint32_t y; // + 0x08: its position's y (float bits)
        uint32_t z; // + 0x0C: its position's z (float bits)
    };
    static_assert(sizeof(TownPartsRecord) == 0x10);
    static_assert(offsetof(TownPartsRecord, partsNo) == 0x0);
    static_assert(offsetof(TownPartsRecord, turns) == 0x2);
    static_assert(offsetof(TownPartsRecord, x) == 0x4);
    static_assert(offsetof(TownPartsRecord, y) == 0x8);
    static_assert(offsetof(TownPartsRecord, z) == 0xC);
    // </view TownPartsRecord>

    // <view MapPartsRow>
    // A row of CEditGround::RequestCheck's parts table (0x100 bytes; 24 rows on its stack, one per part number, each
    // the placed CMapParts of that number in the town's order, 0 after them): the Georama request checks
    // (YellowRequest, MuskaRequest, QueensRequest, NornRequest, MatatagiRequest: CMapParts *(*)[64]) look at its cells.
    struct MapPartsRow
    {
        uint32_t parts[64]; // + 0x00: the placed parts of the row's number (CMapParts pointers; 0 none)
    };
    static_assert(sizeof(MapPartsRow) == 0x100);
    static_assert(offsetof(MapPartsRow, parts) == 0x0);
    // </view MapPartsRow>

    // <view CMapParts>
    // A map part (CMapParts, 0x2A0 bytes: the interior's 10 (InteriorParts at 0x1D4D5F0 in .bss/.data; src/editin.cpp EditInLoop, LoadData), the town editor's in CEditGround): a typed view.
    struct CMapParts
    {
        uint32_t mass; // + 0x0: its mass (float bits; CObject's SetMass, Initialize's argument)
        uint8_t gap004[0xC];
        uint32_t positionX; // + 0x10: the position's x (CObject's; float bits; a vector at +0x10)
        uint32_t positionY; // + 0x14: the position's y (CObject's; float bits)
        uint32_t positionZ; // + 0x18: the position's z (CObject's; float bits)
        uint32_t positionW; // + 0x1C: its position's w (CObject's)
        FVector velocity; // + 0x20: its velocity (CObject's)
        FVector acceleration; // + 0x30: its acceleration (CObject's)
        FVector gravity; // + 0x40: its gravity (CObject's)
        FVector moment; // + 0x50: its moment (CObject's; 1.0 each from Initialize)
        uint32_t rotationX; // + 0x60: the rotation's x (CObject's; float bits, radians; a vector at +0x60)
        uint32_t rotationY; // + 0x64: the rotation's y (CObject's; float bits, radians; turns x pi/2; CheckBox uses it)
        uint32_t rotationZ; // + 0x68: the rotation's z (CObject's; float bits, radians)
        uint32_t rotationW; // + 0x6C: its rotation's w (CObject's)
        FVector rotVelocity; // + 0x70: its rotation's velocity (CObject's)
        FVector rotAcceleration; // + 0x80: its rotation's acceleration (CObject's)
        FVector scale; // + 0x90: its scale (CObject's: 1.0 each from Initialize)
        uint32_t vtable; // + 0xA0: the vtable pointer (CObject's slot; its +0x14 is SetPosition, +0x30 SetRotation)
        uint8_t gap0A4[0xC];
        uint32_t frames[4]; // + 0xB0: the frames drawn, one per level of detail (CFrameVu1 *; CObjectFrame's: Initialize sets the first and zeroes the others, SetFrame sets one; Draw draws the first, DrawLOD picks one); the first: the part's CFrame pointer (EditInLoop's SetCameraPos frame; LoadData copies each part's into its map record's +0x14)
        uint32_t changed; // + 0xC0: set by SetRotation and the like (CObjectFrame's)
        uint32_t shown; // + 0xC4: flag: the part is drawn (CObjectFrame's; Draw and DrawLOD skip it at 0)
        uint8_t gap0C8[0x8];
        uint32_t collisionFrame; // + 0xD0: the part's collision frame (CFrame *; LoadCollisionFile in LoadPTS and LoadMapObject, 0 without one; CopyCMapParts copies it with CopyFrame; CMapObject::GetCollisionFrame returns it placed at the part)
        uint32_t extraModelA; // + 0xD4: a further model frame (CFrameVu1 *; LoadMDSFile of the object's file list + 0x10 in LoadMapObject; CopyCMapParts copies it with CopyFrameVu1)
        uint32_t extraModelB; // + 0xD8: a further model frame (CFrameVu1 *; LoadMDSFile of the object's file list + 0x18 in LoadMapObject; CopyCMapParts copies it with CopyFrameVu1)
        uint32_t collisionFrame2; // + 0xDC: a second collision frame (CFrame *; LoadCollisionFile in LoadPTS and LoadMapObject's file list + 0x20, else 0; CopyCMapParts copies it and sets the part's position and rotation on it)
        uint8_t gap0E0[0x4];
        uint32_t category; // + 0xE4: its draw category (CMapObject's; -1 by Initialize; a town map record's + 0x248): CEditGround::Draw, DrawWater and DrawRipple take only the parts whose category is their int argument, DrawPartsCursor draws the part's model only when it is its last int
        uint32_t index; // + 0xE8: the object's number in its table (CMapObject's; -1 free)
        uint8_t gap0EC[0x4];
        uint32_t partsNo; // + 0xF0: its number in the town parts table edBuildParts (GetPartsInfo's index; -1 by Initialize)
        uint32_t areaNo; // + 0xF4: the edit area it stands in (-1 by Initialize)
        uint32_t turns; // + 0xF8: its direction in quarter turns (SetRotY sets it and the rotation's y; GetWidth and GetHeight swap on odd turns)
        uint32_t lastLodFrame; // + 0xFC: the last non-null frame of the four at +0xB0
        uint32_t word100; // + 0x100: used by Initialize (0 there)
        uint32_t subFrame; // + 0x104: a further frame (CFrameVu1 *; FrameObjectOnOff switches it; CopyCMapParts copies it)
        uint32_t partsInfo; // + 0x108: the part's info record (width at +0x1C, depth at +0x20, data at +0xE4; 0 none)
        uint32_t word10C; // + 0x10C: used by LoadPTS (a count from the PTS file's +0x74, of the 0xC0-byte entries at +0x110)
        uint32_t word110; // + 0x110: used by LoadPTS (a pointer from the PTS file's +0x70, to 0xC0-byte entries)
        uint32_t word114; // + 0x114: used by SetMapParts (a map record's +0x240)
        uint32_t partsKind; // + 0x118: the part's kind (a map record's + 0x244, SetMapParts): CEditArea::CheckParts checks a kind 2 or 4 part's altitude (GetAlt_i) and a kind 5's extras (GetPartsExtra); SetMapParts treats 3 and 5 alike; the parts cursor and the map info read it
        uint32_t liftY; // + 0x11C: the raise DrawLOD draws it by (float bits; a map record's +0x264: above 1 a fixed lift, else the view depth / 1000 times this)
        uint32_t word120; // + 0x120: used by Initialize (-1.0 there)
        uint8_t gap124[0xC];
        uint32_t bboxMaxX; // + 0x130: the bounds' largest x (float bits; a vector at +0x130 from VectorMaxMin in LoadPTS)
        uint8_t gap134[0x4];
        uint32_t bboxMaxZ; // + 0x138: the bounds' largest z (float bits)
        uint32_t bboxMaxW; // + 0x13C: the bounds' largest w (float bits, 1.0)
        uint32_t bboxMinX; // + 0x140: the bounds' smallest x (float bits; a vector at +0x140)
        uint8_t gap144[0x4];
        uint32_t bboxMinZ; // + 0x148: the bounds' smallest z (float bits)
        uint32_t bboxMinW; // + 0x14C: the bounds' smallest w (float bits, 1.0)
        uint8_t gap150[0x80];
        uint32_t unitSize; // + 0x1D0: its edit area's grid unit size (float bits)
        uint32_t word1D4; // + 0x1D4: used by Initialize (0 there)
        uint32_t effectUsed[24]; // + 0x1D8: its effect slots in use (EnterPartsEffect takes the first free one; the edit mode's draw runs the used)
        uint32_t effects[24]; // + 0x238: the slots' effects (EDIT_EFFECT_INFO *: the map info's partsEffects entries, InitEditEffect set up)
        uint8_t gap298[0x8];
    };
    static_assert(sizeof(CMapParts) == 0x2A0);
    static_assert(offsetof(CMapParts, effects) == 0x238);
    static_assert(offsetof(CMapParts, effectUsed) == 0x1D8);
    static_assert(offsetof(CMapParts, changed) == 0xC0);
    static_assert(offsetof(CMapParts, scale) == 0x90);
    static_assert(offsetof(CMapParts, rotAcceleration) == 0x80);
    static_assert(offsetof(CMapParts, rotVelocity) == 0x70);
    static_assert(offsetof(CMapParts, rotationW) == 0x6C);
    static_assert(offsetof(CMapParts, moment) == 0x50);
    static_assert(offsetof(CMapParts, gravity) == 0x40);
    static_assert(offsetof(CMapParts, acceleration) == 0x30);
    static_assert(offsetof(CMapParts, velocity) == 0x20);
    static_assert(offsetof(CMapParts, positionW) == 0x1C);
    static_assert(offsetof(CMapParts, mass) == 0x0);
    static_assert(offsetof(CMapParts, category) == 0xE4);
    static_assert(offsetof(CMapParts, positionX) == 0x10);
    static_assert(offsetof(CMapParts, positionY) == 0x14);
    static_assert(offsetof(CMapParts, positionZ) == 0x18);
    static_assert(offsetof(CMapParts, rotationX) == 0x60);
    static_assert(offsetof(CMapParts, rotationY) == 0x64);
    static_assert(offsetof(CMapParts, rotationZ) == 0x68);
    static_assert(offsetof(CMapParts, vtable) == 0xA0);
    static_assert(offsetof(CMapParts, frames) == 0xB0);
    static_assert(offsetof(CMapParts, shown) == 0xC4);
    static_assert(offsetof(CMapParts, collisionFrame) == 0xD0);
    static_assert(offsetof(CMapParts, extraModelA) == 0xD4);
    static_assert(offsetof(CMapParts, extraModelB) == 0xD8);
    static_assert(offsetof(CMapParts, collisionFrame2) == 0xDC);
    static_assert(offsetof(CMapParts, index) == 0xE8);
    static_assert(offsetof(CMapParts, partsNo) == 0xF0);
    static_assert(offsetof(CMapParts, areaNo) == 0xF4);
    static_assert(offsetof(CMapParts, turns) == 0xF8);
    static_assert(offsetof(CMapParts, lastLodFrame) == 0xFC);
    static_assert(offsetof(CMapParts, word100) == 0x100);
    static_assert(offsetof(CMapParts, subFrame) == 0x104);
    static_assert(offsetof(CMapParts, partsInfo) == 0x108);
    static_assert(offsetof(CMapParts, word10C) == 0x10C);
    static_assert(offsetof(CMapParts, word110) == 0x110);
    static_assert(offsetof(CMapParts, word114) == 0x114);
    static_assert(offsetof(CMapParts, partsKind) == 0x118);
    static_assert(offsetof(CMapParts, liftY) == 0x11C);
    static_assert(offsetof(CMapParts, word120) == 0x120);
    static_assert(offsetof(CMapParts, bboxMaxX) == 0x130);
    static_assert(offsetof(CMapParts, bboxMaxZ) == 0x138);
    static_assert(offsetof(CMapParts, bboxMaxW) == 0x13C);
    static_assert(offsetof(CMapParts, bboxMinX) == 0x140);
    static_assert(offsetof(CMapParts, bboxMinZ) == 0x148);
    static_assert(offsetof(CMapParts, bboxMinW) == 0x14C);
    static_assert(offsetof(CMapParts, unitSize) == 0x1D0);
    static_assert(offsetof(CMapParts, word1D4) == 0x1D4);
    // the interior's map parts (an array of 10 CMapParts, 0x2A0 bytes each)
    constexpr uint32_t kInteriorMapParts = 0x1D4D5F0; // 10 of them
    inline CMapParts &interiorMapParts(uint8_t *ram, uint32_t i) { return *Ptr<CMapParts>{ram, kInteriorMapParts + i * 0x2A0}; }
    // </view CMapParts>

    // <view CRandomItem>
    // The dungeon's main random items (MainRandomItem, a CRandomItem, 0x1EA76C0 in the dungeon overlay's .bss; dunRandomItem; src/dunmain.cpp BtCleatRandomMap, BtCleatFreeMap): a typed view.
    struct CRandomItem
    {
        uint32_t freeMapTexture; // + 0x00: the free map's texture (dunFreeMapTexture), set when a floor is built
        uint8_t gap004[0xC];
        FVector places[32]; // + 0x10: the 32 items' places (Set copies its vector, the height raised by 1.75; Draw draws the item there, MapSymbolDraw marks x and z)
        uint32_t dists[32]; // + 0x210: the items' distance from the character (float bits; CheckPosition's DistVector to the point at 0x1EA1D30)
        uint32_t kinds[32]; // + 0x290: the items' kinds (Set's first int; -1 = a free slot: CheckID takes the first, Step, Draw and CheckItemNo skip it)
        uint32_t amounts[32]; // + 0x310: the items' amount (Set's second int; -1: an item, itemNos; else money: CheckPosition adds it up and shows it with HitValueEntry; Draw and MapSymbolDraw pick the sprite by it)
        uint32_t states[32]; // + 0x390: the items' states (0 from Set; Step moves a 0 to 1 once its phase passes gp - 0x7F50, with a sound)
        uint32_t phases[32]; // + 0x410: the items' phases (float bits; 0 from Set; Step moves it on in state 0; Draw raises the item by 8 x its sine)
        uint32_t phase; // + 0x490: a phase (float bits): Step adds gp-0x7A64 and takes pi off past pi; CheckID zeroes it when no item slot is free
        uint32_t pendingItems[32]; // + 0x494: an item that could not be taken (-1 from Set; CheckPosition puts its number when CheckItemGet says 0 and frees the slot; checkEvent clears the first)
        uint32_t getErrors[32]; // + 0x514: the items' get error (0 from Set; CheckPosition keeps CheckItemGet's non-zero answer, cleared once the character is 8.5 away; checkErr reports the first under 3 and sets it to 3)
        uint32_t itemNos[32]; // + 0x594: the items' item numbers (Set's third int; -1 none: Step plays sound 0xDD for it, else 0xDE; CheckItemNo looks for one)
        uint8_t gap614[0xC];
    };
    static_assert(sizeof(CRandomItem) == 0x620);
    static_assert(offsetof(CRandomItem, getErrors) == 0x514);
    static_assert(offsetof(CRandomItem, pendingItems) == 0x494);
    static_assert(offsetof(CRandomItem, amounts) == 0x310);
    static_assert(offsetof(CRandomItem, dists) == 0x210);
    static_assert(offsetof(CRandomItem, freeMapTexture) == 0x0);
    static_assert(offsetof(CRandomItem, places) == 0x10);
    static_assert(offsetof(CRandomItem, kinds) == 0x290);
    static_assert(offsetof(CRandomItem, states) == 0x390);
    static_assert(offsetof(CRandomItem, phases) == 0x410);
    static_assert(offsetof(CRandomItem, phase) == 0x490);
    static_assert(offsetof(CRandomItem, itemNos) == 0x594);
    // the dungeon's main random items (CRandomItem; dunRandomItem)
    constexpr uint32_t kMainRandomItem = 0x1EA76C0; // in the dungeon overlay
    inline CRandomItem &mainRandomItem(uint8_t *ram) { return *Ptr<CRandomItem>{ram, kMainRandomItem}; }
    // the dungeon's second random items (CRandomItem)
    constexpr uint32_t kSubRandomItem = 0x1EA7CE0; // in the dungeon overlay
    inline CRandomItem &subRandomItem(uint8_t *ram) { return *Ptr<CRandomItem>{ram, kSubRandomItem}; }
    // </view CRandomItem>

    // <view CShotEffect>
    // The dungeon's main character's shot effect (CharaMainEffect, 0x1E8DA60 in the dungeon overlay's .bss; a CSHOT_EFFECT, 41,312 bytes: a CCharacter at +0x10 and eight more at +0x11C0; src/overlaystatics.cpp): a typed view.
    struct CShotEffect
    {
        uint32_t shotData; // + 0x00: the effect's BT_SHOT_EFFECT record (a pointer; Entry and Entry2 store their first argument, only when it is 0; 0 from Initialize = no effect: Draw draws nothing, Set prints an error; SetAttribute writes the record's + 0x40)
        uint8_t gap004[0xC];
        CCharacter chara; // + 0x10: the effect's own character (its vtable, CCharacter's 0x2A12B0, set by the static constructor)
        CCharacter charas[8]; // + 0x11C0: eight more characters (the effect's parts)
        FVector partVecs[8]; // + 0x9F40: a vector per part: Step adds its x, y and z to the part's place and passes it to checkCollision (its w set to 1.0 when the record's + 0x44 is 3)
        uint16_t setArg3[8]; // + 0x9FC0: the parts' value from Set's fifth argument (int, kept as a half; Set's r9)
        uint32_t recWord38[8]; // + 0x9FD0: the parts' copy of the record's + 0x38 (BtShotEffect.word38; Set copies it, Step reads it)
        uint16_t steps[8]; // + 0x9FF0: the parts' step (int16, 0 to 3: indexes the record's speeds, radii, motions and sounds; 0, 1 when its first motion is -1, or Set's last argument)
        uint16_t partOn[8]; // + 0xA000: the parts' on flags (1 from Set; 0 from Initialize and OffEffect; Draw and EndEffect read them)
        uint32_t damages[8]; // + 0xA010: the parts' damage (Set copies the record's + 0x3C; SetDmg)
        uint32_t wepStatus[8]; // + 0xA030: the parts' weapon status (1 from Set; SetWepStatus; Step copies it to the collision entry's + 0x6C)
        uint16_t userIds[8]; // + 0xA050: the parts' user id (Set's third argument, kept as a half; userIds2 the second)
        uint16_t userIds2[8]; // + 0xA060: the parts' second user id (1 from Set; SetUserID2; Step reads it)
        uint32_t setArg2[8]; // + 0xA070: the parts' value from Set's fourth argument (int; Set's r8)
        uint32_t vsMonsters[8]; // + 0xA090: the parts' monster string (SetVsMonster's char *; Step copies it to the collision entry's + 0x64)
        uint32_t loops[8]; // + 0xA0B0: the parts' loop setting (-1 from Set; SetLoop; Step reads it)
        uint32_t randomRates[8]; // + 0xA0D0: the parts' random rate (float bits; -1.0 from Set; SetRandomRate; Draw reads it)
        uint32_t lifeTimes[8]; // + 0xA0F0: the parts' life time in frames (-1 from Set; SetLifeTime; Step counts a positive one down)
        uint32_t enemyAttrs[8]; // + 0xA110: the parts' enemy attribute (1 from Set; SetEnemyAttr; Step reads it)
        uint8_t noSound[8]; // + 0xA130: the parts' no-sound flags (0 from Set; SetNoSound; Step reads them)
        uint8_t waits[8]; // + 0xA138: the parts' wait (0 from Set; SetWait; Step reads it)
        uint8_t gapA140[0x8];
        uint32_t wordA148; // + 0xA148: cleared by Set (no reader found)
        uint32_t partCount; // + 0xA14C: the parts (4 from Initialize; Entry and Entry2 store it; ReEntry goes up to it)
        uint32_t lastPart; // + 0xA150: the part Set filled last (-1 from Initialize): SetLoop, SetDmg, SetLifeTime and the other setters write that part's entry
        uint32_t textureGroup; // + 0xA154: the effect's texture group (Entry's and Entry2's int argument): Entry hands it to the model's load (its vtable's + 0xC0 entry), Draw to CTextureManager::ReloadTexture
        uint8_t gapA158[0x8];
    };
    static_assert(sizeof(CShotEffect) == 0xA160);
    static_assert(offsetof(CShotEffect, setArg2) == 0xA070);
    static_assert(offsetof(CShotEffect, userIds) == 0xA050);
    static_assert(offsetof(CShotEffect, steps) == 0x9FF0);
    static_assert(offsetof(CShotEffect, recWord38) == 0x9FD0);
    static_assert(offsetof(CShotEffect, setArg3) == 0x9FC0);
    static_assert(offsetof(CShotEffect, textureGroup) == 0xA154);
    static_assert(offsetof(CShotEffect, wordA148) == 0xA148);
    static_assert(offsetof(CShotEffect, shotData) == 0x0);
    static_assert(offsetof(CShotEffect, chara) == 0x10);
    static_assert(offsetof(CShotEffect, charas) == 0x11C0);
    static_assert(offsetof(CShotEffect, partVecs) == 0x9F40);
    static_assert(offsetof(CShotEffect, partOn) == 0xA000);
    static_assert(offsetof(CShotEffect, damages) == 0xA010);
    static_assert(offsetof(CShotEffect, wepStatus) == 0xA030);
    static_assert(offsetof(CShotEffect, userIds2) == 0xA060);
    static_assert(offsetof(CShotEffect, vsMonsters) == 0xA090);
    static_assert(offsetof(CShotEffect, loops) == 0xA0B0);
    static_assert(offsetof(CShotEffect, randomRates) == 0xA0D0);
    static_assert(offsetof(CShotEffect, lifeTimes) == 0xA0F0);
    static_assert(offsetof(CShotEffect, enemyAttrs) == 0xA110);
    static_assert(offsetof(CShotEffect, noSound) == 0xA130);
    static_assert(offsetof(CShotEffect, waits) == 0xA138);
    static_assert(offsetof(CShotEffect, partCount) == 0xA14C);
    static_assert(offsetof(CShotEffect, lastPart) == 0xA150);
    // the dungeon's main character's shot effect (CharaMainEffect)
    constexpr uint32_t kCharaMainEffect = 0x1E8DA60; // in the dungeon overlay
    inline CShotEffect &charaMainEffect(uint8_t *ram) { return *Ptr<CShotEffect>{ram, kCharaMainEffect}; }
    // the dungeon's main character's crash shot effect (CharaMainEffectCrash)
    constexpr uint32_t kCharaMainEffectCrash = 0x1E97BC0; // in the dungeon overlay
    inline CShotEffect &charaMainEffectCrash(uint8_t *ram) { return *Ptr<CShotEffect>{ram, kCharaMainEffectCrash}; }
    // </view CShotEffect>

    // <view CSpriteTable>
    // The town's sprite table (SpriteTable, 0x1D48E70 in .bss; a CSpriteTable, 148 bytes; zeroed by the static constructor, src/statics.cpp; set up in src/edrun.cpp): a typed view.
    struct CSpriteTable
    {
        uint32_t entries; // + 0x00: pointer to the SPRITE_TABLE entries (0x38 bytes each; Initialize's argument; 0 from the static constructor)
        uint32_t count; // + 0x04: the entries (at most 16; 0 from the static constructor)
        uint32_t entryCount; // + 0x8: the SPRITE_TABLE entries there are (Initialize's first int; entriesEnd is entries + it x 0x38)
        uint32_t heads[16]; // + 0x0C: each layer's first SPRITE_TABLE entry (ClearPointer gives each a fresh one; DrawTable walks them by next)
        uint32_t tails[16]; // + 0x4C: each layer's entry to fill next (AddTable fills it, chains a fresh one from GetNext after it and moves on)
        uint32_t nextFree; // + 0x8C: the next free SPRITE_TABLE entry (GetNext hands it out and moves it on 0x38; ClearPointer sets it back to + 0)
        uint32_t entriesEnd; // + 0x90: the entries' end (+ 0 + Initialize's second argument * 0x38): GetNext gives 0 from here
    };
    static_assert(sizeof(CSpriteTable) == 0x94);
    static_assert(offsetof(CSpriteTable, entryCount) == 0x8);
    static_assert(offsetof(CSpriteTable, entries) == 0x0);
    static_assert(offsetof(CSpriteTable, count) == 0x4);
    static_assert(offsetof(CSpriteTable, nextFree) == 0x8C);
    static_assert(offsetof(CSpriteTable, entriesEnd) == 0x90);
    static_assert(offsetof(CSpriteTable, heads) == 0xC);
    static_assert(offsetof(CSpriteTable, tails) == 0x4C);
    // the town's sprite table (SpriteTable)
    constexpr uint32_t kSpriteTable = 0x1D48E70;
    inline CSpriteTable &spriteTable(uint8_t *ram) { return *Ptr<CSpriteTable>{ram, kSpriteTable}; }
    // the town's back sprite table (SpriteTableBack)
    constexpr uint32_t kSpriteTableBack = 0x1D48F10;
    inline CSpriteTable &spriteTableBack(uint8_t *ram) { return *Ptr<CSpriteTable>{ram, kSpriteTableBack}; }
    // </view CSpriteTable>

    // <view MgSprite>
    // A sprite to add (MG_SPRITE, CSpriteTable::AddTable's argument; the RECT form builds one on its stack with 0x80 colours).
    struct MgSprite
    {
        uint64_t tex0; // + 0x00: the texture's GS TEX0 setting (the entry's tex0)
        uint32_t u; // + 0x08: the texture rectangle's left (the entry's u)
        uint32_t v; // + 0x0C: its top (the entry's v)
        uint32_t width; // + 0x10: its width (the entry's width and texWidth)
        uint32_t height; // + 0x14: its height (the entry's height and texHeight)
        uint8_t red; // + 0x18: the red (the entry's)
        uint8_t green; // + 0x19: the green
        uint8_t blue; // + 0x1A: the blue
        uint8_t alpha; // + 0x1B: the alpha
    };
    static_assert(sizeof(MgSprite) == 0x20);
    static_assert(offsetof(MgSprite, tex0) == 0x0);
    static_assert(offsetof(MgSprite, u) == 0x8);
    static_assert(offsetof(MgSprite, v) == 0xC);
    static_assert(offsetof(MgSprite, width) == 0x10);
    static_assert(offsetof(MgSprite, height) == 0x14);
    static_assert(offsetof(MgSprite, red) == 0x18);
    static_assert(offsetof(MgSprite, green) == 0x19);
    static_assert(offsetof(MgSprite, blue) == 0x1A);
    static_assert(offsetof(MgSprite, alpha) == 0x1B);
    // </view MgSprite>

    // <view SpriteTableEntry>
    // A sprite table's entry (SPRITE_TABLE, 0x38 bytes: Initialize's pool, GetNext hands them out; AddTable fills one from an
    // MG_SPRITE, its flags moving x and y by the width and height (1, 2) or by their halves (4, 8); DrawTable draws a layer's chain).
    struct SpriteTableEntry
    {
        uint16_t x; // + 0x00: the screen x (AddTable's first int, less the width or its half by the flags)
        uint16_t y; // + 0x02: the screen y (its second int, less the height or its half)
        uint16_t width; // + 0x04: the drawn width (the sprite's)
        uint16_t height; // + 0x06: the drawn height
        uint16_t u; // + 0x08: the texture rectangle's left
        uint16_t v; // + 0x0A: its top
        uint16_t texWidth; // + 0x0C: its width
        uint16_t texHeight; // + 0x0E: its height
        uint16_t red; // + 0x10: the red
        uint16_t green; // + 0x12: the green
        uint16_t blue; // + 0x14: the blue
        uint16_t alpha; // + 0x16: the alpha
        uint8_t gap018[0x10];
        uint64_t tex0; // + 0x28: the texture's GS TEX0 setting
        uint32_t next; // + 0x30: the layer's next entry (SPRITE_TABLE *; 0 the chain's end, ClearPointer)
        uint8_t gap034[0x4];
    };
    static_assert(sizeof(SpriteTableEntry) == 0x38);
    static_assert(offsetof(SpriteTableEntry, x) == 0x0);
    static_assert(offsetof(SpriteTableEntry, y) == 0x2);
    static_assert(offsetof(SpriteTableEntry, width) == 0x4);
    static_assert(offsetof(SpriteTableEntry, height) == 0x6);
    static_assert(offsetof(SpriteTableEntry, u) == 0x8);
    static_assert(offsetof(SpriteTableEntry, v) == 0xA);
    static_assert(offsetof(SpriteTableEntry, texWidth) == 0xC);
    static_assert(offsetof(SpriteTableEntry, texHeight) == 0xE);
    static_assert(offsetof(SpriteTableEntry, red) == 0x10);
    static_assert(offsetof(SpriteTableEntry, green) == 0x12);
    static_assert(offsetof(SpriteTableEntry, blue) == 0x14);
    static_assert(offsetof(SpriteTableEntry, alpha) == 0x16);
    static_assert(offsetof(SpriteTableEntry, tex0) == 0x28);
    static_assert(offsetof(SpriteTableEntry, next) == 0x30);
    // </view SpriteTableEntry>

    // <view CashModelArgs>
    // CMainItemModel::SetCashModel's six-word local block, zeros, its first two words then set (@862, 0x27EAE0 in .data, copied to its stack; src/trushitem.cpp): a typed view.
    struct CashModelArgs
    {
        uint8_t gap000[0x10];
        uint64_t dword10; // + 0x10: words 4 and 5 (0, 0); used by SetCashModel
    };
    static_assert(sizeof(CashModelArgs) == 0x18);
    static_assert(offsetof(CashModelArgs, dword10) == 0x10);
    // SetCashModel's six-word local block (@862)
    constexpr uint32_t kCashModelArgs = 0x27EAE0;
    inline CashModelArgs &cashModelArgs(uint8_t *ram) { return *Ptr<CashModelArgs>{ram, kCashModelArgs}; }
    // </view CashModelArgs>

    // <view Caution>
    // The town editor's caution sprite's texture rect (Caution, 0x29A1C0 in .bss/.data; src/editbutton.cpp EBDraw, src/statics.cpp): a typed view.
    struct Caution
    {
        uint32_t texU; // + 0x00: the sprite's texture u (0x100 from the static constructor)
        uint32_t texV; // + 0x04: the sprite's texture v (0)
        uint32_t width; // + 0x08: the sprite's width (0x38); drawn centred on x 320
        uint32_t height; // + 0x0C: the sprite's height (0x38); drawn centred on y 224
    };
    static_assert(sizeof(Caution) == 0x10);
    static_assert(offsetof(Caution, texU) == 0x0);
    static_assert(offsetof(Caution, texV) == 0x4);
    static_assert(offsetof(Caution, width) == 0x8);
    static_assert(offsetof(Caution, height) == 0xC);
    // the caution sprite's texture rect (u, v, width, height)
    constexpr uint32_t kCaution = 0x29A1C0;
    inline Caution &caution(uint8_t *ram) { return *Ptr<Caution>{ram, kCaution}; }
    // </view Caution>

    // <view CharaChangeTexInit>
    // The quick character change loop's texture block argument's initializer (@1368, 0x294280 in .data; src/charachange.cpp): a typed view.
    struct CharaChangeTexInit
    {
        uint8_t gap000[0x10];
        uint64_t dword10; // + 0x10: used by CharaChangeLoop (the initializer's last 8 bytes, copied into its LoadTextureBlockEX argument)
    };
    static_assert(sizeof(CharaChangeTexInit) == 0x18);
    static_assert(offsetof(CharaChangeTexInit, dword10) == 0x10);
    // the initial value of CharaChangeLoop's LoadTextureBlockEX argument (its +4 then ccCursor)
    constexpr uint32_t kCharaChangeTexInit = 0x294280;
    inline CharaChangeTexInit &charaChangeTexInit(uint8_t *ram) { return *Ptr<CharaChangeTexInit>{ram, kCharaChangeTexInit}; }
    // </view CharaChangeTexInit>

    // <view CharaFirstWeapon>
    // CDngStatusData::Initialize's six characters' first weapon numbers (@781, 0x26B550 in .data, copied to its stack and not read: 0x101, 0x12B, 0x13A, 0x14B, 0x15B, 0x16B; src/dngstatus.cpp): a typed view.
    struct CharaFirstWeapon
    {
        uint8_t gap000[0x10];
        uint64_t chara45; // + 0x10: characters 4 and 5's (0x15B, 0x16B; two words in one doubleword)
    };
    static_assert(sizeof(CharaFirstWeapon) == 0x18);
    static_assert(offsetof(CharaFirstWeapon, chara45) == 0x10);
    // Initialize's six characters' first weapon numbers (@781)
    constexpr uint32_t kCharaFirstWeapon = 0x26B550;
    inline CharaFirstWeapon &charaFirstWeapon(uint8_t *ram) { return *Ptr<CharaFirstWeapon>{ram, kCharaFirstWeapon}; }
    // </view CharaFirstWeapon>

    // <view CharaHitHeights>
    // The heights added to the player's y by the active character (@345, six floats, at 0x26AFE0, 0x27EB70 and 0x1DC1B40 in .data; src/shotfirebar.cpp checkCollision): a typed view.
    struct CharaHitHeights
    {
        uint8_t gap000[0x10];
        uint64_t heights45; // + 0x10: characters 4's and 5's heights (two floats; the index the byte at dunStatus + 4)
    };
    static_assert(sizeof(CharaHitHeights) == 0x18);
    static_assert(offsetof(CharaHitHeights, heights45) == 0x10);
    // the heights added to the player's y by character for the shot check
    constexpr uint32_t kCharaHitHeights = 0x26AFE0;
    inline CharaHitHeights &charaHitHeights(uint8_t *ram) { return *Ptr<CharaHitHeights>{ram, kCharaHitHeights}; }
    // the same table, the dungeon's copy (@345: BtCheckDamageProc and the camera's)
    constexpr uint32_t kDunCharaHitHeights = 0x1DC1B40; // in the dungeon overlay
    inline CharaHitHeights &dunCharaHitHeights(uint8_t *ram) { return *Ptr<CharaHitHeights>{ram, kDunCharaHitHeights}; }
    // the same table, the monster units' copy (@345 in monstorunit)
    constexpr uint32_t kUnitCharaHitHeights = 0x27EB70;
    inline CharaHitHeights &unitCharaHitHeights(uint8_t *ram) { return *Ptr<CharaHitHeights>{ram, kUnitCharaHitHeights}; }
    // </view CharaHitHeights>

    // <view CharaStatusInit4348>
    // CDngStatusData::Initialize's six characters' values, written to the status's words at +0x4348 (@783, 0x26B590 in .data, copied to its stack: 3, 1, 12, 23, 38, 46; src/dngstatus.cpp): a typed view.
    struct CharaStatusInit4348
    {
        uint8_t gap000[0x10];
        uint64_t chara45; // + 0x10: characters 4 and 5's (38, 46; two words in one doubleword)
    };
    static_assert(sizeof(CharaStatusInit4348) == 0x18);
    static_assert(offsetof(CharaStatusInit4348, chara45) == 0x10);
    // Initialize's six characters' values for the status's +0x4348 (@783)
    constexpr uint32_t kCharaStatusInit4348 = 0x26B590;
    inline CharaStatusInit4348 &charaStatusInit4348(uint8_t *ram) { return *Ptr<CharaStatusInit4348>{ram, kCharaStatusInit4348}; }
    // </view CharaStatusInit4348>

    // <view CharaStatusInit6>
    // CDngStatusData::Initialize's six characters' values, written to the status's halves at +0x6 and +0x12 (@782, 0x26B570 in .data, copied to its stack: 70, 60, 100, 90, 110, 100; src/dngstatus.cpp): a typed view.
    struct CharaStatusInit6
    {
        uint8_t gap000[0x10];
        uint64_t chara45; // + 0x10: characters 4 and 5's (110, 100; two words in one doubleword)
    };
    static_assert(sizeof(CharaStatusInit6) == 0x18);
    static_assert(offsetof(CharaStatusInit6, chara45) == 0x10);
    // Initialize's six characters' values for the status's +0x6 and +0x12 (@782)
    constexpr uint32_t kCharaStatusInit6 = 0x26B570;
    inline CharaStatusInit6 &charaStatusInit6(uint8_t *ram) { return *Ptr<CharaStatusInit6>{ram, kCharaStatusInit6}; }
    // </view CharaStatusInit6>

    // <view ChargeShopMesX>
    // The charge shop's message x by language (@1363, 7 pairs of int16 at 0x292770 in .bss/.data; src/shopdraw.cpp DrawChargeShop): a typed view.
    struct ChargeShopMesX
    {
        uint8_t gap000[0x10];
        uint64_t lang4And5X; // + 0x10: languages 4 and 5's x pairs (int16: message 0x519's x, then 0x518's)
        uint32_t lang6X; // + 0x18: language 6's x pair (int16: message 0x519's x, then 0x518's)
    };
    static_assert(sizeof(ChargeShopMesX) == 0x20); // the object is 0x1C bytes: the rest is tail padding
    static_assert(offsetof(ChargeShopMesX, lang4And5X) == 0x10);
    static_assert(offsetof(ChargeShopMesX, lang6X) == 0x18);
    // the charge shop's message window x, a pair of int16 per language
    constexpr uint32_t kChargeShopMesX = 0x292770;
    inline ChargeShopMesX &chargeShopMesX(uint8_t *ram) { return *Ptr<ChargeShopMesX>{ram, kChargeShopMesX}; }
    // </view ChargeShopMesX>

    // <view CheckWaterInfo>
    // The healing water check's places (CheckWaterInfo, 0x1D564D0 in .bss: the place kept out of the water at + 0, the place in it at + 0x10, the in-water flag at + 0x20; src/btstatus.cpp CheckHealingWater): a typed view.
    struct CheckWaterInfo
    {
        uint8_t gap000[0x4];
        uint32_t dryY; // + 0x04: the y of the place kept while out of the water (float bits; the vector at + 0)
        uint8_t gap008[0xC];
        uint32_t waterY; // + 0x14: the y of the place in the water, its height clamped (float bits; the vector at + 0x10)
        uint8_t gap018[0x8];
        uint32_t inWater; // + 0x20: 1 while the player is in the water (CheckHealingWater; StepWaterLing spawns splashes only then)
        uint8_t gap024[0xC];
    };
    static_assert(sizeof(CheckWaterInfo) == 0x30);
    static_assert(offsetof(CheckWaterInfo, dryY) == 0x4);
    static_assert(offsetof(CheckWaterInfo, waterY) == 0x14);
    static_assert(offsetof(CheckWaterInfo, inWater) == 0x20);
    // the healing water check's two places and its in-water flag
    constexpr uint32_t kCheckWaterInfo = 0x1D564D0;
    inline CheckWaterInfo &checkWaterInfo(uint8_t *ram) { return *Ptr<CheckWaterInfo>{ram, kCheckWaterInfo}; }
    // </view CheckWaterInfo>

    // <view CurrentDir>
    // The event scripts' current directory (CurrentDir, 0x1D3EEA0 in .bss; src/edrun.cpp): a typed view.
    struct CurrentDir
    {
        uint8_t firstChar; // + 0x00: the path's first character (a 64-byte string; 0, empty, after EdInitEventParamSimple)
        uint8_t gap001[0x3F];
    };
    static_assert(sizeof(CurrentDir) == 0x40);
    static_assert(offsetof(CurrentDir, firstChar) == 0x0);
    // the event scripts' current directory (_SET_CURRENT_DIR; put before file names by GetFileName)
    constexpr uint32_t kCurrentDir = 0x1D3EEA0;
    inline CurrentDir &currentDir(uint8_t *ram) { return *Ptr<CurrentDir>{ram, kCurrentDir}; }
    // the town map loader's current directory (LoadEditMapData empties it)
    constexpr uint32_t kEditMapDir = 0x1D19AF0;
    inline CurrentDir &editMapDir(uint8_t *ram) { return *Ptr<CurrentDir>{ram, kEditMapDir}; }
    // </view CurrentDir>

    // <view DebugSetting44Names>
    // The debug information page's names for debugStatus.setting44 (@1554, six string pointers, 0x26B160 in .data; src/debugmenu.cpp DebugInfomationDraw): a typed view.
    struct DebugSetting44Names
    {
        uint8_t gap000[0x10];
        uint64_t names45; // + 0x10: the names of values 4 and 5 (two string pointers, printed by sprintf)
    };
    static_assert(sizeof(DebugSetting44Names) == 0x18);
    static_assert(offsetof(DebugSetting44Names, names45) == 0x10);
    // the debug page's names for debugStatus.setting44
    constexpr uint32_t kDebugSetting44Names = 0x26B160;
    inline DebugSetting44Names &debugSetting44Names(uint8_t *ram) { return *Ptr<DebugSetting44Names>{ram, kDebugSetting44Names}; }
    // </view DebugSetting44Names>

    // <view DebugSetting50Names>
    // The debug information page's names for debugStatus.setting50 (@1558, three string pointers, 0x26B178 in .data; src/debugmenu.cpp DebugInfomationDraw): a typed view.
    struct DebugSetting50Names
    {
        uint8_t gap000[0x8];
        uint32_t name2; // + 0x08: the name of value 2 (string pointer, printed by sprintf)
    };
    static_assert(sizeof(DebugSetting50Names) == 0xC);
    static_assert(offsetof(DebugSetting50Names, name2) == 0x8);
    // the debug page's names for debugStatus.setting50
    constexpr uint32_t kDebugSetting50Names = 0x26B178;
    inline DebugSetting50Names &debugSetting50Names(uint8_t *ram) { return *Ptr<DebugSetting50Names>{ram, kDebugSetting50Names}; }
    // </view DebugSetting50Names>

    // <view DngComStatusInit>
    // DngComStatus's 24-byte local's initial values (@791, 0x292E70 in .data; src/mainmenu.cpp): a typed view.
    struct DngComStatusInit
    {
        uint8_t gap000[0x10];
        uint64_t dword10; // + 0x10: used by DngComStatus (copied to the stack)
    };
    static_assert(sizeof(DngComStatusInit) == 0x18);
    static_assert(offsetof(DngComStatusInit, dword10) == 0x10);
    // DngComStatus's 24-byte local's initial values
    constexpr uint32_t kDngComStatusInit = 0x292E70;
    inline DngComStatusInit &dngComStatusInit(uint8_t *ram) { return *Ptr<DngComStatusInit>{ram, kDngComStatusInit}; }
    // </view DngComStatusInit>

    // <view DranMapField>
    // The dungeon's dran map field (DranMapField, a CDranMapField, 0x1DE6200 in the dungeon overlay's .bss: its first 0xD440 bytes twelve 0x11B0-byte models GameInit calls; nowDranMapField; src/dunmain.cpp): a typed view.
    struct DranMapField
    {
        CCharacter models[12]; // + 0x0000: the field's models (TEIGI_DRANS_PARTS; Draw and Step call them through their vtables; rootFrame set: loaded)
        uint32_t colFrames[12]; // + 0xD440: the collisions' frames (CFrame *, from LoadCollisionFile; AddCollision picks their polygons)
        uint32_t pieceStates[12]; // + 0xD470: the breakable pieces' states (3 at the floor's start; a shot on a polygon of attribute n takes piece n - 1 down while at least 2; at 2 Step plays SE 0x6C9 and makes it 1; at 1 Step runs its model until 59 frames, then 0; Draw needs it nonzero, AddCollision at least 2)
        uint32_t modelCount; // + 0xD4A0: the models loaded (LoadModel, below 12; GameInit clears it)
        uint32_t colCount; // + 0xD4A4: the collisions loaded (LoadCollision, below 12; GameInit clears it)
        uint8_t gapD4A8[0x8];
    };
    static_assert(sizeof(DranMapField) == 0xD4B0);
    static_assert(offsetof(DranMapField, models) == 0x0);
    static_assert(offsetof(DranMapField, colFrames) == 0xD440);
    static_assert(offsetof(DranMapField, pieceStates) == 0xD470);
    static_assert(offsetof(DranMapField, modelCount) == 0xD4A0);
    static_assert(offsetof(DranMapField, colCount) == 0xD4A4);
    // the dungeon's dran map field (nowDranMapField)
    constexpr uint32_t kDranMapField = 0x1DE6200; // in the dungeon overlay
    inline DranMapField &dranMapField(uint8_t *ram) { return *Ptr<DranMapField>{ram, kDranMapField}; }
    // </view DranMapField>

    // <view DrinkFrame>
    // The drink's frame by character (@5631, 6 floats at 0x1DC28A0 in the dungeon overlay's .bss/.data; src/dunbattle.cpp BattleActionDrink): a typed view.
    struct DrinkFrame
    {
        uint8_t gap000[0x10];
        uint64_t chara4And5; // + 0x10: characters 4 and 5's frames (float bits)
    };
    static_assert(sizeof(DrinkFrame) == 0x18);
    static_assert(offsetof(DrinkFrame, chara4And5) == 0x10);
    // the motion frame (float bits) BattleActionDrink compares with, per character
    constexpr uint32_t kDrinkFrame = 0x1DC28A0; // in the dungeon overlay
    inline DrinkFrame &drinkFrame(uint8_t *ram) { return *Ptr<DrinkFrame>{ram, kDrinkFrame}; }
    // </view DrinkFrame>

    // <view DunBattleMenuParams>
    // The dungeon's battle menu parameters (@2646, 5 ints at 0x1DC2790 in the dungeon overlay's .bss/.data; src/dunmove.cpp MoveChara): a typed view.
    struct DunBattleMenuParams
    {
        uint8_t gap000[0x10];
        uint32_t menuTexBlock; // + 0x10: the menu texture block (BattleMenuInit's fifth parameter, kept in menuTexBlock)
    };
    static_assert(sizeof(DunBattleMenuParams) == 0x14);
    static_assert(offsetof(DunBattleMenuParams, menuTexBlock) == 0x10);
    // the parameters MoveChara hands to BattleMenuInit
    constexpr uint32_t kDunBattleMenuParams = 0x1DC2790; // in the dungeon overlay
    inline DunBattleMenuParams &dunBattleMenuParams(uint8_t *ram) { return *Ptr<DunBattleMenuParams>{ram, kDunBattleMenuParams}; }
    // </view DunBattleMenuParams>

    // <view DunCharaFirstWeapon>
    // The characters' first weapon numbers (@4999, 6 ints at 0x1DC27D0 in the dungeon overlay's .bss/.data; src/dunbattle.cpp LoadWeapon2): a typed view.
    struct DunCharaFirstWeapon
    {
        uint8_t gap000[0x10];
        uint64_t chara4And5; // + 0x10: characters 4 and 5's first weapon numbers (subtracted from the weapon's for BtGetWeaponNamePath2)
    };
    static_assert(sizeof(DunCharaFirstWeapon) == 0x18);
    static_assert(offsetof(DunCharaFirstWeapon, chara4And5) == 0x10);
    // the number each character's weapons start at
    constexpr uint32_t kDunCharaFirstWeapon = 0x1DC27D0; // in the dungeon overlay
    inline DunCharaFirstWeapon &dunCharaFirstWeapon(uint8_t *ram) { return *Ptr<DunCharaFirstWeapon>{ram, kDunCharaFirstWeapon}; }
    // </view DunCharaFirstWeapon>

    // <view DunEnterBoardInit>
    // DunEnterBoard's 24-byte local table's initial values (@1074, 0x2941C0 in .data; src/dunenter.cpp): a typed view.
    struct DunEnterBoardInit
    {
        uint8_t gap000[0x10];
        uint64_t dword10; // + 0x10: used by DunEnterBoard (copied to the stack; the copy is not read after)
    };
    static_assert(sizeof(DunEnterBoardInit) == 0x18);
    static_assert(offsetof(DunEnterBoardInit, dword10) == 0x10);
    // DunEnterBoard's 24-byte local table's initial values
    constexpr uint32_t kDunEnterBoardInit = 0x2941C0;
    inline DunEnterBoardInit &dunEnterBoardInit(uint8_t *ram) { return *Ptr<DunEnterBoardInit>{ram, kDunEnterBoardInit}; }
    // </view DunEnterBoardInit>

    // <view EbDrawRect>
    // The edit button intro's wipe rect (draw_rect, 0x1D18F60 in .bss/.data; src/editbutton.cpp EBInitIntro, EBIntroLoop, EBDraw): a typed view.
    struct EbDrawRect
    {
        uint32_t x; // + 0x00: the wipe's left edge (640 minus its width; 0 at the end), added x16 to the boxes
        uint32_t y; // + 0x04: the wipe's top (0)
        uint32_t w; // + 0x08: the wipe's width (grows 6.4 a frame to 640)
        uint32_t h; // + 0x0C: the wipe's height (448)
    };
    static_assert(sizeof(EbDrawRect) == 0x10);
    static_assert(offsetof(EbDrawRect, x) == 0x0);
    static_assert(offsetof(EbDrawRect, y) == 0x4);
    static_assert(offsetof(EbDrawRect, w) == 0x8);
    static_assert(offsetof(EbDrawRect, h) == 0xC);
    // the edit button intro's wipe rect (x, y, width, height)
    constexpr uint32_t kEbDrawRect = 0x1D18F60;
    inline EbDrawRect &ebDrawRect(uint8_t *ram) { return *Ptr<EbDrawRect>{ram, kEbDrawRect}; }
    // </view EbDrawRect>

    // <view EbMotionEntry>
    // One motion of the edit button sequence (20 bytes; EBSetMotion fills it from the character's MotionInfo).
    struct EbMotionEntry
    {
        uint32_t motion; // + 0x00: the motion number (-1 ends the table)
        uint32_t start; // + 0x04: its start frame (float bits; the MotionInfo's startFrame as a float)
        uint32_t end; // + 0x08: its end frame (float bits)
        uint32_t speed; // + 0x0C: its frames per step (float bits; the MotionInfo's step)
        uint32_t frames; // + 0x10: its length in steps ((end - start) / speed; EBSetMotion adds it to ebLength)
    };
    static_assert(sizeof(EbMotionEntry) == 0x14);
    static_assert(offsetof(EbMotionEntry, motion) == 0x0);
    static_assert(offsetof(EbMotionEntry, start) == 0x4);
    static_assert(offsetof(EbMotionEntry, end) == 0x8);
    static_assert(offsetof(EbMotionEntry, speed) == 0xC);
    static_assert(offsetof(EbMotionEntry, frames) == 0x10);
    // </view EbMotionEntry>

    // <view EbMotion>
    // The edit button sequence's motions (eb_motion, 32 entries of 5 words at 0x266B90 in .bss/.data; src/editbutton.cpp EBInit): a typed view.
    struct EbMotion
    {
        EbMotionEntry entries[32]; // + 0x00: the motions in order (EBInit ends the table at once: entries[0].motion = -1)
    };
    static_assert(sizeof(EbMotion) == 0x280);
    static_assert(offsetof(EbMotion, entries) == 0x0);
    // the button sequence's motion table (motion, start, end, speed, frames)
    constexpr uint32_t kEbMotion = 0x266B90;
    inline EbMotion &ebMotion(uint8_t *ram) { return *Ptr<EbMotion>{ram, kEbMotion}; }

    // </view EbMotion>

    // <view EbKey>
    // A key of the edit button sequence (eb_key, 28 bytes; at most 64 of them at 0x1D18F70: EBSetKey adds one, EBLoop checks them, EBDraw draws them).
    struct EbKey
    {
        uint32_t frame; // + 0x00: the step it falls on (the motions' frames before the one its time is in, plus its place in that one)
        uint32_t button; // + 0x04: the button to press (pad bits)
        uint32_t kind; // + 0x08: its kind (at most 5)
        uint32_t pressed; // + 0x0C: the buttons pressed for it so far (EBLoop ors the pad's new presses in)
        uint32_t done; // + 0x10: it was hit (EBLoop sets 1 when the presses match its button)
        uint32_t passed; // + 0x14: it has gone by (EBLoop sets 1 once now is 48 pixels past it; a passed key without its button fails the sequence)
        uint32_t ahead; // + 0x18: it is still far ahead (EBLoop clears it each frame, then sets 1 while it is (6 - kind) x 64 - 16 pixels or more ahead)
    };
    static_assert(sizeof(EbKey) == 0x1C);
    static_assert(offsetof(EbKey, frame) == 0x0);
    static_assert(offsetof(EbKey, button) == 0x4);
    static_assert(offsetof(EbKey, kind) == 0x8);
    static_assert(offsetof(EbKey, pressed) == 0xC);
    static_assert(offsetof(EbKey, done) == 0x10);
    static_assert(offsetof(EbKey, passed) == 0x14);
    static_assert(offsetof(EbKey, ahead) == 0x18);
    constexpr uint32_t kEbKeys = 0x1D18F70; // 64 of them
    // </view EbKey>

    // <view EdEventScript>
    // The town event's script runner (EdEventScript, a CRunScript, 0x1D4A430 in .bss/.data; src/edevent.cpp EdEventMode, src/edrun.cpp): a typed view.
    struct EdEventScript
    {
        uint8_t gap000[0x34];
        uint32_t finished; // + 0x34: 1 once the script ran to its end (set by CRunScript::exe); EdEventMode then finishes the event
        uint8_t gap038[0x10];
    };
    static_assert(sizeof(EdEventScript) == 0x48);
    static_assert(offsetof(EdEventScript, finished) == 0x34);
    // the town event's script runner (CRunScript)
    constexpr uint32_t kEdEventScript = 0x1D4A430;
    inline EdEventScript &edEventScript(uint8_t *ram) { return *Ptr<EdEventScript>{ram, kEdEventScript}; }
    // </view EdEventScript>

    // <view EdMapJumpInit>
    // EdMapJump's 20-byte local's initial values (@691, 0x269950 in .data; src/mapjump.cpp): a typed view.
    struct EdMapJumpInit
    {
        uint8_t gap000[0x10];
        uint32_t word10; // + 0x10: used by EdMapJump (copied to the stack; the copy is not read after)
    };
    static_assert(sizeof(EdMapJumpInit) == 0x14);
    static_assert(offsetof(EdMapJumpInit, word10) == 0x10);
    // EdMapJump's 20-byte local's initial values
    constexpr uint32_t kEdMapJumpInit = 0x269950;
    inline EdMapJumpInit &edMapJumpInit(uint8_t *ram) { return *Ptr<EdMapJumpInit>{ram, kEdMapJumpInit}; }
    // </view EdMapJumpInit>

    // <view EditInTexData>
    // The interior's texture list (texdata$1374, a function-static at 0x26A6B0 in .bss/.data; src/editin.cpp LoadTexture): a typed view.
    struct EditInTexData
    {
        uint32_t tex0; // + 0x00: the texture data's address: the entry's buffer, or its pack's file found by GetPackFileExt
        uint8_t gap004[0xBC];
    };
    static_assert(sizeof(EditInTexData) == 0xC0);
    static_assert(offsetof(EditInTexData, tex0) == 0x0);
    // the texture list LoadTexture hands to LoadTextureBlockEX
    constexpr uint32_t kEditInTexData = 0x26A6B0;
    inline EditInTexData &editInTexData(uint8_t *ram) { return *Ptr<EditInTexData>{ram, kEditInTexData}; }
    // </view EditInTexData>

    // <view EditPartPiece>
    // A piece of a Georama part (EditPartRecord's 6 from + 0x24, 0x20 bytes: CEditPartsInfo::Initialize copies them from the
    // part's Atla data, GetEditAtraPartsData's).
    struct EditPartPiece
    {
        uint32_t tipId; // + 0x00: the Atla tip it needs (negative: none; 40 or more a person; CheckComplete, AtoraAllTipGet)
        uint32_t word04; // + 0x04: the data piece's + 4 (-1 in the default data)
        uint32_t got; // + 0x08: the tip is got (0 at set-up; saved as a half; CheckComplete reads it)
        uint32_t names[4]; // + 0x0C: its names (char *: the data piece's, those not empty)
        uint32_t person; // + 0x1C: the person it stands for (0 or more: AlreadyPeopleTalk)
    };
    static_assert(sizeof(EditPartPiece) == 0x20);
    static_assert(offsetof(EditPartPiece, tipId) == 0x0);
    static_assert(offsetof(EditPartPiece, word04) == 0x4);
    static_assert(offsetof(EditPartPiece, got) == 0x8);
    static_assert(offsetof(EditPartPiece, names) == 0xC);
    static_assert(offsetof(EditPartPiece, person) == 0x1C);
    // </view EditPartPiece>

    // <view EditPartRecord>
    // One Georama part's state in CEditPartsInfo (EDITPARTS_INFO: 24 of them, 0xE8 bytes each, at + 0x64; GetPartsInfo).
    struct EditPartRecord
    {
        uint32_t partNo; // + 0x00: the part's number (both Initialize routines; GetEditAtraPartsData's and CheckComplete's)
        uint32_t flags; // + 0x04: flags: bit 0 the completion event (GetCompEvent / SetCompEvent; AtoraCompOrEvent answers no; saved)
        uint32_t inUse; // + 0x08: the part is available (CheckPartsInfo needs it; saved as a half)
        uint32_t placedCount; // + 0x0C: the pieces placed (Clear zeroes it, DeleteMapParts takes one off): the Atla plate's bar is placedCount * 83 / totalCount, DrawAtraBuildNum shows totalCount - placedCount
        uint32_t icon; // + 0x10: the Atla data's + 8 (its icon, probably)
        uint32_t atla14; // + 0x14: the Atla data's + 0x10 (AtoraCompOrEvent takes 0 as no)
        uint32_t totalCount; // + 0x18: the pieces in all (the Atla data's count; Load takes the save's when above 0; CheckPartsInfo needs it above 0; complete when placedCount reaches it)
        uint32_t width; // + 0x1C: the part's width in cells (its header's)
        uint32_t depth; // + 0x20: its depth in cells (its header's)
        EditPartPiece pieces[6]; // + 0x24: its pieces (DrawAtora draws the Atla plate from the texture's lower half (v 0x78) when inUse and the first's tipId is negative)
        uint32_t header; // + 0xE4: its EPARTS_INFO_HEADER (Initialize(int, header))
    };
    static_assert(sizeof(EditPartRecord) == 0xE8);
    static_assert(offsetof(EditPartRecord, partNo) == 0x0);
    static_assert(offsetof(EditPartRecord, flags) == 0x4);
    static_assert(offsetof(EditPartRecord, inUse) == 0x8);
    static_assert(offsetof(EditPartRecord, placedCount) == 0xC);
    static_assert(offsetof(EditPartRecord, icon) == 0x10);
    static_assert(offsetof(EditPartRecord, atla14) == 0x14);
    static_assert(offsetof(EditPartRecord, totalCount) == 0x18);
    static_assert(offsetof(EditPartRecord, width) == 0x1C);
    static_assert(offsetof(EditPartRecord, depth) == 0x20);
    static_assert(offsetof(EditPartRecord, pieces) == 0x24);
    static_assert(offsetof(EditPartRecord, header) == 0xE4);
    // </view EditPartRecord>

    // <view EditPartsInfo>
    // A town's Georama parts info (CEditPartsInfo, 0x1628 bytes: the editor's at 0x1D19BF0 in .bss, the Atla menu's for
    // another town at 0x1DA6AA0; a request count, 24 request flags, the 24 parts' records; src/editparts.cpp, editmain.cpp).
    struct EditPartsInfo
    {
        uint32_t goalCount; // + 0x00: the requests to meet (the request routines set it, 10 for Matatagi's; EditLoop ends the editing, FadeOutToEvent(0x83, 9), when as many flags are set; saved)
        uint32_t requests[24]; // + 0x04: the requests' flags (1 when met: MatatagiRequest, QueensRequest, the fishing's; GetRequest; requests[16] set on map 1 before game flag 0x14 makes EditLoop FadeOutToEvent(0xB, 0xA); saved)
        EditPartRecord records[24]; // + 0x64: the parts (GetPartsInfo: 0 outside 0..23)
        uint32_t word1624; // + 0x1624: Initialize(int) sets 0
    };
    static_assert(sizeof(EditPartsInfo) == 0x1628);
    static_assert(offsetof(EditPartsInfo, goalCount) == 0x0);
    static_assert(offsetof(EditPartsInfo, requests) == 0x4);
    static_assert(offsetof(EditPartsInfo, records) == 0x64);
    static_assert(offsetof(EditPartsInfo, word1624) == 0x1624);
    // the town editor's parts info (CEditPartsInfo)
    constexpr uint32_t kEditPartsInfo = 0x1D19BF0;
    inline EditPartsInfo &editPartsInfo(uint8_t *ram) { return *Ptr<EditPartsInfo>{ram, kEditPartsInfo}; }
    // the Atla menu's parts info for another town (Load fills it)
    constexpr uint32_t kAtoraPartsInfo = 0x1DA6AA0;
    inline EditPartsInfo &atoraPartsInfo(uint8_t *ram) { return *Ptr<EditPartsInfo>{ram, kAtoraPartsInfo}; }
    // </view EditPartsInfo>

    // <view EscapeHelpMes>
    // DrawEscapeItem's message numbers by the menu's language, for commonMenuMes1's window (@6188, 0x2937B0 in .data, copied to its stack: 0x138, then 0x1A8 for the six others; src/itemmenu.cpp): a typed view.
    struct EscapeHelpMes
    {
        uint8_t gap000[0x8];
        uint32_t lang45Mes; // + 0x08: languages 4 and 5's message numbers (0x1A8, 0x1A8; two halves)
        uint16_t lang6Mes; // + 0x0C: language 6's message number (0x1A8)
    };
    static_assert(sizeof(EscapeHelpMes) == 0x10); // the object is 0xE bytes: the rest is tail padding
    static_assert(offsetof(EscapeHelpMes, lang45Mes) == 0x8);
    static_assert(offsetof(EscapeHelpMes, lang6Mes) == 0xC);
    // DrawEscapeItem's message numbers by language (@6188)
    constexpr uint32_t kEscapeHelpMes = 0x2937B0;
    inline EscapeHelpMes &escapeHelpMes(uint8_t *ram) { return *Ptr<EscapeHelpMes>{ram, kEscapeHelpMes}; }
    // </view EscapeHelpMes>

    // <view EscapeHelpWinArgs>
    // DrawEscapeItem's first float for MenuHelpWinDraw by the menu's language (@6185, 0x293790 in .data, copied to its stack: 8.6, then 9.0 for the six others; src/itemmenu.cpp): a typed view.
    struct EscapeHelpWinArgs
    {
        uint8_t gap000[0x10];
        uint64_t lang45Arg; // + 0x10: languages 4 and 5's (9.0, 9.0; two floats in one doubleword)
        uint32_t lang6Arg; // + 0x18: language 6's (9.0; float bits)
    };
    static_assert(sizeof(EscapeHelpWinArgs) == 0x20); // the object is 0x1C bytes: the rest is tail padding
    static_assert(offsetof(EscapeHelpWinArgs, lang45Arg) == 0x10);
    static_assert(offsetof(EscapeHelpWinArgs, lang6Arg) == 0x18);
    // DrawEscapeItem's help window floats by language (@6185)
    constexpr uint32_t kEscapeHelpWinArgs = 0x293790;
    inline EscapeHelpWinArgs &escapeHelpWinArgs(uint8_t *ram) { return *Ptr<EscapeHelpWinArgs>{ram, kEscapeHelpWinArgs}; }
    // </view EscapeHelpWinArgs>

    // <view ExistItemList>
    // ExistItemMenu's three-word local list: the weapon model and the texture written in, -1 after (@4433, 0x2934B8 in .data, copied to its stack; src/itemmenu.cpp): a typed view.
    struct ExistItemList
    {
        uint8_t gap000[0x8];
        uint32_t endMark; // + 0x08: -1, after the weapon model and the texture
    };
    static_assert(sizeof(ExistItemList) == 0xC);
    static_assert(offsetof(ExistItemList, endMark) == 0x8);
    // ExistItemMenu's local list (@4433)
    constexpr uint32_t kExistItemList = 0x2934B8;
    inline ExistItemList &existItemList(uint8_t *ram) { return *Ptr<ExistItemList>{ram, kExistItemList}; }
    // </view ExistItemList>

    // <view EzMidiBuffer>
    // The ezMidi calls' send and receive buffer (sbuff, 0x1CECE80 in .bss; src/motion.cpp): a typed view.
    struct EzMidiBuffer
    {
        uint32_t value; // + 0x00: ezMidi's second argument sent (on the short call), the call's answer read back
        uint8_t gap004[0x3C];
    };
    static_assert(sizeof(EzMidiBuffer) == 0x40);
    static_assert(offsetof(EzMidiBuffer, value) == 0x0);
    // EzMidiBuffer by its fields, each looked up on its own: an object across a native region's end (above).
    struct EzMidiBufferFields
    {
        uint32_t &value;
    };
    // the ezMidi calls' send and receive buffer
    constexpr uint32_t kEzMidiBuffer = 0x1CECE80;
    inline EzMidiBufferFields ezMidiBuffer(uint8_t *ram)
    {
        const uint32_t o = kEzMidiBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x40))
            return {*reinterpret_cast<uint32_t *>(p + 0x0)};
        return {*Ptr<uint32_t>{ram, o + 0x0}};
    }
    // </view EzMidiBuffer>

    // <view EzMidiClient>
    // The ezMidi IOP module's RPC client (gCd, 0x1CECEC0 in .bss; src/motion.cpp): a typed view.
    struct EzMidiClient
    {
        uint8_t gap000[0x24];
        uint32_t server; // + 0x24: nonzero once bound to the IOP server (0x12346); ezMidiInit binds until it is
    };
    static_assert(sizeof(EzMidiClient) == 0x28);
    static_assert(offsetof(EzMidiClient, server) == 0x24);
    // EzMidiClient by its fields, each looked up on its own: an object across a native region's end (above).
    struct EzMidiClientFields
    {
        uint32_t &server;
    };
    // the ezMidi IOP module's RPC client
    constexpr uint32_t kEzMidiClient = 0x1CECEC0;
    inline EzMidiClientFields ezMidiClient(uint8_t *ram)
    {
        const uint32_t o = kEzMidiClient;
        if (uint8_t *p = viewWhole(ram, o, 0x28))
            return {*reinterpret_cast<uint32_t *>(p + 0x24)};
        return {*Ptr<uint32_t>{ram, o + 0x24}};
    }
    // </view EzMidiClient>

    // <view FMatrix>
    // The program's 4x4 float matrices (sceVu0FMATRIX) at fixed addresses: a typed view.
    struct FMatrix
    {
        uint32_t m00; // + 0x00: light 0's direction x (LightSet; float bits)
        uint32_t m01; // + 0x04: light 1's direction x (LightSet; float bits)
        uint32_t m02; // + 0x08: row 0, column 2 (float bits)
        uint32_t m03; // + 0x0C: the point light's direction x (AtraLight; float bits)
        uint32_t m10; // + 0x10: light 0's direction y (LightSet; a constant from DrawProcI; float bits)
        uint32_t m11; // + 0x14: light 1's direction y (LightSet; float bits)
        uint32_t m12; // + 0x18: row 1, column 2 (float bits)
        uint32_t m13; // + 0x1C: the point light's direction y (AtraLight; float bits)
        uint32_t m20; // + 0x20: light 0's direction z (LightSet; float bits)
        uint32_t m21; // + 0x24: light 1's direction z (LightSet; float bits)
        uint32_t m22; // + 0x28: row 2, column 2 (0: cleared)
        uint32_t m23; // + 0x2C: the point light's direction z (AtraLight; float bits)
        uint32_t m30; // + 0x30: row 3, column 0 (float bits; a transform's x translation)
        uint32_t m31; // + 0x34: row 3, column 1 (float bits; its y translation)
        uint32_t m32; // + 0x38: row 3, column 2 (float bits; its z translation)
        uint32_t m33; // + 0x3C: row 3, column 3 (0 from AtraLight)
    };
    static_assert(sizeof(FMatrix) == 0x40);
    static_assert(offsetof(FMatrix, m00) == 0x0);
    static_assert(offsetof(FMatrix, m01) == 0x4);
    static_assert(offsetof(FMatrix, m02) == 0x8);
    static_assert(offsetof(FMatrix, m03) == 0xC);
    static_assert(offsetof(FMatrix, m10) == 0x10);
    static_assert(offsetof(FMatrix, m11) == 0x14);
    static_assert(offsetof(FMatrix, m12) == 0x18);
    static_assert(offsetof(FMatrix, m13) == 0x1C);
    static_assert(offsetof(FMatrix, m20) == 0x20);
    static_assert(offsetof(FMatrix, m21) == 0x24);
    static_assert(offsetof(FMatrix, m22) == 0x28);
    static_assert(offsetof(FMatrix, m23) == 0x2C);
    static_assert(offsetof(FMatrix, m30) == 0x30);
    static_assert(offsetof(FMatrix, m31) == 0x34);
    static_assert(offsetof(FMatrix, m32) == 0x38);
    static_assert(offsetof(FMatrix, m33) == 0x3C);
    // the title's light direction matrix (light)
    constexpr uint32_t kTitleLightMatrix = 0x251B80;
    inline FMatrix &titleLightMatrix(uint8_t *ram) { return *Ptr<FMatrix>{ram, kTitleLightMatrix}; }
    // the zero matrix (mgZeroMatrix)
    constexpr uint32_t kMgZeroMatrix = 0x1C7A740;
    inline FMatrix &mgZeroMatrix(uint8_t *ram) { return *Ptr<FMatrix>{ram, kMgZeroMatrix}; }
    // </view FMatrix>

    // <view FadeColour>
    // The event screen's fade colour (fade_col, 0x1D3D1C0 in .bss; src/edscreen.cpp): a typed view.
    struct FadeColour
    {
        uint32_t red; // + 0x00: the fade colour's red (float bits, 0..128)
        uint32_t green; // + 0x04: the fade colour's green (float bits, 0..128)
        uint32_t blue; // + 0x08: the fade colour's blue (float bits, 0..128)
        uint32_t alpha; // + 0x0C: the fade colour's alpha (float bits, 0..128)
    };
    static_assert(sizeof(FadeColour) == 0x10);
    static_assert(offsetof(FadeColour, red) == 0x0);
    static_assert(offsetof(FadeColour, green) == 0x4);
    static_assert(offsetof(FadeColour, blue) == 0x8);
    static_assert(offsetof(FadeColour, alpha) == 0xC);
    // the event screen's fade colour (EdGetFadeColor)
    constexpr uint32_t kFadeColour = 0x1D3D1C0;
    inline FadeColour &fadeColour(uint8_t *ram) { return *Ptr<FadeColour>{ram, kFadeColour}; }
    // </view FadeColour>

    // <view FishLinePoints>
    // The fishing line's points (point, 24 16-byte vectors, 0x1D55E30 in .bss; src/fishing.cpp FishLineStep): a typed view.
    struct FishLinePoints
    {
        uint8_t gap000[0x174];
        uint32_t lastY; // + 0x174: the last point's y (float bits; fishPull added each step)
        uint8_t gap178[0x8];
    };
    static_assert(sizeof(FishLinePoints) == 0x180);
    static_assert(offsetof(FishLinePoints, lastY) == 0x174);
    // the fishing line's 24 points
    constexpr uint32_t kFishLinePoints = 0x1D55E30;
    inline FishLinePoints &fishLinePoints(uint8_t *ram) { return *Ptr<FishLinePoints>{ram, kFishLinePoints}; }
    // </view FishLinePoints>

    // <view FishRecordXSteps>
    // The fish record board's x steps (@3333, three words, 0x292AE8 in .data; src/fishing.cpp FishRecordViewBoard): a typed view.
    struct FishRecordXSteps
    {
        uint8_t gap000[0x8];
        uint32_t xStep2; // + 0x08: the x step after the third piece
    };
    static_assert(sizeof(FishRecordXSteps) == 0xC);
    static_assert(offsetof(FishRecordXSteps, xStep2) == 0x8);
    // the fish record board's x steps between its three pieces
    constexpr uint32_t kFishRecordXSteps = 0x292AE8;
    inline FishRecordXSteps &fishRecordXSteps(uint8_t *ram) { return *Ptr<FishRecordXSteps>{ram, kFishRecordXSteps}; }
    // </view FishRecordXSteps>

    // <view HealEffect>
    // The healing water's effect (HealEffect, a CHealEffect, 0x1EC4B40 in the dungeon overlay's .bss; src/btstatus.cpp HealingWater, src/dunmain.cpp): a typed view.
    struct HealEffect
    {
        uint8_t gap000[0x510];
        uint32_t busy; // + 0x510: nonzero while the effect plays (HealingWater sets a new one only at 0; GameInit clears it)
        uint8_t gap514[0xC];
    };
    static_assert(sizeof(HealEffect) == 0x520);
    static_assert(offsetof(HealEffect, busy) == 0x510);
    // the healing water's effect (CHealEffect)
    constexpr uint32_t kHealEffect = 0x1EC4B40; // in the dungeon overlay
    inline HealEffect &healEffect(uint8_t *ram) { return *Ptr<HealEffect>{ram, kHealEffect}; }
    // </view HealEffect>

    // <view HelpMsgLangOffsets>
    // The main menu's right help message offsets by language (@998, seven pairs of signed bytes, 0x295560 in .data; src/personalboard.cpp GetMainMenuRightHelpMsgLangOffset): a typed view.
    struct HelpMsgLangOffsets
    {
        uint8_t gap000[0x8];
        uint32_t offsets45; // + 0x08: languages 4's and 5's offset pairs (four signed bytes)
        uint16_t offsets6; // + 0x0C: language 6's offset pair (two signed bytes)
    };
    static_assert(sizeof(HelpMsgLangOffsets) == 0x10); // the object is 0xE bytes: the rest is tail padding
    static_assert(offsetof(HelpMsgLangOffsets, offsets45) == 0x8);
    static_assert(offsetof(HelpMsgLangOffsets, offsets6) == 0xC);
    // the main menu's right help message offsets by language
    constexpr uint32_t kHelpMsgLangOffsets = 0x295560;
    inline HelpMsgLangOffsets &helpMsgLangOffsets(uint8_t *ram) { return *Ptr<HelpMsgLangOffsets>{ram, kHelpMsgLangOffsets}; }
    // </view HelpMsgLangOffsets>

    // <view HookPoints>
    // The fishing line's three hook points (hookp, three 16-byte vectors, 0x1D562B0 in .bss; src/fishing.cpp FishLineInit, FishLineDraw): a typed view.
    struct HookPoints
    {
        uint8_t gap000[0x10];
        uint32_t point1X; // + 0x10: the second point's x (float bits; FishLineInit subtracts 1.0)
        uint8_t gap014[0xC];
        uint32_t point2X; // + 0x20: the third point's x (float bits; FishLineInit adds 1.0)
        uint8_t gap024[0xC];
    };
    static_assert(sizeof(HookPoints) == 0x30);
    static_assert(offsetof(HookPoints, point1X) == 0x10);
    static_assert(offsetof(HookPoints, point2X) == 0x20);
    // the fishing line's three hook points
    constexpr uint32_t kHookp = 0x1D562B0;
    inline HookPoints &hookp(uint8_t *ram) { return *Ptr<HookPoints>{ram, kHookp}; }
    // </view HookPoints>

    // <view IconAutoGetSlotX>
    // The menu icons' slot x targets (@1515, 3 ints at 0x2959A0 in .bss/.data; src/saveusers.cpp CMenuIconAutoGet::IconAutoMove): a typed view.
    struct IconAutoGetSlotX
    {
        uint8_t gap000[0x8];
        uint32_t slot2X; // + 0x08: slot 2's target x (px; the icon moves a quarter of the way each frame)
    };
    static_assert(sizeof(IconAutoGetSlotX) == 0xC);
    static_assert(offsetof(IconAutoGetSlotX, slot2X) == 0x8);
    // the x each icon slot eases toward
    constexpr uint32_t kIconAutoGetSlotX = 0x2959A0;
    inline IconAutoGetSlotX &iconAutoGetSlotX(uint8_t *ram) { return *Ptr<IconAutoGetSlotX>{ram, kIconAutoGetSlotX}; }
    // </view IconAutoGetSlotX>

    // <view ImpurePtr>
    // The C library's reentrancy pointer (_impure_ptr, 0x24FDEC in .bss/.data; src/runscript.cpp print, runerror, chk_int, CRunScript::exe): a typed view.
    struct ImpurePtr
    {
        uint32_t reent; // + 0x00: the struct _reent pointer (its +0x8 stdout is flushed, its +0xC stderr printed to)
    };
    static_assert(sizeof(ImpurePtr) == 0x4);
    static_assert(offsetof(ImpurePtr, reent) == 0x0);
    // ImpurePtr by its fields, each looked up on its own: an object across a native region's end (above).
    struct ImpurePtrFields
    {
        uint32_t &reent;
    };
    // the C library's _impure_ptr
    constexpr uint32_t kImpurePtr = 0x24FDEC;
    inline ImpurePtrFields impurePtr(uint8_t *ram)
    {
        const uint32_t o = kImpurePtr;
        if (uint8_t *p = viewWhole(ram, o, 0x4))
            return {*reinterpret_cast<uint32_t *>(p + 0x0)};
        return {*Ptr<uint32_t>{ram, o + 0x0}};
    }
    // </view ImpurePtr>

    // <view ItemAutoGet>
    // The debug item list's state (ItemAutoGet, 0x1DA8FC0 in .bss/.data; src/itemview.cpp DebugItemGetKey, DebugItemGetDraw, DrawItemDataView): a typed view.
    struct ItemAutoGet
    {
        uint32_t select; // + 0x00: the selected item (0..319), turned into an Excel list number by ConvDebugSelectToExcelListNo
        uint32_t page; // + 0x04: the list's page (64 items a page), changed by the L1/R1 keys
        uint32_t view; // + 0x08: 1 while the selected item's model view is shown (key 0x100 switches it)
    };
    static_assert(sizeof(ItemAutoGet) == 0xC);
    static_assert(offsetof(ItemAutoGet, select) == 0x0);
    static_assert(offsetof(ItemAutoGet, page) == 0x4);
    static_assert(offsetof(ItemAutoGet, view) == 0x8);
    // the debug item list's select, page and view
    constexpr uint32_t kDebugItemGet = 0x1DA8FC0;
    inline ItemAutoGet &debugItemGet(uint8_t *ram) { return *Ptr<ItemAutoGet>{ram, kDebugItemGet}; }
    // </view ItemAutoGet>

    // <view ItemCursorOffsets>
    // ItemMenuModeDraw's three (x, y) offsets the system cursor is moved toward (@5370, 0x293550 in .data, copied to its stack: (0, 0), (24, 24), (28, 13); src/itemmenu.cpp): a typed view.
    struct ItemCursorOffsets
    {
        uint8_t gap000[0x8];
        uint32_t offset2; // + 0x08: the third (x, y): 28, 13 (two halves)
    };
    static_assert(sizeof(ItemCursorOffsets) == 0xC);
    static_assert(offsetof(ItemCursorOffsets, offset2) == 0x8);
    // ItemMenuModeDraw's three cursor offsets (@5370)
    constexpr uint32_t kItemCursorOffsets = 0x293550;
    inline ItemCursorOffsets &itemCursorOffsets(uint8_t *ram) { return *Ptr<ItemCursorOffsets>{ram, kItemCursorOffsets}; }
    // </view ItemCursorOffsets>

    // <view ItemHelpWinArgs>
    // ItemMenuModeDraw's first float for MenuHelpWinDraw by the menu's language (@5342, 0x293510 in .data, copied to its stack: 11.4, then 12.7 for the six others; src/itemmenu.cpp): a typed view.
    struct ItemHelpWinArgs
    {
        uint8_t gap000[0x10];
        uint64_t lang45Arg; // + 0x10: languages 4 and 5's (12.7, 12.7; two floats in one doubleword)
        uint32_t lang6Arg; // + 0x18: language 6's (12.7; float bits)
    };
    static_assert(sizeof(ItemHelpWinArgs) == 0x20); // the object is 0x1C bytes: the rest is tail padding
    static_assert(offsetof(ItemHelpWinArgs, lang45Arg) == 0x10);
    static_assert(offsetof(ItemHelpWinArgs, lang6Arg) == 0x18);
    // ItemMenuModeDraw's help window floats by language (@5342)
    constexpr uint32_t kItemHelpWinArgs = 0x293510;
    inline ItemHelpWinArgs &itemHelpWinArgs(uint8_t *ram) { return *Ptr<ItemHelpWinArgs>{ram, kItemHelpWinArgs}; }
    // </view ItemHelpWinArgs>

    // <view ItemIconName>
    // The texture name "itemicon" DngActiveItemTextureCopy copies to its stack for setItemToReserved (@1707, 0x2942D0 in .data; src/itemmenu.cpp): a typed view.
    struct ItemIconName
    {
        uint8_t gap000[0x8];
        uint8_t terminator; // + 0x08: the name's terminating NUL
    };
    static_assert(sizeof(ItemIconName) == 0x9);
    static_assert(offsetof(ItemIconName, terminator) == 0x8);
    // the texture name "itemicon" (@1707)
    constexpr uint32_t kItemIconName = 0x2942D0;
    inline ItemIconName &itemIconName(uint8_t *ram) { return *Ptr<ItemIconName>{ram, kItemIconName}; }
    // </view ItemIconName>

    // <view ItemKindTable>
    // The items' kinds by category (@1920, 3 ints at 0x295638 in .bss/.data; src/seiton.cpp WhatIsKindofItem): a typed view.
    struct ItemKindTable
    {
        uint8_t gap000[0x8];
        uint32_t kind2; // + 0x08: the kind for an item whose info's first byte is 2
    };
    static_assert(sizeof(ItemKindTable) == 0xC);
    static_assert(offsetof(ItemKindTable, kind2) == 0x8);
    // the kind WhatIsKindofItem returns for the item info's first byte
    constexpr uint32_t kItemKindTable = 0x295638;
    inline ItemKindTable &itemKindTable(uint8_t *ram) { return *Ptr<ItemKindTable>{ram, kItemKindTable}; }
    // </view ItemKindTable>

    // <view ItemModeHelpMes>
    // ItemMenuMainKey's help message numbers by the item menu's mode, for atoraNameMes's window (@5068, 0x293500 in .data, copied to its stack: 0xB4, 0xB6, 0xB6, 0xB6, 0xB5, 0xB6; src/itemmenu.cpp): a typed view.
    struct ItemModeHelpMes
    {
        uint8_t gap000[0x8];
        uint32_t mode45Mes; // + 0x08: modes 4 and 5's message numbers (0xB5, 0xB6; two halves)
    };
    static_assert(sizeof(ItemModeHelpMes) == 0xC);
    static_assert(offsetof(ItemModeHelpMes, mode45Mes) == 0x8);
    // ItemMenuMainKey's help message numbers by mode (@5068)
    constexpr uint32_t kItemModeHelpMes = 0x293500;
    inline ItemModeHelpMes &itemModeHelpMes(uint8_t *ram) { return *Ptr<ItemModeHelpMes>{ram, kItemModeHelpMes}; }
    // </view ItemModeHelpMes>

    // <view ItemModeMes>
    // ItemMenuMainKey's message numbers by the item menu's mode, for its common message window (@4996, 0x2934E0 in .data, copied to its stack: -1, 0xC1, 0xBF, 0xBD, -1, -1, -1; -1 none; src/itemmenu.cpp): a typed view.
    struct ItemModeMes
    {
        uint8_t gap000[0x10];
        uint64_t mode45Mes; // + 0x10: modes 4 and 5's message numbers (-1, -1: none; two words in one doubleword)
        uint32_t mode6Mes; // + 0x18: mode 6's message number (-1: none)
    };
    static_assert(sizeof(ItemModeMes) == 0x20); // the object is 0x1C bytes: the rest is tail padding
    static_assert(offsetof(ItemModeMes, mode45Mes) == 0x10);
    static_assert(offsetof(ItemModeMes, mode6Mes) == 0x18);
    // ItemMenuMainKey's message numbers by mode (@4996)
    constexpr uint32_t kItemModeMes = 0x2934E0;
    inline ItemModeMes &itemModeMes(uint8_t *ram) { return *Ptr<ItemModeMes>{ram, kItemModeMes}; }
    // </view ItemModeMes>

    // <view ItemModePos>
    // ItemMenuModeDraw's (x, y) half pairs by the item menu's mode (@5345, 0x293530 in .data, copied to its stack; mode 0's and mode 5's y replaced from the board cursor; src/itemmenu.cpp): a typed view.
    struct ItemModePos
    {
        uint8_t gap000[0x10];
        uint64_t mode45Pos; // + 0x10: modes 4 and 5's (x, y): (0, 0), (282, 0) (four halves in one doubleword)
        uint32_t mode6Pos; // + 0x18: mode 6's (x, y): (0, 0) (two halves)
    };
    static_assert(sizeof(ItemModePos) == 0x20); // the object is 0x1C bytes: the rest is tail padding
    static_assert(offsetof(ItemModePos, mode45Pos) == 0x10);
    static_assert(offsetof(ItemModePos, mode6Pos) == 0x18);
    // ItemMenuModeDraw's (x, y) by mode (@5345)
    constexpr uint32_t kItemModePos = 0x293530;
    inline ItemModePos &itemModePos(uint8_t *ram) { return *Ptr<ItemModePos>{ram, kItemModePos}; }
    // </view ItemModePos>

    // <view ItemOpenBig>
    // The big treasure box's lid model (itemOpenBig, 0x1EB5F90 in the dungeon overlay's .bss; src/btmini.cpp): a typed view.
    struct ItemOpenBig
    {
        uint32_t model; // + 0x00: the lid's model (CFrame pointer), turned by BtGetTreasureboxBig_Init
        uint8_t gap004[0x84];
        uint32_t word88; // + 0x88: set to 10.0 (float bits) by BtGetTreasureboxBig_Loop as the motions start (the other boxes' models take frame 10 at +0x20)
        uint8_t gap08C[0x14];
    };
    static_assert(sizeof(ItemOpenBig) == 0xA0);
    static_assert(offsetof(ItemOpenBig, model) == 0x0);
    static_assert(offsetof(ItemOpenBig, word88) == 0x88);
    // the big treasure box's lid (a CMotionModel: "dun/etc/itemget_b/d01i01m")
    constexpr uint32_t kItemOpenBig = 0x1EB5F90; // in the dungeon overlay
    inline ItemOpenBig &itemOpenBig(uint8_t *ram) { return *Ptr<ItemOpenBig>{ram, kItemOpenBig}; }
    // </view ItemOpenBig>

    // <view ItemOpenBigFx>
    // The big treasure box's opening effect model (itemOpenBigFx, a CMotionModel, 0x1EB6030 in the dungeon overlay's .bss; src/dunmain.cpp LoadData, MainDraw): a typed view.
    struct ItemOpenBigFx
    {
        uint32_t mds; // + 0x00: the model loaded from its pack (CMotionModel::LoadPack); MainDraw draws it with MGDraw while btBigBoxShown
        uint8_t gap004[0x9C];
    };
    static_assert(sizeof(ItemOpenBigFx) == 0xA0);
    static_assert(offsetof(ItemOpenBigFx, mds) == 0x0);
    // the big treasure box's opening effect model (a CMotionModel)
    constexpr uint32_t kItemOpenBigFx = 0x1EB6030; // in the dungeon overlay
    inline ItemOpenBigFx &itemOpenBigFx(uint8_t *ram) { return *Ptr<ItemOpenBigFx>{ram, kItemOpenBigFx}; }
    // </view ItemOpenBigFx>

    // <view ItemOpenSmall>
    // The small treasure box's lid model (itemOpenSmall, 0x1EB5E50 in the dungeon overlay's .bss; src/btmini.cpp): a typed view.
    struct ItemOpenSmall
    {
        uint32_t model; // + 0x00: the lid's model (CFrame pointer), turned by BtGetTreasureboxSmall_Init
        uint8_t gap004[0x1C];
        uint32_t motionFrame; // + 0x20: the motion's frame (float bits; 10.0 as the box opens)
        uint8_t gap024[0x7C];
    };
    static_assert(sizeof(ItemOpenSmall) == 0xA0);
    static_assert(offsetof(ItemOpenSmall, model) == 0x0);
    static_assert(offsetof(ItemOpenSmall, motionFrame) == 0x20);
    // the small treasure box's lid (a CMotionModel: "dun/etc/itemget_s/d01i02m")
    constexpr uint32_t kItemOpenSmall = 0x1EB5E50; // in the dungeon overlay
    inline ItemOpenSmall &itemOpenSmall(uint8_t *ram) { return *Ptr<ItemOpenSmall>{ram, kItemOpenSmall}; }
    // </view ItemOpenSmall>

    // <view ItemShopFocusMes>
    // The item shop's message by focus (@2851, 3 ints at 0x2929B0 in .bss/.data; src/itemshop.cpp ItemShopDraw2): a typed view.
    struct ItemShopFocusMes
    {
        uint8_t gap000[0x8];
        uint32_t focus2Mes; // + 0x08: focus 2's message id (shown in atoraNameMes)
    };
    static_assert(sizeof(ItemShopFocusMes) == 0xC);
    static_assert(offsetof(ItemShopFocusMes, focus2Mes) == 0x8);
    // the message id of each shopMenu.focus
    constexpr uint32_t kItemShopFocusMes = 0x2929B0;
    inline ItemShopFocusMes &itemShopFocusMes(uint8_t *ram) { return *Ptr<ItemShopFocusMes>{ram, kItemShopFocusMes}; }
    // </view ItemShopFocusMes>

    // <view ItemShopMesOffsets>
    // The item shop's message offsets by language (@2860, 7 pairs of signed bytes at 0x2929C0 in .bss/.data; src/itemshop.cpp ItemShopDraw2): a typed view.
    struct ItemShopMesOffsets
    {
        uint8_t gap000[0x8];
        uint32_t lang4And5; // + 0x08: languages 4 and 5's offsets (x added to 0x12C, y to 0x64)
        uint16_t lang6; // + 0x0C: language 6's offsets (x added to 0x12C, y to 0x64)
    };
    static_assert(sizeof(ItemShopMesOffsets) == 0x10); // the object is 0xE bytes: the rest is tail padding
    static_assert(offsetof(ItemShopMesOffsets, lang4And5) == 0x8);
    static_assert(offsetof(ItemShopMesOffsets, lang6) == 0xC);
    // the x and y offsets (signed bytes) of commonMenuMes1 per language
    constexpr uint32_t kItemShopMesOffsets = 0x2929C0;
    inline ItemShopMesOffsets &itemShopMesOffsets(uint8_t *ram) { return *Ptr<ItemShopMesOffsets>{ram, kItemShopMesOffsets}; }
    // </view ItemShopMesOffsets>

    // <view KeyChoices>
    // CMonstorUnit::SetKey's three values, one taken by index as the key (@606, 0x2917F0 in .data, copied to its stack: 196, 198, 205; src/monstorunit.cpp): a typed view.
    struct KeyChoices
    {
        uint8_t gap000[0x8];
        uint32_t choice2; // + 0x08: the third value (205)
    };
    static_assert(sizeof(KeyChoices) == 0xC);
    static_assert(offsetof(KeyChoices, choice2) == 0x8);
    // SetKey's three values (@606)
    constexpr uint32_t kKeyChoices = 0x2917F0;
    inline KeyChoices &keyChoices(uint8_t *ram) { return *Ptr<KeyChoices>{ram, kKeyChoices}; }
    // </view KeyChoices>

    // <view LangsetAlpha>
    // The language screen's rows' alphas (Alpha, 0x1DABC80 in .bss; LangsetDraw; src/gamemain.cpp): a typed view.
    struct LangsetAlpha
    {
        uint32_t row0Alpha; // + 0x00: row 0's alpha for Fader::Get (64; 128 under the cursor)
        uint32_t row1Alpha; // + 0x04: row 1's alpha for Fader::Get (64; 128 under the cursor)
        uint32_t row2Alpha; // + 0x08: row 2's alpha for Fader::Get (64; 128 under the cursor)
        uint32_t row3Alpha; // + 0x0C: row 3's alpha for Fader::Get (64; 128 under the cursor)
        uint32_t row4Alpha; // + 0x10: row 4's alpha for Fader::Get (64; 128 under the cursor)
    };
    static_assert(sizeof(LangsetAlpha) == 0x14);
    static_assert(offsetof(LangsetAlpha, row0Alpha) == 0x0);
    static_assert(offsetof(LangsetAlpha, row1Alpha) == 0x4);
    static_assert(offsetof(LangsetAlpha, row2Alpha) == 0x8);
    static_assert(offsetof(LangsetAlpha, row3Alpha) == 0xC);
    static_assert(offsetof(LangsetAlpha, row4Alpha) == 0x10);
    // LangsetAlpha by its fields, each looked up on its own: an object across a native region's end (above).
    struct LangsetAlphaFields
    {
        uint32_t &row0Alpha;
        uint32_t &row1Alpha;
        uint32_t &row2Alpha;
        uint32_t &row3Alpha;
        uint32_t &row4Alpha;
    };
    // the language screen's five rows' alphas (Alpha)
    constexpr uint32_t kLangsetAlpha = 0x1DABC80;
    inline LangsetAlphaFields langsetAlpha(uint8_t *ram)
    {
        const uint32_t o = kLangsetAlpha;
        if (uint8_t *p = viewWhole(ram, o, 0x14))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC), *reinterpret_cast<uint32_t *>(p + 0x10)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}, *Ptr<uint32_t>{ram, o + 0x10}};
    }
    // </view LangsetAlpha>

    // <view LastWeaponTable>
    // The weapons IsLastWeapon checks (@399, 15 int16 at 0x295810 in .bss/.data; src/saveusers.cpp IsLastWeapon): a typed view.
    struct LastWeaponTable
    {
        uint8_t gap000[0x10];
        uint64_t weapons8To11; // + 0x10: weapons 8..11 (int16 each)
        uint32_t weapons12To13; // + 0x18: weapons 12 and 13 (int16 each)
        uint16_t weapon14; // + 0x1C: weapon 14, the last (int16)
    };
    static_assert(sizeof(LastWeaponTable) == 0x20); // the object is 0x1E bytes: the rest is tail padding
    static_assert(offsetof(LastWeaponTable, weapons8To11) == 0x10);
    static_assert(offsetof(LastWeaponTable, weapons12To13) == 0x18);
    static_assert(offsetof(LastWeaponTable, weapon14) == 0x1C);
    // the weapon numbers (int16) IsLastWeapon runs through TransWepNo
    constexpr uint32_t kLastWeaponTable = 0x295810;
    inline LastWeaponTable &lastWeaponTable(uint8_t *ram) { return *Ptr<LastWeaponTable>{ram, kLastWeaponTable}; }
    // </view LastWeaponTable>

    // <view LevelUpEffectFileNo>
    // The weapon level-up's effect file number by kind (@848, 0x2958B0 in .data; src/weaponlevelup.cpp): a typed view.
    struct LevelUpEffectFileNo
    {
        uint8_t gap000[0x8];
        uint32_t fileNo8To11; // + 0x08: the entries 8..11 (four bytes) of the file numbers
        uint16_t fileNo12To13; // + 0x0C: the entries 12..13 (two bytes) of the file numbers
    };
    static_assert(sizeof(LevelUpEffectFileNo) == 0x10); // the object is 0xE bytes: the rest is tail padding
    static_assert(offsetof(LevelUpEffectFileNo, fileNo8To11) == 0x8);
    static_assert(offsetof(LevelUpEffectFileNo, fileNo12To13) == 0xC);
    // the weapon level-up effect's file number by its kind (14 bytes, indexes of @846)
    constexpr uint32_t kLevelUpEffectFileNo = 0x2958B0;
    inline LevelUpEffectFileNo &levelUpEffectFileNo(uint8_t *ram) { return *Ptr<LevelUpEffectFileNo>{ram, kLevelUpEffectFileNo}; }
    // </view LevelUpEffectFileNo>

    // <view LevelUpEffectFiles>
    // The weapon level-up's effect file names (@846, 0x295850 in .data; src/weaponlevelup.cpp): a typed view.
    struct LevelUpEffectFiles
    {
        uint8_t gap000[0x10];
        uint32_t fileName4; // + 0x10: the fifth effect file's name (string pointer, strcat'd onto the path)
    };
    static_assert(sizeof(LevelUpEffectFiles) == 0x14);
    static_assert(offsetof(LevelUpEffectFiles, fileName4) == 0x10);
    // the weapon level-up effect files' names (five string pointers)
    constexpr uint32_t kLevelUpEffectFiles = 0x295850;
    inline LevelUpEffectFiles &levelUpEffectFiles(uint8_t *ram) { return *Ptr<LevelUpEffectFiles>{ram, kLevelUpEffectFiles}; }
    // </view LevelUpEffectFiles>

    // <view LevelUpEffectSeNo>
    // The weapon level-up's effect sound number by kind (@849, 0x2958C0 in .data; src/weaponlevelup.cpp): a typed view.
    struct LevelUpEffectSeNo
    {
        uint8_t gap000[0x10];
        uint64_t seNo8To11; // + 0x10: the entries 8..11 (four halves) of the sound numbers
        uint32_t seNo12To13; // + 0x18: the entries 12..13 (two halves) of the sound numbers
    };
    static_assert(sizeof(LevelUpEffectSeNo) == 0x20); // the object is 0x1C bytes: the rest is tail padding
    static_assert(offsetof(LevelUpEffectSeNo, seNo8To11) == 0x10);
    static_assert(offsetof(LevelUpEffectSeNo, seNo12To13) == 0x18);
    // the weapon level-up effect's sound number by its kind (14 halves, for SndSPSeLoadBG)
    constexpr uint32_t kLevelUpEffectSeNo = 0x2958C0;
    inline LevelUpEffectSeNo &levelUpEffectSeNo(uint8_t *ram) { return *Ptr<LevelUpEffectSeNo>{ram, kLevelUpEffectSeNo}; }
    // </view LevelUpEffectSeNo>

    // <view LoadWeapon2Table>
    // A six-word table of the dungeon's weapon load (@4998, 0x1DC27B0 in the dungeon overlay's .bss/.data; src/dunbattle.cpp LoadWeapon2): a typed view.
    struct LoadWeapon2Table
    {
        uint8_t gap000[0x10];
        uint64_t dword10; // + 0x10: used by LoadWeapon2: copied to the stack with the rest of the table and not read there
    };
    static_assert(sizeof(LoadWeapon2Table) == 0x18);
    static_assert(offsetof(LoadWeapon2Table, dword10) == 0x10);
    // a six-word table copied to LoadWeapon2's stack
    constexpr uint32_t kLoadWeapon2Table = 0x1DC27B0; // in the dungeon overlay
    inline LoadWeapon2Table &loadWeapon2Table(uint8_t *ram) { return *Ptr<LoadWeapon2Table>{ram, kLoadWeapon2Table}; }
    // </view LoadWeapon2Table>

    // <view LockOnReachTable>
    // The lock-on's per-character reach factors (@344, 0x1DC1B20 in the dungeon overlay's .data; src/dununit.cpp): a typed view.
    struct LockOnReachTable
    {
        uint8_t gap000[0x10];
        uint64_t reachScale45; // + 0x10: the fifth and sixth characters' factors (two floats) on a monster's lock-on distance
    };
    static_assert(sizeof(LockOnReachTable) == 0x18);
    static_assert(offsetof(LockOnReachTable, reachScale45) == 0x10);
    // the six characters' lock-on reach factors (floats, by the active character)
    constexpr uint32_t kLockOnReachTable = 0x1DC1B20; // in the dungeon overlay
    inline LockOnReachTable &lockOnReachTable(uint8_t *ram) { return *Ptr<LockOnReachTable>{ram, kLockOnReachTable}; }
    // </view LockOnReachTable>


    // <view MapJumpName>
    // The edit map's last map jump name (mapjump_name, 0x1D19B30 in .bss; src/editmap.cpp): a typed view.
    struct MapJumpName
    {
        uint8_t firstChar; // + 0x00: the name's first character (a 128-byte string; 0, empty, after LoadEditMapData)
        uint8_t gap001[0x7F];
    };
    static_assert(sizeof(MapJumpName) == 0x80);
    static_assert(offsetof(MapJumpName, firstChar) == 0x0);
    // the last map jump's name, copied into each entrance (CommandENTRANCE)
    constexpr uint32_t kMapJumpName = 0x1D19B30;
    inline MapJumpName &mapJumpName(uint8_t *ram) { return *Ptr<MapJumpName>{ram, kMapJumpName}; }
    // </view MapJumpName>

    // <view MapNoTrans>
    // The map numbers' translation (@6408, five halves, 0x2938F0 in .data; src/mainmenu.cpp MapNoTransFunc): a typed view.
    struct MapNoTrans
    {
        uint8_t gap000[0x8];
        uint16_t map4; // + 0x08: the number MapNoTransFunc gives map 4
    };
    static_assert(sizeof(MapNoTrans) == 0xA);
    static_assert(offsetof(MapNoTrans, map4) == 0x8);
    // the map numbers' translation for maps 0..4
    constexpr uint32_t kMapNoTrans = 0x2938F0;
    inline MapNoTrans &mapNoTrans(uint8_t *ram) { return *Ptr<MapNoTrans>{ram, kMapNoTrans}; }
    // </view MapNoTrans>

    // <view MenuDispRc>
    // The menu screen's rectangle (MenuDispRc, 0x1DA6A90 in .bss; set by the static constructor, given to DrawMenu2DSprite by DrawFullSizePicture; src/statics.cpp, src/stockitem.cpp): a typed view.
    struct MenuDispRc
    {
        uint32_t x; // + 0x00: the rectangle's x (0)
        uint32_t y; // + 0x04: the rectangle's y (0)
        uint32_t w; // + 0x08: the rectangle's width (640)
        uint32_t h; // + 0x0C: the rectangle's height (448)
    };
    static_assert(sizeof(MenuDispRc) == 0x10);
    static_assert(offsetof(MenuDispRc, x) == 0x0);
    static_assert(offsetof(MenuDispRc, y) == 0x4);
    static_assert(offsetof(MenuDispRc, w) == 0x8);
    static_assert(offsetof(MenuDispRc, h) == 0xC);
    // the menu screen's rectangle (MenuDispRc)
    constexpr uint32_t kMenuDispRc = 0x1DA6A90;
    inline MenuDispRc &menuDispRc(uint8_t *ram) { return *Ptr<MenuDispRc>{ram, kMenuDispRc}; }
    // </view MenuDispRc>

    // <view BtlMenuIconPos>
    // The main (battle) menu's icon places (0x1D90420 in .bss: eight (x, y) float pairs; src/mainmenu.cpp): the town
    // edit menu's MenuIconPos's twin.
    struct BtlMenuIconPos
    {
        IconPlace places[8]; // + 0x00: the icons' places (BattleMenuInit: x -150, y 48 + 40 i; for an item's throw -230 from the second on, the first at (70, 28); BattleMenuAppear eases them a quarter of the way each frame, BattleMenuExit toward x -198; GetMenuModeMax of them used)
    };
    static_assert(sizeof(BtlMenuIconPos) == 0x40);
    static_assert(offsetof(BtlMenuIconPos, places) == 0x0);
    // the main menu's icon places
    constexpr uint32_t kBtlMenuIconPos = 0x1D90420;
    inline BtlMenuIconPos &btlMenuIconPos(uint8_t *ram) { return *Ptr<BtlMenuIconPos>{ram, kBtlMenuIconPos}; }
    // </view BtlMenuIconPos>

    // <view MenuIconPos>
    // The town edit menu's icon places (MenuIconPos, 0x1D9EF20 in .bss: six (x, y) float pairs, 8 bytes each; src/editmenu.cpp): a typed view.
    struct MenuIconPos
    {
        IconPlace places[6]; // + 0x00: the icons' places (EditMenuInit: x from its table at 0x293CA0, y 40 i + 74; the menu's slides move them; GetEditMenuMax of them used)
    };
    static_assert(sizeof(MenuIconPos) == 0x30);
    static_assert(offsetof(MenuIconPos, places) == 0x0);
    // the town edit menu's icon places (an (x, y) pair each)
    constexpr uint32_t kMenuIconPos = 0x1D9EF20;
    inline MenuIconPos &menuIconPos(uint8_t *ram) { return *Ptr<MenuIconPos>{ram, kMenuIconPos}; }
    // </view MenuIconPos>

    // <view MgPickQuery>
    // One of the z-buffer pick queries (16 bytes; mgPickZBuff's 16 from 0x1C751C0; MgPickZBuff below is the first;
    // src/events.cpp reads them back after the frame, src/editdraw.cpp's lens flare asks).
    struct MgPickQuery
    {
        uint32_t on; // + 0x00: 1 when the point is queried
        uint32_t x; // + 0x04: the point's screen x (the read back skips it unless 4 <= x < 637)
        uint32_t y; // + 0x08: the point's screen y (4 <= y < 445)
        uint32_t depth; // + 0x0C: the depth read back (-1 off screen)
    };
    static_assert(sizeof(MgPickQuery) == 0x10);
    static_assert(offsetof(MgPickQuery, on) == 0x0);
    static_assert(offsetof(MgPickQuery, x) == 0x4);
    static_assert(offsetof(MgPickQuery, y) == 0x8);
    static_assert(offsetof(MgPickQuery, depth) == 0xC);
    // </view MgPickQuery>

    // <view MgPickZBuff>
    // The z-buffer pick queries (mgPickZBuff, 16 entries of 16 bytes at 0x1C751C0 in .bss/.data; src/editdraw.cpp EdDrawLensFlare): a typed view.
    struct MgPickZBuff
    {
        uint32_t on; // + 0x00: 1 when the point is queried (set by EdDrawLensFlare)
        uint32_t x; // + 0x04: the point's screen x
        uint32_t y; // + 0x08: the point's screen y
        uint32_t depth; // + 0x0C: the depth read back (-1 off screen); the lens flare is drawn when it is at least the point's z + 100
        uint8_t gap010[0xF0];
    };
    static_assert(sizeof(MgPickZBuff) == 0x100);
    static_assert(offsetof(MgPickZBuff, on) == 0x0);
    static_assert(offsetof(MgPickZBuff, x) == 0x4);
    static_assert(offsetof(MgPickZBuff, y) == 0x8);
    static_assert(offsetof(MgPickZBuff, depth) == 0xC);
    // MgPickZBuff by its fields, each looked up on its own: an object across a native region's end (above).
    struct MgPickZBuffFields
    {
        uint32_t &on;
        uint32_t &x;
        uint32_t &y;
        uint32_t &depth;
    };
    // the z-buffer depth queries (16 of 16 bytes; this view is the first)
    constexpr uint32_t kMgPickZBuff = 0x1C751C0;
    inline MgPickZBuffFields mgPickZBuff(uint8_t *ram)
    {
        const uint32_t o = kMgPickZBuff;
        if (uint8_t *p = viewWhole(ram, o, 0x100))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // </view MgPickZBuff>

    // <view MinimapTexInit>
    // The floor images' texture block argument's initializer (@770, 0x27A680 in .data; src/teigi.cpp): a typed view.
    struct MinimapTexInit
    {
        uint8_t gap000[0x10];
        uint64_t dword10; // + 0x10: used by TEIGIImgLoad (the initializer's last 8 bytes, copied into its LoadTextureBlock argument)
    };
    static_assert(sizeof(MinimapTexInit) == 0x18);
    static_assert(offsetof(MinimapTexInit, dword10) == 0x10);
    // the initial value of TEIGIImgLoad's LoadTextureBlock argument (its +0 then the mini map's file)
    constexpr uint32_t kMinimapTexInit = 0x27A680;
    inline MinimapTexInit &minimapTexInit(uint8_t *ram) { return *Ptr<MinimapTexInit>{ram, kMinimapTexInit}; }
    // </view MinimapTexInit>

    // <view MotionStepSpeeds>
    // The menu character's motion speeds by step count (@1136, three floats, 0x293A98 in .data; src/mainmenu.cpp SetNowCharaMotionNo): a typed view.
    struct MotionStepSpeeds
    {
        uint8_t gap000[0x8];
        uint32_t speed2; // + 0x08: the speed for step count 2 (float bits; written to the motion info's + 8)
    };
    static_assert(sizeof(MotionStepSpeeds) == 0xC);
    static_assert(offsetof(MotionStepSpeeds, speed2) == 0x8);
    // the menu character's motion speeds by step count
    constexpr uint32_t kMotionStepSpeeds = 0x293A98;
    inline MotionStepSpeeds &motionStepSpeeds(uint8_t *ram) { return *Ptr<MotionStepSpeeds>{ram, kMotionStepSpeeds}; }
    // </view MotionStepSpeeds>

    // <view MoveCameraRefSigns>
    // EdDMoveCameraRef's corner signs for the bound's eight corners (@449, 0x2A1F30 in .data, copied to its stack: -1.0, 1.0; src/eddebug.cpp): a typed view.
    struct MoveCameraRefSigns
    {
        uint64_t signs; // + 0x00: -1.0 and 1.0 (two floats in one doubleword)
    };
    static_assert(sizeof(MoveCameraRefSigns) == 0x8);
    static_assert(offsetof(MoveCameraRefSigns, signs) == 0x0);
    // MoveCameraRefSigns by its fields, each looked up on its own: an object across a native region's end (above).
    struct MoveCameraRefSignsFields
    {
        uint64_t &signs;
    };
    // EdDMoveCameraRef's corner signs (@449)
    constexpr uint32_t kMoveCameraRefSigns = 0x2A1F30;
    inline MoveCameraRefSignsFields moveCameraRefSigns(uint8_t *ram)
    {
        const uint32_t o = kMoveCameraRefSigns;
        if (uint8_t *p = viewWhole(ram, o, 0x8))
            return {*reinterpret_cast<uint64_t *>(p + 0x0)};
        return {*Ptr<uint64_t>{ram, o + 0x0}};
    }
    // </view MoveCameraRefSigns>

    // <view MoveCameraSigns>
    // EdDMoveCamera's corner signs for the bound's eight corners (@425, 0x2A1F28 in .data, copied to its stack: -1.0, 1.0; src/eddebug.cpp): a typed view.
    struct MoveCameraSigns
    {
        uint64_t signs; // + 0x00: -1.0 and 1.0 (two floats in one doubleword)
    };
    static_assert(sizeof(MoveCameraSigns) == 0x8);
    static_assert(offsetof(MoveCameraSigns, signs) == 0x0);
    // MoveCameraSigns by its fields, each looked up on its own: an object across a native region's end (above).
    struct MoveCameraSignsFields
    {
        uint64_t &signs;
    };
    // EdDMoveCamera's corner signs (@425)
    constexpr uint32_t kMoveCameraSigns = 0x2A1F28;
    inline MoveCameraSignsFields moveCameraSigns(uint8_t *ram)
    {
        const uint32_t o = kMoveCameraSigns;
        if (uint8_t *p = viewWhole(ram, o, 0x8))
            return {*reinterpret_cast<uint64_t *>(p + 0x0)};
        return {*Ptr<uint64_t>{ram, o + 0x0}};
    }
    // </view MoveCameraSigns>

    // <view MyEffectEntryTbl>
    // The characters' effect entry pointers (MyEffectEntry_Tbl, 0x1DC21F0 in the dungeon overlay's .data: 15 pointers to 0x70-byte entries, character 3's five at +0xC, character 5's six at +0x24; Get_Main_EffectPtr; src/dunchara.cpp): a typed view.
    struct MyEffectEntryTbl
    {
        uint32_t chara0Effect; // + 0x00: character 0's effect entry (pointer, 0x1DC1B60: "c01_fuusya")
        uint32_t chara1Effect; // + 0x04: character 1's (Xiao's) effect entry (pointer, 0x1DC1BD0)
        uint32_t chara2Effect; // + 0x08: character 2's effect entry (pointer, 0x1DC1C40)
        uint8_t gap00C[0x14];
        uint32_t chara4Effect; // + 0x20: character 4's effect entry (pointer, 0x1DC1D90)
        uint8_t gap024[0x18];
    };
    static_assert(sizeof(MyEffectEntryTbl) == 0x3C);
    static_assert(offsetof(MyEffectEntryTbl, chara0Effect) == 0x0);
    static_assert(offsetof(MyEffectEntryTbl, chara1Effect) == 0x4);
    static_assert(offsetof(MyEffectEntryTbl, chara2Effect) == 0x8);
    static_assert(offsetof(MyEffectEntryTbl, chara4Effect) == 0x20);
    // the characters' effect entries by character (MyEffectEntry_Tbl)
    constexpr uint32_t kMyEffectEntryTbl = 0x1DC21F0; // in the dungeon overlay
    inline MyEffectEntryTbl &myEffectEntryTbl(uint8_t *ram) { return *Ptr<MyEffectEntryTbl>{ram, kMyEffectEntryTbl}; }
    // </view MyEffectEntryTbl>

    // <view NameCharWidths>
    // The entered name's letter widths by language (@417, seven floats, 0x2959F0 in .data; src/nameenter.cpp DrawCharaNameUp): a typed view.
    struct NameCharWidths
    {
        uint8_t gap000[0x10];
        uint64_t widths45; // + 0x10: languages 4's and 5's widths (two floats; the name's x is 290 - length / 2 x width)
        uint32_t width6; // + 0x18: language 6's width (float bits)
    };
    static_assert(sizeof(NameCharWidths) == 0x20); // the object is 0x1C bytes: the rest is tail padding
    static_assert(offsetof(NameCharWidths, widths45) == 0x10);
    static_assert(offsetof(NameCharWidths, width6) == 0x18);
    // the entered name's letter widths by language
    constexpr uint32_t kNameCharWidths = 0x2959F0;
    inline NameCharWidths &nameCharWidths(uint8_t *ram) { return *Ptr<NameCharWidths>{ram, kNameCharWidths}; }
    // </view NameCharWidths>

    // <view NameCursorXs>
    // The name entry's cursor x by cursor, the second layout (@694, eleven halves, 0x295B00 in .data; src/nameenter.cpp NameEnterDraw): a typed view.
    struct NameCursorXs
    {
        uint8_t gap000[0x10];
        uint32_t cursorX89; // + 0x10: cursors 8's and 9's x (two halves)
        uint16_t cursorX10; // + 0x14: cursor 10's x
    };
    static_assert(sizeof(NameCursorXs) == 0x18); // the object is 0x16 bytes: the rest is tail padding
    static_assert(offsetof(NameCursorXs, cursorX89) == 0x10);
    static_assert(offsetof(NameCursorXs, cursorX10) == 0x14);
    // the name entry's cursor x by cursor (the second layout)
    constexpr uint32_t kNameCursorXs = 0x295B00;
    inline NameCursorXs &nameCursorXs(uint8_t *ram) { return *Ptr<NameCursorXs>{ram, kNameCursorXs}; }
    // </view NameCursorXs>

    // <view NameEnterKeyInit>
    // NameEnterKey's 12-byte local's initial values (@887, 0x295B18 in .data; src/nameenter.cpp): a typed view.
    struct NameEnterKeyInit
    {
        uint8_t gap000[0x8];
        uint32_t word08; // + 0x08: used by NameEnterKey (copied to the stack; the copy is not read after)
    };
    static_assert(sizeof(NameEnterKeyInit) == 0xC);
    static_assert(offsetof(NameEnterKeyInit, word08) == 0x8);
    // NameEnterKey's 12-byte local's initial values
    constexpr uint32_t kNameEnterKeyInit = 0x295B18;
    inline NameEnterKeyInit &nameEnterKeyInit(uint8_t *ram) { return *Ptr<NameEnterKeyInit>{ram, kNameEnterKeyInit}; }
    // </view NameEnterKeyInit>

    // <view NameTextureInit>
    // The name drawing's texture table's initial values (@365, three words, 0x2959C0 in .data; src/nameenter.cpp DrawCharaName): a typed view.
    struct NameTextureInit
    {
        uint8_t gap000[0x8];
        uint32_t texture2; // + 0x08: the third slot's initial value (DrawCharaName overwrites it with nameTexture1 at once)
    };
    static_assert(sizeof(NameTextureInit) == 0xC);
    static_assert(offsetof(NameTextureInit, texture2) == 0x8);
    // the name drawing's three texture slots' initial values
    constexpr uint32_t kNameTextureInit = 0x2959C0;
    inline NameTextureInit &nameTextureInit(uint8_t *ram) { return *Ptr<NameTextureInit>{ram, kNameTextureInit}; }
    // </view NameTextureInit>

    // <view NumberSprite>
    // The menu numbers' sprite rects (NumberSprite, 0x292B10 in .bss/.data; src/weaponmenu.cpp RepairAndLevelUpDraw; its +0x10 rect is DrawMenuNumber's): a typed view.
    struct NumberSprite
    {
        uint8_t gap000[0x18];
        uint32_t digitW; // + 0x18: the digits' rect width; RepairAndLevelUpDraw moves a one-digit number right by half of it
        uint8_t gap01C[0x4];
    };
    static_assert(sizeof(NumberSprite) == 0x20);
    static_assert(offsetof(NumberSprite, digitW) == 0x18);
    // the menu numbers' sprite rects (the digits' RECT at +0x10)
    constexpr uint32_t kNumberSprite = 0x292B10;
    inline NumberSprite &numberSprite(uint8_t *ram) { return *Ptr<NumberSprite>{ram, kNumberSprite}; }
    // </view NumberSprite>

    // <view OpSceneFiles>
    // The opening scene's model files (@388, 3 pairs of words at 0x1DD5800 in the title overlay's .bss/.data; src/opening.cpp LoadScene): a typed view.
    struct OpSceneFiles
    {
        uint8_t gap000[0x10];
        uint64_t model2; // + 0x10: model 2's file name (LoadFile) and pack name (LoadPackData) pointers
    };
    static_assert(sizeof(OpSceneFiles) == 0x18);
    static_assert(offsetof(OpSceneFiles, model2) == 0x10);
    // the file and pack names of LoadScene's three models
    constexpr uint32_t kOpSceneFiles = 0x1DD5800; // in the title overlay
    inline OpSceneFiles &opSceneFiles(uint8_t *ram) { return *Ptr<OpSceneFiles>{ram, kOpSceneFiles}; }
    // </view OpSceneFiles>

    // <view CShot>
    // The dungeon's shots (CSHOT, 0x400 bytes, 0x1EC8540 in the dungeon overlay: dunShots; the genie's attack starts
    // them, the battle steps and draws them): twelve shots, each a place and a velocity, alive while its active flag is up.
    struct CShot
    {
        uint8_t gap000[0x40];
        FVector pos[12]; // + 0x040: each shot's place (the weapon's tip at the start; step adds the velocity)
        uint8_t gap100[0xC0];
        FVector vel[12]; // + 0x1C0: each shot's velocity (5.0 long, at the target or ahead)
        uint32_t stopped[12]; // + 0x280: 0 lets step move it and test it against the walls (the start clears it)
        uint32_t life[12]; // + 0x2B0: each shot's frames left (120 at the start; step counts it down and ends the shot at 0)
        uint32_t power[12]; // + 0x2E0: each shot's value (the attack's), handed to CCollisionData::Set when checkCollision stops it
        uint32_t scale[12]; // + 0x310: each shot's size as drawn (float bits; 1.0 at the start; draw's set3DCellModel)
        uint8_t gap340[0x60];
        uint32_t word3A0[12]; // + 0x3A0: a word per shot (0 at the start); step and draw do not read it
        uint32_t active[12]; // + 0x3D0: the shot is flying (the start sets 1; GameInit clears them; a hit or the end of its life clears it)
    };
    static_assert(sizeof(CShot) == 0x400);
    static_assert(offsetof(CShot, pos) == 0x40);
    static_assert(offsetof(CShot, vel) == 0x1C0);
    static_assert(offsetof(CShot, stopped) == 0x280);
    static_assert(offsetof(CShot, life) == 0x2B0);
    static_assert(offsetof(CShot, power) == 0x2E0);
    static_assert(offsetof(CShot, scale) == 0x310);
    static_assert(offsetof(CShot, word3A0) == 0x3A0);
    static_assert(offsetof(CShot, active) == 0x3D0);
    constexpr uint32_t kDunShots = 0x1EC8540; // in the dungeon overlay
    // </view CShot>

    // <view CShotMachinegun>
    // Ozumond's machine gun shots (CSHOT_MACHINGUN, 0x2C0 bytes, 0x1EFB030 in the dungeon overlay's .bss: Ozumond's
    // attack sets one, the battle steps them): sixteen shots, each a place and a velocity, alive while its age counts.
    struct CShotMachinegun
    {
        FVector pos[16]; // + 0x000: each shot's place (Set copies its first argument; Step adds the velocity each frame)
        FVector vel[16]; // + 0x100: each shot's velocity (Set's second argument: Ozumond's, 10.0 long)
        uint32_t power[16]; // + 0x200: each shot's value (Set's third argument), handed to CCollisionData::Set when checkCollision returns 3 (1 shows the hit effect instead)
        uint32_t word240[16]; // + 0x240: Set's fourth argument per shot (Ozumond passes 0); Step does not read it
        uint32_t age[16]; // + 0x280: each shot's frames (0 a free slot; Set starts it at 1; Step counts it up and frees it at 240, or on a hit)
    };
    static_assert(sizeof(CShotMachinegun) == 0x2C0);
    static_assert(offsetof(CShotMachinegun, pos) == 0x0);
    static_assert(offsetof(CShotMachinegun, vel) == 0x100);
    static_assert(offsetof(CShotMachinegun, power) == 0x200);
    static_assert(offsetof(CShotMachinegun, word240) == 0x240);
    static_assert(offsetof(CShotMachinegun, age) == 0x280);
    constexpr uint32_t kOzumondGun = 0x1EFB030; // in the dungeon overlay
    // </view CShotMachinegun>

    // <view OzumondFire>
    // Ozumond's flame (OzumondFire, a CSHOT_FIREBAR of 3344 bytes, 0x1EFB2F0 in the dungeon overlay's .bss; src/dunmain.cpp GameInit, src/ozumond.cpp): a typed view.
    struct OzumondFire
    {
        uint8_t gap000[0xD00];
        uint32_t firstFlame; // + 0xD00: the first flame slot (added to each flame's index into the position, velocity, turn and size arrays; GameInit clears it)
        uint8_t gapD04[0xC];
    };
    static_assert(sizeof(OzumondFire) == 0xD10);
    static_assert(offsetof(OzumondFire, firstFlame) == 0xD00);
    // Ozumond's flame (a CSHOT_FIREBAR)
    constexpr uint32_t kOzumondFire = 0x1EFB2F0; // in the dungeon overlay
    inline OzumondFire &ozumondFire(uint8_t *ram) { return *Ptr<OzumondFire>{ram, kOzumondFire}; }
    // </view OzumondFire>

    // <view QuickChangeTexInit>
    // The quick character change's texture block argument's initializer (@1302, 0x294230 in .data; src/charachange.cpp): a typed view.
    struct QuickChangeTexInit
    {
        uint8_t gap000[0x10];
        uint64_t dword10; // + 0x10: used by StartQuickChange (the initializer's last 8 bytes, copied into its LoadTextureBlockEX argument)
    };
    static_assert(sizeof(QuickChangeTexInit) == 0x18);
    static_assert(offsetof(QuickChangeTexInit, dword10) == 0x10);
    // the initial value of StartQuickChange's LoadTextureBlockEX argument (its +4 then its second argument)
    constexpr uint32_t kQuickChangeTexInit = 0x294230;
    inline QuickChangeTexInit &quickChangeTexInit(uint8_t *ram) { return *Ptr<QuickChangeTexInit>{ram, kQuickChangeTexInit}; }
    // </view QuickChangeTexInit>

    // <view RandTable>
    // The speech bubbles' random table (RandTbl, 64 floats, 0x1CF8FF0 in .bss; src/clsmes.cpp MakeRandTbl, DrawMaru, ClsMes::MakeFukidashi_sub): a typed view.
    struct RandTable
    {
        uint32_t value0; // + 0x00: the first of the 64 floats MakeRandTbl fills (float bits)
        uint8_t gap004[0xFC];
    };
    static_assert(sizeof(RandTable) == 0x100);
    static_assert(offsetof(RandTable, value0) == 0x0);
    // the speech bubbles' random table (64 floats)
    constexpr uint32_t kRandTbl = 0x1CF8FF0;
    inline RandTable &randTbl(uint8_t *ram) { return *Ptr<RandTable>{ram, kRandTbl}; }
    // the speech bubbles' second random table (64 floats)
    constexpr uint32_t kRandTbl2 = 0x1CF90F0;
    inline RandTable &randTbl2(uint8_t *ram) { return *Ptr<RandTable>{ram, kRandTbl2}; }
    // </view RandTable>

    // <view RandomMapChoices>
    // buildRandomMap's three values, one picked at random into the map's +0x464 (@3162, 0x27A090 in .data, copied to its stack: 196, 198, 205; src/dunmap.cpp): a typed view.
    struct RandomMapChoices
    {
        uint8_t gap000[0x8];
        uint32_t choice2; // + 0x08: the third value (205)
    };
    static_assert(sizeof(RandomMapChoices) == 0xC);
    static_assert(offsetof(RandomMapChoices, choice2) == 0x8);
    // buildRandomMap's three values (@3162)
    constexpr uint32_t kRandomMapChoices = 0x27A090;
    inline RandomMapChoices &randomMapChoices(uint8_t *ram) { return *Ptr<RandomMapChoices>{ram, kRandomMapChoices}; }
    // </view RandomMapChoices>

    // <view RogoAlphaW>
    // The floor title logo's hold (rogoAlphaW, 0x1EB3AC0 in the dungeon overlay's .bss/.data; src/dunmove.cpp MoveChara): a typed view.
    struct RogoAlphaW
    {
        uint8_t gap000[0x8];
        uint32_t wait; // + 0x08: frames the logo stays (120 once faded in, counted down to 0)
    };
    static_assert(sizeof(RogoAlphaW) == 0xC);
    static_assert(offsetof(RogoAlphaW, wait) == 0x8);
    // the floor title logo's hold counter
    constexpr uint32_t kRogoAlphaW = 0x1EB3AC0; // in the dungeon overlay
    inline RogoAlphaW &rogoAlphaW(uint8_t *ram) { return *Ptr<RogoAlphaW>{ram, kRogoAlphaW}; }
    // </view RogoAlphaW>

    // <view SceneAPackNames>
    // The title scene A's character pack names (@881, five string pointers, 0x1DDB220 in the title overlay's .data; src/titlescenea.cpp InitProcA): a typed view.
    struct SceneAPackNames
    {
        uint8_t gap000[0x10];
        uint32_t name4; // + 0x10: the fifth character's pack name (string pointer; loaded into opChara 4)
    };
    static_assert(sizeof(SceneAPackNames) == 0x14);
    static_assert(offsetof(SceneAPackNames, name4) == 0x10);
    // the title scene A's character pack names
    constexpr uint32_t kSceneAPackNames = 0x1DDB220; // in the title overlay
    inline SceneAPackNames &sceneAPackNames(uint8_t *ram) { return *Ptr<SceneAPackNames>{ram, kSceneAPackNames}; }
    // </view SceneAPackNames>

    // <view SceneDPackNames>
    // The title scene D's character pack names (@1266, three string pointers, 0x1DDB728 in the title overlay's .data; src/titlescenea.cpp InitProcD): a typed view.
    struct SceneDPackNames
    {
        uint8_t gap000[0x8];
        uint32_t name2; // + 0x08: the third character's pack name (string pointer; loaded into opChara 2)
    };
    static_assert(sizeof(SceneDPackNames) == 0xC);
    static_assert(offsetof(SceneDPackNames, name2) == 0x8);
    // the title scene D's character pack names
    constexpr uint32_t kSceneDPackNames = 0x1DDB728; // in the title overlay
    inline SceneDPackNames &sceneDPackNames(uint8_t *ram) { return *Ptr<SceneDPackNames>{ram, kSceneDPackNames}; }
    // </view SceneDPackNames>

    // <view SceneFPackNames>
    // The title scene F's character pack names (@1391, six string pointers, 0x1DDB860 in the title overlay's .data; src/titlescenea.cpp InitProcF): a typed view.
    struct SceneFPackNames
    {
        uint8_t gap000[0x10];
        uint64_t names45; // + 0x10: the fifth and sixth characters' pack names (two string pointers; opChara 4 and 5)
    };
    static_assert(sizeof(SceneFPackNames) == 0x18);
    static_assert(offsetof(SceneFPackNames, names45) == 0x10);
    // the title scene F's character pack names
    constexpr uint32_t kSceneFPackNames = 0x1DDB860; // in the title overlay
    inline SceneFPackNames &sceneFPackNames(uint8_t *ram) { return *Ptr<SceneFPackNames>{ram, kSceneFPackNames}; }
    // </view SceneFPackNames>

    // <view SceneGPackNames>
    // The title scene G's character pack names (@1462, three string pointers, 0x1DDB920 in the title overlay's .data; src/titlescenea.cpp InitProcG): a typed view.
    struct SceneGPackNames
    {
        uint8_t gap000[0x8];
        uint32_t name2; // + 0x08: the third character's pack name (string pointer; loaded into opChara 2)
    };
    static_assert(sizeof(SceneGPackNames) == 0xC);
    static_assert(offsetof(SceneGPackNames, name2) == 0x8);
    // the title scene G's character pack names
    constexpr uint32_t kSceneGPackNames = 0x1DDB920; // in the title overlay
    inline SceneGPackNames &sceneGPackNames(uint8_t *ram) { return *Ptr<SceneGPackNames>{ram, kSceneGPackNames}; }
    // </view SceneGPackNames>

    // <view SceneGPackNames2>
    // The title scene G's second models' pack names (@1471, three string pointers, 0x1DDB930 in the title overlay's .data; src/titlescenea.cpp InitProcG, the models at 0x1E4C3F0): a typed view.
    struct SceneGPackNames2
    {
        uint8_t gap000[0x8];
        uint32_t name2; // + 0x08: the third model's pack name (string pointer; loaded into the model at 0x1E4C3F0 + 2 x 0x11B0)
    };
    static_assert(sizeof(SceneGPackNames2) == 0xC);
    static_assert(offsetof(SceneGPackNames2, name2) == 0x8);
    // the title scene G's second models' pack names
    constexpr uint32_t kSceneGPackNames2 = 0x1DDB930; // in the title overlay
    inline SceneGPackNames2 &sceneGPackNames2(uint8_t *ram) { return *Ptr<SceneGPackNames2>{ram, kSceneGPackNames2}; }
    // </view SceneGPackNames2>

    // <view SceneIPackNames>
    // The title scene I's character pack names (@1613, three string pointers, 0x1DDBA48 in the title overlay's .data; src/titlescenea.cpp InitProcI): a typed view.
    struct SceneIPackNames
    {
        uint8_t gap000[0x8];
        uint32_t name2; // + 0x08: the third character's pack name (string pointer; loaded into opChara 2)
    };
    static_assert(sizeof(SceneIPackNames) == 0xC);
    static_assert(offsetof(SceneIPackNames, name2) == 0x8);
    // the title scene I's character pack names
    constexpr uint32_t kSceneIPackNames = 0x1DDBA48; // in the title overlay
    inline SceneIPackNames &sceneIPackNames(uint8_t *ram) { return *Ptr<SceneIPackNames>{ram, kSceneIPackNames}; }
    // </view SceneIPackNames>

    // <view SeInfEntry>
    // A sound effect's entry in se_inf_tbl (4 bytes; SeInfTbl's 3,000; src/csound.cpp).
    struct SeInfEntry
    {
        int8_t program; // + 0x0: the MIDI program it plays (sent as a program change; GetSeNo matches its first argument here)
        int8_t note; // + 0x1: the note it plays (the note-on's key; GetSeNo matches its second argument here)
        int16_t level; // + 0x2: the value sent in SE_Play's 0xF9 message (its third byte)
    };
    static_assert(sizeof(SeInfEntry) == 0x4);
    static_assert(offsetof(SeInfEntry, program) == 0x0);
    static_assert(offsetof(SeInfEntry, note) == 0x1);
    static_assert(offsetof(SeInfEntry, level) == 0x2);
    // </view SeInfEntry>

    // <view SeInfTbl>
    // The sound effects' table (se_inf_tbl, 0x1CE9F50 in .bss: 3,000 4-byte entries read from the file by LoadSeInf, then the count; src/csound.cpp): a typed view.
    struct SeInfTbl
    {
        SeInfEntry entries[3000]; // + 0x0: the effects, numbered from 0 (GetSeNo's answer)
        uint32_t count; // + 0x2EE0: the entries read (LoadSeInf counts them; GetSeNo's bound)
    };
    static_assert(sizeof(SeInfTbl) == 0x2EE4);
    static_assert(offsetof(SeInfTbl, entries) == 0x0);
    static_assert(offsetof(SeInfTbl, count) == 0x2EE0);
    // SeInfTbl by its fields, each looked up on its own: an object across a native region's end (above).
    struct SeInfTblFields
    {
        uint32_t &count;
    };
    // the sound effects' table (se_inf_tbl)
    constexpr uint32_t kSeInfTbl = 0x1CE9F50;
    inline SeInfTblFields seInfTbl(uint8_t *ram)
    {
        const uint32_t o = kSeInfTbl;
        if (uint8_t *p = viewWhole(ram, o, 0x2EE4))
            return {*reinterpret_cast<uint32_t *>(p + 0x2EE0)};
        return {*Ptr<uint32_t>{ram, o + 0x2EE0}};
    }
    // </view SeInfTbl>

    // <view SellTicketTable>
    // A three-word table of the shop's ticket draw (@1894, 0x292840 in .bss/.data; src/shopdraw.cpp DrawSellTicket22): a typed view.
    struct SellTicketTable
    {
        uint8_t gap000[0x8];
        uint32_t word08; // + 0x08: used by DrawSellTicket22: copied to the stack with the rest of the table and not read there
    };
    static_assert(sizeof(SellTicketTable) == 0xC);
    static_assert(offsetof(SellTicketTable, word08) == 0x8);
    // a three-word table copied to DrawSellTicket22's stack
    constexpr uint32_t kSellTicketTable = 0x292840;
    inline SellTicketTable &sellTicketTable(uint8_t *ram) { return *Ptr<SellTicketTable>{ram, kSellTicketTable}; }
    // </view SellTicketTable>

    // <view ShockWave>
    // The bombs' shock wave light (ShockWave, a CShockWave, 0x1F00110 in the dungeon overlay's .bss; dunBombLight; src/dunmain.cpp GameInit): a typed view.
    struct ShockWave
    {
        uint8_t gap000[0x28];
        uint32_t active; // + 0x28: nonzero while it runs (CShockWave::Step steps it, clears it when faded; GameInit clears it)
        uint8_t gap02C[0x4];
    };
    static_assert(sizeof(ShockWave) == 0x30);
    static_assert(offsetof(ShockWave, active) == 0x28);
    // the bombs' shock wave light (CShockWave; dunBombLight)
    constexpr uint32_t kShockWave = 0x1F00110; // in the dungeon overlay
    inline ShockWave &shockWave(uint8_t *ram) { return *Ptr<ShockWave>{ram, kShockWave}; }
    // </view ShockWave>

    // <view ShopFlagCounts>
    // The shop's flag lists' lengths (@1581, 3 ints at 0x2927B0 in .bss/.data; src/itemshop.cpp CheckBuyItemFunc2): a typed view.
    struct ShopFlagCounts
    {
        uint8_t gap000[0x8];
        uint32_t attachCount; // + 0x08: the attachment flag list's length
    };
    static_assert(sizeof(ShopFlagCounts) == 0xC);
    static_assert(offsetof(ShopFlagCounts, attachCount) == 0x8);
    // the lengths of the item, weapon and attachment flag lists
    constexpr uint32_t kShopFlagCounts = 0x2927B0;
    inline ShopFlagCounts &shopFlagCounts(uint8_t *ram) { return *Ptr<ShopFlagCounts>{ram, kShopFlagCounts}; }
    // </view ShopFlagCounts>

    // <view ShopFlagLists>
    // The shop's flag lists (@1582, 3 words at 0x2927C0 in .bss/.data; src/itemshop.cpp CheckBuyItemFunc2): a typed view.
    struct ShopFlagLists
    {
        uint8_t gap000[0x8];
        uint32_t attachFlags; // + 0x08: the attachment flag list's slot (replaced by shopAttachFlags on the stack copy)
    };
    static_assert(sizeof(ShopFlagLists) == 0xC);
    static_assert(offsetof(ShopFlagLists, attachFlags) == 0x8);
    // the item, weapon and attachment flag list slots
    constexpr uint32_t kShopFlagLists = 0x2927C0;
    inline ShopFlagLists &shopFlagLists(uint8_t *ram) { return *Ptr<ShopFlagLists>{ram, kShopFlagLists}; }
    // </view ShopFlagLists>

    // <view SqInfTbl>
    // The sequences' table (sq_inf_tbl, 0x1CE8640 in .bss: 400 16-byte entries read from the file by LoadSqInf, then the count; src/csound.cpp): a typed view.
    struct SqInfTbl
    {
        uint8_t gap000[0x1900];
        uint32_t count; // + 0x1900: the entries read (LoadSqInf counts them; LoadSoundFileFromPack's bound)
    };
    static_assert(sizeof(SqInfTbl) == 0x1904);
    static_assert(offsetof(SqInfTbl, count) == 0x1900);
    // SqInfTbl by its fields, each looked up on its own: an object across a native region's end (above).
    struct SqInfTblFields
    {
        uint32_t &count;
    };
    // the sequences' table (sq_inf_tbl)
    constexpr uint32_t kSqInfTbl = 0x1CE8640;
    inline SqInfTblFields sqInfTbl(uint8_t *ram)
    {
        const uint32_t o = kSqInfTbl;
        if (uint8_t *p = viewWhole(ram, o, 0x1904))
            return {*reinterpret_cast<uint32_t *>(p + 0x1900)};
        return {*Ptr<uint32_t>{ram, o + 0x1900}};
    }
    // </view SqInfTbl>

    // <view StartLogoFiles>
    // The floors' start logos' file names (@6752, seven string pointers, 0x1DC2900 in the dungeon overlay's .data; src/dunmain.cpp LoadStartLogo): a typed view.
    struct StartLogoFiles
    {
        uint8_t gap000[0x10];
        uint64_t files45; // + 0x10: logos 4's and 5's file names (two string pointers; given to NameExchg)
        uint32_t file6; // + 0x18: logo 6's file name (string pointer)
    };
    static_assert(sizeof(StartLogoFiles) == 0x20); // the object is 0x1C bytes: the rest is tail padding
    static_assert(offsetof(StartLogoFiles, files45) == 0x10);
    static_assert(offsetof(StartLogoFiles, file6) == 0x18);
    // the floors' start logos' file names
    constexpr uint32_t kStartLogoFiles = 0x1DC2900; // in the dungeon overlay
    inline StartLogoFiles &startLogoFiles(uint8_t *ram) { return *Ptr<StartLogoFiles>{ram, kStartLogoFiles}; }
    // </view StartLogoFiles>

    // <view StartLogoTextures>
    // The floors' start logos' texture names (@6760, seven string pointers, 0x1DC2920 in the dungeon overlay's .data; src/dunmain.cpp LoadStartLogo): a typed view.
    struct StartLogoTextures
    {
        uint8_t gap000[0x10];
        uint64_t textures45; // + 0x10: logos 4's and 5's texture names (two string pointers; given to CTextureManager::GetTexture)
        uint32_t texture6; // + 0x18: logo 6's texture name (string pointer)
    };
    static_assert(sizeof(StartLogoTextures) == 0x20); // the object is 0x1C bytes: the rest is tail padding
    static_assert(offsetof(StartLogoTextures, textures45) == 0x10);
    static_assert(offsetof(StartLogoTextures, texture6) == 0x18);
    // the floors' start logos' texture names
    constexpr uint32_t kStartLogoTextures = 0x1DC2920; // in the dungeon overlay
    inline StartLogoTextures &startLogoTextures(uint8_t *ram) { return *Ptr<StartLogoTextures>{ram, kStartLogoTextures}; }
    // </view StartLogoTextures>

    // <view StatusErrBits>
    // The status ailment icons' bits (@1238, five words, 0x26B070 in .data; src/btstatus.cpp BtStatusErrDraw): a typed view.
    struct StatusErrBits
    {
        uint8_t gap000[0x10];
        uint32_t bit4; // + 0x10: the fifth icon's bit in the active character's status word (dunStatus + 0x42C8)
    };
    static_assert(sizeof(StatusErrBits) == 0x14);
    static_assert(offsetof(StatusErrBits, bit4) == 0x10);
    // the status ailment icons' bits
    constexpr uint32_t kStatusErrBits = 0x26B070;
    inline StatusErrBits &statusErrBits(uint8_t *ram) { return *Ptr<StatusErrBits>{ram, kStatusErrBits}; }
    // </view StatusErrBits>

    // <view StockModeSpaces>
    // The stock's place counts by mode (@459, 3 ints at 0x296038 in .bss/.data; src/stockitem.cpp CStockItem::GetNowModeSpace): a typed view.
    struct StockModeSpaces
    {
        uint8_t gap000[0x8];
        uint32_t mode2Places; // + 0x08: mode 2's place count
    };
    static_assert(sizeof(StockModeSpaces) == 0xC);
    static_assert(offsetof(StockModeSpaces, mode2Places) == 0x8);
    // the number of places GetNowModeSpace searches for each mode
    constexpr uint32_t kStockModeSpaces = 0x296038;
    inline StockModeSpaces &stockModeSpaces(uint8_t *ram) { return *Ptr<StockModeSpaces>{ram, kStockModeSpaces}; }
    // </view StockModeSpaces>

    // <view SubWeaponCharaItems>
    // The sub weapon damage's per-character item ids (@612, 0x26B1D0 in .data; src/wepdamage.cpp): a typed view.
    struct SubWeaponCharaItems
    {
        uint8_t gap000[0x10];
        uint64_t noDamageItem45; // + 0x10: the fifth and sixth characters' item ids (two ints): a match with the active slot's item does nothing
    };
    static_assert(sizeof(SubWeaponCharaItems) == 0x18);
    static_assert(offsetof(SubWeaponCharaItems, noDamageItem45) == 0x10);
    // the six characters' item ids (ints, by the active character) that BattleSubWeaponDmg skips
    constexpr uint32_t kSubWeaponCharaItems = 0x26B1D0;
    inline SubWeaponCharaItems &subWeaponCharaItems(uint8_t *ram) { return *Ptr<SubWeaponCharaItems>{ram, kSubWeaponCharaItems}; }
    // </view SubWeaponCharaItems>

    // <view SvConfigSys>
    // The system config file (sys_config, SV_CONFIG_SYS, 64 bytes at 0x1DA0880 in .bss/.data; src/saveusers.cpp LoadSysConfig, SaveToMc): a typed view.
    struct SvConfigSys
    {
        uint8_t gap000[0x11];
        uint8_t lastSave0; // + 0x11: the save number last written by SaveToMc (1 in a new config), in the first 18-byte block
        uint8_t gap012[0x11];
        uint8_t lastSave1; // + 0x23: the same save number, in the second 18-byte block
        uint8_t gap024[0x11];
        uint8_t lastSave2; // + 0x35: the same save number, in the third 18-byte block
        uint8_t gap036[0xA];
    };
    static_assert(sizeof(SvConfigSys) == 0x40);
    static_assert(offsetof(SvConfigSys, lastSave0) == 0x11);
    static_assert(offsetof(SvConfigSys, lastSave1) == 0x23);
    static_assert(offsetof(SvConfigSys, lastSave2) == 0x35);
    // the memory card's system config (SV_CONFIG_SYS)
    constexpr uint32_t kSysConfig = 0x1DA0880;
    inline SvConfigSys &sysConfig(uint8_t *ram) { return *Ptr<SvConfigSys>{ram, kSysConfig}; }
    // </view SvConfigSys>

    // <view SystemEffect>
    // The town editor's system effect sprites (SystemEffect, eight C3DSprite of 0x40 bytes, 0x1D35750 in .bss; src/editmain.cpp LoadTexture, EditLoop): a typed view.
    struct SystemEffect
    {
        uint8_t gap000[0x18];
        uint32_t texture; // + 0x18: the first sprite's texture ("s_ef01" from LoadTexture)
        uint8_t gap01C[0x18];
        uint32_t alphaBlend; // + 0x34: the first sprite's blend switch (1 from LoadTexture; C3DSprite::Draw calls MGSetGsALPHA while it is positive)
        uint32_t zMask; // + 0x38: the first sprite's z switch (1 from LoadTexture; C3DSprite::Draw calls MGSetGsZBUF with the mask bit while nonzero)
        uint8_t gap03C[0x1C4];
    };
    static_assert(sizeof(SystemEffect) == 0x200);
    static_assert(offsetof(SystemEffect, texture) == 0x18);
    static_assert(offsetof(SystemEffect, alphaBlend) == 0x34);
    static_assert(offsetof(SystemEffect, zMask) == 0x38);
    // the town editor's eight 3D sprites (C3DSprite, 0x40 bytes each)
    constexpr uint32_t kSystemEffect = 0x1D35750;
    inline SystemEffect &systemEffect(uint8_t *ram) { return *Ptr<SystemEffect>{ram, kSystemEffect}; }
    // </view SystemEffect>

    // <view SystemMesBuffer>
    // The system messages' buffer (SystemMesBuffer, a CDataAlloc<1, 6000>: 6000 16-byte blocks then its count, 0x1CBCA00 in .bss; src/sysmes.cpp LoadSystemMessage): a typed view.
    struct SystemMesBuffer
    {
        uint8_t gap000[0x17700];
        uint32_t used; // + 0x17700: the 16-byte blocks handed out (cleared by LoadSystemMessage)
        uint8_t gap17704[0xC];
    };
    static_assert(sizeof(SystemMesBuffer) == 0x17710);
    static_assert(offsetof(SystemMesBuffer, used) == 0x17700);
    // SystemMesBuffer by its fields, each looked up on its own: an object across a native region's end (above).
    struct SystemMesBufferFields
    {
        uint32_t &used;
    };
    // the system messages' buffer (CDataAlloc<1, 6000>)
    constexpr uint32_t kSystemMesBuffer = 0x1CBCA00;
    inline SystemMesBufferFields systemMesBuffer(uint8_t *ram)
    {
        const uint32_t o = kSystemMesBuffer;
        if (uint8_t *p = viewWhole(ram, o, 0x17710))
            return {*reinterpret_cast<uint32_t *>(p + 0x17700)};
        return {*Ptr<uint32_t>{ram, o + 0x17700}};
    }
    // </view SystemMesBuffer>

    // <view TempTextureList>
    // SetTempTexture's texture list template (@665, 24 bytes, 0x1DC2730 in the dungeon overlay's .data; src/dunmain.cpp): a typed view.
    struct TempTextureList
    {
        uint8_t gap000[0x10];
        uint64_t dword10; // + 0x10: used by SetTempTexture (copied to the stack with the list given to LoadTextureBlockEX)
    };
    static_assert(sizeof(TempTextureList) == 0x18);
    static_assert(offsetof(TempTextureList, dword10) == 0x10);
    // SetTempTexture's texture list template
    constexpr uint32_t kTempTextureList = 0x1DC2730; // in the dungeon overlay
    inline TempTextureList &tempTextureList(uint8_t *ram) { return *Ptr<TempTextureList>{ram, kTempTextureList}; }
    // </view TempTextureList>

    // <view TextureManager>
    // The texture manager (TexManager, a CTextureManager, 0x1C75870 in .bss; src/editmain.cpp LoadTexture, src/texmanager.cpp): a typed view.
    struct TextureManager
    {
        uint8_t gap000[0x4E38];
        uint32_t bufBase; // + 0x4E38: the pixel buffer's start (SetBuffer, aligned to 128)
        uint32_t bufUsed; // + 0x4E3C: the pixel buffer's used 16-byte blocks (cleared by SetBuffer)
        uint32_t bufSize; // + 0x4E40: the pixel buffer's size (SetBuffer; the town editor's LoadTexture sets it to the used count)
        uint8_t gap4E44[0x4];
    };
    static_assert(sizeof(TextureManager) == 0x4E48);
    static_assert(offsetof(TextureManager, bufBase) == 0x4E38);
    static_assert(offsetof(TextureManager, bufUsed) == 0x4E3C);
    static_assert(offsetof(TextureManager, bufSize) == 0x4E40);
    // TextureManager by its fields, each looked up on its own: an object across a native region's end (above).
    struct TextureManagerFields
    {
        uint32_t &bufBase;
        uint32_t &bufUsed;
        uint32_t &bufSize;
    };
    // the texture manager (CTextureManager)
    constexpr uint32_t kTexManager = 0x1C75870;
    inline TextureManagerFields texManager(uint8_t *ram)
    {
        const uint32_t o = kTexManager;
        if (uint8_t *p = viewWhole(ram, o, 0x4E48))
            return {*reinterpret_cast<uint32_t *>(p + 0x4E38), *reinterpret_cast<uint32_t *>(p + 0x4E3C), *reinterpret_cast<uint32_t *>(p + 0x4E40)};
        return {*Ptr<uint32_t>{ram, o + 0x4E38}, *Ptr<uint32_t>{ram, o + 0x4E3C}, *Ptr<uint32_t>{ram, o + 0x4E40}};
    }
    // </view TextureManager>

    // <view ThrowReleaseFrame>
    // The throw's frame by character (@5574, 6 floats at 0x1DC2860 in the dungeon overlay's .bss/.data; src/dunbattle.cpp BattleActionThlow): a typed view.
    struct ThrowReleaseFrame
    {
        uint8_t gap000[0x10];
        uint64_t chara4And5; // + 0x10: characters 4 and 5's frames (float bits)
    };
    static_assert(sizeof(ThrowReleaseFrame) == 0x18);
    static_assert(offsetof(ThrowReleaseFrame, chara4And5) == 0x10);
    // the motion frame (float bits) BattleActionThlow compares with, per character
    constexpr uint32_t kThrowReleaseFrame = 0x1DC2860; // in the dungeon overlay
    inline ThrowReleaseFrame &throwReleaseFrame(uint8_t *ram) { return *Ptr<ThrowReleaseFrame>{ram, kThrowReleaseFrame}; }
    // </view ThrowReleaseFrame>

    // <view TitleSpriteFaders>
    // The title sprites' fader numbers (@929, 0x1DDBD58 in the title overlay's .data; src/title.cpp): a typed view.
    struct TitleSpriteFaders
    {
        uint8_t gap000[0x8];
        uint16_t faderNo8To9; // + 0x08: the entries 8..9 (two bytes) of the fader numbers
        uint8_t faderNo10; // + 0x0A: the entry 10 of the fader numbers
    };
    static_assert(sizeof(TitleSpriteFaders) == 0xC); // the object is 0xB bytes: the rest is tail padding
    static_assert(offsetof(TitleSpriteFaders, faderNo8To9) == 0x8);
    static_assert(offsetof(TitleSpriteFaders, faderNo10) == 0xA);
    // CSprite::Draw's fader numbers (11 bytes; entries 1..11 given to CScFader::Get)
    constexpr uint32_t kTitleSpriteFaders = 0x1DDBD58; // in the title overlay
    inline TitleSpriteFaders &titleSpriteFaders(uint8_t *ram) { return *Ptr<TitleSpriteFaders>{ram, kTitleSpriteFaders}; }
    // </view TitleSpriteFaders>

    // <view TopId>
    // The thread library's top thread id (topId, 0x2509E8 in .bss/.data; src/syslib.cpp iSuspendThread): a typed view.
    struct TopId
    {
        uint32_t threadId; // + 0x00: the top thread's id (0 when none: suspending the current thread then fails)
    };
    static_assert(sizeof(TopId) == 0x4);
    static_assert(offsetof(TopId, threadId) == 0x0);
    // TopId by its fields, each looked up on its own: an object across a native region's end (above).
    struct TopIdFields
    {
        uint32_t &threadId;
    };
    // the kernel library's top thread id
    constexpr uint32_t kTopId = 0x2509E8;
    inline TopIdFields topId(uint8_t *ram)
    {
        const uint32_t o = kTopId;
        if (uint8_t *p = viewWhole(ram, o, 0x4))
            return {*reinterpret_cast<uint32_t *>(p + 0x0)};
        return {*Ptr<uint32_t>{ram, o + 0x0}};
    }
    // </view TopId>

    // <view TransData>
    // ezTransToIOP's DMA transfer record (transData, 0x1CECEF0 in .bss; src/motion.cpp): a typed view.
    struct TransData
    {
        uint32_t data; // + 0x00: the EE source (ezTransToIOP's second argument)
        uint32_t addr; // + 0x04: the IOP destination (ezTransToIOP's first argument)
        uint32_t size; // + 0x08: the byte count (its third argument)
        uint32_t mode; // + 0x0C: the transfer mode (0)
    };
    static_assert(sizeof(TransData) == 0x10);
    static_assert(offsetof(TransData, data) == 0x0);
    static_assert(offsetof(TransData, addr) == 0x4);
    static_assert(offsetof(TransData, size) == 0x8);
    static_assert(offsetof(TransData, mode) == 0xC);
    // TransData by its fields, each looked up on its own: an object across a native region's end (above).
    struct TransDataFields
    {
        uint32_t &data;
        uint32_t &addr;
        uint32_t &size;
        uint32_t &mode;
    };
    // ezTransToIOP's DMA transfer to the IOP
    constexpr uint32_t kEzTransData = 0x1CECEF0;
    inline TransDataFields ezTransData(uint8_t *ram)
    {
        const uint32_t o = kEzTransData;
        if (uint8_t *p = viewWhole(ram, o, 0x10))
            return {*reinterpret_cast<uint32_t *>(p + 0x0), *reinterpret_cast<uint32_t *>(p + 0x4), *reinterpret_cast<uint32_t *>(p + 0x8), *reinterpret_cast<uint32_t *>(p + 0xC)};
        return {*Ptr<uint32_t>{ram, o + 0x0}, *Ptr<uint32_t>{ram, o + 0x4}, *Ptr<uint32_t>{ram, o + 0x8}, *Ptr<uint32_t>{ram, o + 0xC}};
    }
    // </view TransData>

    // <view UngagaKeyTable>
    // Ungaga's key data entries (@836, 3 ints at 0x2965F0 in .bss/.data; src/charakeys.cpp UngagaKey_Play): a typed view.
    struct UngagaKeyTable
    {
        uint8_t gap000[0x8];
        uint32_t key2; // + 0x08: the third entry's index into charaMain's key data (16 bytes each)
    };
    static_assert(sizeof(UngagaKeyTable) == 0xC);
    static_assert(offsetof(UngagaKeyTable, key2) == 0x8);
    // the key data entries UngagaKey_Play goes through
    constexpr uint32_t kUngagaKeyTable = 0x2965F0;
    inline UngagaKeyTable &ungagaKeyTable(uint8_t *ram) { return *Ptr<UngagaKeyTable>{ram, kUngagaKeyTable}; }
    // </view UngagaKeyTable>

    // <view UseItemList>
    // The town's usable items list (use_item_list, 0x1D19A00 in .bss: 32 item numbers, -1 ending; EdSetUseItem fills it, InitEventItemSelect shows it; src/edmenu.cpp): a typed view.
    struct UseItemList
    {
        uint32_t item0; // + 0x00: the first item's number (100 from EdUseItemInit)
        uint32_t item1; // + 0x04: the second item's number (-1, the end, from EdUseItemInit)
        uint8_t gap008[0x78];
    };
    static_assert(sizeof(UseItemList) == 0x80);
    static_assert(offsetof(UseItemList, item0) == 0x0);
    static_assert(offsetof(UseItemList, item1) == 0x4);
    // the town's usable items list (use_item_list)
    constexpr uint32_t kUseItemList = 0x1D19A00;
    inline UseItemList &useItemList(uint8_t *ram) { return *Ptr<UseItemList>{ram, kUseItemList}; }
    // </view UseItemList>

    // <view WeaponMenuMesOffsets>
    // The weapon menu's message offsets by language (@4149, 7 pairs of signed bytes at 0x293460 in .bss/.data; src/weaponmenu.cpp WeaponMenuDraw): a typed view.
    struct WeaponMenuMesOffsets
    {
        uint8_t gap000[0x8];
        uint32_t lang4And5; // + 0x08: languages 4 and 5's offsets (x added to 0x190, y to 0xBE)
        uint16_t lang6; // + 0x0C: language 6's offsets (x added to 0x190, y to 0xBE)
    };
    static_assert(sizeof(WeaponMenuMesOffsets) == 0x10); // the object is 0xE bytes: the rest is tail padding
    static_assert(offsetof(WeaponMenuMesOffsets, lang4And5) == 0x8);
    static_assert(offsetof(WeaponMenuMesOffsets, lang6) == 0xC);
    // the x and y offsets (signed bytes) of commonMenuMes1 per menuLanguage
    constexpr uint32_t kWeaponMenuMesOffsets = 0x293460;
    inline WeaponMenuMesOffsets &weaponMenuMesOffsets(uint8_t *ram) { return *Ptr<WeaponMenuMesOffsets>{ram, kWeaponMenuMesOffsets}; }
    // </view WeaponMenuMesOffsets>

    // <view WeaponMenuScreenMes>
    // The weapon menu's message by screen (@2612, 12 int16 at 0x2932C0 in .bss/.data; src/weaponmenu.cpp WeaponMenuSelect): a typed view.
    struct WeaponMenuScreenMes
    {
        uint8_t gap000[0x10];
        uint64_t screens8To11; // + 0x10: screens 8..11's message ids (int16 each)
    };
    static_assert(sizeof(WeaponMenuScreenMes) == 0x18);
    static_assert(offsetof(WeaponMenuScreenMes, screens8To11) == 0x10);
    // the message id (int16) of each weapon menu screen
    constexpr uint32_t kWeaponMenuScreenMes = 0x2932C0;
    inline WeaponMenuScreenMes &weaponMenuScreenMes(uint8_t *ram) { return *Ptr<WeaponMenuScreenMes>{ram, kWeaponMenuScreenMes}; }
    // </view WeaponMenuScreenMes>

    // <view WeaponMenuSelectTable>
    // A five-int16 table of the weapon menu's select (@2616, 0x2932D8 in .bss/.data; src/weaponmenu.cpp WeaponMenuSelect): a typed view.
    struct WeaponMenuSelectTable
    {
        uint8_t gap000[0x8];
        uint16_t half08; // + 0x08: used by WeaponMenuSelect: copied to the stack with the rest of the table and not read there
    };
    static_assert(sizeof(WeaponMenuSelectTable) == 0xA);
    static_assert(offsetof(WeaponMenuSelectTable, half08) == 0x8);
    // a five-int16 table copied to WeaponMenuSelect's stack
    constexpr uint32_t kWeaponMenuSelectTable = 0x2932D8;
    inline WeaponMenuSelectTable &weaponMenuSelectTable(uint8_t *ram) { return *Ptr<WeaponMenuSelectTable>{ram, kWeaponMenuSelectTable}; }
    // </view WeaponMenuSelectTable>

    // <view WeaponMenuStepMes>
    // The weapon menu's message by step (@2679, 10 int16 at 0x2932F0 in .bss/.data; src/weaponmenu.cpp WeaponMenuSelect): a typed view.
    struct WeaponMenuStepMes
    {
        uint8_t gap000[0x10];
        uint32_t steps8And9; // + 0x10: steps 8 and 9's message ids (int16 each)
    };
    static_assert(sizeof(WeaponMenuStepMes) == 0x14);
    static_assert(offsetof(WeaponMenuStepMes, steps8And9) == 0x10);
    // the message id (int16) of each wepMenu.stepMessage
    constexpr uint32_t kWeaponMenuStepMes = 0x2932F0;
    inline WeaponMenuStepMes &weaponMenuStepMes(uint8_t *ram) { return *Ptr<WeaponMenuStepMes>{ram, kWeaponMenuStepMes}; }
    // </view WeaponMenuStepMes>

    // <view WeaponNameFirst>
    // makeWeaponName's six characters' first weapon numbers, taken from the weapon's to number its file (@894, 0x26B210 in .data, copied to its stack: 0x101, 0x12B, 0x13A, 0x14B, 0x15B, 0x16B; src/dngstatus.cpp): a typed view.
    struct WeaponNameFirst
    {
        uint8_t gap000[0x10];
        uint64_t chara45; // + 0x10: characters 4 and 5's (0x15B, 0x16B; two words in one doubleword)
    };
    static_assert(sizeof(WeaponNameFirst) == 0x18);
    static_assert(offsetof(WeaponNameFirst, chara45) == 0x10);
    // makeWeaponName's six characters' first weapon numbers (@894)
    constexpr uint32_t kWeaponNameFirst = 0x26B210;
    inline WeaponNameFirst &weaponNameFirst(uint8_t *ram) { return *Ptr<WeaponNameFirst>{ram, kWeaponNameFirst}; }
    // </view WeaponNameFirst>

    // <view WeaponNamePrefix>
    // makeWeaponName's six characters' weapon file name prefixes (@893, 0x26B1F0 in .data, copied to its stack: pointers to "c01w", "c04w", "c06w", "c05w", "c10w", "c18w"; src/dngstatus.cpp): a typed view.
    struct WeaponNamePrefix
    {
        uint8_t gap000[0x10];
        uint64_t chara45; // + 0x10: characters 4 and 5's: pointers to "c10w" and "c18w" (two words in one doubleword)
    };
    static_assert(sizeof(WeaponNamePrefix) == 0x18);
    static_assert(offsetof(WeaponNamePrefix, chara45) == 0x10);
    // makeWeaponName's six characters' weapon name prefixes (@893)
    constexpr uint32_t kWeaponNamePrefix = 0x26B1F0;
    inline WeaponNamePrefix &weaponNamePrefix(uint8_t *ram) { return *Ptr<WeaponNamePrefix>{ram, kWeaponNamePrefix}; }
    // </view WeaponNamePrefix>

    // <view WeaponOptionGoodBad>
    // The weapon options' good or bad table (@1463, 14 int16 at 0x293C60 in .bss/.data; src/weaponmenu.cpp IsWeaponOptionGoodOrBad): a typed view.
    struct WeaponOptionGoodBad
    {
        uint8_t gap000[0x10];
        uint64_t options8To11; // + 0x10: options 8..11's values (int16 each)
        uint32_t options12To13; // + 0x18: options 12 and 13's values (int16 each)
    };
    static_assert(sizeof(WeaponOptionGoodBad) == 0x20); // the object is 0x1C bytes: the rest is tail padding
    static_assert(offsetof(WeaponOptionGoodBad, options8To11) == 0x10);
    static_assert(offsetof(WeaponOptionGoodBad, options12To13) == 0x18);
    // the int16 IsWeaponOptionGoodOrBad returns for each option
    constexpr uint32_t kWeaponOptionGoodBad = 0x293C60;
    inline WeaponOptionGoodBad &weaponOptionGoodBad(uint8_t *ram) { return *Ptr<WeaponOptionGoodBad>{ram, kWeaponOptionGoodBad}; }
    // </view WeaponOptionGoodBad>

    // <view WeaponPathPrefix>
    // BtGetWeaponNamePath2's six characters' weapon file name prefixes, one copied into 0x1D566C0 and 0x1D56700 (@940, 0x26B230 in .data, copied to its stack: pointers to "c01w" .. "c18w"; src/dngstatus.cpp): a typed view.
    struct WeaponPathPrefix
    {
        uint8_t gap000[0x10];
        uint64_t chara45; // + 0x10: characters 4 and 5's: pointers to "c10w" and "c18w" (two words in one doubleword)
    };
    static_assert(sizeof(WeaponPathPrefix) == 0x18);
    static_assert(offsetof(WeaponPathPrefix, chara45) == 0x10);
    // BtGetWeaponNamePath2's six characters' weapon name prefixes (@940)
    constexpr uint32_t kWeaponPathPrefix = 0x26B230;
    inline WeaponPathPrefix &weaponPathPrefix(uint8_t *ram) { return *Ptr<WeaponPathPrefix>{ram, kWeaponPathPrefix}; }
    // </view WeaponPathPrefix>

    // <view WeaponTexPos>
    // DngActiveWeaponTextureCopy's three weapons' (x, y) places in the reserved texture, given to setItemToReserved (@1731, 0x2942E0 in .data, copied to its stack: (0, 0), (0, 32), (32, 32); src/itemmenu.cpp): a typed view.
    struct WeaponTexPos
    {
        uint8_t gap000[0x8];
        uint32_t slot2Pos; // + 0x08: the third weapon's (x, y): 32, 32 (two halves)
    };
    static_assert(sizeof(WeaponTexPos) == 0xC);
    static_assert(offsetof(WeaponTexPos, slot2Pos) == 0x8);
    // the three weapons' places in the reserved texture (@1731)
    constexpr uint32_t kWeaponTexPos = 0x2942E0;
    inline WeaponTexPos &weaponTexPos(uint8_t *ram) { return *Ptr<WeaponTexPos>{ram, kWeaponTexPos}; }
    // </view WeaponTexPos>

    // <view WeaponVolumeNumberRect>
    // The weapon status's digits rect (WeaponVolumeNumberRect, 0x293070 in .bss/.data; src/weaponmenu.cpp DrawWeaponStatusTag, WepStatusVolumeDraw): a typed view.
    struct WeaponVolumeNumberRect
    {
        uint32_t texU; // + 0x00: the digits' texture u; a mark 0x78 to its right is drawn too
        uint32_t texV; // + 0x04: the digits' texture v
        uint32_t digitW; // + 0x08: a digit's width; DrawWeaponStatusTag moves the pen by twice it per extra digit
        uint8_t gap00C[0x4];
    };
    static_assert(sizeof(WeaponVolumeNumberRect) == 0x10);
    static_assert(offsetof(WeaponVolumeNumberRect, texU) == 0x0);
    static_assert(offsetof(WeaponVolumeNumberRect, texV) == 0x4);
    static_assert(offsetof(WeaponVolumeNumberRect, digitW) == 0x8);
    // the weapon status numbers' digits rect in the status texture
    constexpr uint32_t kWeaponVolumeNumberRect = 0x293070;
    inline WeaponVolumeNumberRect &weaponVolumeNumberRect(uint8_t *ram) { return *Ptr<WeaponVolumeNumberRect>{ram, kWeaponVolumeNumberRect}; }
    // </view WeaponVolumeNumberRect>

    // <view WepElemAttachUp>
    // The weapon's element attachment bonuses (@2003, 5 ints at 0x293110 in .bss/.data; src/weaponmenu.cpp DrawWeaponElemTag): a typed view.
    struct WepElemAttachUp
    {
        uint8_t gap000[0x10];
        uint32_t elem4; // + 0x10: element 4's bonus (filled by GetWeaponAttachStatusUp on the stack copy)
    };
    static_assert(sizeof(WepElemAttachUp) == 0x14);
    static_assert(offsetof(WepElemAttachUp, elem4) == 0x10);
    // the five elements' attachment bonuses
    constexpr uint32_t kWepElemAttachUp = 0x293110;
    inline WepElemAttachUp &wepElemAttachUp(uint8_t *ram) { return *Ptr<WepElemAttachUp>{ram, kWepElemAttachUp}; }
    // </view WepElemAttachUp>

    // <view WepElemBarValues>
    // The weapon element bar's values (@2020, 3 ints at 0x293148 in .bss/.data; src/weaponmenu.cpp DrawWeaponElemTag): a typed view.
    struct WepElemBarValues
    {
        uint8_t gap000[0x8];
        uint32_t base; // + 0x08: the bar's third value (the weapon's element, at most 99; filled on the stack copy)
    };
    static_assert(sizeof(WepElemBarValues) == 0xC);
    static_assert(offsetof(WepElemBarValues, base) == 0x8);
    // the max, value and base handed to WepStatusVolumeDraw
    constexpr uint32_t kWepElemBarValues = 0x293148;
    inline WepElemBarValues &wepElemBarValues(uint8_t *ram) { return *Ptr<WepElemBarValues>{ram, kWepElemBarValues}; }
    // </view WepElemBarValues>

    // <view WepElemCompare>
    // The weapon's element values compared with (@2004, 5 ints at 0x293130 in .bss/.data; src/weaponmenu.cpp DrawWeaponElemTag): a typed view.
    struct WepElemCompare
    {
        uint8_t gap000[0x10];
        uint32_t elem4; // + 0x10: element 4's value (filled from the record's int16s at +0x12 on the stack copy)
    };
    static_assert(sizeof(WepElemCompare) == 0x14);
    static_assert(offsetof(WepElemCompare, elem4) == 0x10);
    // the five elements' values the bars are compared with
    constexpr uint32_t kWepElemCompare = 0x293130;
    inline WepElemCompare &wepElemCompare(uint8_t *ram) { return *Ptr<WepElemCompare>{ram, kWepElemCompare}; }
    // </view WepElemCompare>

    // <view WepHoleColors>
    // The weapon holes' colours (@6473, 3 RGB triples at 0x293948 in .bss/.data; src/weaponmenu.cpp DrawWepHole): a typed view.
    struct WepHoleColors
    {
        uint8_t gap000[0x8];
        uint8_t color2B; // + 0x08: the third colour's blue (one of a kind-2 hole's two colours)
    };
    static_assert(sizeof(WepHoleColors) == 0x9);
    static_assert(offsetof(WepHoleColors, color2B) == 0x8);
    // the three RGB colours a hole is drawn with
    constexpr uint32_t kWepHoleColors = 0x293948;
    inline WepHoleColors &wepHoleColors(uint8_t *ram) { return *Ptr<WepHoleColors>{ram, kWepHoleColors}; }
    // </view WepHoleColors>

    // <view WepStatusBarValues>
    // The weapon status bar's values (@1946, 3 ints at 0x2930F0 in .bss/.data; src/weaponmenu.cpp DrawWeaponStatusTag): a typed view.
    struct WepStatusBarValues
    {
        uint8_t gap000[0x8];
        uint32_t base; // + 0x08: the bar's third value (the stat before the bonus, at most the max; filled on the stack copy)
    };
    static_assert(sizeof(WepStatusBarValues) == 0xC);
    static_assert(offsetof(WepStatusBarValues, base) == 0x8);
    // the max, value and base handed to WepStatusVolumeDraw
    constexpr uint32_t kWepStatusBarValues = 0x2930F0;
    inline WepStatusBarValues &wepStatusBarValues(uint8_t *ram) { return *Ptr<WepStatusBarValues>{ram, kWepStatusBarValues}; }
    // </view WepStatusBarValues>

    // <view WepVsMonsterBarValues>
    // The weapon's anti-monster bar values (@2057, 3 ints at 0x293170 in .bss/.data; src/weaponmenu.cpp DrawWeaponVsMonster): a typed view.
    struct WepVsMonsterBarValues
    {
        uint8_t gap000[0x8];
        uint32_t base; // + 0x08: the bar's third value (the weapon's anti-monster stat, at most 99; filled on the stack copy)
    };
    static_assert(sizeof(WepVsMonsterBarValues) == 0xC);
    static_assert(offsetof(WepVsMonsterBarValues, base) == 0x8);
    // the max, value and base handed to WepStatusVolumeDraw
    constexpr uint32_t kWepVsMonsterBarValues = 0x293170;
    inline WepVsMonsterBarValues &wepVsMonsterBarValues(uint8_t *ram) { return *Ptr<WepVsMonsterBarValues>{ram, kWepVsMonsterBarValues}; }
    // </view WepVsMonsterBarValues>

    // <view WorldMapPacks>
    // StartLoadWorldMap's six pack file names, one appended to the path (@6227, 0x2937C0 in .data, copied to its stack: "matatagi.pac", "queen.pac", "musuka.pac", "moon.pac", "dark.pac", "lastdng.pac"; src/mapmove.cpp): a typed view.
    struct WorldMapPacks
    {
        uint8_t gap000[0x10];
        uint64_t pack45; // + 0x10: entries 4 and 5: pointers to "dark.pac" and "lastdng.pac" (two words in one doubleword)
    };
    static_assert(sizeof(WorldMapPacks) == 0x18);
    static_assert(offsetof(WorldMapPacks, pack45) == 0x10);
    // StartLoadWorldMap's six pack names (@6227)
    constexpr uint32_t kWorldMapPacks = 0x2937C0;
    inline WorldMapPacks &worldMapPacks(uint8_t *ram) { return *Ptr<WorldMapPacks>{ram, kWorldMapPacks}; }
    // </view WorldMapPacks>

    // <view NameEnterDrawInit>
    // The name entry's draw table initializer (@665, 14 bytes at 0x295AC8 in .data: four halves, a float, a half; NameEnterDraw copies it to its stack): a typed view.
    struct NameEnterDrawInit
    {
        uint8_t gap000[0x8];
        uint32_t scale; // + 0x08: the float the draw copies (float bits)
        uint16_t last; // + 0x0C: the table's last half
    };
    static_assert(sizeof(NameEnterDrawInit) == 0x10); // the object is 0xE bytes: the rest is tail padding
    static_assert(offsetof(NameEnterDrawInit, scale) == 0x8);
    static_assert(offsetof(NameEnterDrawInit, last) == 0xC);
    // NameEnterDraw's table (@665)
    constexpr uint32_t kNameEnterDrawInit = 0x295AC8;
    inline NameEnterDrawInit &nameEnterDrawInit(uint8_t *ram) { return *Ptr<NameEnterDrawInit>{ram, kNameEnterDrawInit}; }
    // </view NameEnterDrawInit>

    // <view NameEnterDrawInit2>
    // The name entry's key table initializer (@691, 22 bytes at 0x295AE0 in .data: 16 bytes, a float, a half; NameEnterDraw copies it to its stack): a typed view.
    struct NameEnterDrawInit2
    {
        uint8_t gap000[0x10];
        uint32_t scale; // + 0x10: the float the draw copies (float bits)
        uint16_t last; // + 0x14: the table's last half
    };
    static_assert(sizeof(NameEnterDrawInit2) == 0x18); // the object is 0x16 bytes: the rest is tail padding
    static_assert(offsetof(NameEnterDrawInit2, scale) == 0x10);
    static_assert(offsetof(NameEnterDrawInit2, last) == 0x14);
    // NameEnterDraw's second table (@691)
    constexpr uint32_t kNameEnterDrawInit2 = 0x295AE0;
    inline NameEnterDrawInit2 &nameEnterDrawInit2(uint8_t *ram) { return *Ptr<NameEnterDrawInit2>{ram, kNameEnterDrawInit2}; }
    // </view NameEnterDrawInit2>

    // <view NameEnterSelInit>
    // The name entry's selection table initializer (@998, 28 bytes at 0x295B30 in .data: 16 bytes, two words, a float; NameEnterKey copies it to its stack): a typed view.
    struct NameEnterSelInit
    {
        uint8_t gap000[0x10];
        uint64_t pair; // + 0x10: two words copied together
        uint32_t scale; // + 0x18: the float the key routine copies (float bits)
    };
    static_assert(sizeof(NameEnterSelInit) == 0x20); // the object is 0x1C bytes: the rest is tail padding
    static_assert(offsetof(NameEnterSelInit, pair) == 0x10);
    static_assert(offsetof(NameEnterSelInit, scale) == 0x18);
    // NameEnterKey's table (@998)
    constexpr uint32_t kNameEnterSelInit = 0x295B30;
    inline NameEnterSelInit &nameEnterSelInit(uint8_t *ram) { return *Ptr<NameEnterSelInit>{ram, kNameEnterSelInit}; }
    // </view NameEnterSelInit>

    // <view DataAllocCount>
    // The data allocators' count (a .bss word at 0x1C74980 no symbol names; BufferAllClear clears it and steps the allocators at 0x2AB080 by it): a typed view.
    struct DataAllocCount
    {
        uint32_t count; // + 0x00: the allocators set up so far (BufferAllClear's index)
    };
    static_assert(sizeof(DataAllocCount) == 0x4);
    static_assert(offsetof(DataAllocCount, count) == 0x0);
    // DataAllocCount by its fields, each looked up on its own: an object across a native region's end (above).
    struct DataAllocCountFields
    {
        uint32_t &count;
    };
    // BufferAllClear's allocator count
    constexpr uint32_t kDataAllocCount = 0x1C74980;
    inline DataAllocCountFields dataAllocCount(uint8_t *ram)
    {
        const uint32_t o = kDataAllocCount;
        if (uint8_t *p = viewWhole(ram, o, 0x4))
            return {*reinterpret_cast<uint32_t *>(p + 0x0)};
        return {*Ptr<uint32_t>{ram, o + 0x0}};
    }
    // </view DataAllocCount>

    // <view OverlayLoad>
    // The overlays' load address (a word at 0x2A17B4 no symbol names; LoadOverlay passes it to mwLoadOverlay): a typed view.
    struct OverlayLoad
    {
        uint32_t address; // + 0x00: where LoadOverlay loads an overlay (mwLoadOverlay's argument)
    };
    static_assert(sizeof(OverlayLoad) == 0x4);
    static_assert(offsetof(OverlayLoad, address) == 0x0);
    // OverlayLoad by its fields, each looked up on its own: an object across a native region's end (above).
    struct OverlayLoadFields
    {
        uint32_t &address;
    };
    // LoadOverlay's load address
    constexpr uint32_t kOverlayLoadAddress = 0x2A17B4;
    inline OverlayLoadFields overlayLoadAddress(uint8_t *ram)
    {
        const uint32_t o = kOverlayLoadAddress;
        if (uint8_t *p = viewWhole(ram, o, 0x4))
            return {*reinterpret_cast<uint32_t *>(p + 0x0)};
        return {*Ptr<uint32_t>{ram, o + 0x0}};
    }
    // </view OverlayLoad>

    // <view MenuGrobalMapNoTbl>
    // The world map's places' map numbers (MenuGrobalMapNoTbl, 16 halves at 0x2935A0 in .data; src/mapmove.cpp InitMenuMove, which passes the table on too): a typed view.
    struct MenuGrobalMapNoTbl
    {
        uint8_t gap000[0x1A];
        uint16_t mapNo13; // + 0x1A: place 13's map number (InitMenuMove asks VisitMap whether it was visited once the game is cleared)
        uint8_t gap01C[0x2];
        uint16_t shaftMapNo; // + 0x1E: the demon shaft's map number (place 15: opened once the game is cleared and the place before it visited)
    };
    static_assert(sizeof(MenuGrobalMapNoTbl) == 0x20);
    static_assert(offsetof(MenuGrobalMapNoTbl, mapNo13) == 0x1A);
    static_assert(offsetof(MenuGrobalMapNoTbl, shaftMapNo) == 0x1E);
    // the world map's places' map numbers
    constexpr uint32_t kMenuGrobalMapNoTbl = 0x2935A0;
    inline MenuGrobalMapNoTbl &menuGrobalMapNoTbl(uint8_t *ram) { return *Ptr<MenuGrobalMapNoTbl>{ram, kMenuGrobalMapNoTbl}; }
    // </view MenuGrobalMapNoTbl>

    // <view LoadImageTags>
    // libgraph's load-image GIF tag templates (two 16-byte tags at 0x298C88 in .data, no symbol naming them; sceGifPkRefLoadImage and sceVif1PkRefLoadImage copy them into the packet they build: a GS image transfer's header, the original's own): a typed view.
    struct LoadImageTags
    {
        uint64_t gifTagLo; // + 0x00: the GIF path's tag, low dword (sceGifPkRefLoadImage)
        uint64_t gifTagHi; // + 0x08: its high dword
        uint64_t vifTagLo; // + 0x10: the VIF1 path's tag, low dword (sceVif1PkRefLoadImage)
        uint64_t vifTagHi; // + 0x18: its high dword
    };
    static_assert(sizeof(LoadImageTags) == 0x20);
    static_assert(offsetof(LoadImageTags, gifTagLo) == 0x0);
    static_assert(offsetof(LoadImageTags, gifTagHi) == 0x8);
    static_assert(offsetof(LoadImageTags, vifTagLo) == 0x10);
    static_assert(offsetof(LoadImageTags, vifTagHi) == 0x18);
    // libgraph's load-image tag templates
    constexpr uint32_t kLoadImageTags = 0x298C88;
    inline LoadImageTags &loadImageTags(uint8_t *ram) { return *Ptr<LoadImageTags>{ram, kLoadImageTags}; }
    // </view LoadImageTags>

    // <view TopThreadRequest>
    // The top thread's request (a .bss record at 0x2A53A0 no symbol names; iSuspendThread fills it for the top thread, topThread reads it): a typed view.
    struct TopThreadRequest
    {
        uint32_t kind; // + 0x00: the request (2: suspend)
        uint32_t threadId; // + 0x04: the thread it is for
        uint32_t sema; // + 0x08: the semaphore iSuspendThread signals to wake the top thread
    };
    static_assert(sizeof(TopThreadRequest) == 0xC);
    static_assert(offsetof(TopThreadRequest, kind) == 0x0);
    static_assert(offsetof(TopThreadRequest, threadId) == 0x4);
    static_assert(offsetof(TopThreadRequest, sema) == 0x8);
    // the top thread's request
    constexpr uint32_t kTopThreadRequest = 0x2A53A0;
    inline TopThreadRequest &topThreadRequest(uint8_t *ram) { return *Ptr<TopThreadRequest>{ram, kTopThreadRequest}; }
    // </view TopThreadRequest>

    // <view C3DSprite>
    // A 3D billboard sprite: a position, a size, a texture rectangle and colour, drawn with set3DSprite.
    struct C3DSprite
    {
        uint8_t gap000[0xC];
        uint32_t posW; // + 0x0C: the position's w (float bits; Draw writes 1.0; the position vector starts at +0)
        uint32_t width; // + 0x10: the sprite's width (float bits; given to MGRotTransPers3DSprite)
        uint32_t height; // + 0x14: the sprite's height (float bits; given to MGRotTransPers3DSprite)
        uint32_t texture; // + 0x18: the CTexture drawn (none: nothing is drawn)
        uint8_t gap01C[0x4];
        uint32_t texRectX; // + 0x20: the texture rectangle's x (a CRect<int> given to set3DSprite)
        uint32_t texRectY; // + 0x24: the texture rectangle's y
        uint32_t texRectW; // + 0x28: the texture rectangle's width
        uint32_t texRectH; // + 0x2C: the texture rectangle's height
        uint8_t colorR; // + 0x30: the sprite's red (spRGBA; 0x80 by default)
        uint8_t colorG; // + 0x31: the sprite's green (0x80 by default)
        uint8_t colorB; // + 0x32: the sprite's blue (0x80 by default)
        uint8_t colorA; // + 0x33: the sprite's alpha (0x80 by default)
        uint32_t alphaBlend; // + 0x34: above 0: Draw sets the GS ALPHA register (alpha blending)
        uint32_t zBuffer; // + 0x38: non-zero: Draw sets the GS ZBUF register
    };
    static_assert(sizeof(C3DSprite) == 0x3C);
    static_assert(offsetof(C3DSprite, posW) == 0xC);
    static_assert(offsetof(C3DSprite, width) == 0x10);
    static_assert(offsetof(C3DSprite, height) == 0x14);
    static_assert(offsetof(C3DSprite, texture) == 0x18);
    static_assert(offsetof(C3DSprite, texRectX) == 0x20);
    static_assert(offsetof(C3DSprite, texRectY) == 0x24);
    static_assert(offsetof(C3DSprite, texRectW) == 0x28);
    static_assert(offsetof(C3DSprite, texRectH) == 0x2C);
    static_assert(offsetof(C3DSprite, colorR) == 0x30);
    static_assert(offsetof(C3DSprite, colorG) == 0x31);
    static_assert(offsetof(C3DSprite, colorB) == 0x32);
    static_assert(offsetof(C3DSprite, colorA) == 0x33);
    static_assert(offsetof(C3DSprite, alphaBlend) == 0x34);
    static_assert(offsetof(C3DSprite, zBuffer) == 0x38);
    // </view C3DSprite>

    // <view CActionSeq>
    // A character's action sequence (CActionSeq: queues of ACT_SEQ commands, 0x20 bytes each, for its moves and turns, motions and texture animations, played each frame on the synced character; src/nowloading.cpp, src/character.cpp): a typed view.
    struct CActionSeq
    {
        uint32_t moveHead; // + 0x00: the move queue's first command (ACT_SEQ *; Play runs it: 1 SetPos, 2 MoveSeq, 4..8 and 0xB the turns, 0xA SetRot, 0xE MotionTrg, 0x12 AnimeTrg)
        uint32_t moveTail; // + 0x04: the move queue's last command (NextMoveSeq links the new one after it by + 0xC)
        uint8_t gap008[0x38];
        uint32_t moveFrame; // + 0x40: the frames the current move has run (Play counts it to the command's frames, the place going from + 0x20 to the command's)
        uint32_t animeFrame; // + 0x44: the frames the current texture animation command (AnimeSeq, kind 0xF) has run (Play; 0 when the next one starts)
        uint32_t rotMode; // + 0x48: how Play turns the character: 0 not (ClearRotSeq), 1 toward the point at + 0x70 (RotRefSeq), 2 along the move (RotMoveSeq), 3 to the angle at + 0x74 (RotAngleSeq), 4 along the vector at + 0x70
        uint32_t rotDone; // + 0x4C: 1 once the turn has reached its target (AngleCmp); WaitRotSeq's command waits for it
        uint32_t rotDelay; // + 0x50: frames before the turn starts (SetDelayRot), counted down by Play
        uint32_t motionTrigger; // + 0x54: set when a MotionTrg command arms the motion queue: its next motion starts once + 0x58 reaches 0
        uint32_t motionTriggerWait; // + 0x58: MotionTrg's frames, counted down by Play
        uint32_t animeTrigger; // + 0x5C: set when an AnimeTrg command arms the texture animation queue (cleared when it empties)
        uint32_t animeTriggerWait; // + 0x60: AnimeTrg's frames, counted down by Play
        uint8_t gap064[0x10];
        uint32_t rotTargetY; // + 0x74: the turn's target's y (float bits; the vector at + 0x70 from the turn's command: RotRefSeq's point, RotAngleSeq's angle)
        uint8_t gap078[0x4];
        uint32_t rotSpeed; // + 0x7C: the turn's rate (float bits; the command's fourth value, AngleInterpolate's third argument)
        uint32_t rotQueue; // + 0x80: a queue of commands (ACT_SEQ *) Play runs on the rotation at + 0x90: kind 0xA sets it, any other moves it from + 0xA0 to the command's over its frames (+ 0xB0 counts them)
        uint32_t word84; // + 0x84: used by ClearSeq (cleared with + 0x80; no method here appends to that queue)
        uint8_t gap088[0x8];
        uint32_t rotX; // + 0x90: the character's rotation, x (float bits; + 0x90..0x98, handed to the character by Play; SetRot's)
        uint32_t rotY; // + 0x94: the rotation's y (float bits; turned toward the target by AngleInterpolate)
        uint32_t rotZ; // + 0x98: the rotation's z (float bits)
        uint8_t gap09C[0x14];
        uint32_t rotFrame; // + 0xB0: the frames the turn queue's command has run (Play)
        uint32_t motionHead; // + 0xB4: the motion queue's first command (ACT_SEQ *, kind 0xC from MotionSeq; CheckEnd's end needs it empty or its first holding a motion not of type 7)
        uint32_t motionTail; // + 0xB8: the motion queue's last command
        uint32_t animeHead; // + 0xBC: the texture animation queue's first command (ACT_SEQ *, kind 0xF from AnimeSeq)
        uint32_t animeTail; // + 0xC0: the texture animation queue's last command
        uint32_t seqCount; // + 0xC4: the ACT_SEQ commands at + 0xC8 (Initialize's second argument)
        uint32_t seqPool; // + 0xC8: the ACT_SEQ commands (Initialize's first argument, 0x20 bytes each): GetNextSeq hands out the first free one (+ 0 zero)
        uint32_t chara; // + 0xCC: the character the sequence plays on (CCharacter *; SyncChara; 0 from ClearSeq)
    };
    static_assert(sizeof(CActionSeq) == 0xD0);
    static_assert(offsetof(CActionSeq, moveHead) == 0x0);
    static_assert(offsetof(CActionSeq, moveTail) == 0x4);
    static_assert(offsetof(CActionSeq, moveFrame) == 0x40);
    static_assert(offsetof(CActionSeq, animeFrame) == 0x44);
    static_assert(offsetof(CActionSeq, rotMode) == 0x48);
    static_assert(offsetof(CActionSeq, rotDone) == 0x4C);
    static_assert(offsetof(CActionSeq, rotDelay) == 0x50);
    static_assert(offsetof(CActionSeq, motionTrigger) == 0x54);
    static_assert(offsetof(CActionSeq, motionTriggerWait) == 0x58);
    static_assert(offsetof(CActionSeq, animeTrigger) == 0x5C);
    static_assert(offsetof(CActionSeq, animeTriggerWait) == 0x60);
    static_assert(offsetof(CActionSeq, rotTargetY) == 0x74);
    static_assert(offsetof(CActionSeq, rotSpeed) == 0x7C);
    static_assert(offsetof(CActionSeq, rotQueue) == 0x80);
    static_assert(offsetof(CActionSeq, word84) == 0x84);
    static_assert(offsetof(CActionSeq, rotX) == 0x90);
    static_assert(offsetof(CActionSeq, rotY) == 0x94);
    static_assert(offsetof(CActionSeq, rotZ) == 0x98);
    static_assert(offsetof(CActionSeq, rotFrame) == 0xB0);
    static_assert(offsetof(CActionSeq, motionHead) == 0xB4);
    static_assert(offsetof(CActionSeq, motionTail) == 0xB8);
    static_assert(offsetof(CActionSeq, animeHead) == 0xBC);
    static_assert(offsetof(CActionSeq, animeTail) == 0xC0);
    static_assert(offsetof(CActionSeq, seqCount) == 0xC4);
    static_assert(offsetof(CActionSeq, seqPool) == 0xC8);
    static_assert(offsetof(CActionSeq, chara) == 0xCC);
    // </view CActionSeq>

    // <view CActiveItemPack>
    // The dungeon's usable-item pack: the selected slot, then the item ids per slot (activeItem, 0x1EC7870).
    struct CActiveItemPack
    {
        uint32_t selectedSlot; // + 0x00: the selected item slot (1..3); the slot's item id is read at this + slot*4 + 4
    };
    static_assert(sizeof(CActiveItemPack) == 0x4);
    static_assert(offsetof(CActiveItemPack, selectedSlot) == 0x0);
    // </view CActiveItemPack>

    // <view CBound>
    // A collision bound for the cloths (CBound, 0x130 bytes: a box between two ends set on one or two frames, its size, centre, direction and matrices; InCheck tests a point against it; src/misc.cpp): a typed view.
    struct CBound
    {
        uint32_t word00; // + 0x00: used by InitParam (cleared)
        uint32_t word04; // + 0x04: used by InitParam (cleared)
        uint8_t gap008[0x8];
        uint32_t sizeX; // + 0x10: the bound's size along its x (float bits; the constructor's and SetDir(CFrame *, ...)'s; InCheck)
        uint32_t sizeY; // + 0x14: the bound's size along its y (float bits)
        uint32_t sizeZ; // + 0x18: the bound's size along its z (float bits; kept by SetDir(CFrame *, ...))
        uint8_t gap01C[0x4];
        uint32_t invSizeX; // + 0x20: 1 / + 0x10 (float bits; left as it was when the size is 0 or less; InCheck)
        uint32_t invSizeY; // + 0x24: 1 / + 0x14 (float bits)
        uint32_t invSizeZ; // + 0x28: 1 / + 0x18 (float bits)
        uint8_t gap02C[0x4];
        uint32_t word30; // + 0x30: used by InitParam (set to 0.5)
        uint8_t gap034[0x4C];
        uint32_t m00; // + 0x80: the bound's rotation matrix (4 x 4 from + 0x80, built by SetDir(float *) from the direction; InCheck puts a point less the centre through it; its transpose at + 0x40): row 0, column 0 (float bits)
        uint32_t m01; // + 0x84: the matrix's row 0, column 1 (float bits)
        uint32_t m02; // + 0x88: the matrix's row 0, column 2 (float bits)
        uint32_t m03; // + 0x8C: the matrix's row 0, column 3 (0)
        uint32_t m10; // + 0x90: the matrix's row 1, column 0 (0)
        uint32_t m11; // + 0x94: the matrix's row 1, column 1 (float bits)
        uint32_t m12; // + 0x98: the matrix's row 1, column 2 (float bits)
        uint32_t m13; // + 0x9C: the matrix's row 1, column 3 (0)
        uint32_t m20; // + 0xA0: the matrix's row 2, column 0 (float bits)
        uint32_t m21; // + 0xA4: the matrix's row 2, column 1 (float bits)
        uint32_t m22; // + 0xA8: the matrix's row 2, column 2 (float bits)
        uint32_t m23; // + 0xAC: the matrix's row 2, column 3 (0)
        uint8_t gap0B0[0x10];
        uint32_t centerX; // + 0xC0: the bound's centre, x (float bits; 0 from InitParam; UpDateDir and UpDateDirPos: the two ends' midpoint; InCheck)
        uint32_t centerY; // + 0xC4: the centre's y (float bits)
        uint32_t centerZ; // + 0xC8: the centre's z (float bits)
        uint32_t centerW; // + 0xCC: the centre's fourth value (1.0 from InitParam)
        uint32_t dirX; // + 0xD0: the bound's direction, x (float bits; SetDir(float *)'s argument normalized, the matrix at + 0x80 built from it)
        uint32_t dirY; // + 0xD4: the direction's y (float bits)
        uint32_t dirZ; // + 0xD8: the direction's z (float bits)
        uint8_t gap0DC[0x4];
        uint32_t attached; // + 0xE0: 1 once SetDir(CFrame *, ...) has set the bound on a frame
        uint32_t frame; // + 0xE4: the frame the bound's ends follow (CFrame *; SetDir(CFrame *, ...)'s; 0 from InitParam; none: UpDateDir uses the ends as they are)
        uint32_t frame2; // + 0xE8: the frame the second end follows in UpDateDirPos (CFrame *; 0 from InitParam and SetDir(CFrame *, ...))
        uint8_t gap0EC[0x4];
        uint32_t endAX; // + 0xF0: the first end, x (float bits; ChangeDir sets it, in the frame's space; InitParam copies the centre)
        uint32_t endAY; // + 0xF4: the first end's y (float bits)
        uint32_t endAZ; // + 0xF8: the first end's z (float bits)
        uint32_t endAW; // + 0xFC: the first end's fourth value (1.0 from UpDateDirPos)
        uint32_t endBX; // + 0x100: the second end, x (float bits; ChangeDir sets it)
        uint32_t endBY; // + 0x104: the second end's y (float bits)
        uint32_t endBZ; // + 0x108: the second end's z (float bits)
        uint32_t endBW; // + 0x10C: the second end's fourth value (1.0 from UpDateDirPos)
        uint8_t gap110[0xC];
        uint32_t upW; // + 0x11C: the up point's fourth value (the up point from + 0x110, ChangeDir's third, handed to SetDir; UpDateDir clears this before putting it through the frame)
        uint32_t stretchA; // + 0x120: the first end's stretch (float bits; 1.0 from InitParam): UpDateDirPos moves it out by (this - 1) / 2 of the bound's length
        uint32_t stretchB; // + 0x124: the second end's stretch (float bits; 1.0 from InitParam), as + 0x120
        uint32_t vtable; // + 0x128: the vtable pointer (CBound's, 0x2A1380), set by the constructor
    };
    static_assert(sizeof(CBound) == 0x12C);
    static_assert(offsetof(CBound, word00) == 0x0);
    static_assert(offsetof(CBound, word04) == 0x4);
    static_assert(offsetof(CBound, sizeX) == 0x10);
    static_assert(offsetof(CBound, sizeY) == 0x14);
    static_assert(offsetof(CBound, sizeZ) == 0x18);
    static_assert(offsetof(CBound, invSizeX) == 0x20);
    static_assert(offsetof(CBound, invSizeY) == 0x24);
    static_assert(offsetof(CBound, invSizeZ) == 0x28);
    static_assert(offsetof(CBound, word30) == 0x30);
    static_assert(offsetof(CBound, m00) == 0x80);
    static_assert(offsetof(CBound, m01) == 0x84);
    static_assert(offsetof(CBound, m02) == 0x88);
    static_assert(offsetof(CBound, m03) == 0x8C);
    static_assert(offsetof(CBound, m10) == 0x90);
    static_assert(offsetof(CBound, m11) == 0x94);
    static_assert(offsetof(CBound, m12) == 0x98);
    static_assert(offsetof(CBound, m13) == 0x9C);
    static_assert(offsetof(CBound, m20) == 0xA0);
    static_assert(offsetof(CBound, m21) == 0xA4);
    static_assert(offsetof(CBound, m22) == 0xA8);
    static_assert(offsetof(CBound, m23) == 0xAC);
    static_assert(offsetof(CBound, centerX) == 0xC0);
    static_assert(offsetof(CBound, centerY) == 0xC4);
    static_assert(offsetof(CBound, centerZ) == 0xC8);
    static_assert(offsetof(CBound, centerW) == 0xCC);
    static_assert(offsetof(CBound, dirX) == 0xD0);
    static_assert(offsetof(CBound, dirY) == 0xD4);
    static_assert(offsetof(CBound, dirZ) == 0xD8);
    static_assert(offsetof(CBound, attached) == 0xE0);
    static_assert(offsetof(CBound, frame) == 0xE4);
    static_assert(offsetof(CBound, frame2) == 0xE8);
    static_assert(offsetof(CBound, endAX) == 0xF0);
    static_assert(offsetof(CBound, endAY) == 0xF4);
    static_assert(offsetof(CBound, endAZ) == 0xF8);
    static_assert(offsetof(CBound, endAW) == 0xFC);
    static_assert(offsetof(CBound, endBX) == 0x100);
    static_assert(offsetof(CBound, endBY) == 0x104);
    static_assert(offsetof(CBound, endBZ) == 0x108);
    static_assert(offsetof(CBound, endBW) == 0x10C);
    static_assert(offsetof(CBound, upW) == 0x11C);
    static_assert(offsetof(CBound, stretchA) == 0x120);
    static_assert(offsetof(CBound, stretchB) == 0x124);
    static_assert(offsetof(CBound, vtable) == 0x128);
    // </view CBound>

    // <view CCamera>
    // The game's camera (CCamera: a CFrame, its base members at +0x00..+0x25F, whose eye and point looked at move toward their targets each Step; src/camera.cpp, Step in src/trig.cpp): a typed view.
    struct CCamera
    {
        uint8_t gap000[0x260];
        uint32_t positionX; // + 0x260: the eye's x (float bits; a vector at +0x260)
        uint32_t positionY; // + 0x264: the eye's y (float bits)
        uint32_t positionZ; // + 0x268: the eye's z (float bits)
        uint8_t gap26C[0x4];
        uint32_t refX; // + 0x270: the point looked at's x (float bits; a vector at +0x270; SetRef sets it and the target at +0x290)
        uint32_t refY; // + 0x274: the point looked at's y (float bits)
        uint32_t refZ; // + 0x278: the point looked at's z (float bits)
        uint8_t gap27C[0x14];
        uint32_t nextRefX; // + 0x290: x of where Step moves the point looked at to (float bits; a vector at +0x290)
        uint32_t nextRefY; // + 0x294: y of where Step moves the point looked at to (float bits)
        uint32_t nextRefZ; // + 0x298: z of where Step moves the point looked at to (float bits)
        uint8_t gap29C[0x4];
        uint32_t roll; // + 0x2A0: the roll angle (float bits, radians; GetCameraMatrix wraps it)
        uint32_t clampEyeStep; // + 0x2A4: flag: 1 = Step limits the eye's move per step to 2 units an axis
        uint32_t speed; // + 0x2A8: Step's divisor: the eye and the point looked at move 1/speed of the remaining way a step (float bits; 0 or less is set to 1, 1 snaps)
        uint32_t angleH; // + 0x2AC: the view direction's horizontal angle, from atan2 (float bits, radians)
        uint32_t angleV; // + 0x2B0: the view direction's vertical angle, -atan2(dy, horizontal length) (float bits, radians)
        uint32_t snapDistance; // + 0x2B4: the distance under which a moving coordinate snaps to its target (float bits)
        uint32_t vtable; // + 0x2B8: the vtable pointer (0x2A10B0), placed after the members
    };
    static_assert(sizeof(CCamera) == 0x2BC);
    static_assert(offsetof(CCamera, positionX) == 0x260);
    static_assert(offsetof(CCamera, positionY) == 0x264);
    static_assert(offsetof(CCamera, positionZ) == 0x268);
    static_assert(offsetof(CCamera, refX) == 0x270);
    static_assert(offsetof(CCamera, refY) == 0x274);
    static_assert(offsetof(CCamera, refZ) == 0x278);
    static_assert(offsetof(CCamera, nextRefX) == 0x290);
    static_assert(offsetof(CCamera, nextRefY) == 0x294);
    static_assert(offsetof(CCamera, nextRefZ) == 0x298);
    static_assert(offsetof(CCamera, roll) == 0x2A0);
    static_assert(offsetof(CCamera, clampEyeStep) == 0x2A4);
    static_assert(offsetof(CCamera, speed) == 0x2A8);
    static_assert(offsetof(CCamera, angleH) == 0x2AC);
    static_assert(offsetof(CCamera, angleV) == 0x2B0);
    static_assert(offsetof(CCamera, snapDistance) == 0x2B4);
    static_assert(offsetof(CCamera, vtable) == 0x2B8);
    // </view CCamera>

    // <view CCandleEffect>
    // A candle flame effect (CCandleEffect: a textured 3D sprite at a position, its flame animated through 8 cells of the texture; src/runeffect.cpp): a typed view.
    struct CCandleEffect
    {
        uint32_t active; // + 0x00: set by Initialize: Draw draws the flame only when set (and a texture is set)
        uint32_t animFrame; // + 0x04: the flame's animation frame (float bits): Step adds gp - 0x7D70, back to 0 past 8.0; Draw picks the texture's 32x32 cell from it
        uint32_t texture; // + 0x08: the flame's texture (CTexture *, SetTexture)
        uint8_t gap00C[0x4];
        uint32_t posX; // + 0x10: the position's x (float bits; SetPosition copies the vector here)
        uint32_t posY; // + 0x14: the position's y (float bits)
        uint32_t posZ; // + 0x18: the position's z (float bits)
        uint8_t gap01C[0x4];
        uint32_t scaleX; // + 0x20: the sprite's width scale (float bits; 1.0 from Initialize, SetScale)
        uint32_t scaleY; // + 0x24: the sprite's height scale (float bits; 1.0 from Initialize, SetScale)
    };
    static_assert(sizeof(CCandleEffect) == 0x28);
    static_assert(offsetof(CCandleEffect, active) == 0x0);
    static_assert(offsetof(CCandleEffect, animFrame) == 0x4);
    static_assert(offsetof(CCandleEffect, texture) == 0x8);
    static_assert(offsetof(CCandleEffect, posX) == 0x10);
    static_assert(offsetof(CCandleEffect, posY) == 0x14);
    static_assert(offsetof(CCandleEffect, posZ) == 0x18);
    static_assert(offsetof(CCandleEffect, scaleX) == 0x20);
    static_assert(offsetof(CCandleEffect, scaleY) == 0x24);
    // </view CCandleEffect>

    // A row of a cloth's grid (0x100 bytes: 16 points of 4 floats; CCloth's six grids of 16 rows from + 0x110, point (i, j) at
    // a grid + i x 0x100 + j x 0x10): a typed view.
    struct ClothRow
    {
        FVector points[16]; // + 0x00: the row's points (x, y, z, w; float bits), one per column
    };
    static_assert(sizeof(ClothRow) == 0x100);
    static_assert(offsetof(ClothRow, points) == 0x0);
    // <view CCloth>
    // A cloth simulated as a grid of points hung from an anchor frame and drawn on VU1 (a CVisualVu1; 0x8550 bytes, the new in src/cloth.cpp: six grids of 16 x 16 points from + 0x110).
    struct CCloth
    {
        uint32_t word00; // + 0x00: zeroed by InitParam
        uint8_t gap004[0x4];
        uint32_t vtable; // + 0x08: the vtable pointer (CCloth's, 0x2A1390), set by the constructor
        uint8_t gap00C[0xC];
        uint32_t vuData; // + 0x18: the VU data drawn from (DrawVu1 stores CreateVUData's result here; a CVisualVu1 member)
        uint32_t vuDataQwords; // + 0x1C: CreateVUData's result, the VU data's length in qwords (Initialize allocates that much from the CDataAlloc2 with Alloc and Alloc64)
        uint32_t word20; // + 0x20: zeroed by InitParam
        uint32_t word24; // + 0x24: zeroed by InitParam
        uint32_t word28; // + 0x28: zeroed by InitParam
        uint32_t rows; // + 0x2C: the grid's rows (16 by default; the constructor's first int); point (i,j) at +0x110 + i*0x100 + j*0x10
        uint32_t columns; // + 0x30: the grid's columns (the constructor's second int)
        uint32_t word34; // + 0x34: the constructor's float (1.0 by default); used by InitParam, __ct
        uint32_t followFull; // + 0x38: non-zero: the whole grid moves with the anchor unscaled (as when the anchor moves more than 10.0)
        uint32_t anchorFrame; // + 0x3C: the CFrame the cloth hangs from (its LW matrix is taken in Clear and Step; 0 none)
        uint32_t word40; // + 0x40: zeroed by InitParam
        uint32_t bounds; // + 0x44: the head of a CBound list the points collide with (linked by +0; CBound::UpDate)
        uint32_t floorOn; // + 0x48: 1 at init; non-zero keeps the points at or above floorY
        uint32_t floorY; // + 0x4C: the floor's y (float bits)
        uint32_t wind; // + 0x50: the CWind whose noise (GetWindNoise) pushes the points (0 none)
        uint32_t windScale; // + 0x54: the wind noise's scale (float bits; 1.0)
        uint32_t normalScale; // + 0x58: scales each point's summed cross-product normal before it is normalized into +0x5110 (float bits; 1.0)
        uint8_t gap05C[0x38];
        uint8_t byte94; // + 0x94: zeroed at the end of InitParam
        uint8_t gap095[0x2B];
        uint32_t forceX; // + 0xC0: x of a constant force added to every point's velocity (+0x4110) each step (float bits; 0)
        uint32_t forceY; // + 0xC4: y of that force (float bits; gp-0x7F74 from InitParam)
        uint32_t forceZ; // + 0xC8: z of that force (float bits; 0)
        uint8_t gap0CC[0x4];
        uint32_t followX; // + 0xD0: the x factor of the anchor's movement applied to the grid (float bits)
        uint32_t followY; // + 0xD4: the y factor of the anchor's movement (float bits)
        uint32_t followZ; // + 0xD8: the z factor of the anchor's movement (float bits)
        uint8_t gap0DC[0x4];
        uint32_t pinPullX; // + 0xE0: x factor (0.1, gp-0x7F80) on the gap between a pinned point and its place on the anchor (vf5 in Step)
        uint32_t pinPullY; // + 0xE4: y factor of that pull (0.1)
        uint32_t pinPullZ; // + 0xE8: z factor of that pull (0.1)
        uint8_t gap0EC[0x4];
        uint32_t anchorX; // + 0xF0: the anchor's last world x (the LW matrix applied to the local vector at +0x100; float bits)
        uint32_t anchorY; // + 0xF4: the anchor's last world y (float bits)
        uint32_t anchorZ; // + 0xF8: the anchor's last world z (float bits)
        uint8_t gap0FC[0x4];
        uint32_t anchorLocalX; // + 0x100: the anchor's point on its frame, x (float bits): Clear and Step apply the frame's LW matrix to it for anchorX..Z
        uint32_t anchorLocalY; // + 0x104: its y (float bits)
        uint32_t anchorLocalZ; // + 0x108: its z (float bits)
        uint32_t anchorLocalW; // + 0x10C: its w (float bits)
        ClothRow rest[16]; // + 0x110: the points' places on the anchor's frame (Clear and Step apply its LW matrix to them for the pinned points' places)
        ClothRow pos[16]; // + 0x1110: the points' places in the world (Clear sets them from rest; Step moves them; the normals are crossed from them)
        ClothRow prev[16]; // + 0x2110: the points' last places (Clear copies pos into them; Initialize too)
        ClothRow links[16]; // + 0x3110: per point: x the rest distance to the next row's point, y to the next column's (Initialize, vuabs of the gap); w scales the velocity each step (Step)
        ClothRow vel[16]; // + 0x4110: the points' velocities (Clear and Initialize zero them; Step adds the force, the wind and the pulls)
        ClothRow normals[16]; // + 0x5110: the points' normals (Step: the summed cross products scaled by normalScale, normalized)
        uint8_t gap6110[0x2440];
    };
    static_assert(sizeof(CCloth) == 0x8550);
    static_assert(offsetof(CCloth, word00) == 0x0);
    static_assert(offsetof(CCloth, vtable) == 0x8);
    static_assert(offsetof(CCloth, vuData) == 0x18);
    static_assert(offsetof(CCloth, vuDataQwords) == 0x1C);
    static_assert(offsetof(CCloth, word20) == 0x20);
    static_assert(offsetof(CCloth, word24) == 0x24);
    static_assert(offsetof(CCloth, word28) == 0x28);
    static_assert(offsetof(CCloth, rows) == 0x2C);
    static_assert(offsetof(CCloth, columns) == 0x30);
    static_assert(offsetof(CCloth, word34) == 0x34);
    static_assert(offsetof(CCloth, followFull) == 0x38);
    static_assert(offsetof(CCloth, anchorFrame) == 0x3C);
    static_assert(offsetof(CCloth, word40) == 0x40);
    static_assert(offsetof(CCloth, bounds) == 0x44);
    static_assert(offsetof(CCloth, floorOn) == 0x48);
    static_assert(offsetof(CCloth, floorY) == 0x4C);
    static_assert(offsetof(CCloth, wind) == 0x50);
    static_assert(offsetof(CCloth, windScale) == 0x54);
    static_assert(offsetof(CCloth, normalScale) == 0x58);
    static_assert(offsetof(CCloth, byte94) == 0x94);
    static_assert(offsetof(CCloth, forceX) == 0xC0);
    static_assert(offsetof(CCloth, forceY) == 0xC4);
    static_assert(offsetof(CCloth, forceZ) == 0xC8);
    static_assert(offsetof(CCloth, followX) == 0xD0);
    static_assert(offsetof(CCloth, followY) == 0xD4);
    static_assert(offsetof(CCloth, followZ) == 0xD8);
    static_assert(offsetof(CCloth, pinPullX) == 0xE0);
    static_assert(offsetof(CCloth, pinPullY) == 0xE4);
    static_assert(offsetof(CCloth, pinPullZ) == 0xE8);
    static_assert(offsetof(CCloth, anchorX) == 0xF0);
    static_assert(offsetof(CCloth, anchorY) == 0xF4);
    static_assert(offsetof(CCloth, anchorZ) == 0xF8);
    static_assert(offsetof(CCloth, anchorLocalX) == 0x100);
    static_assert(offsetof(CCloth, anchorLocalY) == 0x104);
    static_assert(offsetof(CCloth, anchorLocalZ) == 0x108);
    static_assert(offsetof(CCloth, anchorLocalW) == 0x10C);
    static_assert(offsetof(CCloth, rest) == 0x110);
    static_assert(offsetof(CCloth, pos) == 0x1110);
    static_assert(offsetof(CCloth, prev) == 0x2110);
    static_assert(offsetof(CCloth, links) == 0x3110);
    static_assert(offsetof(CCloth, vel) == 0x4110);
    static_assert(offsetof(CCloth, normals) == 0x5110);
    // </view CCloth>

    // <view CCollision>
    // The collision base class (CCollision: a model's bounding box, built by CreateBBox from the vertices its GetVertexAddress gives; src/camera.cpp, its empty Initialize in src/misc.cpp): a typed view.
    struct CCollision
    {
        uint32_t maxX; // + 0x00: the bounding box's largest x (float bits; a vector at +0x00)
        uint32_t maxY; // + 0x04: the bounding box's largest y (float bits)
        uint32_t maxZ; // + 0x08: the bounding box's largest z (float bits)
        uint8_t gap00C[0x4];
        uint32_t minX; // + 0x10: the bounding box's smallest x (float bits; a vector at +0x10)
        uint32_t minY; // + 0x14: the bounding box's smallest y (float bits)
        uint32_t minZ; // + 0x18: the bounding box's smallest z (float bits)
        uint8_t gap01C[0x4];
        uint32_t vtable; // + 0x20: the vtable pointer, after the members (CreateBBox calls its +0x10 slot, GetVertexAddress)
    };
    static_assert(sizeof(CCollision) == 0x24);
    static_assert(offsetof(CCollision, maxX) == 0x0);
    static_assert(offsetof(CCollision, maxY) == 0x4);
    static_assert(offsetof(CCollision, maxZ) == 0x8);
    static_assert(offsetof(CCollision, minX) == 0x10);
    static_assert(offsetof(CCollision, minY) == 0x14);
    static_assert(offsetof(CCollision, minZ) == 0x18);
    static_assert(offsetof(CCollision, vtable) == 0x20);
    // </view CCollision>

    // An entry of the dungeon's attack collision table (0xA0 bytes; CCollisionData's 96: Set fills a free one from its
    // arguments, SetKickBack gives the last one its knock-back): a typed view.
    struct CollisionEntry
    {
        uint32_t posX; // + 0x00: the place's x (float bits; a vector at + 0x00, Set's vector)
        uint32_t posY; // + 0x04: the place's y (float bits)
        uint32_t posZ; // + 0x08: the place's z (float bits)
        uint8_t gap00C[0x4];
        uint32_t vec10[4]; // + 0x10: a vector Set makes (0, 0, 0, 1.0; float bits)
        uint32_t vec20[3]; // + 0x20: a vector Set makes (1.0, 0, 0; float bits)
        uint8_t gap02C[0x8];
        uint32_t word34; // + 0x34: Set's first int (CMonstorUnit::CheckDmg passes the monster's attack value, doubled while its bin2 is above 0)
        uint32_t vecScale; // + 0x38: Set's second float (float bits; 0 from the monsters and the bomb): CCollisionData::Step scales + 0x10's vector by it each frame while it isn't 0; cleared when the entry ends
        uint32_t radius; // + 0x3C: Set's first float (float bits): CheckHitUser takes the entry when the place is within it horizontally and within it above or below
        uint32_t radiusGrowth; // + 0x40: float bits: CCollisionData::Step adds it to the radius each frame
        uint32_t life; // + 0x44: Set's second int (2 from the monsters' attacks): CCollisionData::Step counts it down each frame and frees the entry at 0
        uint32_t targetMask; // + 0x48: Set's third int: CheckHitUser takes only the entries whose mask shares a bit with its own (1 from the monsters' attacks)
        uint32_t word4C; // + 0x4C: Set's fourth int (3 from the bomb)
        uint32_t attribute; // + 0x50: Set's fifth int: the hit's attribute bits (GetWeaponElementAttr's, from CSHOT_FIREBAR::Step and the player's swings; CMonstorUnit::CheckDmg tests 0x1000)
        uint32_t word54; // + 0x54: Set's sixth int
        uint32_t tagKind; // + 0x58: -1 from Set: what made the entry (2 the player's swing, 5 / 1 the fire bar's, 0xC8 + 5 x the unit a monster's attack); CDungeonEventMan::CheckCollisionDataHit looks entries up by it
        uint32_t ownerUnit; // + 0x5C: -1 from Set: the monster unit whose attack it is; CMonstorUnit::CheckDmg takes no damage from its own
        uint32_t tagId; // + 0x60: -1 from Set: with + 0x58, what CDungeonEventMan::CheckCollisionDataHit matches (unless it asks for -1)
        uint32_t word64; // + 0x64: 0 from Set; CSHOT::step writes it; CSHOT_FIREBAR::Step puts the weapon's + 0x1C (its address) there
        uint32_t word68; // + 0x68: -1 from Set
        uint32_t word6C; // + 0x6C: 1 from Set; CSHOT_FIREBAR::Step puts the weapon's status flags there
        uint32_t hitTimer; // + 0x70: 0 from Set: CCollisionData::Step counts it down and reloads it from + 0x74 at 0; CheckHitUser takes the entry only while the two are equal
        uint32_t hitInterval; // + 0x74: 0 from Set (SetBombEffect sets 10): the frames between hits (see + 0x70)
        uint8_t gap078[0x8];
        uint32_t kickBackX; // + 0x80: the knock-back vector's x (float bits; 0 from Set; SetKickBack's vector)
        uint32_t kickBackY; // + 0x84: the knock-back vector's y (float bits)
        uint32_t kickBackZ; // + 0x88: the knock-back vector's z (float bits)
        uint32_t word8C; // + 0x8C: 1.0 from Set (float bits)
        uint32_t word90; // + 0x90: 0 from Set
        uint32_t word94; // + 0x94: 0 from Set
        uint32_t kickBackKind; // + 0x98: SetKickBack's int (0 from Set; 2 from basic_damage)
        uint8_t gap09C[0x4];
    };
    static_assert(sizeof(CollisionEntry) == 0xA0);
    static_assert(offsetof(CollisionEntry, vec10) == 0x10);
    static_assert(offsetof(CollisionEntry, vec20) == 0x20);
    static_assert(offsetof(CollisionEntry, word34) == 0x34);
    static_assert(offsetof(CollisionEntry, vecScale) == 0x38);
    static_assert(offsetof(CollisionEntry, radius) == 0x3C);
    static_assert(offsetof(CollisionEntry, radiusGrowth) == 0x40);
    static_assert(offsetof(CollisionEntry, life) == 0x44);
    static_assert(offsetof(CollisionEntry, targetMask) == 0x48);
    static_assert(offsetof(CollisionEntry, word4C) == 0x4C);
    static_assert(offsetof(CollisionEntry, word54) == 0x54);
    static_assert(offsetof(CollisionEntry, tagKind) == 0x58);
    static_assert(offsetof(CollisionEntry, ownerUnit) == 0x5C);
    static_assert(offsetof(CollisionEntry, word68) == 0x68);
    static_assert(offsetof(CollisionEntry, word6C) == 0x6C);
    static_assert(offsetof(CollisionEntry, hitTimer) == 0x70);
    static_assert(offsetof(CollisionEntry, hitInterval) == 0x74);
    static_assert(offsetof(CollisionEntry, word8C) == 0x8C);
    static_assert(offsetof(CollisionEntry, word90) == 0x90);
    static_assert(offsetof(CollisionEntry, word94) == 0x94);
    static_assert(offsetof(CollisionEntry, posX) == 0x0);
    static_assert(offsetof(CollisionEntry, posY) == 0x4);
    static_assert(offsetof(CollisionEntry, posZ) == 0x8);
    static_assert(offsetof(CollisionEntry, attribute) == 0x50);
    static_assert(offsetof(CollisionEntry, tagId) == 0x60);
    static_assert(offsetof(CollisionEntry, word64) == 0x64);
    static_assert(offsetof(CollisionEntry, kickBackX) == 0x80);
    static_assert(offsetof(CollisionEntry, kickBackY) == 0x84);
    static_assert(offsetof(CollisionEntry, kickBackZ) == 0x88);
    static_assert(offsetof(CollisionEntry, kickBackKind) == 0x98);
    // <view CCollisionData>
    // The dungeon's attack collision table (CCollisionData: up to 96 entries of 0xA0 bytes each (a position, two floats and six ints from Set), their in-use flags from + 0x3C00; Set adds one, SetKickBack gives the last one its knock-back; src/dngstatus.cpp): a typed view.
    struct CCollisionData
    {
        CollisionEntry entries[96]; // + 0x00: the entries
        uint32_t used[96]; // + 0x3C00: the entries' in-use flags (Set takes the first at 0 and sets it to 1; motionDrive clears one)
        uint32_t lastSet; // + 0x3D80: the index of the entry Set filled last (0..95); SetKickBack writes the knock-back vector, its two floats and int into that entry
    };
    static_assert(sizeof(CCollisionData) == 0x3D84);
    static_assert(offsetof(CCollisionData, entries) == 0x0);
    static_assert(offsetof(CCollisionData, used) == 0x3C00);
    static_assert(offsetof(CCollisionData, lastSet) == 0x3D80);
    // </view CCollisionData>

    // <view Box3>
    // A bounding box (CBox3<float>, 0x20 bytes: its largest corner then its smallest; CreateBBox grows it over the
    // points given, or zeroes it for none).
    struct Box3
    {
        uint32_t maxX; // + 0x00: the largest x (float bits)
        uint32_t maxY; // + 0x04: the largest y (float bits)
        uint32_t maxZ; // + 0x08: the largest z (float bits)
        uint8_t gap00C[0x4];
        uint32_t minX; // + 0x10: the smallest x (float bits)
        uint32_t minY; // + 0x14: the smallest y (float bits)
        uint32_t minZ; // + 0x18: the smallest z (float bits)
        uint8_t gap01C[0x4];
    };
    static_assert(sizeof(Box3) == 0x20);
    static_assert(offsetof(Box3, maxX) == 0x0);
    static_assert(offsetof(Box3, maxY) == 0x4);
    static_assert(offsetof(Box3, maxZ) == 0x8);
    static_assert(offsetof(Box3, minX) == 0x10);
    static_assert(offsetof(Box3, minY) == 0x14);
    static_assert(offsetof(Box3, minZ) == 0x18);
    // </view Box3>

    // <view CCollisionMDT>
    // A model's collision from MDT data (CCollisionMDT: a CCollision, its bounding box from + 0, with the MDT data and its polygons; src/collisionmdt.cpp, src/camera.cpp): a typed view.
    struct CCollisionMDT
    {
        Box3 bbox; // + 0x00: the bounding box (the base CCollision's, made by CreateBBox; PickUpNearPoly tests a box against it)
        uint8_t gap020[0x10];
        uint32_t mdtData; // + 0x30: the collision's MDT data (0: every method returns 0; its + 0xC the vertex count, + 0x10 the vertices' offset, + 0x28 the polygon block's offset, that block's + 0x14 the polygon count)
        uint32_t polyList; // + 0x34: the polygons with their boxes (0x70 bytes each: a CCPoly's 0x50 bytes, then the box's two corners at + 0x50 and + 0x60), gathered by PickUpNearPoly(CCPoly *, const CBoxVu0 &)
        uint32_t polyCount; // + 0x38: the polygons at + 0x34
    };
    static_assert(sizeof(CCollisionMDT) == 0x3C);
    static_assert(offsetof(CCollisionMDT, bbox) == 0x0);
    static_assert(offsetof(CCollisionMDT, mdtData) == 0x30);
    static_assert(offsetof(CCollisionMDT, polyList) == 0x34);
    static_assert(offsetof(CCollisionMDT, polyCount) == 0x38);
    // </view CCollisionMDT>

    // <view CDispCtrl>
    // The screen fade (fade out or in by black 640x224 boxes drawn with MGFillBox).
    struct CDispCtrl
    {
        uint32_t rate; // + 0x00: the fade's level (float bits, 0..128); GetRate returns it
        uint32_t speed; // + 0x04: the level's step per frame (float bits; the Start functions' argument)
        uint32_t mode; // + 0x08: 1 fading out, 2 fading in, -1 idle (FadeInit)
    };
    static_assert(sizeof(CDispCtrl) == 0xC);
    static_assert(offsetof(CDispCtrl, rate) == 0x0);
    static_assert(offsetof(CDispCtrl, speed) == 0x4);
    static_assert(offsetof(CDispCtrl, mode) == 0x8);
    // </view CDispCtrl>

    // <view CDispFade>
    // The title overlay's screen fade (black or white boxes; src/opening.cpp).
    struct CDispFade
    {
        uint32_t rate; // + 0x00: the fade's level (float bits, 0..128)
        uint32_t speed; // + 0x04: the level's step per frame (float bits; the Start functions' float argument)
        uint32_t mode; // + 0x08: 1 fading out, 2 fading in, -1 idle
        uint32_t white; // + 0x0C: non-zero fills white (255,255,255), else black; the Start functions' int argument
    };
    static_assert(sizeof(CDispFade) == 0x10);
    static_assert(offsetof(CDispFade, rate) == 0x0);
    static_assert(offsetof(CDispFade, speed) == 0x4);
    static_assert(offsetof(CDispFade, mode) == 0x8);
    static_assert(offsetof(CDispFade, white) == 0xC);
    // </view CDispFade>

    // <view CDngMessageMan>
    // The dungeon's message manager (CDngMessageMan: the pickup, status and Steeve messages; one, dngMessMan; src/dngstatus.cpp, src/wepdamage.cpp): a typed view.
    struct CDngMessageMan
    {
        uint8_t gap000[0x4];
        uint32_t framesLeft; // + 0x04: frames the message stays up (0xF0 when LimmitZone, SetStatus_Dry or SetSteevMes sets one; SetSteevMes sets none while above 0)
        uint8_t gap008[0x4];
        uint32_t itemName1; // + 0x0C: the message's first value (LimmitZone: the status's + 4 byte + 0x32; dngMessMan's first item name message)
        uint8_t gap010[0xC];
        uint32_t altWindow; // + 0x1C: the other message window path's flag (cleared by LimmitZone and SetStatus_Dry, 1 from SetSteevMes)
        uint32_t steevMesIndex; // + 0x20: the Steeve message's turn (0..9, added to SetSteevMes's base message id, then counted up)
        uint32_t messageId; // + 0x24: the message's id (-1 none; LimmitZone 0xB, 0xD, 0xE; SetStatus_Dry 0xAA, 0xAB)
    };
    static_assert(sizeof(CDngMessageMan) == 0x28);
    static_assert(offsetof(CDngMessageMan, framesLeft) == 0x4);
    static_assert(offsetof(CDngMessageMan, itemName1) == 0xC);
    static_assert(offsetof(CDngMessageMan, altWindow) == 0x1C);
    static_assert(offsetof(CDngMessageMan, steevMesIndex) == 0x20);
    static_assert(offsetof(CDngMessageMan, messageId) == 0x24);
    // </view CDngMessageMan>

    // <view AttachList>
    // an attachment record (ATTACH_LIST, 0x20 bytes: copied whole by MenuDataSwap and the shop); here the shop's personal board's held attachment (0x1D90214: the board's + 0x13C)
    struct AttachList
    {
        uint16_t itemId; // + 0x00: the attachment's item number (int16; 0x5A: a broken weapon's record)
        uint16_t weaponId; // + 0x02: with item 0x5A, the broken weapon's kind (int16; ChargeShopKey, ItemShopKey2, DrawMenuVibeItem)
        uint16_t statusFlags; // + 0x4: status bits (int16): with item 0x5A, WeaponLevelUpValueCalc ORs them (when not 0 or 1) into the weapon's statusFlags
        uint8_t weaponLevel; // + 0x06: with item 0x5A, the broken weapon's level (a byte from its WEAPON_HAVE's + 2: SetStatusBreak; CWeaponLevelUp::DrawMes shows it)
        uint8_t gap007[0x19];
    };
    static_assert(sizeof(AttachList) == 0x20);
    static_assert(offsetof(AttachList, statusFlags) == 0x4);
    static_assert(offsetof(AttachList, weaponLevel) == 0x6);
    static_assert(offsetof(AttachList, itemId) == 0x0);
    static_assert(offsetof(AttachList, weaponId) == 0x2);
    // </view AttachList>

    // <view WeaponData>
    // A weapon's data (0x4C bytes; GetWeaponData: the weapon's entry in the table at 0x27A6C0, by its number among the
    // weapons, or 0): what a new weapon starts with (WepDataListToHaveCopy) and its caps.
    struct WeaponData
    {
        uint16_t maxWhp; // + 0x00: its maximum WHp (int16; the new weapon's maxWhp, and its WHp to start)
        uint16_t attack; // + 0x02: its attack (int16)
        uint16_t endurance; // + 0x04: its endurance (int16)
        uint16_t speed; // + 0x06: its speed (int16)
        uint16_t magic; // + 0x08: its magic (int16)
        uint8_t owner; // + 0x0A: its character (a signed byte: BtGetWeaponNamePath3 takes the character's first weapon number, 0x26B190 + 4 x it, off the weapon's for its model path)
        uint8_t gap00B[0x7];
        uint16_t elementValues[5]; // + 0x12: its five element values (int16; the new weapon's bytes, its element the largest's)
        uint16_t vsValues[10]; // + 0x1C: its ten values against the monster kinds (int16; the new weapon's bytes)
        uint16_t expBase; // + 0x30: the ABS its first level up needs (GetWeaponMaxExp)
        uint16_t expPerLevel; // + 0x32: the ABS each level adds to that (GetWeaponMaxExp)
        uint8_t gap034[0x4];
        uint16_t statusFlags; // + 0x38: its status bits (the new weapon's; a default weapon may also get 0x200 or 0x100 by chance)
        uint8_t gap03A[0x2];
        uint32_t buildUpBits[2]; // + 0x3C: the weapons it can be built up into (EnableBuildUpModel: bit n of the first for the character's weapon n from 2 to 20, of the second for n - 20 past that)
        uint16_t attackMax; // + 0x44: its attack's cap (SetLevelUpValue)
        uint16_t magicMax; // + 0x46: its magic's cap (SetLevelUpValue)
        uint8_t gap048[0x4];
    };
    static_assert(sizeof(WeaponData) == 0x4C);
    static_assert(offsetof(WeaponData, maxWhp) == 0x0);
    static_assert(offsetof(WeaponData, attack) == 0x2);
    static_assert(offsetof(WeaponData, endurance) == 0x4);
    static_assert(offsetof(WeaponData, speed) == 0x6);
    static_assert(offsetof(WeaponData, magic) == 0x8);
    static_assert(offsetof(WeaponData, elementValues) == 0x12);
    static_assert(offsetof(WeaponData, vsValues) == 0x1C);
    static_assert(offsetof(WeaponData, expBase) == 0x30);
    static_assert(offsetof(WeaponData, expPerLevel) == 0x32);
    static_assert(offsetof(WeaponData, statusFlags) == 0x38);
    static_assert(offsetof(WeaponData, owner) == 0xA);
    static_assert(offsetof(WeaponData, buildUpBits) == 0x3C);
    static_assert(offsetof(WeaponData, attackMax) == 0x44);
    static_assert(offsetof(WeaponData, magicMax) == 0x46);
    constexpr uint32_t kWeaponData = 0x27A6C0; // the weapons' entries (GetWeaponData's table)
    // </view WeaponData>

    // <view WeaponHave>
    // a weapon owned (WEAPON_HAVE, 0xF8 bytes: its kind, level, values and status bits); here the equipped one (0x1EA7590 in the dungeon overlay, SetWeaponAttachStatus's argument)
    struct WeaponHave
    {
        uint16_t weaponId; // + 0x00: the weapon's kind (its item number; GetWeaponData's argument); CSHOT::draw picks the shot by it
        uint16_t level; // + 0x02: the weapon's level (int16): GetWeaponMaxExp adds the weapon data's + 0x32 once per level to its + 0x30 for the ABS needed (capped at 999); WeaponMenuSelect adds 1 at a level up
        uint16_t attack; // + 0x04: the weapon's attack (int16; the first value SetLevelUpValue raises, capped by the weapon data's + 0x44; BattleActionPlay_Jinn, BattleActionShotRuby, GoroKey_Play, ToanKey_Play use it for the hit)
        uint16_t endurance; // + 0x06: the weapon's endurance (int16; the second value SetLevelUpValue raises, capped at 99; BattleSubWeaponDmg scales the WHp a hit takes by 1.5 - it x a constant)
        uint16_t speed; // + 0x08: the weapon's speed (int16; the third value SetLevelUpValue raises, capped at 99; motionDrive takes it / 30 as the attack motion's rate)
        uint16_t magic; // + 0x0A: the weapon's magic (int16; the fourth value SetLevelUpValue raises, capped by the weapon data's + 0x46; BattleActionPlay_Ozumond, BattleActionShotRuby use it for the magic shot)
        uint16_t maxWhp; // + 0x0C: the maximum WHp (int16; 'now MaxWHp is %d': the gate's WHp up/down moves it by 3..5 within 1..99; SetWeaponBuildValue raises it to the weapon data's + 0x00; the WHp at + 0x10, a float, is kept at or below it)
        uint8_t gap00E[0x2];
        uint32_t whp; // + 0x10: the weapon's WHp now (float bits; BattleSubWeaponDmg takes the hit's damage from it, maxWhp its ceiling; cleared after the weapon list's copy)
        uint16_t abs; // + 0x14: the ABS gathered (int16): at GetWeaponMaxExp or more NowWeaponStatusValue reports a level up; the gate's 'abs full' sets it to that maximum
        uint8_t element; // + 0x16: the weapon's element (a signed byte: GetWeaponElementAttr's argument; SetWeaponColor colours the weapon by it)
        uint8_t elementValues[5]; // + 0x17: the weapon's five element values (signed bytes; WepDataListToHaveCopy copies them from the weapon data's halves from + 0x12 and sets element to the largest's index; DrawWeaponElemTag draws them; WeaponLevelUpValueCalc and WeaponAllValueSet rewrite them)
        uint8_t vsValues[10]; // + 0x1C: the weapon's ten values against the monster kinds (signed bytes; WepDataListToHaveCopy copies them from the weapon data's halves from + 0x1C; DrawWeaponVsMonster draws them; WeaponLevelUpValueCalc and WeaponAllValueSet rewrite them)
        uint8_t gap026[0x2];
        AttachList attach[6]; // + 0x28: the weapon's six attachments (GetWeaponAttachStatusUp sums a value of each, by its kind)
        uint8_t attachBytes[6]; // + 0xE8: a signed byte per attachment: GetWeaponAttachStatusUp counts the attachment's value twice when it is 3
        uint16_t statusFlags; // + 0xEE: the weapon's status bits (copied into the hit records at dunCollision's + 0x64 and + 0x6C by the attacks; CUserStatus::Step reads it)
        uint32_t starTotal; // + 0xF0: a total WeaponStarDraw draws as the weapon's stars (at most 49): WeaponMenuSelect adds the level-up's gain (MenuWepLevelUp's expGain), WeaponLevelUpValueCalc the attachments of item 0x5A it applied
        uint8_t gap0F4[0x4];
    };
    static_assert(sizeof(WeaponHave) == 0xF8);
    static_assert(offsetof(WeaponHave, weaponId) == 0x0);
    static_assert(offsetof(WeaponHave, level) == 0x2);
    static_assert(offsetof(WeaponHave, attack) == 0x4);
    static_assert(offsetof(WeaponHave, endurance) == 0x6);
    static_assert(offsetof(WeaponHave, speed) == 0x8);
    static_assert(offsetof(WeaponHave, magic) == 0xA);
    static_assert(offsetof(WeaponHave, maxWhp) == 0xC);
    static_assert(offsetof(WeaponHave, whp) == 0x10);
    static_assert(offsetof(WeaponHave, abs) == 0x14);
    static_assert(offsetof(WeaponHave, element) == 0x16);
    static_assert(offsetof(WeaponHave, elementValues) == 0x17);
    static_assert(offsetof(WeaponHave, vsValues) == 0x1C);
    static_assert(offsetof(WeaponHave, attach) == 0x28);
    static_assert(offsetof(WeaponHave, attachBytes) == 0xE8);
    static_assert(offsetof(WeaponHave, statusFlags) == 0xEE);
    static_assert(offsetof(WeaponHave, starTotal) == 0xF0);
    // </view WeaponHave>

    // A character's weapons (0xAA8 bytes: 11 WeaponHave; CDngStatusData's 6 from + 0x450C, one per character: the item menu and
    // the battle take a character's by its index times 0xAA8, then a weapon slot's by its index times 0xF8): a typed view.
    struct CharaWeapons
    {
        WeaponHave weapons[11]; // + 0x00: the character's weapons (its equipped one's slot in CDngStatusData's weaponSlots)
    };
    static_assert(sizeof(CharaWeapons) == 0xAA8);
    static_assert(offsetof(CharaWeapons, weapons) == 0x0);
    // <view AtlaKind>
    // An Atla kind a dungeon holds (CDngStatusData.atlaKinds, 12 bytes: BtAtraListMake copies them from the dungeon's list).
    struct AtlaKind
    {
        uint32_t id; // + 0x00: what the Atla holds (-1 none; btmini shows it as btAtraShortMes)
        uint32_t floorSpec; // + 0x04: where (-1 a random floor, -2, or a fixed floor + 1)
        uint32_t left; // + 0x08: how many are left (GetAtraData takes one off, at 0 the id becomes -1)
    };
    static_assert(sizeof(AtlaKind) == 0xC);
    static_assert(offsetof(AtlaKind, id) == 0x0);
    static_assert(offsetof(AtlaKind, floorSpec) == 0x4);
    static_assert(offsetof(AtlaKind, left) == 0x8);
    // </view AtlaKind>

    // <view CDngStatusData>
    // The dungeon's status data inside the save data (+0x540C; the code reaches 0x8B20 bytes of it; CUserStatus is the same object): dungeon, floor, party, per-dungeon kills and floors, the item pack, money and the characters' weapons.
    struct CDngStatusData
    {
        uint8_t dungeon; // + 0x00: the dungeon now (-1 at set-up); indexes the kills (dungeon*200 + floor*2 at +0x3C98), the zones at +0x4210 and the deepest floors at +0x42BF
        uint8_t byte01; // + 0x01: Initialize sets 0; used by Initialize
        uint8_t floor; // + 0x02: the floor now (SetNowFloor; -1 at set-up)
        uint8_t lastFloor; // + 0x03: the floor before
        uint8_t chara; // + 0x04: the character in use (0..5)
        uint8_t partySize; // + 0x05: 1 at set-up; read as changeMenu.charCount
        uint16_t hpMax[6]; // + 0x06: the characters' most HP (half; from CharaStatusInit6 at set-up; MoveChara copies it into hp; the status screens show hp / hpMax)
        uint16_t hp[6]; // + 0x12: the characters' HP now (half; hpMax at set-up)
        uint8_t gap01E[0x25A];
        uint32_t atlaSlots[1920]; // + 0x278: the Atlas' places: 6 dungeons x 40 floors x 8 (int; -1 empty, -2 placed at random, -3 taken, else an index into atlaKinds; Initialize sets -1; GetAtraNum, GetMaxAtraNum, SetGetAtra, SetCopyAtraList, GetAtraData)
        AtlaKind atlaKinds[600]; // + 0x2078: the Atla kinds each dungeon holds (6 x 100: Initialize sets ids to -1, BtAtraListMake copies the dungeon's list from 0x25DF30; GetAtraData takes one off left)
        uint16_t floorKills[700]; // + 0x3C98: the monsters killed on each floor (int16; dungeon x 100 + floor: AddKills counts one on the floor now)
        uint8_t limitZones[175]; // + 0x4210: each floor's restriction zone (dungeon x 25 + floor; -1 none; InitResLimmitZone puts 10 or 11, half and half, on three random floors of each dungeon; SetResLimmitZone copies the floor's into limitZone, which CDngMessageMan::LimmitZone announces)
        uint8_t deepestFloors[7]; // + 0x42BF: the deepest floor reached in each dungeon (byte; -1 at set-up; SetNowFloor raises it); entry 6, the Demon Shaft's, -1 after ClearDeamonShaft
        uint8_t gap42C6[0x2];
        uint32_t statusErrors[6]; // + 0x42C8: the characters' status ailments (bits, 0 at set-up; BtStatusErrDraw and CharaStatusMsgDraw draw them, checkItemUsed checks them)
        uint16_t statusTimers[6]; // + 0x42E0: the characters' ailment timers (int16 frames: BtSetStatusErr sets 300 or 1800; the battle step counts down, at 0 clearing statusErrors; 0 at set-up and on a cure)
        uint32_t waterMax[6]; // + 0x42EC: the characters' most water (float bits; 30 at set-up): CUserStatus::AddDrink fills water up to it
        uint32_t water[6]; // + 0x4304: the characters' water now (float bits; 30 at set-up; CUserStatus::AddDrink and CUserStatus::Step add to it)
        uint32_t stockFull; // + 0x431C: GetItem sets 1 when the pack is full, counts it up with 41+ of the 43 attachments, sets 1 at 10 weapons; 0 at set-up
        uint32_t gotItemEE; // + 0x4320: 1 when GetItem gets item 0xEE (238)
        uint32_t specialSkills[6]; // + 0x4324: the characters' special skill flags (_SSKILL_GET sets the character's to 1, CDngStatusData::Initialize clears them; ToanKey_Play checks Toan's, entry 0; UngagaKey_On sets Ungaga's, entry 4)
        uint32_t minimapMode; // + 0x433C: 1 at set-up; 3 shows no minimap
        uint8_t weaponSlots[6]; // + 0x4340: the characters' equipped weapon slots (bytes; 0 for character 0, -1 for the others at set-up)
        uint16_t money; // + 0x4346: the money: pick-ups added (capped at 65535), a hit with flag 0x40000 takes a fifth, SetDead halves it; shown by the character change menu
        uint32_t defense[6]; // + 0x4348: the characters' defense (3, 1, 12, 23, 38, 46 at set-up: a hit's damage less it, doubled under ailment 8; ItemUseFunc raises it, up to 99; the status board shows it)
        uint8_t packSize; // + 0x4360: the item pack's size (50); items at +0x436E (103 halves), counts at +0x443C
        uint8_t byte4361; // + 0x4361: the byte after the item pack's size; cleared by ShopMenuExit
        uint16_t slotItems[3]; // + 0x4362: the pack's slots 1 to 3's items (half; -1 empty; counts at +0x4368)
        uint16_t slotCounts[3]; // + 0x4368: the pack's slots 1 to 3's counts (int16; an item's use empties its slot at 1, else takes one off)
        uint16_t items[103]; // + 0x436E: the pack's items (int16; -1 empty; Initialize, GetItem, LostItem)
        uint16_t itemCounts[103]; // + 0x443C: the pack's items' counts (int16)
        uint8_t gap450A[0x2];
        CharaWeapons charaWeapons[6]; // + 0x450C: the characters' weapons (selectChrUnit, ItemMenuMainKey: the character's by its index, then its equipped slot's from weaponSlots)
        AttachList attachStock[43]; // + 0x84FC: the attachments carried, not fitted (GetItem puts one got in the first slot whose item is under 81, and gives it its values: SetAttachMentValue; the item menu lists them)
        uint16_t nextLife[6]; // + 0x8A5C: the characters' life target (int16; CUserStatus::AddNowLife and SetNextLife; Step moves hp toward it)
        uint16_t lifeSteps[6]; // + 0x8A68: the characters' hp change a frame (int16; 0 idle; CUserStatus::Step, AddNowLife)
        uint32_t userWords8A74[6]; // + 0x8A74: zeroed by CUserStatus::Init; no other use seen
        uint32_t userWords8A8C[6]; // + 0x8A8C: zeroed by CUserStatus::Init; no other use seen
        uint8_t eventFlags[50]; // + 0x8AA4: the dungeon's event flags (ChkEventFlag, ClearEventFlag; the battle script sets them)
        uint16_t nextWater[6]; // + 0x8AD6: the characters' water target (int16; CUserStatus::AddDrink; Step moves water toward it)
        uint16_t waterSteps[6]; // + 0x8AE2: the characters' water change a frame (int16; AddDrink, Step; Init zeroes it)
        uint8_t gap8AEE[0x2];
        uint32_t thirst[6]; // + 0x8AF0: the characters' thirst (float bits: while water is 0 or less Step adds to it; at 1.0 it goes back to 0 and AddNowLife takes 1 hp)
        uint32_t word8B08; // + 0x8B08: set to 1 or 0 by MoveChara
        uint32_t pickUpShown; // + 0x8B0C: 1 while a treasure box's or Atla's pick-up runs (BtGetTreasureboxSmall_Init, BtGetTreasureboxBig_Init, BtAtraGetShort_Init and BtSystemScriptInit set it; their loops clear it)
        uint32_t limitZone; // + 0x8B10: the limit zone (the script's _SET_LIMMIT_ZONE and SetResLimmitZone set it, _LOAD_DUNGEON_MAP2 clears it to -1): StartQuickChange and BuildCharaSpecialParts take it when it is 0..5
        uint32_t activeItemUses[3]; // + 0x8B14: the uses left of the items in the active slots 0 to 2 (dunbattle's item uses and dunmove take one off, at 0 DelActiveItem; the item menu swaps it with the item's count)
    };
    static_assert(sizeof(CDngStatusData) == 0x8B20);
    static_assert(offsetof(CDngStatusData, atlaKinds) == 0x2078);
    static_assert(offsetof(CDngStatusData, activeItemUses) == 0x8B14);
    static_assert(offsetof(CDngStatusData, thirst) == 0x8AF0);
    static_assert(offsetof(CDngStatusData, waterSteps) == 0x8AE2);
    static_assert(offsetof(CDngStatusData, nextWater) == 0x8AD6);
    static_assert(offsetof(CDngStatusData, eventFlags) == 0x8AA4);
    static_assert(offsetof(CDngStatusData, userWords8A8C) == 0x8A8C);
    static_assert(offsetof(CDngStatusData, userWords8A74) == 0x8A74);
    static_assert(offsetof(CDngStatusData, lifeSteps) == 0x8A68);
    static_assert(offsetof(CDngStatusData, nextLife) == 0x8A5C);
    static_assert(offsetof(CDngStatusData, itemCounts) == 0x443C);
    static_assert(offsetof(CDngStatusData, items) == 0x436E);
    static_assert(offsetof(CDngStatusData, slotCounts) == 0x4368);
    static_assert(offsetof(CDngStatusData, defense) == 0x4348);
    static_assert(offsetof(CDngStatusData, statusTimers) == 0x42E0);
    static_assert(offsetof(CDngStatusData, atlaSlots) == 0x278);
    static_assert(offsetof(CDngStatusData, limitZones) == 0x4210);
    static_assert(offsetof(CDngStatusData, attachStock) == 0x84FC);
    static_assert(offsetof(CDngStatusData, floorKills) == 0x3C98);
    static_assert(offsetof(CDngStatusData, dungeon) == 0x0);
    static_assert(offsetof(CDngStatusData, byte01) == 0x1);
    static_assert(offsetof(CDngStatusData, floor) == 0x2);
    static_assert(offsetof(CDngStatusData, lastFloor) == 0x3);
    static_assert(offsetof(CDngStatusData, chara) == 0x4);
    static_assert(offsetof(CDngStatusData, partySize) == 0x5);
    static_assert(offsetof(CDngStatusData, hpMax) == 0x6);
    static_assert(offsetof(CDngStatusData, hp) == 0x12);
    static_assert(offsetof(CDngStatusData, deepestFloors) == 0x42BF);
    static_assert(offsetof(CDngStatusData, statusErrors) == 0x42C8);
    static_assert(offsetof(CDngStatusData, waterMax) == 0x42EC);
    static_assert(offsetof(CDngStatusData, water) == 0x4304);
    static_assert(offsetof(CDngStatusData, stockFull) == 0x431C);
    static_assert(offsetof(CDngStatusData, gotItemEE) == 0x4320);
    static_assert(offsetof(CDngStatusData, specialSkills) == 0x4324);
    static_assert(offsetof(CDngStatusData, minimapMode) == 0x433C);
    static_assert(offsetof(CDngStatusData, weaponSlots) == 0x4340);
    static_assert(offsetof(CDngStatusData, money) == 0x4346);
    static_assert(offsetof(CDngStatusData, packSize) == 0x4360);
    static_assert(offsetof(CDngStatusData, byte4361) == 0x4361);
    static_assert(offsetof(CDngStatusData, slotItems) == 0x4362);
    static_assert(offsetof(CDngStatusData, charaWeapons) == 0x450C);
    static_assert(offsetof(CDngStatusData, word8B08) == 0x8B08);
    static_assert(offsetof(CDngStatusData, pickUpShown) == 0x8B0C);
    static_assert(offsetof(CDngStatusData, limitZone) == 0x8B10);
    // </view CDngStatusData>

    // <view CDungeonEventData>
    // A dungeon event's slot (CDungeonEventData, 0x40 bytes: CDungeonEventMan's 96 from + 0x1000; an event switched on and off and its switch checked; src/events.cpp): a typed view.
    struct CDungeonEventData
    {
        uint32_t event; // + 0x0: the event it holds (CDungeonEvent *; Set's argument; SearchDataSlotPos reads the event's + 0x2C)
        uint8_t gap004[0xC];
        FVector pos; // + 0x10: the event's place (SetupEvent: its frame's world position; SearchDataSlotPos measures from it)
        FVector rot; // + 0x20: its turn (SetupEvent: 0, the frame's heading by atan2f, 0, then 1.0 or the part's)
        uint32_t word30; // + 0x30: copied from the event's + 0x28 by Set
        uint32_t active; // + 0x34: flag: the event is on (Start sets 1, Stop 0; Set copies it from the event given; CheckSwitch needs it)
        uint32_t used; // + 0x38: flag: the slot holds an event (Set sets 1; CheckSwitch needs it; CDungeonEventMan::SearchDataSlot takes a slot whose event or this is 0)
        uint32_t word3C; // + 0x3C: -1 from Set; MoveChara puts the character there who set the slot's event off (the event's hitKind when it is that character), and skips the slot while the character now is the same
    };
    static_assert(sizeof(CDungeonEventData) == 0x40);
    static_assert(offsetof(CDungeonEventData, used) == 0x38);
    static_assert(offsetof(CDungeonEventData, word3C) == 0x3C);
    static_assert(offsetof(CDungeonEventData, word30) == 0x30);
    static_assert(offsetof(CDungeonEventData, event) == 0x0);
    static_assert(offsetof(CDungeonEventData, active) == 0x34);
    static_assert(offsetof(CDungeonEventData, pos) == 0x10);
    static_assert(offsetof(CDungeonEventData, rot) == 0x20);
    // </view CDungeonEventData>

    // <view CDungeonEvent>
    // A dungeon event (CDungeonEvent, 0x40 bytes: CDungeonEventMan's 64 from + 0x0; a floor definition's marker or hit
    // marker takes a free one (SearchSlot) and fills it; SetupEvent gives each a slot (CDungeonEventData::Set);
    // src/teigi.cpp, src/events.cpp, src/dunmap.cpp).
    struct CDungeonEvent
    {
        char name[0x10]; // + 0x00: the marker's frame name (strcpy from the definition)
        uint32_t frame; // + 0x10: the part's CFrame * (the definition's)
        uint32_t markerFrame; // + 0x14: the frame of that name in it (CFrame::SearchFrame; SetupEvent places the slot at it)
        uint32_t radius; // + 0x18: the reach (float bits; SearchDataSlotPos takes a slot within it)
        uint32_t partsId; // + 0x1C: the part's number (teigiPartsCount when defined; SearchPartsID looks events up by it)
        uint32_t word20; // + 0x20: the marker's first number (a hit marker's: its values[3] as an int): the event MoveChara runs at the slot (btEventInfo.nextEvent; -1 none)
        uint32_t word24; // + 0x24: the marker's third number (0 for a hit marker): set, MoveChara fades out (EdFadeOut 0x78) and leaves for dungeon mode 0x1F4
        uint32_t word28; // + 0x28: the marker's second number (0 for a hit marker); Set copies it to the slot's + 0x30
        uint32_t hitKind; // + 0x2C: -1 for a marker; a hit marker's values[4] as an int (SearchDataSlotPos: a slot whose event has -1 here is taken by distance alone, any other also needs CheckCollisionDataHit)
        uint32_t element; // + 0x30: -1 for a marker; a hit marker's element (values[5]; -2 = the floor's ruby element)
        uint32_t active; // + 0x34: whether it starts on (Set copies it to the slot's)
        uint32_t word38; // + 0x38: the marker's values[7] as an int (a hit marker's): MoveChara copies it to btEventInfo.scriptReload when it starts the event
        uint32_t used; // + 0x3C: flag: the event is defined (1; SearchSlot takes one with 0, SearchPartsID needs it)
    };
    static_assert(sizeof(CDungeonEvent) == 0x40);
    static_assert(offsetof(CDungeonEvent, name) == 0x0);
    static_assert(offsetof(CDungeonEvent, frame) == 0x10);
    static_assert(offsetof(CDungeonEvent, markerFrame) == 0x14);
    static_assert(offsetof(CDungeonEvent, radius) == 0x18);
    static_assert(offsetof(CDungeonEvent, partsId) == 0x1C);
    static_assert(offsetof(CDungeonEvent, word20) == 0x20);
    static_assert(offsetof(CDungeonEvent, word24) == 0x24);
    static_assert(offsetof(CDungeonEvent, word28) == 0x28);
    static_assert(offsetof(CDungeonEvent, hitKind) == 0x2C);
    static_assert(offsetof(CDungeonEvent, element) == 0x30);
    static_assert(offsetof(CDungeonEvent, active) == 0x34);
    static_assert(offsetof(CDungeonEvent, word38) == 0x38);
    static_assert(offsetof(CDungeonEvent, used) == 0x3C);
    // </view CDungeonEvent>

    // <view CDungeonEventMan>
    // The dungeon's event manager (CDungeonEventMan, 0x2800 bytes: its events and their slots; world().dunEventMan
    // points at one of the two, DngEventMan or UraEventMan; src/events.cpp, src/dunmap.cpp).
    struct CDungeonEventMan
    {
        CDungeonEvent events[64]; // + 0x0000: the floor's events (SearchSlot, SearchPartsID)
        CDungeonEventData slots[96]; // + 0x1000: their slots (SearchDataSlot, SearchDataSwitch, SearchDataSlotPos)
    };
    static_assert(sizeof(CDungeonEventMan) == 0x2800);
    static_assert(offsetof(CDungeonEventMan, events) == 0x0);
    static_assert(offsetof(CDungeonEventMan, slots) == 0x1000);
    // DngEventMan, UraEventMan: the dungeon's two event managers (the floor's and the back floor's)
    constexpr uint32_t kDngEventMan = 0x1DF36B0; // in the dun overlay
    inline CDungeonEventMan &dngEventMan(uint8_t *ram) { return *Ptr<CDungeonEventMan>{ram, kDngEventMan}; }
    constexpr uint32_t kUraEventMan = 0x1DF5EB0; // in the dun overlay
    inline CDungeonEventMan &uraEventMan(uint8_t *ram) { return *Ptr<CDungeonEventMan>{ram, kUraEventMan}; }
    // </view CDungeonEventMan>

    // <view CEditArea>
    // The town editor's area (CEditArea: a grid of cells, 0x1C bytes each in rows of 0x1C0 from + 0x28, holding each cell's parts number, ID, extra, code and altitudes, with the grid's size, offset, unit size and grid frame; src/eddebug.cpp, src/editparts.cpp, src/riverchain.cpp): a typed view.
    struct CEditArea
    {
        uint32_t areaId; // + 0x00: the area's ID (SetMapInfo's second argument; GetAreaID)
        uint32_t mapNo; // + 0x04: the map's number (SetMapInfo's first argument; GetMapNo)
        uint32_t width; // + 0x08: the grid's cells across (SetSize; GetWidth; the rows of 0x1C0 bytes)
        uint32_t height; // + 0x0C: the grid's cells down (SetSize; GetHeight; the cells of 0x1C bytes in a row)
        uint32_t offsetX; // + 0x10: the grid's offset, x (float bits; SetOffset, GetOffset; DrawGrid places the grid frame there)
        uint32_t offsetY; // + 0x14: the offset's y (float bits)
        uint32_t offsetZ; // + 0x18: the offset's z (float bits)
        uint8_t gap01C[0x4];
        uint32_t unitSize; // + 0x20: a cell's size (float bits; SetSize; GetUnitSize)
        uint32_t unitAlt; // + 0x24: one altitude step (float bits; SetSize; GetUnitAlt)
        uint8_t gap028[0x2000];
        uint32_t gridFrame; // + 0x2028: the grid's frame (CFrameVu1 *; SetGridFrame; DrawGrid places and draws it, RemakeGrid rebuilds it)
        uint8_t gap202C[0x4];
        uint32_t partsBoxMaxX; // + 0x2030: the box round the cells holding parts, its far corner's x (float bits; + 0x2030..0x203C, then the near corner at + 0x2040..0x204C; MakePartsBox, GetPartsBox copies the 0x20 bytes)
        uint32_t partsBoxMaxY; // + 0x2034: the far corner's y (float bits)
        uint32_t partsBoxMaxZ; // + 0x2038: the far corner's z (float bits)
        uint32_t partsBoxMaxW; // + 0x203C: the far corner's w (1.0)
        uint32_t partsBoxMinX; // + 0x2040: the near corner's x (float bits)
        uint32_t partsBoxMinY; // + 0x2044: the near corner's y (float bits)
        uint32_t partsBoxMinZ; // + 0x2048: the near corner's z (float bits)
        uint32_t partsBoxMinW; // + 0x204C: the near corner's w (1.0)
        uint32_t gridChanged; // + 0x2050: set when parts are set or deleted (SetMapParts, DeleteMapParts; 1 from Clear); DrawGrid then rebuilds the grid and clears it
        uint32_t gridRemakeFrames; // + 0x2054: the frames DrawGrid still rebuilds the grid for (2 on a change, 4 from Clear, counted down; the grid frame is hidden while it runs)
    };
    static_assert(sizeof(CEditArea) == 0x2058);
    static_assert(offsetof(CEditArea, areaId) == 0x0);
    static_assert(offsetof(CEditArea, mapNo) == 0x4);
    static_assert(offsetof(CEditArea, width) == 0x8);
    static_assert(offsetof(CEditArea, height) == 0xC);
    static_assert(offsetof(CEditArea, offsetX) == 0x10);
    static_assert(offsetof(CEditArea, offsetY) == 0x14);
    static_assert(offsetof(CEditArea, offsetZ) == 0x18);
    static_assert(offsetof(CEditArea, unitSize) == 0x20);
    static_assert(offsetof(CEditArea, unitAlt) == 0x24);
    static_assert(offsetof(CEditArea, gridFrame) == 0x2028);
    static_assert(offsetof(CEditArea, partsBoxMaxX) == 0x2030);
    static_assert(offsetof(CEditArea, partsBoxMaxY) == 0x2034);
    static_assert(offsetof(CEditArea, partsBoxMaxZ) == 0x2038);
    static_assert(offsetof(CEditArea, partsBoxMaxW) == 0x203C);
    static_assert(offsetof(CEditArea, partsBoxMinX) == 0x2040);
    static_assert(offsetof(CEditArea, partsBoxMinY) == 0x2044);
    static_assert(offsetof(CEditArea, partsBoxMinZ) == 0x2048);
    static_assert(offsetof(CEditArea, partsBoxMinW) == 0x204C);
    static_assert(offsetof(CEditArea, gridChanged) == 0x2050);
    static_assert(offsetof(CEditArea, gridRemakeFrames) == 0x2054);
    // </view CEditArea>

    // <view CEditGround>
    // The town editor's ground (CEditGround, 0x20960 bytes (CreateEditGround's new): the town being edited, its four edit areas, its map parts and waters; src/editparts.cpp): a typed view.
    struct CEditGround
    {
        uint32_t town; // + 0x00: the town being edited (0 Norune, 1 Matataki, 2 Queens, 3 Muska Lacka, 4 Yellow Drops; picks its request check)
        uint32_t areas[4]; // + 0x04: the edit areas (CEditArea *; MoveEditCursor and SetRoadParts take one by its number)
        uint32_t areaShown[4]; // + 0x14: flags: each edit area is drawn (EditAreaClip)
        uint8_t gap024[0xC];
        CMapParts parts[128]; // + 0x30: the town's map parts (the constructor's __construct_array of 128 CMapParts)
        uint32_t partsInfo; // + 0x15030: the town's parts info (CEditPartsInfo *; 0 by Initialize): Clear passes it to CEditPartsInfo::GetPartsInfo; DeleteMapParts and RequestCheck read it
        uint8_t gap15034[0xECC]; // 0xC bytes, then from + 0x15040 4 CGroundWater of 0x3B0 bytes (the constructor's __construct_array; a CWater at each one's + 0x90)
        uint32_t effectTime; // + 0x15F00: the build effect's frames left (SetBuildEffect: 15; EffectTask counts it down, then clears effectPart)
        uint32_t effectPart; // + 0x15F04: the part the build effect is on (its index in parts; -1 none: Clear, EffectTask)
        uint32_t effectFrom; // + 0x15F08: the build effect's first value (float bits; SetBuildEffect)
        uint32_t effectTo; // + 0x15F0C: the build effect's last value (float bits; SetBuildEffect; EffectTask ends on it)
        uint32_t effectStep; // + 0x15F10: (effectTo - effectFrom) / effectTime (float bits; SetBuildEffect): EffectTask adds it each frame
        uint32_t focusPart; // + 0x15F14: the part in focus (SetFocusParts; -1 none: SetFocusParts and EditLoop clear it)
        uint8_t gap15F18[0x8];
        uint32_t clipX; // + 0x15F20: a point EditAreaClip keeps, x (float bits)
        uint32_t clipY; // + 0x15F24: its y (float bits)
        uint32_t clipZ; // + 0x15F28: its z (float bits)
        uint32_t clipDist; // + 0x15F2C: set by EditAreaClip (1200.0, or -1.0) and EventMode (-1.0); EditAreaClip compares with it
        uint32_t partsTable; // + 0x15F30: a table of CMapParts (0x2A0 bytes each; 0 by Initialize): SetMapParts, YellowRequest, Save and Load index it
        uint32_t riverParts; // + 0x15F34: a table of CMapParts (0x2A0 bytes each; 0 by Initialize): SetRiverParts, SetMapParts and DeleteMapParts use it
        uint32_t roadParts; // + 0x15F38: a table of CMapParts (0x2A0 bytes each; 0 by Initialize): SetRoadParts copies a road part's frames and bounds from it
        uint8_t gap15F3C[0x4];
        CMapParts moreParts[64]; // + 0x15F40: 64 more CMapParts (the constructor's second __construct_array of them)
        uint32_t word20740; // + 0x20740: 0 from Initialize (a loop over one entry)
        uint32_t groundModelState; // + 0x20744: 2 once LoadGroundData has loaded the ground models (0 from the constructor)
        uint32_t word20748; // + 0x20748: 1.0 from the constructor (float bits)
        uint32_t groundModel0; // + 0x2074C: a ground model LoadGroundData loads (LoadMDSFile; 0 for the maps it does not load them for)
        uint32_t groundModel1; // + 0x20750: a second ground model (as groundModel0)
        uint32_t groundModel2; // + 0x20754: a third ground model (as groundModel0)
        uint32_t peoplePoints[128]; // + 0x20758: the event points villagers stand on (EdEventPoint *: LoadPTS adds those of kind 1, peoplePointCount of them; GetPeoplePos walks them; Initialize clears them)
        uint32_t peoplePointCount; // + 0x20958: the points in peoplePoints (0 from Initialize; LoadPTS adds one)
        uint32_t waterOff; // + 0x2095C: set by the script's _DRAW_EDIT_WATER (its argument 0), 0 from Initialize: DrawWater and DrawRipple skip the water while it is set
    };
    static_assert(sizeof(CEditGround) == 0x20960);
    static_assert(offsetof(CEditGround, town) == 0x0);
    static_assert(offsetof(CEditGround, areas) == 0x4);
    static_assert(offsetof(CEditGround, areaShown) == 0x14);
    static_assert(offsetof(CEditGround, parts) == 0x30);
    static_assert(offsetof(CEditGround, moreParts) == 0x15F40);
    static_assert(offsetof(CEditGround, partsInfo) == 0x15030);
    static_assert(offsetof(CEditGround, effectTime) == 0x15F00);
    static_assert(offsetof(CEditGround, effectPart) == 0x15F04);
    static_assert(offsetof(CEditGround, effectFrom) == 0x15F08);
    static_assert(offsetof(CEditGround, effectTo) == 0x15F0C);
    static_assert(offsetof(CEditGround, effectStep) == 0x15F10);
    static_assert(offsetof(CEditGround, focusPart) == 0x15F14);
    static_assert(offsetof(CEditGround, clipX) == 0x15F20);
    static_assert(offsetof(CEditGround, clipY) == 0x15F24);
    static_assert(offsetof(CEditGround, clipZ) == 0x15F28);
    static_assert(offsetof(CEditGround, clipDist) == 0x15F2C);
    static_assert(offsetof(CEditGround, partsTable) == 0x15F30);
    static_assert(offsetof(CEditGround, riverParts) == 0x15F34);
    static_assert(offsetof(CEditGround, roadParts) == 0x15F38);
    static_assert(offsetof(CEditGround, word20740) == 0x20740);
    static_assert(offsetof(CEditGround, groundModelState) == 0x20744);
    static_assert(offsetof(CEditGround, word20748) == 0x20748);
    static_assert(offsetof(CEditGround, groundModel0) == 0x2074C);
    static_assert(offsetof(CEditGround, groundModel1) == 0x20750);
    static_assert(offsetof(CEditGround, groundModel2) == 0x20754);
    static_assert(offsetof(CEditGround, peoplePoints) == 0x20758);
    static_assert(offsetof(CEditGround, peoplePointCount) == 0x20958);
    static_assert(offsetof(CEditGround, waterOff) == 0x2095C);
    // </view CEditGround>

    // <view CEffect>
    // A sprite effect (CEffect: a textured quad or camera-facing sprite that moves, wobbles, scales and fades over its life; 0x100 bytes each in a CEffectGroup; src/effects.cpp, SetEffect in src/runeffect.cpp): a typed view.
    struct CEffect
    {
        uint16_t active; // + 0x00: flag: the effect runs (int16; SetEffect sets 1, Step clears it when the frame passes its life, Draw skips it at 0)
        uint16_t frame; // + 0x02: frames since it started (int16)
        uint16_t life; // + 0x04: the frames it lasts (int16; the parameters' +0x00)
        uint16_t flat; // + 0x06: flag: drawn as a flat quad on the x-z plane, else as a camera-facing sprite (int16; the parameters' +0x10)
        uint32_t width; // + 0x08: the quad's width (float bits; times the scale at +0x80)
        uint32_t height; // + 0x0C: the quad's height (float bits; times the scale at +0x84)
        uint32_t posWaveFlags; // + 0x10: bit 0: the position wobbles by the sine wave at +0x50/+0x60 (the parameters' +0x04)
        uint8_t gap014[0xC];
        uint32_t posX; // + 0x20: the position's x (float bits; a vector at +0x20; the velocity at +0x30 is added each step, the acceleration at +0x40 to the velocity)
        uint32_t posY; // + 0x24: the position's y (float bits)
        uint32_t posZ; // + 0x28: the position's z (float bits)
        uint32_t posW; // + 0x2C: the position's w (float bits, 1.0)
        uint8_t gap030[0x20];
        uint32_t waveAmpX; // + 0x50: the position wave's x amplitude (float bits; a vector at +0x50)
        uint32_t waveAmpY; // + 0x54: the position wave's y amplitude (float bits)
        uint32_t waveAmpZ; // + 0x58: the position wave's z amplitude (float bits)
        uint8_t gap05C[0x4];
        uint32_t waveFreqX; // + 0x60: the position wave's x frequency a frame (float bits; a vector at +0x60)
        uint32_t waveFreqY; // + 0x64: the position wave's y frequency a frame (float bits)
        uint32_t waveFreqZ; // + 0x68: the position wave's z frequency a frame (float bits)
        uint8_t gap06C[0x4];
        uint32_t scaleWaveFlags; // + 0x70: bit 0: the scale wobbles by the sine wave at +0xA0/+0xB0 (the parameters' +0x14)
        uint8_t gap074[0xC];
        uint32_t scaleX; // + 0x80: the width's scale (float bits; 1.0 to start; a pair at +0x80)
        uint32_t scaleY; // + 0x84: the height's scale (float bits; 1.0 to start)
        uint8_t gap088[0x8];
        uint32_t scaleVelX; // + 0x90: added to the width's scale each step (float bits; a pair at +0x90)
        uint32_t scaleVelY; // + 0x94: added to the height's scale each step (float bits)
        uint8_t gap098[0x8];
        uint32_t scaleWaveAmpX; // + 0xA0: the scale wave's width amplitude (float bits; a pair at +0xA0)
        uint32_t scaleWaveAmpY; // + 0xA4: the scale wave's height amplitude (float bits)
        uint8_t gap0A8[0x8];
        uint32_t scaleWaveFreqX; // + 0xB0: the scale wave's width frequency a frame (float bits; a pair at +0xB0)
        uint32_t scaleWaveFreqY; // + 0xB4: the scale wave's height frequency a frame (float bits)
        uint8_t gap0B8[0x8];
        uint32_t fadeMode; // + 0xC0: the fade: 0 constant, 1 fades in to 1 over its life, 2 fades out to 0
        uint32_t alpha; // + 0xC4: the alpha, 0..1 (float bits; clamped; times 128 for the sprite)
        uint32_t alphaStep; // + 0xC8: the alpha's change a step (float bits)
        uint32_t blendFlags; // + 0xCC: the blending (the parameters' +0xB4): non-zero stops z-buffer writes, bit 0 additive, bit 1 subtractive
        uint32_t texture; // + 0xD0: the texture (the parameters' +0xBC; Draw skips the effect at 0)
        uint8_t gap0D4[0xC];
        uint32_t texRectX; // + 0xE0: the texture rectangle's x (a CRect<int> at + 0xE0 given to set3DSprite; zeroed by Initialize; replaced by the animation list entry's + 0x10 each Draw)
        uint32_t texRectY; // + 0xE4: the texture rectangle's y
        uint32_t texRectW; // + 0xE8: the texture rectangle's width
        uint32_t texRectH; // + 0xEC: the texture rectangle's height
        uint32_t animList; // + 0xF0: the texture animation list (the parameters' +0xD0; entries: frame limit, texture at +4, uv rectangle at +0x10, next at +0x20)
        uint32_t animPeriod; // + 0xF4: the animation's period in frames (the frame modulo this picks the list entry)
    };
    static_assert(sizeof(CEffect) == 0xF8);
    static_assert(offsetof(CEffect, active) == 0x0);
    static_assert(offsetof(CEffect, frame) == 0x2);
    static_assert(offsetof(CEffect, life) == 0x4);
    static_assert(offsetof(CEffect, flat) == 0x6);
    static_assert(offsetof(CEffect, width) == 0x8);
    static_assert(offsetof(CEffect, height) == 0xC);
    static_assert(offsetof(CEffect, posWaveFlags) == 0x10);
    static_assert(offsetof(CEffect, posX) == 0x20);
    static_assert(offsetof(CEffect, posY) == 0x24);
    static_assert(offsetof(CEffect, posZ) == 0x28);
    static_assert(offsetof(CEffect, posW) == 0x2C);
    static_assert(offsetof(CEffect, waveAmpX) == 0x50);
    static_assert(offsetof(CEffect, waveAmpY) == 0x54);
    static_assert(offsetof(CEffect, waveAmpZ) == 0x58);
    static_assert(offsetof(CEffect, waveFreqX) == 0x60);
    static_assert(offsetof(CEffect, waveFreqY) == 0x64);
    static_assert(offsetof(CEffect, waveFreqZ) == 0x68);
    static_assert(offsetof(CEffect, scaleWaveFlags) == 0x70);
    static_assert(offsetof(CEffect, scaleX) == 0x80);
    static_assert(offsetof(CEffect, scaleY) == 0x84);
    static_assert(offsetof(CEffect, scaleVelX) == 0x90);
    static_assert(offsetof(CEffect, scaleVelY) == 0x94);
    static_assert(offsetof(CEffect, scaleWaveAmpX) == 0xA0);
    static_assert(offsetof(CEffect, scaleWaveAmpY) == 0xA4);
    static_assert(offsetof(CEffect, scaleWaveFreqX) == 0xB0);
    static_assert(offsetof(CEffect, scaleWaveFreqY) == 0xB4);
    static_assert(offsetof(CEffect, fadeMode) == 0xC0);
    static_assert(offsetof(CEffect, alpha) == 0xC4);
    static_assert(offsetof(CEffect, alphaStep) == 0xC8);
    static_assert(offsetof(CEffect, blendFlags) == 0xCC);
    static_assert(offsetof(CEffect, texture) == 0xD0);
    static_assert(offsetof(CEffect, texRectX) == 0xE0);
    static_assert(offsetof(CEffect, texRectY) == 0xE4);
    static_assert(offsetof(CEffect, texRectW) == 0xE8);
    static_assert(offsetof(CEffect, texRectH) == 0xEC);
    static_assert(offsetof(CEffect, animList) == 0xF0);
    static_assert(offsetof(CEffect, animPeriod) == 0xF4);
    // </view CEffect>

    // <view CEffectGroup>
    // A group of sprite effects (CEffectGroup: its CEffect array and their count; src/effects.cpp): a typed view.
    struct CEffectGroup
    {
        uint32_t effects; // + 0x00: the effects' array (CEffect *, 0x100 bytes each)
        uint32_t count; // + 0x04: the number of effects in the array
    };
    static_assert(sizeof(CEffectGroup) == 0x8);
    static_assert(offsetof(CEffectGroup, effects) == 0x0);
    static_assert(offsetof(CEffectGroup, count) == 0x4);
    // </view CEffectGroup>

    // <view CEffectParam>
    // A particle effect's parameters (Initialize; SetEffect copies them into a CEffect; e.g. EffectSmoke).
    struct CEffectParam
    {
        uint32_t life; // + 0x00: the life in frames (its low half; to the effect's +4: ends the effect and divides the fade)
        uint32_t swayFlags; // + 0x04: to the effect's +0x10; bit 0 sways the position by sine (amplitudes at +0x50, frequencies at +0x60)
        uint32_t width; // + 0x08: the base width (float bits; times the size at +0x70)
        uint32_t height; // + 0x0C: the base height (float bits; times the size at +0x74)
        uint32_t flat; // + 0x10: its half goes to the effect's +6; non-zero draws a flat quad in x/z
        uint32_t sizeSwayFlags; // + 0x14: to the effect's +0x70; bit 0 sways the size by sine (+0x90, +0xA0)
        uint8_t gap018[0x8];
        uint32_t posX; // + 0x20: the position's x (float bits; to the effect's +0x20)
        uint32_t posY; // + 0x24: the position's y (float bits)
        uint32_t posZ; // + 0x28: the position's z (float bits)
        uint32_t posW; // + 0x2C: the position's w (float bits)
        uint32_t velX; // + 0x30: the velocity's x, added to the position each step (float bits; to the effect's +0x30)
        uint32_t velY; // + 0x34: the velocity's y (float bits)
        uint32_t velZ; // + 0x38: the velocity's z (float bits)
        uint8_t gap03C[0x4];
        uint32_t accelX; // + 0x40: the acceleration's x, added to the velocity each step (float bits; to the effect's +0x40)
        uint32_t accelY; // + 0x44: the acceleration's y (float bits)
        uint32_t accelZ; // + 0x48: the acceleration's z (float bits)
        uint8_t gap04C[0x4];
        uint32_t waveAmpX; // + 0x50: the position sway's x amplitude (float bits; to the effect's +0x50)
        uint32_t waveAmpY; // + 0x54: the position sway's y amplitude (float bits)
        uint32_t waveAmpZ; // + 0x58: the position sway's z amplitude (float bits)
        uint8_t gap05C[0x4];
        uint32_t waveFreqX; // + 0x60: the position sway's x frequency a frame (float bits; to the effect's +0x60)
        uint32_t waveFreqY; // + 0x64: the position sway's y frequency a frame (float bits)
        uint32_t waveFreqZ; // + 0x68: the position sway's z frequency a frame (float bits)
        uint8_t gap06C[0x4];
        uint32_t sizeX; // + 0x70: the width's scale (float bits; 1.0 by default; to the effect's +0x80)
        uint32_t sizeY; // + 0x74: the height's scale (float bits; 1.0 by default)
        uint8_t gap078[0x8];
        uint32_t scaleVelX; // + 0x80: added to the width's scale each step (float bits; to the effect's +0x90)
        uint32_t scaleVelY; // + 0x84: added to the height's scale each step (float bits)
        uint8_t gap088[0x8];
        uint32_t scaleWaveAmpX; // + 0x90: the size sway's width amplitude (float bits; to the effect's +0xA0)
        uint32_t scaleWaveAmpY; // + 0x94: the size sway's height amplitude (float bits)
        uint8_t gap098[0x8];
        uint32_t scaleWaveFreqX; // + 0xA0: the size sway's width frequency a frame (float bits; to the effect's +0xB0)
        uint32_t scaleWaveFreqY; // + 0xA4: the size sway's height frequency a frame (float bits)
        uint8_t gap0A8[0x8];
        uint32_t fadeMode; // + 0xB0: 0 constant, 1 fades up to 1.0, 2 fades down to 0, over the life
        uint32_t blend; // + 0xB4: to the effect's +0xCC; non-zero sets the GS ZBUF and ALPHA registers
        uint32_t alpha; // + 0xB8: the starting alpha (float bits; 1.0 by default)
        uint32_t texture; // + 0xBC: the texture
        uint32_t texU; // + 0xC0: the texture window's u (to the effect with the rest of the window)
        uint32_t texV; // + 0xC4: the window's v
        uint32_t texW; // + 0xC8: the window's width
        uint32_t texH; // + 0xCC: the window's height
        uint32_t texAnime; // + 0xD0: a texture frame list: entries {limit, texture, window at +0x10, next at +0x20}
        uint32_t texAnimeLoop; // + 0xD4: the frame list's loop length (the age is taken mod it)
    };
    static_assert(sizeof(CEffectParam) == 0xD8);
    static_assert(offsetof(CEffectParam, life) == 0x0);
    static_assert(offsetof(CEffectParam, swayFlags) == 0x4);
    static_assert(offsetof(CEffectParam, width) == 0x8);
    static_assert(offsetof(CEffectParam, height) == 0xC);
    static_assert(offsetof(CEffectParam, flat) == 0x10);
    static_assert(offsetof(CEffectParam, sizeSwayFlags) == 0x14);
    static_assert(offsetof(CEffectParam, posX) == 0x20);
    static_assert(offsetof(CEffectParam, posY) == 0x24);
    static_assert(offsetof(CEffectParam, posZ) == 0x28);
    static_assert(offsetof(CEffectParam, posW) == 0x2C);
    static_assert(offsetof(CEffectParam, velX) == 0x30);
    static_assert(offsetof(CEffectParam, velY) == 0x34);
    static_assert(offsetof(CEffectParam, velZ) == 0x38);
    static_assert(offsetof(CEffectParam, accelX) == 0x40);
    static_assert(offsetof(CEffectParam, accelY) == 0x44);
    static_assert(offsetof(CEffectParam, accelZ) == 0x48);
    static_assert(offsetof(CEffectParam, waveAmpX) == 0x50);
    static_assert(offsetof(CEffectParam, waveAmpY) == 0x54);
    static_assert(offsetof(CEffectParam, waveAmpZ) == 0x58);
    static_assert(offsetof(CEffectParam, waveFreqX) == 0x60);
    static_assert(offsetof(CEffectParam, waveFreqY) == 0x64);
    static_assert(offsetof(CEffectParam, waveFreqZ) == 0x68);
    static_assert(offsetof(CEffectParam, sizeX) == 0x70);
    static_assert(offsetof(CEffectParam, sizeY) == 0x74);
    static_assert(offsetof(CEffectParam, scaleVelX) == 0x80);
    static_assert(offsetof(CEffectParam, scaleVelY) == 0x84);
    static_assert(offsetof(CEffectParam, scaleWaveAmpX) == 0x90);
    static_assert(offsetof(CEffectParam, scaleWaveAmpY) == 0x94);
    static_assert(offsetof(CEffectParam, scaleWaveFreqX) == 0xA0);
    static_assert(offsetof(CEffectParam, scaleWaveFreqY) == 0xA4);
    static_assert(offsetof(CEffectParam, fadeMode) == 0xB0);
    static_assert(offsetof(CEffectParam, blend) == 0xB4);
    static_assert(offsetof(CEffectParam, alpha) == 0xB8);
    static_assert(offsetof(CEffectParam, texture) == 0xBC);
    static_assert(offsetof(CEffectParam, texU) == 0xC0);
    static_assert(offsetof(CEffectParam, texV) == 0xC4);
    static_assert(offsetof(CEffectParam, texW) == 0xC8);
    static_assert(offsetof(CEffectParam, texH) == 0xCC);
    static_assert(offsetof(CEffectParam, texAnime) == 0xD0);
    static_assert(offsetof(CEffectParam, texAnimeLoop) == 0xD4);
    // </view CEffectParam>

    // <view CFireOmni>
    // A fire's flame sprite drawn from a blended, scrolled fire texture.
    struct CFireOmni
    {
        uint32_t word00; // + 0x00: zeroed by the constructor; used by __ct
        uint32_t rasterPhase; // + 0x04: RasterStep adds a random 0..2 and wraps at 8.0 (float bits); given to blendTextuerTest
        uint32_t scroll; // + 0x08: +1.0 per step, wraps at 128.0 (float bits); the y offset in FireCreate's blend
        uint32_t flameFrame; // + 0x0C: the flame's cell (float bits; 15.0 at construction, counts down by gp-0x7E2C, back to gp-0x7E18 at 0); int & 3 picks the column, >> 2 the row of 64-pixel cells
        uint32_t flickerW; // + 0x10: the width's flicker, 1.0 plus a random amount (float bits; renewed every 5 draws)
        uint32_t flickerH; // + 0x14: the height's flicker, 1.0 plus a random amount (float bits; renewed every 5 draws)
        uint16_t seed; // + 0x18: FireStep sets a random 0..60000; DrawFire calls srand with it
        uint8_t gap01A[0x2];
        uint32_t drawCount; // + 0x1C: counts draws; at 5 the flicker is renewed (random 0..3 at construction)
        uint32_t posX; // + 0x20: the fire's x (float bits)
        uint32_t posY; // + 0x24: the fire's y (float bits; raised when drawn)
        uint32_t posZ; // + 0x28: the fire's z (float bits)
        uint8_t gap02C[0x4];
        uint32_t texSet; // + 0x30: 1 after SetTexture
        uint32_t texture0; // + 0x34: the first texture (looked up by name in DrawFire when 0)
        uint32_t texture1; // + 0x38: the second texture (looked up by name in DrawFire when 0)
    };
    static_assert(sizeof(CFireOmni) == 0x3C);
    static_assert(offsetof(CFireOmni, word00) == 0x0);
    static_assert(offsetof(CFireOmni, rasterPhase) == 0x4);
    static_assert(offsetof(CFireOmni, scroll) == 0x8);
    static_assert(offsetof(CFireOmni, flameFrame) == 0xC);
    static_assert(offsetof(CFireOmni, flickerW) == 0x10);
    static_assert(offsetof(CFireOmni, flickerH) == 0x14);
    static_assert(offsetof(CFireOmni, seed) == 0x18);
    static_assert(offsetof(CFireOmni, drawCount) == 0x1C);
    static_assert(offsetof(CFireOmni, posX) == 0x20);
    static_assert(offsetof(CFireOmni, posY) == 0x24);
    static_assert(offsetof(CFireOmni, posZ) == 0x28);
    static_assert(offsetof(CFireOmni, texSet) == 0x30);
    static_assert(offsetof(CFireOmni, texture0) == 0x34);
    static_assert(offsetof(CFireOmni, texture1) == 0x38);
    // </view CFireOmni>

    // <view CFish>
    // A fish of the fishing ponds (CFish: its kind's record, size, state toward the food and hook, and two CCharacter models at + 0xA0 and + 0x1250; six made by FishingLoadFish; src/fishing.cpp): a typed view.
    struct CFish
    {
        uint32_t kind; // + 0x00: the fish's kind (0..17, LoadFish; -1 from Initialize = none: Step and Draw skip it)
        uint32_t baseSize; // + 0x04: the kind record's first float (the 0x48 bytes from + 4 are copied from the kinds table at 0x296050): the size the second model's scale is divided by
        uint32_t minSize; // + 0x08: the kind's smallest size (float bits; SetScale draws the size from it, GetFP)
        uint32_t maxSize; // + 0x0C: the kind's largest size (float bits; SetScale clamps the size to it, GetFP)
        uint32_t minFP; // + 0x10: the kind's FP at the smallest size (int; GetFP)
        uint32_t maxFP; // + 0x14: the kind's FP at the largest size (int; GetFP scales between the two by the size)
        uint8_t gap018[0x34];
        uint32_t moveMode; // + 0x4C: the fish's movement (-1 at first; 0 still, 1 swimming, drawn by rand; 10 angled, 11 battle): picks the motion (0: motion 6, 1: 0, 2: 1)
        uint32_t state; // + 0x50: the fish's state toward the food (-1 free; 6 going to the food, 7 at the food, 8 hooked, 9 leaving; 10 angled, 11 battle)
        uint32_t moveTimer; // + 0x54: the frames until the next movement is drawn (GetActCnt, + 30 when swimming; Step counts it down)
        uint32_t stateTimer; // + 0x58: the frames until the state is checked again (GetActCnt2; halved on leaving the food, doubled when hooked; Step counts it down)
        uint32_t useSecondModel; // + 0x5C: set (FishingAngleFish, FishingBattleToAngleFish): Draw and Step use the second model (+ 0x1250), else the first (+ 0xA0)
        uint32_t size; // + 0x60: the fish's size (float bits; 10.0 from Initialize, drawn by SetScale; FishingGetAngleFishSize gives it x 10)
        uint32_t secondModelScale; // + 0x64: the second model's scale (float bits: the size / baseSize)
        uint32_t firstModelScale; // + 0x68: the first model's scale (float bits: the size / 25.0)
        uint8_t gap06C[0x4];
        uint32_t targetRotX; // + 0x70: the target rotation's x (float bits; only cleared by Initialize)
        uint32_t targetRotY; // + 0x74: the target rotation's y: the heading the fish turns to (float bits; random, or toward or away from the food)
        uint32_t targetRotZ; // + 0x78: the target rotation's z (float bits; only cleared by Initialize)
        uint8_t gap07C[0x4];
        uint32_t targetSpeed; // + 0x80: the speed the fish speeds up or slows down to (float bits; 0 when still or at the food)
        uint32_t speed; // + 0x84: the fish's speed (float bits): moved toward targetSpeed each Step, the position moved by it along the heading
        uint32_t foodKind; // + 0x88: the food's kind (SetFoodPos; negative = none): picks the kind record's appetite float at + 0x18 + 4 x kind
        uint32_t foodRange; // + 0x8C: the food's reach (float bits; SetFoodPos; -1.0 from Initialize = none): FindFood needs the fish within it
        uint32_t foodPosX; // + 0x90: the food's position's x (float bits; SetFoodPos copies the vector here)
        uint8_t gap094[0x4];
        uint32_t foodPosZ; // + 0x98: the food's position's z (float bits)
        uint8_t gap09C[0xA4];
        uint32_t firstModelVtable; // + 0x140: the first model's (the CCharacter at + 0xA0) vtable pointer (CCharacter's, 0x2A12B0), set by the constructor
        uint8_t gap144[0x18];
        uint32_t firstModelFrame; // + 0x15C: the first model's root frame (its CCharacter + 0xBC; SetReference, DeleteReference)
        uint8_t gap160[0xBA0];
        uint32_t firstModelMotionOverride; // + 0xD00: the first model's motion override (its CCharacter + 0xC60; SetMotion sets -1.0)
        uint32_t firstModelMotionFlags; // + 0xD04: the first model's motion flags (its CCharacter + 0xC64; SetMotion's second argument)
        uint32_t firstModelMotionNo; // + 0xD08: the first model's motion number (its CCharacter + 0xC68; SetMotion's first argument)
        uint8_t gapD0C[0x5E4];
        uint32_t secondModelVtable; // + 0x12F0: the second model's (the CCharacter at + 0x1250) vtable pointer (CCharacter's, 0x2A12B0), set by the constructor
        uint8_t gap12F4[0x18];
        uint32_t secondModelFrame; // + 0x130C: the second model's root frame (its CCharacter + 0xBC; SetReference, DeleteReference)
        uint8_t gap1310[0xBA0];
        uint32_t secondModelMotionOverride; // + 0x1EB0: the second model's motion override (its CCharacter + 0xC60; SetMotion sets -1.0)
        uint32_t secondModelMotionFlags; // + 0x1EB4: the second model's motion flags (its CCharacter + 0xC64; SetMotion's second argument)
        uint32_t secondModelMotionNo; // + 0x1EB8: the second model's motion number (its CCharacter + 0xC68; SetMotion's first argument)
        uint8_t gap1EBC[0x544];
        uint32_t cpoly; // + 0x2400: the collision polygons (CCPoly *, SetCPoly; 0 = none): Step keeps the fish off them (PickUpNearPoly, CheckHit, CheckWidth)
        uint32_t cpolyCount; // + 0x2404: the collision polygons' count (SetCPoly's int)
        uint8_t gap2408[0x8]; // (to the object's end: FishingLoadFish's new[] makes six 0x2410 apart)
    };
    static_assert(sizeof(CFish) == 0x2410);
    static_assert(offsetof(CFish, kind) == 0x0);
    static_assert(offsetof(CFish, baseSize) == 0x4);
    static_assert(offsetof(CFish, minSize) == 0x8);
    static_assert(offsetof(CFish, maxSize) == 0xC);
    static_assert(offsetof(CFish, minFP) == 0x10);
    static_assert(offsetof(CFish, maxFP) == 0x14);
    static_assert(offsetof(CFish, moveMode) == 0x4C);
    static_assert(offsetof(CFish, state) == 0x50);
    static_assert(offsetof(CFish, moveTimer) == 0x54);
    static_assert(offsetof(CFish, stateTimer) == 0x58);
    static_assert(offsetof(CFish, useSecondModel) == 0x5C);
    static_assert(offsetof(CFish, size) == 0x60);
    static_assert(offsetof(CFish, secondModelScale) == 0x64);
    static_assert(offsetof(CFish, firstModelScale) == 0x68);
    static_assert(offsetof(CFish, targetRotX) == 0x70);
    static_assert(offsetof(CFish, targetRotY) == 0x74);
    static_assert(offsetof(CFish, targetRotZ) == 0x78);
    static_assert(offsetof(CFish, targetSpeed) == 0x80);
    static_assert(offsetof(CFish, speed) == 0x84);
    static_assert(offsetof(CFish, foodKind) == 0x88);
    static_assert(offsetof(CFish, foodRange) == 0x8C);
    static_assert(offsetof(CFish, foodPosX) == 0x90);
    static_assert(offsetof(CFish, foodPosZ) == 0x98);
    static_assert(offsetof(CFish, firstModelVtable) == 0x140);
    static_assert(offsetof(CFish, firstModelFrame) == 0x15C);
    static_assert(offsetof(CFish, firstModelMotionOverride) == 0xD00);
    static_assert(offsetof(CFish, firstModelMotionFlags) == 0xD04);
    static_assert(offsetof(CFish, firstModelMotionNo) == 0xD08);
    static_assert(offsetof(CFish, secondModelVtable) == 0x12F0);
    static_assert(offsetof(CFish, secondModelFrame) == 0x130C);
    static_assert(offsetof(CFish, secondModelMotionOverride) == 0x1EB0);
    static_assert(offsetof(CFish, secondModelMotionFlags) == 0x1EB4);
    static_assert(offsetof(CFish, secondModelMotionNo) == 0x1EB8);
    static_assert(offsetof(CFish, cpoly) == 0x2400);
    static_assert(offsetof(CFish, cpolyCount) == 0x2404);
    // </view CFish>

    // <view FrameAttributes>
    // A frame's drawing attributes, which CFrame::SetAttr copies into the frame's + 0xB0 block (whole, 0x60 bytes, with mask 0; else member by member by mask bit).
    struct FrameAttributes
    {
        uint16_t drawFlags; // + 0x00: the frame's draw flags (to its + 0xB0, mask 0x1; 1 from Initialize): CFrameVu1::DrawVu1 draws nothing (returns 0) when bit 0 is clear and bit 1 set (CommandFRAME sets 2 on the cloth's frame), and tests the box (+ 0x30) only while it is nonzero; CheckEditEffect takes the frame as on with bit 0
        uint8_t gap002[0x2];
        uint32_t attrFloat; // + 0x04: a float (float bits; to the frame's + 0xB4, mask 0x2; 0 from Initialize, 150.0 from SetFrameAttr): CFrameVu1::DrawVu1 copies it to the RenderInfo's + 0x31C
        uint8_t scissor; // + 0x08: the scissor flag (a signed byte; to the frame's + 0xB8, mask 0x4; 0 from Initialize, 1 from SetFrameAttr, 0 for a name with the N letter; MainChara_Effect sets 1 for the second model): positive, CFrameVu1::DrawVu1 sets the RenderInfo's scissor when its box test asks for it
        uint8_t byte09; // + 0x09: to the frame's + 0xB9 (mask 0x8; 0 from Initialize); used by SetAttr
        uint8_t visualDirty; // + 0x0A: to the frame's + 0xBA (mask 0x10; 0 from Initialize): set to 1 after the visual's vertex colours are rewritten (SkyColor, EdSetLightParam, RemakeGrid on the edit area's grid frame): CFrameVu1::DrawVu1 then calls the visual's vtable + 0x14 entry and clears it
        uint8_t renderBit; // + 0x0B: to the frame's + 0xBB (mask 0x20; 0 from Initialize): nonzero, CFrameVu1::DrawVu1 sets the RenderInfo's drawFlags bit 4
        uint8_t renderByte; // + 0x0C: to the frame's + 0xBC (mask 0x40; 0 from Initialize): CFrameVu1::DrawVu1 copies it to the RenderInfo's + 0x324
        uint8_t byte0D; // + 0x0D: to the frame's + 0xBD (mask 0x80; 0 from Initialize); used by SetAttr
        uint8_t gap00E[0x2];
        uint32_t word10; // + 0x10: to the frame's + 0xC0 (mask 0x100; 0 from Initialize); used by SetAttr
        uint8_t ownLight; // + 0x14: to the frame's + 0xC4 (mask 0x200; 0 from Initialize; the town editor sets 1 for its name mark, arrow and point cursor models): nonzero (or + 0x31 set), CFrameVu1::DrawVu1 clears the light matrix and lights the frame by the ambient alone: its own colour (+ 0x20) unless + 0x31 is set
        uint8_t gap015[0xB];
        uint32_t ambientR; // + 0x20: the frame's own ambient colour's r (float bits; a vector with + 0x24, + 0x28): with ownLight set and lightsToAmbient clear, CFrameVu1::DrawVu1 lights the frame by it alone
        uint32_t ambientG; // + 0x24: the own ambient colour's g (float bits)
        uint32_t ambientB; // + 0x28: the own ambient colour's b (float bits)
        uint32_t ambientA; // + 0x2C: the own ambient colour's fourth (float bits; SetFrameAttr sets 128.0 with r, g and b)
        uint8_t boxTest; // + 0x30: to the frame's + 0xE0 (copied with the whole block): while it and drawFlags are set, CFrameVu1::DrawVu1 projects the 8 corners of the frame's box and checks them against the screen, which decides the frame's scissoring and whether it is drawn; DrawGrid clears it on the grid frame in the frames the grid is remade and sets 1 otherwise
        uint8_t lightsToAmbient; // + 0x31: to the frame's + 0xE1: nonzero, CFrameVu1::DrawVu1 clears the light matrix and adds the first light's colour (scaled) to the scene's ambient instead
        uint8_t gap032[0x1E];
        uint16_t alphaRef; // + 0x50: the alpha test's reference (to the frame's + 0x100, mask 0x800; 0xFFFF from Initialize): 0 or more, CFrameVu1::DrawVu1 puts its low byte in the GS TEST register's AREF
        uint16_t blend; // + 0x52: the blending (to the frame's + 0x102, mask 0x8000; 0 from Initialize): positive, CFrameVu1::DrawVu1 adds the frame's colour (the GS ALPHA register's Cs x As + Cd), negative subtracts it ((0 - Cs) x As + Cd); 0 the usual
        uint8_t zWrite; // + 0x54: to the frame's + 0x104 (mask 0x1000; 1 from Initialize): positive, CFrameVu1::DrawVu1 lets the frame write depth (the GS ZBUF register's ZMSK clear), else not
        uint8_t zAlways; // + 0x55: to the frame's + 0x105 (mask 0x10000; 0 from Initialize): nonzero, CFrameVu1::DrawVu1 makes the GS TEST register's depth test always pass
        uint16_t renderAttr; // + 0x56: to the frame's + 0x106 (mask 0x2000; 0 from Initialize): CFrameVu1::DrawVu1 copies it to the RenderInfo's frameAttrM
        uint16_t billboard; // + 0x58: the billboard flags (to the frame's + 0x108, mask 0x4000; 0 from Initialize): nonzero, CFrameVu1::DrawVu1 turns the frame's matrix toward the camera, keeping its scale, bits 1 and 2 picking how; EdDrawSysCursor sets 2 on the point cursor's model
        uint8_t gap05A[0x6];
    };
    static_assert(sizeof(FrameAttributes) == 0x60);
    static_assert(offsetof(FrameAttributes, ambientA) == 0x2C);
    static_assert(offsetof(FrameAttributes, lightsToAmbient) == 0x31);
    static_assert(offsetof(FrameAttributes, ambientB) == 0x28);
    static_assert(offsetof(FrameAttributes, ambientG) == 0x24);
    static_assert(offsetof(FrameAttributes, ambientR) == 0x20);
    static_assert(offsetof(FrameAttributes, drawFlags) == 0x0);
    static_assert(offsetof(FrameAttributes, attrFloat) == 0x4);
    static_assert(offsetof(FrameAttributes, scissor) == 0x8);
    static_assert(offsetof(FrameAttributes, byte09) == 0x9);
    static_assert(offsetof(FrameAttributes, visualDirty) == 0xA);
    static_assert(offsetof(FrameAttributes, renderBit) == 0xB);
    static_assert(offsetof(FrameAttributes, renderByte) == 0xC);
    static_assert(offsetof(FrameAttributes, byte0D) == 0xD);
    static_assert(offsetof(FrameAttributes, word10) == 0x10);
    static_assert(offsetof(FrameAttributes, ownLight) == 0x14);
    static_assert(offsetof(FrameAttributes, boxTest) == 0x30);
    static_assert(offsetof(FrameAttributes, alphaRef) == 0x50);
    static_assert(offsetof(FrameAttributes, blend) == 0x52);
    static_assert(offsetof(FrameAttributes, zWrite) == 0x54);
    static_assert(offsetof(FrameAttributes, zAlways) == 0x55);
    static_assert(offsetof(FrameAttributes, renderAttr) == 0x56);
    static_assert(offsetof(FrameAttributes, billboard) == 0x58);
    // </view FrameAttributes>

    // <view CFrame>
    // The game's 3D frames (CFrame: a model's node, its collision, bounding box, name, parent, children and brother, its world, inverse and local matrices, scale, position and rotation; src/frame.cpp): a typed view.
    struct CFrame
    {
        uint32_t collisionFlags; // + 0x00: the frame's collision flags (1 from Initialize): PickUpNearPoly gathers its own polygons with bit 0 (and a collision at + 4), skips its children with bit 1 or 2, and does nothing when it is 4
        uint32_t collision; // + 0x04: the frame's collision (CCollision *; SetCollision; 0 from Initialize; PickUpNearPoly gathers its polygons)
        uint8_t gap008[0x8];
        uint32_t boxAX; // + 0x10: the bounding box's first corner, x (float bits; x, y, z at + 0x10..0x18, the other corner at + 0x20..0x28; 0 from Initialize; GetBoundBox, ScaleBoundBox)
        uint32_t boxAY; // + 0x14: the bounding box's first corner, y (float bits)
        uint32_t boxAZ; // + 0x18: the bounding box's first corner, z (float bits)
        uint8_t gap01C[0x4];
        uint32_t boxBX; // + 0x20: the bounding box's other corner, x (float bits)
        uint32_t boxBY; // + 0x24: the bounding box's other corner, y (float bits)
        uint32_t boxBZ; // + 0x28: the bounding box's other corner, z (float bits)
        uint8_t gap02C[0x84];
        FrameAttributes attr; // + 0xB0: the drawing attributes (SetAttr copies them in, whole or by mask)
        uint32_t parent; // + 0x110: the parent frame (CFrame *; SetParent, which then makes this its child; SetReference points it at a frame with + 0x114 set; 0 from Initialize and __as)
        uint32_t isReference; // + 0x114: 1 when + 0x110 is a reference (SetReference), not a parent: GetLWMatrix then rebuilds the matrix each time (0 from Initialize, DeleteReference)
        uint8_t name; // + 0x118: the frame's name's first byte (a C string from + 0x118, which SearchFrame compares; Initialize empties it)
        uint8_t gap119[0x1F];
        uint32_t child; // + 0x138: the first child (CFrame *; SetChild; the others chained by their + 0x13C; 0 from Initialize and __as)
        uint32_t brother; // + 0x13C: the next brother (CFrame *; SetBrother; 0 from Initialize and __as)
        uint32_t word140; // + 0x140: used by Initialize (cleared)
        uint8_t gap144[0xBC];
        uint32_t motionPosX; // + 0x200: x of the place a motion's translation keys give it (float bits; MotionProc: a key's, or two keys' blend; the matrix redone after)
        uint32_t motionPosY; // + 0x204: its y (float bits)
        uint32_t motionPosZ; // + 0x208: its z (float bits)
        uint8_t gap20C[0x4];
        uint32_t scaleX; // + 0x210: the scale's x (float bits; 1.0 from Initialize; SetScale)
        uint32_t scaleY; // + 0x214: the scale's y (float bits; 1.0 from Initialize)
        uint32_t scaleZ; // + 0x218: the scale's z (float bits; 1.0 from Initialize)
        uint32_t scaleW; // + 0x21C: the scale's fourth value (float bits; 1.0 from Initialize)
        uint32_t posX; // + 0x220: the position's x (float bits; 0 from Initialize; SetPosition)
        uint32_t posY; // + 0x224: the position's y (float bits)
        uint32_t posZ; // + 0x228: the position's z (float bits)
        uint32_t posW; // + 0x22C: the position's fourth value (0 from Initialize)
        uint32_t rotX; // + 0x230: the rotation's x, an Euler angle (float bits, radians as sceVu0RotMatrixX takes it; SetRotation; 0 from Initialize)
        uint32_t rotY; // + 0x234: the rotation's y (float bits; GetLWMatrix's sceVu0RotMatrixY)
        uint32_t rotZ; // + 0x238: the rotation's z (float bits; GetLWMatrix's sceVu0RotMatrixZ)
        uint32_t word23C; // + 0x23C: used by Initialize (cleared; SetRotation clears it too)
        uint32_t matrixValid; // + 0x240: set while the world matrix (+ 0x150) is up to date; cleared when the transform changes (the setters, SetTransMatrix), for a frame's children by GetLWMatrix, and by Initialize and __as
        uint32_t noRotation; // + 0x244: while set GetRotation gives zeros (1 from Initialize; cleared by SetRotation and __as)
        uint32_t rotType; // + 0x248: SetRotType's type (0 from Initialize): bit 0 GetLWMatrix turns by the rotation (+ 0x230; also set when the rotation changes), bit 1 the translation set apart and the position added after the turn
        uint32_t touched; // + 0x24C: set by SetPosition and SetRotation (0 from Initialize): GetLWMatrix rebuilds the local matrix from the scale, rotation and position while it is set
        uint32_t vtable; // + 0x250: the vtable pointer (CFrame's, 0x2A1130), set by the constructor
    };
    static_assert(sizeof(CFrame) == 0x254);
    static_assert(offsetof(CFrame, attr) == 0xB0);
    static_assert(offsetof(CFrame, collisionFlags) == 0x0);
    static_assert(offsetof(CFrame, collision) == 0x4);
    static_assert(offsetof(CFrame, boxAX) == 0x10);
    static_assert(offsetof(CFrame, boxAY) == 0x14);
    static_assert(offsetof(CFrame, boxAZ) == 0x18);
    static_assert(offsetof(CFrame, boxBX) == 0x20);
    static_assert(offsetof(CFrame, boxBY) == 0x24);
    static_assert(offsetof(CFrame, boxBZ) == 0x28);
    static_assert(offsetof(CFrame, parent) == 0x110);
    static_assert(offsetof(CFrame, isReference) == 0x114);
    static_assert(offsetof(CFrame, name) == 0x118);
    static_assert(offsetof(CFrame, child) == 0x138);
    static_assert(offsetof(CFrame, brother) == 0x13C);
    static_assert(offsetof(CFrame, word140) == 0x140);
    static_assert(offsetof(CFrame, motionPosX) == 0x200);
    static_assert(offsetof(CFrame, motionPosY) == 0x204);
    static_assert(offsetof(CFrame, motionPosZ) == 0x208);
    static_assert(offsetof(CFrame, scaleX) == 0x210);
    static_assert(offsetof(CFrame, scaleY) == 0x214);
    static_assert(offsetof(CFrame, scaleZ) == 0x218);
    static_assert(offsetof(CFrame, scaleW) == 0x21C);
    static_assert(offsetof(CFrame, posX) == 0x220);
    static_assert(offsetof(CFrame, posY) == 0x224);
    static_assert(offsetof(CFrame, posZ) == 0x228);
    static_assert(offsetof(CFrame, posW) == 0x22C);
    static_assert(offsetof(CFrame, rotX) == 0x230);
    static_assert(offsetof(CFrame, rotY) == 0x234);
    static_assert(offsetof(CFrame, rotZ) == 0x238);
    static_assert(offsetof(CFrame, word23C) == 0x23C);
    static_assert(offsetof(CFrame, matrixValid) == 0x240);
    static_assert(offsetof(CFrame, noRotation) == 0x244);
    static_assert(offsetof(CFrame, rotType) == 0x248);
    static_assert(offsetof(CFrame, touched) == 0x24C);
    static_assert(offsetof(CFrame, vtable) == 0x250);
    // </view CFrame>

    // <view CFrameVu1>
    // A frame drawn through VU1 (CFrameVu1, 0x270 bytes (InitBee and DrawBee step through an array of them 0x270 apart): a CFrame, 0x254 bytes, with its CVisualVu1 visual at + 0x260; src/frame.cpp): a typed view.
    struct CFrameVu1
    {
        CFrame frame; // + 0x00: the CFrame it is (its vtable CFrameVu1's, 0x2A1150; DrawVu1 calls its + 8 entry)
        uint8_t gap254[0xC];
        uint32_t visual; // + 0x260: the frame's visual (CVisualVu1 *; GetVisual, SetVisual; copied by __as; DrawVu1 draws through it)
        uint8_t gap264[0xC];
    };
    static_assert(sizeof(CFrameVu1) == 0x270);
    static_assert(offsetof(CFrameVu1, frame) == 0x0);
    static_assert(offsetof(CFrameVu1, visual) == 0x260);
    // </view CFrameVu1>

    // <view PadStatus>
    // A controller's state read each frame (read_pad, pad_button_read): its buttons, its sticks, the pad's set-up step and its motors' alignment (CGamePad + 0x4 and + 0x50).
    struct PadStatus
    {
        uint32_t buttons; // + 0x00: the buttons down (scePadRead's bytes 2 and 3, active low, inverted); 0 when nothing is read
        uint32_t leftY; // + 0x04: the left stick's y (raw 0..255; 0x80, centred, when nothing is read or the pad is digital)
        uint32_t leftX; // + 0x08: the left stick's x (raw 0..255; 0x80 when nothing is read)
        uint32_t rightY; // + 0x0C: the right stick's y (raw 0..255; 0x80 when nothing is read)
        uint32_t rightX; // + 0x10: the right stick's x (raw 0..255; 0x80 when nothing is read)
        uint32_t phase; // + 0x14: read_pad's setup step: 0 when scePadGetState answers 0 (no pad), stepped up one by one through scePadSetMainMode and scePadInfoAct, 0x28, 0x47 and 0x63 its special values (0x63 when the mode is set up; read_pad reads the buttons at 0x47)
        uint32_t padState; // + 0x18: scePadGetState's answer (0: no pad; read_pad waits for 6, stable)
        uint32_t padId; // + 0x1C: scePadInfoMode's answer (the pad's kind, which read_pad compares to its known ids)
        uint32_t readMode; // + 0x20: pad_button_read's answer this frame (the pad's mode, 0 when nothing was read; 4, digital: read_pad centres the sticks)
        uint32_t lastReadMode; // + 0x24: the last nonzero readMode: when a new one differs, read_pad clears it and phase (the pad set up again)
        uint8_t motors[2]; // + 0x28: the motors' levels (scePadSetActDirect's data from here, 6 bytes: the small motor 0 or 1, the big one 0..255; SetVibration sets them, Step zeroes one when its time is up or vibration is off)
        uint8_t gap02A[0x4];
        uint8_t actAlign0; // + 0x2E: the first byte of the motors' alignment given to scePadSetActAlign (0; the bytes after the second are 0xFF)
        uint8_t actAlign1; // + 0x2F: the second byte of the motors' alignment given to scePadSetActAlign (1)
        uint8_t gap030[0x4];
        uint32_t motorTimers[2]; // + 0x34: the motors' frames left (int; SetVibration's third argument, up to 1200; Step counts them down)
        uint8_t gap03C[0x10];
    };
    static_assert(sizeof(PadStatus) == 0x4C);
    static_assert(offsetof(PadStatus, motorTimers) == 0x34);
    static_assert(offsetof(PadStatus, motors) == 0x28);
    static_assert(offsetof(PadStatus, lastReadMode) == 0x24);
    static_assert(offsetof(PadStatus, readMode) == 0x20);
    static_assert(offsetof(PadStatus, buttons) == 0x0);
    static_assert(offsetof(PadStatus, leftY) == 0x4);
    static_assert(offsetof(PadStatus, leftX) == 0x8);
    static_assert(offsetof(PadStatus, rightY) == 0xC);
    static_assert(offsetof(PadStatus, rightX) == 0x10);
    static_assert(offsetof(PadStatus, actAlign0) == 0x2E);
    static_assert(offsetof(PadStatus, actAlign1) == 0x2F);
    static_assert(offsetof(PadStatus, phase) == 0x14);
    static_assert(offsetof(PadStatus, padState) == 0x18);
    static_assert(offsetof(PadStatus, padId) == 0x1C);
    // </view PadStatus>

    // <view AutoRepeat>
    // A pad's auto-repeat (0x188 bytes: CGamePad's two from + 0x144; SetAutoRepeat / CancelAutoRepeat set them up,
    // UpDate runs the first pad's: a held button's frames counted, it repeats from its delay, and at each interval its
    // held bit is cleared for a frame, so the next reads as a new press).
    struct AutoRepeat
    {
        uint32_t mask; // + 0x00: the buttons that repeat (1 bit each; SetAutoRepeat adds, CancelAutoRepeat takes off)
        uint32_t repeating; // + 0x04: the buttons held past their delay (UpDate; cleared when let go)
        uint32_t counts[32]; // + 0x08: each button's frames held (int; 0 when let go and at each repeat)
        uint32_t delays[32]; // + 0x88: each button's frames before it repeats (SetAutoRepeat's second argument)
        uint32_t intervals[32]; // + 0x108: each button's frames between repeats (SetAutoRepeat's third argument)
    };
    static_assert(sizeof(AutoRepeat) == 0x188);
    static_assert(offsetof(AutoRepeat, mask) == 0x0);
    static_assert(offsetof(AutoRepeat, repeating) == 0x4);
    static_assert(offsetof(AutoRepeat, counts) == 0x8);
    static_assert(offsetof(AutoRepeat, delays) == 0x88);
    static_assert(offsetof(AutoRepeat, intervals) == 0x108);
    // </view AutoRepeat>

    // <view CGamePad>
    // The game pad (CGamePad: the two pads' buttons and sticks as read each frame (0x4C bytes each from + 4 and + 0x50), the buttons the frame before, the auto-repeat, the key locks and the vibration; src/gamepad.cpp): a typed view.
    struct CGamePad
    {
        uint8_t gap000[0x4];
        PadStatus pads[2]; // + 0x04: the two pads as read each frame (UpDate's read_pad; the first pad's buttons with 0x1000..0x8000 added for the left stick's directions; AllOn ors the two's buttons; UpDate clears the second's buttons and centres its sticks, 0x80: the second pad is kept off; GetLY2 and the like read the second's sticks)
        PadStatus padsBefore[2]; // + 0x9C: the two pads the frame before (UpDate copies each pad's 0x4C bytes here before read_pad)
        uint32_t word134; // + 0x134: used by Init (cleared, with + 0x138..0x140)
        uint32_t word138; // + 0x138: used by Init (cleared)
        uint32_t word13C; // + 0x13C: used by Init (cleared)
        uint32_t word140; // + 0x140: used by Init (cleared)
        AutoRepeat repeats[2]; // + 0x144: the pads' auto-repeat (Init clears both; UpDate runs the first's)
        uint32_t menuMode; // + 0x454: MenuModeOn's argument (0 from MenuModeOff)
        uint32_t menuMode2; // + 0x458: the second pad's menu mode (Init clears it with menuMode)
        uint32_t keyLock; // + 0x45C: while set, no button reads as down (KeyLock's argument; 0 from Init; GetPadOn, GetPadDown, GetPadUp give 0)
        uint32_t keyLock2; // + 0x460: KeyLock2's argument (0 from Init); UpDate sets it to 1 each frame and, with it set, clears the second pad's buttons and centres its sticks
        uint32_t vibration; // + 0x464: the vibration allowed (1 from Init; VibrationEnable's argument): 0 and SetVibration does nothing, Step stops both motors
    };
    static_assert(sizeof(CGamePad) == 0x468);
    static_assert(offsetof(CGamePad, pads) == 0x4);
    static_assert(offsetof(CGamePad, padsBefore) == 0x9C);
    static_assert(offsetof(CGamePad, word134) == 0x134);
    static_assert(offsetof(CGamePad, word138) == 0x138);
    static_assert(offsetof(CGamePad, word13C) == 0x13C);
    static_assert(offsetof(CGamePad, word140) == 0x140);
    static_assert(offsetof(CGamePad, menuMode) == 0x454);
    static_assert(offsetof(CGamePad, keyLock) == 0x45C);
    static_assert(offsetof(CGamePad, keyLock2) == 0x460);
    static_assert(offsetof(CGamePad, vibration) == 0x464);
    static_assert(offsetof(CGamePad, repeats) == 0x144);
    static_assert(offsetof(CGamePad, menuMode2) == 0x458);
    // </view CGamePad>

    // <view CHealEffect>
    // The dungeon's heal effect (CHealEffect: 32 sparkles rising and turning around a position, their offsets from + 0x10, 16 bytes each, and their floats in arrays of 32 from + 0x210; src/hitmark.cpp): a typed view.
    struct CHealEffect
    {
        uint32_t posX; // + 0x00: the effect's position's x (float bits; Set copies the vector here; each sparkle is drawn at it plus its offset)
        uint32_t posY; // + 0x04: the effect's position's y (float bits)
        uint32_t posZ; // + 0x08: the effect's position's z (float bits)
        uint8_t gap00C[0x4];
        FVector offsets[32]; // + 0x10: the sparkles' places around the position (Set draws a height; Step turns (0, height + a random rise, radius x the phase's sine) by the angle; Draw adds them to the position)
        uint32_t angles[32]; // + 0x210: the sparkles' turns about y (float bits; random from Set; Step adds the spin, kept within a turn; sceVu0RotMatrixY's angle)
        uint32_t spins[32]; // + 0x290: the sparkles' turn a step (float bits; random from Set): Step adds it to the angle
        uint32_t radii[32]; // + 0x310: the sparkles' distances out (float bits; random from Set; times the phase's sine)
        uint32_t alphas[32]; // + 0x390: the sparkles' alphas (float bits; 0 from Set; Step: 128 x the phase's sine - 32, 0 at or below 0; Draw gives it to BtSet3DCellModel)
        uint32_t phases[32]; // + 0x410: the sparkles' phases (float bits; 0 from Set; Step moves it on: the sparkle runs, and is drawn, while it is below gp - 0x7F50)
        uint32_t sizes[32]; // + 0x490: the sparkles' sizes (float bits; random from Set; BtSet3DCellModel's size)
        uint32_t active; // + 0x510: set by Set; Step and Draw skip the effect while clear; Step clears it once all 32 sparkles are done
    };
    static_assert(sizeof(CHealEffect) == 0x514);
    static_assert(offsetof(CHealEffect, posX) == 0x0);
    static_assert(offsetof(CHealEffect, posY) == 0x4);
    static_assert(offsetof(CHealEffect, posZ) == 0x8);
    static_assert(offsetof(CHealEffect, offsets) == 0x10);
    static_assert(offsetof(CHealEffect, angles) == 0x210);
    static_assert(offsetof(CHealEffect, spins) == 0x290);
    static_assert(offsetof(CHealEffect, radii) == 0x310);
    static_assert(offsetof(CHealEffect, alphas) == 0x390);
    static_assert(offsetof(CHealEffect, phases) == 0x410);
    static_assert(offsetof(CHealEffect, sizes) == 0x490);
    static_assert(offsetof(CHealEffect, active) == 0x510);
    // </view CHealEffect>

    // <view CHitValue>
    // A damage number of the dungeon (CHitValue: up to 5 digits that rise in turn and fade, at a position or following a frame; src/hitmark.cpp, src/saveusers.cpp): a typed view.
    struct CHitValue
    {
        uint32_t posX; // + 0x00: the number's position's x (float bits; EntryValue copies the vector here; an offset from the frame when one is followed)
        uint32_t posY; // + 0x04: the number's position's y (float bits)
        uint32_t posZ; // + 0x08: the number's position's z (float bits)
        uint32_t posW; // + 0x0C: the number's position's w (float bits; 1.0 from EntryValue)
        uint32_t frame; // + 0x10: the frame followed (CFrame *, EntryValue; 0 = none): drawn at its + 0x220 plus the position
        uint32_t digitRise0; // + 0x14: the first of 5 digits' rise phases (float bits, 5 in a row): Step advances each to its limit, Draw lifts the digit by 48 x its sine
        uint8_t gap018[0x10];
        uint32_t digit0; // + 0x28: the first of 5 digits (5 ints in a row, the highest first; -1 = not shown; -2 here = a miss, drawn as one sprite)
        uint8_t gap02C[0x10];
        uint32_t alpha; // + 0x3C: the number's alpha (float bits, 0..128; Step moves it by alphaStep; cleared, the number ends)
        uint32_t alphaStep; // + 0x40: the alpha's step per frame (float bits; 3.0 from EntryValue, multiplied by gp - 0x7A4C once the leading digit has risen; negative, it fades the number out)
        uint32_t fadeDigit; // + 0x44: the digit index whose finished rise starts the fade: Step then scales alphaStep by gp - 0x7A4C and sets it to -1 (EntryValue sets it; 1 for a miss)
        uint32_t kind; // + 0x48: the number's kind (EntryValue's int: 0, 1, 2 pick the digits' row of the texture; -1 a miss; the config can hide kinds 2 and 0/-1)
        uint32_t digitU; // + 0x4C: the digits' texture u (0)
        uint32_t digitV; // + 0x50: the digits' texture v (0x9E, 0x8C or 0x7C by the kind)
        uint32_t digitWidth; // + 0x54: a digit's width (12; the digits are spaced by it)
        uint32_t digitHeight; // + 0x58: a digit's height (18)
        uint32_t active; // + 0x5C: set by EntryValue; Step and Draw skip the number while clear; Step clears it when the fade ends
    };
    static_assert(sizeof(CHitValue) == 0x60);
    static_assert(offsetof(CHitValue, posX) == 0x0);
    static_assert(offsetof(CHitValue, posY) == 0x4);
    static_assert(offsetof(CHitValue, posZ) == 0x8);
    static_assert(offsetof(CHitValue, posW) == 0xC);
    static_assert(offsetof(CHitValue, frame) == 0x10);
    static_assert(offsetof(CHitValue, digitRise0) == 0x14);
    static_assert(offsetof(CHitValue, digit0) == 0x28);
    static_assert(offsetof(CHitValue, alpha) == 0x3C);
    static_assert(offsetof(CHitValue, alphaStep) == 0x40);
    static_assert(offsetof(CHitValue, fadeDigit) == 0x44);
    static_assert(offsetof(CHitValue, kind) == 0x48);
    static_assert(offsetof(CHitValue, digitU) == 0x4C);
    static_assert(offsetof(CHitValue, digitV) == 0x50);
    static_assert(offsetof(CHitValue, digitWidth) == 0x54);
    static_assert(offsetof(CHitValue, digitHeight) == 0x58);
    static_assert(offsetof(CHitValue, active) == 0x5C);
    // </view CHitValue>

    // <view CBombEffect>
    // The opening's bomb puffs (CBombEffect, 0x120 bytes: eight puffs, CItemBombEffect's kin with 8 for 5; three in the
    // title overlay's .bss, OpC_DrawProcess sets one off at the cleared target and steps and draws all three; Step and
    // Draw in the title overlay, the constructor and Initialize in the main program).
    struct CBombEffect
    {
        FVector pos[8]; // + 0x00: the puffs' positions (copied from the opening script's table; w unread)
        uint32_t phase[8]; // + 0x80: the puffs' phases, 0..3 (Step moves on when a phase's time is up; Draw also pulls the puff toward the camera by 7 i + phase)
        uint32_t timer[8]; // + 0xA0: the frames in the phase (int; set off at -3 i, so they start in turn; Draw skips a puff while negative)
        uint32_t size[8]; // + 0xC0: the puffs' sizes (float bits; Step grows then shrinks them; Draw's sprite is half of it)
        uint32_t alpha[8]; // + 0xE0: the puffs' alphas (float bits; 128, 32 for puffs 5 to 7, at the start)
        uint32_t active[8]; // + 0x100: the puff is live (1; Initialize clears them, Step clears one when phase 3's time reaches 80)
    };
    static_assert(sizeof(CBombEffect) == 0x120);
    static_assert(offsetof(CBombEffect, pos) == 0x0);
    static_assert(offsetof(CBombEffect, phase) == 0x80);
    static_assert(offsetof(CBombEffect, timer) == 0xA0);
    static_assert(offsetof(CBombEffect, size) == 0xC0);
    static_assert(offsetof(CBombEffect, alpha) == 0xE0);
    static_assert(offsetof(CBombEffect, active) == 0x100);
    // the opening's bomb effects (OpC_DrawProcess)
    constexpr uint32_t kOpBombEffects = 0x1E2BA90; // 3 of them, in the title overlay
    inline CBombEffect &opBombEffects(uint8_t *ram, uint32_t i) { return *Ptr<CBombEffect>{ram, kOpBombEffects + i * 0x120}; }
    // </view CBombEffect>

    // <view CItemBombEffect>
    // The bomb item's explosion (CItemBombEffect: five smoke puffs, each with a position, phase, frame count, size, alpha and active flag; src/bombeffect.cpp): a typed view.
    struct CItemBombEffect
    {
        FVector puffPos[5]; // + 0x00: each puff's position (SetBomb copies the bomb's point to all five)
        uint32_t puffPhase[5]; // + 0x50: each puff's phase, 0..3 (SetBomb clears them, then starts puff 0 at 2 and puff 1 at 1; Step steps a puff by its frame count against 3, 4, 20 and 40)
        uint32_t puffFrame[5]; // + 0x64: each puff's frame count (SetBomb starts puff i at -3i, so they follow one another; Step counts it up)
        uint32_t puffSize[5]; // + 0x78: each puff's size (float bits; 20.0 at SetBomb; Step grows it by the phase's step)
        uint32_t puffAlpha[5]; // + 0x8C: each puff's alpha (float bits; 128.0 at SetBomb; Step recomputes it each phase step)
        uint32_t puffActive[5]; // + 0xA0: each puff is still shown (1 at SetBomb; Step and Draw test it)
        uint32_t scale; // + 0xB4: the bomb's scale (float bits; SetBomb's argument; Draw sizes the puffs by it)
    };
    static_assert(sizeof(CItemBombEffect) == 0xB8);
    static_assert(offsetof(CItemBombEffect, puffPos) == 0x0);
    static_assert(offsetof(CItemBombEffect, puffPhase) == 0x50);
    static_assert(offsetof(CItemBombEffect, puffFrame) == 0x64);
    static_assert(offsetof(CItemBombEffect, puffSize) == 0x78);
    static_assert(offsetof(CItemBombEffect, puffAlpha) == 0x8C);
    static_assert(offsetof(CItemBombEffect, puffActive) == 0xA0);
    static_assert(offsetof(CItemBombEffect, scale) == 0xB4);
    // </view CItemBombEffect>

    // <view CLogo>
    // The title's logo (CLogo: its nine letters' alphas from + 0, fading in one after another, sparkling; the title overlay, src/title.cpp): a typed view.
    struct CLogo
    {
        uint8_t gap000[0x48];
        uint32_t fadeFrame; // + 0x48: the fade-in's frame count (0 from the constructor and Init, up to 2000): letter i's alpha (+ i * 4) rises by 4 to 128 once it passes i * 10
    };
    static_assert(sizeof(CLogo) == 0x4C);
    static_assert(offsetof(CLogo, fadeFrame) == 0x48);
    // </view CLogo>

    // <view CMajinBeem>
    // The opening's demon beam (CMajinBeem, the title overlay: a trail of 59 points, 16 bytes each from + 0, their ages from + 0x3D4, sizes from + 0x4C4 and alphas from + 0x5B4, shot from a body point toward a target, and a glow drawn by Draw2; MajinBeemProcess; src/opening.cpp): a typed view.
    struct CMajinBeem
    {
        FVector points[59]; // + 0x00: the trail's points (the first is the head: Step moves it by the angles' sines and cosines times the speed / 3; the rest follow)
        uint32_t glowX; // + 0x3B0: the glow's position's x (float bits; Draw2 copies its first point here)
        uint32_t glowY; // + 0x3B4: the glow's position's y (float bits)
        uint32_t glowZ; // + 0x3B8: the glow's position's z (float bits)
        uint8_t gap3BC[0x4];
        uint32_t targetX; // + 0x3C0: the target's position's x (float bits; MajinBeemProcess copies it here)
        uint32_t targetY; // + 0x3C4: the target's position's y (float bits)
        uint32_t targetZ; // + 0x3C8: the target's position's z (float bits)
        uint8_t gap3CC[0x4];
        uint32_t phase; // + 0x3D0: the beam's phase (0: Step aims the angles at the target and moves to 1; 1: Step moves the head and the trail)
        uint32_t ages[59]; // + 0x3D4: the points' ages (negative: not drawn yet); at 200 for the last, Step ends the beam
        uint8_t gap4C0[0x4];
        uint32_t sizes[59]; // + 0x4C4: the points' sizes (float bits)
        uint32_t glowSize; // + 0x5B0: the glow's size (float bits; Draw2 shrinks it by 0.25 a frame while glowAlpha is above 0)
        uint32_t alphas[59]; // + 0x5B4: the points' alphas (float bits)
        uint32_t glowAlpha; // + 0x6A0: the glow's alpha (float bits; cleared by Initialize; Draw2 draws the glow while above 0, less 1.0 a frame)
        uint32_t active; // + 0x6A4: 1 while the beam is on: Draw draws the trail; cleared by Initialize and by Step at the trail's end
        uint32_t angleY; // + 0x6A8: the first angle (float bits: atan2 of the target's x and y offsets from the head, set in phase 0)
        uint32_t angleXZ; // + 0x6AC: the second angle (float bits: atan2 of the target's x and z offsets from the head, set in phase 0)
        uint32_t speed; // + 0x6B0: the head's speed per frame (float bits; set by MajinBeemProcess; Step moves a third of it three times)
    };
    static_assert(sizeof(CMajinBeem) == 0x6B4);
    static_assert(offsetof(CMajinBeem, glowX) == 0x3B0);
    static_assert(offsetof(CMajinBeem, glowY) == 0x3B4);
    static_assert(offsetof(CMajinBeem, glowZ) == 0x3B8);
    static_assert(offsetof(CMajinBeem, targetX) == 0x3C0);
    static_assert(offsetof(CMajinBeem, targetY) == 0x3C4);
    static_assert(offsetof(CMajinBeem, targetZ) == 0x3C8);
    static_assert(offsetof(CMajinBeem, phase) == 0x3D0);
    static_assert(offsetof(CMajinBeem, points) == 0x0);
    static_assert(offsetof(CMajinBeem, ages) == 0x3D4);
    static_assert(offsetof(CMajinBeem, sizes) == 0x4C4);
    static_assert(offsetof(CMajinBeem, alphas) == 0x5B4);
    static_assert(offsetof(CMajinBeem, glowSize) == 0x5B0);
    static_assert(offsetof(CMajinBeem, glowAlpha) == 0x6A0);
    static_assert(offsetof(CMajinBeem, active) == 0x6A4);
    static_assert(offsetof(CMajinBeem, angleY) == 0x6A8);
    static_assert(offsetof(CMajinBeem, angleXZ) == 0x6AC);
    static_assert(offsetof(CMajinBeem, speed) == 0x6B0);
    // the opening's three beams (OpC_InitProcess, MajinBeemProcess; 16-byte aligned)
    constexpr uint32_t kOpBeams = 0x1E2BDF0; // 3 of them, in the title overlay
    inline CMajinBeem &opBeams(uint8_t *ram, uint32_t i) { return *Ptr<CMajinBeem>{ram, kOpBeams + i * 0x6C0}; }
    // </view CMajinBeem>

    // <view CMapObject>
    // A map object (CMapObject: a CObjectFrame, CObject's members at +0x00..+0xAF and its frames at +0xB0, with collision, shadow and shade frames, a draw category and its number in its table; src/misc.cpp, src/mapobject.cpp): a typed view.
    struct CMapObject
    {
        uint32_t mass; // + 0x0: its mass (float bits; CObject's SetMass, Initialize's argument)
        uint8_t gap004[0xC];
        FVector position; // + 0x10: its position (CObject's: the setters write x, y, z)
        FVector velocity; // + 0x20: its velocity (CObject's)
        FVector acceleration; // + 0x30: its acceleration (CObject's)
        FVector gravity; // + 0x40: its gravity (CObject's)
        FVector moment; // + 0x50: its moment (CObject's; 1.0 each from Initialize)
        FVector rotation; // + 0x60: its rotation (CObject's: Euler angles, radians)
        FVector rotVelocity; // + 0x70: its rotation's velocity (CObject's)
        FVector rotAcceleration; // + 0x80: its rotation's acceleration (CObject's)
        FVector scale; // + 0x90: its scale (CObject's: 1.0 each from Initialize)
        uint32_t vtable; // + 0xA0: the vtable pointer (CObject's slot; the constructor sets 0x2A1530 then 0x2A1490)
        uint8_t gap0A4[0xC];
        uint32_t frames[4]; // + 0xB0: the frames drawn, one per level of detail (CFrameVu1 *; CObjectFrame's: Initialize sets the first and zeroes the others, SetFrame sets one; Draw draws the first, DrawLOD picks one); the first: the frame drawn (CFrameVu1 *; CObjectFrame's: the first of four, one per level of detail)
        uint32_t changed; // + 0xC0: set by SetRotation and the like (CObjectFrame's)
        uint32_t shown; // + 0xC4: flag: the object is drawn (CObjectFrame's; Draw, DrawLOD, DrawShade and DrawShadow skip it at 0)
        uint8_t gap0C8[0x8];
        uint32_t collisionFrame; // + 0xD0: the collision model's frame (LoadCollisionFile; GetCollisionFrame returns it)
        uint32_t shadowFrame; // + 0xD4: the shadow model's frame (DrawShadow draws it with MGDrawShadow)
        uint32_t shadeFrame; // + 0xD8: the shade model's frame (DrawShade draws it with MGDrawShade)
        uint32_t collisionFrame2; // + 0xDC: a second collision model's frame (LoadPTS; FrameObjectOnOff)
        uint32_t shadowY; // + 0xE0: the shadow's y offset (float bits; -8.0 to start)
        uint32_t category; // + 0xE4: its draw category: an index into CMap's 16 CategoryAttr (-1 by Initialize: CMap::Draw skips it; 15 for interior parts, a town map record's +0x248)
        uint32_t index; // + 0xE8: the object's number in its table (-1 free: Draw and DrawLOD skip it)
        uint8_t gap0EC[0x4];
    };
    static_assert(sizeof(CMapObject) == 0xF0);
    static_assert(offsetof(CMapObject, changed) == 0xC0);
    static_assert(offsetof(CMapObject, frames) == 0xB0);
    static_assert(offsetof(CMapObject, scale) == 0x90);
    static_assert(offsetof(CMapObject, rotAcceleration) == 0x80);
    static_assert(offsetof(CMapObject, rotVelocity) == 0x70);
    static_assert(offsetof(CMapObject, rotation) == 0x60);
    static_assert(offsetof(CMapObject, moment) == 0x50);
    static_assert(offsetof(CMapObject, gravity) == 0x40);
    static_assert(offsetof(CMapObject, acceleration) == 0x30);
    static_assert(offsetof(CMapObject, velocity) == 0x20);
    static_assert(offsetof(CMapObject, position) == 0x10);
    static_assert(offsetof(CMapObject, mass) == 0x0);
    static_assert(offsetof(CMapObject, vtable) == 0xA0);
    static_assert(offsetof(CMapObject, shown) == 0xC4);
    static_assert(offsetof(CMapObject, collisionFrame) == 0xD0);
    static_assert(offsetof(CMapObject, shadowFrame) == 0xD4);
    static_assert(offsetof(CMapObject, shadeFrame) == 0xD8);
    static_assert(offsetof(CMapObject, collisionFrame2) == 0xDC);
    static_assert(offsetof(CMapObject, shadowY) == 0xE0);
    static_assert(offsetof(CMapObject, category) == 0xE4);
    static_assert(offsetof(CMapObject, index) == 0xE8);
    // objMapObjects (the title overlay's): the opening scene's map objects (MapLoad, MapLoad2, OpB_InitProcess and the
    // other scenes' set-ups: Initialize, SetFrame, then category and index cleared; OpC_DrawProcess draws them through
    // their vtable's + 0x94)
    constexpr uint32_t kOpMapObjects = 0x1E1F6B0; // 76 of them, in the title overlay
    inline CMapObject &opMapObjects(uint8_t *ram, uint32_t i) { return *Ptr<CMapObject>{ram, kOpMapObjects + i * 0xF0}; }
    // OP_NornMapObj2 (the title overlay's): the opening's second set of map objects (OpB_InitProcess and the other
    // scenes' set-ups: Initialize, SetFrame, category and index cleared, placed through the vtable's setPositionVec)
    constexpr uint32_t kOpMapObjects2 = 0x1E23DF0; // 87 of them, in the title overlay
    inline CMapObject &opMapObjects2(uint8_t *ram, uint32_t i) { return *Ptr<CMapObject>{ram, kOpMapObjects2 + i * 0xF0}; }
    // OP_NornMapObj3: four map objects
    constexpr uint32_t kOpNornMapObj = 0x1E2B6D0; // 4 of them, in the title overlay
    inline CMapObject &opNornMapObj(uint8_t *ram, uint32_t i) { return *Ptr<CMapObject>{ram, kOpNornMapObj + i * 0xF0}; }
    // the opening's scene B map object (OP_ToanMapObj)
    constexpr uint32_t kOpToanMapObj = 0x1E2AA40; // in the title overlay
    inline CMapObject &opToanMapObj(uint8_t *ram) { return *Ptr<CMapObject>{ram, kOpToanMapObj}; }
    // </view CMapObject>

    // <view CategoryAttr>
    // A map category's draw settings (CategoryAttr: its LOD distances and level range; CMap holds 16, its objects pick one by number; src/character.cpp, CMap::Draw in src/misc.cpp): a typed view.
    struct CategoryAttr
    {
        uint32_t lodDistance0; // + 0x00: the first LOD distance (float bits; the start of the distance list CMap::Draw hands DrawLOD; -1 by Initialize: 0 or less draws without LOD)
        uint8_t gap004[0xC];
        uint32_t lodFirst; // + 0x10: the first LOD level DrawLOD may use (0 by Initialize)
        uint32_t lodLast; // + 0x14: the last LOD level DrawLOD may use (3 by Initialize)
    };
    static_assert(sizeof(CategoryAttr) == 0x18);
    static_assert(offsetof(CategoryAttr, lodDistance0) == 0x0);
    static_assert(offsetof(CategoryAttr, lodFirst) == 0x10);
    static_assert(offsetof(CategoryAttr, lodLast) == 0x14);
    // </view CategoryAttr>

    // <view CMap>
    // A map's draw list: 16 entries of 24 bytes and 10 CMapObjects (0xF0 bytes each, from +0x180).
    struct CMap
    {
        CategoryAttr categories[16]; // + 0x000: the draw categories (Initialize: each one's; an object's category picks one)
        CMapObject objects[10]; // + 0x180: its objects (SetObject puts one in the first slot whose index is -1)
        uint32_t drawFlag; // + 0xAE0: 1 after Initialize; while non-zero, Draw uses an object's other draw (vtable +0x98, given the entry's +0x10/+0x14) when the entry's float is above 0, else vtable
    };
    static_assert(sizeof(CMap) == 0xAE4);
    static_assert(offsetof(CMap, categories) == 0x0);
    static_assert(offsetof(CMap, objects) == 0x180);
    static_assert(offsetof(CMap, drawFlag) == 0xAE0);
    // </view CMap>

    // <view CMemoryCardAccess>
    // The memory card access: a step machine (Step's jump table at 0x29E600) that saves, loads, lists and deletes the game's files.
    struct CMemoryCardAccess
    {
        uint32_t port; // + 0x00: the card port (indexes the 36-byte card infos at +0x4D4)
        uint32_t fileNo; // + 0x04: the save file for Save, Load and Delete
        uint32_t errorKind; // + 0x08: the error record's kind (McError sets 4, 6 or 7; funcNo +0xC, fileNo +0x10, step +0x14); when set, Step deletes the file at +0x10
        uint32_t errorFuncNo; // + 0xC: the error record's operation (McError sets it from GetFuncNo and prints it)
        uint32_t errorFileNo; // + 0x10: the error record's file number
        uint32_t errorStep; // + 0x14: the error record's step (McError and GetSaveFileInfoFromMc copy the operation's step there; McError prints it)
        uint32_t waitCount; // + 0x18: syncs without progress; the read gives up past 100, the delete past 120
        uint8_t gap01C[0xA0];
        uint32_t funcNo; // + 0xBC: the operation (0..15, Step's jump table); 1 at set-up and after each operation
        uint8_t gap0C0[0x4];
        uint32_t step; // + 0xC4: the operation's step
        uint32_t fd; // + 0xC8: the open file's descriptor (-1 at set-up)
        uint32_t wordCC; // + 0xCC: Initialize sets 0x1D9EF80; used by Initialize
        uint32_t saveImage; // + 0xD0: SetBuff's 64-aligned buffer with the save data (0x131C0 bytes) and the version
        uint32_t checksums; // + 0xD4: the per-64-byte block sums after the version (+0x20)
        uint32_t readBuffer; // + 0xD8: the buffer LoadFromMc and Convert read into
        uint32_t infoBuffer; // + 0xDC: GetSaveFileInfoFromMc's buffer (SetBuff sets it to the same place as +0xD8)
        uint32_t wordE0; // + 0xE0: 61 at set-up and on SetFuncNo(1)
        uint32_t doneBytes; // + 0xE4: the bytes done
        uint32_t totalBytes; // + 0xE8: the bytes to do (0x136A7 for the info read)
        uint8_t gap0EC[0x6];
        uint16_t iconOffsLF; // + 0xF2: icon.sys's OffsLF (20); icon.sys is a sceMcIconSys at +0xEC
        uint8_t gap0F4[0x4];
        uint32_t iconTransRate; // + 0xF8: icon.sys's TransRate (0x60)
        uint8_t gap0FC[0x3B4];
        uint32_t fileName0; // + 0x4B0: the 1st listed file's name pointer (12-byte entries: name, data, size; SetIconData)
        uint8_t gap4B4[0x8];
        uint32_t fileName1; // + 0x4BC: the 2nd listed file's name pointer
        uint8_t gap4C0[0x8];
        uint32_t fileName2; // + 0x4C8: the 3rd listed file's name pointer
        uint8_t gap4CC[0x8];
        uint32_t cardInfo0; // + 0x4D4: port 0's card info's first word (36-byte entries; 1 at set-up)
        uint8_t gap4D8[0x20];
        uint32_t cardInfo1; // + 0x4F8: port 1's card info's first word (1 at set-up)
    };
    static_assert(sizeof(CMemoryCardAccess) == 0x4FC);
    static_assert(offsetof(CMemoryCardAccess, errorStep) == 0x14);
    static_assert(offsetof(CMemoryCardAccess, errorFuncNo) == 0xC);
    static_assert(offsetof(CMemoryCardAccess, port) == 0x0);
    static_assert(offsetof(CMemoryCardAccess, fileNo) == 0x4);
    static_assert(offsetof(CMemoryCardAccess, errorKind) == 0x8);
    static_assert(offsetof(CMemoryCardAccess, errorFileNo) == 0x10);
    static_assert(offsetof(CMemoryCardAccess, waitCount) == 0x18);
    static_assert(offsetof(CMemoryCardAccess, funcNo) == 0xBC);
    static_assert(offsetof(CMemoryCardAccess, step) == 0xC4);
    static_assert(offsetof(CMemoryCardAccess, fd) == 0xC8);
    static_assert(offsetof(CMemoryCardAccess, wordCC) == 0xCC);
    static_assert(offsetof(CMemoryCardAccess, saveImage) == 0xD0);
    static_assert(offsetof(CMemoryCardAccess, checksums) == 0xD4);
    static_assert(offsetof(CMemoryCardAccess, readBuffer) == 0xD8);
    static_assert(offsetof(CMemoryCardAccess, infoBuffer) == 0xDC);
    static_assert(offsetof(CMemoryCardAccess, wordE0) == 0xE0);
    static_assert(offsetof(CMemoryCardAccess, doneBytes) == 0xE4);
    static_assert(offsetof(CMemoryCardAccess, totalBytes) == 0xE8);
    static_assert(offsetof(CMemoryCardAccess, iconOffsLF) == 0xF2);
    static_assert(offsetof(CMemoryCardAccess, iconTransRate) == 0xF8);
    static_assert(offsetof(CMemoryCardAccess, fileName0) == 0x4B0);
    static_assert(offsetof(CMemoryCardAccess, fileName1) == 0x4BC);
    static_assert(offsetof(CMemoryCardAccess, fileName2) == 0x4C8);
    static_assert(offsetof(CMemoryCardAccess, cardInfo0) == 0x4D4);
    static_assert(offsetof(CMemoryCardAccess, cardInfo1) == 0x4F8);
    // </view CMemoryCardAccess>

    // <view CMenuItemStep>
    // The item menu's timed step: counts frames and uses up the volumes of the pack's lasting items (0xF5..0xF7, 0xE2).
    struct CMenuItemStep
    {
        uint32_t frames; // + 0x00: LoopStep counts it up to its limit (60 by default); cleared by CheckItemVolume
        uint32_t word04; // + 0x04: -1 at set-up; used by Initialize
        uint16_t half08; // + 0x08: -1 at set-up; used by Initialize
        uint16_t half0A; // + 0x0A: CheckItemVolume sets 1 when the half at +0x10 (indexed by +0xE) is 132 or more
        uint16_t stepOn; // + 0x0C: 1 at set-up; LoopStep counts only while it is non-zero
        uint16_t half0E; // + 0x0E: CheckItemVolume zeroes it; an index into the halves at +0x10
        uint8_t gap010[0x18];
        uint32_t pendingSteps; // + 0x28: LoopStep adds 1 at each wrap; CheckItemVolume takes it off the items' volumes (+0xDC) and clears it
    };
    static_assert(sizeof(CMenuItemStep) == 0x2C);
    static_assert(offsetof(CMenuItemStep, frames) == 0x0);
    static_assert(offsetof(CMenuItemStep, word04) == 0x4);
    static_assert(offsetof(CMenuItemStep, half08) == 0x8);
    static_assert(offsetof(CMenuItemStep, half0A) == 0xA);
    static_assert(offsetof(CMenuItemStep, stepOn) == 0xC);
    static_assert(offsetof(CMenuItemStep, half0E) == 0xE);
    static_assert(offsetof(CMenuItemStep, pendingSteps) == 0x28);
    // </view CMenuItemStep>

    // A monster's model (0x3510 bytes: three characters; CMonstorUnit's base models and units): a typed view.
    struct MonsterModel
    {
        CCharacter charas[3]; // + 0x00: the model's character, then its two sub-models (CCharacter::InitializeTexAnime on the first; SetupViewMonstor and CheckDmg take them by an index times 0x11B0)
    };
    static_assert(sizeof(MonsterModel) == 0x3510);
    static_assert(offsetof(MonsterModel, charas) == 0x0);
    // A monster unit's record (0x190 bytes; CMonstorUnit's slots, one per unit): a typed view.
    struct MonsterSlot
    {
        uint32_t state; // + 0x00: -1 while the slot is free (SetupViewMonstor takes the first such), 1 once a unit is set up in it
        uint32_t killedBy; // + 0x04: set on the killing blow (CheckDmg, life down to 0) to the attacker CheckDmg holds (btActStatus' wordA8 too); Step compares it to award the weapon's points, -1 none
        uint32_t timer08; // + 0x08: a countdown (CheckDmg takes one off each frame while > 0, and sets it to 300): while it runs CheckDmg tints the unit grey (160, 160, 160 into + 0x150) and sets + 0xF4 when it ends; DrawMonstor tests it
        uint32_t timer0C; // + 0x0C: a countdown (CheckDmg takes one off each frame while > 0, sets it to 180, clears it): while it runs CheckDmg tints the unit (47, 0.5, 63.75 into + 0x150)
        uint32_t bin2; // + 0x10: set by _SET_BIN2 and AllBin2
        uint32_t timer14; // + 0x14: a value CheckDmg sets to 0 or 180: while > 0 CheckDmg tints the unit (25, 37.5, 63.75 into + 0x150), and _SET_MOTION and _SET_MOVE take another path
        uint32_t viewDistance; // + 0x18: a float CheckViewLevel compares the view distance with
        uint32_t baseModel; // + 0x1C: the base model the unit was set up from (SetupViewMonstor's first int)
        uint32_t maxLife; // + 0x20: the life at full (SetupViewMonstor; _STATUS_GET_LIFE_RATE divides the life by it)
        uint32_t life; // + 0x24: the life left (SetupViewMonstor; CheckDmg takes damage off it; _STATUS_SET_LIFE sets it from a rate of maxLife)
        uint16_t half028; // + 0x28: from the base model's parameters (SetupViewMonstor; 8 sets the unit up as a mimic, SetMimicEvent); SelectAttachi reads it
        uint8_t gap02A[0xA];
        uint32_t dropAmount; // + 0x34: from the parameters (SetupViewMonstor): Step adds a random part of it to what a kill drops while the roll is below + 0x38
        uint32_t dropChance; // + 0x38: from the parameters (SetupViewMonstor): Step's random roll must be below it; cleared once Step drops + 0x3C's item
        uint32_t dropItem; // + 0x3C: the item a kill drops (CRandomItem::Set at the unit's place when > 0; BtCheckDamageProc adds to it)
        uint16_t half040; // + 0x40: from the parameters (SetupViewMonstor): Step, CheckDmg, CheckViewLevel and SoundCheck take another path when it is 2
        uint16_t half042; // + 0x42: from the parameters (SetupViewMonstor): setTargetCursor rolls rand when it is above 0
        uint32_t radius; // + 0x44: the unit's radius (float bits; from the parameters, as collisionWidth): setTargetCursor adds 8 to it, MoveCheck and MoveCheck2 6; Step and CWeaponElement::Set take it
        uint32_t collisionWidth; // + 0x48: the collision width (float bits; _SET_COLLISION_WIDTH; MoveChecMonster reads it)
        uint32_t polys; // + 0x4C: the polygons near the unit (0x7D0 bytes from the work buffer, CDataAlloc2::Alloc; Step's setCollisionData and PickUpNearPoly fill them; _CHK_MOVE_INFO reads it)
        uint32_t polyCount; // + 0x50: the polygons in + 0x4C (setCollisionData's result, PickUpNearPoly's added; Step prints when it reaches 400; _CHK_MOVE_INFO reads it)
        uint8_t gap054[0xC];
        uint32_t dirX; // + 0x60: the move's direction x (float bits): Step, MoveCheck2 and MoveChecMonster add it times move to the place; cleared when blocked
        uint32_t dirY; // + 0x64: the move's direction y (float bits; as dirX)
        uint32_t dirZ; // + 0x68: the move's direction z (float bits; as dirX)
        uint8_t gap06C[0x4];
        uint32_t lookAtX; // + 0x70: the point the model looks at, x (float bits; _LOOKAT sets it from the script and turns the model's root frame toward it)
        uint32_t lookAtY; // + 0x74: the look-at point's y (float bits)
        uint32_t lookAtZ; // + 0x78: the look-at point's z (float bits)
        uint8_t gap07C[0x4];
        uint32_t move; // + 0x80: the move under way (float bits; _SET_MOVE sets it, _SET_MOVE_CANSEL and _SET_MONSTOR_MOVE_CANSEL clear it, _CHK_MOVE reads it)
        uint32_t rotation; // + 0x84: the turn under way (float bits; _SET_ROT_CANSEL clears it, _SET_ROTATION and _CHK_ROTATION read it)
        uint32_t fall; // + 0x88: _STATUS_SET_FALL's value (Step reads it)
        uint8_t gap08C[0x4];
        uint16_t half090; // + 0x90: from the parameters (SetupViewMonstor): CheckDmg makes it a float (halved for one attack kind, 3)
        uint16_t half092; // + 0x92: from the parameters (SetupViewMonstor): CheckDmg passes it to SwordDmgCheck1
        uint16_t half094; // + 0x94: 0 from CleanViewMonstor
        uint8_t gap096[0x2];
        uint32_t muteki; // + 0x98: the invincibility setting (_STATUS_SET_MUTEKI; CheckDmg reads it)
        uint8_t gap09C[0x4];
        uint16_t dropItem2; // + 0xA0: an item Step drops on a kill (-1 none; dunRandomItem): Step sets it from + 0xE0 on a 10% roll while + 0xDA is set
        uint8_t gap0A2[0x2];
        uint32_t clipLevel; // + 0xA4: the clip level (float bits; _STATUS_SET_CLIPLEVEL)
        uint32_t colOff; // + 0xA8: the collision-off setting (_STATUS_SET_COL_OFF; Step reads it)
        uint16_t shot; // + 0xAC: the first shot (SetupViewMonstor; _SET_SHOT reads it)
        uint16_t shot2; // + 0xAE: the second shot (SetupViewMonstor; _SET_SHOT2 reads it)
        uint32_t points; // + 0xB0: from the parameters (SetupViewMonstor): Step turns it into the points a kill gives the weapon (doubled on the back dungeon)
        uint16_t partCount; // + 0xB4: a count SetupViewMonstor builds (from 0, one up per part); _SET_MOTION_CHANGE_STEP and Step loop below it
        uint8_t gap0B6[0x2];
        uint32_t height; // + 0xB8: the height (float bits; Step sets it, _STATUS_GET_HEIGHT returns it)
        uint32_t groundY; // + 0xBC: the ground's y under the unit (float bits; Step, with height the unit's y above it); CheckDmg passes it to CHitMark::Set
        uint32_t hitDmgVol; // + 0xC0: set by BtCheckDamageProc (-1 from _SET_MOTION); _STATUS_GET_HITDMG_VOL returns it
        uint32_t dmgId; // + 0xC4: the last damage's id (CheckDmg sets it, _STATUS_GET_DMG_ID returns it)
        uint32_t wordC8; // + 0xC8: set by CheckDmg (5 and other values) as it takes a hit
        uint32_t shadowLen; // + 0xCC: the shadow length (float bits; _STATUS_SET_SHADOW_LEN; DrawShadowMonstor reads it)
        uint16_t shadowOn; // + 0xD0: PalletStep copies shadowFlag into it, 0 while the alpha at + 0x120 is 32 or less; DrawShadowMonstor draws the shadow while it is set
        uint16_t shadowFlag; // + 0xD2: the shadow flag (_SET_SHADOW_FLAG; PalletStep reads it)
        uint16_t mimicState; // + 0xD4: -1 from SetupViewMonstor, 0 for a mimic (the parameters' 8); MoveChara sets it to 1 when the unit's treasure box is opened; Step, the draws, MoveCheck and SetBattleStyle test it
        uint16_t gravity; // + 0xD6: the gravity setting (_SET_GRAVITY; Step reads it)
        uint16_t stealItem; // + 0xD8: the item a hit can steal (from the parameters; -1 none): CheckDmg's 10% roll checks it with CheckItemGet, sets it with CStealItem::Set, then clears it to -1
        uint16_t half0DA; // + 0xDA: from the parameters (SetupViewMonstor): Step rolls for + 0xE0's item while it is set
        uint16_t half0DC; // + 0xDC: from the parameters (SetupViewMonstor)
        uint16_t statusChance; // + 0xDE: from the parameters (SetupViewMonstor): the percent chance a hit's status effect takes (CheckDmg rolls 0-100 below it: the 0x1000 attribute's bin2 = 1800, the 0x20 hit status's tint timer = 180; 0 makes the roll 100, never)
        uint16_t item0E0; // + 0xE0: from the parameters (SetupViewMonstor; -1 none): Step's 10% roll copies it to + 0xA0
        uint8_t gap0E2[0x2];
        uint32_t wordE4; // + 0xE4: read by _STATUS_SET_MUTEKI, cleared by CheckDmg
        uint32_t woken; // + 0xE8: set to 1, with state 1, when CheckViewLevel wakes a waiting unit (state 2, life above 0) that comes into view; DrawMonstorCursor draws the lock-on cursor's model for the units where it is set
        uint16_t nextMotion; // + 0xEC: the motion Step sets on the unit's character (motionNo) when + 0xEE is 2
        uint16_t nextMotionFlags; // + 0xEE: Step clears its bit 4 and, when it is 2, sets nextMotion with these flags (motionFlags)
        uint32_t nextMotionOverride; // + 0xF0: with nextMotion: Step sets the character's motionOverride to it when it is not negative (float bits)
        uint16_t half0F4; // + 0xF4: set by CheckDmg when + 0x08 runs out; Step clears + 0xEE's bit 4 while it is set, then clears it
        uint16_t half0F6; // + 0xF6: SetupViewMonstor's second int (-1 none): CheckDmg sets + 0xF8 on the kill when it is set
        uint16_t half0F8; // + 0xF8: set to 1 by CheckDmg on the kill when + 0xF6 is not -1
        uint8_t gap0FA[0x2];
        uint32_t lockOnTrg; // + 0xFC: set by _STATUS_SET_LOCKON_TRG; setTargetCursor tests it
        uint8_t gap100[0x10];
        uint32_t lockOnWidth; // + 0x110: the lock-on cursor's width factor (float bits; _STATUS_SET_LOCKON_TRG sets it with the target, CleanViewMonstor resets it; setTargetCursor: x (12 + the cursor scale))
        uint32_t lockOnHeight; // + 0x114: the lock-on cursor's height factor (float bits; as lockOnWidth; setTargetCursor: x (6 + half the cursor scale))
        uint32_t lockOnDist; // + 0x118: the lock-on distance (float bits; _SET_LOCKON_DIST and _STATUS_SET_LOCKON_DIST; setTargetCursor reads it)
        uint16_t lockOnSw; // + 0x11C: the lock-on switch (_SET_LOCKON_SW)
        uint8_t gap11E[0x2];
        uint32_t alphaNow; // + 0x120: the alpha (float bits; 0 to 128): PalletStep takes alpha (+ 0x124) off it each step once + 0x128 is 0; PalletSet passes it on; _STATUS_CHK_ALPHA compares it with 0 and 128
        uint32_t alpha; // + 0x124: the alpha (float bits; _STATUS_SET_ALPHA)
        uint32_t alphaWait; // + 0x128: PalletStep takes one off it while it is not 0, and only then moves alphaNow
        uint8_t gap12C[0x4];
        uint32_t flashR; // + 0x130: a colour's red (float bits; 255 from CheckDmg on a hit): PalletStep moves + 0x140 toward it by + 0x16C
        uint32_t flashG; // + 0x134: its green (float bits; 0 from CheckDmg)
        uint32_t flashB; // + 0x138: its blue (float bits; 0 from CheckDmg)
        uint8_t gap13C[0x4];
        uint32_t colorR; // + 0x140: the unit's colour's red (float bits): PalletSet passes it on (+ 0x150's tint instead while + 0x160 is set)
        uint32_t colorG; // + 0x144: its green (float bits)
        uint32_t colorB; // + 0x148: its blue (float bits)
        uint8_t gap14C[0x4];
        uint32_t tintR; // + 0x150: a tint's red (float bits): CheckDmg sets it for + 0x08, + 0x0C, + 0x14 and others, with + 0x160; PalletSet passes it on
        uint32_t tintG; // + 0x154: the tint's green (float bits)
        uint32_t tintB; // + 0x158: the tint's blue (float bits)
        uint8_t gap15C[0x4];
        uint32_t tintOn; // + 0x160: 1: PalletSet passes the tint at + 0x150 on, then clears it (CheckDmg sets it with the tint)
        uint32_t pallet; // + 0x164: the palette in use (_STATUS_SET_PALLET and CheckDmg set it; PalletSet and PalletStep read it)
        uint32_t pulseStep; // + 0x168: added to + 0x16C each step while pallet is above 0 (PalletStep turns it round at 0 and 1, taking one off pallet each time it reaches 0)
        uint32_t pulse; // + 0x16C: 0 to 1 (float bits): PalletStep moves the colour at + 0x140 toward + 0x130 by it
        FVector vec170; // + 0x170: (0, 0, 0, 1) from CleanViewMonstor (float bits); no reader found
        uint32_t push; // + 0x180: a push's speed (float bits; CheckDmg: 1.5 x the hit's + 0x90 x + 0x188): Step copies it to move and takes + 0x184 off it until 0
        uint32_t pushDecel; // + 0x184: what Step takes off push each step (float bits; CheckDmg: the hit's + 0x94 x + 0x188)
        uint32_t pushScale; // + 0x188: from the parameters (float bits; SetupViewMonstor): scales push and pushDecel
        uint8_t gap18C[0x4];
    };
    static_assert(sizeof(MonsterSlot) == 0x190);
    static_assert(offsetof(MonsterSlot, lockOnHeight) == 0x114);
    static_assert(offsetof(MonsterSlot, lockOnWidth) == 0x110);
    static_assert(offsetof(MonsterSlot, lookAtZ) == 0x78);
    static_assert(offsetof(MonsterSlot, lookAtY) == 0x74);
    static_assert(offsetof(MonsterSlot, lookAtX) == 0x70);
    static_assert(offsetof(MonsterSlot, state) == 0x0);
    static_assert(offsetof(MonsterSlot, bin2) == 0x10);
    static_assert(offsetof(MonsterSlot, maxLife) == 0x20);
    static_assert(offsetof(MonsterSlot, life) == 0x24);
    static_assert(offsetof(MonsterSlot, collisionWidth) == 0x48);
    static_assert(offsetof(MonsterSlot, move) == 0x80);
    static_assert(offsetof(MonsterSlot, rotation) == 0x84);
    static_assert(offsetof(MonsterSlot, fall) == 0x88);
    static_assert(offsetof(MonsterSlot, muteki) == 0x98);
    static_assert(offsetof(MonsterSlot, clipLevel) == 0xA4);
    static_assert(offsetof(MonsterSlot, colOff) == 0xA8);
    static_assert(offsetof(MonsterSlot, shot) == 0xAC);
    static_assert(offsetof(MonsterSlot, shot2) == 0xAE);
    static_assert(offsetof(MonsterSlot, height) == 0xB8);
    static_assert(offsetof(MonsterSlot, dmgId) == 0xC4);
    static_assert(offsetof(MonsterSlot, shadowLen) == 0xCC);
    static_assert(offsetof(MonsterSlot, shadowFlag) == 0xD2);
    static_assert(offsetof(MonsterSlot, gravity) == 0xD6);
    static_assert(offsetof(MonsterSlot, lockOnDist) == 0x118);
    static_assert(offsetof(MonsterSlot, lockOnSw) == 0x11C);
    static_assert(offsetof(MonsterSlot, alpha) == 0x124);
    static_assert(offsetof(MonsterSlot, pallet) == 0x164);
    static_assert(offsetof(MonsterSlot, killedBy) == 0x4);
    static_assert(offsetof(MonsterSlot, timer08) == 0x8);
    static_assert(offsetof(MonsterSlot, timer0C) == 0xC);
    static_assert(offsetof(MonsterSlot, timer14) == 0x14);
    static_assert(offsetof(MonsterSlot, viewDistance) == 0x18);
    static_assert(offsetof(MonsterSlot, baseModel) == 0x1C);
    static_assert(offsetof(MonsterSlot, half028) == 0x28);
    static_assert(offsetof(MonsterSlot, dropAmount) == 0x34);
    static_assert(offsetof(MonsterSlot, dropChance) == 0x38);
    static_assert(offsetof(MonsterSlot, dropItem) == 0x3C);
    static_assert(offsetof(MonsterSlot, half040) == 0x40);
    static_assert(offsetof(MonsterSlot, half042) == 0x42);
    static_assert(offsetof(MonsterSlot, radius) == 0x44);
    static_assert(offsetof(MonsterSlot, polys) == 0x4C);
    static_assert(offsetof(MonsterSlot, polyCount) == 0x50);
    static_assert(offsetof(MonsterSlot, dirX) == 0x60);
    static_assert(offsetof(MonsterSlot, dirY) == 0x64);
    static_assert(offsetof(MonsterSlot, dirZ) == 0x68);
    static_assert(offsetof(MonsterSlot, half090) == 0x90);
    static_assert(offsetof(MonsterSlot, half092) == 0x92);
    static_assert(offsetof(MonsterSlot, dropItem2) == 0xA0);
    static_assert(offsetof(MonsterSlot, points) == 0xB0);
    static_assert(offsetof(MonsterSlot, partCount) == 0xB4);
    static_assert(offsetof(MonsterSlot, groundY) == 0xBC);
    static_assert(offsetof(MonsterSlot, hitDmgVol) == 0xC0);
    static_assert(offsetof(MonsterSlot, wordC8) == 0xC8);
    static_assert(offsetof(MonsterSlot, shadowOn) == 0xD0);
    static_assert(offsetof(MonsterSlot, mimicState) == 0xD4);
    static_assert(offsetof(MonsterSlot, stealItem) == 0xD8);
    static_assert(offsetof(MonsterSlot, half0DA) == 0xDA);
    static_assert(offsetof(MonsterSlot, half0DC) == 0xDC);
    static_assert(offsetof(MonsterSlot, statusChance) == 0xDE);
    static_assert(offsetof(MonsterSlot, item0E0) == 0xE0);
    static_assert(offsetof(MonsterSlot, wordE4) == 0xE4);
    static_assert(offsetof(MonsterSlot, woken) == 0xE8);
    static_assert(offsetof(MonsterSlot, nextMotion) == 0xEC);
    static_assert(offsetof(MonsterSlot, nextMotionFlags) == 0xEE);
    static_assert(offsetof(MonsterSlot, nextMotionOverride) == 0xF0);
    static_assert(offsetof(MonsterSlot, half0F4) == 0xF4);
    static_assert(offsetof(MonsterSlot, half0F6) == 0xF6);
    static_assert(offsetof(MonsterSlot, half0F8) == 0xF8);
    static_assert(offsetof(MonsterSlot, lockOnTrg) == 0xFC);
    static_assert(offsetof(MonsterSlot, alphaNow) == 0x120);
    static_assert(offsetof(MonsterSlot, alphaWait) == 0x128);
    static_assert(offsetof(MonsterSlot, flashR) == 0x130);
    static_assert(offsetof(MonsterSlot, flashG) == 0x134);
    static_assert(offsetof(MonsterSlot, flashB) == 0x138);
    static_assert(offsetof(MonsterSlot, colorR) == 0x140);
    static_assert(offsetof(MonsterSlot, colorG) == 0x144);
    static_assert(offsetof(MonsterSlot, colorB) == 0x148);
    static_assert(offsetof(MonsterSlot, tintR) == 0x150);
    static_assert(offsetof(MonsterSlot, tintG) == 0x154);
    static_assert(offsetof(MonsterSlot, tintB) == 0x158);
    static_assert(offsetof(MonsterSlot, tintOn) == 0x160);
    static_assert(offsetof(MonsterSlot, pulseStep) == 0x168);
    static_assert(offsetof(MonsterSlot, pulse) == 0x16C);
    static_assert(offsetof(MonsterSlot, half094) == 0x94);
    static_assert(offsetof(MonsterSlot, vec170) == 0x170);
    static_assert(offsetof(MonsterSlot, push) == 0x180);
    static_assert(offsetof(MonsterSlot, pushDecel) == 0x184);
    static_assert(offsetof(MonsterSlot, pushScale) == 0x188);
    // <view CRunScript>
    // The script interpreter (CRunScript: its extension table, value and call stacks, program counter and loaded program; src/runscript.cpp): a typed view.
    struct CRunScript
    {
        uint32_t extCount; // + 0x00: the number of extension functions (ext_func sets it)
        uint32_t extTable; // + 0x04: the extension functions' table (ext_func sets it; an extension call runs table[n])
        uint32_t stackSize; // + 0x08: the value stack's size in slots
        uint32_t stackBase; // + 0x0C: the value stack's first slot (RS_STACKDATA *, 8 bytes each)
        uint32_t stackTop; // + 0x10: the value stack's top
        uint32_t stackLimit; // + 0x14: the value stack's end (base + size * 8)
        uint32_t callStackSize; // + 0x18: the call stack's size in entries
        uint32_t callStackBase; // + 0x1C: the call stack's first entry (RS_CALLDATA *, 12 bytes each)
        uint32_t callStackTop; // + 0x20: the call stack's top
        uint32_t callStackLimit; // + 0x24: the call stack's end
        uint32_t frameBase; // + 0x28: the current function's first stack slot
        uint32_t curFunc; // + 0x2C: the current function (funcdata *)
        uint32_t pc; // + 0x30: the next instruction (vmcode_t *, 12 bytes each; 0 stopped; resume runs exe when it is set)
        uint32_t finished; // + 0x34: flag: the script ended (exit, or a return from the top function); run returns 1 while it is 0
        uint32_t skipping; // + 0x38: flag set by skip(): exe passes over jumps, calls and extension calls until an instruction clears it
        uint32_t program; // + 0x3C: the loaded program (RS_PROG_HEADER *; 0 none: run returns -1)
        uint32_t code; // + 0x40: the program's code: the header plus the offset at its +8
        uint32_t result; // + 0x44: the value the top function returned
    };
    static_assert(sizeof(CRunScript) == 0x48);
    static_assert(offsetof(CRunScript, extCount) == 0x0);
    static_assert(offsetof(CRunScript, extTable) == 0x4);
    static_assert(offsetof(CRunScript, stackSize) == 0x8);
    static_assert(offsetof(CRunScript, stackBase) == 0xC);
    static_assert(offsetof(CRunScript, stackTop) == 0x10);
    static_assert(offsetof(CRunScript, stackLimit) == 0x14);
    static_assert(offsetof(CRunScript, callStackSize) == 0x18);
    static_assert(offsetof(CRunScript, callStackBase) == 0x1C);
    static_assert(offsetof(CRunScript, callStackTop) == 0x20);
    static_assert(offsetof(CRunScript, callStackLimit) == 0x24);
    static_assert(offsetof(CRunScript, frameBase) == 0x28);
    static_assert(offsetof(CRunScript, curFunc) == 0x2C);
    static_assert(offsetof(CRunScript, pc) == 0x30);
    static_assert(offsetof(CRunScript, finished) == 0x34);
    static_assert(offsetof(CRunScript, skipping) == 0x38);
    static_assert(offsetof(CRunScript, program) == 0x3C);
    static_assert(offsetof(CRunScript, code) == 0x40);
    static_assert(offsetof(CRunScript, result) == 0x44);
    // </view CRunScript>

    // A base model's parameters (0x9C bytes; CMonstorUnit's 9 from + 0x1DE30: SetupBaseModel copies them in with a memcpy,
    // SetupViewMonstor copies them into the unit's MonsterSlot): a typed view.
    struct MonsterParams
    {
        uint8_t gap000[0x50];
        uint32_t life; // + 0x50: the life (SetupViewMonstor: the slot's maxLife and life)
        uint16_t half054; // + 0x54: the slot's half028 (8: SetupViewMonstor sets the unit up as a mimic)
        uint16_t halves056[5]; // + 0x56: copied into the slot's 5 halves from + 0x2A
        uint32_t radius; // + 0x60: the radius (float bits): the slot's radius and collisionWidth
        uint16_t half064; // + 0x64: the slot's half090
        uint16_t half066; // + 0x66: the slot's half092
        uint16_t shot; // + 0x68: the slot's shot
        uint16_t shot2; // + 0x6A: the slot's shot2
        uint16_t points; // + 0x6C: the slot's points
        uint8_t gap06E[0x2];
        uint32_t dropAmount; // + 0x70: the slot's dropAmount
        uint32_t dropChance; // + 0x74: the slot's dropChance
        uint16_t half078; // + 0x78: the slot's half040 (SetupBaseModel takes another path when it is 2)
        uint8_t gap07A[0x2];
        uint16_t half07C; // + 0x7C: the slot's half042
        uint8_t gap07E[0x2];
        uint16_t stealItem; // + 0x80: the slot's stealItem
        uint16_t half082; // + 0x82: the slot's half0DA
        uint16_t half084; // + 0x84: the slot's half0DC
        uint16_t half086; // + 0x86: the slot's half0DE
        uint16_t item088; // + 0x88: the slot's item0E0
        uint16_t halves08A[6]; // + 0x8A: 6 halves SetupViewMonstor copies to each of the 16 units
        uint8_t gap096[0x2];
        uint32_t pushScale; // + 0x98: the slot's pushScale (float bits)
    };
    static_assert(sizeof(MonsterParams) == 0x9C);
    static_assert(offsetof(MonsterParams, life) == 0x50);
    static_assert(offsetof(MonsterParams, half054) == 0x54);
    static_assert(offsetof(MonsterParams, halves056) == 0x56);
    static_assert(offsetof(MonsterParams, radius) == 0x60);
    static_assert(offsetof(MonsterParams, half064) == 0x64);
    static_assert(offsetof(MonsterParams, half066) == 0x66);
    static_assert(offsetof(MonsterParams, shot) == 0x68);
    static_assert(offsetof(MonsterParams, shot2) == 0x6A);
    static_assert(offsetof(MonsterParams, points) == 0x6C);
    static_assert(offsetof(MonsterParams, dropAmount) == 0x70);
    static_assert(offsetof(MonsterParams, dropChance) == 0x74);
    static_assert(offsetof(MonsterParams, half078) == 0x78);
    static_assert(offsetof(MonsterParams, half07C) == 0x7C);
    static_assert(offsetof(MonsterParams, stealItem) == 0x80);
    static_assert(offsetof(MonsterParams, half082) == 0x82);
    static_assert(offsetof(MonsterParams, half084) == 0x84);
    static_assert(offsetof(MonsterParams, half086) == 0x86);
    static_assert(offsetof(MonsterParams, item088) == 0x88);
    static_assert(offsetof(MonsterParams, halves08A) == 0x8A);
    static_assert(offsetof(MonsterParams, pushScale) == 0x98);
    // A monster unit's shot (0x30 bytes; CMonstorUnit's 16 from + 0x5FF50 for SET_SHOT and 16 from + 0x60250 for SET_SHOT2, one
    // per unit): a typed view.
    struct MonsterShot
    {
        uint32_t offsetX; // + 0x00: the shot's place's x (float bits; the script's SET_SHOT / SET_SHOT2): Step passes the vector at + 0x00 to CSHOT_E::Set
        uint32_t offsetY; // + 0x04: its y (float bits)
        uint32_t offsetZ; // + 0x08: its z (float bits)
        uint32_t offsetW; // + 0x0C: its w (1.0)
        uint32_t vec10[4]; // + 0x10: a second vector Step passes to CSHOT_E::Set
        uint32_t frame; // + 0x20: the model's frame the shot leaves from (CFrame::SearchFrame's result in SET_SHOT)
        uint32_t state; // + 0x24: 1 once SET_SHOT has set the shot; Step fires it at 2 (CSHOT_E::Set), then clears it
        uint32_t dmg; // + 0x28: -1, or the script's int (SET_SHOT's kind 5): Step passes it to CSHOT_E::SetDmg when it is not -1
        uint8_t gap02C[0x4];
    };
    static_assert(sizeof(MonsterShot) == 0x30);
    static_assert(offsetof(MonsterShot, offsetX) == 0x0);
    static_assert(offsetof(MonsterShot, offsetY) == 0x4);
    static_assert(offsetof(MonsterShot, offsetZ) == 0x8);
    static_assert(offsetof(MonsterShot, offsetW) == 0xC);
    static_assert(offsetof(MonsterShot, vec10) == 0x10);
    static_assert(offsetof(MonsterShot, frame) == 0x20);
    static_assert(offsetof(MonsterShot, state) == 0x24);
    static_assert(offsetof(MonsterShot, dmg) == 0x28);
    // A monster unit's sounds (0x110 bytes; CMonstorUnit's 16 from + 0x5EE50, one per unit): the script's frame sounds
    // (SET_SND_FRM) and its loop sound, played by CMonstorUnit::SoundCheck against the model's motion frame: a typed view.
    struct MonsterSounds
    {
        uint32_t frameFrom[16]; // + 0x00: per frame sound: the first motion frame it plays at (float bits; SET_SND_FRM's first float)
        uint32_t frameTo[16]; // + 0x40: per frame sound: the motion frame it stops playing at (float bits; SET_SND_FRM's second float)
        uint32_t frameSe[16]; // + 0x80: per frame sound: the sound effect (SET_SND_FRM's int; -1 a free entry): SoundCheck plays it (SndSePlay) while the frame is between the two
        uint32_t frameWait[16]; // + 0xC0: per frame sound: steps before it may play again (SoundCheck sets 10 after playing it and counts it down; SET_SND_FRM skips a free entry while it is not 0)
        uint32_t loopFrom; // + 0x100: the loop sound's first motion frame (float bits; the script's float)
        uint32_t loopTo; // + 0x104: the motion frame the loop sound stops at (float bits)
        uint32_t loopLength; // + 0x108: SndSeSeqPlayStop's length for the loop sound
        uint32_t loopSe; // + 0x10C: the loop sound effect (-1 none: DEL_LOOP_SND; SoundCheck plays it with SndSeSeqPlayStop and sets its volume and pan)
    };
    static_assert(sizeof(MonsterSounds) == 0x110);
    static_assert(offsetof(MonsterSounds, frameFrom) == 0x0);
    static_assert(offsetof(MonsterSounds, frameTo) == 0x40);
    static_assert(offsetof(MonsterSounds, frameSe) == 0x80);
    static_assert(offsetof(MonsterSounds, frameWait) == 0xC0);
    static_assert(offsetof(MonsterSounds, loopFrom) == 0x100);
    static_assert(offsetof(MonsterSounds, loopTo) == 0x104);
    static_assert(offsetof(MonsterSounds, loopLength) == 0x108);
    static_assert(offsetof(MonsterSounds, loopSe) == 0x10C);
    // <view MonsterUnitWork>
    // A monster unit's body collision (0x510 bytes; CMonstorUnit's 16 from + 0x55250, one per unit: 16 spheres on its
    // frames where it can be hurt, set by the script's SET_BODY_COL / SET_BODY_COL_PARA (src/bodycol.cpp); CheckDmg tests
    // the hits against them, DrawMonstor places them).
    struct MonsterUnitWork
    {
        FVector pos[16]; // + 0x00: the spheres' places (DrawMonstor: their frames' world positions)
        uint32_t frame[16]; // + 0x100: the spheres' frames (CFrame *; SET_BODY_COL's SearchFrame)
        uint32_t radius[16]; // + 0x140: the spheres' radii (float bits; CheckDmg's hit distance against dunCollision's entries)
        uint32_t frameFrom[16]; // + 0x180: the motion frame a sphere is on from (float bits; 0: always)
        uint32_t frameTo[16]; // + 0x1C0: the motion frame it is on to (float bits)
        uint32_t used[16]; // + 0x200: the spheres set (1 from SET_BODY_COL)
        uint32_t para5[80]; // + 0x240: five values a sphere (100 from SET_BODY_COL; SET_BODY_COL_PARA's first ten; no reader seen)
        uint32_t charRate[96]; // + 0x380: six damage rates a sphere, one per character (100 from SET_BODY_COL; SetupViewMonstor copies MonsterParams' halves08A; CheckDmg scales the damage by the attacker's / 100)
        uint32_t word500; // + 0x500: set by CheckDmg from the hit it takes (a value it keeps at its stack + 0xB0)
        uint32_t hitStatus; // + 0x504: the last hit's status bits (CheckDmg copies the hit record's + 0x6C, dunCollision's): CheckDmg and Step test its bits 0x10, 0x20, 0x40, 0x80, 0x400, 0x1000 and more
        uint8_t gap508[0x8];
    };
    static_assert(sizeof(MonsterUnitWork) == 0x510);
    static_assert(offsetof(MonsterUnitWork, pos) == 0x0);
    static_assert(offsetof(MonsterUnitWork, frame) == 0x100);
    static_assert(offsetof(MonsterUnitWork, radius) == 0x140);
    static_assert(offsetof(MonsterUnitWork, frameFrom) == 0x180);
    static_assert(offsetof(MonsterUnitWork, frameTo) == 0x1C0);
    static_assert(offsetof(MonsterUnitWork, used) == 0x200);
    static_assert(offsetof(MonsterUnitWork, para5) == 0x240);
    static_assert(offsetof(MonsterUnitWork, charRate) == 0x380);
    static_assert(offsetof(MonsterUnitWork, word500) == 0x500);
    static_assert(offsetof(MonsterUnitWork, hitStatus) == 0x504);
    // </view MonsterUnitWork>
    // <view DamageCols>
    // A monster unit's attack spheres (0x350 bytes; CMonstorUnit's 16 from + 0x5A350: 16 slots, set by the script's
    // SET_DMG_COL / SET_DMG_PARA (src/monscript.cpp); CheckDmg makes their hits with CCollisionData::Set).
    struct DamageCols
    {
        FVector pos[16]; // + 0x00: the slots' places (DrawMonstor: their frames' world positions)
        uint32_t frame[16]; // + 0x100: the slots' frames (CFrame *; SET_DMG_COL's SearchFrame)
        uint32_t radius[16]; // + 0x140: the slots' radii (float bits; SET_DMG_COL's first float)
        uint32_t damage[16]; // + 0x180: the slots' damage (SET_DMG_PARA's first int; doubled while the monster's bin2 is above 0)
        uint32_t kind[16]; // + 0x1C0: the slots' hit kind (SET_DMG_PARA's third int; 3 a knock-back)
        uint32_t knockAngle[16]; // + 0x200: the knock-back's angle (float bits, degrees from the unit; 0: away from the monster; SET_DMG_PARA's fourth)
        uint32_t attribute[16]; // + 0x240: the slots' attribute bits (SET_DMG_PARA's second int)
        uint32_t frameFrom[16]; // + 0x280: the motion frame a slot hits from (float bits; SET_DMG_COL's second float)
        uint32_t frameTo[16]; // + 0x2C0: the motion frame it hits to (float bits; SET_DMG_COL's third)
        uint32_t used[16]; // + 0x300: the slots set (1 from SET_DMG_COL; CleanViewMonstor clears them)
        uint32_t lastSlot; // + 0x340: the slot SET_DMG_COL set last (-1: its frame not found): SET_DMG_PARA fills it
        uint8_t gap344[0xC];
    };
    static_assert(sizeof(DamageCols) == 0x350);
    static_assert(offsetof(DamageCols, pos) == 0x0);
    static_assert(offsetof(DamageCols, frame) == 0x100);
    static_assert(offsetof(DamageCols, radius) == 0x140);
    static_assert(offsetof(DamageCols, damage) == 0x180);
    static_assert(offsetof(DamageCols, kind) == 0x1C0);
    static_assert(offsetof(DamageCols, knockAngle) == 0x200);
    static_assert(offsetof(DamageCols, attribute) == 0x240);
    static_assert(offsetof(DamageCols, frameFrom) == 0x280);
    static_assert(offsetof(DamageCols, frameTo) == 0x2C0);
    static_assert(offsetof(DamageCols, used) == 0x300);
    static_assert(offsetof(DamageCols, lastSlot) == 0x340);
    // </view DamageCols>
    // <view MoveCols>
    // A monster unit's blocking spheres (0x160 bytes; CMonstorUnit's 16 from + 0x5D850: 12 slots the script's SET_MOV_COL
    // adds; MoveCheck keeps the character out of them).
    struct MoveCols
    {
        FVector pos[12]; // + 0x00: the spheres' places (DrawMonstor: their frames' world positions)
        uint32_t frame[12]; // + 0xC0: the spheres' frames (CFrame *; SET_MOV_COL's SearchFrame)
        uint32_t radius[12]; // + 0xF0: the spheres' radii (float bits; MoveCheck blocks within it plus 6)
        uint32_t used[12]; // + 0x120: the spheres set (1 from SET_MOV_COL)
        uint32_t count; // + 0x150: the spheres set (each SET_MOV_COL adds one; CleanViewMonstor zeroes it)
        uint8_t gap154[0xC];
    };
    static_assert(sizeof(MoveCols) == 0x160);
    static_assert(offsetof(MoveCols, pos) == 0x0);
    static_assert(offsetof(MoveCols, frame) == 0xC0);
    static_assert(offsetof(MoveCols, radius) == 0xF0);
    static_assert(offsetof(MoveCols, used) == 0x120);
    static_assert(offsetof(MoveCols, count) == 0x150);
    // </view MoveCols>
    // <view MonsterGuard>
    // A monster unit's guard windows (0x20 bytes; CMonstorUnit's 16 from + 0x60550: the script's _SET_GUARD_FRAME; CheckDmg
    // takes the unit as guarding between a window's frames).
    struct MonsterGuard
    {
        uint16_t used[3]; // + 0x00: the windows set (SetupViewMonstor clears them)
        uint8_t gap006[0x2];
        uint32_t frameFrom[3]; // + 0x08: the motion frame a window starts (float bits; the command's first argument)
        uint32_t frameTo[3]; // + 0x14: the motion frame it ends (float bits; its second)
    };
    static_assert(sizeof(MonsterGuard) == 0x20);
    static_assert(offsetof(MonsterGuard, used) == 0x0);
    static_assert(offsetof(MonsterGuard, frameFrom) == 0x8);
    static_assert(offsetof(MonsterGuard, frameTo) == 0x14);
    // </view MonsterGuard>
    // <view CMonstorUnit>
    // The dungeon's monsters (CMonstorUnit, 0x60750 bytes: 16 model allocator pointers at + 0, their base models and the 16 units on the floor, set up, moved, hit and drawn; one, MainMonstorUnit, reached through nowMonstorUnit; src/monstorunit.cpp, dunmain.cpp, dunmove.cpp): a typed view.
    struct CMonstorUnit
    {
        uint32_t allocs[16]; // + 0x0: the units' data allocators (CDataAlloc2 *: the dungeon's 16 at 0x1F066E0, each given 0x753 blocks; BtLoadMonstor and the floor's set-up point them)
        uint32_t frame; // + 0x40: a frame (CFrame *) Step places at a unit's position to pick the polygons near it (CFrame::PickUpNearPoly)
        uint32_t uraDungeon; // + 0x44: the floor is the back dungeon's (CleanViewMonstor's argument, btUraDungeon): Step and SetKey change the units' values with it
        uint32_t baseModelCount; // + 0x48: the base models set up (SetupBaseModel adds one); ArrangementPos picks a random one below it
        uint32_t liveCount; // + 0x4C: the units on the floor (SetupViewMonstor adds one, CheckDmg takes one on a kill, 0 from CleanViewMonstor); SetKey needs at least 2
        uint32_t word50[16]; // + 0x50: a word per unit: SetupViewMonstor clears the unit's; Step runs the unit's script at label 0x32 (or 0x64) by it
        uint32_t currentUnit; // + 0x90: the unit Step, CheckDmg, the draws and the checks are working on (Step's loop index)
        uint32_t pendingEvent; // + 0x94: the battle event to run next (-1 none): set by the monster scripts' STATUS_SET_EVENT and RUN_SCRIPT, -1 by GameInit and MoveChara
        uint32_t stepHeld; // + 0x98: set by Step(1), which then skips the monsters' frame; the next Step(0) first runs a pass over the 16 units and clears it; DrawMonstor draws the units while it is set
        uint8_t gap09C[0x4];
        MonsterModel baseModels[9]; // + 0xA0: the base models (SetupBaseModel sets one up, CCharacter::InitializeTexAnime on its character; the units are copied from them)
        MonsterParams params[9]; // + 0x1DE30: the base models' parameters (SetupBaseModel's memcpy; SetupViewMonstor copies the unit's base model's into its slot)
        uint32_t baseData[9]; // + 0x1E3AC: where SetupBaseModel copies each base model's loaded file (the CDataAlloc2's free point: its + 0x00 plus its + 0x08 x 16, then Alloc)
        MonsterSlot slots[16]; // + 0x1E3D0: the 16 units' records
        MonsterModel units[16]; // + 0x1FCD0: the 16 units on the floor (CObject::operator= from a base model, then its character's members one by one)
        CRunScript scripts[16]; // + 0x54DD0: the units' scripts (BtSetEventScript sets one up; Step and SetupViewMonstor run the unit's with CRunScript::run)
        MonsterUnitWork work[16]; // + 0x55250: the units' hit records
        DamageCols dmgCols[16]; // + 0x5A350: the units' attack spheres (SET_DMG_COL, SET_DMG_PARA)
        MoveCols movCols[16]; // + 0x5D850: the units' blocking spheres (SET_MOV_COL)
        MonsterSounds sounds[16]; // + 0x5EE50: the units' sounds (SoundCheck)
        MonsterShot shots[16]; // + 0x5FF50: the units' SET_SHOT shots
        MonsterShot shots2[16]; // + 0x60250: the units' SET_SHOT2 shots
        MonsterGuard guards[16]; // + 0x60550: the units' guard windows (_SET_GUARD_FRAME)
    };
    static_assert(sizeof(CMonstorUnit) == 0x60750);
    static_assert(offsetof(CMonstorUnit, allocs) == 0x0);
    static_assert(offsetof(CMonstorUnit, baseModels) == 0xA0);
    static_assert(offsetof(CMonstorUnit, slots) == 0x1E3D0);
    static_assert(offsetof(CMonstorUnit, units) == 0x1FCD0);
    static_assert(offsetof(CMonstorUnit, scripts) == 0x54DD0);
    static_assert(offsetof(CMonstorUnit, work) == 0x55250);
    static_assert(offsetof(CMonstorUnit, params) == 0x1DE30);
    static_assert(offsetof(CMonstorUnit, baseData) == 0x1E3AC);
    static_assert(offsetof(CMonstorUnit, sounds) == 0x5EE50);
    static_assert(offsetof(CMonstorUnit, shots) == 0x5FF50);
    static_assert(offsetof(CMonstorUnit, shots2) == 0x60250);
    static_assert(offsetof(CMonstorUnit, dmgCols) == 0x5A350);
    static_assert(offsetof(CMonstorUnit, movCols) == 0x5D850);
    static_assert(offsetof(CMonstorUnit, guards) == 0x60550);
    // the dungeon's monster units' table (MainMonstorUnit, 0x1DF87D0 in the dungeon overlay's .bss; nowMonstorUnit)
    constexpr uint32_t kMainMonstorUnit = 0x1DF87D0; // in the dungeon overlay
    inline CMonstorUnit &mainMonstorUnit(uint8_t *ram) { return *Ptr<CMonstorUnit>{ram, kMainMonstorUnit}; }
    static_assert(offsetof(CMonstorUnit, frame) == 0x40);
    static_assert(offsetof(CMonstorUnit, uraDungeon) == 0x44);
    static_assert(offsetof(CMonstorUnit, baseModelCount) == 0x48);
    static_assert(offsetof(CMonstorUnit, liveCount) == 0x4C);
    static_assert(offsetof(CMonstorUnit, word50) == 0x50);
    static_assert(offsetof(CMonstorUnit, currentUnit) == 0x90);
    static_assert(offsetof(CMonstorUnit, pendingEvent) == 0x94);
    static_assert(offsetof(CMonstorUnit, stepHeld) == 0x98);
    // </view CMonstorUnit>

    // <view CMotionModel>
    // A model with motions (CMotionModel: its frame and its current, last and requested motion; src/hitmark.cpp): a typed view.
    struct CMotionModel
    {
        uint32_t frame; // + 0x00: the model's frame (CFrame *; Draw skips at 0; SetMotionEX's frame)
        uint8_t gap004[0x1C];
        uint32_t motionTime; // + 0x20: the embedded MOTION_STATE's time (float bits): LoadPack starts it at the MOTION_INFO table's first entry's start frame
        uint8_t gap024[0x4];
        uint32_t blendStep; // + 0x28: the embedded MOTION_STATE's + 0x08, the blend's step a call (float bits; 1.0 from LoadPack; SetMotionEX adds it to the blend at + 0x24)
        uint8_t gap02C[0x4];
        uint32_t nextKey; // + 0x30: the embedded MOTION_STATE's + 0x10 (nextKey): Step sets it to the requested motion's startFrame when the motion changes
        uint32_t motionNow; // + 0x34: the motion playing (written to the MOTION_STATE at +0x20's +0x14; Step copies +0x90 into it)
        uint32_t motionLast; // + 0x38: the motion before (the MOTION_STATE's +0x18; SetMotionEX copies +0x34 into it; when they differ Step takes the new motion's start frame into +0x30)
        uint32_t blending; // + 0x3C: the embedded MOTION_STATE's + 0x1C, set while blending into a new motion (SetMotionEX; 0 from LoadPack)
        uint8_t gap040[0x30];
        uint32_t frameInfo; // + 0x70: the frame info (tagFRAME_INF *) Step hands SetMotionEX as its last argument (which passes it on to MotionProc2)
        uint32_t motionInfo; // + 0x74: the motion table (MOTION_INFO *, 16 bytes an entry: start and end frames first; LoadPack's MOTION_INFO argument)
        uint8_t gap078[0x18];
        uint32_t motionRequest; // + 0x90: the motion asked for: an index into the MOTION_INFO table at +0x74, 16 bytes each (LoadPack sets 0)
    };
    static_assert(sizeof(CMotionModel) == 0x94);
    static_assert(offsetof(CMotionModel, frameInfo) == 0x70);
    static_assert(offsetof(CMotionModel, nextKey) == 0x30);
    static_assert(offsetof(CMotionModel, frame) == 0x0);
    static_assert(offsetof(CMotionModel, motionTime) == 0x20);
    static_assert(offsetof(CMotionModel, blendStep) == 0x28);
    static_assert(offsetof(CMotionModel, motionNow) == 0x34);
    static_assert(offsetof(CMotionModel, motionLast) == 0x38);
    static_assert(offsetof(CMotionModel, blending) == 0x3C);
    static_assert(offsetof(CMotionModel, motionInfo) == 0x74);
    static_assert(offsetof(CMotionModel, motionRequest) == 0x90);
    // </view CMotionModel>

    // <view NpcSeq>
    // One of a villager's queued moves (0x50 bytes; CNPCharacter's ring of 8 from + 0x11C0: SetSeq and SetWait fill
    // the next (GetNextSeq), PlaySeq plays the one at seqNow; src/character.cpp, src/misc.cpp).
    struct NpcSeq
    {
        uint32_t kind; // + 0x00: 1 walk to target (SetSeq), 2 wait (SetWait); 0 cleared (ClearSeq). PlaySeq skips any other
        uint32_t waitFrames; // + 0x04: a wait's frames left (SetWait's argument; PlaySeq counts it down and moves on below 0)
        uint8_t gap008[0x8];
        FVector target; // + 0x10: a walk's target point (SetSeq's vector; PlaySeq walks toward its x and z)
        uint32_t speed; // + 0x20: a walk's step per frame (float bits; SetSeq's float: PlaySeq scales the direction by it and stops once nearer than it)
        uint32_t speed2; // + 0x24: SetSeq's float again (unread by PlaySeq)
        uint32_t speed3; // + 0x28: SetSeq's float again (unread by PlaySeq)
        uint8_t gap02C[0x24];
    };
    static_assert(sizeof(NpcSeq) == 0x50);
    static_assert(offsetof(NpcSeq, kind) == 0x0);
    static_assert(offsetof(NpcSeq, waitFrames) == 0x4);
    static_assert(offsetof(NpcSeq, target) == 0x10);
    static_assert(offsetof(NpcSeq, speed) == 0x20);
    static_assert(offsetof(NpcSeq, speed2) == 0x24);
    static_assert(offsetof(NpcSeq, speed3) == 0x28);
    // </view NpcSeq>

    // <view CNPCharacter>
    // A town villager (CNPCharacter, 0x14A0 bytes (the villagers are an array of them, src/editin.cpp kVillagerSize): a CCharacter, 0x11B0 bytes, with a ring of 8 action sequences of 0x50 bytes from + 0x11C0 (walk to a place or wait), its name, flags and fade; src/character.cpp, src/misc.cpp): a typed view.
    struct CNPCharacter
    {
        uint32_t mass; // + 0x0: its mass (float bits; CObject's)
        uint8_t gap004[0xC];
        FVector position; // + 0x10: its position (CObject's)
        FVector velocity; // + 0x20: its velocity (CObject's)
        FVector acceleration; // + 0x30: its acceleration (CObject's)
        FVector gravity; // + 0x40: its gravity (CObject's)
        FVector moment; // + 0x50: its moment (CObject's)
        uint32_t rotX; // + 0x60: its rotation's x (float bits; CObject's)
        uint32_t rotY; // + 0x64: the CCharacter's rotation's y (float bits): PlaySeq turns it toward the walk's target (AngleInterpolate) and sets the rotation
        uint32_t rotZ; // + 0x68: its rotation's z (float bits; CObject's)
        uint32_t rotW; // + 0x6C: its rotation's w (CObject's)
        FVector rotVelocity; // + 0x70: its rotation's velocity (CObject's)
        FVector rotAcceleration; // + 0x80: its rotation's acceleration (CObject's)
        FVector scale; // + 0x90: its scale (CObject's)
        uint32_t vtable; // + 0xA0: the vtable pointer (CCharacter's 0x2A12B0, then CNPCharacter's 0x2A13C0, set by the constructor); PlaySeq calls its entries
        uint8_t gap0A4[0xC];
        uint32_t wordB0; // + 0xB0: used by Initialize (it sets 7.0, a float)
        uint32_t shopTalkScale; // + 0xB4: the CCharacter's talk height scale (float bits; the event camera's raised targets scale it by 0x2A1B1C's float)
        uint8_t gap0B8[0x4];
        uint32_t rootFrame; // + 0xBC: the CCharacter's root frame (its model; 0 = none: Step, Draw and DrawShadow skip the villager)
        uint8_t gap0C0[0x4];
        uint32_t texName0; // + 0xC4: the CCharacter's first texture name (a pointer; _LOAD_CHARA_TEXTURE loads the textures only when it is set)
        uint8_t gap0C8[0xB98];
        uint32_t motionOverride; // + 0xC60: the CCharacter's motion override (float bits; PlaySeq sets -1.0)
        uint32_t motionFlags; // + 0xC64: the CCharacter's motion flags (PlaySeq clears them)
        uint32_t motionNo; // + 0xC68: the CCharacter's motion number (PlaySeq: 1 while walking, 0 when the walk or the wait ends)
        uint8_t gapC6C[0x74];
        uint32_t ambientR; // + 0xCE0: the light added to the ambient's red while the villager is drawn (float bits; cleared by Initialize)
        uint32_t ambientG; // + 0xCE4: the light added to the ambient's green (float bits)
        uint32_t ambientB; // + 0xCE8: the light added to the ambient's blue (float bits)
        uint32_t fade; // + 0xCEC: the villager's fade (float bits, 0..128; the ambient's alpha in Draw; Step raises it while shown, lowers it while not; drawn only above 0)
        uint8_t gapCF0[0x4C0];
        uint32_t seqOn; // + 0x11B0: set by ClearSeq: PlaySeq plays the sequences only while set (the town clears it for a moment around a step)
        uint32_t seqNow; // + 0x11B4: the sequence playing (0..7 in the ring from + 0x11C0; NextSeq moves it on while it differs from seqNext)
        uint32_t seqNext; // + 0x11B8: the ring's next free sequence (0..7; GetNextSeq hands it out and moves it on)
        uint8_t gap11BC[0x4];
        NpcSeq seqs[8]; // + 0x11C0: the queued moves, a ring (seqNow plays, seqNext is filled next)
        uint32_t partsNo; // + 0x1440: the map part the villager belongs to (its VillagerInfo's partsNo, copied by EdLoadVillager's callers and EdInitVillagerOnOff; -1 with no info; cleared by Initialize)
        uint32_t talkInfo; // + 0x1444: the villager's own talk info id: EdTalkModeInit returns 0 (no talk) when it is below 0 and uses it when its info argument is below 0
        uint8_t name; // + 0x1448: the villager's name (a string, EdLoadVillager copies it; its first byte cleared by Initialize)
        uint8_t gap1449[0x1F];
        uint32_t word1468; // + 0x1468: used by Initialize (cleared)
        uint32_t on; // + 0x146C: set while the villager is in use: Step, Draw, DrawShadow, PickUpPoly and the town skip it while clear
        uint32_t homeReady; // + 0x1470: whether the villager's part is in the town and ready (EdInitVillagerOnOff: 1 when the part is placed and its entry is set, or its completion event is done; edrun sets 1 on loading); the town draws and steps a villager only while it is above 0
        uint32_t shown; // + 0x1474: set: Step fades the villager in (else out), steps its motion and its shadow is drawn
        uint32_t stepHidden; // + 0x1478: set: Step steps the motion even while the villager is not shown
        uint32_t talkVariants; // + 0x147C: set: talking to the villager picks one of 3 variants of its talk by rand (edevent)
        uint32_t word1480; // + 0x1480: used by Initialize (cleared)
        uint32_t fadeStep; // + 0x1484: the fade's step per frame (int; cleared by Initialize)
        uint32_t fadeStepOnce; // + 0x1488: a one-frame fade step (int; above 0 it is used instead of fadeStep, then Step sets it back to -1)
        uint32_t textureGroup; // + 0x148C: the villager's texture group (CTextureManager::ReloadTexture's; kept by EdLoadVillager; cleared by Initialize)
        uint32_t word1490; // + 0x1490: used by Initialize (set to -1)
        uint8_t gap1494[0xC];
    };
    static_assert(offsetof(CNPCharacter, shopTalkScale) == 0xB4);
    static_assert(offsetof(CNPCharacter, texName0) == 0xC4);
    static_assert(sizeof(CNPCharacter) == 0x14A0);
    static_assert(offsetof(CNPCharacter, scale) == 0x90);
    static_assert(offsetof(CNPCharacter, rotAcceleration) == 0x80);
    static_assert(offsetof(CNPCharacter, rotVelocity) == 0x70);
    static_assert(offsetof(CNPCharacter, rotW) == 0x6C);
    static_assert(offsetof(CNPCharacter, rotZ) == 0x68);
    static_assert(offsetof(CNPCharacter, rotX) == 0x60);
    static_assert(offsetof(CNPCharacter, moment) == 0x50);
    static_assert(offsetof(CNPCharacter, gravity) == 0x40);
    static_assert(offsetof(CNPCharacter, acceleration) == 0x30);
    static_assert(offsetof(CNPCharacter, velocity) == 0x20);
    static_assert(offsetof(CNPCharacter, position) == 0x10);
    static_assert(offsetof(CNPCharacter, mass) == 0x0);
    static_assert(offsetof(CNPCharacter, rotY) == 0x64);
    static_assert(offsetof(CNPCharacter, vtable) == 0xA0);
    static_assert(offsetof(CNPCharacter, wordB0) == 0xB0);
    static_assert(offsetof(CNPCharacter, rootFrame) == 0xBC);
    static_assert(offsetof(CNPCharacter, motionOverride) == 0xC60);
    static_assert(offsetof(CNPCharacter, motionFlags) == 0xC64);
    static_assert(offsetof(CNPCharacter, motionNo) == 0xC68);
    static_assert(offsetof(CNPCharacter, ambientR) == 0xCE0);
    static_assert(offsetof(CNPCharacter, ambientG) == 0xCE4);
    static_assert(offsetof(CNPCharacter, ambientB) == 0xCE8);
    static_assert(offsetof(CNPCharacter, fade) == 0xCEC);
    static_assert(offsetof(CNPCharacter, seqOn) == 0x11B0);
    static_assert(offsetof(CNPCharacter, seqs) == 0x11C0);
    static_assert(offsetof(CNPCharacter, seqNow) == 0x11B4);
    static_assert(offsetof(CNPCharacter, seqNext) == 0x11B8);
    static_assert(offsetof(CNPCharacter, partsNo) == 0x1440);
    static_assert(offsetof(CNPCharacter, talkInfo) == 0x1444);
    static_assert(offsetof(CNPCharacter, name) == 0x1448);
    static_assert(offsetof(CNPCharacter, word1468) == 0x1468);
    static_assert(offsetof(CNPCharacter, on) == 0x146C);
    static_assert(offsetof(CNPCharacter, homeReady) == 0x1470);
    static_assert(offsetof(CNPCharacter, shown) == 0x1474);
    static_assert(offsetof(CNPCharacter, stepHidden) == 0x1478);
    static_assert(offsetof(CNPCharacter, talkVariants) == 0x147C);
    static_assert(offsetof(CNPCharacter, word1480) == 0x1480);
    static_assert(offsetof(CNPCharacter, fadeStep) == 0x1484);
    static_assert(offsetof(CNPCharacter, fadeStepOnce) == 0x1488);
    static_assert(offsetof(CNPCharacter, textureGroup) == 0x148C);
    static_assert(offsetof(CNPCharacter, word1490) == 0x1490);
    // EdVillager: the town's villagers (their index a pointer's distance from here over 0x14A0: EdTalkEvent)
    constexpr uint32_t kEdVillager = 0x1D25B90; // 10 of them
    inline CNPCharacter &edVillager(uint8_t *ram, uint32_t i) { return *Ptr<CNPCharacter>{ram, kEdVillager + i * 0x14A0}; }
    // </view CNPCharacter>

    // <view CObject>
    // A moving object (CObject: its mass, position, velocity, acceleration, gravity, moment, rotation with its velocity and acceleration, and scale, the vtable after them; the base of CCharacter; src/object.cpp): a typed view.
    struct CObject
    {
        uint32_t mass; // + 0x0: its mass (float bits; CObject's SetMass, Initialize's argument)
        uint8_t gap004[0xC];
        FVector position; // + 0x10: its position (CObject's: the setters write x, y, z)
        FVector velocity; // + 0x20: its velocity (CObject's)
        FVector acceleration; // + 0x30: its acceleration (CObject's)
        FVector gravity; // + 0x40: its gravity (CObject's)
        FVector moment; // + 0x50: its moment (CObject's; 1.0 each from Initialize)
        FVector rotation; // + 0x60: its rotation (CObject's: Euler angles, radians)
        FVector rotVelocity; // + 0x70: its rotation's velocity (CObject's)
        FVector rotAcceleration; // + 0x80: its rotation's acceleration (CObject's)
        FVector scale; // + 0x90: its scale (CObject's: 1.0 each from Initialize)
        uint32_t vtable; // + 0xA0: the vtable pointer (CObject's, 0x2A15D0), set by the constructor; a derived class's constructor replaces it (CCharacter's 0x2A12B0)
    };
    static_assert(sizeof(CObject) == 0xA4);
    static_assert(offsetof(CObject, scale) == 0x90);
    static_assert(offsetof(CObject, rotAcceleration) == 0x80);
    static_assert(offsetof(CObject, rotVelocity) == 0x70);
    static_assert(offsetof(CObject, rotation) == 0x60);
    static_assert(offsetof(CObject, moment) == 0x50);
    static_assert(offsetof(CObject, gravity) == 0x40);
    static_assert(offsetof(CObject, acceleration) == 0x30);
    static_assert(offsetof(CObject, velocity) == 0x20);
    static_assert(offsetof(CObject, position) == 0x10);
    static_assert(offsetof(CObject, mass) == 0x0);
    static_assert(offsetof(CObject, vtable) == 0xA0);
    // </view CObject>

    // <view CObjectFrame>
    // An object drawn with a frame (CObjectFrame: a CObject, its place, rotation and scale given to up to four frames, one per level of detail; the map's objects; src/object.cpp, src/mapobject.cpp): a typed view.
    struct CObjectFrame
    {
        uint32_t mass; // + 0x0: its mass (float bits; CObject's SetMass, Initialize's argument)
        uint8_t gap004[0xC];
        FVector position; // + 0x10: its position (CObject's: the setters write x, y, z)
        FVector velocity; // + 0x20: its velocity (CObject's)
        FVector acceleration; // + 0x30: its acceleration (CObject's)
        FVector gravity; // + 0x40: its gravity (CObject's)
        FVector moment; // + 0x50: its moment (CObject's; 1.0 each from Initialize)
        uint32_t rotX; // + 0x60: the rotation's x (float bits; the base CObject's; SetRotation; Draw and DrawLOD hand it to CFrame::SetRotation)
        uint32_t rotY; // + 0x64: the rotation's y (float bits; the base CObject's)
        uint32_t rotZ; // + 0x68: the rotation's z (float bits; the base CObject's)
        uint32_t rotW; // + 0x6C: its rotation's w (CObject's)
        FVector rotVelocity; // + 0x70: its rotation's velocity (CObject's)
        FVector rotAcceleration; // + 0x80: its rotation's acceleration (CObject's)
        uint32_t scaleX; // + 0x90: the scale's x (float bits; the base CObject's; 1.0 from Initialize; Draw's CFrame::SetScale)
        uint32_t scaleY; // + 0x94: the scale's y (float bits; 1.0 from Initialize)
        uint32_t scaleZ; // + 0x98: the scale's z (float bits; 1.0 from Initialize)
        uint32_t scaleW; // + 0x9C: its scale's w (CObject's)
        uint32_t vtable; // + 0xA0: the vtable pointer (CObject's slot; OPMdsLoad calls its + 0x10 with a vector)
        uint8_t gap0A4[0xC];
        uint32_t frames[4]; // + 0xB0: the frames drawn, one per level of detail (CFrameVu1 *; CObjectFrame's: Initialize sets the first and zeroes the others, SetFrame sets one; Draw draws the first, DrawLOD picks one); the first: the frame drawn (CFrameVu1 *; Initialize's argument): the first of four, one per level of detail (+ 0xB0 + 4 i, SetFrame, FrameObjectOnOff), DrawLOD picking among them; 0: nothing drawn
        uint32_t changed; // + 0xC0: set to 1 by SetRotation, SetMoment, SetRotVelocity and SetRotAcceleration (0 from Initialize)
        uint32_t visible; // + 0xC4: 1 from Initialize; 0: Draw and DrawLOD draw nothing
    };
    static_assert(sizeof(CObjectFrame) == 0xC8);
    static_assert(offsetof(CObjectFrame, vtable) == 0xA0);
    static_assert(offsetof(CObjectFrame, scaleW) == 0x9C);
    static_assert(offsetof(CObjectFrame, rotAcceleration) == 0x80);
    static_assert(offsetof(CObjectFrame, rotVelocity) == 0x70);
    static_assert(offsetof(CObjectFrame, rotW) == 0x6C);
    static_assert(offsetof(CObjectFrame, moment) == 0x50);
    static_assert(offsetof(CObjectFrame, gravity) == 0x40);
    static_assert(offsetof(CObjectFrame, acceleration) == 0x30);
    static_assert(offsetof(CObjectFrame, velocity) == 0x20);
    static_assert(offsetof(CObjectFrame, position) == 0x10);
    static_assert(offsetof(CObjectFrame, mass) == 0x0);
    static_assert(offsetof(CObjectFrame, rotX) == 0x60);
    static_assert(offsetof(CObjectFrame, rotY) == 0x64);
    static_assert(offsetof(CObjectFrame, rotZ) == 0x68);
    static_assert(offsetof(CObjectFrame, scaleX) == 0x90);
    static_assert(offsetof(CObjectFrame, scaleY) == 0x94);
    static_assert(offsetof(CObjectFrame, scaleZ) == 0x98);
    static_assert(offsetof(CObjectFrame, frames) == 0xB0);
    static_assert(offsetof(CObjectFrame, changed) == 0xC0);
    static_assert(offsetof(CObjectFrame, visible) == 0xC4);
    // </view CObjectFrame>

    // <view CPartsCursor>
    // The town editor's part cursor (CPartsCursor: its frame and the grid unit it is laid out by; src/editparts.cpp): a typed view.
    struct CPartsCursor
    {
        uint8_t gap000[0x4];
        uint32_t unitSize; // + 0x04: the grid unit's size (float bits; Draw lays the cursor out in tiles half a unit apart and scales the model by unit/100)
    };
    static_assert(sizeof(CPartsCursor) == 0x8);
    static_assert(offsetof(CPartsCursor, unitSize) == 0x4);
    // </view CPartsCursor>

    // <view CRunEffect>
    // The run's dust (CRunEffect: the puffs kicked up by a running character, eight from + 0x90 and + 0xB0; src/runeffect.cpp): a typed view.
    struct CRunEffect
    {
        uint32_t lit; // + 0x00: nonzero: Draw colours the dust by MGCalcColor's light (+ 80, 60, 40, clamped to 255) instead of grey 128 (Lighting's argument; 0 from the constructor)
    };
    static_assert(sizeof(CRunEffect) == 0x4);
    static_assert(offsetof(CRunEffect, lit) == 0x0);
    // </view CRunEffect>

    // <view CSHOT_FIREBAR>
    // The fire bar's shot (CSHOT_FIREBAR: 24 flames, each a position at + 16 i, a velocity at + 0x400 + 16 i, a turn at + 0x800 + 4 i, a size at + 0x900 + 4 i, a hit size at + 0xA00 + 4 i, a kind at + 0xB00 + 4 i and a state at + 0xC00 + 4 i; src/shotfirebar.cpp, src/btstatus.cpp): a typed view.
    struct CSHOT_FIREBAR
    {
        FVector pos[64]; // + 0x000: flame i's position (at firstFlame + i; Init lays them along its direction, Step moves them)
        FVector vel[64]; // + 0x400: flame i's velocity (Init: its direction scaled; Set: the way to its target over 1 + i / 2 frames)
        uint32_t turn[64]; // + 0x800: flame i's turn (float bits; 3 + a step per flame, plus a random part in Set; up by 0.06 a step; Draw's set3DCellModel angle)
        uint32_t fade[63]; // + 0x900: flame i's fade (float bits; 180 - 8 i to start, lowered each step; Draw hands set3DCellModel its integer, a byte)
        uint32_t word9FC; // + 0x9FC: used by Init: its first int argument, stored once after its loop in the slot just before the flames' hit sizes
        uint32_t hitSize[63]; // + 0xA00: flame i's hit size (Set's first int argument; Step's CCollisionData::Set)
        uint32_t wordAFC; // + 0xAFC: used by Init: its second int argument, stored once after its loop in the slot just before the flames' kinds
        uint32_t kind[64]; // + 0xB00: flame i's kind (Set's second int argument; Draw picks the texture cell by it: 0..4)
        uint32_t state[64]; // + 0xC00: flame i's state (0 alive, -1 dead: Rset kills them all)
        uint32_t firstFlame; // + 0xD00: the index Init and Set start at: flame i's position, velocity, turn and size are at this + i (only read here)
    };
    static_assert(sizeof(CSHOT_FIREBAR) == 0xD04);
    static_assert(offsetof(CSHOT_FIREBAR, pos) == 0x0);
    static_assert(offsetof(CSHOT_FIREBAR, vel) == 0x400);
    static_assert(offsetof(CSHOT_FIREBAR, turn) == 0x800);
    static_assert(offsetof(CSHOT_FIREBAR, fade) == 0x900);
    static_assert(offsetof(CSHOT_FIREBAR, word9FC) == 0x9FC);
    static_assert(offsetof(CSHOT_FIREBAR, hitSize) == 0xA00);
    static_assert(offsetof(CSHOT_FIREBAR, wordAFC) == 0xAFC);
    static_assert(offsetof(CSHOT_FIREBAR, kind) == 0xB00);
    static_assert(offsetof(CSHOT_FIREBAR, state) == 0xC00);
    static_assert(offsetof(CSHOT_FIREBAR, firstFlame) == 0xD00);
    // </view CSHOT_FIREBAR>

    // <view CMenuCursor>
    // The menus' cursors kept in the save (CMenuCursor, 0x2C bytes at CSaveData + 0x650: CSaveData::GetMenuCursor's
    // result; InitPos puts them back). A menu left with reset 0 stores where it was; opened again, it starts there.
    struct CMenuCursor
    {
        uint16_t reset; // + 0x00: the option menu's cursor setting (int16; 0 keeps the menus' places, else they start over)
        uint16_t cursor[10]; // + 0x02: each menu's board cursor (int16, 0 after InitPos): [0] the item menu's, [2] the weapon menu's, [3] the Atla select's
        uint16_t screen[10]; // + 0x16: each menu's screen (int16, -1 after InitPos): [0] the item menu's mode (4), [2] the weapon menu's screen (6), [3] the Atla select's page (0)
        uint16_t itemCategory; // + 0x2A: the item menu's category (int16, 0 after InitPos)
    };
    static_assert(sizeof(CMenuCursor) == 0x2C);
    static_assert(offsetof(CMenuCursor, reset) == 0x0);
    static_assert(offsetof(CMenuCursor, cursor) == 0x2);
    static_assert(offsetof(CMenuCursor, screen) == 0x16);
    static_assert(offsetof(CMenuCursor, itemCategory) == 0x2A);
    // </view CMenuCursor>

    // <view SaveFishRank>
    // A fishing rank in the save data (CSaveData + 0x1E0, 64 of them, 16 bytes each; GetFishingRank returns one, 0 when its size is 0 or less or its fish negative).
    struct SaveFishRank
    {
        uint32_t fish; // + 0x00: the fish (SetFishingRank's int; negative: none)
        uint32_t size; // + 0x04: its size (float bits; SetFishingRank fills the first empty rank, else replaces the smallest when bigger, then sorts them biggest first)
        uint32_t word08; // + 0x08: moved with the rank by SetFishingRank's sort
        uint32_t word0C; // + 0x0C: moved with the rank by SetFishingRank's sort
    };
    static_assert(sizeof(SaveFishRank) == 0x10);
    static_assert(offsetof(SaveFishRank, fish) == 0x0);
    static_assert(offsetof(SaveFishRank, size) == 0x4);
    static_assert(offsetof(SaveFishRank, word08) == 0x8);
    static_assert(offsetof(SaveFishRank, word0C) == 0xC);
    // </view SaveFishRank>

    // <view SavePartInfo>
    // A Georama part's saved info (a town's SaveGround + 0x68, 24 of them; GetEditPartsInfo returns one): what CEditPartsInfo::Save keeps of an EditPartRecord, and Load puts back.
    struct SavePartInfo
    {
        uint32_t flags; // + 0x00: the record's flags (EditPartRecord.flags: bit 0 the completion event)
        uint16_t inUse; // + 0x04: the part is available (EditPartRecord.inUse; AtraPartsGet sets 1, the users' save clears it)
        uint16_t placedCount; // + 0x06: the pieces placed (EditPartRecord.placedCount)
        uint16_t totalCount; // + 0x08: the pieces in all (EditPartRecord.totalCount; AtraPartsGet sets it from the Atla data: 5, or the request's count + 5; Load takes it when above 0)
        uint16_t piecesGot[6]; // + 0x0A: the pieces' tips got (EditPartPiece.got of each)
        uint8_t gap016[0x2];
    };
    static_assert(sizeof(SavePartInfo) == 0x18);
    static_assert(offsetof(SavePartInfo, flags) == 0x0);
    static_assert(offsetof(SavePartInfo, inUse) == 0x4);
    static_assert(offsetof(SavePartInfo, placedCount) == 0x6);
    static_assert(offsetof(SavePartInfo, totalCount) == 0x8);
    static_assert(offsetof(SavePartInfo, piecesGot) == 0xA);
    // </view SavePartInfo>

    // <view SaveGrdNpc>
    // A villager's saved data (12 bytes: a town's SaveGround + 0xAC8, 20 of them, or CSaveData + 0x52CC for the maps listed at 0x25DF50; GetGrdNPCData returns one).
    struct SaveGrdNpc
    {
        uint32_t flags; // + 0x00: flags: bit 1 talked to (EdTalkMode sets it, AlreadyPeopleTalk reads it)
        uint32_t word04; // + 0x04
        uint32_t talkMes; // + 0x08: the talk message (_SSET_NPC_TALK_MES sets it, _SGET_NPC_TALK_MES and AlreadyPeopleTalk read it)
    };
    static_assert(sizeof(SaveGrdNpc) == 0xC);
    static_assert(offsetof(SaveGrdNpc, flags) == 0x0);
    static_assert(offsetof(SaveGrdNpc, word04) == 0x4);
    static_assert(offsetof(SaveGrdNpc, talkMes) == 0x8);
    // </view SaveGrdNpc>

    // <view SaveGround>
    // A town's saved Georama (CSaveData + 0x67C, 6 of them, 0xBB8 bytes each; GetGrdData returns one): the parts info's head, the parts' infos, the placed parts and the villagers.
    struct SaveGround
    {
        uint32_t goalCount; // + 0x00: the requests to meet (EditPartsInfo.goalCount; CEditPartsInfo::Save and Load)
        uint32_t requests[24]; // + 0x04: the requests' flags (EditPartsInfo.requests)
        uint32_t requestEvent; // + 0x64: the request event flag (_SSET_REQUEST_EVENT_FLAG sets it; the town editor reads it)
        SavePartInfo parts[24]; // + 0x68: the parts' infos (GetEditPartsInfo)
        TownPartsRecord placed[130]; // + 0x2A8: the parts placed (GetParts: up to the first negative partsNo; CEditGround::Save and Load)
        SaveGrdNpc npcs[20]; // + 0xAC8: the town's villagers (GetGrdNPCData)
    };
    static_assert(sizeof(SaveGround) == 0xBB8);
    static_assert(offsetof(SaveGround, goalCount) == 0x0);
    static_assert(offsetof(SaveGround, requests) == 0x4);
    static_assert(offsetof(SaveGround, requestEvent) == 0x64);
    static_assert(offsetof(SaveGround, parts) == 0x68);
    static_assert(offsetof(SaveGround, placed) == 0x2A8);
    static_assert(offsetof(SaveGround, npcs) == 0xAC8);
    // </view SaveGround>

    // <view SaveElemData>
    // An element's saved Atla chips (CSaveData + 0x4CCC, 6 of them, 256 bytes each; GetElemData returns one).
    struct SaveElemData
    {
        uint16_t chips[128]; // + 0x00: the chips got (int16; negative: empty; AtraChipGet puts one in the first empty)
    };
    static_assert(sizeof(SaveElemData) == 0x100);
    static_assert(offsetof(SaveElemData, chips) == 0x0);
    // </view SaveElemData>

    // <view SaveCharaName>
    // A character's name in the save data (64 bytes: CSaveData's six, GetCharaName; the name entry edits one through
    // its pointer, world: nameEnterName, a character code per half).
    struct SaveCharaName
    {
        uint16_t text[32]; // + 0x00: the name's characters (the font's codes; 0 ends it)
    };
    static_assert(sizeof(SaveCharaName) == 0x40);
    static_assert(offsetof(SaveCharaName, text) == 0x0);
    // </view SaveCharaName>

    // <view CStockItem>
    // The stock (CStockItem, 0x21C0 bytes: the save data's + 0xE0A8, CSaveData::GetStockItem; src/stockitem.cpp): the
    // items, the weapons and the attachments kept, each at a place (SearchSpace, SetItemToPos, SetWepToPos, ...).
    struct CStockItem
    {
        uint16_t items[60]; // + 0x00: the items kept (item numbers, 132..255 a kept one: SearchSpace; GetItemInfo, SetItemToPos swap them)
        uint16_t counts[60]; // + 0x78: how many of each (the same places)
        WeaponHave weapons[30]; // + 0xF0: the weapons kept (WEAPON_HAVE; its item number 257 or more a kept one: SearchSpace; SetWepToPos, GetWeaponInfo copy them)
        AttachList attachments[30]; // + 0x1E00: the attachments kept (ATTACH_LIST; its item number 81 or more a kept one; SetAttachToPos, GetAttachInfo)
    };
    static_assert(sizeof(CStockItem) == 0x21C0);
    static_assert(offsetof(CStockItem, items) == 0x0);
    static_assert(offsetof(CStockItem, counts) == 0x78);
    static_assert(offsetof(CStockItem, weapons) == 0xF0);
    static_assert(offsetof(CStockItem, attachments) == 0x1E00);
    // </view CStockItem>

    // <view CSaveData>
    // The save data (CSaveData, 0x131C0 bytes: the configuration, the names, the time of day, play time, day count, fishing points and ranks, the menu cursor, the towns' Georamas, the Atla chips, the dungeon status, the stock, the game and map flags; src/csavedata.cpp): a typed view.
    struct CSaveData
    {
        uint8_t gap000[0x8];
        uint32_t clockOption; // + 0x08: config entry 2: the town's clock (drawn when 0 or less; the option menu's row 5)
        uint32_t daySpeed; // + 0x0C: config entry 3: the town's day speed (halved when 0; the option menu's row 6)
        uint32_t messageSpeed; // + 0x10: config entry 4: the message speed (EdInitMesParam; the option menu's row 3)
        uint32_t soundMode; // + 0x14: config entry 5: the sound mode (CSound::SetStereoMode's flag set when 0; the option menu's row 4)
        uint32_t depthOfField; // + 0x18: config entry 6: the depth of field (the town's EdDrawDOF gets 1 when not 0, else 2; the option menu's row 12)
        uint32_t vibration; // + 0x1C: config entry 7: the vibration (CGamePad::VibrationEnable given it being 0 or less; the option menu's row 2)
        uint32_t monsterNames; // + 0x20: config entry 8: the monster names (MonsterNameDraw draws them when 0; the option menu's row 11)
        uint32_t damageNumbersA; // + 0x24: config entry 9: one kind of damage number (CHitValue::Draw skips the hits whose + 0x48 is 2 when 1; the option menu's row 9)
        uint32_t damageNumbersB; // + 0x28: config entry 10: the other kind of damage number (CHitValue::Draw skips it when 1; the option menu's row 8)
        uint32_t targetLife; // + 0x2C: config entry 11: the target's life bar (DrawTargetLife draws it when 0; the option menu's row 10)
        uint8_t gap030[0x8];
        uint32_t config14; // + 0x38: config entry 14: 1 after the save menu's choice 2, else 0 (SaveMenuKeyLoadConfig and main keep it across a load: saveMenuConfigRead)
        uint32_t config15; // + 0x3C: config entry 15: the minimap mode (an array of 18 config ints at +0x00; ConvertConfig fills it from dngStatus.minimapMode, + 0x9748; InvertConfig writes it back)
        uint32_t configCursorPos; // + 0x40: config entry 16: the menu cursor's position (the int16 at +0x650)
        uint32_t cardSlot; // + 0x44: config entry 17: the memory card slot of the save (the save menu's slot; McAccess.savedSlot)
        SaveCharaName charaNames[6]; // + 0x48: the characters' names (GetCharaName)
        uint32_t mapNo; // + 0x1C8: the map in play saved (main copies mapNo into it; TitleLoop's continue jumps to it, MapJump)
        uint32_t word1CC; // + 0x1CC: used by Initialize (-1 there)
        uint32_t nowTime; // + 0x1D0: the time of day (float bits; wraps at 12; AddNowTime turns the day when it passes 8.5)
        uint32_t playTime; // + 0x1D4: the play time in frames
        uint32_t day; // + 0x1D8: the day count (0..9998)
        uint32_t fishingPoints; // + 0x1DC: the fishing points (0..9999)
        SaveFishRank fishRanks[64]; // + 0x1E0: the fishing ranks (GetFishingRank, SetFishingRank)
        uint8_t gap5E0[0x70];
        CMenuCursor menuCursor; // + 0x650: the menu cursor (GetMenuCursor; the constructor places it, InitPos)
        SaveGround grounds[6]; // + 0x67C: the towns' Georamas (GetGrdData, GetEditPartsInfo, GetParts, GetGrdNPCData)
        SaveElemData elems[6]; // + 0x4CCC: the elements' Atla chips (GetElemData, AtraChipGet)
        SaveGrdNpc mapNpcs[6]; // + 0x52CC: the villagers of the maps listed at 0x25DF50 (14, 23, 11, 19, 42, 38: GetGrdNPCData for a town 11 or above)
        uint8_t gap5314[0xF8];
        CDngStatusData dngStatus; // + 0x540C: the dungeon status (GetDngStatus; CUserStatus)
        uint8_t gapDF2C[0x17C];
        CStockItem stock; // + 0xE0A8: the stock (GetStockItem, + 0x60B0 + 0x7FF8)
        uint32_t gameFlags[256]; // + 0x10268: the game flags (bits: GetGameFlag, SetGameFlag; 8192 of them)
        uint32_t gameIntFlags[32]; // + 0x10668: the int flags (GetGameIntFlag, SetGameIntFlag)
        uint32_t mapFlags[1280]; // + 0x106E8: the maps' flags (80 maps x 16 words of bits: GetMapFlag, SetMapFlag)
        uint32_t mapInitFlags[1280]; // + 0x11AE8: the maps' init flags (80 maps x 16 words of bits: GetMapInitFlag, SetMapInitFlag)
        uint16_t mapVisits[80]; // + 0x12EE8: the maps' visits (int16, capped at 9999: VisitMap adds its int)
        uint16_t dungeonQuests[6]; // + 0x12F88: the dungeons' quest counts (int16, capped at 9999: QuestDungeon adds its int)
        uint32_t mardanCatches; // + 0x12F94: the Mardan Garayan fish caught (EdMoveChara adds one for fish 5 or 0x11, then SetFishMardanGarayanNum; GetMardanGareyanFlag and _CHECK_MARDAN read it)
        uint32_t demonShaftQuest; // + 0x12F98: dungeon 6's (the Demon Shaft's) quest count (int, capped at 9999: QuestDungeon)
        uint8_t gap12F9C[0x224];
    };
    static_assert(sizeof(CSaveData) == 0x131C0);
    static_assert(offsetof(CSaveData, fishRanks) == 0x1E0);
    static_assert(offsetof(CSaveData, grounds) == 0x67C);
    static_assert(offsetof(CSaveData, elems) == 0x4CCC);
    static_assert(offsetof(CSaveData, mapNpcs) == 0x52CC);
    static_assert(offsetof(CSaveData, dngStatus) == 0x540C);
    static_assert(offsetof(CSaveData, stock) == 0xE0A8);
    static_assert(offsetof(CSaveData, gameFlags) == 0x10268);
    static_assert(offsetof(CSaveData, gameIntFlags) == 0x10668);
    static_assert(offsetof(CSaveData, mapFlags) == 0x106E8);
    static_assert(offsetof(CSaveData, mapInitFlags) == 0x11AE8);
    static_assert(offsetof(CSaveData, mapVisits) == 0x12EE8);
    static_assert(offsetof(CSaveData, dungeonQuests) == 0x12F88);
    static_assert(offsetof(CSaveData, mardanCatches) == 0x12F94);
    static_assert(offsetof(CSaveData, demonShaftQuest) == 0x12F98);
    static_assert(offsetof(CSaveData, clockOption) == 0x8);
    static_assert(offsetof(CSaveData, config14) == 0x38);
    static_assert(offsetof(CSaveData, cardSlot) == 0x44);
    static_assert(offsetof(CSaveData, daySpeed) == 0xC);
    static_assert(offsetof(CSaveData, messageSpeed) == 0x10);
    static_assert(offsetof(CSaveData, soundMode) == 0x14);
    static_assert(offsetof(CSaveData, depthOfField) == 0x18);
    static_assert(offsetof(CSaveData, vibration) == 0x1C);
    static_assert(offsetof(CSaveData, monsterNames) == 0x20);
    static_assert(offsetof(CSaveData, damageNumbersA) == 0x24);
    static_assert(offsetof(CSaveData, damageNumbersB) == 0x28);
    static_assert(offsetof(CSaveData, targetLife) == 0x2C);
    static_assert(offsetof(CSaveData, config15) == 0x3C);
    static_assert(offsetof(CSaveData, configCursorPos) == 0x40);
    static_assert(offsetof(CSaveData, charaNames) == 0x48);
    static_assert(offsetof(CSaveData, mapNo) == 0x1C8);
    static_assert(offsetof(CSaveData, word1CC) == 0x1CC);
    static_assert(offsetof(CSaveData, nowTime) == 0x1D0);
    static_assert(offsetof(CSaveData, playTime) == 0x1D4);
    static_assert(offsetof(CSaveData, day) == 0x1D8);
    static_assert(offsetof(CSaveData, fishingPoints) == 0x1DC);
    static_assert(offsetof(CSaveData, menuCursor) == 0x650);
    static_assert(offsetof(CSaveData, menuCursor.reset) == 0x650);
    // </view CSaveData>

    // <view CScFader>
    // The title's sprite fader: one level that fades in and out (src/title.cpp).
    struct CScFader
    {
        uint32_t level; // + 0x00: the fade level (int): In adds 2 and In2 adds 8 up to 128, Out takes 2 down to -4, Get(n) clamps it to 0..n, Skip sets 128
    };
    static_assert(sizeof(CScFader) == 0x4);
    static_assert(offsetof(CScFader, level) == 0x0);
    // </view CScFader>

    // <view CScriptInterpreter>
    // A script reader (CScriptInterpreter: walks a text script command by command, matching each command against a TAG_PARAM table (100 bytes each) and calls against an SPI_FUNC_PARAM table (104 bytes each), its argument strings kept in a 1024-byte buffer from + 0x18; src/misc.cpp): a typed view.
    struct CScriptInterpreter
    {
        uint32_t script; // + 0x00: the script's text (char *, SetScript)
        uint32_t scriptSize; // + 0x04: the script's length in bytes (SetScript; reading stops past it)
        uint32_t readPos; // + 0x08: the read position: the offset of the next character in the script (0 from SetScript)
        uint32_t command; // + 0x0C: the command just read: its index in the TAG_PARAM table (-1 = none or not a command; GetNextTAG returns it)
        uint32_t bufferUsed; // + 0x10: the bytes used in the argument string buffer from + 0x18 (0 from SetScript)
        uint32_t tagCount; // + 0x14: the TAG_PARAM table's entries (SetTAG)
        uint8_t gap018[0x400];
        uint32_t tags; // + 0x418: the TAG_PARAM table (SetTAG; 0 = none: GetNextTAG returns -1): each entry's first word the command's name, from + 4 its argument kinds
        uint32_t functions; // + 0x41C: the SPI_FUNC_PARAM table (SetFunction; 0 = none): each entry's first word the function's name
        uint32_t functionCount; // + 0x420: the SPI_FUNC_PARAM table's entries (SetFunction)
    };
    static_assert(sizeof(CScriptInterpreter) == 0x424);
    static_assert(offsetof(CScriptInterpreter, script) == 0x0);
    static_assert(offsetof(CScriptInterpreter, scriptSize) == 0x4);
    static_assert(offsetof(CScriptInterpreter, readPos) == 0x8);
    static_assert(offsetof(CScriptInterpreter, command) == 0xC);
    static_assert(offsetof(CScriptInterpreter, bufferUsed) == 0x10);
    static_assert(offsetof(CScriptInterpreter, tagCount) == 0x14);
    static_assert(offsetof(CScriptInterpreter, tags) == 0x418);
    static_assert(offsetof(CScriptInterpreter, functions) == 0x41C);
    static_assert(offsetof(CScriptInterpreter, functionCount) == 0x420);
    // </view CScriptInterpreter>

    // <view CSeireiKing>
    // The title's spirit-king light trail (CSeireiKing: a trail of 19 points with their ages, and a light; src/opening.cpp): a typed view.
    struct CSeireiKing
    {
        uint32_t trail0X; // + 0x00: the trail's newest point's x (float bits; Draw puts it at its argument plus a random jitter; an array of 19 x,y,z,w points that Step shifts along)
        uint32_t trail0Y; // + 0x04: the trail's newest point's y (float bits)
        uint32_t trail0Z; // + 0x08: the trail's newest point's z (float bits)
        uint8_t gap00C[0x124];
        uint32_t lightX; // + 0x130: the light's x (float bits; Draw2 copies its third argument; a vector at +0x130)
        uint32_t lightY; // + 0x134: the light's y (float bits)
        uint32_t lightZ; // + 0x138: the light's z (float bits)
        uint8_t gap13C[0xA0];
        uint32_t lightLevel; // + 0x1DC: the light's level (float bits; set3DSprite's byte value; Draw2 lowers it by 1 a call while above 0)
    };
    static_assert(sizeof(CSeireiKing) == 0x1E0);
    static_assert(offsetof(CSeireiKing, trail0X) == 0x0);
    static_assert(offsetof(CSeireiKing, trail0Y) == 0x4);
    static_assert(offsetof(CSeireiKing, trail0Z) == 0x8);
    static_assert(offsetof(CSeireiKing, lightX) == 0x130);
    static_assert(offsetof(CSeireiKing, lightY) == 0x134);
    static_assert(offsetof(CSeireiKing, lightZ) == 0x138);
    static_assert(offsetof(CSeireiKing, lightLevel) == 0x1DC);
    // </view CSeireiKing>

    // <view CShockWave>
    // A ground shock wave ring that grows and fades (drawn with the texture at 0x29CEB8 by set3DSprite).
    struct CShockWave
    {
        uint32_t posX; // + 0x00: the centre's x (float bits)
        uint8_t gap004[0x4];
        uint32_t posZ; // + 0x08: the centre's z (float bits)
        uint32_t posW; // + 0xC: the centre vector's w (float bits; SetBombEffect copies the centre in with sceVu0CopyVector, then sets 1.0)
        uint32_t sizeGrowth; // + 0x10: the size added at the full phase (float bits)
        uint32_t baseSize; // + 0x14: the starting size (float bits)
        uint32_t size; // + 0x18: the size now: baseSize + sizeGrowth*sin(phase) (float bits)
        uint32_t duration; // + 0x1C: the phase grows by pi/2 divided by this each step (float bits)
        uint32_t phase; // + 0x20: the phase, 0..pi/2 (float bits)
        uint32_t alpha; // + 0x24: 160*sin(phase), then minus 5 per step down to 0 (float bits)
        uint32_t active; // + 0x28: non-zero while the wave runs; cleared once it has faded
    };
    static_assert(sizeof(CShockWave) == 0x2C);
    static_assert(offsetof(CShockWave, posW) == 0xC);
    static_assert(offsetof(CShockWave, posX) == 0x0);
    static_assert(offsetof(CShockWave, posZ) == 0x8);
    static_assert(offsetof(CShockWave, sizeGrowth) == 0x10);
    static_assert(offsetof(CShockWave, baseSize) == 0x14);
    static_assert(offsetof(CShockWave, size) == 0x18);
    static_assert(offsetof(CShockWave, duration) == 0x1C);
    static_assert(offsetof(CShockWave, phase) == 0x20);
    static_assert(offsetof(CShockWave, alpha) == 0x24);
    static_assert(offsetof(CShockWave, active) == 0x28);
    // </view CShockWave>

    // <view CSprite>
    // A title-screen sprite (CSprite: a 12-point trail that moves along waypoints; src/title.cpp): a typed view.
    struct CSprite
    {
        uint32_t trailX0; // + 0x00: the trail's first x (float bits; an array of 12 at +0x00 that Move shifts along)
        uint8_t gap004[0x2C];
        uint32_t trailY0; // + 0x30: the trail's first y (float bits; an array of 12 at +0x30; the constructor sets 150)
        uint8_t gap034[0x2C];
        uint32_t heading; // + 0x60: the heading (float bits, radians; Move turns it toward the next waypoint and moves 7.5 a step)
        uint32_t started; // + 0x64: flag: the first Move has run (0 by the constructor and Init; Se returns it)
    };
    static_assert(sizeof(CSprite) == 0x68);
    static_assert(offsetof(CSprite, trailX0) == 0x0);
    static_assert(offsetof(CSprite, trailY0) == 0x30);
    static_assert(offsetof(CSprite, heading) == 0x60);
    static_assert(offsetof(CSprite, started) == 0x64);
    // </view CSprite>

    // <view CStealItem>
    // The items a monster's hit gives (CStealItem: up to eight, each a place from + 0x10 and a state; set by CMonstorUnit::CheckDmg, moved by Step, drawn spinning with one model; one at 0x1EA8300 in the dungeon overlay; src/monstorunit.cpp): a typed view.
    struct CStealItem
    {
        uint32_t model; // + 0x00: the items' model (CFrameVu1 *; Initialize's argument, the dungeon's dunKaraModel), set at each item's place and drawn
        uint8_t gap004[0xC];
        FVector pos[8]; // + 0x10: each item's place (Set copies the hit's point; Step bobs it, then moves it to the player at 0x1EA1D30)
        uint32_t baseY[8]; // + 0x90: each item's height to bob about (float bits; the hit point's y at Set)
        uint32_t speed[8]; // + 0xB0: each item's speed (float bits; 0.5 at Set; Step adds to it while it bobs and while it homes)
        uint32_t state[8]; // + 0xD0: each item's state: -1 none (Initialize), 0 bobbing up (Set), 1 flying to the player, 2 at the player (within 5.0); checkEvent hands a reached one's item over and frees it
        uint32_t wordF0[8]; // + 0xF0: a word per item (-1 from Initialize); no other access seen
        uint32_t spinAngle; // + 0x110: the items' turn (float bits; Draw's CFrame::SetRotation; Step adds gp - 0x7A40 a frame, wrapping at gp - 0x7A80; 0 from Set)
        uint32_t phase[8]; // + 0x114: each item's bob phase (float bits; 0 at Set; y = baseY + 12 sin(phase); past gp - 0x7F38 it starts flying)
        uint32_t item[8]; // + 0x134: each item's item number (Set's argument; checkEvent returns it)
    };
    static_assert(sizeof(CStealItem) == 0x154);
    static_assert(offsetof(CStealItem, model) == 0x0);
    static_assert(offsetof(CStealItem, pos) == 0x10);
    static_assert(offsetof(CStealItem, baseY) == 0x90);
    static_assert(offsetof(CStealItem, speed) == 0xB0);
    static_assert(offsetof(CStealItem, state) == 0xD0);
    static_assert(offsetof(CStealItem, wordF0) == 0xF0);
    static_assert(offsetof(CStealItem, spinAngle) == 0x110);
    static_assert(offsetof(CStealItem, phase) == 0x114);
    static_assert(offsetof(CStealItem, item) == 0x134);
    // </view CStealItem>

    // <view CTexAnimeData>
    // A texture animation's entry (CTexAnimeData: a texture copied into another or scrolled, its source rectangle and destination, how long it lasts and the next entry; src/texanime.cpp): a typed view.
    struct CTexAnimeData
    {
        uint16_t kind; // + 0x00: the kind: 0 a texture copied over another (TEX_ANIME_DATA/DATA2), 1 a scroll (TEX_SCROLL_DATA); -1 by Initialize (int16)
        uint16_t group; // + 0x02: the animation group it belongs to (int16; the CFG's group when it was read)
        uint16_t duration; // + 0x04: frames it is shown before the slot moves to the next entry (int16; from the tag; -1 for a looping one: it stays)
        uint16_t enableSlot; // + 0x06: a slot TexAnime switches on (Enable) while this is current (int16; TEX_ANIME_DATA2's last argument, called its wait; -1 none)
        uint16_t srcGroup; // + 0x08: the source texture's group (int16; the first member of a 0x18-byte texture copy at +0x08, -1 none; TexAnime runs the entry only for its argument's group)
        uint16_t srcWidth; // + 0xA: the source texture's width (its CTextureTexAnime copy's; TexAnime compares it with srcW)
        uint16_t srcHeight; // + 0xC: the source texture's height (TexAnime compares it with srcH; EnterTexAnime flips y by it)
        uint16_t srcKind; // + 0xE: the source's pixel kind (1: 8 bits: a whole copy moves the palette too)
        uint64_t srcTex0; // + 0x10: the source texture's GS TEX0 register value (the CTextureTexAnime copy at + 0x08's + 0x08; EnterTexAnime copies it)
        uint64_t srcMipTbp1; // + 0x18: the source texture's GS MIPTBP1 register value (the CTextureTexAnime copy at + 0x08's + 0x10)
        uint16_t dstGroup; // + 0x20: the destination texture's group (int16; the first member of a 0x18-byte texture copy at +0x20, -1 none)
        uint8_t gap022[0x2];
        uint16_t dstHeight; // + 0x24: the destination texture's height (EnterTexAnime flips y by it)
        uint8_t gap026[0x2];
        uint64_t dstTex0; // + 0x28: the destination texture's GS TEX0 register value (the CTextureTexAnime copy at + 0x20's + 0x08)
        uint64_t dstMipTbp1; // + 0x30: the destination texture's GS MIPTBP1 register value (the CTextureTexAnime copy at + 0x20's + 0x10)
        uint16_t srcX; // + 0x38: the source rectangle's x (int16; k0; MGMoveImage's rectangle, plus the scroll's offset)
        uint16_t srcY; // + 0x3A: the source rectangle's y (int16; k1)
        uint16_t srcW; // + 0x3C: the source rectangle's width (int16; k2; the scroll's u wraps by it)
        uint16_t srcH; // + 0x3E: the source rectangle's height (int16; k3; the scroll's v wraps by it)
        uint16_t dstX; // + 0x40: the destination's x in the second texture (int16)
        uint16_t dstY; // + 0x42: the destination's y in the second texture (int16)
        uint32_t scrollU; // + 0x44: the scroll's u step a frame (float bits)
        uint32_t scrollV; // + 0x48: the scroll's v step a frame (float bits)
        uint32_t scrollOffU; // + 0x4C: the scroll's u offset so far (float bits; wraps by the width)
        uint32_t scrollOffV; // + 0x50: the scroll's v offset so far (float bits; wraps by the height)
        uint32_t next; // + 0x54: the next entry in the chain (CTexAnimeData *; 0 last: the slot goes back to its first entry)
    };
    static_assert(sizeof(CTexAnimeData) == 0x58);
    static_assert(offsetof(CTexAnimeData, dstHeight) == 0x24);
    static_assert(offsetof(CTexAnimeData, srcKind) == 0xE);
    static_assert(offsetof(CTexAnimeData, srcHeight) == 0xC);
    static_assert(offsetof(CTexAnimeData, srcWidth) == 0xA);
    static_assert(offsetof(CTexAnimeData, kind) == 0x0);
    static_assert(offsetof(CTexAnimeData, group) == 0x2);
    static_assert(offsetof(CTexAnimeData, duration) == 0x4);
    static_assert(offsetof(CTexAnimeData, enableSlot) == 0x6);
    static_assert(offsetof(CTexAnimeData, srcGroup) == 0x8);
    static_assert(offsetof(CTexAnimeData, srcTex0) == 0x10);
    static_assert(offsetof(CTexAnimeData, srcMipTbp1) == 0x18);
    static_assert(offsetof(CTexAnimeData, dstGroup) == 0x20);
    static_assert(offsetof(CTexAnimeData, dstTex0) == 0x28);
    static_assert(offsetof(CTexAnimeData, dstMipTbp1) == 0x30);
    static_assert(offsetof(CTexAnimeData, srcX) == 0x38);
    static_assert(offsetof(CTexAnimeData, srcY) == 0x3A);
    static_assert(offsetof(CTexAnimeData, srcW) == 0x3C);
    static_assert(offsetof(CTexAnimeData, srcH) == 0x3E);
    static_assert(offsetof(CTexAnimeData, dstX) == 0x40);
    static_assert(offsetof(CTexAnimeData, dstY) == 0x42);
    static_assert(offsetof(CTexAnimeData, scrollU) == 0x44);
    static_assert(offsetof(CTexAnimeData, scrollV) == 0x48);
    static_assert(offsetof(CTexAnimeData, scrollOffU) == 0x4C);
    static_assert(offsetof(CTexAnimeData, scrollOffV) == 0x50);
    static_assert(offsetof(CTexAnimeData, next) == 0x54);
    // </view CTexAnimeData>

    // <view CTexture>
    // A texture record (CTexture: its group, size, kind, name, GS TEX0 and TEX1 settings, pixels by mip level and palette; 0x50 bytes each in the CTextureManager from +0x10F8; src/texmanager.cpp): a typed view.
    struct CTexture
    {
        uint16_t group; // + 0x00: the texture group (block) it was entered in (int16)
        uint16_t width; // + 0x02: the width in texels (int16)
        uint16_t height; // + 0x04: the height in texels (int16)
        uint16_t kind; // + 0x06: the pixel kind (int16): 1 8-bit with a palette, 3 24-bit, 4 32-bit
        uint8_t name; // + 0x08: the name's first character (a 32-character string at +0x08; Initialize clears it)
        uint8_t gap009[0x1F];
        uint64_t tex0; // + 0x28: the GS TEX0 setting (its place, size and pixel format)
        uint64_t tex1; // + 0x30: the GS TEX1 setting (filtering and mipmap LOD; EnterTextureEX sets it when the texture has mip levels)
        uint32_t pixels; // + 0x38: level 0's pixels (an array of 4 level pointers at +0x38)
        uint32_t pixels1; // + 0x3C: mip level 1's pixels
        uint32_t pixels2; // + 0x40: mip level 2's pixels
        uint32_t pixels3; // + 0x44: mip level 3's pixels
        uint32_t palette; // + 0x48: the palette (8-bit textures; 0 none)
        uint32_t preSwizzled; // + 0x4C: flag: its 8-bit texels are stored pre-swizzled (EnterTextureEX's last argument)
    };
    static_assert(sizeof(CTexture) == 0x50);
    static_assert(offsetof(CTexture, group) == 0x0);
    static_assert(offsetof(CTexture, width) == 0x2);
    static_assert(offsetof(CTexture, height) == 0x4);
    static_assert(offsetof(CTexture, kind) == 0x6);
    static_assert(offsetof(CTexture, name) == 0x8);
    static_assert(offsetof(CTexture, tex0) == 0x28);
    static_assert(offsetof(CTexture, tex1) == 0x30);
    static_assert(offsetof(CTexture, pixels) == 0x38);
    static_assert(offsetof(CTexture, pixels1) == 0x3C);
    static_assert(offsetof(CTexture, pixels2) == 0x40);
    static_assert(offsetof(CTexture, pixels3) == 0x44);
    static_assert(offsetof(CTexture, palette) == 0x48);
    static_assert(offsetof(CTexture, preSwizzled) == 0x4C);
    // </view CTexture>

    // <view CTextureAnime>
    // A texture animation set: five 24-word tables, then the pool of CTexAnimeData entries it plays.
    struct CTextureAnime
    {
        uint32_t enabled[24]; // + 0x0: the slots' on flags (Enable sets 1, Disable 0; TexAnime skips a slot at 0; Initialize clears them)
        uint32_t first[24]; // + 0x60: the slots' first entries (CTexAnimeData *: NewTexAnimeGroupData sets it when 0; TexAnime goes back to it after the last)
        uint32_t last[24]; // + 0xC0: the slots' last entries (CTexAnimeData *: NewTexAnimeGroupData appends after it)
        uint32_t current[24]; // + 0x120: the slots' entries playing (CTexAnimeData *: TexAnime plays it and moves on through next; Disable resets it to first)
        uint32_t frames[24]; // + 0x180: the frames the slots' entries have been shown (TexAnime counts them unless texAnimeStopped; past the entry's duration it moves on and sets 0)
        uint32_t animeData; // + 0x1E0: the CTexAnimeData pool (0x58-byte entries; half 0 is -1 when free); set by Initialize(data, n)
        uint32_t animeDataCount; // + 0x1E4: the pool's entry count; set by Initialize
    };
    static_assert(sizeof(CTextureAnime) == 0x1E8);
    static_assert(offsetof(CTextureAnime, frames) == 0x180);
    static_assert(offsetof(CTextureAnime, current) == 0x120);
    static_assert(offsetof(CTextureAnime, last) == 0xC0);
    static_assert(offsetof(CTextureAnime, first) == 0x60);
    static_assert(offsetof(CTextureAnime, enabled) == 0x0);
    static_assert(offsetof(CTextureAnime, animeData) == 0x1E0);
    static_assert(offsetof(CTextureAnime, animeDataCount) == 0x1E4);
    // </view CTextureAnime>

    // <view CTextureBlock>
    // A texture block (CTextureBlock, 0x3C bytes: 72 in the texture manager from + 0x18, the textures loaded and sent to the GS together: their GS area and their pixels' range in the buffer; src/texmanager.cpp): a typed view.
    struct CTextureBlock
    {
        uint8_t byte00; // + 0x00: used by Initialize (cleared; the bytes up to + 0x20 are not reached otherwise)
        uint8_t gap001[0x1F];
        uint32_t vramStart; // + 0x20: the block's GS area's start (a GS block address; 0x1A40 when BeginEnterTextureBlock finds it 0)
        uint32_t vramEnd; // + 0x24: the block's GS area's end, where its next texture goes (0x1A40 when BeginEnterTextureBlock finds it 0; checked against the manager's limits)
        uint32_t loaded; // + 0x28: 1 once ReloadTexture has sent the block's textures to the GS (cleared by BeginEnterTextureBlock)
        uint32_t exEntered; // + 0x2C: 1 once EnterTextureEX enters a texture in the block
        uint32_t overwrittenTo; // + 0x30: how far another block's reload overwrote this block's GS area (ReloadTexture raises it to that block's end; 0 after this block's reload)
        uint32_t pixelStart; // + 0x34: the block's pixels' start in the manager's buffer (BeginEnterTextureBlock; 0 when the block got none)
        uint32_t pixelEnd; // + 0x38: the block's pixels' end in the manager's buffer (EndEnterTextureBlock; 0 when the block got none)
    };
    static_assert(sizeof(CTextureBlock) == 0x3C);
    static_assert(offsetof(CTextureBlock, byte00) == 0x0);
    static_assert(offsetof(CTextureBlock, vramStart) == 0x20);
    static_assert(offsetof(CTextureBlock, vramEnd) == 0x24);
    static_assert(offsetof(CTextureBlock, loaded) == 0x28);
    static_assert(offsetof(CTextureBlock, exEntered) == 0x2C);
    static_assert(offsetof(CTextureBlock, overwrittenTo) == 0x30);
    static_assert(offsetof(CTextureBlock, pixelStart) == 0x34);
    static_assert(offsetof(CTextureBlock, pixelEnd) == 0x38);
    // </view CTextureBlock>

    // <view CTextureManager>
    // The texture manager (CTextureManager: 72 texture blocks from + 0x18, 196 texture records from + 0x10F8, the pixel buffer from + 0x4E38; one, texManager; src/texmanager.cpp, src/texture.cpp): a typed view.
    struct CTextureManager
    {
        uint32_t lastRecord; // + 0x00: the highest texture record SearchTextureName looks through (1 from Initialize; 195, the last, once EnterTexture, EnterTextureEX or EnterFixTexture enters one)
        uint32_t word04; // + 0x04: used by Initialize (set to 0x2300; nothing else here reads it)
        uint32_t vramTop; // + 0x08: the GS memory's top for textures (Initialize's argument; copied to + 0x10 and + 0x14)
        uint32_t reloadedBlock; // + 0x0C: the texture block ReloadTexture last sent to the GS (-1 none: Initialize, or a block out of 0..71)
        uint32_t vramLimit; // + 0x10: the GS block address the blocks' textures may not pass (from + 0x8; EnterTexture and EnterTextureEX print and stop past it)
        uint32_t fixVramTop; // + 0x14: the fixed textures' GS address, counting down (Initialize's argument; EnterFixTexture takes each one's size off it; EndEnterTextureBlock stops when a block's end passes it)
        CTextureBlock blocks[72]; // + 0x18: the texture blocks (Initialize sets each one up and its GS area to 0x1A40)
        CTexture textures[196]; // + 0x10F8: the texture records (CTexture::Initialize each); record 0, named and given its id (-1) and GS TEX0 by Initialize, is the default texture
        uint32_t bufBase; // + 0x4E38: the pixel buffer's start (SetBuffer, aligned up to 128)
        uint32_t bufUsed; // + 0x4E3C: the pixel buffer's used 16-byte blocks (cleared by SetBuffer; the next free place is + 0x4E38 + this * 16)
        uint32_t bufSize; // + 0x4E40: the pixel buffer's size in 16-byte blocks (SetBuffer, less the alignment; EnterTexture stops when the used count reaches it)
        uint32_t defaultLoadList; // + 0x4E44: the default texture file list (LOADTEXTURE_INFO *; EnterTextureFile sets it, LoadTextureBlock(int, unsigned int *) loads it)
    };
    static_assert(sizeof(CTextureManager) == 0x4E48);
    static_assert(offsetof(CTextureManager, lastRecord) == 0x0);
    static_assert(offsetof(CTextureManager, word04) == 0x4);
    static_assert(offsetof(CTextureManager, vramTop) == 0x8);
    static_assert(offsetof(CTextureManager, reloadedBlock) == 0xC);
    static_assert(offsetof(CTextureManager, vramLimit) == 0x10);
    static_assert(offsetof(CTextureManager, fixVramTop) == 0x14);
    static_assert(offsetof(CTextureManager, blocks) == 0x18);
    static_assert(offsetof(CTextureManager, textures) == 0x10F8);
    static_assert(offsetof(CTextureManager, bufBase) == 0x4E38);
    static_assert(offsetof(CTextureManager, bufUsed) == 0x4E3C);
    static_assert(offsetof(CTextureManager, bufSize) == 0x4E40);
    static_assert(offsetof(CTextureManager, defaultLoadList) == 0x4E44);
    // </view CTextureManager>

    // <view CTextureTexAnime>
    // A texture animation frame's texture: a copy of a CTexture's id, size, kind and GS registers (Copy).
    struct CTextureTexAnime
    {
        uint16_t textureId; // + 0x00: the texture's id (CTexture +0)
        uint16_t width; // + 0x02: the texture's width
        uint16_t height; // + 0x04: the texture's height
        uint16_t kind; // + 0x06: the pixel kind (4 PSMCT32, 3 PSMCT24, 1 PSMT8; EnterTexture)
        uint64_t tex0; // + 0x08: the GS TEX0 register value (CTexture +0x28)
        uint64_t mipTbp1; // + 0x10: the GS MIPTBP1 register value (CTexture +0x30)
    };
    static_assert(sizeof(CTextureTexAnime) == 0x18);
    static_assert(offsetof(CTextureTexAnime, textureId) == 0x0);
    static_assert(offsetof(CTextureTexAnime, width) == 0x2);
    static_assert(offsetof(CTextureTexAnime, height) == 0x4);
    static_assert(offsetof(CTextureTexAnime, kind) == 0x6);
    static_assert(offsetof(CTextureTexAnime, tex0) == 0x8);
    static_assert(offsetof(CTextureTexAnime, mipTbp1) == 0x10);
    // </view CTextureTexAnime>

    // <view CVisual>
    // A frame's visual, the base of the drawn models (CVisual: two words and the vtable after them; CVisualVu1 and its kinds derive from it; src/frame.cpp): a typed view.
    struct CVisual
    {
        uint32_t word00; // + 0x00: used by Initialize, __as (cleared, copied)
        uint32_t word04; // + 0x04: used by Initialize, __as (cleared, copied)
        uint32_t vtable; // + 0x08: the vtable pointer (CVisual's, 0x2A1168), set by the constructor, which calls its + 8 entry
    };
    static_assert(sizeof(CVisual) == 0xC);
    static_assert(offsetof(CVisual, word00) == 0x0);
    static_assert(offsetof(CVisual, word04) == 0x4);
    static_assert(offsetof(CVisual, vtable) == 0x8);
    // </view CVisual>

    // <view CVisualMDTVu1>
    // A model's visual drawn through VU1 from MDT data (CVisualMDTVu1: a CVisualVu1 with the MDT data's address and two VU data buffers; src/visualmdt.cpp, src/frame.cpp): a typed view.
    struct CVisualMDTVu1
    {
        uint8_t gap000[0x8];
        uint32_t vtable; // + 0x08: the vtable pointer (CVisualMDTVu1's, 0x2A11A0), set by the constructor
        uint8_t gap00C[0xC];
        uint32_t vuData; // + 0x18: the VU data drawn (the base CVisualVu1's): DrawVu1 sets it to + 0x28 or + 0x2C by the frame's buffer index (gp - 0x7440), or to a fresh allocation
        uint32_t vuDataSize; // + 0x1C: the VU data's size in quadwords (the base CVisualVu1's)
        uint32_t mdtData; // + 0x20: the model's MDT data (SetMDTDataAddress, GetMDTDataAddress; RemakeData does nothing without it)
        uint32_t allocEachDraw; // + 0x24: nonzero: DrawVu1 draws from a fresh 64-aligned allocation of + 0x1C quadwords
        uint32_t vuData0; // + 0x28: the VU data for buffer index 0 (one of two, + 0x28 and + 0x2C, picked by gp - 0x7440)
        uint32_t vuData1; // + 0x2C: the VU data for buffer index 1
    };
    static_assert(sizeof(CVisualMDTVu1) == 0x30);
    static_assert(offsetof(CVisualMDTVu1, vtable) == 0x8);
    static_assert(offsetof(CVisualMDTVu1, vuData) == 0x18);
    static_assert(offsetof(CVisualMDTVu1, vuDataSize) == 0x1C);
    static_assert(offsetof(CVisualMDTVu1, mdtData) == 0x20);
    static_assert(offsetof(CVisualMDTVu1, allocEachDraw) == 0x24);
    static_assert(offsetof(CVisualMDTVu1, vuData0) == 0x28);
    static_assert(offsetof(CVisualMDTVu1, vuData1) == 0x2C);
    // </view CVisualMDTVu1>

    // <view CVisualShadow>
    // A model's shadow drawn on VU1 (a CVisualMDTVu1; these members are the base class's).
    struct CVisualShadow
    {
        uint8_t gap000[0x18];
        uint32_t vuData; // + 0x18: the VU data drawn from (set from +0x28/+0x2C, or to CreateVUdataShadow's buffer)
        uint32_t vuDataSize; // + 0x1C: the VU data's size in quadwords
        uint32_t mdtData; // + 0x20: the model's MDT data
        uint8_t gap024[0x4];
        uint32_t vuBuffer0; // + 0x28: VU data buffer 0 (picked by the frame's double-buffer index at gp-0x7440)
        uint32_t vuBuffer1; // + 0x2C: VU data buffer 1; DrawVu1 swaps the buffers around the clipped shadow draw when RenderInfo +0x320 is 2
    };
    static_assert(sizeof(CVisualShadow) == 0x30);
    static_assert(offsetof(CVisualShadow, vuData) == 0x18);
    static_assert(offsetof(CVisualShadow, vuDataSize) == 0x1C);
    static_assert(offsetof(CVisualShadow, mdtData) == 0x20);
    static_assert(offsetof(CVisualShadow, vuBuffer0) == 0x28);
    static_assert(offsetof(CVisualShadow, vuBuffer1) == 0x2C);
    // </view CVisualShadow>

    // <view CVisualVu1>
    // A visual drawn through VU1 (CVisualVu1: a CVisual with its VU data made from the model's MDT data, sent by a DMA reference; the base of CVisualMDTVu1 and CVisualShadow; src/frame.cpp, src/visualmdt.cpp): a typed view.
    struct CVisualVu1
    {
        uint8_t gap000[0x8];
        uint32_t vtable; // + 0x08: the vtable pointer (CVisual's 0x2A1168, then CVisualVu1's 0x2A11C0, set by the constructor, which calls its + 8 entry)
        uint8_t gap00C[0x4];
        uint32_t word10; // + 0x10: used by Initialize, __as (cleared, copied)
        uint32_t word14; // + 0x14: used by Initialize, __as (cleared, copied)
        uint32_t vuData; // + 0x18: the VU data's address (CreateVUdataFromMDT and CreateVUdataFromMDTRemake set it to their buffer; 0 = none: DrawVu1 draws nothing)
        uint32_t vuDataSize; // + 0x1C: the VU data's size in quadwords (set by CreateVUdataFromMDT and CreateVUdataFromMDTRemake; DrawVu1 puts it in a DMA ref tag, 0x30000000 | it, with vuData)
    };
    static_assert(sizeof(CVisualVu1) == 0x20);
    static_assert(offsetof(CVisualVu1, vtable) == 0x8);
    static_assert(offsetof(CVisualVu1, word10) == 0x10);
    static_assert(offsetof(CVisualVu1, word14) == 0x14);
    static_assert(offsetof(CVisualVu1, vuData) == 0x18);
    static_assert(offsetof(CVisualVu1, vuDataSize) == 0x1C);
    // </view CVisualVu1>

    // <view CWater>
    // A rippling water surface (CWater: a grid of heights in two buffers that Hamon steps as ripples and Shake disturbs, built into double-buffered VU data and drawn through its visual at + 0x70 and its frame (a CFrameVu1) at + 0xB0; src/water.cpp): a typed view.
    struct CWater
    {
        uint32_t rows; // + 0x00: the grid's rows (SetSize's first int; Shake wraps its first index by it)
        uint32_t columns; // + 0x04: the grid's points per row (SetSize's second int; the heights are indexed row x columns + column)
        uint32_t heights; // + 0x08: the current heights buffer (one of the two below, floats, one per point; Hamon swaps them each step)
        uint32_t heightsA; // + 0x0C: the first heights buffer (SetSize allocates it, rows x columns floats)
        uint32_t heightsB; // + 0x10: the second heights buffer (SetSize allocates it)
        uint8_t gap014[0xC];
        uint32_t cornerX; // + 0x20: the first corner's (SetVertex's first vector, 4 corners from + 0x20, 16 bytes each) x: the grid's origin (float bits)
        uint32_t cornerY; // + 0x24: the first corner's y (float bits; the heights are added to it)
        uint32_t cornerZ; // + 0x28: the first corner's z (float bits)
        uint8_t gap02C[0x34];
        uint32_t word60; // + 0x60: used by __as, __ct (cleared, copied)
        uint32_t vuDataA; // + 0x64: the first VU data buffer (SetSize builds it; DrawVu1 picks one of the two by the frame's parity)
        uint32_t vuDataB; // + 0x68: the second VU data buffer (SetSize builds it)
        uint8_t gap06C[0xC];
        uint32_t visualVtable; // + 0x78: the vtable pointer of the visual at + 0x70 (a CVisualVu1 kind, 0x2A1660), set by the constructor; DrawVu1 draws through its + 0x1C entry
        uint8_t gap07C[0xC];
        uint32_t visualVuData; // + 0x88: the visual's VU data address (its + 0x18; CreateVUData sets it to the buffer it builds)
        uint32_t visualVuDataSize; // + 0x8C: the visual's VU data size in quadwords (its + 0x1C; CreateVUData sets it)
        uint8_t red; // + 0x90: the water's color's red (0x80 from the constructor; SetColor; CopyParam copies the four as a word)
        uint8_t green; // + 0x91: its green
        uint8_t blue; // + 0x92: its blue
        uint8_t alpha; // + 0x93: its alpha
        uint32_t ripple; // + 0x94: the ripples' spread (float bits; SetParam's first; Hamon weights the four neighbours by its square)
        uint32_t damping; // + 0x98: the ripples' damping (float bits; SetParam's second; Hamon takes it x each point's change off)
        uint32_t heightScale; // + 0x9C: the heights' scale (float bits; SetParam's third; CreateVUData puts each vertex at the corner's y + height x it)
        uint32_t slopeScale; // + 0xA0: the slopes' scale (float bits; SetParam's fourth; CreateVUData shifts each vertex's texture coordinates by its height differences x it)
        uint32_t vuDataBuilt; // + 0xA4: set once SetSize has built the VU data: CreateVUData then only rewrites the vertices
    };
    static_assert(sizeof(CWater) == 0xA8);
    static_assert(offsetof(CWater, rows) == 0x0);
    static_assert(offsetof(CWater, columns) == 0x4);
    static_assert(offsetof(CWater, heights) == 0x8);
    static_assert(offsetof(CWater, heightsA) == 0xC);
    static_assert(offsetof(CWater, heightsB) == 0x10);
    static_assert(offsetof(CWater, cornerX) == 0x20);
    static_assert(offsetof(CWater, cornerY) == 0x24);
    static_assert(offsetof(CWater, cornerZ) == 0x28);
    static_assert(offsetof(CWater, word60) == 0x60);
    static_assert(offsetof(CWater, vuDataA) == 0x64);
    static_assert(offsetof(CWater, vuDataB) == 0x68);
    static_assert(offsetof(CWater, visualVtable) == 0x78);
    static_assert(offsetof(CWater, visualVuData) == 0x88);
    static_assert(offsetof(CWater, visualVuDataSize) == 0x8C);
    static_assert(offsetof(CWater, red) == 0x90);
    static_assert(offsetof(CWater, green) == 0x91);
    static_assert(offsetof(CWater, blue) == 0x92);
    static_assert(offsetof(CWater, alpha) == 0x93);
    static_assert(offsetof(CWater, ripple) == 0x94);
    static_assert(offsetof(CWater, damping) == 0x98);
    static_assert(offsetof(CWater, heightScale) == 0x9C);
    static_assert(offsetof(CWater, slopeScale) == 0xA0);
    static_assert(offsetof(CWater, vuDataBuilt) == 0xA4);
    // </view CWater>

    // <view CWeaponEffect>
    // A weapon's trail (CWeaponEffect: a ring of 32 point pairs taken from two frames of the weapon's model, the pair i at + 0x10 + 32 i, its fade at + 0x410 + 4 i and its flag at + 0x490 + 4 i, drawn as fading quads; src/monstorunit.cpp): a typed view.
    struct CWeaponEffect
    {
        uint32_t frameA; // + 0x00: the first frame the trail's points come from (CFrame *, found by name in InitSet's model; 0: nothing is set, stepped or drawn)
        uint32_t frameB; // + 0x04: the second frame (CFrame *, InitSet's second name); its point is the pair's second (+ 0x20 + 32 i)
        uint8_t gap008[0x50B];
        uint8_t color0Alpha; // + 0x513: the quad's first vertex colour's alpha (the previous pair's fade; four colours of 4 bytes from + 0x510, set3DColSprite's)
        uint8_t gap514[0x3];
        uint8_t color1Alpha; // + 0x517: the second vertex colour's alpha (the previous pair's fade)
        uint8_t gap518[0x3];
        uint8_t color2Alpha; // + 0x51B: the third vertex colour's alpha (the current pair's fade)
        uint8_t gap51C[0x3];
        uint8_t color3Alpha; // + 0x51F: the fourth vertex colour's alpha (the current pair's fade)
        uint32_t head; // + 0x520: the newest pair's index (0..31, a ring)
        uint32_t holdCount; // + 0x524: frames since Set (0 from Set; counted up to + 0x528, then + 0x52C falls)
        uint32_t holdFrames; // + 0x528: the frames the trail keeps its full fade (Set's int)
        uint32_t fade; // + 0x52C: the new pairs' fade (float bits; 255.0 from Set, down by + 0x530 a frame after the hold; at 0 no pair is added)
        uint32_t fadeFall; // + 0x530: what + 0x52C loses a frame after the hold (float bits; Set's second float)
        uint32_t pairFade; // + 0x534: what each pair's fade (+ 0x410 + 4 i) loses a frame (float bits; Set's first float)
    };
    static_assert(sizeof(CWeaponEffect) == 0x538);
    static_assert(offsetof(CWeaponEffect, frameA) == 0x0);
    static_assert(offsetof(CWeaponEffect, frameB) == 0x4);
    static_assert(offsetof(CWeaponEffect, color0Alpha) == 0x513);
    static_assert(offsetof(CWeaponEffect, color1Alpha) == 0x517);
    static_assert(offsetof(CWeaponEffect, color2Alpha) == 0x51B);
    static_assert(offsetof(CWeaponEffect, color3Alpha) == 0x51F);
    static_assert(offsetof(CWeaponEffect, head) == 0x520);
    static_assert(offsetof(CWeaponEffect, holdCount) == 0x524);
    static_assert(offsetof(CWeaponEffect, holdFrames) == 0x528);
    static_assert(offsetof(CWeaponEffect, fade) == 0x52C);
    static_assert(offsetof(CWeaponEffect, fadeFall) == 0x530);
    static_assert(offsetof(CWeaponEffect, pairFade) == 0x534);
    // </view CWeaponEffect>

    // <view CWeaponElement>
    // A weapon's element effect in the dungeon (CWeaponElement: fire, cold, thunder, wind or holy particles around a followed position, up to 32, their offsets from + 0x20 (16 bytes each) and sizes, alphas and speeds in arrays of 32 from + 0x420; Set picks the kind, Step and Draw run its routines; src/bgm.cpp, src/btsystemscript.cpp): a typed view.
    struct CWeaponElement
    {
        uint32_t anchor; // + 0x00: the position followed (float *, Set's first argument): Draw_Cold, Draw_Holy, Draw_Thunder and Draw_Wind draw the particles at it plus their offsets
        uint8_t gap004[0x1C];
        FVector offsets[32]; // + 0x20: the particles' places around the centre (the Init_ and Step_ routines draw x, y and z within the spread, w 1.0; Draw_ adds them to the centre)
        FVector velocities[32]; // + 0x220: the particles' moves a frame (Init_Thunder: random, scaled; Step_Thunder and Step_Wind add them to the offsets)
        uint32_t sizes[32]; // + 0x420: the particles' sizes (float bits; random from the Init_ and Step_ routines): drawn at size x scale x sizeScale
        uint32_t scales[32]; // + 0x4A0: the particles' scales (float bits; 1.0 at birth, lowered each Step_: at 0 or below the particle ends, its alpha cleared)
        uint32_t alphas[32]; // + 0x520: the particles' alphas (float bits; 0 = no particle: the Step_ routines emit into such a slot, the Draw_ routines skip it; set3DSprite's alpha)
        uint32_t spread; // + 0x5A0: the particles' spread (float bits; Set's second float, scaled up by the power in each Init_): their offsets are drawn within it
        uint16_t kind; // + 0x5A4: the element (half; Set's int: 0 fire, 1 cold, 2 thunder, 3 wind, 4 holy; any other runs as cold)
        uint8_t gap5A6[0x2];
        uint32_t power; // + 0x5A8: the effect's power (float bits: (1 + Set's first float) x gp - 0x7BEC): each Init_ scales the counts, times, spread and size by it
        uint16_t active; // + 0x5AC: 1 from Set (half; cleared by Initialize): Step and Draw run while set; each Step_ clears it once all particles are gone
        uint16_t count; // + 0x5AE: the particles (half; the Init_ routines set it from the power, e.g. 12 x power + 2 for fire); thunder's points
        uint32_t sizeScale; // + 0x5B0: the sprites' size scale (float bits: 0.5 + a constant x the power): each particle is drawn at its size x alpha x it
        uint32_t angles[32]; // + 0x5B4: wind's particles' turns (float bits; random from Init_Wind; Step_Wind adds the spins; Draw_Wind turns the offset by it, sceVu0RotMatrixY)
        uint32_t spins[32]; // + 0x634: wind's particles' turn a frame (float bits; random from Init_Wind): Step_Wind adds it to the angle
        uint16_t emitInterval; // + 0x6B4: the most frames between two emissions (half; e.g. 6 - 3 x power for fire): the next wait is drawn up to it
        uint16_t emitWait; // + 0x6B6: the frames until the next emission (half; 0 from Init_, counted down by Step_)
        uint16_t emitTime; // + 0x6B8: the frames left to emit particles (half; e.g. 20 x power + 10 for fire; counted down by Step_)
        uint16_t fading[32]; // + 0x6BA: the particles' fade (half; 0 from the emission while the alpha rises, 1 once it peaks: the Step_ routines then lower it)
        uint16_t cells[32]; // + 0x6FA: the particles' texture cells (half; 48 x a random 0..4: the sprite's u, 48 texels wide; picked anew when cellTimer comes to 4)
        uint16_t cellTimer; // + 0x73A: a 4-frame counter (half; 4 from Init_): at 4 the particles pick a new texture cell (the halves from + 0x6FA)
        uint16_t boltFrom[16]; // + 0x73C: thunder's bolts' first points (half; a random point below count: Init_Thunder, and Step_Thunder when the bolt's time runs out)
        uint16_t boltTo[16]; // + 0x75C: thunder's bolts' second points (half; as boltFrom)
        uint16_t boltTimes[16]; // + 0x77C: thunder's bolts' frames left (half; 3 + 3 x a random 0..5; Step_Thunder counts it down and picks new points at 0)
        uint16_t boltFrames[16]; // + 0x79C: thunder's bolts' texture frames (half; random 0..3; Step_Thunder advances it every third frame, 0 past 3; Draw_Thunder picks the texture rectangle by it)
        uint16_t boltCount; // + 0x7BC: thunder's bolts (half; 7 x power + 1, Init_Thunder): each joins two of the points (their indexes in the halves from + 0x73C)
    };
    static_assert(sizeof(CWeaponElement) == 0x7C0); // the object is 0x7BE bytes: the rest is tail padding
    static_assert(offsetof(CWeaponElement, anchor) == 0x0);
    static_assert(offsetof(CWeaponElement, offsets) == 0x20);
    static_assert(offsetof(CWeaponElement, velocities) == 0x220);
    static_assert(offsetof(CWeaponElement, sizes) == 0x420);
    static_assert(offsetof(CWeaponElement, scales) == 0x4A0);
    static_assert(offsetof(CWeaponElement, alphas) == 0x520);
    static_assert(offsetof(CWeaponElement, spread) == 0x5A0);
    static_assert(offsetof(CWeaponElement, kind) == 0x5A4);
    static_assert(offsetof(CWeaponElement, power) == 0x5A8);
    static_assert(offsetof(CWeaponElement, active) == 0x5AC);
    static_assert(offsetof(CWeaponElement, count) == 0x5AE);
    static_assert(offsetof(CWeaponElement, sizeScale) == 0x5B0);
    static_assert(offsetof(CWeaponElement, angles) == 0x5B4);
    static_assert(offsetof(CWeaponElement, spins) == 0x634);
    static_assert(offsetof(CWeaponElement, emitInterval) == 0x6B4);
    static_assert(offsetof(CWeaponElement, emitWait) == 0x6B6);
    static_assert(offsetof(CWeaponElement, emitTime) == 0x6B8);
    static_assert(offsetof(CWeaponElement, fading) == 0x6BA);
    static_assert(offsetof(CWeaponElement, cells) == 0x6FA);
    static_assert(offsetof(CWeaponElement, cellTimer) == 0x73A);
    static_assert(offsetof(CWeaponElement, boltFrom) == 0x73C);
    static_assert(offsetof(CWeaponElement, boltTo) == 0x75C);
    static_assert(offsetof(CWeaponElement, boltTimes) == 0x77C);
    static_assert(offsetof(CWeaponElement, boltFrames) == 0x79C);
    static_assert(offsetof(CWeaponElement, boltCount) == 0x7BC);
    // </view CWeaponElement>

    // <view CWeaponLevelUp>
    // The weapon menu's level-up effect (CWeaponLevelUp: a working copy of the weapon (its WEAPON_HAVE, 0xF8 bytes) at + 0, a status break's 0x20-byte attachment record at + 0xF8, the effect's model (a CCharacter) at + 0x120, then the kind, scene, timer and BGM fade; level-up, status break, build-up, recover and cure effects; src/weaponlevelup.cpp): a typed view.
    struct CWeaponLevelUp
    {
        WeaponHave weapon; // + 0x00: the working copy of the weapon (SetLevelUpValue copies weaponHave's 0xF8 bytes in, raises its values by the attachments' and copies it back out; DrawMes shows its kind and level)
        AttachList breakRecord; // + 0xF8: a status break's attachment record (SetStatusBreak sets item 0x5A, the broken weapon's kind and level; its 0x20 bytes go to the board, GetBoardSpace; Draw draws the kind's icon)
        uint8_t gap118[0x8];
        CCharacter model; // + 0x120: the effect's model (Draw calls its vtable's + 8 and + 0xAC entries; no root frame: Draw skips it; Initialize clears the frame)
        uint32_t word12D0; // + 0x12D0: used by Initialize (cleared)
        uint32_t weaponHave; // + 0x12D4: the weapon worked on (WEAPON_HAVE *): copied in (0xF8 bytes) and back out by SetLevelUpValue; its values raised by SetLevelUpWeaponData
        uint32_t word12D8; // + 0x12D8: used by SetBuildUp, SetLevelUpValue, SetStatusBreak, WepRecover (their third argument kept)
        uint16_t motionNo; // + 0x12DC: the effect model's motion (half; 0 for the level-up, status break, build-up and recover; CureEffect: from the kind)
        uint16_t weaponIndex; // + 0x12DE: the weapon's index (half; -1 from Initialize; IsLastWeapon's and SetWeaponBuildValue's argument)
        uint8_t byte12E0; // + 0x12E0: used by Initialize (cleared)
        uint8_t byte12E1; // + 0x12E1: used by Initialize (cleared)
        uint16_t half12E2; // + 0x12E2: used by DrawMes, Initialize (cleared; DrawMes shows it + 50, or uses it as the message for scene 0x17)
        uint32_t word12E4; // + 0x12E4: used by DrawMes, Initialize (cleared; a number DrawMes shows in messages 0x194 and 0x197)
        uint16_t brokenAttachCount; // + 0x12E8: the copied weapon's attachments of item 0x5A (a broken weapon's record) counted by SetLevelUpValue
        uint16_t half12EA; // + 0x12EA: used by Initialize (cleared)
        uint8_t gap12EC[0x14];
        uint16_t busy; // + 0x1300: nonzero while the effect plays (half; cleared by Initialize and by Step at the motion's end): DrawMes waits for 0
        uint16_t kind; // + 0x1302: the effect's kind (half; -1 = none: 0 level-up, 1 status break, 2 build-up, 3 recover, 4..13 cures (CureEffect's last argument)); picks the effect files and sounds
        uint16_t textureGroup; // + 0x1304: the effect's texture group (half; the setters' last argument, -1 from Initialize): Draw reloads it before the model
        uint8_t gap1306[0x2];
        uint32_t cureX; // + 0x1308: the cure effect's x on the screen (float bits; CureEffect's first int): the model's place for kinds 4 and 9
        uint32_t cureY; // + 0x130C: the cure effect's y on the screen (float bits; CureEffect's second int)
        uint32_t timer; // + 0x1310: the effect's timer (float bits; -1.0 from Initialize = off: Draw draws while it is 0 or more)
        uint16_t scene; // + 0x1314: the scene shown (half; 0 = none; 1 level-up, 4 status break, 7 build-up, 10 recover, 12 + 2 x (kind - 4) for cures): Draw and DrawMes pick by it
        uint16_t bgmVolume; // + 0x1316: the BGM's volume now (half; SetSnd starts it at its first argument; StepSnd moves it by bgmStep and sets it)
        uint16_t bgmRestore; // + 0x1318: the BGM volume SetSnd started from (half; -1 from InitSnd = none): while it is above 0 or a fade runs, CheckSnd sets the volume to SndGetBgmVol's, then InitSnd
        uint16_t bgmTarget; // + 0x131A: the BGM volume to reach (half; SetSnd's second argument)
        uint16_t bgmStep; // + 0x131C: the BGM volume's step per frame (half; SetSnd's third, negative when fading down; StepSnd clears it on the target)
        uint8_t gap131E[0xA];
        uint32_t loadBuffer; // + 0x1328: the effect files' load address (CMenuEffectDataLoad's argument, aligned, moved past each file it loads)
    };
    static_assert(offsetof(CWeaponLevelUp, weapon) == 0x0);
    static_assert(offsetof(CWeaponLevelUp, breakRecord) == 0xF8);
    static_assert(offsetof(CWeaponLevelUp, model) == 0x120);
    static_assert(sizeof(CWeaponLevelUp) == 0x132C);
    static_assert(offsetof(CWeaponLevelUp, word12D0) == 0x12D0);
    static_assert(offsetof(CWeaponLevelUp, weaponHave) == 0x12D4);
    static_assert(offsetof(CWeaponLevelUp, word12D8) == 0x12D8);
    static_assert(offsetof(CWeaponLevelUp, motionNo) == 0x12DC);
    static_assert(offsetof(CWeaponLevelUp, weaponIndex) == 0x12DE);
    static_assert(offsetof(CWeaponLevelUp, byte12E0) == 0x12E0);
    static_assert(offsetof(CWeaponLevelUp, byte12E1) == 0x12E1);
    static_assert(offsetof(CWeaponLevelUp, half12E2) == 0x12E2);
    static_assert(offsetof(CWeaponLevelUp, word12E4) == 0x12E4);
    static_assert(offsetof(CWeaponLevelUp, brokenAttachCount) == 0x12E8);
    static_assert(offsetof(CWeaponLevelUp, half12EA) == 0x12EA);
    static_assert(offsetof(CWeaponLevelUp, busy) == 0x1300);
    static_assert(offsetof(CWeaponLevelUp, kind) == 0x1302);
    static_assert(offsetof(CWeaponLevelUp, textureGroup) == 0x1304);
    static_assert(offsetof(CWeaponLevelUp, cureX) == 0x1308);
    static_assert(offsetof(CWeaponLevelUp, cureY) == 0x130C);
    static_assert(offsetof(CWeaponLevelUp, timer) == 0x1310);
    static_assert(offsetof(CWeaponLevelUp, scene) == 0x1314);
    static_assert(offsetof(CWeaponLevelUp, bgmVolume) == 0x1316);
    static_assert(offsetof(CWeaponLevelUp, bgmRestore) == 0x1318);
    static_assert(offsetof(CWeaponLevelUp, bgmTarget) == 0x131A);
    static_assert(offsetof(CWeaponLevelUp, bgmStep) == 0x131C);
    static_assert(offsetof(CWeaponLevelUp, loadBuffer) == 0x1328);
    // </view CWeaponLevelUp>

    // <view CWind>
    // The wind (CWind: a gust factor that wanders at random, a direction and a speed; src/misc.cpp): a typed view.
    struct CWind
    {
        uint32_t gust; // + 0x00: the gust factor, 0..1 (float bits; the constructor starts it at random, Step moves it at random and clamps it; GetWindNoise scales by it)
        uint8_t gap004[0x1C];
        uint32_t velocity; // + 0x20: the wind's speed (float bits; SetVelocity sets it, the constructor 0; GetWind scales the direction at +0x10 by it)
    };
    static_assert(sizeof(CWind) == 0x24);
    static_assert(offsetof(CWind, gust) == 0x0);
    static_assert(offsetof(CWind, velocity) == 0x20);
    // </view CWind>

    // <view Fader>
    // A fade level (Fader: In raises it by 4 to 128, Out lowers it by 4 to 0, Get scales a value by it / 128; the language select's fades; src/gamemain.cpp): a typed view.
    struct Fader
    {
        uint32_t level; // + 0x00: the fade level (0..128; In adds 4 and returns 1 once at 128, Out takes 4 and returns 1 once at 0; Get returns its argument x level / 128)
    };
    static_assert(sizeof(Fader) == 0x4);
    static_assert(offsetof(Fader, level) == 0x0);
    // </view Fader>

    // <view MAP_NPC_MODEL>
    // An NPC model on the dungeon map (MAP_NPC_MODEL: a CCharacter, its 0x11B0 bytes, with more members from + 0x11B0; the dungeon map holds four, copied whole by __as; src/character.cpp, src/memcheck.cpp): a typed view.
    struct MAP_NPC_MODEL
    {
        uint8_t gap000[0x11B0];
        uint32_t word11B0; // + 0x11B0: used by __as (copied as one 4-float vector with + 0x11B0..0x11BC)
        uint32_t word11B4; // + 0x11B4: used by __as (copied as one 4-float vector with + 0x11B0..0x11BC)
        uint32_t word11B8; // + 0x11B8: used by __as (copied as one 4-float vector with + 0x11B0..0x11BC)
        uint32_t word11BC; // + 0x11BC: used by __as (copied as one 4-float vector with + 0x11B0..0x11BC)
        uint32_t word11C0; // + 0x11C0: used by __as (copied as one 4-float vector with + 0x11C0..0x11CC)
        uint32_t word11C4; // + 0x11C4: used by __as (copied as one 4-float vector with + 0x11C0..0x11CC)
        uint32_t word11C8; // + 0x11C8: used by __as (copied as one 4-float vector with + 0x11C0..0x11CC)
        uint32_t word11CC; // + 0x11CC: used by __as (copied as one 4-float vector with + 0x11C0..0x11CC)
        uint32_t word11D0; // + 0x11D0: used by __as (copied as a word)
        uint32_t word11D4; // + 0x11D4: used by __as (copied as a word)
        uint32_t word11D8; // + 0x11D8: used by __as (copied as a word)
        uint32_t word11DC; // + 0x11DC: used by __as (copied as a word)
        uint8_t gap11E0[0x140];
        uint32_t word1320; // + 0x1320: used by __as (copied as a word)
    };
    static_assert(sizeof(MAP_NPC_MODEL) == 0x1324);
    static_assert(offsetof(MAP_NPC_MODEL, word11B0) == 0x11B0);
    static_assert(offsetof(MAP_NPC_MODEL, word11B4) == 0x11B4);
    static_assert(offsetof(MAP_NPC_MODEL, word11B8) == 0x11B8);
    static_assert(offsetof(MAP_NPC_MODEL, word11BC) == 0x11BC);
    static_assert(offsetof(MAP_NPC_MODEL, word11C0) == 0x11C0);
    static_assert(offsetof(MAP_NPC_MODEL, word11C4) == 0x11C4);
    static_assert(offsetof(MAP_NPC_MODEL, word11C8) == 0x11C8);
    static_assert(offsetof(MAP_NPC_MODEL, word11CC) == 0x11CC);
    static_assert(offsetof(MAP_NPC_MODEL, word11D0) == 0x11D0);
    static_assert(offsetof(MAP_NPC_MODEL, word11D4) == 0x11D4);
    static_assert(offsetof(MAP_NPC_MODEL, word11D8) == 0x11D8);
    static_assert(offsetof(MAP_NPC_MODEL, word11DC) == 0x11DC);
    static_assert(offsetof(MAP_NPC_MODEL, word1320) == 0x1320);
    // </view MAP_NPC_MODEL>

    // <view MenuClsMes>
    // The menu's weapon status message lines, shown in the ClsMes window 0x1DA9080.
    struct MenuClsMes
    {
        uint8_t mode; // + 0x00: 0 none; 1 or 2 makes Step show the selected weapon's status
        uint8_t gap001[0x1];
        uint16_t alpha; // + 0x02: the window's alpha (int16): Draw1 gives it to DrawMenu2DSprite for each sprite and stores it in the ClsMes' + 0x16D4
        uint16_t statusCount; // + 0x04: the status lines written into the ClsMes' +0x16E0 table
        uint16_t half06; // + 0x06: 0 at InitData; used by InitData
        uint32_t word08; // + 0x08: InitData sets 366 (0x16E); used by InitData
        uint32_t word0C; // + 0x0C: InitData sets 166 (0xA6); used by InitData
        uint32_t statusFlags; // + 0x10: the weapon's +0xEE ORed with its 6 attachments' kinds, filtered by CheckWeaponOptionStatus; bits 1..13 give messages 0x45+bit
        uint32_t weapon; // + 0x14: the WEAPON_HAVE* shown (0: Draw1 draws nothing)
        uint32_t glyphBuf; // + 0x18: the glyph work buffer handed to the ClsMes (SetBuffInfo stores it in the ClsMes' + 0x17B0)
        uint32_t clsMes; // + 0x1C: the ClsMes message window (0x1DA9080; InitMes)
    };
    static_assert(sizeof(MenuClsMes) == 0x20);
    static_assert(offsetof(MenuClsMes, mode) == 0x0);
    static_assert(offsetof(MenuClsMes, alpha) == 0x2);
    static_assert(offsetof(MenuClsMes, statusCount) == 0x4);
    static_assert(offsetof(MenuClsMes, half06) == 0x6);
    static_assert(offsetof(MenuClsMes, word08) == 0x8);
    static_assert(offsetof(MenuClsMes, word0C) == 0xC);
    static_assert(offsetof(MenuClsMes, statusFlags) == 0x10);
    static_assert(offsetof(MenuClsMes, weapon) == 0x14);
    static_assert(offsetof(MenuClsMes, glyphBuf) == 0x18);
    static_assert(offsetof(MenuClsMes, clsMes) == 0x1C);
    // </view MenuClsMes>

    // <view ShopIconMove>
    // A shop item icon flying to its place (ShopIconMove: the item, its target slot and cell, its screen place, and a copy of its MENU_ITEMDATA (0xF8 bytes) from + 0x14; IconAutoMove moves it a quarter of the way each frame and stores the item on arrival; src/itemshop.cpp): a typed view.
    struct ShopIconMove
    {
        uint16_t toBag; // + 0x00: set: the icon goes into the shop's bag (CStockItem::SetItemToPos, SetAttachToPos, SetWepToPos), else into the party's items (half; IconMoveTarSet's last int)
        uint16_t half02; // + 0x02: set to -1 with the slot, cell and item when the icon arrives; used by IconAutoMove
        uint16_t slot; // + 0x04: the slot the item is stored in on arrival (half; IconMoveTarSet's first int; -1 after)
        uint16_t cell; // + 0x06: the target cell on the grid, 5 a row and 40 pixels apart (half; IconMoveTarSet's second int; -1 after)
        uint32_t x; // + 0x08: the icon's x on the screen (float bits; IconMoveTarSet's first float; moved a quarter of the way to the cell each frame)
        uint32_t y; // + 0x0C: the icon's y on the screen (float bits; IconMoveTarSet's second float)
        uint16_t item; // + 0x10: the item moved (half; IconMoveTarSet's third int; under 81 = none: IconAutoMove returns -1 and the draw skips it; -1 after)
        uint8_t gap012[0x2];
        WeaponHave data; // + 0x14: the item's MENU_ITEMDATA copied (0xF8 bytes, a weapon's record's layout)
    };
    static_assert(sizeof(ShopIconMove) == 0x10C);
    static_assert(offsetof(ShopIconMove, toBag) == 0x0);
    static_assert(offsetof(ShopIconMove, half02) == 0x2);
    static_assert(offsetof(ShopIconMove, slot) == 0x4);
    static_assert(offsetof(ShopIconMove, cell) == 0x6);
    static_assert(offsetof(ShopIconMove, x) == 0x8);
    static_assert(offsetof(ShopIconMove, y) == 0xC);
    static_assert(offsetof(ShopIconMove, data) == 0x14);
    static_assert(offsetof(ShopIconMove, item) == 0x10);
    // </view ShopIconMove>

    // <view HaveItem>
    // the entry held in a menu (IHAVEITEM, 0x14 bytes: InitHaveData clears it): the item, its count and where it came from; here the Atla menu's personal board's (0x1DA8114: the board at 0x1DA80E4's + 0x30)
    struct HaveItem
    {
        uint32_t source; // + 0x00: where the held entry came from: 0 the board, 1 the Atla menu's tips list (AtoraMenuTipCancel gives it back there), 4 or 5 in the item menu (5 from ItemTrushKey); the shops clear it or swap it with a shop flag
        uint32_t kind; // + 0x04: the held entry's kind: 0 an item, 1 a weapon, 2 an attachment (the personal board's pushes; PersonalBoardItemCancel gives it back by it); the shop's bag tab; 9 in the weapon menu's attachments
        uint32_t menuPart; // + 0x08: the Atla menu's part the entry was taken in (AtoraBoardKey sets it; AtoraMenuTipCancel sets the menu back to it; -1 from AtoraTipInfoInit)
        uint32_t fromSlot; // + 0x0C: the slot the held entry was taken from (the board's, the bag's or the tips list's cursor; -1 from AtoraTipInfoInit)
        uint16_t itemId; // + 0x10: the held item's number (int16; -1 none; in the Atla menu the held tip)
        uint16_t count; // + 0x12: the held item's count (int16; swapped with the pack's counts at its + 0xDC)
    };
    static_assert(sizeof(HaveItem) == 0x14);
    static_assert(offsetof(HaveItem, source) == 0x0);
    static_assert(offsetof(HaveItem, kind) == 0x4);
    static_assert(offsetof(HaveItem, menuPart) == 0x8);
    static_assert(offsetof(HaveItem, fromSlot) == 0xC);
    static_assert(offsetof(HaveItem, itemId) == 0x10);
    static_assert(offsetof(HaveItem, count) == 0x12);
    // </view HaveItem>

    // <view InteriorInfo>
    // the inside view's info (EdInInfo: 0x44C0 bytes from the town's allocator, cleared by EditInInit): its projection, light, background colour and fog set by its map info's tags, its event points and models
    struct InteriorInfo
    {
        uint8_t gap000[0x4C0];
        uint32_t projection; // + 0x4C0: the projection's distance (float bits; 800.0 at set-up, the PROJECTION tag; MGSetRenderInfo's first argument in EditInInit and EditInLoop)
        uint8_t gap4C4[0xC];
        uint32_t ambientR; // + 0x4D0: the ambient light's r (float bits; the AMBIENT tag; the vector at + 0x4D0 goes to MGSetAmbient)
        uint32_t ambientG; // + 0x4D4: the ambient light's g (float bits; the AMBIENT tag)
        uint32_t ambientB; // + 0x4D8: the ambient light's b (float bits; the AMBIENT tag)
        uint32_t ambientW; // + 0x4DC: the ambient vector's fourth word (128.0 from the AMBIENT tag)
        uint8_t gap4E0[0x80];
        uint32_t bgColorR; // + 0x560: the background colour's r (float bits; the BG_COL tag; the vector at + 0x560 goes to MGSetBGColor)
        uint32_t bgColorG; // + 0x564: the background colour's g (float bits; the BG_COL tag)
        uint32_t bgColorB; // + 0x568: the background colour's b (float bits; the BG_COL tag)
        uint32_t bgColorW; // + 0x56C: the background colour vector's fourth word (128.0 from the BG_COL tag)
        uint32_t fogNear; // + 0x570: the FOG tag's first value (float bits; as MGSetFogParm's first argument: EditInInit's default fog runs 10000 .. 50000)
        uint32_t fogFar; // + 0x574: the FOG tag's second value (float bits; as MGSetFogParm's second)
        uint8_t fogR; // + 0x578: the fog colour's r (the FOG tag's third value)
        uint8_t fogG; // + 0x579: the fog colour's g (the FOG tag's fourth value)
        uint8_t fogB; // + 0x57A: the fog colour's b (the FOG tag's fifth value)
        uint8_t gap57B[0x1];
        uint32_t fog5; // + 0x57C: the FOG tag's sixth value (float bits; as MGSetFogParm's sixth argument, 255.0 in EditInInit's default)
        uint32_t fog6; // + 0x580: the FOG tag's seventh value (float bits; as MGSetFogParm's seventh argument, 255.0 in EditInInit's default)
        uint8_t gap584[0x3F3C];
    };
    static_assert(sizeof(InteriorInfo) == 0x44C0);
    static_assert(offsetof(InteriorInfo, projection) == 0x4C0);
    static_assert(offsetof(InteriorInfo, ambientR) == 0x4D0);
    static_assert(offsetof(InteriorInfo, ambientG) == 0x4D4);
    static_assert(offsetof(InteriorInfo, ambientB) == 0x4D8);
    static_assert(offsetof(InteriorInfo, ambientW) == 0x4DC);
    static_assert(offsetof(InteriorInfo, bgColorR) == 0x560);
    static_assert(offsetof(InteriorInfo, bgColorG) == 0x564);
    static_assert(offsetof(InteriorInfo, bgColorB) == 0x568);
    static_assert(offsetof(InteriorInfo, bgColorW) == 0x56C);
    static_assert(offsetof(InteriorInfo, fogNear) == 0x570);
    static_assert(offsetof(InteriorInfo, fogFar) == 0x574);
    static_assert(offsetof(InteriorInfo, fogR) == 0x578);
    static_assert(offsetof(InteriorInfo, fogG) == 0x579);
    static_assert(offsetof(InteriorInfo, fogB) == 0x57A);
    static_assert(offsetof(InteriorInfo, fog5) == 0x57C);
    static_assert(offsetof(InteriorInfo, fog6) == 0x580);
    // </view InteriorInfo>

    // <view FVector3>
    // Three floats (CVector3<float>, 12 bytes: the arguments of CObject's, CEditArea's and CCharacter's methods that take
    // a position or a direction).
    struct FVector3
    {
        uint32_t x; // + 0x00: x (float bits)
        uint32_t y; // + 0x04: y (float bits)
        uint32_t z; // + 0x08: z (float bits)
    };
    static_assert(sizeof(FVector3) == 0xC);
    static_assert(offsetof(FVector3, x) == 0x0);
    static_assert(offsetof(FVector3, y) == 0x4);
    static_assert(offsetof(FVector3, z) == 0x8);
    // </view FVector3>

    // <view TextureFileEntry>
    // An entry of a texture file list (LOADTEXTURE_INFO and LOADTEXTURE_INFO2, 12 bytes each, ended by a null name):
    // the loaders (CTextureManager::LoadTextureBlock, LoadTextureBlockEX) load each file and enter its textures
    // (EnterIMGFile), the EX one a slot at a time (its + 4 matched against the slot it is filling).
    struct TextureFileEntry
    {
        uint32_t name; // + 0x00: the file's name (char *; 0 or empty ends the list)
        uint32_t slot; // + 0x04: the texture slot it is entered at (EnterIMGFile's first int; -1 none)
        uint32_t value; // + 0x08: EnterIMGFile's second int (passed on to EnterTexture)
    };
    static_assert(sizeof(TextureFileEntry) == 0xC);
    static_assert(offsetof(TextureFileEntry, name) == 0x0);
    static_assert(offsetof(TextureFileEntry, slot) == 0x4);
    static_assert(offsetof(TextureFileEntry, value) == 0x8);
    // </view TextureFileEntry>

    // <view IntRect>
    // A rectangle of ints (CRect<int>, 16 bytes: the sprite routines' and MGMoveImage's `const CRect<int> &` arguments,
    // a texture's rectangle and the screen's).
    struct IntRect
    {
        uint32_t x; // + 0x00: its left (int)
        uint32_t y; // + 0x04: its top (int)
        uint32_t w; // + 0x08: its width (int)
        uint32_t h; // + 0x0C: its height (int)
    };
    static_assert(sizeof(IntRect) == 0x10);
    static_assert(offsetof(IntRect, x) == 0x0);
    static_assert(offsetof(IntRect, y) == 0x4);
    static_assert(offsetof(IntRect, w) == 0x8);
    static_assert(offsetof(IntRect, h) == 0xC);
    // </view IntRect>

    // <view IntVector>
    // A point given as int * (gcc 2's Pi): x and y on the screen, and z for the sprites' corners (set3DSprite,
    // setColSprite, set3DColSprite: GS fixed point, packed into the XYZ register), DrawLine's ends, the menu icons' and
    // Get3DPosTo2DPos's results.
    struct IntVector
    {
        uint32_t x; // + 0x00: x (int)
        uint32_t y; // + 0x04: y (int)
        uint32_t z; // + 0x08: z (int; the sprite corners' depth)
    };
    static_assert(sizeof(IntVector) == 0xC);
    static_assert(offsetof(IntVector, x) == 0x0);
    static_assert(offsetof(IntVector, y) == 0x4);
    static_assert(offsetof(IntVector, z) == 0x8);
    // </view IntVector>

    // <view MenuWeaponModelRef>
    // The weapon menu's model references (8 bytes, 12 at 0x1D9EE80 in .bss: GetMenuWeaponModelInfo's result):
    // which loaded model a weapon kind shares (WeaponModelBuildFunc fills them; -1, -1 after InitMenuWeaponModelReference).
    struct MenuWeaponModelRef
    {
        uint32_t model; // + 0x00: the loaded model's number (GetMenuWeaponModelFrameNo; -1 none)
        uint32_t kind; // + 0x04: the weapon kind loaded there (-1 none; WeaponModelBuildFunc shares a model already loaded for the kind)
    };
    static_assert(sizeof(MenuWeaponModelRef) == 0x8);
    static_assert(offsetof(MenuWeaponModelRef, model) == 0x0);
    static_assert(offsetof(MenuWeaponModelRef, kind) == 0x4);
    constexpr uint32_t kMenuWeaponModelRefs = 0x1D9EE80; // 12 of them
    // </view MenuWeaponModelRef>

    // <view ItemInfo>
    // An item's common info (ITEM_INFO, 8 bytes; GetCommonItemInfo: the entry in the table at 0x27DE50 for an item,
    // or 0): its kind and its number among that kind's items, its icon and its message.
    struct ItemInfo
    {
        uint8_t kind; // + 0x00: the item's kind (a signed byte; GetItemTypeInfo hands it out: 2 a weapon; WhatIsKindofItem maps it through the kind table at 0x295638)
        uint8_t gap001[0x1];
        uint16_t index; // + 0x02: its number among its kind's items (int16; GetItemTypeInfo's result: GetWeaponData's index for a weapon)
        uint16_t icon; // + 0x04: its icon (int16, 0..256: column = icon & 7, row = icon >> 3, 32 texels each; DngActiveItemTextureCopy)
        uint16_t message; // + 0x06: its message number (int16; GetCommonItemDataMsg, GetWeaponMsgNo2; the shops add 500 for the name)
    };
    static_assert(sizeof(ItemInfo) == 0x8);
    static_assert(offsetof(ItemInfo, kind) == 0x0);
    static_assert(offsetof(ItemInfo, index) == 0x2);
    static_assert(offsetof(ItemInfo, icon) == 0x4);
    static_assert(offsetof(ItemInfo, message) == 0x6);
    constexpr uint32_t kItemInfos = 0x27DE50; // the common items' table
    // </view ItemInfo>

    // <view ItemPack>
    // an item pack (ITEM_PACK, 0x1AC bytes, in the user status at + 0x4360: its size, then the items' numbers at + 0xE and their counts at + 0xDC); here InitEventItemSelect's argument
    struct ItemPack
    {
        uint8_t size; // + 0x00: the pack's size (a signed byte; 50 at set-up): the item lists' length in EventItemSelect*, DrawEventAndFishMenuBoard, ItemMenuMainKey, ItemTrushKey, PersonalRetMax
        uint8_t byte01; // + 0x01: the byte after the size (cleared by ShopMenuExit)
        uint16_t slotItems[3]; // + 0x02: the pack's slots 1 to 3's items (int16; -1 empty)
        uint16_t slotCounts[3]; // + 0x08: the pack's slots 1 to 3's counts (int16)
        uint16_t items[103]; // + 0x0E: the pack's items (int16; -1 empty)
        uint16_t counts[103]; // + 0xDC: the pack's items' counts (int16)
        uint8_t gap1AA[0x2];
    };
    static_assert(sizeof(ItemPack) == 0x1AC);
    static_assert(offsetof(ItemPack, size) == 0x0);
    static_assert(offsetof(ItemPack, byte01) == 0x1);
    static_assert(offsetof(ItemPack, slotItems) == 0x2);
    static_assert(offsetof(ItemPack, slotCounts) == 0x8);
    static_assert(offsetof(ItemPack, items) == 0xE);
    static_assert(offsetof(ItemPack, counts) == 0xDC);
    // </view ItemPack>

    // <view PersonalBoard>
    // the personal board (PERSONAL_BOARD: the menus' board of items, weapons and attachments; InitPersonalBoardMode's second argument): its page, tab, cursor and scroll, the character's pack and entries, the held item (IHAVEITEM at + 0x30), weapon (WEAPON_HAVE at + 0x44) and attachment (ATTACH_LIST at + 0x13C)
    struct PersonalBoard
    {
        uint32_t page; // + 0x00: the board's page (InitPersonalBoardMode's third argument: 0, 1 or 2; 2 the villages' tabs in PersonalBoardTagDraw; BoardModeChangeKey moves the tab only on page 0)
        uint32_t tab; // + 0x04: the tab shown (InitPersonalBoardMode's fourth argument; BoardModeChangeKey wraps it in 0..2; PersonalRetMax's kind)
        uint32_t keyMode; // + 0x08: the board's key mode (1 at set-up; PersonalBoardKeySub moves the cursor only while it is 1, not at 2)
        uint32_t cursor; // + 0x0C: the cursor's entry (five to a row; PersonalBoardKeySub moves it, 5 a row up and down; PersonalBoardItemPush copies it into the held entry's + 0xC; cleared at set-up)
        uint32_t scrollY; // + 0x10: the list's y (float bits): 127 - 40 x the top row (InitPersonalBoardMode, PersonalBoardLimmitCheck); DrawPersonalBoard eases it
        uint32_t barY; // + 0x14: the scroll bar's y (float bits): 140 + 114 x the top row / the rows (InitPersonalBoardMode, PersonalBoardLimmitCheck)
        uint32_t topRow; // + 0x18: the top row shown (five entries a row; PersonalBoardLimmitCheck keeps the cursor in view)
        uint16_t half1C; // + 0x1C: used by CommonTrushDraw, InitPersonalBoardMode (cleared)
        uint8_t gap01E[0x2];
        uint32_t word20; // + 0x20: used by InitPersonalBoardMode (cleared)
        uint32_t itemPack; // + 0x24: the character's item pack (the user status's + 0x4360: its size byte, the items at + 0xE, the counts at + 0xDC); PersonalRetMax reads its first byte
        uint32_t entries; // + 0x28: the board's entries (the user status's + 0x84FC; 32 bytes each, CommonIconDraw kind 2)
        uint32_t atoraParts; // + 0x2C: the atora parts (int16 each; CommonIconDraw kinds 3..8)
        uint8_t gap030[0x4];
        uint32_t haveKind; // + 0x34: the held entry's kind (the IHAVEITEM at + 0x30, InitHaveData's: its + 4; 0 an item, 1 a weapon, 2 an attachment: PersonalBoardItemCancel gives it back by it)
        uint8_t gap038[0x4];
        uint32_t haveFromSlot; // + 0x3C: the held entry's source slot (the IHAVEITEM at + 0x30: its + 0xC)
        uint16_t haveItemId; // + 0x40: the held item's number (int16; the IHAVEITEM at + 0x30: its + 0x10)
        uint8_t gap042[0xFC];
        uint16_t haveAttachWeaponId; // + 0x13E: the held attachment's + 2 (the ATTACH_LIST at + 0x13C): with item 0x5A the broken weapon's kind (DrawMenuVibeItem)
        uint8_t gap140[0x1C];
        uint32_t heldEquipSlot; // + 0x15C: the equipped weapon's slot when that weapon was picked up (its equip byte at the user status's + 0x4340 set to -1 meanwhile); -1 none (InitPersonalBoardMode, PersonalBoardWeaponPush, PersonalBoardItemCancel, IsEnableTrushThrow)
    };
    static_assert(sizeof(PersonalBoard) == 0x160);
    static_assert(offsetof(PersonalBoard, page) == 0x0);
    static_assert(offsetof(PersonalBoard, tab) == 0x4);
    static_assert(offsetof(PersonalBoard, keyMode) == 0x8);
    static_assert(offsetof(PersonalBoard, cursor) == 0xC);
    static_assert(offsetof(PersonalBoard, scrollY) == 0x10);
    static_assert(offsetof(PersonalBoard, barY) == 0x14);
    static_assert(offsetof(PersonalBoard, topRow) == 0x18);
    static_assert(offsetof(PersonalBoard, half1C) == 0x1C);
    static_assert(offsetof(PersonalBoard, word20) == 0x20);
    static_assert(offsetof(PersonalBoard, itemPack) == 0x24);
    static_assert(offsetof(PersonalBoard, entries) == 0x28);
    static_assert(offsetof(PersonalBoard, atoraParts) == 0x2C);
    static_assert(offsetof(PersonalBoard, haveKind) == 0x34);
    static_assert(offsetof(PersonalBoard, haveFromSlot) == 0x3C);
    static_assert(offsetof(PersonalBoard, haveItemId) == 0x40);
    static_assert(offsetof(PersonalBoard, haveAttachWeaponId) == 0x13E);
    static_assert(offsetof(PersonalBoard, heldEquipSlot) == 0x15C);
    // </view PersonalBoard>


    // <view BoxCorners>
    // An axis-aligned box as two vu0 vectors, the maximum corner then the minimum corner (0x20 bytes, copied whole by CEditArea::GetPartsBox).
    struct BoxCorners
    {
        uint32_t maxX; // + 0x00: the maximum corner's x (float bits; CheckBox, CheckBox2 compare it with the other box's minimum)
        uint32_t maxY; // + 0x04: the maximum corner's y (float bits)
        uint32_t maxZ; // + 0x08: the maximum corner's z (float bits)
        uint32_t maxW; // + 0x0C: the maximum corner's w (1.0 from CEditGround::GetPartsBox)
        uint32_t minX; // + 0x10: the minimum corner's x (float bits; PickUpNearPoly needs it at most the model's maximum x)
        uint32_t minY; // + 0x14: the minimum corner's y (float bits)
        uint32_t minZ; // + 0x18: the minimum corner's z (float bits)
        uint32_t minW; // + 0x1C: the minimum corner's w (1.0 from CEditGround::GetPartsBox)
    };
    static_assert(sizeof(BoxCorners) == 0x20);
    static_assert(offsetof(BoxCorners, maxX) == 0x0);
    static_assert(offsetof(BoxCorners, maxY) == 0x4);
    static_assert(offsetof(BoxCorners, maxZ) == 0x8);
    static_assert(offsetof(BoxCorners, maxW) == 0xC);
    static_assert(offsetof(BoxCorners, minX) == 0x10);
    static_assert(offsetof(BoxCorners, minY) == 0x14);
    static_assert(offsetof(BoxCorners, minZ) == 0x18);
    static_assert(offsetof(BoxCorners, minW) == 0x1C);
    // </view BoxCorners>

    // <view CollisionPoly>
    // A collision polygon as the PickUpNearPoly routines gather them (0x50 bytes; GetFootPoly copies one whole as five quadwords).
    struct CollisionPoly
    {
        uint8_t gap000[0x40];
        uint32_t attr40; // + 0x40: the attribute halves at + 0x40 and + 0x42: GetFootPoly and GetEventPoly give each the first non-zero one among the polygons hit
        uint32_t attr44; // + 0x44: the attribute half at + 0x44 (merged the same way) and the half at + 0x46
        uint32_t word48; // + 0x48: copied with the attribute block; used by GetEventPoly, GetFootPoly
        uint32_t word4C; // + 0x4C: copied with the attribute block; used by GetEventPoly, GetFootPoly
    };
    static_assert(sizeof(CollisionPoly) == 0x50);
    static_assert(offsetof(CollisionPoly, attr40) == 0x40);
    static_assert(offsetof(CollisionPoly, attr44) == 0x44);
    static_assert(offsetof(CollisionPoly, word48) == 0x48);
    static_assert(offsetof(CollisionPoly, word4C) == 0x4C);
    // </view CollisionPoly>

    // <view CollisionPolyBox>
    // A polygon picked near a point (0x70 bytes: CCollisionMDT's polyList; PickUpNearPoly copies it with its box).
    struct CollisionPolyBox
    {
        CollisionPoly poly; // + 0x00: the polygon
        BoxCorners box; // + 0x50: its bounding box (tested against the query's)
    };
    static_assert(sizeof(CollisionPolyBox) == 0x70);
    static_assert(offsetof(CollisionPolyBox, poly) == 0x0);
    static_assert(offsetof(CollisionPolyBox, box) == 0x50);
    // </view CollisionPolyBox>

    // <view DataFileHeader>
    // A DATA.DAT file's header in the file tree (20 bytes each after the nodes; copy_data_head fills it from the index record; SearchFile returns it).
    struct DataFileHeader
    {
        uint32_t pathOffset; // + 0x00: the index record's + 0x0: the file's path, as an offset in the DATA.HD2 index
        uint32_t word04; // + 0x04: the index record's + 0x10; used by copy_data_head
        uint32_t size; // + 0x08: the file's size in bytes (the index record's + 0x14; CDRead gives it back, the pack load keeps it)
        uint32_t sector; // + 0x0C: the file's first sector, from DATA.DAT's first sector (the index record's + 0x18; added to fileDataSector)
        uint32_t sectorCount; // + 0x10: the sectors to read (the index record's + 0x1C; sceCdRead's count in CDRead)
    };
    static_assert(sizeof(DataFileHeader) == 0x14);
    static_assert(offsetof(DataFileHeader, pathOffset) == 0x0);
    static_assert(offsetof(DataFileHeader, word04) == 0x4);
    static_assert(offsetof(DataFileHeader, size) == 0x8);
    static_assert(offsetof(DataFileHeader, sector) == 0xC);
    static_assert(offsetof(DataFileHeader, sectorCount) == 0x10);
    // </view DataFileHeader>

    // <view DataFileRecord>
    // A record of the DATA.HD2 index as read from the disc (32 bytes each; the count is the first record's word / 32), turned into the tree's DATA_HEADER by copy_data_head.
    struct DataFileRecord
    {
        uint32_t pathOffset; // + 0x00: the file's path ('\\' separated), as an offset in the index (create_word_tree splits it into the tree's names)
        uint8_t gap004[0xC];
        uint32_t word10; // + 0x10: copied to the header's + 0x4; used by copy_data_head
        uint32_t size; // + 0x14: the file's size in bytes (to the header's + 0x8)
        uint32_t sector; // + 0x18: the file's first sector from DATA.DAT's start (to the header's + 0xC)
        uint32_t sectorCount; // + 0x1C: the file's sector count (to the header's + 0x10)
    };
    static_assert(sizeof(DataFileRecord) == 0x20);
    static_assert(offsetof(DataFileRecord, pathOffset) == 0x0);
    static_assert(offsetof(DataFileRecord, word10) == 0x10);
    static_assert(offsetof(DataFileRecord, size) == 0x14);
    static_assert(offsetof(DataFileRecord, sector) == 0x18);
    static_assert(offsetof(DataFileRecord, sectorCount) == 0x1C);
    // </view DataFileRecord>

    // <view EdSprite>
    // One of the town event script's 16 sprites (ED_SPRITE, 0x88 bytes each at 0x1D3DD20; GetSprite, InitSprite, the _SP_ commands;
    // EdEventSpriteDraw draws those with a texture that are shown, moving each by its step a frame).
    struct EdSprite
    {
        uint16_t textured; // + 0x00: 1 once _SP_SET_TEX gave it a texture (0 from InitSprite): drawn only then
        uint16_t shown; // + 0x02: _SP_DRAW's flag: drawn only while set
        uint16_t rotated; // + 0x04: _SP_SET_ROT's first argument: 0 a plain sprite (set2DSprite), else turned about (pivotX, pivotY)
        uint16_t bilinear; // + 0x06: _SP_SET_TEX's optional last argument, handed to setbilinear before drawing
        uint32_t x; // + 0x08: the screen x (float bits; _SP_SET_POS; EdEventSpriteDraw adds stepX each frame)
        uint32_t y; // + 0x0C: the screen y (float bits; _SP_SET_POS; EdEventSpriteDraw adds stepY each frame)
        uint16_t width; // + 0x10: the drawn width (_SP_SET_POS's optional fourth argument; -1, from InitSprite too: texWidth)
        uint16_t height; // + 0x12: the drawn height (_SP_SET_POS's optional fifth argument; -1: texHeight)
        uint16_t texU; // + 0x14: the texture rectangle's left (_SP_SET_TEX)
        uint16_t texV; // + 0x16: its top (_SP_SET_TEX)
        uint16_t texWidth; // + 0x18: its width (_SP_SET_TEX)
        uint16_t texHeight; // + 0x1A: its height (_SP_SET_TEX)
        uint16_t red; // + 0x1C: the red (_SP_SET_RGBA; 0x80 from InitSprite)
        uint16_t green; // + 0x1E: the green (_SP_SET_RGBA; 0x80 from InitSprite)
        uint16_t blue; // + 0x20: the blue (_SP_SET_RGBA; 0x80 from InitSprite)
        uint16_t alpha; // + 0x22: the alpha (_SP_SET_RGBA's optional fourth, else 0x80; 0x80 from InitSprite)
        uint16_t pivotX; // + 0x24: the turn's centre x (_SP_SET_ROT's second argument)
        uint16_t pivotY; // + 0x26: the turn's centre y (_SP_SET_ROT's third argument)
        uint32_t angle; // + 0x28: the turn's angle (float bits; _SP_SET_ROT's fourth argument)
        uint32_t stepX; // + 0x2C: the x added each frame (float bits; _SP_SET_MOVE)
        uint32_t stepY; // + 0x30: the y added each frame (float bits; _SP_SET_MOVE)
        uint8_t gap034[0x4];
        CTexture texture; // + 0x38: a copy of its CTexture record (_SP_SET_TEX copies GetTexture's 0x50 bytes; a group-0x2D one is reloaded first)
    };
    static_assert(sizeof(EdSprite) == 0x88);
    static_assert(offsetof(EdSprite, textured) == 0x0);
    static_assert(offsetof(EdSprite, shown) == 0x2);
    static_assert(offsetof(EdSprite, rotated) == 0x4);
    static_assert(offsetof(EdSprite, bilinear) == 0x6);
    static_assert(offsetof(EdSprite, x) == 0x8);
    static_assert(offsetof(EdSprite, y) == 0xC);
    static_assert(offsetof(EdSprite, width) == 0x10);
    static_assert(offsetof(EdSprite, height) == 0x12);
    static_assert(offsetof(EdSprite, texU) == 0x14);
    static_assert(offsetof(EdSprite, texV) == 0x16);
    static_assert(offsetof(EdSprite, texWidth) == 0x18);
    static_assert(offsetof(EdSprite, texHeight) == 0x1A);
    static_assert(offsetof(EdSprite, red) == 0x1C);
    static_assert(offsetof(EdSprite, green) == 0x1E);
    static_assert(offsetof(EdSprite, blue) == 0x20);
    static_assert(offsetof(EdSprite, alpha) == 0x22);
    static_assert(offsetof(EdSprite, pivotX) == 0x24);
    static_assert(offsetof(EdSprite, pivotY) == 0x26);
    static_assert(offsetof(EdSprite, angle) == 0x28);
    static_assert(offsetof(EdSprite, stepX) == 0x2C);
    static_assert(offsetof(EdSprite, stepY) == 0x30);
    static_assert(offsetof(EdSprite, texture) == 0x38);
    // </view EdSprite>

    // <view EditChipAttachment>
    // An Atla chip attached to a Georama part (28 bytes each in the part's chip list, from + 0x14), as AtraTipCanDisplay checks it.
    struct EditChipAttachment
    {
        uint32_t chipNo; // + 0x00: the chip's number (GetEditAtraChipData's; negative none); AtraTipCanDisplay checks the NPC only below 40
        uint8_t gap004[0x14];
        uint32_t npcNo; // + 0x18: an NPC of the village (CSaveData::GetGrdNPCData's index; negative none): the tip shows once its data's bit 1 (2) is set
    };
    static_assert(sizeof(EditChipAttachment) == 0x1C);
    static_assert(offsetof(EditChipAttachment, chipNo) == 0x0);
    static_assert(offsetof(EditChipAttachment, npcNo) == 0x18);
    // </view EditChipAttachment>

    // <view EditEffectInfo>
    // A Georama part's effect (fire, smoke, candle; 0x70 bytes each, EnterPartsEffect's stride), set up by InitEditEffect from the part's function data and drawn by DrawEditEffect.
    struct EditEffectInfo
    {
        uint8_t gap000[0x10];
        uint32_t kind; // + 0x10: the effect's kind, from the function's kind (InitEditEffect: 1..7); DrawEditEffect: 1..3 fire, 4 smoke, 6 a candle; 0 or less none
        uint32_t mapFlag; // + 0x14: a map flag (the function data's + 0x24): when above 0 and set, CheckEditEffect hides the effect
        uint32_t hourFrom; // + 0x18: the hour the effect starts showing (ConvertTime of the function data's + 0x18; float bits)
        uint32_t hourTo; // + 0x1C: the hour it stops (ConvertTime of the function data's + 0x1C; float bits; the window may wrap past midnight)
        uint32_t frame; // + 0x20: the CFrame it follows (SearchFrame by the name at + 0, else the part's own frame; 0 none)
        uint8_t gap024[0x18];
        uint32_t posW; // + 0x3C: the w of the position at + 0x30 (1.0; the position is the function data's + 0x40, in the frame's space)
        uint8_t gap040[0x10];
        uint32_t scaleX; // + 0x50: the size's x (the function data's + 0x60; CCandleEffect::SetScale's first; the fire's size; float bits)
        uint32_t scaleY; // + 0x54: the size's y (CCandleEffect::SetScale's second; float bits)
        uint32_t scaleZ; // + 0x58: the size's z (float bits; CMapParts::DrawParts copies the three with 128.0 as w)
        uint32_t scaleW; // + 0x5C: the size's w (float bits; 1.0 makes a sound source a line from the place, + 0x30, to + 0x50: EdSetSoundSrcVol's GetDistLine)
        uint32_t word60; // + 0x60: the function data's + 0x70 (float bits): a candle (kind 6) also draws the fire when it is 0 or less; used by DrawEditEffect
        uint32_t soundNear; // + 0x64: a sound source's near distance (float bits; SndGetVolPan's: EdSetSoundSrcVol)
        uint32_t soundFar; // + 0x68: its far distance (float bits; heard within it: EdSetSoundSrcVol)
        uint8_t gap06C[0x4];
    };
    static_assert(sizeof(EditEffectInfo) == 0x70);
    static_assert(offsetof(EditEffectInfo, kind) == 0x10);
    static_assert(offsetof(EditEffectInfo, mapFlag) == 0x14);
    static_assert(offsetof(EditEffectInfo, hourFrom) == 0x18);
    static_assert(offsetof(EditEffectInfo, hourTo) == 0x1C);
    static_assert(offsetof(EditEffectInfo, frame) == 0x20);
    static_assert(offsetof(EditEffectInfo, posW) == 0x3C);
    static_assert(offsetof(EditEffectInfo, scaleX) == 0x50);
    static_assert(offsetof(EditEffectInfo, scaleY) == 0x54);
    static_assert(offsetof(EditEffectInfo, scaleZ) == 0x58);
    static_assert(offsetof(EditEffectInfo, scaleW) == 0x5C);
    static_assert(offsetof(EditEffectInfo, word60) == 0x60);
    static_assert(offsetof(EditEffectInfo, soundNear) == 0x64);
    static_assert(offsetof(EditEffectInfo, soundFar) == 0x68);
    // </view EditEffectInfo>

    // <view EditPartFunction>
    // A map part's function (EPARTS_FUNC_DATA, 0xC0 bytes: GetFuncPoint copies them from each part's PTS file into the
    // map's records, world.mapRecords, 128 at most): an effect, an object animation, a map jump, a door, a camera box,
    // an event point; src/editin.cpp, mapinfo.cpp, editor.cpp, events.cpp, objanime.cpp.
    struct EditPartFunction
    {
        uint8_t gap000[0x10];
        uint32_t kind; // + 0x10: the function's kind (1 a ground (the Georama editor's), 2 a map jump, 3, 4, 5, 0xC, 0xD, 0xE, 0xF, 0x15 effects, 6 an object animation, 7 a camera box, 9 (the editor's list), 0xA / 0xB a door, 0x10 an event point's second point, 0x11 to 0x14 event points)
        uint32_t frame; // + 0x14: its part's number (GetFuncPoint), then LoadData makes it the part's CFrame (the frame SetCameraPos searches, SearchMapJump's GetWorldPosition)
        uint32_t hourFrom; // + 0x18: the hour it starts (float bits; ConvertTime makes the effect's or event point's)
        uint32_t hourTo; // + 0x1C: the hour it ends (float bits; ConvertTime)
        uint32_t id; // + 0x20: its number: the jump's or door's (kind 2, 0xA, 0xB); kinds 0x10, 0x13, 0x14 matched to their event point by it; a camera box's priority (non-zero boxes win)
        uint32_t mapFlag; // + 0x24: a map flag (used when above 0), copied to the effect's + 0x14, the animation's + 0x88 and the event point
        uint8_t startState; // + 0x28: a signed byte: the first time the map's init flag for mapFlag is not set, LoadData and LoadPTS set it and set mapFlag to 1 when this is 0 (or not above 0, LoadPTS), else to 0
        uint8_t gap029[0x7];
        uint8_t frameName; // + 0x30: the name of the frame it is on (a C string from + 0x30; empty: the part's own frame's name)
        uint8_t gap031[0xF];
        FVector point; // + 0x40: its point (the effect's, the jump's or door's position; SearchMapJump sets w to 1.0); InitObjAnime makes x, y, z ints (the sequence's kind, + 0x14, step count)
        FVector dir; // + 0x50: its direction (y the jump's or door's angle; the animation's start)
        FVector low; // + 0x60: a camera box's low corner (inside: the point not below it); the animation's start or step
        FVector params; // + 0x70: a camera box's high corner; the animation's end; four floats the doors and event points make ints (the door's motion, the event point's + 0x1C / + 0x20)
        uint32_t matrix[16]; // + 0x80: a camera box's local matrix (float bits; times its frame's world matrix)
    };
    static_assert(sizeof(EditPartFunction) == 0xC0);
    static_assert(offsetof(EditPartFunction, kind) == 0x10);
    static_assert(offsetof(EditPartFunction, frame) == 0x14);
    static_assert(offsetof(EditPartFunction, hourFrom) == 0x18);
    static_assert(offsetof(EditPartFunction, hourTo) == 0x1C);
    static_assert(offsetof(EditPartFunction, id) == 0x20);
    static_assert(offsetof(EditPartFunction, mapFlag) == 0x24);
    static_assert(offsetof(EditPartFunction, startState) == 0x28);
    static_assert(offsetof(EditPartFunction, frameName) == 0x30);
    static_assert(offsetof(EditPartFunction, point) == 0x40);
    static_assert(offsetof(EditPartFunction, dir) == 0x50);
    static_assert(offsetof(EditPartFunction, low) == 0x60);
    static_assert(offsetof(EditPartFunction, params) == 0x70);
    static_assert(offsetof(EditPartFunction, matrix) == 0x80);
    // </view EditPartFunction>

    // <view EditPartsInfoHeader>
    // A Georama part's info as EdInitToEPInfo builds it from its INIT_PARTSINFO: this 0x78-byte header, then the cell map and the six piece names.
    struct EditPartsInfoHeader
    {
        uint32_t headerSize; // + 0x00: the header's size, 0x78: the cell map follows at this offset
        uint32_t totalSize; // + 0x04: the bytes used, header, map and names
        uint32_t width; // + 0x08: the part's width in cells (INIT_PARTSINFO's + 0x0; CEditPartsInfo::Initialize copies it)
        uint32_t depth; // + 0x0C: the part's depth in cells (INIT_PARTSINFO's + 0x4)
        uint32_t word10; // + 0x10: INIT_PARTSINFO's + 0x48; used by EdInitToEPInfo
        uint8_t gap014[0x28];
        uint32_t cellMap; // + 0x3C: the cell map (width * depth bytes after the header)
        uint8_t gap040[0x38];
    };
    static_assert(sizeof(EditPartsInfoHeader) == 0x78);
    static_assert(offsetof(EditPartsInfoHeader, headerSize) == 0x0);
    static_assert(offsetof(EditPartsInfoHeader, totalSize) == 0x4);
    static_assert(offsetof(EditPartsInfoHeader, width) == 0x8);
    static_assert(offsetof(EditPartsInfoHeader, depth) == 0xC);
    static_assert(offsetof(EditPartsInfoHeader, word10) == 0x10);
    static_assert(offsetof(EditPartsInfoHeader, cellMap) == 0x3C);
    // </view EditPartsInfoHeader>

    // <view GsAlphaReg>
    // A GS ALPHA_1 register value (64 bits), as the sce libraries hold it; MGSetGsALPHA and setAlphaFlag add it to a VIF1 packet with sceVif1PkAddGsAD (register 0x42).
    struct GsAlphaReg
    {
        uint64_t value; // + 0x00: the register's 64-bit value
    };
    static_assert(sizeof(GsAlphaReg) == 0x8);
    static_assert(offsetof(GsAlphaReg, value) == 0x0);
    // </view GsAlphaReg>

    // <view GsAlphaFields>
    // The same GS ALPHA_1 register value by the bytes the code builds it with (sceGsAlpha's bit fields: A, B, C and D
    // two bits each in its first byte, FIX its fifth), before MGSetGsALPHA or setAlphaFlag adds it to a packet: the
    // blend is (A - B) * C >> 7 + D, each of A, B, D 0 the source, 1 the frame buffer, 2 zero, C 0 the source alpha,
    // 1 the frame buffer's, 2 FIX.
    struct GsAlphaFields
    {
        uint8_t blend; // + 0x00: A (bits 0-1), B (2-3), C (4-5), D (6-7)
        uint8_t gap001[0x3];
        uint8_t fix; // + 0x04: FIX (the fixed alpha C selects with 2)
        uint8_t gap005[0x3];
    };
    static_assert(sizeof(GsAlphaFields) == 0x8);
    static_assert(offsetof(GsAlphaFields, blend) == 0x0);
    static_assert(offsetof(GsAlphaFields, fix) == 0x4);
    // </view GsAlphaFields>

    // <view GsTestFields>
    // The same GS TEST_1 register value by the bytes the code builds it with (sceGsTest's bit fields), before
    // MGSetGsTEST or SetGsReg3 adds it to a packet.
    struct GsTestFields
    {
        uint8_t alphaTest; // + 0x00: ATE (bit 0: alpha test on), ATST (1-3: its comparison), AREF's low 4 bits (4-7)
        uint8_t alphaFail; // + 0x01: AREF's high 4 bits (0-3), AFAIL (4-5: what a failing pixel keeps), DATE (6), DATM (7)
        uint8_t depthTest; // + 0x02: ZTE (bit 0: depth test on), ZTST (1-2: 0 never, 1 always, 2 greater or equal, 3 greater)
        uint8_t gap003[0x5];
    };
    static_assert(sizeof(GsTestFields) == 0x8);
    static_assert(offsetof(GsTestFields, alphaTest) == 0x0);
    static_assert(offsetof(GsTestFields, alphaFail) == 0x1);
    static_assert(offsetof(GsTestFields, depthTest) == 0x2);
    // </view GsTestFields>

    // <view GsZbufFields>
    // The same GS ZBUF_1 register value by the bytes the code builds it with (sceGsZbuf's bit fields), before
    // MGSetGsZBUF or SetGsReg3 adds it to a packet.
    struct GsZbufFields
    {
        uint8_t gap000[0x3];
        uint8_t format; // + 0x03: PSM (bits 0-3: the z buffer's format, Z32/Z24/Z16/Z16S)
        uint8_t mask; // + 0x04: ZMSK (bit 0: the z buffer is not written)
        uint8_t gap005[0x3];
    };
    static_assert(sizeof(GsZbufFields) == 0x8);
    static_assert(offsetof(GsZbufFields, format) == 0x3);
    static_assert(offsetof(GsZbufFields, mask) == 0x4);
    // </view GsZbufFields>

    // <view GsTexaFields>
    // A GS TEXA register value by the bytes the code builds it with (sceGsTexa's bit fields): the alpha given to
    // RGB24 and 16-bit texels.
    struct GsTexaFields
    {
        uint8_t alpha0; // + 0x00: TA0 (the alpha of RGB24 texels, and of 16-bit texels whose A bit is 0)
        uint8_t mode; // + 0x01: AEM (bit 7: black texels transparent)
        uint8_t gap002[0x2];
        uint8_t alpha1; // + 0x04: TA1 (the alpha of 16-bit texels whose A bit is 1)
        uint8_t gap005[0x3];
    };
    static_assert(sizeof(GsTexaFields) == 0x8);
    static_assert(offsetof(GsTexaFields, alpha0) == 0x0);
    static_assert(offsetof(GsTexaFields, mode) == 0x1);
    static_assert(offsetof(GsTexaFields, alpha1) == 0x4);
    // </view GsTexaFields>

    // <view GsTex1Fields>
    // A GS TEX1_1 register value by the half the code builds it with (sceGsTex1's bit fields): the texture's
    // filtering.
    struct GsTex1Fields
    {
        uint16_t filter; // + 0x00: LCM (bit 0), MXL (2-4: the mipmap levels), MMAG (5: bilinear when magnified), MMIN (6-8: when minified)
        uint8_t gap002[0x6];
    };
    static_assert(sizeof(GsTex1Fields) == 0x8);
    static_assert(offsetof(GsTex1Fields, filter) == 0x0);
    // </view GsTex1Fields>

    // <view GsTestReg>
    // A GS TEST_1 register value (64 bits), as the sce libraries hold it; MGSetGsTEST add it to a VIF1 packet with sceVif1PkAddGsAD (register 0x47).
    struct GsTestReg
    {
        uint64_t value; // + 0x00: the register's 64-bit value
    };
    static_assert(sizeof(GsTestReg) == 0x8);
    static_assert(offsetof(GsTestReg, value) == 0x0);
    // </view GsTestReg>

    // <view GsTex0Reg>
    // A GS TEX0 register value (64 bits: the texture's buffer base, width, pixel format, size), as the sce libraries hold it; MGMoveImage / MGStretchMoveImage take the buffer fields from it, CSpriteTable::AddTable copies it.
    struct GsTex0Reg
    {
        uint64_t value; // + 0x00: the register's 64-bit value (bits 0..13 the buffer base pointer)
    };
    static_assert(sizeof(GsTex0Reg) == 0x8);
    static_assert(offsetof(GsTex0Reg, value) == 0x0);
    // </view GsTex0Reg>

    // <view GsTexaReg>
    // A GS TEXA register value (64 bits), as the sce libraries hold it; MGSetGsTEXA add it to a VIF1 packet with sceVif1PkAddGsAD (register 0x3B).
    struct GsTexaReg
    {
        uint64_t value; // + 0x00: the register's 64-bit value
    };
    static_assert(sizeof(GsTexaReg) == 0x8);
    static_assert(offsetof(GsTexaReg, value) == 0x0);
    // </view GsTexaReg>

    // <view GsZbufReg>
    // A GS ZBUF_1 register value (64 bits), as the sce libraries hold it; MGSetGsZBUF add it to a VIF1 packet with sceVif1PkAddGsAD (register 0x4E).
    struct GsZbufReg
    {
        uint64_t value; // + 0x00: the register's 64-bit value
    };
    static_assert(sizeof(GsZbufReg) == 0x8);
    static_assert(offsetof(GsZbufReg, value) == 0x0);
    // </view GsZbufReg>

    // <view InitPartsInfo>
    // A Georama part's initial info in the edit map list (0x124 bytes each from + 0x12150): its size, its cell map, six values and six piece names (+ 0x64, 32 bytes each).
    struct InitPartsInfo
    {
        uint32_t width; // + 0x00: the part's width in cells
        uint32_t depth; // + 0x04: the part's depth in cells (the cells are halves from + 0x8, their low bytes taken)
        uint8_t gap008[0x40];
        uint32_t word48; // + 0x48: copied to the header's + 0x10; used by EdInitToEPInfo
        uint8_t gap04C[0xD8];
    };
    static_assert(sizeof(InitPartsInfo) == 0x124);
    static_assert(offsetof(InitPartsInfo, width) == 0x0);
    static_assert(offsetof(InitPartsInfo, depth) == 0x4);
    static_assert(offsetof(InitPartsInfo, word48) == 0x48);
    // </view InitPartsInfo>

    // <view InputText>
    // A text being parsed (the cloth and frame info files: PreProcess, SkipSpace, SearchCommand, GetArg): the text, its size, the read position.
    struct InputText
    {
        uint32_t text; // + 0x00: the text's characters (PreProcess blanks its // and /* */ comments)
        uint32_t size; // + 0x04: the text's length: reading stops when the position reaches it
        uint32_t pos; // + 0x08: the read position (an index into the text), advanced by SkipSpace and GetArg
    };
    static_assert(sizeof(InputText) == 0xC);
    static_assert(offsetof(InputText, text) == 0x0);
    static_assert(offsetof(InputText, size) == 0x4);
    static_assert(offsetof(InputText, pos) == 0x8);
    // </view InputText>

    // <view MdtHeader>
    // An MDT model file's header: offsets (from the header) of its tables (CCloth::Initialize builds the cloth's points from them).
    struct MdtHeader
    {
        uint8_t gap000[0xC];
        uint32_t vertexCount; // + 0x0C: the vertices (GetVertexAddress hands it out with their address)
        uint32_t vertexOffset; // + 0x10: the vertices' offset from the header (16-byte vectors; CCloth::Initialize copies one per grid point to + 0x1110)
        uint8_t gap014[0x14];
        uint32_t polygonOffset; // + 0x28: the polygon block's offset from the header (its + 0x8 the count, its entries from + 0x10)
        uint8_t gap02C[0x4];
        uint32_t vectorTableOffset; // + 0x30: the offset of a table of 16-byte vectors (CCloth::Initialize copies the one each polygon entry's + 0x8 picks to the point's + 0x6110)
        uint8_t gap034[0x4];
        uint32_t recordTableOffset; // + 0x38: the offset of a table of 0x60-byte records (CCloth::Initialize copies the one a polygon block entry's + 0x8 picks to the cloth's + 0x60)
    };
    static_assert(offsetof(MdtHeader, vertexCount) == 0xC);
    static_assert(sizeof(MdtHeader) == 0x3C);
    static_assert(offsetof(MdtHeader, vertexOffset) == 0x10);
    static_assert(offsetof(MdtHeader, polygonOffset) == 0x28);
    static_assert(offsetof(MdtHeader, vectorTableOffset) == 0x30);
    static_assert(offsetof(MdtHeader, recordTableOffset) == 0x38);
    // </view MdtHeader>

    // <view MemoryCardInfo>
    // A memory card port's info (CMemoryCardAccess + 0x4D4 + port * 36, filled by SearchMcType from sceMcGetInfo).
    struct MemoryCardInfo
    {
        uint32_t present; // + 0x00: 1 once sceMcGetInfo's answer is read (SearchMcType); 0 no card: McCheckMCPs2 answers 0
        uint32_t cardType; // + 0x04: the card's type (sceMcGetInfo's type out); McCheckMCPs2 answers 1 for 2, a PS2 card
        uint32_t formatted; // + 0x08: sceMcGetInfo's format out: 0 after sceMcSync's -2 (unformatted), 1 after -1 (SearchMcType)
        uint32_t formatChanged; // + 0x0C: SearchMcType: 1 when the card was unformatted when the search began and is now formatted, -1 the other way, else 0 (SaveMenuKeySaveCheck, SaveMenuKeyNewDir test it)
        uint32_t gameDirFound; // + 0x10: 1 when GetDir finds the game's directory on the card (sceMcChdir's sync not an error; 0 before it looks): SaveMenuKeySaveCheck reads it
        uint8_t gap014[0x4];
        uint32_t freeClusters; // + 0x18: sceMcGetInfo's free out: SaveMenuKeySave wants 80 or more
        uint32_t dirEntries; // + 0x1C: the entries sceMcGetDir found in the game's directory (its sceMcSync result; GetDir)
        uint32_t result; // + 0x20: sceMcSync's result for the info (SearchMcType); the save menus take a negative one as an error
    };
    static_assert(offsetof(MemoryCardInfo, dirEntries) == 0x1C);
    static_assert(offsetof(MemoryCardInfo, gameDirFound) == 0x10);
    static_assert(sizeof(MemoryCardInfo) == 0x24);
    static_assert(offsetof(MemoryCardInfo, present) == 0x0);
    static_assert(offsetof(MemoryCardInfo, cardType) == 0x4);
    static_assert(offsetof(MemoryCardInfo, formatted) == 0x8);
    static_assert(offsetof(MemoryCardInfo, formatChanged) == 0xC);
    static_assert(offsetof(MemoryCardInfo, freeClusters) == 0x18);
    static_assert(offsetof(MemoryCardInfo, result) == 0x20);
    // </view MemoryCardInfo>

    // <view MotionFileInfo>
    // A model's three motion files found in its pack (CMotionModel::LoadPack: name.bbp, name.mot, name.wgt; each its name, data, size), given to CreateAnimeDataEX.
    struct MotionFileInfo
    {
        uint32_t bbpName; // + 0x00: the .bbp file's name (0 when GetPackFile did not find it: CreateAnimeDataEX skips the copy)
        uint32_t bbpData; // + 0x04: the .bbp file's data in the pack (GetPackFile); copied into the motion's + 0x0
        uint32_t bbpSize; // + 0x08: the .bbp file's size in bytes (GetPackFile's out); the copy's length
        uint32_t motName; // + 0x0C: the .mot file's name (0 when not found: no key lists)
        uint32_t motData; // + 0x10: the .mot file's data: 32-byte list records, each followed by its keys (32 bytes each), built into the motion's + 0x4 Mot_List chain
        uint8_t gap014[0x4];
        uint32_t wgtName; // + 0x18: the .wgt file's name (0 when not found)
        uint32_t wgtData; // + 0x1C: the .wgt file's data: records as the .mot's, built into the motion's + 0x8 Mot_List chain
        uint8_t gap020[0x4];
    };
    static_assert(sizeof(MotionFileInfo) == 0x24);
    static_assert(offsetof(MotionFileInfo, bbpName) == 0x0);
    static_assert(offsetof(MotionFileInfo, bbpData) == 0x4);
    static_assert(offsetof(MotionFileInfo, bbpSize) == 0x8);
    static_assert(offsetof(MotionFileInfo, motName) == 0xC);
    static_assert(offsetof(MotionFileInfo, motData) == 0x10);
    static_assert(offsetof(MotionFileInfo, wgtName) == 0x18);
    static_assert(offsetof(MotionFileInfo, wgtData) == 0x1C);
    // </view MotionFileInfo>

    // <view MotionInfo>
    // One motion's frame range in a model's motion table (16 bytes each, indexed by the motion's number: SetMotionEX, NextMotionTime_GET_EX).
    struct MotionInfo
    {
        uint32_t startFrame; // + 0x00: the motion's first frame (an int; LoadPack sets the model's + 0x20 to the first motion's, as a float)
        uint32_t endFrame; // + 0x4: the motion's last frame (an int; NextMotionTime_GET_EX scales the time between startFrame and it; motionDrive ends a change's motion near it; SetDanceMotion sets a dance motion's length there)
        uint32_t step; // + 0x8: the time added a frame (float bits; SetMotionEX adds it to the MOTION_STATE's time); the dungeon's MoveChara writes it in the main character's motion entries (one path caps it at 1.0)
        uint8_t gap00C[0x4];
    };
    static_assert(sizeof(MotionInfo) == 0x10);
    static_assert(offsetof(MotionInfo, step) == 0x8);
    static_assert(offsetof(MotionInfo, endFrame) == 0x4);
    static_assert(offsetof(MotionInfo, startFrame) == 0x0);
    // </view MotionInfo>

    // <view FrameInf>
    // A model frame's motion info (tagFRAME_INF, 0xD0 bytes, one per frame: AnimeDataInit fills them, MotionProc2
    // reads them; src/motionproc.cpp).
    struct FrameInf
    {
        uint32_t parent; // + 0x00: the parent frame's number among the model's frames (CFrameVu1, 0x270 each)
        uint32_t boneQuads; // + 0x04: the bone data's size in 16-byte units (its visual's + 0xC, low 28 bits; MotionProc2 stops past 3000)
        uint32_t bones; // + 0x08: the bone data (allocated by AnimeDataInit; MotionProc2 copies it to the bone matrices)
        uint8_t gap00C[0x4];
        FMatrix matrix; // + 0x10: the frame's matrix at set-up (its + 0x1D0, copied by AnimeDataInit)
        uint8_t gap050[0x80];
    };
    static_assert(sizeof(FrameInf) == 0xD0);
    static_assert(offsetof(FrameInf, parent) == 0x0);
    static_assert(offsetof(FrameInf, boneQuads) == 0x4);
    static_assert(offsetof(FrameInf, bones) == 0x8);
    static_assert(offsetof(FrameInf, matrix) == 0x10);
    // </view FrameInf>

    // <view MotFileList>
    // A key list's record in a .mot or .wgt file (32 bytes, its keys right after it, 32 bytes each): CreateAnimeDataEX
    // copies it into a MotionKeyList and the keys into a buffer of their own, then goes on while + 0x14 is set.
    struct MotFileList
    {
        uint32_t frame; // + 0x00: the frame it moves (MotionKeyList.frame)
        uint32_t parentFrame; // + 0x04: the frame's parent (MotionKeyList.parentFrame)
        uint32_t kind; // + 0x08: the keys' kind (MotionKeyList.kind)
        uint8_t gap00C[0x4];
        uint32_t keyCount; // + 0x10: the keys' count (MotionKeyList.keyCount; the keys follow the record)
        uint32_t more; // + 0x14: not 0 when another record follows the keys (0 the last)
        uint8_t gap018[0x8];
    };
    static_assert(sizeof(MotFileList) == 0x20);
    static_assert(offsetof(MotFileList, frame) == 0x0);
    static_assert(offsetof(MotFileList, parentFrame) == 0x4);
    static_assert(offsetof(MotFileList, kind) == 0x8);
    static_assert(offsetof(MotFileList, keyCount) == 0x10);
    static_assert(offsetof(MotFileList, more) == 0x14);
    // </view MotFileList>

    // <view MotionKey>
    // A motion key (32 bytes; a MotionKeyList's keyCount of them from its keys; src/motion.cpp, src/motionproc.cpp).
    struct MotionKey
    {
        uint32_t frame; // + 0x00: its frame number (MotionProc's binary search; in a skeleton's list, MotionProc2's, the bone it sets, in 16-byte units)
        uint8_t gap004[0xC];
        uint32_t value[4]; // + 0x10: its value (a vector, sceVu0CopyVector'd by MotionProc; MotionProc2 takes the first word as the weight)
    };
    static_assert(sizeof(MotionKey) == 0x20);
    static_assert(offsetof(MotionKey, frame) == 0x0);
    static_assert(offsetof(MotionKey, value) == 0x10);
    // </view MotionKey>

    // <view MotionKeyList>
    // A motion's key list for one frame of the model (CreateAnimeDataEX builds them from the .mot/.wgt files, linked by + 0x14), searched by MotionProc.
    struct MotionKeyList
    {
        uint32_t frame; // + 0x00: the frame it moves (its tagFRAME_INF, 0xD0 each)
        uint32_t parentFrame; // + 0x04: the frame's parent (MotionProc2 finds the root by it)
        uint32_t kind; // + 0x08: the keys' kind (200: skipped by MotionProc2 and AnimeDataInit)
        uint32_t keyCount; // + 0x0C: the keys' count (32 bytes each, from the list at + 0x10; MotionProc's binary search over their frames)
        uint32_t keys; // + 0x10: the keys (32 bytes each, keyCount of them, a frame number first): MotionProc's binary search reads their frames from it
        uint32_t next; // + 0x14: the next list (Mot_List *; 0 the last)
    };
    static_assert(sizeof(MotionKeyList) == 0x18);
    static_assert(offsetof(MotionKeyList, frame) == 0x0);
    static_assert(offsetof(MotionKeyList, parentFrame) == 0x4);
    static_assert(offsetof(MotionKeyList, kind) == 0x8);
    static_assert(offsetof(MotionKeyList, next) == 0x14);
    static_assert(offsetof(MotionKeyList, keys) == 0x10);
    static_assert(offsetof(MotionKeyList, keyCount) == 0xC);
    // </view MotionKeyList>

    // <view MotionState>
    // A model's motion playback state (SetMotionEX, MotionProc, NextMotionTime_GET_EX): the time, the keys interpolated, the motion and the blend into a new one, and a look-at.
    struct MotionState
    {
        uint32_t time; // + 0x00: the current frame time (float bits); SetMotionEX adds the motion's + 0x8 step and wraps it within the motion's range
        uint32_t blend; // + 0x04: the weight between key and nextKey (float bits): time - key, or while blending into a new motion its progress (0 to 1.0 by blendStep)
        uint32_t blendStep; // + 0x08: added to blend each frame while blending into a new motion (float bits)
        uint32_t key; // + 0x0C: the frame interpolated from (fptoui of time; MotionProc searches the key lists for it)
        uint32_t nextKey; // + 0x10: the frame interpolated to: key + 1 (while blending, the new motion's frame; time takes it when the blend ends)
        uint32_t motion; // + 0x14: the motion asked for (its index in the MOTION_INFO table)
        uint32_t motionPlaying; // + 0x18: the motion playing; a blend starts when it differs from motion, which it then takes
        uint32_t blending; // + 0x1C: 1 while blending from the old motion into a new one (SetMotionEX; 0 when blend reaches 1.0)
        uint32_t camera; // + 0x20: the camera the motion moves (CCamera *; not 0: MotionProc sets its position and its reference point (SetPos, SetRef) from the key lists)
        uint32_t lookAtOn; // + 0x24: non-zero: SetMotionEX turns lookFrame toward the target (LookAt)
        uint32_t lookFrame; // + 0x28: the CFrameVu1 turned by LookAt (its first argument)
        uint32_t lookTarget; // + 0x2C: the CFrameVu1 looked at (0: the point at + 0x30 instead)
        uint8_t gap030[0x10];
        uint32_t lookConstraint; // + 0x40: LookAt's _FRAMECONSTRAINT argument
    };
    static_assert(sizeof(MotionState) == 0x44);
    static_assert(offsetof(MotionState, camera) == 0x20);
    static_assert(offsetof(MotionState, time) == 0x0);
    static_assert(offsetof(MotionState, blend) == 0x4);
    static_assert(offsetof(MotionState, blendStep) == 0x8);
    static_assert(offsetof(MotionState, key) == 0xC);
    static_assert(offsetof(MotionState, nextKey) == 0x10);
    static_assert(offsetof(MotionState, motion) == 0x14);
    static_assert(offsetof(MotionState, motionPlaying) == 0x18);
    static_assert(offsetof(MotionState, blending) == 0x1C);
    static_assert(offsetof(MotionState, lookAtOn) == 0x24);
    static_assert(offsetof(MotionState, lookFrame) == 0x28);
    static_assert(offsetof(MotionState, lookTarget) == 0x2C);
    static_assert(offsetof(MotionState, lookConstraint) == 0x40);
    // </view MotionState>

    // <view MotionType>
    // A model's motion data built from its .bbp/.mot/.wgt files (CreateAnimeDataEX), played by SetMotionEX and set up on a frame tree by AnimeDataInit.
    struct MotionType
    {
        uint32_t bbpData; // + 0x00: the .bbp file's copy (allocated by CreateAnimeDataEX, its size / 16 + 1 quadwords)
        uint32_t motKeys; // + 0x04: the .mot key lists' head (Mot_List, linked by + 0x14; 0 none); SetMotionEX runs MotionProc on each
        uint32_t wgtKeys; // + 0x08: the .wgt key lists' head (Mot_List, linked by + 0x14; 0 none); SetMotionEX runs MotionProc2 on each, AnimeDataInit walks it
    };
    static_assert(sizeof(MotionType) == 0xC);
    static_assert(offsetof(MotionType, bbpData) == 0x0);
    static_assert(offsetof(MotionType, motKeys) == 0x4);
    static_assert(offsetof(MotionType, wgtKeys) == 0x8);
    // </view MotionType>

    // <view MotionSlot>
    // A character's motion slot (0x80 bytes: CCharacter.motionTypes and shadowMotionTypes point at them, slot 0's at
    // the character's + 0x2E0 and + 0x360): its motion data, its playback state and the tables SetMotionEX takes with
    // them (SetMotionEX(frame, &type, motionInfo, &state, frameInf); ShadowStep copies the state to the shadow's).
    struct MotionSlot
    {
        MotionType type; // + 0x00: its motion data (CreateAnimeDataEX's)
        uint8_t gap00C[0x4];
        MotionState state; // + 0x10: its playback state
        uint8_t gap054[0xC];
        uint32_t frameInf; // + 0x60: its frame data (tagFRAME_INF *, AnimeDataInit's; 0 none)
        uint32_t motionInfo; // + 0x64: its motions' table (MOTION_INFO, 0x10 bytes each; 0 none)
        uint8_t gap068[0x18];
    };
    static_assert(sizeof(MotionSlot) == 0x80);
    static_assert(offsetof(MotionSlot, type) == 0x0);
    static_assert(offsetof(MotionSlot, state) == 0x10);
    static_assert(offsetof(MotionSlot, frameInf) == 0x60);
    static_assert(offsetof(MotionSlot, motionInfo) == 0x64);
    // </view MotionSlot>

    // <view MoveCheckInfo>
    // What MoveCheck found under a move's end: whether it lands on a floor polygon, the polygon (GetFootPoly's, twice) and the foot point.
    struct MoveCheckInfo
    {
        uint32_t onFloor; // + 0x00: 1 when the move's end is close enough above the floor polygon found that it stands on it (the result takes the foot point); else 0
        uint8_t gap004[0x5C];
        uint32_t polyFound; // + 0x60: 1 when GetFootPoly found a floor polygon (its 0x50 bytes copied to + 0x10 and + 0x70, the foot point to + 0xC0); else 0
        uint8_t gap064[0x6C];
    };
    static_assert(sizeof(MoveCheckInfo) == 0xD0);
    static_assert(offsetof(MoveCheckInfo, onFloor) == 0x0);
    static_assert(offsetof(MoveCheckInfo, polyFound) == 0x60);
    // </view MoveCheckInfo>

    // <view NameTree>
    // A node of a pack file's name tree (16 bytes; create_word_tree, add_tree, search_tree): its name, its children.
    struct NameTree
    {
        uint8_t gap000[0x8];
        uint32_t firstChild; // + 0x08: the first child node (0 none; the children linked through their + 0xC; add_tree appends there)
        uint8_t gap00C[0x4];
    };
    static_assert(sizeof(NameTree) == 0x10);
    static_assert(offsetof(NameTree, firstChild) == 0x8);
    // </view NameTree>

    // <view ObjectHandle>
    // An event script's handle on an object: a map part, a character or up to 12 frames (get_obj_pos, set_obj_pos, set_obj_rot, set_obj_scale, set_attr_obj).
    struct ObjectHandle
    {
        uint32_t mapParts; // + 0x00: the CMapParts handled (0 none; get_obj_pos asks its GetPosition, set_obj_pos its vtable's SetPosition)
        uint32_t character; // + 0x04: the CCharacter handled when there is no map part (0 none; its vtable at + 0xA0, its root frame at + 0xBC takes set_attr_obj); else the 12 CFrame pointers from + 0x8 are used
        uint32_t frames[12]; // + 0x08: its frames (CFrame pointers): a map part's four frames, collision frame, two extra models, second collision frame (put at the part's position and rotation) and sub frame; a character's root and part frames; or the one frame SetObjHandle(int, CFrame *) gives. With a frame name, each is replaced by its child of that name (CFrame::SearchFrame) and mapParts cleared
    };
    static_assert(sizeof(ObjectHandle) == 0x38);
    static_assert(offsetof(ObjectHandle, mapParts) == 0x0);
    static_assert(offsetof(ObjectHandle, character) == 0x4);
    static_assert(offsetof(ObjectHandle, frames) == 0x8);
    constexpr uint32_t kObjectHandles = 0x1D3D620; // 32 of them (GetObjHandle's, right after EdEventInfo; EdInitEventParam clears them)
    inline ObjectHandle &objectHandles(uint8_t *ram, uint32_t i) { return *Ptr<ObjectHandle>{ram, kObjectHandles + i * 0x38}; }
    // </view ObjectHandle>

    // <view PtsArchive>
    // A town's PTS archive (edPtsBuffer, LoadFile2 of the map's PTS file): its parts' files by name (SearchPTS by name
    // or by number gives the archive plus the entry's offset, a PtsPart).
    struct PtsEntry
    {
        uint8_t name[0x10]; // + 0x00: the part's name (a C string; SearchPTS compares the name after its last '/')
        uint32_t offset; // + 0x10: its file's offset from the archive's start
        uint8_t gap014[0x1C];
    };
    static_assert(sizeof(PtsEntry) == 0x30);
    static_assert(offsetof(PtsEntry, name) == 0x0);
    static_assert(offsetof(PtsEntry, offset) == 0x10);
    struct PtsArchive
    {
        uint8_t gap000[0x4];
        uint32_t count; // + 0x04: how many parts
        uint8_t gap008[0x8];
        PtsEntry entries[1]; // + 0x10: the parts (count of them)
    };
    static_assert(sizeof(PtsArchive) == 0x40);
    static_assert(offsetof(PtsArchive, count) == 0x4);
    static_assert(offsetof(PtsArchive, entries) == 0x10);
    // </view PtsArchive>

    // <view PtsPart>
    // A town part's file in the PTS archive (SearchPTS's result: the archive plus its entry's offset): its info block and
    // its models' and collisions' places, each an offset from this header and a size (0 for none). LoadPTS hands the
    // nine (LODs 0 to 3, extra model A, collision, extra model B, sub model, second collision) to LoadMDSFile /
    // LoadMapObject's file list and LoadCollisionFile.
    struct PtsPart
    {
        uint8_t gap000[0x4];
        uint32_t infoOffset; // + 0x04: its info block's offset from this header (a PtsInfo)
        uint8_t gap008[0x40];
        uint32_t lodOffsets[4]; // + 0x48: its model's four levels of detail (LoadMDSFile takes the first, LoadMDSFileLOD all four)
        uint32_t lodSizes[4]; // + 0x58: their sizes
        uint8_t gap068[0x10];
        uint32_t collisionOffset; // + 0x78: its collision model (LoadCollisionFile: CMapParts.collisionFrame)
        uint32_t collisionSize; // + 0x7C
        uint8_t gap080[0x10];
        uint32_t extraAOffset; // + 0x90: a further model (CMapParts.extraModelA)
        uint32_t extraASize; // + 0x94
        uint8_t gap098[0x10];
        uint32_t extraBOffset; // + 0xA8: a further model (CMapParts.extraModelB)
        uint32_t extraBSize; // + 0xAC
        uint8_t gap0B0[0x10];
        uint32_t collision2Offset; // + 0xC0: a second collision model (CMapParts.collisionFrame2, put at the part's position and rotation)
        uint32_t collision2Size; // + 0xC4
        uint8_t gap0C8[0x10];
        uint32_t subOffset; // + 0xD8: a sub model (CMapParts.subFrame)
        uint32_t subSize; // + 0xDC
    };
    static_assert(sizeof(PtsPart) == 0xE0);
    static_assert(offsetof(PtsPart, infoOffset) == 0x4);
    static_assert(offsetof(PtsPart, lodOffsets) == 0x48);
    static_assert(offsetof(PtsPart, lodSizes) == 0x58);
    static_assert(offsetof(PtsPart, collisionOffset) == 0x78);
    static_assert(offsetof(PtsPart, collisionSize) == 0x7C);
    static_assert(offsetof(PtsPart, extraAOffset) == 0x90);
    static_assert(offsetof(PtsPart, extraASize) == 0x94);
    static_assert(offsetof(PtsPart, extraBOffset) == 0xA8);
    static_assert(offsetof(PtsPart, extraBSize) == 0xAC);
    static_assert(offsetof(PtsPart, collision2Offset) == 0xC0);
    static_assert(offsetof(PtsPart, collision2Size) == 0xC4);
    static_assert(offsetof(PtsPart, subOffset) == 0xD8);
    static_assert(offsetof(PtsPart, subSize) == 0xDC);
    // </view PtsPart>

    // <view PtsInfo>
    // A town part's info block in its PTS file (PtsPart.infoOffset on): the full LoadPTS copies it whole into the
    // parts' allocator and turns its offsets (from the block's start) into pointers.
    struct PtsInfo
    {
        uint8_t gap000[0x4];
        uint32_t size; // + 0x04: the block's size in bytes (LoadPTS allocates size / 16 + 1 quads and copies it)
        uint8_t gap008[0x1C];
        uint32_t positionX; // + 0x24: its position (float bits; LoadPTS hands x, y, z with w from 0x26A7E0 to the part's SetPosition, vtable + 0x14)
        uint32_t positionY; // + 0x28
        uint32_t positionZ; // + 0x2C
        uint32_t rotationX; // + 0x30: its rotation (float bits; to the part's SetRotation, vtable + 0x30)
        uint32_t rotationY; // + 0x34
        uint32_t rotationZ; // + 0x38
        uint32_t table3C; // + 0x3C: an offset made a pointer
        uint8_t gap040[0x18];
        uint32_t tables[6]; // + 0x58: six offsets made pointers (0 for none)
        uint32_t functions; // + 0x70: its functions' offset (EPARTS_FUNC_DATA, 0xC0 bytes each; GetFuncPoint copies them out), made a pointer: CMapParts.word110
        uint32_t functionCount; // + 0x74: how many (CMapParts.word10C)
    };
    static_assert(sizeof(PtsInfo) == 0x78);
    static_assert(offsetof(PtsInfo, size) == 0x4);
    static_assert(offsetof(PtsInfo, positionX) == 0x24);
    static_assert(offsetof(PtsInfo, positionY) == 0x28);
    static_assert(offsetof(PtsInfo, positionZ) == 0x2C);
    static_assert(offsetof(PtsInfo, rotationX) == 0x30);
    static_assert(offsetof(PtsInfo, rotationY) == 0x34);
    static_assert(offsetof(PtsInfo, rotationZ) == 0x38);
    static_assert(offsetof(PtsInfo, table3C) == 0x3C);
    static_assert(offsetof(PtsInfo, tables) == 0x58);
    static_assert(offsetof(PtsInfo, functions) == 0x70);
    static_assert(offsetof(PtsInfo, functionCount) == 0x74);
    // </view PtsInfo>

    // <view ScreenRect>
    // A rectangle in screen pixels (x, y, width, height; ints): a sprite's source or destination, a message window's hit test.
    struct ScreenRect
    {
        uint32_t x; // + 0x00: the left edge (CheckPosInOutForRect: x <= px <= x + width)
        uint32_t y; // + 0x04: the top edge
        uint32_t width; // + 0x08: the width (GetDisPosToRect measures from x + width / 2)
        uint32_t height; // + 0x0C: the height
    };
    static_assert(sizeof(ScreenRect) == 0x10);
    static_assert(offsetof(ScreenRect, x) == 0x0);
    static_assert(offsetof(ScreenRect, y) == 0x4);
    static_assert(offsetof(ScreenRect, width) == 0x8);
    static_assert(offsetof(ScreenRect, height) == 0xC);
    // </view ScreenRect>

    // <view ScriptCommand>
    // An entry of the title script's command table (0x1DD5380, 0x2C bytes each): its name, the name's length, the argument count, then each argument's type from + 0xC.
    struct ScriptCommand
    {
        uint32_t name; // + 0x0: the command's name (char *): Step memcmp's the text at the read position against it, nameLength bytes
        uint32_t nameLength; // + 0x4: the name's length: Step compares that many bytes and moves the read position past them when they match
        uint32_t argCount; // + 0x08: the number of arguments: CheckScript calls CheckArg only when non-zero, and CheckArg reads that many (types at + 0xC + 4 i)
        uint8_t gap00C[0x20];
    };
    static_assert(sizeof(ScriptCommand) == 0x2C);
    static_assert(offsetof(ScriptCommand, nameLength) == 0x4);
    static_assert(offsetof(ScriptCommand, name) == 0x0);
    static_assert(offsetof(ScriptCommand, argCount) == 0x8);
    // </view ScriptCommand>

    // <view ScriptFunction>
    // A script function's description (CRunScript::call_func: where its code starts and its stack frame's size).
    struct ScriptFunction
    {
        uint32_t codeOffset; // + 0x00: the function's first instruction, as an offset from the script's code (call_func returns code + it)
        uint32_t name; // + 0x4: the function's name (char *; the VM's runtime errors print it: "RUNTIME ERROR at _CMP: %s: operand is not number")
        uint32_t frameSlots; // + 0x08: the frame's stack slots, arguments and locals (8 bytes each): the stack top is moved to the frame + it x 8
        uint32_t argCount; // + 0x0C: the arguments already pushed: the frame starts that many slots below the stack top; the slots after them are zeroed
    };
    static_assert(sizeof(ScriptFunction) == 0x10);
    static_assert(offsetof(ScriptFunction, name) == 0x4);
    static_assert(offsetof(ScriptFunction, codeOffset) == 0x0);
    static_assert(offsetof(ScriptFunction, frameSlots) == 0x8);
    static_assert(offsetof(ScriptFunction, argCount) == 0xC);
    // </view ScriptFunction>

    // <view InfoArgs>
    // An info file command's arguments (the void ** every Command...__FPPv handler takes: ReadInfo's GetArg fills 16
    // buffers of 256 bytes on its stack and hands their pointers; the cloth, edit map, sound, texture animation and map
    // info readers do the same).
    struct InfoArgs
    {
        uint32_t args[16]; // + 0x00: the arguments (char *, in the command's order)
    };
    static_assert(sizeof(InfoArgs) == 0x40);
    static_assert(offsetof(InfoArgs, args) == 0x0);
    // </view InfoArgs>

    // <view SoundSrc>
    // A town sound source (0x88 bytes; 4 at 0x1D19720: init_sound_src frees them, get_sound_src finds a sound's or a
    // free one, EdSetSoundSrcVol adds each nearby map effect's volume and pan, EdPlaySoundSrc plays the loudest).
    struct SoundSrc
    {
        uint32_t sound; // + 0x00: the sound effect's number (-1 free)
        uint32_t count; // + 0x04: the volumes and pans gathered this frame (up to 16; 0 from init_sound_src)
        uint32_t volumes[16]; // + 0x08: their volumes (float bits; SndGetVolPan's)
        uint32_t pans[16]; // + 0x48: their pans (float bits; SndGetVolPan's)
    };
    static_assert(sizeof(SoundSrc) == 0x88);
    static_assert(offsetof(SoundSrc, sound) == 0x0);
    static_assert(offsetof(SoundSrc, count) == 0x4);
    static_assert(offsetof(SoundSrc, volumes) == 0x8);
    static_assert(offsetof(SoundSrc, pans) == 0x48);
    constexpr uint32_t kSoundSrcs = 0x1D19720; // 4 of them
    // </view SoundSrc>

    // <view ScriptFuncEntry>
    // A compiled script program's function entry (8 bytes, in the table at the header's + funcTableOffset; CRunScript::run looks one up by its id).
    struct ScriptFuncEntry
    {
        uint32_t id; // + 0x00: the function's number (run's int)
        uint32_t offset; // + 0x04: its code's offset from the header (run sets curFunc to header + it)
    };
    static_assert(sizeof(ScriptFuncEntry) == 0x8);
    static_assert(offsetof(ScriptFuncEntry, id) == 0x0);
    static_assert(offsetof(ScriptFuncEntry, offset) == 0x4);
    // </view ScriptFuncEntry>

    // <view ScriptProgramHeader>
    // A compiled script program's header (RS_PROG_HEADER: CRunScript::load, reload, run).
    struct ScriptProgramHeader
    {
        uint8_t gap000[0x4];
        uint32_t mainOffset; // + 0x04: the main function's offset from the header (run with a negative number starts there)
        uint32_t codeOffset; // + 0x08: the code's offset from the header (load and reload set the CRunScript's code to header + it)
        uint32_t funcTableOffset; // + 0x0C: the function table's offset from the header (ScriptFuncEntry, funcCount of them)
        uint32_t funcCount; // + 0x10: the functions in the table (run looks its number up among them)
    };
    static_assert(sizeof(ScriptProgramHeader) == 0x14);
    static_assert(offsetof(ScriptProgramHeader, mainOffset) == 0x4);
    static_assert(offsetof(ScriptProgramHeader, codeOffset) == 0x8);
    static_assert(offsetof(ScriptProgramHeader, funcTableOffset) == 0xC);
    static_assert(offsetof(ScriptProgramHeader, funcCount) == 0x10);
    // </view ScriptProgramHeader>

    // <view ScriptInstruction>
    // One of the script VM's instructions (vmcode_t, 12 bytes; CRunScript's pc walks them, exe dispatches on the opcode).
    struct ScriptInstruction
    {
        uint32_t opcode; // + 0x00: the instruction (0..0x1E: exe's jump table)
        uint32_t operand; // + 0x04: its first operand (a stack slot, a value, a jump's target...)
        uint32_t operand2; // + 0x08: its second operand
    };
    static_assert(sizeof(ScriptInstruction) == 0xC);
    static_assert(offsetof(ScriptInstruction, opcode) == 0x0);
    static_assert(offsetof(ScriptInstruction, operand) == 0x4);
    static_assert(offsetof(ScriptInstruction, operand2) == 0x8);
    // </view ScriptInstruction>

    // <view ScriptStackData>
    // A slot of the script VM's value stack (8 bytes; the script functions get their arguments as an array of them).
    struct ScriptStackData
    {
        uint32_t type; // + 0x00: the value's type: 0 int, 1 float, 3 the address of another slot (SetStack writes through it)
        uint32_t value; // + 0x04: the int, the float's bits, the string's address or the slot's address
    };
    static_assert(sizeof(ScriptStackData) == 0x8);
    static_assert(offsetof(ScriptStackData, type) == 0x0);
    static_assert(offsetof(ScriptStackData, value) == 0x4);
    // </view ScriptStackData>

    // <view ScriptStackValue>
    // The same script stack value read or written whole (a doubleword: CRunScript::pop returns it in memory, its
    // callers pass it on by value to chk_int, chk_float and the like).
    struct ScriptStackValue
    {
        uint64_t packed; // + 0x00: the type (low word) and the value (high word)
    };
    static_assert(sizeof(ScriptStackValue) == 0x8);
    static_assert(offsetof(ScriptStackValue, packed) == 0x0);
    // </view ScriptStackValue>

    // <view SeSequence>
    // A sound effect played for a time (32 of them, 8 bytes each, at 0x1CFB530: SndSeSeqPlayStop, SndSeSeqStep, SndSeSeqAllStop).
    struct SeSequence
    {
        uint16_t seNo; // + 0x00: the sound effect (-1: the entry is free; InitSeSeq sets it, SndSeSeqStep skips such entries)
        uint16_t length; // + 0x02: the frames it lasts (SndSeSeqPlayStop's second argument): SndSeSeqStep stops it (SndSeStop, InitSeSeq) once count reaches it
        uint16_t count; // + 0x04: the frames since it started (SndSeSeqStep adds 1 a frame and plays the effect at 0; SndSeSeqPlayStop sets 1 when the effect already has an entry)
        uint16_t pan; // + 0x06: SndSeSeqPlayStop's third argument: SndSePlay's pan, SndSeStop's second; GetSeSeq matches entries by it and the effect
    };
    static_assert(sizeof(SeSequence) == 0x8);
    static_assert(offsetof(SeSequence, seNo) == 0x0);
    static_assert(offsetof(SeSequence, length) == 0x2);
    static_assert(offsetof(SeSequence, count) == 0x4);
    static_assert(offsetof(SeSequence, pan) == 0x6);
    // </view SeSequence>

    // <view ShopListItem>
    // An entry of the shop's goods list (252 bytes each from shopList, indexed by the cursor): the item's number, then its data.
    struct ShopListItem
    {
        uint16_t itemId; // + 0x00: the item's number (WhatIsKindofItem's argument; InitShopItemListData clears it and the 0xF8 bytes after + 0x4)
        uint8_t gap002[0xFA];
    };
    static_assert(sizeof(ShopListItem) == 0xFC);
    static_assert(offsetof(ShopListItem, itemId) == 0x0);
    // </view ShopListItem>

    // <view SpriteRgba>
    // A sprite's colour, 4 bytes (SetspRGBA sets them; the set2D/3D sprite routines put them in the GS RGBAQ).
    struct SpriteRgba
    {
        uint8_t red; // + 0x00: red
        uint8_t green; // + 0x01: green
        uint8_t blue; // + 0x02: blue
        uint8_t alpha; // + 0x03: alpha
    };
    static_assert(sizeof(SpriteRgba) == 0x4);
    static_assert(offsetof(SpriteRgba, red) == 0x0);
    static_assert(offsetof(SpriteRgba, green) == 0x1);
    static_assert(offsetof(SpriteRgba, blue) == 0x2);
    static_assert(offsetof(SpriteRgba, alpha) == 0x3);
    // </view SpriteRgba>

    // <view Tim2Header>
    // A TIM2 texture file's start: its 16-byte file header, then the first picture header at + 0x10 (SetTextureInfo fills a CTexture from it).
    struct Tim2Header
    {
        uint8_t gap000[0x18];
        uint32_t imageSize; // + 0x18: the picture's pixel data size in bytes (TIM2 picture header + 0x8)
        uint16_t headerSize; // + 0x1C: the picture header's size (the pixels follow it; TIM2 picture header + 0xC)
        uint8_t gap01E[0x3];
        uint8_t mipMapCount; // + 0x21: the picture's mipmap textures (TIM2 picture header + 0x11)
        uint8_t gap022[0x1];
        uint8_t imageType; // + 0x23: the picture's pixel type: 1 16-bit, 2 24-bit, 3 32-bit, 4 4-bit, 5 8-bit indexed (SetTextureInfo picks the GS pixel format from it)
        uint16_t imageWidth; // + 0x24: the picture's width in pixels (copied to the CTexture's + 0x2)
        uint16_t imageHeight; // + 0x26: the picture's height in pixels
    };
    static_assert(sizeof(Tim2Header) == 0x28);
    static_assert(offsetof(Tim2Header, mipMapCount) == 0x21);
    static_assert(offsetof(Tim2Header, headerSize) == 0x1C);
    static_assert(offsetof(Tim2Header, imageSize) == 0x18);
    static_assert(offsetof(Tim2Header, imageType) == 0x23);
    static_assert(offsetof(Tim2Header, imageWidth) == 0x24);
    static_assert(offsetof(Tim2Header, imageHeight) == 0x26);
    // </view Tim2Header>

    // <view TrapCircle>
    // A dungeon floor's trap circle (three of them, 32 bytes apart, at CDungeonMap + 0x10AB0: SetupTrapCircle, DistTrapCircle), the one the player stepped on given to Run_TrapCircle.
    struct TrapCircle
    {
        uint8_t gap000[0x14];
        uint32_t effect; // + 0x14: the circle's effect, 0..9 (SetupTrapCircle's random pick, capped at 9); Run_TrapCircle's jump table on it gives an ailment, money, the monsters' AllBin2, the weapon's change...
        uint8_t gap018[0x8];
    };
    static_assert(sizeof(TrapCircle) == 0x20);
    static_assert(offsetof(TrapCircle, effect) == 0x14);
    // </view TrapCircle>

    // <view ArgSpills>
    // A routine's argument registers kept in its stack frame (stored once in its prologue, only read after; where it
    // keeps one is its own, so this names the slot by the register: the gcc EE ABI's r4..r11, its 1st to 8th argument,
    // r4 a method's this).
    struct ArgSpills
    {
        uint32_t r4; // + 0x00: the routine's r4 on entry (its 1st argument register)
        uint32_t r5; // + 0x04: the routine's r5 on entry (its 2nd argument register)
        uint32_t r6; // + 0x08: the routine's r6 on entry (its 3rd argument register)
        uint32_t r7; // + 0x0C: the routine's r7 on entry (its 4th argument register)
        uint32_t r8; // + 0x10: the routine's r8 on entry (its 5th argument register)
        uint32_t r9; // + 0x14: the routine's r9 on entry (its 6th argument register)
        uint32_t r10; // + 0x18: the routine's r10 on entry (its 7th argument register)
        uint32_t r11; // + 0x1C: the routine's r11 on entry (its 8th argument register)
    };
    static_assert(sizeof(ArgSpills) == 0x20);
    static_assert(offsetof(ArgSpills, r4) == 0x0);
    static_assert(offsetof(ArgSpills, r5) == 0x4);
    static_assert(offsetof(ArgSpills, r6) == 0x8);
    static_assert(offsetof(ArgSpills, r7) == 0xC);
    static_assert(offsetof(ArgSpills, r8) == 0x10);
    static_assert(offsetof(ArgSpills, r9) == 0x14);
    static_assert(offsetof(ArgSpills, r10) == 0x18);
    static_assert(offsetof(ArgSpills, r11) == 0x1C);
    // </view ArgSpills>

    // <view FileSize>
    // A file's size out argument (int *size: GetPackFile, LoadFile, LoadFile2 and LoadFileBG store the file's
    // bytes there when it is non-zero).
    struct FileSize
    {
        uint32_t size; // + 0x00: the file's size in bytes
    };
    static_assert(sizeof(FileSize) == 0x4);
    static_assert(offsetof(FileSize, size) == 0x0);
    // </view FileSize>

    // <view MenuClipY>
    // MenuTextureClip's first argument (int &y: a sprite row's screen y, moved down to the clip's top).
    struct MenuClipY
    {
        uint32_t y; // + 0x00: the row's screen y
    };
    static_assert(sizeof(MenuClipY) == 0x4);
    static_assert(offsetof(MenuClipY, y) == 0x0);
    // </view MenuClipY>

    // <view MenuClipV>
    // MenuTextureClip's second argument (int &v: the row's texture v, moved down as much as its y).
    struct MenuClipV
    {
        uint32_t v; // + 0x00: the row's texture v
    };
    static_assert(sizeof(MenuClipV) == 0x4);
    static_assert(offsetof(MenuClipV, v) == 0x0);
    // </view MenuClipV>

    // <view MenuClipHeight>
    // MenuTextureClip's third argument (int &height: the row's height, cut to the clip's top and bottom).
    struct MenuClipHeight
    {
        uint32_t height; // + 0x00: the row's height
    };
    static_assert(sizeof(MenuClipHeight) == 0x4);
    static_assert(offsetof(MenuClipHeight, height) == 0x0);
    // </view MenuClipHeight>

    // <view IntPoint>
    // A screen point of two ints (AreaAddPos's int *point).
    struct IntPoint
    {
        uint32_t x; // + 0x00: x
        uint32_t y; // + 0x04: y
    };
    static_assert(sizeof(IntPoint) == 0x8);
    static_assert(offsetof(IntPoint, x) == 0x0);
    static_assert(offsetof(IntPoint, y) == 0x4);
    // </view IntPoint>

    // <view IntBounds>
    // A box as its edges, four ints (AreaAddPos's int *box and int *out: grown to take in a point).
    struct IntBounds
    {
        uint32_t left; // + 0x00: the left edge (the least x)
        uint32_t top; // + 0x04: the top edge (the least y)
        uint32_t right; // + 0x08: the right edge (the most x)
        uint32_t bottom; // + 0x0C: the bottom edge (the most y)
    };
    static_assert(sizeof(IntBounds) == 0x10);
    static_assert(offsetof(IntBounds, left) == 0x0);
    static_assert(offsetof(IntBounds, top) == 0x4);
    static_assert(offsetof(IntBounds, right) == 0x8);
    static_assert(offsetof(IntBounds, bottom) == 0xC);
    // </view IntBounds>

    // <view HsSynthMessage>
    // A message for the hardware synthesizer's MIDI input (sceMSIn_PutHsMsg's third argument): a status byte, then
    // its data bytes (CSound::SE_Play sends 0xF9 with a sub-command, a channel and a value, then 0xFD with the effect's
    // number, volume, pan and pitch).
    struct HsSynthMessage
    {
        uint8_t status; // + 0x00: the message (0xF9, 0xFD)
        uint8_t data[0x7]; // + 0x01: its data bytes
    };
    static_assert(sizeof(HsSynthMessage) == 0x8);
    static_assert(offsetof(HsSynthMessage, status) == 0x0);
    static_assert(offsetof(HsSynthMessage, data) == 0x1);
    // </view HsSynthMessage>

    // <view MesWinSize>
    // A message window's size as ClsMes::NeedMesWinWH gives it back (its int *): the longest line in characters, the
    // lines, and the same in pixels.
    struct MesWinSize
    {
        uint32_t columns; // + 0x00: the longest line's characters
        uint32_t rows; // + 0x04: the lines (callers add one)
        uint32_t widthPx; // + 0x08: the window's width in pixels
        uint32_t heightPx; // + 0x0C: the window's height in pixels (callers add the cell height)
    };
    static_assert(sizeof(MesWinSize) == 0x10);
    static_assert(offsetof(MesWinSize, columns) == 0x0);
    static_assert(offsetof(MesWinSize, rows) == 0x4);
    static_assert(offsetof(MesWinSize, widthPx) == 0x8);
    static_assert(offsetof(MesWinSize, heightPx) == 0xC);
    // </view MesWinSize>

    // <view ShopGood>
    // A shop's good (0xFC bytes: the shop's list of 30, shopList, and the goods held back while it is open,
    // itemShopHeld): its item number, then an item's count, or a weapon's (0xF8 bytes, WeaponHave) or an
    // attachment's (0x20, AttachList) copy from + 4 (ShopCancelGoodReturn2, the shop menus).
    struct ShopGood
    {
        uint16_t item; // + 0x00: the good's item number (below 81: an item; a weapon from 257; else an attachment)
        uint8_t gap002[0x2];
        uint32_t count; // + 0x04: an item's count (a weapon's or an attachment's record starts here instead)
        uint8_t gap008[0xF4];
    };
    static_assert(sizeof(ShopGood) == 0xFC);
    static_assert(offsetof(ShopGood, item) == 0x0);
    static_assert(offsetof(ShopGood, count) == 0x4);
    // </view ShopGood>

    // <view ShopCancelGoodReturn2Frame>
    // ShopCancelGoodReturn2's stack frame: the bag's item pack and GetBoardSpace's answer for a bought good.
    struct ShopCancelGoodReturn2Frame
    {
        uint8_t gap000[0xA0];
        uint32_t itemPack; // + 0xA0: the party's item pack (the user status's + 0x4360, ItemPack)
        uint8_t gap0A4[0x18];
        uint32_t boardKind; // + 0xBC: the board a bought good goes to (GetBoardSpace's int *: 0 the pack, 1 a weapon, 2 an attachment; -1 before)
    };
    static_assert(sizeof(ShopCancelGoodReturn2Frame) == 0xC0);
    static_assert(offsetof(ShopCancelGoodReturn2Frame, itemPack) == 0xA0);
    static_assert(offsetof(ShopCancelGoodReturn2Frame, boardKind) == 0xBC);
    // </view ShopCancelGoodReturn2Frame>

    // <view CObjectFrameVtbl>
    // The virtual table of CObjectFrame, CMapObject, CMapParts (gcc 2: two zero words, then the virtual routines' addresses;
    // dc.elf at 0x2a1530, 0x2a1490, 0x2a1680): each slot named by the virtual routine it calls (the
    // routine each class has there, where they differ).
    struct CObjectFrameVtbl
    {
        uint32_t header[2]; // + 0x00: zero (the gcc 2 vtable's offset and type words)
        uint32_t step; // + 0x08: CObject::Step()
        uint32_t setMass; // + 0x0C: CObject::SetMass(float)
        uint32_t setPositionVec; // + 0x10: CObject::SetPosition(CVector3<f>)
        uint32_t setPositionPtr; // + 0x14: CObject::SetPosition(float *) in CObjectFrame/CMapObject; CMapParts::SetPosition(float *) in CMapParts
        uint32_t setPositionXyz; // + 0x18: CObject::SetPosition(float, float, float) in CObjectFrame/CMapObject; CMapParts::SetPosition(float, float, float) in CMapParts
        uint32_t setVelocity; // + 0x1C: CObject::SetVelocity(CVector3<f>)
        uint32_t setAcceleration; // + 0x20: CObject::SetAcceleration(CVector3<f>)
        uint32_t setGravity; // + 0x24: CObject::SetGravity(CVector3<f>)
        uint32_t setMoment; // + 0x28: CObjectFrame::SetMoment(CVector3<f>)
        uint32_t setRotationVec; // + 0x2C: CObjectFrame::SetRotation(CVector3<f>)
        uint32_t setRotationXyz; // + 0x30: CObjectFrame::SetRotation(float, float, float) in CObjectFrame/CMapObject; CMapParts::SetRotation(float, float, float) in CMapParts
        uint32_t setRotationPtr; // + 0x34: CObject::SetRotation(float *)
        uint32_t setRotVelocity; // + 0x38: CObjectFrame::SetRotVelocity(CVector3<f>)
        uint32_t setRotAcceleration; // + 0x3C: CObjectFrame::SetRotAcceleration(CVector3<f>)
        uint32_t getMass; // + 0x40: CObject::GetMass()
        uint32_t getPosition; // + 0x44: CObject::GetPosition(CVector3<f> *)
        uint32_t getVelocityVec; // + 0x48: CObject::GetVelocity(CVector3<f> *)
        uint32_t getAccelerationVec; // + 0x4C: CObject::GetAcceleration(CVector3<f> *)
        uint32_t getGravityVec; // + 0x50: CObject::GetGravity(CVector3<f> *)
        uint32_t getMomentVec; // + 0x54: CObject::GetMoment(CVector3<f> *)
        uint32_t getRotationPtr; // + 0x58: CObject::GetRotation(float *)
        uint32_t getRotationVec; // + 0x5C: CObject::GetRotation(CVector3<f> *)
        uint32_t getRotVelocityVec; // + 0x60: CObject::GetRotVelocity(CVector3<f> *)
        uint32_t getRotAccelerationVec; // + 0x64: CObject::GetRotAcceleration(CVector3<f> *)
        uint32_t getVelocity; // + 0x68: CObject::GetVelocity()
        uint32_t getAcceleration; // + 0x6C: CObject::GetAcceleration()
        uint32_t getGravity; // + 0x70: CObject::GetGravity()
        uint32_t getMoment; // + 0x74: CObject::GetMoment()
        uint32_t getRotation; // + 0x78: CObject::GetRotation()
        uint32_t getRotVelocity; // + 0x7C: CObject::GetRotVelocity()
        uint32_t getRotAcceleration; // + 0x80: CObject::GetRotAcceleration()
        uint32_t setScaleXyz; // + 0x84: CObject::SetScale(float, float, float)
        uint32_t setScalePtr; // + 0x88: CObject::SetScale(float *)
        uint32_t getScale; // + 0x8C: CObject::GetScale(float *)
        uint32_t frameObjectOnOff; // + 0x90: CObjectFrame::FrameObjectOnOff(char *, int) in CObjectFrame; CMapObject::FrameObjectOnOff(char *, int) in CMapObject; CMapParts::FrameObjectOnOff(char *, int) in CMapParts
        uint32_t draw; // + 0x94: CObjectFrame::Draw() in CObjectFrame; CMapObject::Draw() in CMapObject/CMapParts
        uint32_t drawLOD; // + 0x98: CObjectFrame::DrawLOD(float *, int, int, int *) in CObjectFrame; CMapObject::DrawLOD(float *, int, int, int *) in CMapObject; CMapParts::DrawLOD(float *, int, int, int *) in CMapParts
    };
    static_assert(sizeof(CObjectFrameVtbl) == 0x9C);
    static_assert(offsetof(CObjectFrameVtbl, step) == 0x8);
    static_assert(offsetof(CObjectFrameVtbl, setMass) == 0xC);
    static_assert(offsetof(CObjectFrameVtbl, setPositionVec) == 0x10);
    static_assert(offsetof(CObjectFrameVtbl, setPositionPtr) == 0x14);
    static_assert(offsetof(CObjectFrameVtbl, setPositionXyz) == 0x18);
    static_assert(offsetof(CObjectFrameVtbl, setVelocity) == 0x1C);
    static_assert(offsetof(CObjectFrameVtbl, setAcceleration) == 0x20);
    static_assert(offsetof(CObjectFrameVtbl, setGravity) == 0x24);
    static_assert(offsetof(CObjectFrameVtbl, setMoment) == 0x28);
    static_assert(offsetof(CObjectFrameVtbl, setRotationVec) == 0x2C);
    static_assert(offsetof(CObjectFrameVtbl, setRotationXyz) == 0x30);
    static_assert(offsetof(CObjectFrameVtbl, setRotationPtr) == 0x34);
    static_assert(offsetof(CObjectFrameVtbl, setRotVelocity) == 0x38);
    static_assert(offsetof(CObjectFrameVtbl, setRotAcceleration) == 0x3C);
    static_assert(offsetof(CObjectFrameVtbl, getMass) == 0x40);
    static_assert(offsetof(CObjectFrameVtbl, getPosition) == 0x44);
    static_assert(offsetof(CObjectFrameVtbl, getVelocityVec) == 0x48);
    static_assert(offsetof(CObjectFrameVtbl, getAccelerationVec) == 0x4C);
    static_assert(offsetof(CObjectFrameVtbl, getGravityVec) == 0x50);
    static_assert(offsetof(CObjectFrameVtbl, getMomentVec) == 0x54);
    static_assert(offsetof(CObjectFrameVtbl, getRotationPtr) == 0x58);
    static_assert(offsetof(CObjectFrameVtbl, getRotationVec) == 0x5C);
    static_assert(offsetof(CObjectFrameVtbl, getRotVelocityVec) == 0x60);
    static_assert(offsetof(CObjectFrameVtbl, getRotAccelerationVec) == 0x64);
    static_assert(offsetof(CObjectFrameVtbl, getVelocity) == 0x68);
    static_assert(offsetof(CObjectFrameVtbl, getAcceleration) == 0x6C);
    static_assert(offsetof(CObjectFrameVtbl, getGravity) == 0x70);
    static_assert(offsetof(CObjectFrameVtbl, getMoment) == 0x74);
    static_assert(offsetof(CObjectFrameVtbl, getRotation) == 0x78);
    static_assert(offsetof(CObjectFrameVtbl, getRotVelocity) == 0x7C);
    static_assert(offsetof(CObjectFrameVtbl, getRotAcceleration) == 0x80);
    static_assert(offsetof(CObjectFrameVtbl, setScaleXyz) == 0x84);
    static_assert(offsetof(CObjectFrameVtbl, setScalePtr) == 0x88);
    static_assert(offsetof(CObjectFrameVtbl, getScale) == 0x8C);
    static_assert(offsetof(CObjectFrameVtbl, frameObjectOnOff) == 0x90);
    static_assert(offsetof(CObjectFrameVtbl, draw) == 0x94);
    static_assert(offsetof(CObjectFrameVtbl, drawLOD) == 0x98);
    // </view CObjectFrameVtbl>

    // <view CCharacterVtbl>
    // The virtual table of CCharacter, CNPCharacter, CMainChara (gcc 2: two zero words, then the virtual routines' addresses;
    // dc.elf at 0x2a12b0, 0x2a13c0, 0x2a11e0): each slot named by the virtual routine it calls (the
    // routine each class has there, where they differ).
    struct CCharacterVtbl
    {
        uint32_t header[2]; // + 0x00: zero (the gcc 2 vtable's offset and type words)
        uint32_t step; // + 0x08: CCharacter::Step() in CCharacter/CMainChara; CNPCharacter::Step() in CNPCharacter
        uint32_t setMass; // + 0x0C: CObject::SetMass(float)
        uint32_t setPositionVec; // + 0x10: CCharacter::SetPosition(CVector3<f>)
        uint32_t setPositionPtr; // + 0x14: CCharacter::SetPosition(float *)
        uint32_t setPositionXyz; // + 0x18: CCharacter::SetPosition(float, float, float)
        uint32_t setVelocity; // + 0x1C: CObject::SetVelocity(CVector3<f>)
        uint32_t setAcceleration; // + 0x20: CObject::SetAcceleration(CVector3<f>)
        uint32_t setGravity; // + 0x24: CObject::SetGravity(CVector3<f>)
        uint32_t setMoment; // + 0x28: CObject::SetMoment(CVector3<f>)
        uint32_t setRotationVec; // + 0x2C: CCharacter::SetRotation(CVector3<f>)
        uint32_t setRotationXyz; // + 0x30: CCharacter::SetRotation(float, float, float)
        uint32_t setRotationPtr; // + 0x34: CCharacter::SetRotation(float *)
        uint32_t setRotVelocity; // + 0x38: CObject::SetRotVelocity(CVector3<f>)
        uint32_t setRotAcceleration; // + 0x3C: CObject::SetRotAcceleration(CVector3<f>)
        uint32_t getMass; // + 0x40: CObject::GetMass()
        uint32_t getPositionVec; // + 0x44: CObject::GetPosition(CVector3<f> *)
        uint32_t getVelocityVec; // + 0x48: CObject::GetVelocity(CVector3<f> *)
        uint32_t getAccelerationVec; // + 0x4C: CObject::GetAcceleration(CVector3<f> *)
        uint32_t getGravityVec; // + 0x50: CObject::GetGravity(CVector3<f> *)
        uint32_t getMomentVec; // + 0x54: CObject::GetMoment(CVector3<f> *)
        uint32_t getRotationPtr; // + 0x58: CObject::GetRotation(float *)
        uint32_t getRotationVec; // + 0x5C: CObject::GetRotation(CVector3<f> *)
        uint32_t getRotVelocityVec; // + 0x60: CObject::GetRotVelocity(CVector3<f> *)
        uint32_t getRotAccelerationVec; // + 0x64: CObject::GetRotAcceleration(CVector3<f> *)
        uint32_t getVelocity; // + 0x68: CObject::GetVelocity()
        uint32_t getAcceleration; // + 0x6C: CObject::GetAcceleration()
        uint32_t getGravity; // + 0x70: CObject::GetGravity()
        uint32_t getMoment; // + 0x74: CObject::GetMoment()
        uint32_t getRotation; // + 0x78: CObject::GetRotation()
        uint32_t getRotVelocity; // + 0x7C: CObject::GetRotVelocity()
        uint32_t getRotAcceleration; // + 0x80: CObject::GetRotAcceleration()
        uint32_t setScaleXyz; // + 0x84: CCharacter::SetScale(float, float, float)
        uint32_t setScalePtr; // + 0x88: CCharacter::SetScale(float *)
        uint32_t getScale; // + 0x8C: CObject::GetScale(float *)
        uint32_t shadowStep; // + 0x90: CCharacter::ShadowStep() in CCharacter/CMainChara; CNPCharacter::ShadowStep() in CNPCharacter
        uint32_t clothStep; // + 0x94: CCharacter::ClothStep(int)
        uint32_t clothFloor; // + 0x98: CCharacter::ClothFloor(int)
        uint32_t stopCloth; // + 0x9C: CCharacter::StopCloth(int)
        uint32_t getPositionPtr; // + 0xA0: CCharacter::GetPosition(float *)
        uint32_t getWorldPosition; // + 0xA4: CCharacter::GetWorldPosition(float *)
        uint32_t pickUpPoly; // + 0xA8: CCharacter::PickUpPoly(float *, CCPoly *) in CCharacter/CMainChara; CNPCharacter::PickUpPoly(float *, CCPoly *) in CNPCharacter
        uint32_t draw; // + 0xAC: CCharacter::Draw() in CCharacter; CNPCharacter::Draw() in CNPCharacter; CMainChara::Draw() in CMainChara
        uint32_t drawShadow; // + 0xB0: CCharacter::DrawShadow() in CCharacter/CMainChara; CNPCharacter::DrawShadow() in CNPCharacter
        uint32_t loadPackData; // + 0xB4: CCharacter::LoadPackData(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *)
        uint32_t loadPackDataAlloc3; // + 0xB8: CCharacter::LoadPackData(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *, CDataAlloc2<1> *)
        uint32_t loadPackData2; // + 0xBC: CCharacter::LoadPackData2(unsigned int *, char *, CDataAlloc2<1> *, int, CDataAlloc2<1> *, int)
        uint32_t loadPackData3; // + 0xC0: CCharacter::LoadPackData3(unsigned int *, char *, CDataAlloc2<1> *, int, CDataAlloc2<1> *, int, int)
        uint32_t initialize; // + 0xC4: CCharacter::Initialize() in CCharacter; CNPCharacter::Initialize() in CNPCharacter; CMainChara::Initialize() in CMainChara
    };
    static_assert(sizeof(CCharacterVtbl) == 0xC8);
    static_assert(offsetof(CCharacterVtbl, step) == 0x8);
    static_assert(offsetof(CCharacterVtbl, setMass) == 0xC);
    static_assert(offsetof(CCharacterVtbl, setPositionVec) == 0x10);
    static_assert(offsetof(CCharacterVtbl, setPositionPtr) == 0x14);
    static_assert(offsetof(CCharacterVtbl, setPositionXyz) == 0x18);
    static_assert(offsetof(CCharacterVtbl, setVelocity) == 0x1C);
    static_assert(offsetof(CCharacterVtbl, setAcceleration) == 0x20);
    static_assert(offsetof(CCharacterVtbl, setGravity) == 0x24);
    static_assert(offsetof(CCharacterVtbl, setMoment) == 0x28);
    static_assert(offsetof(CCharacterVtbl, setRotationVec) == 0x2C);
    static_assert(offsetof(CCharacterVtbl, setRotationXyz) == 0x30);
    static_assert(offsetof(CCharacterVtbl, setRotationPtr) == 0x34);
    static_assert(offsetof(CCharacterVtbl, setRotVelocity) == 0x38);
    static_assert(offsetof(CCharacterVtbl, setRotAcceleration) == 0x3C);
    static_assert(offsetof(CCharacterVtbl, getMass) == 0x40);
    static_assert(offsetof(CCharacterVtbl, getPositionVec) == 0x44);
    static_assert(offsetof(CCharacterVtbl, getVelocityVec) == 0x48);
    static_assert(offsetof(CCharacterVtbl, getAccelerationVec) == 0x4C);
    static_assert(offsetof(CCharacterVtbl, getGravityVec) == 0x50);
    static_assert(offsetof(CCharacterVtbl, getMomentVec) == 0x54);
    static_assert(offsetof(CCharacterVtbl, getRotationPtr) == 0x58);
    static_assert(offsetof(CCharacterVtbl, getRotationVec) == 0x5C);
    static_assert(offsetof(CCharacterVtbl, getRotVelocityVec) == 0x60);
    static_assert(offsetof(CCharacterVtbl, getRotAccelerationVec) == 0x64);
    static_assert(offsetof(CCharacterVtbl, getVelocity) == 0x68);
    static_assert(offsetof(CCharacterVtbl, getAcceleration) == 0x6C);
    static_assert(offsetof(CCharacterVtbl, getGravity) == 0x70);
    static_assert(offsetof(CCharacterVtbl, getMoment) == 0x74);
    static_assert(offsetof(CCharacterVtbl, getRotation) == 0x78);
    static_assert(offsetof(CCharacterVtbl, getRotVelocity) == 0x7C);
    static_assert(offsetof(CCharacterVtbl, getRotAcceleration) == 0x80);
    static_assert(offsetof(CCharacterVtbl, setScaleXyz) == 0x84);
    static_assert(offsetof(CCharacterVtbl, setScalePtr) == 0x88);
    static_assert(offsetof(CCharacterVtbl, getScale) == 0x8C);
    static_assert(offsetof(CCharacterVtbl, shadowStep) == 0x90);
    static_assert(offsetof(CCharacterVtbl, clothStep) == 0x94);
    static_assert(offsetof(CCharacterVtbl, clothFloor) == 0x98);
    static_assert(offsetof(CCharacterVtbl, stopCloth) == 0x9C);
    static_assert(offsetof(CCharacterVtbl, getPositionPtr) == 0xA0);
    static_assert(offsetof(CCharacterVtbl, getWorldPosition) == 0xA4);
    static_assert(offsetof(CCharacterVtbl, pickUpPoly) == 0xA8);
    static_assert(offsetof(CCharacterVtbl, draw) == 0xAC);
    static_assert(offsetof(CCharacterVtbl, drawShadow) == 0xB0);
    static_assert(offsetof(CCharacterVtbl, loadPackData) == 0xB4);
    static_assert(offsetof(CCharacterVtbl, loadPackDataAlloc3) == 0xB8);
    static_assert(offsetof(CCharacterVtbl, loadPackData2) == 0xBC);
    static_assert(offsetof(CCharacterVtbl, loadPackData3) == 0xC0);
    static_assert(offsetof(CCharacterVtbl, initialize) == 0xC4);
    // </view CCharacterVtbl>

    // <view CCameraVtbl>
    // The virtual table of CCamera (gcc 2: two zero words, then the virtual routines' addresses;
    // dc.elf at 0x2a10b0): each slot named by the virtual routine it calls (the
    // routine each class has there, where they differ).
    struct CCameraVtbl
    {
        uint32_t header[2]; // + 0x00: zero (the gcc 2 vtable's offset and type words)
        uint32_t step; // + 0x08: CCamera::Step(int)
        uint32_t stay; // + 0x0C: CCamera::Stay()
        uint32_t destructor; // + 0x10: CCamera::~CCamera()
    };
    static_assert(sizeof(CCameraVtbl) == 0x14);
    static_assert(offsetof(CCameraVtbl, step) == 0x8);
    static_assert(offsetof(CCameraVtbl, stay) == 0xC);
    static_assert(offsetof(CCameraVtbl, destructor) == 0x10);
    // </view CCameraVtbl>

    // <view CFrameVtbl>
    // The virtual table of CFrame, CFrameVu1 (gcc 2: two zero words, then the virtual routines' addresses;
    // dc.elf at 0x2a1130, 0x2a1150): each slot named by the virtual routine it calls (the
    // routine each class has there, where they differ).
    struct CFrameVtbl
    {
        uint32_t header[2]; // + 0x00: zero (the gcc 2 vtable's offset and type words)
        uint32_t drawVu1; // + 0x08: CFrame::DrawVu1(unsigned int *, RenderInfo *) in CFrame; CFrameVu1::DrawVu1(unsigned int *, RenderInfo *) in CFrameVu1
        uint32_t drawVu1Packet; // + 0x0C: CFrame::DrawVu1(sceVif1Packet *, RenderInfo *) in CFrame; CFrameVu1::DrawVu1(sceVif1Packet *, RenderInfo *) in CFrameVu1
        uint32_t initialize; // + 0x10: CFrame::Initialize() in CFrame; CFrameVu1::Initialize() in CFrameVu1
    };
    static_assert(sizeof(CFrameVtbl) == 0x14);
    static_assert(offsetof(CFrameVtbl, drawVu1) == 0x8);
    static_assert(offsetof(CFrameVtbl, drawVu1Packet) == 0xC);
    static_assert(offsetof(CFrameVtbl, initialize) == 0x10);
    // </view CFrameVtbl>

    // <view CVisualVtbl>
    // The virtual table of CVisual (gcc 2: two zero words, then the virtual routines' addresses;
    // dc.elf at 0x2a1168): each slot named by the virtual routine it calls (the
    // routine each class has there, where they differ).
    struct CVisualVtbl
    {
        uint32_t header[2]; // + 0x00: zero (the gcc 2 vtable's offset and type words)
        uint32_t initialize; // + 0x08: CVisual::Initialize()
    };
    static_assert(sizeof(CVisualVtbl) == 0xC);
    static_assert(offsetof(CVisualVtbl, initialize) == 0x8);
    // </view CVisualVtbl>

    // <view CVisualVu1Vtbl>
    // The virtual table of CVisualVu1 (gcc 2: two zero words, then the virtual routines' addresses;
    // dc.elf at 0x2a11c0): each slot named by the virtual routine it calls (the
    // routine each class has there, where they differ).
    struct CVisualVu1Vtbl
    {
        uint32_t header[2]; // + 0x00: zero (the gcc 2 vtable's offset and type words)
        uint32_t initialize; // + 0x08: CVisualVu1::Initialize()
        uint32_t setMDTDataAddress; // + 0x0C: CVisualVu1::SetMDTDataAddress(unsigned int *)
        uint32_t getMDTDataAddress; // + 0x10: CVisualVu1::GetMDTDataAddress()
        uint32_t remakeData; // + 0x14: CVisualVu1::RemakeData(unsigned int *)
        uint32_t drawVu1; // + 0x18: CVisualVu1::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int)
        uint32_t drawVu1Packet; // + 0x1C: CVisualVu1::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int)
    };
    static_assert(sizeof(CVisualVu1Vtbl) == 0x20);
    static_assert(offsetof(CVisualVu1Vtbl, initialize) == 0x8);
    static_assert(offsetof(CVisualVu1Vtbl, setMDTDataAddress) == 0xC);
    static_assert(offsetof(CVisualVu1Vtbl, getMDTDataAddress) == 0x10);
    static_assert(offsetof(CVisualVu1Vtbl, remakeData) == 0x14);
    static_assert(offsetof(CVisualVu1Vtbl, drawVu1) == 0x18);
    static_assert(offsetof(CVisualVu1Vtbl, drawVu1Packet) == 0x1C);
    // </view CVisualVu1Vtbl>

    // <view CClothVtbl>
    // The virtual table of CCloth (gcc 2: two zero words, then the virtual routines' addresses;
    // dc.elf at 0x2a1390): each slot named by the virtual routine it calls (the
    // routine each class has there, where they differ).
    struct CClothVtbl
    {
        uint32_t header[2]; // + 0x00: zero (the gcc 2 vtable's offset and type words)
        uint32_t initialize; // + 0x08: CVisualVu1::Initialize()
        uint32_t setMDTDataAddress; // + 0x0C: CVisualVu1::SetMDTDataAddress(unsigned int *)
        uint32_t getMDTDataAddress; // + 0x10: CVisualVu1::GetMDTDataAddress()
        uint32_t remakeData; // + 0x14: CVisualVu1::RemakeData(unsigned int *)
        uint32_t drawVu1; // + 0x18: CCloth::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int)
        uint32_t drawVu1Packet; // + 0x1C: CCloth::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int)
        uint32_t initializeAlloc; // + 0x20: CCloth::Initialize(CDataAlloc2<1> *)
        uint32_t initializeMdt; // + 0x24: CCloth::Initialize(MDT_HEADER *, CDataAlloc2<1> *)
    };
    static_assert(sizeof(CClothVtbl) == 0x28);
    static_assert(offsetof(CClothVtbl, initialize) == 0x8);
    static_assert(offsetof(CClothVtbl, setMDTDataAddress) == 0xC);
    static_assert(offsetof(CClothVtbl, getMDTDataAddress) == 0x10);
    static_assert(offsetof(CClothVtbl, remakeData) == 0x14);
    static_assert(offsetof(CClothVtbl, drawVu1) == 0x18);
    static_assert(offsetof(CClothVtbl, drawVu1Packet) == 0x1C);
    static_assert(offsetof(CClothVtbl, initializeAlloc) == 0x20);
    static_assert(offsetof(CClothVtbl, initializeMdt) == 0x24);
    // </view CClothVtbl>

    // <view TexScroll2Frame>
    // The second setTexScroll()'s stack frame (the title's water texture, scrolled sideways): the two source rectangles MoveImageTest copies (the columns right of the scroll position to the left, then the columns left of it after them).
    struct TexScroll2Frame
    {
        uint8_t gap000[0x70];
        IntRect right; // + 0x70: the columns from the scroll position on (x the position, y 0, 128 less the position wide, 128 high)
        IntRect left; // + 0x80: the columns left of the scroll position (x 0, y 0, the position wide, 128 high)
        uint8_t gap090[0x10];
    };
    static_assert(sizeof(TexScroll2Frame) == 0xA0);
    static_assert(offsetof(TexScroll2Frame, right) == 0x70);
    static_assert(offsetof(TexScroll2Frame, left) == 0x80);
    // </view TexScroll2Frame>
    // <view DrawMainUnitFrame>
    // Draw_MainUnit()'s stack frame (the dungeon's player unit drawn under its lights): the point lights' direction and colour matrices (MGGetPLight) and their kept copies, put back after; the camera's place, the light's direction to the unit (scaled by the strength), the unit's world place and matrix; the ambient light set for it (flashed by the error colour, the damage colour, the ambient animation) and the one kept.
    struct DrawMainUnitFrame
    {
        uint8_t gap000[0x40];
        FMatrix lights; // + 0x40: the point lights' directions (MGGetPLight's first; the unit's light in column 3)
        FMatrix lightColours; // + 0x80: their colours (MGGetPLight's second; row 3 the unit light's)
        FMatrix keptLights; // + 0xC0: the directions found, put back after
        FMatrix keptColours; // + 0x100: the colours found, put back after
        uint8_t gap140[0x10];
        FVector cameraPos; // + 0x150: the camera's place
        FVector toUnit; // + 0x160: the unit's place less the camera's (y lowered 12), normalized, times the strength
        FVector unitPos; // + 0x170: the unit's world place
        FMatrix unitMatrix; // + 0x180: the unit's world matrix
        FVector ambient; // + 0x1C0: the ambient light set for the unit
        FVector keptAmbient; // + 0x1D0: the ambient light found, put back after
    };
    static_assert(sizeof(DrawMainUnitFrame) == 0x1E0);
    static_assert(offsetof(DrawMainUnitFrame, lights) == 0x40);
    static_assert(offsetof(DrawMainUnitFrame, lightColours) == 0x80);
    static_assert(offsetof(DrawMainUnitFrame, keptLights) == 0xC0);
    static_assert(offsetof(DrawMainUnitFrame, keptColours) == 0x100);
    static_assert(offsetof(DrawMainUnitFrame, cameraPos) == 0x150);
    static_assert(offsetof(DrawMainUnitFrame, toUnit) == 0x160);
    static_assert(offsetof(DrawMainUnitFrame, unitPos) == 0x170);
    static_assert(offsetof(DrawMainUnitFrame, unitMatrix) == 0x180);
    static_assert(offsetof(DrawMainUnitFrame, ambient) == 0x1C0);
    static_assert(offsetof(DrawMainUnitFrame, keptAmbient) == 0x1D0);
    // </view DrawMainUnitFrame>
    // <view ShadowEdge>
    // An edge of the shadow model's triangles (ArrangeShadowMDT's table on its stack, three a triangle): its two vertices, whether the opposite edge of a neighbour with the same facing was found, and the address of the word in the triangle's entry that ArrangeShadowMDT sets to 1 for a shared edge (cleared first).
    struct ShadowEdge
    {
        uint16_t from; // + 0x00: the edge's first vertex (the entry's vertex number)
        uint16_t to; // + 0x02: its second vertex
        uint16_t matched; // + 0x04: 1 once the edge is found shared (a later edge running to -> from with a normal within gp - 0x7F6C)
        uint8_t gap006[0x2];
        uint32_t flagAddr; // + 0x08: the address of the triangle entry's word for this edge (+ 0x8, + 0x14 or + 0x20), set to 1 when shared
    };
    static_assert(sizeof(ShadowEdge) == 0xC);
    static_assert(offsetof(ShadowEdge, from) == 0x0);
    static_assert(offsetof(ShadowEdge, to) == 0x2);
    static_assert(offsetof(ShadowEdge, matched) == 0x4);
    static_assert(offsetof(ShadowEdge, flagAddr) == 0x8);
    // </view ShadowEdge>
    // <view ArrangeShadowMdtFrame>
    // ArrangeShadowMDT(unsigned int *)'s stack frame: the shadow model's edges (three a triangle, at most 1,020) and each triangle's normal (kept three times, once an edge), the two edges' vectors and their cross product.
    struct ArrangeShadowMdtFrame
    {
        uint8_t gap000[0x90];
        ShadowEdge edges[1024]; // + 0x90: the edges (three a triangle)
        FVector normals[1024]; // + 0x3090: each edge's triangle's normal (sceVu0Normalize of the cross product; copied to its next two)
        FVector edgeA; // + 0x7090: the triangle's second vertex less its first (sceVu0SubVector)
        FVector edgeB; // + 0x70A0: its third vertex less its first
        FVector cross; // + 0x70B0: edgeA x edgeB (sceVu0OuterProduct)
    };
    static_assert(sizeof(ArrangeShadowMdtFrame) == 0x70C0);
    static_assert(offsetof(ArrangeShadowMdtFrame, edges) == 0x90);
    static_assert(offsetof(ArrangeShadowMdtFrame, normals) == 0x3090);
    static_assert(offsetof(ArrangeShadowMdtFrame, edgeA) == 0x7090);
    static_assert(offsetof(ArrangeShadowMdtFrame, edgeB) == 0x70A0);
    static_assert(offsetof(ArrangeShadowMdtFrame, cross) == 0x70B0);
    // </view ArrangeShadowMdtFrame>
    // <view McSyncCommand>
    // sceMcSync's command out argument (int *cmd: the memory card request that finished; the libmc functions return
    // 0 once a request is queued, sceMcSync waits for it).
    struct McSyncCommand
    {
        uint32_t command; // + 0x00: the request that finished (sceMcFunc: 1 GetInfo, 2 Open, 3 Close, 5 Read, 6 Write, ...; the callers keep the libmc call's own return in it before the wait)
    };
    static_assert(sizeof(McSyncCommand) == 0x4);
    static_assert(offsetof(McSyncCommand, command) == 0x0);
    // </view McSyncCommand>

    // <view McSyncResult>
    // sceMcSync's result out argument (int *result: the finished request's result: a file descriptor for Open, the
    // bytes for Read and Write, negative on an error).
    struct McSyncResult
    {
        uint32_t result; // + 0x00: the request's result
    };
    static_assert(sizeof(McSyncResult) == 0x4);
    static_assert(offsetof(McSyncResult, result) == 0x0);
    // </view McSyncResult>

    // <view StackArgs>
    // A call's arguments past the eight argument registers, at the bottom of the caller's stack frame (the gcc EE ABI:
    // the 9th on, a doubleword each, from sp; the callee finds them above its own frame).
    struct StackArgs
    {
        uint64_t arg9; // + 0x00: the call's 9th argument
        uint64_t arg10; // + 0x08: the call's 10th argument
        uint64_t arg11; // + 0x10: the call's 11th argument
        uint64_t arg12; // + 0x18: the call's 12th argument
        uint64_t arg13; // + 0x20: the call's 13th argument
        uint64_t arg14; // + 0x28: the call's 14th argument
        uint64_t arg15; // + 0x30: the call's 15th argument
        uint64_t arg16; // + 0x38: the call's 16th argument
    };
    static_assert(sizeof(StackArgs) == 0x40);
    static_assert(offsetof(StackArgs, arg9) == 0x0);
    static_assert(offsetof(StackArgs, arg10) == 0x8);
    static_assert(offsetof(StackArgs, arg11) == 0x10);
    static_assert(offsetof(StackArgs, arg12) == 0x18);
    static_assert(offsetof(StackArgs, arg13) == 0x20);
    static_assert(offsetof(StackArgs, arg14) == 0x28);
    static_assert(offsetof(StackArgs, arg15) == 0x30);
    static_assert(offsetof(StackArgs, arg16) == 0x38);
    // </view StackArgs>

    // <view FloatSaves>
    // The callee-saved float registers in a routine's stack frame (the gcc EE ABI's f20..f31: a routine that uses them
    // stores them in its prologue, f20 lowest, and loads them back before each return; the integer ones are Call::Save's).
    struct FloatSaves
    {
        uint32_t f20; // + 0x00: the caller's f20 (float bits)
        uint32_t f21; // + 0x04: the caller's f21 (float bits)
        uint32_t f22; // + 0x08: the caller's f22 (float bits)
        uint32_t f23; // + 0x0C: the caller's f23 (float bits)
        uint32_t f24; // + 0x10: the caller's f24 (float bits)
        uint32_t f25; // + 0x14: the caller's f25 (float bits)
        uint32_t f26; // + 0x18: the caller's f26 (float bits)
        uint32_t f27; // + 0x1C: the caller's f27 (float bits)
        uint32_t f28; // + 0x20: the caller's f28 (float bits)
        uint32_t f29; // + 0x24: the caller's f29 (float bits)
        uint32_t f30; // + 0x28: the caller's f30 (float bits)
        uint32_t f31; // + 0x2C: the caller's f31 (float bits)
    };
    static_assert(sizeof(FloatSaves) == 0x30);
    static_assert(offsetof(FloatSaves, f20) == 0x0);
    static_assert(offsetof(FloatSaves, f21) == 0x4);
    static_assert(offsetof(FloatSaves, f22) == 0x8);
    static_assert(offsetof(FloatSaves, f23) == 0xC);
    static_assert(offsetof(FloatSaves, f24) == 0x10);
    static_assert(offsetof(FloatSaves, f25) == 0x14);
    static_assert(offsetof(FloatSaves, f26) == 0x18);
    static_assert(offsetof(FloatSaves, f27) == 0x1C);
    static_assert(offsetof(FloatSaves, f28) == 0x20);
    static_assert(offsetof(FloatSaves, f29) == 0x24);
    static_assert(offsetof(FloatSaves, f30) == 0x28);
    static_assert(offsetof(FloatSaves, f31) == 0x2C);
    // </view FloatSaves>

    // <view GifPacket>
    // A GIF packet being built (the sce libpkt sceGifPacket, 0x10 bytes: sceGifPkInit sets its current and base,
    // sceGifPkOpenGifTag / sceGifPkCloseGifTag its open GIF tag; sceGifPkTerminate ends it, sceDmaSend sends it from
    // its base).
    struct GifPacket
    {
        uint32_t current; // + 0x00: the next word to write
        uint32_t base; // + 0x04: the packet's first quadword (what sceDmaSend is given)
        uint32_t dmaTag; // + 0x08: the open DMA tag (cleared by sceGifPkInit and sceGifPkReset)
        uint32_t gifTag; // + 0x0C: the open GIF tag (sceGifPkOpenGifTag; sceGifPkCloseGifTag writes its NLOOP and clears it)
    };
    static_assert(sizeof(GifPacket) == 0x10);
    static_assert(offsetof(GifPacket, current) == 0x0);
    static_assert(offsetof(GifPacket, base) == 0x4);
    static_assert(offsetof(GifPacket, dmaTag) == 0x8);
    static_assert(offsetof(GifPacket, gifTag) == 0xC);
    // </view GifPacket>

    // <view Vif1Packet>
    // A VIF1 DMA packet being built (the sce libvif packet: sceVif1PkTerminate, sceVif1PkReserve and the drawing routines append to it).
    struct Vif1Packet
    {
        uint32_t current; // + 0x00: the next quadword to write (the drawing routines read it after sceVif1PkTerminate and write their data from there)
    };
    static_assert(sizeof(Vif1Packet) == 0x4);
    static_assert(offsetof(Vif1Packet, current) == 0x0);
    // </view Vif1Packet>

    // <view VillagerInfo>
    // A town villager's entry (VILLAGER_INFO, 0x90 bytes: the 16 people of the map file at EditMapInfo + 0x18400, filled by CommandPEOPLE / CommandPEOPLE2 and LoadEditMapData; the town's 10 copied from them by EdSelectVillager; GetRandomVillager indexes them so); EdCheckVillager(In) check the building it belongs to.
    struct VillagerInfo
    {
        uint8_t name[0x40]; // + 0x00: the villager's name (a string: the map file's first argument, strcpy'd by CommandPEOPLE / CommandPEOPLE2 and LoadEditMapData; EdInitVilager strcpy's it into the CNPCharacter's name and sprintf's it into the model's path; EdSelectVillager clears its first byte for an empty slot; GetRandomVillager and GetRandomMoveVillager skip an empty one)
        uint32_t placed; // + 0x40: 1 once EdInitVilagerPosition has placed the villager (GetPeoplePos found its spot, or GetRandomVillager / GetRandomMoveVillager picked it); cleared by EdInitVilager: EdMoveVillager and EdInitVillagerOnOff take only placed villagers, GetRandomVillager and GetRandomMoveVillager only the others
        uint32_t number; // + 0x44: the villager's number (its index in the map file's people: CommandPEOPLE / CommandPEOPLE2, LoadEditMapData); copied to CNPCharacter.talkInfo (EdInitVilagerPosition, _LOAD_IN_VILLAGER; _LOAD_OUT_VILLAGER sets -1), the spot CEditGround::GetPeoplePos looks for, and EdSearchNearNPC / EdTalkMode index the table by it
        uint32_t partsNo; // + 0x48: the edit part (building) the villager belongs to: given to CEditPartsInfo::GetPartsInfo and CEditGround::GetPartsObject (negative: none, the villager always counts)
        uint32_t partsEntry; // + 0x4C: an index into that part's 0x20-byte entries, whose + 0x2C must be non-zero for the villager to count (negative: never)
        uint32_t word50; // + 0x50: CommandPEOPLE's third int (CommandPEOPLE2's first); no reader found
        uint32_t walks; // + 0x54: set: the villager walks (EdMoveVillager steps it with EdSetVillagerNextPos; else it stands at pos / rot); CommandPEOPLE's fourth int, EdSelectVillager sets it from the appear table, EdInitVilagerPosition sets 1 for GetRandomMoveVillager's pick (which takes only walkers) and 0 for GetRandomVillager's
        uint32_t walkSpeed; // + 0x58: the walk's step (float bits; CommandPEOPLE's float): EdSetVillagerNextPos hands it to CNPCharacter::SetSeq, whose sequence PlaySeq moves that far each frame
        uint32_t waitCompEvent; // + 0x5C: set by LoadEditMapData (a half of its entrance table): while set, EdInitVillagerOnOff and EdInitVilagerPosition keep the villager out of the town (homeReady 0) when its part is complete but the part's completion event is not done
        uint32_t talkEvent; // + 0x60: the event run on talking to the villager (CommandTALK_EVENT's first int; CommandPEOPLE2 sets -1): MoveChara runs it after EdTalkModeInit when it is above 0 and + 0x64 is set
        uint32_t talkEventOn; // + 0x64: CommandTALK_EVENT's second int (CommandPEOPLE2 clears it): MoveChara runs talkEvent only while it is set
        uint32_t talkRot; // + 0x68: CommandTALK_ROT's int: in an interior EdTalkMode turns the villager to the player only while it is 0
        uint32_t talkDir; // + 0x6C: CommandTALK_DIR's int: while it is 0 (and the NPC's talkVariants too), EdSearchNearNPC skips a villager the AngleCmp facing test fails on
        FVector pos; // + 0x70: the villager's place (CommandPEOPLE's three floats, w 1.0; EdInitVilagerPosition sets it from GetPeoplePos or GetRandomPlanePos): EdMoveVillager sets the character there while it does not walk, EdMoveVillagerSubMap each frame
        FVector rot; // + 0x80: the villager's rotation (y: CommandPEOPLE's last float, or GetPeoplePos' angle in EdInitVilagerPosition; x, z 0): EdMoveVillager gives it to CCharacter::SetRotation while it does not walk, EdMoveVillagerSubMap each frame
    };
    static_assert(sizeof(VillagerInfo) == 0x90);
    static_assert(offsetof(VillagerInfo, name) == 0x0);
    static_assert(offsetof(VillagerInfo, placed) == 0x40);
    static_assert(offsetof(VillagerInfo, number) == 0x44);
    static_assert(offsetof(VillagerInfo, partsNo) == 0x48);
    static_assert(offsetof(VillagerInfo, partsEntry) == 0x4C);
    static_assert(offsetof(VillagerInfo, word50) == 0x50);
    static_assert(offsetof(VillagerInfo, walks) == 0x54);
    static_assert(offsetof(VillagerInfo, walkSpeed) == 0x58);
    static_assert(offsetof(VillagerInfo, waitCompEvent) == 0x5C);
    static_assert(offsetof(VillagerInfo, talkEvent) == 0x60);
    static_assert(offsetof(VillagerInfo, talkEventOn) == 0x64);
    static_assert(offsetof(VillagerInfo, talkRot) == 0x68);
    static_assert(offsetof(VillagerInfo, talkDir) == 0x6C);
    static_assert(offsetof(VillagerInfo, pos) == 0x70);
    static_assert(offsetof(VillagerInfo, rot) == 0x80);
    // </view VillagerInfo>

    // <view WeaponBuildUpList>
    // The weapons a weapon can build up into: 4-byte entries (a weapon number, a buildable flag), ended by weapon number -1 (EnableBuildUpModel, EnableBuildUpModelSpecial).
    struct WeaponBuildUpList
    {
        uint16_t weaponNo; // + 0x00: the first entry's weapon number (-1: the list is empty); EnableBuildUpModelSpecial sets the special weapon's number + 1
        uint16_t buildable; // + 0x02: the first entry's flag: 1 when the weapon meets that build-up's conditions, else 0
        uint16_t nextWeaponNo; // + 0x04: the second entry's weapon number (-1 ends the list: EnableBuildUpModelSpecial's single entry)
        uint16_t nextBuildable; // + 0x06: the second entry's flag (0 after EnableBuildUpModelSpecial)
    };
    static_assert(sizeof(WeaponBuildUpList) == 0x8);
    static_assert(offsetof(WeaponBuildUpList, weaponNo) == 0x0);
    static_assert(offsetof(WeaponBuildUpList, buildable) == 0x2);
    static_assert(offsetof(WeaponBuildUpList, nextWeaponNo) == 0x4);
    static_assert(offsetof(WeaponBuildUpList, nextBuildable) == 0x6);
    // </view WeaponBuildUpList>

    // <view MapPartName>
    // One of a map part's object names (64 bytes, a C string; MapPartsInfo's nine; empty: nothing loaded).
    struct MapPartName
    {
        uint8_t first; // + 0x00: the name's first character (0: empty)
        uint8_t rest[0x3F]; // + 0x01: the rest of it
    };
    static_assert(sizeof(MapPartName) == 0x40);
    static_assert(offsetof(MapPartName, first) == 0x0);
    // </view MapPartName>

    // <view MapPartsInfo>
    // A map part's info (MAP_PARTS_INFO, 0x2D8 bytes: the edit map script's GROUND / BUILD / WATER, BLD / GRD / ROAD /
    // RIVER / BRIDGE / LAKE / ON_RIVER_PARTS commands fill them in EditMapInfo; LoadGroundData, LoadObjectParts and LoadPTS read them).
    struct MapPartsInfo
    {
        MapPartName names[9]; // + 0x00: its nine object names (GenMdsName; LoadPTS passes them to LoadMapObject; empty: nothing loaded; names[7] a lake's or river's second file)
        uint32_t arg240; // + 0x240: the command's second int (copied to the CMapParts' + 0x114)
        uint32_t subKind; // + 0x244: its kind of part (0 a building, 1 road, 2 river, 3 bridge, 4 lake, 5 on a river; the CMapParts' partsKind)
        uint32_t kind; // + 0x248: its kind (1 ground, 2 building, 0x15 water; the CMapParts' category)
        uint32_t pos[3]; // + 0x24C: its position (float bits; set through the part's vtable + 0x14)
        uint32_t rot[3]; // + 0x258: its rotation (float bits, radians; vtable + 0x30)
        uint32_t float264; // + 0x264: the command's third value (float bits; copied to the CMapParts' + 0x11C)
        uint16_t objAnimes[8]; // + 0x268: its object animations (int16, 1-based indexes into EditMapInfo's objAnimes; OBJ_ANIME)
        uint8_t gap278[0x50];
        uint16_t eventPoints[8]; // + 0x2C8: its event points (int16; ENTRANCE / MAPJUMP fill them; EdInitEventPoint)
    };
    static_assert(sizeof(MapPartsInfo) == 0x2D8);
    static_assert(offsetof(MapPartsInfo, names) == 0x0);
    static_assert(offsetof(MapPartsInfo, arg240) == 0x240);
    static_assert(offsetof(MapPartsInfo, subKind) == 0x244);
    static_assert(offsetof(MapPartsInfo, kind) == 0x248);
    static_assert(offsetof(MapPartsInfo, pos) == 0x24C);
    static_assert(offsetof(MapPartsInfo, rot) == 0x258);
    static_assert(offsetof(MapPartsInfo, float264) == 0x264);
    static_assert(offsetof(MapPartsInfo, objAnimes) == 0x268);
    static_assert(offsetof(MapPartsInfo, eventPoints) == 0x2C8);
    // </view MapPartsInfo>

    // <view EditSkyInfo>
    // A sky's or sun's model in the edit map's info (0xF8 bytes: CommandSKY's five, CommandSUN's four; LoadGroundData).
    struct EditSkyInfo
    {
        uint8_t name; // + 0x00: its model file's path's first byte (a C string: the map's folder and the name; EdLoadFile, LoadMDSFile; empty: none)
        uint8_t gap001[0x97];
        uint16_t objAnimes[8]; // + 0x98: its object animations (int16, 1-based indexes into EditMapInfo's objAnimes; OBJ_ANIME)
        uint8_t gap0A8[0x50];
    };
    static_assert(sizeof(EditSkyInfo) == 0xF8);
    static_assert(offsetof(EditSkyInfo, name) == 0x0);
    static_assert(offsetof(EditSkyInfo, objAnimes) == 0x98);
    // </view EditSkyInfo>

    // <view EditAreaInfo>
    // An edit area's grid in the edit map's info (0x5C bytes: CommandEDITAREA; LoadGroundData reads four).
    struct EditAreaInfo
    {
        uint8_t gridName; // + 0x00: the grid model's path's first byte (a C string)
        uint8_t gap001[0x3F];
        uint32_t width; // + 0x40: its width in cells (CEditArea::SetSize)
        uint32_t depth; // + 0x44: its depth in cells (SetSize)
        uint32_t cellW; // + 0x48: float bits (SetSize)
        uint32_t cellD; // + 0x4C: float bits (SetSize)
        uint32_t x; // + 0x50: its x (float bits; SetOffset takes x - k w)
        uint32_t y; // + 0x54: its y (float bits)
        uint32_t z; // + 0x58: its z (float bits; SetOffset takes z - k d)
    };
    static_assert(sizeof(EditAreaInfo) == 0x5C);
    static_assert(offsetof(EditAreaInfo, gridName) == 0x0);
    static_assert(offsetof(EditAreaInfo, width) == 0x40);
    static_assert(offsetof(EditAreaInfo, depth) == 0x44);
    static_assert(offsetof(EditAreaInfo, cellW) == 0x48);
    static_assert(offsetof(EditAreaInfo, cellD) == 0x4C);
    static_assert(offsetof(EditAreaInfo, x) == 0x50);
    static_assert(offsetof(EditAreaInfo, y) == 0x54);
    static_assert(offsetof(EditAreaInfo, z) == 0x58);
    // </view EditAreaInfo>

    // <view MotionPartInfo>
    // A moving part in the edit map's info (0x64 bytes: CommandMOTION_PARTS; LoadGroundData loads them into edVillager's characters).
    struct MotionPartInfo
    {
        uint8_t name; // + 0x00: its model's path's first byte (a C string)
        uint8_t gap001[0x3F];
        uint32_t pos[3]; // + 0x40: its position (float bits)
        uint32_t rot[3]; // + 0x4C: its rotation (float bits)
        uint8_t gap058[0xC];
    };
    static_assert(sizeof(MotionPartInfo) == 0x64);
    static_assert(offsetof(MotionPartInfo, name) == 0x0);
    static_assert(offsetof(MotionPartInfo, pos) == 0x40);
    static_assert(offsetof(MotionPartInfo, rot) == 0x4C);
    // </view MotionPartInfo>

    // <view WaterSurfaceInfo>
    // A water surface in the edit map's info (0xC0 bytes: CommandWATER_SURFACE and WATER_SHAKE; LoadGroundData sets up four).
    struct WaterSurfaceInfo
    {
        uint8_t name; // + 0x00: its name's first byte (a C string)
        uint8_t gap001[0xF];
        uint32_t sizeX; // + 0x10: its size in cells across (CWater::SetSize; 0 or less: none)
        uint32_t sizeZ; // + 0x14: its size in cells deep (SetSize)
        uint32_t partsNo; // + 0x18: the parts number current when it was read
        uint8_t gap01C[0x4];
        FVector corner0; // + 0x20: its first corner (x0, y, z0; w 1.0)
        FVector corner1; // + 0x30: its second corner (x1, z1; w 1.0)
        FVector pos; // + 0x40: its position (CFrame::SetPosition; w 1.0)
        uint32_t color[3]; // + 0x50: its colour (ints whose low bytes are r, g, b: CWater::SetColor)
        uint8_t gap05C[0x4];
        uint32_t params[4]; // + 0x60: its parameters (float bits; CWater::SetParam)
        uint32_t groundWater[3]; // + 0x70: three ints copied to the ground's water at + 0x24
        uint8_t gap07C[0x4];
        uint32_t shakes[16]; // + 0x80: four shakes of 16 bytes (two values made floats, then the command's third and second arguments; free when + 8 and + 0xC are 0)
    };
    static_assert(sizeof(WaterSurfaceInfo) == 0xC0);
    static_assert(offsetof(WaterSurfaceInfo, name) == 0x0);
    static_assert(offsetof(WaterSurfaceInfo, sizeX) == 0x10);
    static_assert(offsetof(WaterSurfaceInfo, sizeZ) == 0x14);
    static_assert(offsetof(WaterSurfaceInfo, partsNo) == 0x18);
    static_assert(offsetof(WaterSurfaceInfo, corner0) == 0x20);
    static_assert(offsetof(WaterSurfaceInfo, corner1) == 0x30);
    static_assert(offsetof(WaterSurfaceInfo, pos) == 0x40);
    static_assert(offsetof(WaterSurfaceInfo, color) == 0x50);
    static_assert(offsetof(WaterSurfaceInfo, params) == 0x60);
    static_assert(offsetof(WaterSurfaceInfo, groundWater) == 0x70);
    static_assert(offsetof(WaterSurfaceInfo, shakes) == 0x80);
    // </view WaterSurfaceInfo>

    // <view EditFog>
    // A light number's fog in the edit map's info (0x14 bytes; EditInit copies the one in use to 0x1D33190).
    struct EditFog
    {
        uint32_t nearZ; // + 0x00: its near distance (float bits)
        uint32_t farZ; // + 0x04: its far distance (float bits)
        uint8_t rgb[3]; // + 0x08: its colour (r, g, b bytes)
        uint8_t gap00B[0x1];
        uint32_t value0C; // + 0x0C: float bits
        uint32_t value10; // + 0x10: float bits
    };
    static_assert(sizeof(EditFog) == 0x14);
    static_assert(offsetof(EditFog, nearZ) == 0x0);
    static_assert(offsetof(EditFog, farZ) == 0x4);
    static_assert(offsetof(EditFog, rgb) == 0x8);
    static_assert(offsetof(EditFog, value0C) == 0xC);
    static_assert(offsetof(EditFog, value10) == 0x10);
    // </view EditFog>

    // <view EditImage>
    // An image in the edit map's info (0x48 bytes: a path and two ints; editmain.cpp).
    struct EditImage
    {
        uint8_t name; // + 0x00: its path's first byte (a C string)
        uint8_t gap001[0x3F];
        uint32_t value40; // + 0x40: an int
        uint32_t value44; // + 0x44: an int
    };
    static_assert(sizeof(EditImage) == 0x48);
    static_assert(offsetof(EditImage, name) == 0x0);
    static_assert(offsetof(EditImage, value40) == 0x40);
    static_assert(offsetof(EditImage, value44) == 0x44);
    // </view EditImage>

    // <view EditObjectTimer>
    // An object timer in the edit map's info (EDIT_OBJECT_TIMER, 0x20 bytes: LoadPTS adds one; MainEditMode runs them).
    struct EditObjectTimer
    {
        uint8_t name; // + 0x00: its name's first byte (a C string)
        uint8_t gap001[0xF];
        uint32_t parts; // + 0x10: its part (CMapParts *)
        uint8_t gap014[0x4];
        uint32_t timeFrom; // + 0x18: the time it starts (ConvertTime's)
        uint32_t timeTo; // + 0x1C: the time it ends (ConvertTime's)
    };
    static_assert(sizeof(EditObjectTimer) == 0x20);
    static_assert(offsetof(EditObjectTimer, name) == 0x0);
    static_assert(offsetof(EditObjectTimer, parts) == 0x10);
    static_assert(offsetof(EditObjectTimer, timeFrom) == 0x18);
    static_assert(offsetof(EditObjectTimer, timeTo) == 0x1C);
    // </view EditObjectTimer>

    // <view EdEventPoint>
    // An event point in the edit map's info (ED_EVENT_POINT, 0x90 bytes: ENTRANCE / MAPJUMP and LoadPTS's kinds 1 and 9
    // add them; EdInitEventPoint, EdInitHashigo, the map jumps).
    struct EdEventPoint
    {
        uint32_t used; // + 0x00: 1 once GetNewEventPoint has set it up (CheckEventPoint wants it set)
        uint32_t target; // + 0x04: where it leads (the map jump's target)
        uint32_t mapFlag; // + 0x08: its function's map flag (used when above 0: CheckEventPoint wants it not yet set)
        uint32_t partsNo; // + 0x0C: its part's number in edBuildParts, or -1 for a part without one (then object)
        uint32_t kind; // + 0x10: its kind (0 free: GetNewEventPoint takes the first such; 1 LoadPTS's, then EdInitEventPoint's 2 (a marker model), 3 (a sprite), 4, 5; CheckEventPoint wants it above 0)
        uint32_t object; // + 0x14: the part (a CMapParts) it moves with when that has no number (partsNo -1), else 0
        uint32_t frame; // + 0x18: the frame of its part named by its function's frameName (CFrame::SearchFrame; 0 for none); CheckEventPoint wants it shown
        uint32_t side; // + 0x1C: its function's params.x made an int (1 or -1 for a door's kind 0xA / 0xB)
        uint32_t value20; // + 0x20: its function's params.y made an int (a kind 3 sprite's count)
        uint32_t value24; // + 0x24: its function's params.z made an int (a kind 2 point's dungeon floor: CheckEventPoint wants the dungeon reached that far)
        uint32_t param3; // + 0x28: its function's params.w made an int
        uint8_t gap02C[0x4];
        uint8_t name; // + 0x30: its name's first byte (a C string)
        uint8_t gap031[0xF];
        uint32_t hourFrom; // + 0x40: the hour it starts (float bits; ConvertTime of its function's hourFrom)
        uint32_t hourTo; // + 0x44: the hour it ends (float bits; ConvertTime of its function's hourTo)
        uint8_t gap048[0x8];
        FVector point; // + 0x50: its point (its function's point)
        FVector size; // + 0x60: how near counts: x, y and z the box's half sizes (15 for kind 2, 6 for kinds 4 and 5), w a float the kind passes on (its function's params.x)
        FVector turn; // + 0x70: its turn (its function's dir; EdEventPointDraw turns the marker by it)
        uint8_t gap080[0x10];
    };
    static_assert(sizeof(EdEventPoint) == 0x90);
    static_assert(offsetof(EdEventPoint, used) == 0x0);
    static_assert(offsetof(EdEventPoint, target) == 0x4);
    static_assert(offsetof(EdEventPoint, mapFlag) == 0x8);
    static_assert(offsetof(EdEventPoint, partsNo) == 0xC);
    static_assert(offsetof(EdEventPoint, kind) == 0x10);
    static_assert(offsetof(EdEventPoint, object) == 0x14);
    static_assert(offsetof(EdEventPoint, frame) == 0x18);
    static_assert(offsetof(EdEventPoint, side) == 0x1C);
    static_assert(offsetof(EdEventPoint, value20) == 0x20);
    static_assert(offsetof(EdEventPoint, value24) == 0x24);
    static_assert(offsetof(EdEventPoint, param3) == 0x28);
    static_assert(offsetof(EdEventPoint, name) == 0x30);
    static_assert(offsetof(EdEventPoint, hourFrom) == 0x40);
    static_assert(offsetof(EdEventPoint, hourTo) == 0x44);
    static_assert(offsetof(EdEventPoint, point) == 0x50);
    static_assert(offsetof(EdEventPoint, size) == 0x60);
    static_assert(offsetof(EdEventPoint, turn) == 0x70);
    // </view EdEventPoint>

    // <view EditMapInfo>
    // An edit area box (0x20 bytes; EditMapInfo's 8 from + 0x182D0: CommandEDITAREA_RECT, LimitEditCursorPos): a typed view.
    struct EditAreaRect
    {
        FVector max; // + 0x00: the box's largest corner (VectorMaxMin's first output): LimitEditCursorPos takes the cursor as inside while its x and z are not above this x and z
        FVector min; // + 0x10: the box's smallest corner (VectorMaxMin's second output): LimitEditCursorPos takes the cursor as inside while its x and z are not below this x and z
    };
    static_assert(sizeof(EditAreaRect) == 0x20);
    static_assert(offsetof(EditAreaRect, max) == 0x0);
    static_assert(offsetof(EditAreaRect, min) == 0x10);
    // the town map's info (EDIT_MAP_INFO, 0x2C260 bytes from the town's allocator): what LoadEditMapData fills from the map's scene file (its tags' values: the time, sound, lights, fog, sky, ground, parts, entrances)
    struct EditMapInfo
    {
        uint8_t sceneName; // + 0x00: the scene file's name's first byte (a C string: CommandSCN)
        uint8_t gap001[0x3F];
        uint32_t timeStop; // + 0x40: set by the map's TIME_STOP tag: EdDrawClock draws no clock and EditInit sets no time-based BGM volume while set; LoadEditMapData's default lights only when 0; EdDrawSky, MainEditMode, EditSave read it
        uint32_t ambientOff; // + 0x44: set by the map's SE_AMBIENT_OFF tag (and by LoadEditMapData with no sound set): PlayAmbient plays the ambient sound (EdAmbientPlay) only when 0
        uint32_t bgmNo; // + 0x48: the map's tune (the BGM_NO tag; EditInit loads it when 0 or more: SndBgmLoad)
        uint32_t soundSet; // + 0x4C: the map's sound set (the SOUND_SET tag; below 0 LoadEditMapData sets + 0x44, and EditInit asks SndGetNowSetNo)
        uint32_t reverbIndex[2]; // + 0x50: the two reverbs' kinds (REVERBE)
        uint32_t reverbDepth[2]; // + 0x58: the two reverbs' depths (REVERBE)
        FVector wind; // + 0x60: the wind (CommandWIND; MainEditMode)
        FVector ambient[12]; // + 0x70: each light number's ambient colour
        uint32_t lampDirs[192]; // + 0x130: each light number's four lamps' directions (16 words a light number, 4 a lamp)
        uint32_t lampColors[192]; // + 0x430: each light number's four lamps' colours (16 words a light number)
        FVector bgColors[12]; // + 0x730: each light number's background colour (BG_COL)
        FVector bgColors2[12]; // + 0x7F0: each light number's second background colour (BG_COL2)
        EditFog fogs[12]; // + 0x8B0: each light number's fog
        FVector charaAmbient[4]; // + 0x9A0: the characters' ambient colours
        EditImage images[64]; // + 0x9E0: the map's images
        uint32_t skyFollow[3]; // + 0x1BE0: SKY_FOLLOW's three flags (1, 0, 1 by default)
        uint8_t gap1BEC[0x4];
        EditSkyInfo skies[5]; // + 0x1BF0: the skies (CommandSKY; LoadGroundData loads them)
        EditSkyInfo suns[5]; // + 0x20C8: the suns (CommandSUN, up to 4; the fifth unused)
        MapPartsInfo models[64]; // + 0x25A0: the ground, building and water models (GROUND / BUILD / WATER: modelCommand, no bound check; LoadGroundData)
        EditAreaInfo areas[4]; // + 0xDBA0: the edit areas' grids (CommandEDITAREA)
        MapPartsInfo parts[24]; // + 0xDD10: the parts that can be placed (BLD / GRD / ROAD / RIVER / BRIDGE / LAKE / ON_RIVER_PARTS: partsCommand; LoadObjectParts)
        InitPartsInfo partsInfos[24]; // + 0x12150: the parts' cell layouts (CommandPARTS_INFO; EdInitToEPInfo)
        MapPartsInfo roads[6]; // + 0x13CB0: the roads (CommandROAD; LoadObjectParts' parts 24 to 29)
        MapPartsInfo rivers[16]; // + 0x14DC0: the rivers (CommandRIVER; LoadObjectParts' parts from 30)
        MotionPartInfo motionParts[4]; // + 0x17B40: the moving parts (CommandMOTION_PARTS)
        WaterSurfaceInfo waters[8]; // + 0x17CD0: the water surfaces (CommandWATER_SURFACE / WATER_SHAKE; LoadGroundData sets up four)
        EditAreaRect areaRects[8]; // + 0x182D0: the edit area's boxes (CommandEDITAREA_RECT fills the next one with VectorMaxMin of its two corners): LimitEditCursorPos counts them up to the first whose max x or max z equals its min x, and keeps the cursor in them; GetMaxHeightCursor reads them too
        Dof dof; // + 0x183D0: the depth of field (CommandDOF; EditInit passes it to EdSetDOF)
        uint32_t shadowNear; // + 0x183EC: the near shadow pass's far distance (float bits; 320.0 by default, CommandSHADOW_LEVEL's first float): MainDraw draws the ground's shadows (CEditGround::DrawShadow) up to it, then from it to shadowFar
        uint32_t shadowFar; // + 0x183F0: the far shadow pass's far distance (float bits; 740.0 by default, CommandSHADOW_LEVEL's second float): MainDraw's second CEditGround::DrawShadow pass ends there
        uint32_t shadowLevel; // + 0x183F4: the shadow passes MainDraw draws (2 by default, CommandSHADOW_LEVEL's int): the near pass when above 0, the far one too from 2
        uint32_t shadowAlphaNear; // + 0x183F8: a word (0x34 by default, CommandSHADOW_LEVEL's second int): MainDraw gives its low byte to MGEndDrawShadow after the near pass, which puts it in the GS TEXA register's TA0 (the shadow's alpha)
        uint32_t shadowAlphaFar; // + 0x183FC: a word (0x20 by default, CommandSHADOW_LEVEL's third int): MainDraw gives its low byte to MGEndDrawShadow after the far pass (the GS TEXA register's TA0)
        VillagerInfo villagers[16]; // + 0x18400: the villagers (edEventInfo.villagerInfo)
        uint32_t timeTables[1344]; // + 0x18D00: the villagers' time tables (TIME_TABLE: 7 of 12 entries of 16 ints, -1 by default; EdInitVillagerTable reads the time's entry, EdCreateVillagerTable writes)
        uint32_t peopleList[16]; // + 0x1A200: the people list (PEOPLE_LIST fills 15; -1 by default)
        uint32_t objAnimeCount; // + 0x1A240: the object animations set up (OBJ_ANIME_SEQ, 144 bytes each: LoadEditMapData keeps CommandOBJ_ANIME's count, LoadPTS adds one per InitObjAnime, up to 128): MainEditMode plays that many (ObjAnimePlay)
        uint32_t countC; // + 0x1A244: a count LoadEditMapData keeps (from 1); no reader seen
        uint32_t countB; // + 0x1A248: a count LoadEditMapData keeps (from 1); no reader seen
        uint32_t objTimerCount; // + 0x1A24C: the object timers (LoadPTS adds one; MainEditMode)
        uint32_t eventPointCount; // + 0x1A250: the event points (ED_EVENT_POINT, from + 0x23260): LoadEditMapData keeps CommandENTRANCE's count, LoadPTS adds EdInitEventPoint's; MoveChara hands it to EdMoveChara as eventPointsNum
        uint8_t gap1A254[0xC];
        ObjAnimeSeq objAnimes[128]; // + 0x1A260: the object animations (entry 0 unused: the count starts at 1)
        EditEffectInfo modelEffects[64]; // + 0x1EA60: the models' effects (LoadGroundData passes them to LoadPTS)
        EditEffectInfo partsEffects[64]; // + 0x20660: the parts' effects (LoadObjectParts; EnterPartsEffect)
        EditObjectTimer objTimers[128]; // + 0x22260: the object timers
        EdEventPoint eventPoints[256]; // + 0x23260: the event points (ENTRANCE / MAPJUMP)
    };
    static_assert(sizeof(EditMapInfo) == 0x2C260);
    static_assert(offsetof(EditMapInfo, sceneName) == 0x0);
    static_assert(offsetof(EditMapInfo, timeStop) == 0x40);
    static_assert(offsetof(EditMapInfo, ambientOff) == 0x44);
    static_assert(offsetof(EditMapInfo, bgmNo) == 0x48);
    static_assert(offsetof(EditMapInfo, soundSet) == 0x4C);
    static_assert(offsetof(EditMapInfo, reverbIndex) == 0x50);
    static_assert(offsetof(EditMapInfo, reverbDepth) == 0x58);
    static_assert(offsetof(EditMapInfo, wind) == 0x60);
    static_assert(offsetof(EditMapInfo, ambient) == 0x70);
    static_assert(offsetof(EditMapInfo, lampDirs) == 0x130);
    static_assert(offsetof(EditMapInfo, lampColors) == 0x430);
    static_assert(offsetof(EditMapInfo, bgColors) == 0x730);
    static_assert(offsetof(EditMapInfo, bgColors2) == 0x7F0);
    static_assert(offsetof(EditMapInfo, fogs) == 0x8B0);
    static_assert(offsetof(EditMapInfo, charaAmbient) == 0x9A0);
    static_assert(offsetof(EditMapInfo, images) == 0x9E0);
    static_assert(offsetof(EditMapInfo, skyFollow) == 0x1BE0);
    static_assert(offsetof(EditMapInfo, skies) == 0x1BF0);
    static_assert(offsetof(EditMapInfo, suns) == 0x20C8);
    static_assert(offsetof(EditMapInfo, models) == 0x25A0);
    static_assert(offsetof(EditMapInfo, areas) == 0xDBA0);
    static_assert(offsetof(EditMapInfo, parts) == 0xDD10);
    static_assert(offsetof(EditMapInfo, partsInfos) == 0x12150);
    static_assert(offsetof(EditMapInfo, roads) == 0x13CB0);
    static_assert(offsetof(EditMapInfo, rivers) == 0x14DC0);
    static_assert(offsetof(EditMapInfo, motionParts) == 0x17B40);
    static_assert(offsetof(EditMapInfo, waters) == 0x17CD0);
    static_assert(offsetof(EditMapInfo, areaRects) == 0x182D0);
    static_assert(offsetof(EditMapInfo, dof) == 0x183D0);
    static_assert(offsetof(EditMapInfo, shadowNear) == 0x183EC);
    static_assert(offsetof(EditMapInfo, shadowFar) == 0x183F0);
    static_assert(offsetof(EditMapInfo, shadowLevel) == 0x183F4);
    static_assert(offsetof(EditMapInfo, shadowAlphaNear) == 0x183F8);
    static_assert(offsetof(EditMapInfo, shadowAlphaFar) == 0x183FC);
    static_assert(offsetof(EditMapInfo, villagers) == 0x18400);
    static_assert(offsetof(EditMapInfo, timeTables) == 0x18D00);
    static_assert(offsetof(EditMapInfo, peopleList) == 0x1A200);
    static_assert(offsetof(EditMapInfo, objAnimeCount) == 0x1A240);
    static_assert(offsetof(EditMapInfo, countC) == 0x1A244);
    static_assert(offsetof(EditMapInfo, countB) == 0x1A248);
    static_assert(offsetof(EditMapInfo, objTimerCount) == 0x1A24C);
    static_assert(offsetof(EditMapInfo, eventPointCount) == 0x1A250);
    static_assert(offsetof(EditMapInfo, objAnimes) == 0x1A260);
    static_assert(offsetof(EditMapInfo, modelEffects) == 0x1EA60);
    static_assert(offsetof(EditMapInfo, partsEffects) == 0x20660);
    static_assert(offsetof(EditMapInfo, objTimers) == 0x22260);
    static_assert(offsetof(EditMapInfo, eventPoints) == 0x23260);
    // </view EditMapInfo>


    // <view VillagerAppear>
    // A villager's appearance order (12 bytes: VillagerControl's 16; the events' _VILLAGER_APPEAR_* commands set them,
    // EdSelectVillager reads them when it picks who is out).
    struct VillagerAppear
    {
        uint32_t state; // + 0x00: what the events asked (0 nothing; EdVillagerAppearIn 1, Out 2, Off 3, On 4: EdSelectVillager takes those at 4 or 2 first and leaves out those at 3 or 1)
        uint32_t priority; // + 0x04: the asking command's priority (-1 from EdInitVillagerControl; a command lower than it changes nothing)
        uint32_t moveTo; // + 0x08: EdVillagerAppearMove's place (-1 from EdInitVillagerControl)
    };
    static_assert(sizeof(VillagerAppear) == 0xC);
    static_assert(offsetof(VillagerAppear, state) == 0x0);
    static_assert(offsetof(VillagerAppear, priority) == 0x4);
    static_assert(offsetof(VillagerAppear, moveTo) == 0x8);
    // </view VillagerAppear>

    // <view VillagerControl>
    // Who of the town's villagers is out (0x120 bytes at 0x1D3CB00 in .bss: EdInitVillagerTable, EdSelectVillager, the
    // events' appearance commands).
    struct VillagerControl
    {
        uint32_t table[12]; // + 0x00: the villagers the time table names for now (EdInitVillagerTable copies the map info's timeTables entry for EdGetTime's hour, 10 of them; -1 none)
        uint32_t chosen[12]; // + 0x30: the villagers picked (EdSelectVillager: -1 the 10 first, then the ones asked out, up to 6)
        VillagerAppear appear[16]; // + 0x60: each villager's appearance order
    };
    static_assert(sizeof(VillagerControl) == 0x120);
    static_assert(offsetof(VillagerControl, table) == 0x0);
    static_assert(offsetof(VillagerControl, chosen) == 0x30);
    static_assert(offsetof(VillagerControl, appear) == 0x60);
    // the town's villager control
    constexpr uint32_t kVillagerControl = 0x1D3CB00;
    inline VillagerControl &villagerControl(uint8_t *ram) { return *Ptr<VillagerControl>{ram, kVillagerControl}; }
    // </view VillagerControl>

    // <view WaterLing>
    // A water splash ring (0x20 bytes, six at 0x1D56500 in .bss: StepWaterLing sets one off at the water check's point,
    // DrawWaterLing draws it; src/btstatus.cpp).
    struct WaterLing
    {
        FVector pos; // + 0x00: its place (the water check's point)
        uint32_t size; // + 0x10: its size (float bits; 2.0 at the start, growing each frame)
        uint32_t life; // + 0x14: the frames left (45 at the start; 0 free; WaterSplash_Init clears them)
        uint8_t gap018[0x8];
    };
    static_assert(sizeof(WaterLing) == 0x20);
    static_assert(offsetof(WaterLing, pos) == 0x0);
    static_assert(offsetof(WaterLing, size) == 0x10);
    static_assert(offsetof(WaterLing, life) == 0x14);
    // the water's splash rings
    constexpr uint32_t kWaterLings = 0x1D56500; // 6 of them
    inline WaterLing &waterLings(uint8_t *ram, uint32_t i) { return *Ptr<WaterLing>{ram, kWaterLings + i * 0x20}; }
    // </view WaterLing>

    // <view FishLinePair>
    // Two points of the fishing line's hook or float held at a rest length (8 bytes, in .data: three for the hook's
    // points at 0x26AF80, six for the float's at 0x26AFA0; FishLineInit measures them, FishLineStep keeps them).
    struct FishLinePair
    {
        uint32_t a; // + 0x00: the first point's index (int)
        uint32_t b; // + 0x04: the second point's index (int)
    };
    static_assert(sizeof(FishLinePair) == 0x8);
    static_assert(offsetof(FishLinePair, a) == 0x0);
    static_assert(offsetof(FishLinePair, b) == 0x4);
    // the hook's points' pairs
    constexpr uint32_t kHookPairs = 0x26AF80; // 3 of them
    inline FishLinePair &hookPairs(uint8_t *ram, uint32_t i) { return *Ptr<FishLinePair>{ram, kHookPairs + i * 0x8}; }
    // the float's points' pairs
    constexpr uint32_t kUkiPairs = 0x26AFA0; // 6 of them
    inline FishLinePair &ukiPairs(uint8_t *ram, uint32_t i) { return *Ptr<FishLinePair>{ram, kUkiPairs + i * 0x8}; }
    // </view FishLinePair>

    // <view OpPLight>
    // One of the opening's point lights (0x20 bytes, 96 at 0x1E0E810 in the title overlay's .bss: OPMdsLoad fills one per
    // teigiPLight tag from its values, OPAnalyz clears them; src/opening.cpp).
    struct OpPLight
    {
        uint32_t used; // + 0x00: set (1), cleared by OPAnalyz
        uint32_t x; // + 0x04: its place (float bits, the tag's values 1..3 times 10)
        uint32_t y; // + 0x08
        uint32_t z; // + 0x0C
        uint8_t red; // + 0x10: its colour (the tag's values 4..6)
        uint8_t green; // + 0x11
        uint8_t blue; // + 0x12
        uint8_t pad13;
        uint32_t value7; // + 0x14: the tag's value 7 (int)
        uint32_t value8; // + 0x18: the tag's value 8 (int)
        uint32_t value9; // + 0x1C: the tag's value 9 (float bits)
    };
    static_assert(sizeof(OpPLight) == 0x20);
    static_assert(offsetof(OpPLight, used) == 0x0);
    static_assert(offsetof(OpPLight, x) == 0x4);
    static_assert(offsetof(OpPLight, y) == 0x8);
    static_assert(offsetof(OpPLight, z) == 0xC);
    static_assert(offsetof(OpPLight, red) == 0x10);
    static_assert(offsetof(OpPLight, green) == 0x11);
    static_assert(offsetof(OpPLight, blue) == 0x12);
    static_assert(offsetof(OpPLight, value7) == 0x14);
    static_assert(offsetof(OpPLight, value8) == 0x18);
    static_assert(offsetof(OpPLight, value9) == 0x1C);
    // the opening's point lights
    constexpr uint32_t kOpPLights = 0x1E0E810; // 96 of them, in the title overlay
    inline OpPLight &opPLights(uint8_t *ram, uint32_t i) { return *Ptr<OpPLight>{ram, kOpPLights + i * 0x20}; }
    // </view OpPLight>

    // <view UseItemData>
    // A usable item's data (0x14 bytes, in .data at 0x27D0A0, by item - 0x51: GetItemData returns it for item type 1;
    // usedActiveItem, ItemUseFunc, the shop read it).
    struct UseItemData
    {
        uint16_t type; // + 0x00: its type (2 checked by charastatus)
        uint8_t gap002[0x2];
        uint32_t effects; // + 0x04: its effects' flags (0x40 life, 0x80 drink, 0x100..0x800 ailments, 0x1000 status error)
        uint16_t kind; // + 0x08: its kind (4 life and thirst, 1 status; 0x10 tested by the shop)
        uint16_t amounts[2]; // + 0x0A: the life and drink amounts
        uint8_t gap00E[0x2];
        uint32_t word10; // + 0x10: read by the item menu (unknown)
    };
    static_assert(sizeof(UseItemData) == 0x14);
    static_assert(offsetof(UseItemData, type) == 0x0);
    static_assert(offsetof(UseItemData, effects) == 0x4);
    static_assert(offsetof(UseItemData, kind) == 0x8);
    static_assert(offsetof(UseItemData, amounts) == 0xA);
    static_assert(offsetof(UseItemData, word10) == 0x10);
    // the usable items' data (items 0x51 on; room for 175 before the next table)
    constexpr uint32_t kUseItemData = 0x27D0A0; // 175 of them
    inline UseItemData &useItemData(uint8_t *ram, uint32_t i) { return *Ptr<UseItemData>{ram, kUseItemData + i * 0x14}; }
    // </view UseItemData>

    // <view EdSePlay>
    // The edit mode's sound sources' playing effects (0x20 bytes at 0x1D19940 in .bss; src/thunder.cpp: check_se_play marks
    // the ones still wanted each frame, the rest are stopped).
    struct EdSePlay
    {
        uint32_t seNo[4]; // + 0x00: the effects playing (-1 free)
        uint32_t seen[4]; // + 0x10: set by check_se_play this frame, cleared at its start
    };
    static_assert(sizeof(EdSePlay) == 0x20);
    static_assert(offsetof(EdSePlay, seNo) == 0x0);
    static_assert(offsetof(EdSePlay, seen) == 0x10);
    constexpr uint32_t kEdSePlay = 0x1D19940;
    inline EdSePlay &edSePlay(uint8_t *ram) { return *Ptr<EdSePlay>{ram, kEdSePlay}; }
    // </view EdSePlay>

    // <view ActSeq>
    // One of a character's action commands (ACT_SEQ, 0x20 bytes: CActionSeq's queues link them; GetNextSeq hands out a
    // free one, the SetPos/MoveSeq/Rot*/MotionSeq/AnimeSeq builders fill it, Play runs it, DeleteSeq frees it).
    struct ActSeq
    {
        uint32_t kind; // + 0x00: the command (0 free; 1 SetPos, 2 MoveSeq, 4 RotRef, 5 RotMove, 6 RotAngle, 7 ClearRot, 8 WaitRot, 0xA SetRot, 0xB SetDelayRot, 0xC MotionSeq, 0xE MotionTrg, 0xF AnimeSeq, 0x12 AnimeTrg)
        uint32_t frames; // + 0x04: its frames (int: a move's, a delayed turn's delay, a trigger's wait, an animation's (0 at once), a rotation command's interpolation; 0 for the rest)
        uint32_t word08; // + 0x08: never seen used
        uint32_t next; // + 0x0C: the next command in its queue (ACT_SEQ *; 0 the last)
        uint32_t params[4]; // + 0x10: the command's values: a position or rotation vector (1, 2, 0xA; RotRef's point with its speed in [3]; RotMove's speed in [3]; RotAngle's (0, angle, 0, speed)); MotionSeq's motion number, type (7: Play waits for its end), speed (float) and flags; AnimeSeq's animation number (-1 with [1] 0: ClearTexAnime), on / off and whether to turn it off at its end
    };
    static_assert(sizeof(ActSeq) == 0x20);
    static_assert(offsetof(ActSeq, kind) == 0x0);
    static_assert(offsetof(ActSeq, frames) == 0x4);
    static_assert(offsetof(ActSeq, word08) == 0x8);
    static_assert(offsetof(ActSeq, next) == 0xC);
    static_assert(offsetof(ActSeq, params) == 0x10);
    // </view ActSeq>

    // <view MotionFileList>
    // A key list's header in a .mot / .wgt file (0x20 bytes, its keyCount keys of 0x20 bytes after it, then the next
    // header; CreateAnimeDataEX copies them into the MotionKeyLists).
    struct MotionFileList
    {
        uint32_t frame; // + 0x00: the frame (MotionKeyList.frame)
        uint32_t parentFrame; // + 0x04: its parent (MotionKeyList.parentFrame)
        uint32_t kind; // + 0x08: the keys' kind (MotionKeyList.kind)
        uint8_t gap00C[0x4];
        uint32_t keyCount; // + 0x10: the keys after the header
        uint32_t more; // + 0x14: another header follows (0: the last)
        uint8_t gap018[0x8];
    };
    static_assert(sizeof(MotionFileList) == 0x20);
    static_assert(offsetof(MotionFileList, frame) == 0x0);
    static_assert(offsetof(MotionFileList, parentFrame) == 0x4);
    static_assert(offsetof(MotionFileList, kind) == 0x8);
    static_assert(offsetof(MotionFileList, keyCount) == 0x10);
    static_assert(offsetof(MotionFileList, more) == 0x14);
    // </view MotionFileList>

    // <view ReadBGRequest>
    // A background file read (0x9C bytes, 32 at 0x1CBB0C0 in .bss: LoadFileBG fills one, the frame's ReadBG serves them
    // one at a time, GetReadBGFile returns one; src/readbg.cpp, src/files.cpp).
    struct ReadBGRequest
    {
        uint32_t busy; // + 0x00: in use
        uint32_t readId; // + 0x04: the CD read under way (0 not started)
        uint32_t done; // + 0x08: the read is done
        uint8_t path[0x80]; // + 0x0C: the file's name
        uint32_t data; // + 0x8C: the destination (sceCdRead's buffer; the data once done)
        uint32_t size; // + 0x90: the file's size in bytes
        uint32_t firstSector; // + 0x94: its first sector
        uint32_t sectorCount; // + 0x98: its sectors
    };
    static_assert(sizeof(ReadBGRequest) == 0x9C);
    static_assert(offsetof(ReadBGRequest, busy) == 0x0);
    static_assert(offsetof(ReadBGRequest, readId) == 0x4);
    static_assert(offsetof(ReadBGRequest, done) == 0x8);
    static_assert(offsetof(ReadBGRequest, path) == 0xC);
    static_assert(offsetof(ReadBGRequest, data) == 0x8C);
    static_assert(offsetof(ReadBGRequest, size) == 0x90);
    static_assert(offsetof(ReadBGRequest, firstSector) == 0x94);
    static_assert(offsetof(ReadBGRequest, sectorCount) == 0x98);
    // the background reads
    constexpr uint32_t kReadBGRequests = 0x1CBB0C0; // 32 of them
    inline ReadBGRequest &readBGRequests(uint8_t *ram, uint32_t i) { return *Ptr<ReadBGRequest>{ram, kReadBGRequests + i * 0x9C}; }
    // </view ReadBGRequest>

    // <view ItemModelFrame>
    // A CFrame padded to 16 bytes (0x260: CMainItemModel's sixteen).
    struct ItemModelFrame
    {
        CFrame frame; // + 0x00: the frame
        uint8_t gap254[0xC];
    };
    static_assert(sizeof(ItemModelFrame) == 0x260);
    static_assert(offsetof(ItemModelFrame, frame) == 0x0);
    // </view ItemModelFrame>

    // <view CMainItemModel>
    // The dungeon's item models (CMainItemModel, 0x2810 bytes at 0x1EC5060 in the dungeon overlay's .bss, ActiveItem right
    // after it: six cached models, sixteen in use: held, thrown; src/trushitem.cpp, src/monstorunit.cpp, src/btmini.cpp).
    struct CMainItemModel
    {
        uint32_t cashFrames[6]; // + 0x000: the cached models' root frames (CFrame *, from LoadMDSFile; 0 a free cache: GetFreeCashNo)
        uint32_t cashItems[6]; // + 0x018: the cached models' items (Step picks the landing effect by it)
        uint32_t cashRefs[6]; // + 0x030: the cached models' users (1 from SetCashModel, one more for each SetHandModel / SetThrowModel; DeleteModel frees the cache at 0)
        uint32_t states[16]; // + 0x048: the models' states (-1 free; 0 a cached template; 1 in hand: Draw hangs it on a frame of the main character's; 2 thrown: Step runs ItemThrowStep; 3 a third Draw / Step case)
        uint32_t cashes[16]; // + 0x088: the cache each model uses (its texture block is that + 0x38)
        uint8_t gap0C8[0x8];
        ItemModelFrame frames[16]; // + 0x0D0: the models' frames (their positions copied each Draw / Step)
        FVector throwVecs[16]; // + 0x26D0: the thrown models' vectors (SetThrowModel's; ItemThrowStep's)
        uint32_t throwTimers[16]; // + 0x27D0: frames since a thrown model landed (45 at the landing; at 45 more its effect plays and DeleteModel runs; Initialize clears only the first six)
    };
    static_assert(sizeof(CMainItemModel) == 0x2810);
    static_assert(offsetof(CMainItemModel, cashFrames) == 0x0);
    static_assert(offsetof(CMainItemModel, cashItems) == 0x18);
    static_assert(offsetof(CMainItemModel, cashRefs) == 0x30);
    static_assert(offsetof(CMainItemModel, states) == 0x48);
    static_assert(offsetof(CMainItemModel, cashes) == 0x88);
    static_assert(offsetof(CMainItemModel, frames) == 0xD0);
    static_assert(offsetof(CMainItemModel, throwVecs) == 0x26D0);
    static_assert(offsetof(CMainItemModel, throwTimers) == 0x27D0);
    // the dungeon's item models
    constexpr uint32_t kMainItemModel = 0x1EC5060; // 1 of them, in the dun overlay
    inline CMainItemModel &mainItemModel(uint8_t *ram) { return *Ptr<CMainItemModel>{ram, kMainItemModel}; }
    // </view CMainItemModel>

    // <view MenuIconInfo>
    // A main menu icon's entry (MENU_ICON_INFO, 0x28 bytes; GetMenuIconInfo: the language's table at 0x2945A0 + 0x230
    // per language): DrawMainMenuIcon draws its frame then the icon from the stay texture.
    struct MenuIconInfo
    {
        uint16_t selectedIcon; // + 0x00: the icon number whose frame is drawn 0x38 high when selected (an int16; DrawMainMenuIcon compares its icon argument)
        uint8_t gap002[0x2];
        uint32_t frameSelU; // + 0x04: the frame's source x when drawn selected (DrawMainMenuIcon's fourth argument set)
        uint32_t frameSelV; // + 0x08: its source y then
        uint32_t frameU; // + 0x0C: the frame's source x
        uint32_t frameV; // + 0x10: the frame's source y
        uint32_t iconU; // + 0x14: the icon's source x
        uint32_t iconV; // + 0x18: the icon's source y
        uint32_t iconWidth; // + 0x1C: the icon's width (also its drawn width)
        uint32_t iconHeight; // + 0x20: the icon's height (drawn one less high)
        uint8_t gap024[0x4];
    };
    static_assert(sizeof(MenuIconInfo) == 0x28);
    static_assert(offsetof(MenuIconInfo, selectedIcon) == 0x0);
    static_assert(offsetof(MenuIconInfo, frameSelU) == 0x4);
    static_assert(offsetof(MenuIconInfo, frameSelV) == 0x8);
    static_assert(offsetof(MenuIconInfo, frameU) == 0xC);
    static_assert(offsetof(MenuIconInfo, frameV) == 0x10);
    static_assert(offsetof(MenuIconInfo, iconU) == 0x14);
    static_assert(offsetof(MenuIconInfo, iconV) == 0x18);
    static_assert(offsetof(MenuIconInfo, iconWidth) == 0x1C);
    static_assert(offsetof(MenuIconInfo, iconHeight) == 0x20);
    // </view MenuIconInfo>

    // <view MenuIconMove>
    // An item icon flying to its slot (0x10 bytes: CMenuIconAutoGet's three; IconMoveTarSet sets one, IconAutoMove moves it).
    struct MenuIconMove
    {
        uint32_t x; // + 0x00: its x (float bits; a quarter of the way to its slot's each frame; there within 4.0)
        uint32_t y; // + 0x04: its y (float bits; a quarter of the way to 105.0)
        uint16_t item; // + 0x08: the item (above 0: moving; below 81: a free entry for GetSpace)
        uint16_t target; // + 0x0A: the slot it flies to (0..2)
        uint16_t uses; // + 0x0C: the item's uses (stored to the dungeon status's slot on arrival)
        uint8_t gap00E[0x2];
    };
    static_assert(sizeof(MenuIconMove) == 0x10);
    static_assert(offsetof(MenuIconMove, x) == 0x0);
    static_assert(offsetof(MenuIconMove, y) == 0x4);
    static_assert(offsetof(MenuIconMove, item) == 0x8);
    static_assert(offsetof(MenuIconMove, target) == 0xA);
    static_assert(offsetof(MenuIconMove, uses) == 0xC);
    // </view MenuIconMove>

    // <view CMenuIconAutoGet>
    // The item menu's icons flying to the active item slots (CMenuIconAutoGet, 0x30 bytes at 0x1D9ED80 in .bss; src/itemmenu.cpp
    // calls it, src/saveusers.cpp and src/nameenter.cpp hold its methods).
    struct CMenuIconAutoGet
    {
        MenuIconMove icons[3]; // + 0x00: the icons (on arrival memset to -1)
    };
    static_assert(sizeof(CMenuIconAutoGet) == 0x30);
    static_assert(offsetof(CMenuIconAutoGet, icons) == 0x0);
    constexpr uint32_t kMenuIconAutoGet = 0x1D9ED80;
    inline CMenuIconAutoGet &menuIconAutoGet(uint8_t *ram) { return *Ptr<CMenuIconAutoGet>{ram, kMenuIconAutoGet}; }
    // </view CMenuIconAutoGet>

    // <view EnterFixTextureFrame>
    // CTextureManager::EnterFixTexture's stack frame (0x190 bytes, then its stack arguments: the gcc EE ABI's 9th on, a doubleword each): a resident texture loaded to VRAM, its mip levels' sizes and buffer widths, the GIF packet that loads it (sceGifPkRefLoadImage for the image, each mip level and the CLUT), sent on DMA channel 2.
    struct EnterFixTextureFrame
    {
        uint64_t loadWidth; // + 0x00: the image's width: sceGifPkRefLoadImage's 9th argument (w)
        uint64_t loadHeight; // + 0x08: the image's height: sceGifPkRefLoadImage's 10th argument (h)
        uint8_t gap010[0xA0];
        uint32_t mip2Width; // + 0xB0: the second mip level's width (width >> 2)
        uint8_t gap0B4[0xC];
        uint32_t mip2Height; // + 0xC0: the second mip level's height (height >> 2)
        uint8_t gap0C4[0xC];
        uint32_t mip1BufferWidth; // + 0xD0: the first mip level's buffer width (halfBufferWidth, at least 1)
        uint8_t gap0D4[0xC];
        uint32_t mip2BufferWidth; // + 0xE0: the second mip level's buffer width (mip1BufferWidth >> 1, at least 1)
        uint8_t gap0E4[0x18];
        uint32_t vramAddress; // + 0xFC: the texture's VRAM block (the manager's fixVramTop once its size is taken off; the CTexture's tex0 is built from it)
        uint32_t clutAddress; // + 0x100: the CLUT's VRAM block (0x20 more taken off fixVramTop; 0: no CLUT)
        uint8_t gap104[0x18];
        uint32_t dmaChannel; // + 0x11C: the GIF DMA channel (sceDmaGetChan(2)): the packet is sent on it
        uint32_t mip1Height; // + 0x120: the first mip level's height (height >> 1)
        uint8_t gap124[0xC];
        uint32_t mip1Width; // + 0x130: the first mip level's width (width >> 1)
        uint8_t gap134[0xC];
        uint32_t imageBytes; // + 0x140: the image's size (width * height * the format's bytes per texel; its VRAM blocks are that >> 8, plus a quarter and a sixteenth with mipmaps)
        uint8_t gap144[0xC];
        uint32_t halfBufferWidth; // + 0x150: the buffer width (width >> 6, at least 1) >> 1
        uint8_t gap154[0x18];
        uint32_t clut; // + 0x16C: the CLUT's data (the 6th argument)
        uint32_t height; // + 0x170: the image's height (the 4th argument)
        uint32_t width; // + 0x174: the image's width (the 3rd argument)
        uint32_t image; // + 0x178: the image's data (the 2nd argument; 0: VRAM space only, nothing loaded)
        uint32_t name; // + 0x17C: the texture's name (the 1st argument: strcpy'd into the CTexture)
        GifPacket packet; // + 0x180: the GIF packet the loads are built in (sceGifPkInit on 0x1C7A830)
        uint32_t mipmaps; // + 0x190: 1: the image has two mip levels (the 8th argument; cleared without an image or a first mip level)
        uint8_t gap194[0x4];
        uint32_t mip1Image; // + 0x198: the first mip level's data (the 9th argument)
        uint8_t gap19C[0x4];
        uint32_t mip2Image; // + 0x1A0: the second mip level's data (the 10th argument)
        uint8_t gap1A4[0x4];
        uint32_t arg11; // + 0x1A8: the 11th argument (a u_char *, not read)
        uint8_t gap1AC[0x4];
        uint64_t tex1; // + 0x1B0: the TEX1 register's value (the 12th argument, an unsigned long: the CTexture's tex1 when the texture has mipmaps)
        uint32_t upload32; // + 0x1B8: the 13th argument: non-zero, a format 0x13 (8-bit) image is uploaded as 32-bit texels, at half its width and height (mip1Width x mip1Height, halfBufferWidth)
        uint8_t gap1BC[0x4];
    };
    static_assert(sizeof(EnterFixTextureFrame) == 0x1C0);
    static_assert(offsetof(EnterFixTextureFrame, loadWidth) == 0x0);
    static_assert(offsetof(EnterFixTextureFrame, loadHeight) == 0x8);
    static_assert(offsetof(EnterFixTextureFrame, mip2Width) == 0xB0);
    static_assert(offsetof(EnterFixTextureFrame, mip2Height) == 0xC0);
    static_assert(offsetof(EnterFixTextureFrame, mip1BufferWidth) == 0xD0);
    static_assert(offsetof(EnterFixTextureFrame, mip2BufferWidth) == 0xE0);
    static_assert(offsetof(EnterFixTextureFrame, vramAddress) == 0xFC);
    static_assert(offsetof(EnterFixTextureFrame, clutAddress) == 0x100);
    static_assert(offsetof(EnterFixTextureFrame, dmaChannel) == 0x11C);
    static_assert(offsetof(EnterFixTextureFrame, mip1Height) == 0x120);
    static_assert(offsetof(EnterFixTextureFrame, mip1Width) == 0x130);
    static_assert(offsetof(EnterFixTextureFrame, imageBytes) == 0x140);
    static_assert(offsetof(EnterFixTextureFrame, halfBufferWidth) == 0x150);
    static_assert(offsetof(EnterFixTextureFrame, clut) == 0x16C);
    static_assert(offsetof(EnterFixTextureFrame, height) == 0x170);
    static_assert(offsetof(EnterFixTextureFrame, width) == 0x174);
    static_assert(offsetof(EnterFixTextureFrame, image) == 0x178);
    static_assert(offsetof(EnterFixTextureFrame, name) == 0x17C);
    static_assert(offsetof(EnterFixTextureFrame, packet) == 0x180);
    static_assert(offsetof(EnterFixTextureFrame, mipmaps) == 0x190);
    static_assert(offsetof(EnterFixTextureFrame, mip1Image) == 0x198);
    static_assert(offsetof(EnterFixTextureFrame, mip2Image) == 0x1A0);
    static_assert(offsetof(EnterFixTextureFrame, arg11) == 0x1A8);
    static_assert(offsetof(EnterFixTextureFrame, tex1) == 0x1B0);
    static_assert(offsetof(EnterFixTextureFrame, upload32) == 0x1B8);
    // </view EnterFixTextureFrame>

    // <view DunEnterBoardFrame>
    // DunEnterBoard's stack frame (0x260 bytes): the dungeon entry menu's floor list, each row clipped to the board (MenuTextureClip's y, texture v and height, in and out), the Atla icons' counts and loops; the sprites' screen and texture rectangles are IntRects.
    struct DunEnterBoardFrame
    {
        uint8_t gap000[0xB0];
        uint32_t atlaLeft; // + 0xB0: the row's floor's Atla left to find (maxAtla - atla): its first icons
        uint8_t gap0B4[0xC];
        uint32_t atlaIcon; // + 0xC0: the first icon loop's counter (up to atlaLeft)
        uint8_t gap0C4[0xC];
        uint32_t foundIcon; // + 0xD0: the second icon loop's counter (up to the floor's atla)
        uint8_t gap0D4[0xC];
        uint32_t firstClipY; // + 0xE0: the row's first sprite's clipped y (clipY, kept across fptosi)
        uint8_t gap0E4[0xC];
        uint32_t secondClipHeight; // + 0xF0: the row's second sprite's clipped height (clipHeight, kept across fptosi)
        uint8_t gap0F4[0xC];
        uint32_t secondClipY; // + 0x100: the row's second sprite's clipped y (clipY, kept across fptosi)
        uint8_t gap104[0xC];
        uint32_t thirdClipY; // + 0x110: the row's third sprite's clipped y (clipY, kept across fptosi)
        uint8_t gap114[0xC];
        uint32_t atlaFound; // + 0x120: the address of the row's floor's DEnterMenu.atla entry
        uint8_t gap124[0x18];
        uint32_t x; // + 0x13C: the board's x (the first argument: the floor numbers, the Atla board and the frame are placed from it)
        uint8_t gap140[0x114];
        uint32_t clipV; // + 0x254: the row's texture v (MenuTextureClip's second argument, moved down as the row's top is clipped)
        uint32_t clipHeight; // + 0x258: the row's height (MenuTextureClip's third argument, cut to the board)
        uint32_t clipY; // + 0x25C: the row's screen y (MenuTextureClip's first argument, moved down to the board's top)
    };
    static_assert(sizeof(DunEnterBoardFrame) == 0x260);
    static_assert(offsetof(DunEnterBoardFrame, atlaLeft) == 0xB0);
    static_assert(offsetof(DunEnterBoardFrame, atlaIcon) == 0xC0);
    static_assert(offsetof(DunEnterBoardFrame, foundIcon) == 0xD0);
    static_assert(offsetof(DunEnterBoardFrame, firstClipY) == 0xE0);
    static_assert(offsetof(DunEnterBoardFrame, secondClipHeight) == 0xF0);
    static_assert(offsetof(DunEnterBoardFrame, secondClipY) == 0x100);
    static_assert(offsetof(DunEnterBoardFrame, thirdClipY) == 0x110);
    static_assert(offsetof(DunEnterBoardFrame, atlaFound) == 0x120);
    static_assert(offsetof(DunEnterBoardFrame, x) == 0x13C);
    static_assert(offsetof(DunEnterBoardFrame, clipV) == 0x254);
    static_assert(offsetof(DunEnterBoardFrame, clipHeight) == 0x258);
    static_assert(offsetof(DunEnterBoardFrame, clipY) == 0x25C);
    // </view DunEnterBoardFrame>

    // <view SearchiDoPutAreaFrame>
    // SearchiDoPutArea's stack frame (0x2620 bytes): the points a dungeon area's parts offer (the dungeon's put-area table, its records' boxes turned to each cell's direction), 0x30 bytes each from sp (at most 196), one picked at random; then the box's corners and the arguments.
    struct SearchiDoPutAreaFrame
    {
        uint8_t gap000[0xB0];
        uint32_t putTable; // + 0xB0: the dungeon's put-area table (the word at 0x279D50 + dunNumber * 4): 0x18-byte records, a part's number then its box (two corners, x10)
        uint8_t gap0B4[0xC];
        uint32_t cellPart; // + 0xC0: the cell's part (DngCell.part)
        uint8_t gap0C4[0xC];
        uint32_t cellDirection; // + 0xD0: the cell's direction (DngCell.word04: the box turns by 90 degrees x (4 - record's direction - this))
        uint8_t gap0D4[0xC];
        uint32_t cornerOffset; // + 0xE0: the corner's offset in the corner arrays (corner * 4)
        uint8_t gap0E4[0xC];
        uint32_t pointCorner; // + 0xF0: the corner's offset in a point (corner * 12)
        uint8_t gap0F4[0xC];
        uint32_t pointOffset; // + 0x100: the point's offset from sp (point * 0x30)
        uint8_t gap104[0x18];
        uint32_t rows; // + 0x11C: the area's height in cells (the 5th argument)
        uint32_t columns; // + 0x120: the area's width in cells (the 4th argument)
        uint32_t row; // + 0x124: the area's first row (the 3rd argument)
        uint32_t column; // + 0x128: the area's first column (the 2nd argument)
        uint32_t cells; // + 0x12C: the map's cells (the 1st argument: MAPPARTS, 20 to a row of 0x140 bytes)
        uint8_t gap130[0x24C0];
        uint32_t cornerX[4]; // + 0x25F0: the box's four corners' x (float bits: the record's two x's, x10)
        uint32_t cornerY[4]; // + 0x2600: the four corners' y (float bits)
        uint32_t cornerZ[4]; // + 0x2610: the four corners' z (float bits: the record's two z's, x10)
    };
    static_assert(sizeof(SearchiDoPutAreaFrame) == 0x2620);
    static_assert(offsetof(SearchiDoPutAreaFrame, putTable) == 0xB0);
    static_assert(offsetof(SearchiDoPutAreaFrame, cellPart) == 0xC0);
    static_assert(offsetof(SearchiDoPutAreaFrame, cellDirection) == 0xD0);
    static_assert(offsetof(SearchiDoPutAreaFrame, cornerOffset) == 0xE0);
    static_assert(offsetof(SearchiDoPutAreaFrame, pointCorner) == 0xF0);
    static_assert(offsetof(SearchiDoPutAreaFrame, pointOffset) == 0x100);
    static_assert(offsetof(SearchiDoPutAreaFrame, rows) == 0x11C);
    static_assert(offsetof(SearchiDoPutAreaFrame, columns) == 0x120);
    static_assert(offsetof(SearchiDoPutAreaFrame, row) == 0x124);
    static_assert(offsetof(SearchiDoPutAreaFrame, column) == 0x128);
    static_assert(offsetof(SearchiDoPutAreaFrame, cells) == 0x12C);
    static_assert(offsetof(SearchiDoPutAreaFrame, cornerX) == 0x25F0);
    static_assert(offsetof(SearchiDoPutAreaFrame, cornerY) == 0x2600);
    static_assert(offsetof(SearchiDoPutAreaFrame, cornerZ) == 0x2610);
    // </view SearchiDoPutAreaFrame>

    // <view ReloadTextureFrame>
    // CTextureManager::ReloadTexture's stack frame (0x110 bytes): a texture block's textures loaded back to VRAM through the VIF1 packet (LoadImage for each texture's CLUT and its image and mip levels), each from a copy of its GS TEX0 register value whose base pointer moves on per mip level.
    struct ReloadTextureFrame
    {
        uint8_t gap000[0xBC];
        uint32_t packetStart; // + 0xBC: the packet's current on entry (the loads' size is measured from it for sceVif1PkReserve)
        uint32_t mipLevel; // + 0xC0: the image being loaded (0..3: the texture's images at its + 0x38, halved each level)
        uint8_t gap0C4[0xC];
        uint32_t texelBytes; // + 0xD0: the texture's bytes per texel (CTexture.kind; 4 for a pre-swizzled 8-bit texture, loaded as 32-bit texels at half its size)
        uint8_t gap0D4[0xC];
        uint32_t blockLoaded; // + 0xE0: the address of the block's CTextureBlock.loaded
        uint8_t gap0E4[0xC];
        uint32_t texels; // + 0xF0: the image's texels (width * height)
        uint8_t gap0F4[0x14];
        uint64_t tex0; // + 0x108: a copy of the texture's TEX0 (the GS register: its TBP0 in the low 14 bits, TBW at bit 14, PSM at bit 20, CBP at bit 37)
    };
    static_assert(sizeof(ReloadTextureFrame) == 0x110);
    static_assert(offsetof(ReloadTextureFrame, packetStart) == 0xBC);
    static_assert(offsetof(ReloadTextureFrame, mipLevel) == 0xC0);
    static_assert(offsetof(ReloadTextureFrame, texelBytes) == 0xD0);
    static_assert(offsetof(ReloadTextureFrame, blockLoaded) == 0xE0);
    static_assert(offsetof(ReloadTextureFrame, texels) == 0xF0);
    static_assert(offsetof(ReloadTextureFrame, tex0) == 0x108);
    // </view ReloadTextureFrame>

    // <view MakeMesWinTblFrame>
    // ClsMes::MakeMesWinTbl's stack frame (0x50 bytes): the pen laying a message's characters out in the window table (ClsMes::SetMesWinTbl takes its x and line as halves; MakeMesWinTbl_value moves it by reference).
    struct MakeMesWinTblFrame
    {
        uint8_t gap000[0x48];
        uint32_t penX; // + 0x48: the pen's x (back to 0 on a new line; moved by each character's, gaiji's and space's width)
        uint32_t penLine; // + 0x4C: the pen's line (one more for each new line)
    };
    static_assert(sizeof(MakeMesWinTblFrame) == 0x50);
    static_assert(offsetof(MakeMesWinTblFrame, penX) == 0x48);
    static_assert(offsetof(MakeMesWinTblFrame, penLine) == 0x4C);
    // </view MakeMesWinTblFrame>

    // <view NeedMesWinWHFrame>
    // ClsMes::NeedMesWinWH's stack frame (0x1B0 bytes): a message measured for its window, line by line (two sprintf'd number texts at + 0xA0 and + 0x120, counted by NeedMesWinWH_sub as a run of characters of a width).
    struct NeedMesWinWHFrame
    {
        uint8_t gap000[0x1A8];
        uint32_t lineChars; // + 0x1A8: the line's characters so far (the most of any line kept by the caller)
        uint32_t lineWidth; // + 0x1AC: the line's width so far (each character's cell width, or the message's extra width; the widest line kept by the caller)
    };
    static_assert(sizeof(NeedMesWinWHFrame) == 0x1B0);
    static_assert(offsetof(NeedMesWinWHFrame, lineChars) == 0x1A8);
    static_assert(offsetof(NeedMesWinWHFrame, lineWidth) == 0x1AC);
    // </view NeedMesWinWHFrame>

    // <view TeigiMdsLoadFrame>
    // TEIGIMdsLoad's stack frame (0x390 bytes): a dungeon map's definition file read entry by entry (TeigiEntry: a keyword and its values); the values kept here wait for the part or event they are stored into.
    struct TeigiMdsLoadFrame
    {
        uint8_t gap000[0xC0];
        uint32_t slot; // + 0xC0: the part's slot being filled (0..5: its words at + 0x640 and vectors at + 0x5A0, x10)
        uint8_t gap0C4[0xC];
        uint8_t waterRed; // + 0xD0: the water's red (the entry's 8th value, fptoui'd; CDungeonParts.waterR)
        uint8_t gap0D1[0xF];
        uint8_t waterGreen; // + 0xE0: the water's green (the 9th value; CDungeonParts.waterG)
        uint8_t gap0E1[0xF];
        uint8_t waterBlue; // + 0xF0: the water's blue (the 10th value; CDungeonParts.waterB)
        uint8_t gap0F1[0x1B];
        uint32_t event1Word20; // + 0x10C: the first event kind's CDungeonEvent.word20 (the entry's 4th value, fptosi'd)
        uint32_t event1Word28; // + 0x110: its CDungeonEvent.word28 (the 5th value)
        uint32_t event1Word24; // + 0x114: its CDungeonEvent.word24 (the 6th value)
        uint32_t event1Active; // + 0x118: its CDungeonEvent.active (the 7th value)
        uint32_t event2Word20; // + 0x11C: the second event kind's CDungeonEvent.word20 (the 4th value)
        uint32_t event2HitKind; // + 0x120: its CDungeonEvent.hitKind
        uint32_t event2Active; // + 0x124: its CDungeonEvent.active
        uint32_t event2Word38; // + 0x128: its CDungeonEvent.word38
        uint8_t gap12C[0x4];
    };
    static_assert(sizeof(TeigiMdsLoadFrame) == 0x130);
    static_assert(offsetof(TeigiMdsLoadFrame, slot) == 0xC0);
    static_assert(offsetof(TeigiMdsLoadFrame, waterRed) == 0xD0);
    static_assert(offsetof(TeigiMdsLoadFrame, waterGreen) == 0xE0);
    static_assert(offsetof(TeigiMdsLoadFrame, waterBlue) == 0xF0);
    static_assert(offsetof(TeigiMdsLoadFrame, event1Word20) == 0x10C);
    static_assert(offsetof(TeigiMdsLoadFrame, event1Word28) == 0x110);
    static_assert(offsetof(TeigiMdsLoadFrame, event1Word24) == 0x114);
    static_assert(offsetof(TeigiMdsLoadFrame, event1Active) == 0x118);
    static_assert(offsetof(TeigiMdsLoadFrame, event2Word20) == 0x11C);
    static_assert(offsetof(TeigiMdsLoadFrame, event2HitKind) == 0x120);
    static_assert(offsetof(TeigiMdsLoadFrame, event2Active) == 0x124);
    static_assert(offsetof(TeigiMdsLoadFrame, event2Word38) == 0x128);
    // </view TeigiMdsLoadFrame>

    // <view DrawWeaponStatusTagFrame>
    // DrawWeaponStatusTag's stack frame (0x1C0 bytes): a weapon's status tag (its WHP and its gauge, its level and experience, its numbers drawn digit by digit from a pen that starts at the tag's x and y).
    struct DrawWeaponStatusTagFrame
    {
        uint8_t gap000[0xB4];
        uint32_t whp; // + 0xB4: the weapon's WHP shown (WeaponHave.whp rounded up)
        uint8_t gap0B8[0x8];
        uint32_t penX; // + 0xC0: the numbers' pen x (the tag's x + 0x4B; the 16 bytes from + 0xC0 start as a copy of the table at 0x293090)
        uint32_t penY; // + 0xC4: the numbers' pen y (the tag's y + 0x30)
        uint32_t digitStepX; // + 0xC8: a digit's step in x (from the table)
        uint32_t digitStepY; // + 0xCC: a digit's step in y (from the table)
        uint8_t gap0D0[0xEC];
        uint16_t whpNow; // + 0x1BC: the WHP's value (half; the gauge's)
        uint16_t whpMax; // + 0x1BE: the WHP's maximum (WeaponHave.maxWhp; half)
    };
    static_assert(sizeof(DrawWeaponStatusTagFrame) == 0x1C0);
    static_assert(offsetof(DrawWeaponStatusTagFrame, whp) == 0xB4);
    static_assert(offsetof(DrawWeaponStatusTagFrame, penX) == 0xC0);
    static_assert(offsetof(DrawWeaponStatusTagFrame, penY) == 0xC4);
    static_assert(offsetof(DrawWeaponStatusTagFrame, digitStepX) == 0xC8);
    static_assert(offsetof(DrawWeaponStatusTagFrame, digitStepY) == 0xCC);
    static_assert(offsetof(DrawWeaponStatusTagFrame, whpNow) == 0x1BC);
    static_assert(offsetof(DrawWeaponStatusTagFrame, whpMax) == 0x1BE);
    // </view DrawWeaponStatusTagFrame>

    // <view ItemMenuMainKeyFrame>
    // ItemMenuMainKey's stack frame (0x220 bytes): the item menu's input, with the menu's mode, board cursor, character and item category kept on entry (a change of any plays the cursor sound at the end).
    struct ItemMenuMainKeyFrame
    {
        uint8_t gap000[0xB0];
        uint32_t oldMode; // + 0xB0: the menu's mode on entry (ItemMenuMode.mode)
        uint8_t gap0B4[0xC];
        uint32_t oldBoardCursor; // + 0xC0: the board cursor on entry (ItemMenuMode.boardCursor)
        uint8_t gap0C4[0xC];
        uint32_t oldChara; // + 0xD0: the character on entry (ItemMenuMode.chara)
        uint8_t gap0D4[0xC];
        uint32_t oldItemCategory; // + 0xE0: the item category on entry (ItemMenuMode.itemCategory)
        uint8_t gap0E4[0xC];
        uint32_t boardCursor; // + 0xF0: the board cursor of the item being moved
        uint8_t gap0F4[0x18];
        uint32_t itemData; // + 0x10C: the item's data (GetItemData: a UseItemData)
        uint32_t boardSlotValue; // + 0x110: the board cursor's slot's half at + 0xDC of the menu's items (world().menuItems)
        uint8_t gap114[0xE4];
        uint64_t gpConstant; // + 0x1F8: a doubleword copied from gp - 0x7768
        uint8_t gap200[0x10];
        uint32_t modeMaxNum; // + 0x210: GetNowModeMaxNum's count (its out argument)
        uint8_t gap214[0x4];
        uint32_t msgArg2; // + 0x218: the message's second value (GetAttachVolumeForMsg; GetNowEquipWeaponDataForMsg's second out argument)
        uint32_t msgArg1; // + 0x21C: the message's first value (GetWeaponMsgNo2; GetNowEquipWeaponDataForMsg's first out argument)
    };
    static_assert(sizeof(ItemMenuMainKeyFrame) == 0x220);
    static_assert(offsetof(ItemMenuMainKeyFrame, oldMode) == 0xB0);
    static_assert(offsetof(ItemMenuMainKeyFrame, oldBoardCursor) == 0xC0);
    static_assert(offsetof(ItemMenuMainKeyFrame, oldChara) == 0xD0);
    static_assert(offsetof(ItemMenuMainKeyFrame, oldItemCategory) == 0xE0);
    static_assert(offsetof(ItemMenuMainKeyFrame, boardCursor) == 0xF0);
    static_assert(offsetof(ItemMenuMainKeyFrame, itemData) == 0x10C);
    static_assert(offsetof(ItemMenuMainKeyFrame, boardSlotValue) == 0x110);
    static_assert(offsetof(ItemMenuMainKeyFrame, gpConstant) == 0x1F8);
    static_assert(offsetof(ItemMenuMainKeyFrame, modeMaxNum) == 0x210);
    static_assert(offsetof(ItemMenuMainKeyFrame, msgArg2) == 0x218);
    static_assert(offsetof(ItemMenuMainKeyFrame, msgArg1) == 0x21C);
    // </view ItemMenuMainKeyFrame>

    // <view CheckDmgFrame>
    // CMonstorUnit::CheckDmg's stack frame (0x210 bytes): the current monster's damage checks, one weapon hit (collision entry, 0xA0 bytes at world().dunCollision) after another.
    struct CheckDmgFrame
    {
        uint8_t gap000[0xB0];
        uint32_t hit; // + 0xB0: the hit being checked (0..15: the monster's per-hit words at + 0x5450 of its unit's 0x510-byte work; stored to MonsterUnitWork.word500)
        uint8_t gap0B4[0xC];
        uint32_t dmgEffect; // + 0xC0: the damage effect's entry (0x1EC4740 + world().monDmgKind * 0x20: its vector copied, + 0x18 set, + 0x14 cleared)
        uint8_t gap0C4[0xC];
        uint32_t collision; // + 0xD0: the hit's collision entry (world().dunCollision + entry * 0xA0)
        uint8_t gap0D4[0xC];
        uint32_t collisionFlags; // + 0xE0: the entry's flags (its + 0x50: 0x100, 0x200 and 0x800 tested)
        uint8_t gap0E4[0xC];
        uint32_t unit; // + 0xF0: the current unit (CMonstorUnit.currentUnit)
        uint8_t gap0F4[0xC];
        uint32_t dunStatus; // + 0x100: the dungeon's status (world().dunStatus)
        uint8_t gap104[0xC];
    };
    static_assert(sizeof(CheckDmgFrame) == 0x110);
    static_assert(offsetof(CheckDmgFrame, hit) == 0xB0);
    static_assert(offsetof(CheckDmgFrame, dmgEffect) == 0xC0);
    static_assert(offsetof(CheckDmgFrame, collision) == 0xD0);
    static_assert(offsetof(CheckDmgFrame, collisionFlags) == 0xE0);
    static_assert(offsetof(CheckDmgFrame, unit) == 0xF0);
    static_assert(offsetof(CheckDmgFrame, dunStatus) == 0x100);
    // </view CheckDmgFrame>

    // <view LoadObjectPartsFrame>
    // LoadObjectParts's stack frame (0xC00 bytes): the town's object parts set up and their PTS files loaded (LoadPTS gets the edit map info's tables), from a table of 0x24-byte entries on the stack.
    struct LoadObjectPartsFrame
    {
        uint8_t gap000[0xA0];
        uint32_t objAnimes; // + 0xA0: the map info's object animations (world().editMapList + 0x1A260: EditMapInfo.objAnimes)
        uint8_t gap0A4[0xC];
        uint32_t partsEffects; // + 0xB0: its parts' effects (+ 0x20660: EditMapInfo.partsEffects)
        uint8_t gap0B4[0xC];
        uint32_t objTimers; // + 0xC0: its object timers (+ 0x22260: EditMapInfo.objTimers)
        uint8_t gap0C4[0xC];
        uint32_t eventPoints; // + 0xD0: its event points (+ 0x23260: EditMapInfo.eventPoints)
        uint8_t gap0D4[0xC];
        uint32_t parentParts; // + 0xE0: the part's parent (its entry's word at + 0x320: LoadPTS's last argument)
        uint8_t gap0E4[0xC];
        uint32_t hasPts; // + 0xF0: 1 once SearchPTS found the part's PTS
        uint8_t gap0F4[0x14];
        uint32_t partsNo; // + 0x108: the part's number (CMapParts.partsNo)
        uint32_t index; // + 0x10C: the part's index (CMapParts.index)
        uint32_t entryOffset; // + 0x110: the entry's offset in the table (entry * 0x24)
        uint8_t gap114[0xC];
    };
    static_assert(sizeof(LoadObjectPartsFrame) == 0x120);
    static_assert(offsetof(LoadObjectPartsFrame, objAnimes) == 0xA0);
    static_assert(offsetof(LoadObjectPartsFrame, partsEffects) == 0xB0);
    static_assert(offsetof(LoadObjectPartsFrame, objTimers) == 0xC0);
    static_assert(offsetof(LoadObjectPartsFrame, eventPoints) == 0xD0);
    static_assert(offsetof(LoadObjectPartsFrame, parentParts) == 0xE0);
    static_assert(offsetof(LoadObjectPartsFrame, hasPts) == 0xF0);
    static_assert(offsetof(LoadObjectPartsFrame, partsNo) == 0x108);
    static_assert(offsetof(LoadObjectPartsFrame, index) == 0x10C);
    static_assert(offsetof(LoadObjectPartsFrame, entryOffset) == 0x110);
    // </view LoadObjectPartsFrame>

    // <view OpBInitProcessFrame>
    // OpB_InitProcess's stack frame (0xE10 bytes): the opening's texture list (24 entries copied from 0x1DD6A20, the 6th to the 22nd pointed at their files in the read buffer's pack by GetPackFile) for CTextureManager::LoadTextureBlock.
    struct OpBInitProcessFrame
    {
        uint8_t gap000[0x80];
        TextureFileEntry textures[24]; // + 0x80: the texture list (LOADTEXTURE_INFO2)
    };
    static_assert(sizeof(OpBInitProcessFrame) == 0x1A0);
    static_assert(offsetof(OpBInitProcessFrame, textures) == 0x80);
    // </view OpBInitProcessFrame>

    // <view OpeningLoadTextureFrame>
    // The opening's LoadTexture stack frame (0x180 bytes): its texture list (30 entries, 0x168 bytes copied from 0x1DD6280; the 5th on pointed at their files in the loaded pack by GetPackFile) for CTextureManager::LoadTextureBlock.
    struct OpeningLoadTextureFrame
    {
        uint8_t gap000[0x10];
        TextureFileEntry textures[30]; // + 0x10: the texture list (LOADTEXTURE_INFO2)
        uint8_t gap178[0x8];
    };
    static_assert(sizeof(OpeningLoadTextureFrame) == 0x180);
    static_assert(offsetof(OpeningLoadTextureFrame, textures) == 0x10);
    // </view OpeningLoadTextureFrame>

    // <view FrameDrawVu1Frame>
    // CFrameVu1::DrawVu1(unsigned int *, RenderInfo *)'s stack frame (0x2F0 bytes): the shadow box's eight corners (ShadowClipBox) and their projected bounds, the light's colour added to the ambient, and the three GS registers (TEST, ZBUF, ALPHA) built from the frame's attributes for SetGsReg3.
    struct FrameDrawVu1Frame
    {
        uint8_t gap000[0x1E0];
        FVector clipBox[8]; // + 0x1E0: the shadow box's corners (ShadowClipBox, then ApplyMatrixN)
        uint8_t gap260[0x40];
        FVector clipMax; // + 0x2A0: the projected corners' greatest x, y
        FVector clipMin; // + 0x2B0: the projected corners' least x, y
        uint32_t lightR; // + 0x2C0: light 0's red (float), scaled into the ambient
        uint32_t lightG; // + 0x2C4: light 0's green (float)
        uint32_t lightB; // + 0x2C8: light 0's blue (float)
        uint8_t gap2CC[0xC];
        GsTestFields test; // + 0x2D8: the TEST register (the alpha reference, the depth test)
        GsZbufFields zbuf; // + 0x2E0: the ZBUF register (its write mask)
        GsAlphaFields alpha; // + 0x2E8: the ALPHA register (the blend)
    };
    static_assert(sizeof(FrameDrawVu1Frame) == 0x2F0);
    static_assert(offsetof(FrameDrawVu1Frame, clipBox) == 0x1E0);
    static_assert(offsetof(FrameDrawVu1Frame, clipMax) == 0x2A0);
    static_assert(offsetof(FrameDrawVu1Frame, clipMin) == 0x2B0);
    static_assert(offsetof(FrameDrawVu1Frame, lightR) == 0x2C0);
    static_assert(offsetof(FrameDrawVu1Frame, lightG) == 0x2C4);
    static_assert(offsetof(FrameDrawVu1Frame, lightB) == 0x2C8);
    static_assert(offsetof(FrameDrawVu1Frame, test) == 0x2D8);
    static_assert(offsetof(FrameDrawVu1Frame, zbuf) == 0x2E0);
    static_assert(offsetof(FrameDrawVu1Frame, alpha) == 0x2E8);
    // </view FrameDrawVu1Frame>

    // <view DungeonDrawMapFrame>
    // CDungeonMap::DrawMap(CCameraFollow *, CFrameVu1 *)'s stack frame (0x260 bytes): the camera's position and direction, the nearest special cell (parts 0x41 and 0x4B), the ambient faded with the distance, and the four corners of each of the dungeon's map markers turned and projected.
    struct DungeonDrawMapFrame
    {
        uint8_t gap000[0xD0];
        uint32_t markers; // + 0xD0: the dungeon's map markers (0x279D50[dungeon]: 0x18-byte entries)
        uint8_t gap0D4[0xC];
        uint32_t nearestPart; // + 0xE0: the nearest special cell's part (0x41, 0x4B)
        uint8_t gap0E4[0xC];
        uint32_t markerDrawn; // + 0xF0: set once a marker is drawn
        uint8_t gap0F4[0xC];
        uint32_t turnsAddr; // + 0x100: the address of the turn count the cell's part copies
        uint8_t gap104[0xC];
        uint32_t cornerOffset; // + 0x110: the current corner's offset (corner * 0x10)
        uint8_t gap114[0xC];
        FVector cameraPos; // + 0x120: the camera's position (CCamera::GetPos)
        uint8_t gap130[0x10];
        FVector cameraRef; // + 0x140: the camera's reference point (CCamera::GetRef)
        uint8_t gap150[0x20];
        FVector nearestPos; // + 0x170: the nearest special cell's position
        FVector distance; // + 0x180: the vector whose length DistVector takes
        FVector ambient; // + 0x190: the ambient (MGGetAmbient: r, g, b, a), its alpha faded with the distance
        FVector savedAmbient; // + 0x1A0: the ambient put back after the cell's parts are drawn
        FVector corners[4]; // + 0x1B0: a marker's corners, turned about its position
        FVector screenCorners[4]; // + 0x1F0: the corners projected (MGRotTransPers)
        uint32_t cornerX[4]; // + 0x230: the marker's corners' x (floats, the 0x18-byte entry's scaled by 10)
        uint32_t cornerZ[4]; // + 0x240: the marker's corners' z
    };
    static_assert(sizeof(DungeonDrawMapFrame) == 0x250);
    static_assert(offsetof(DungeonDrawMapFrame, markers) == 0xD0);
    static_assert(offsetof(DungeonDrawMapFrame, nearestPart) == 0xE0);
    static_assert(offsetof(DungeonDrawMapFrame, markerDrawn) == 0xF0);
    static_assert(offsetof(DungeonDrawMapFrame, turnsAddr) == 0x100);
    static_assert(offsetof(DungeonDrawMapFrame, cornerOffset) == 0x110);
    static_assert(offsetof(DungeonDrawMapFrame, cameraPos) == 0x120);
    static_assert(offsetof(DungeonDrawMapFrame, cameraRef) == 0x140);
    static_assert(offsetof(DungeonDrawMapFrame, nearestPos) == 0x170);
    static_assert(offsetof(DungeonDrawMapFrame, distance) == 0x180);
    static_assert(offsetof(DungeonDrawMapFrame, ambient) == 0x190);
    static_assert(offsetof(DungeonDrawMapFrame, savedAmbient) == 0x1A0);
    static_assert(offsetof(DungeonDrawMapFrame, corners) == 0x1B0);
    static_assert(offsetof(DungeonDrawMapFrame, screenCorners) == 0x1F0);
    static_assert(offsetof(DungeonDrawMapFrame, cornerX) == 0x230);
    static_assert(offsetof(DungeonDrawMapFrame, cornerZ) == 0x240);
    // </view DungeonDrawMapFrame>

    // <view DepthOfFieldFrame>
    // DepthOfField(float *, int, int, int)'s stack frame (0x1C0 bytes): the frame buffer shrunk into a texture and back, four points around the focus (copied from 0x266930, their z set from the focus) projected for their depths, and the GS registers of the blur's sprites.
    struct DepthOfFieldFrame
    {
        uint8_t gap000[0xC0];
        uint32_t focusPoint; // + 0xC0: the third argument: which of the four points' depth the blur keeps
        uint8_t gap0C4[0x1C];
        FVector points[4]; // + 0xE0: the four points (the view matrix applied, z divided by w)
    };
    static_assert(sizeof(DepthOfFieldFrame) == 0x120);
    static_assert(offsetof(DepthOfFieldFrame, focusPoint) == 0xC0);
    static_assert(offsetof(DepthOfFieldFrame, points) == 0xE0);
    // </view DepthOfFieldFrame>

    // <view SetRiverPartsFrame>
    // CEditArea::SetRiverParts(int x, int y)'s stack frame: whether each of the cell's four neighbours carries a river (its GetPartsExtra 2, 3 or 5), which picks the river part laid there.
    struct SetRiverPartsFrame
    {
        uint8_t gap000[0x70];
        uint32_t linked[4]; // + 0x70: the neighbours above (y - 1), right (x + 1), below (y + 1) and left (x - 1): 1 for a river
    };
    static_assert(sizeof(SetRiverPartsFrame) == 0x80);
    static_assert(offsetof(SetRiverPartsFrame, linked) == 0x70);
    // </view SetRiverPartsFrame>

    // <view SetRoadPartsFrame>
    // CEditArea::SetRoadParts(int x, int y)'s stack frame: whether each of the cell's four neighbours carries a road (its GetPartsExtra 1), which picks the road part laid there.
    struct SetRoadPartsFrame
    {
        uint8_t gap000[0x60];
        uint32_t linked[4]; // + 0x60: the neighbours above, right, below and left: 1 for a road
    };
    static_assert(sizeof(SetRoadPartsFrame) == 0x70);
    static_assert(offsetof(SetRoadPartsFrame, linked) == 0x60);
    // </view SetRoadPartsFrame>

    // <view UnitRotationFrame>
    // unitRotation(CFrameVu1 *, float)'s stack frame: the frame's rotation (CFrame::GetRotation), its y turned toward the angle given by the shortest way.
    struct UnitRotationFrame
    {
        uint8_t gap000[0x40];
        FVector rotation; // + 0x40: the frame's rotation (x, y, z in radians)
    };
    static_assert(sizeof(UnitRotationFrame) == 0x50);
    static_assert(offsetof(UnitRotationFrame, rotation) == 0x40);
    // </view UnitRotationFrame>

    // <view OpCInitProcess5Frame>
    // OpC_InitProcess5's stack frame: the scene's texture list (15 entries copied from 0x1DD7E70, its first entries pointed at their files in the pack) for CTextureManager::LoadTextureBlock, loaded twice over.
    struct OpCInitProcess5Frame
    {
        uint8_t gap000[0x70];
        TextureFileEntry textures[15]; // + 0x70: the texture list (LOADTEXTURE_INFO2)
        uint8_t gap124[0xC];
    };
    static_assert(sizeof(OpCInitProcess5Frame) == 0x130);
    static_assert(offsetof(OpCInitProcess5Frame, textures) == 0x70);
    // </view OpCInitProcess5Frame>

    // <view TitleInitProcAFrame>
    // The title's InitProcA stack frame: its texture list (12 entries copied from 0x1DDB190, pointed at their files in the read buffer's pack) for CTextureManager::LoadTextureBlock, and the five characters' pack names (copied from 0x1DDB220) handed to CCharacter::LoadPackData.
    struct TitleInitProcAFrame
    {
        uint8_t gap000[0x60];
        TextureFileEntry textures[12]; // + 0x60: the texture list (LOADTEXTURE_INFO2)
        uint32_t packNames[5]; // + 0xF0: the characters' pack file names (char *)
        uint8_t gap104[0xC];
    };
    static_assert(sizeof(TitleInitProcAFrame) == 0x110);
    static_assert(offsetof(TitleInitProcAFrame, textures) == 0x60);
    static_assert(offsetof(TitleInitProcAFrame, packNames) == 0xF0);
    // </view TitleInitProcAFrame>

    // <view LoadSoundFileFromPackFrame>
    // CSound::LoadSoundFileFromPack(char *, unsigned int *)'s stack frame: the sizes GetPackFile gives back for the list file and the files it names, and the line separators strtok splits the list with.
    struct LoadSoundFileFromPackFrame
    {
        uint8_t gap000[0x44];
        uint32_t size; // + 0x44: the last file's size (GetPackFile's int *size; the .hd's for a bank)
        uint32_t bodySize; // + 0x48: a bank's .bd size
        uint16_t separators; // + 0x4C: strtok's separators (a 2-byte string from the small data)
        uint8_t gap04E[0x2];
    };
    static_assert(sizeof(LoadSoundFileFromPackFrame) == 0x50);
    static_assert(offsetof(LoadSoundFileFromPackFrame, size) == 0x44);
    static_assert(offsetof(LoadSoundFileFromPackFrame, bodySize) == 0x48);
    static_assert(offsetof(LoadSoundFileFromPackFrame, separators) == 0x4C);
    // </view LoadSoundFileFromPackFrame>

    // <view CheckHitFrame>
    // CheckHit(CCPoly *, int, float *, float *, float *, int, int)'s stack frame: the segment's and each polygon's bounding boxes (VectorMaxMin) for the quick rejection, then the hit point on the polygon and its distance to the segment's start, the nearest kept.
    struct CheckHitFrame
    {
        uint8_t gap000[0xC0];
        FVector hitPoint; // + 0xC0: the segment's crossing of the polygon (IntersectionPoint_line_poly3)
        FVector toHit; // + 0xD0: the segment's start less the hit point (its length compared)
        FVector polyMin; // + 0xE0: the polygon's least corner
        FVector polyMax; // + 0xF0: the polygon's greatest corner
        FVector segmentMax; // + 0x100: the segment's greatest corner
        FVector segmentMin; // + 0x110: the segment's least corner
        FVector edge; // + 0x120: a difference of two of the polygon's points (sceVu0SubVector), dotted with the normal
    };
    static_assert(sizeof(CheckHitFrame) == 0x130);
    static_assert(offsetof(CheckHitFrame, hitPoint) == 0xC0);
    static_assert(offsetof(CheckHitFrame, toHit) == 0xD0);
    static_assert(offsetof(CheckHitFrame, polyMin) == 0xE0);
    static_assert(offsetof(CheckHitFrame, polyMax) == 0xF0);
    static_assert(offsetof(CheckHitFrame, segmentMax) == 0x100);
    static_assert(offsetof(CheckHitFrame, segmentMin) == 0x110);
    static_assert(offsetof(CheckHitFrame, edge) == 0x120);
    // </view CheckHitFrame>

    // <view ScissiorFrame>
    // scissior(float (*)[4], float (*)[4], float (*)[4], float z)'s stack frame: the z of the two triangles' three corners less the cutting plane's z (their signs counted, the products locating the crossings).
    struct ScissiorFrame
    {
        uint8_t gap000[0xF0];
        uint32_t depthA[3]; // + 0xF0: the second argument's corners' z less the plane's (floats)
        uint8_t gap0FC[0x4];
        uint32_t depthB[3]; // + 0x100: the third argument's corners' z less the plane's (floats)
        uint8_t gap10C[0x4];
    };
    static_assert(sizeof(ScissiorFrame) == 0x110);
    static_assert(offsetof(ScissiorFrame, depthA) == 0xF0);
    static_assert(offsetof(ScissiorFrame, depthB) == 0x100);
    // </view ScissiorFrame>

    // <view DngComStatusFrame>
    // DngComStatus(int, int, int, int)'s stack frame (the main menu's character status): the HP and the weapon's WHP with their maxima (floats, a maximum under 1 taken as 32) drawn as gauges, two by two.
    struct DngComStatusFrame
    {
        uint8_t gap000[0xC0];
        uint32_t gaugeY; // + 0xC0: the gauge's texture row (0x50, then 0x10 further for the next)
        uint8_t gap0C4[0xC];
        uint32_t pairOffset; // + 0xD0: the gauge's offset in the pairs (gauge * 8)
        uint8_t gap0D4[0x2C];
        uint32_t gauges[4]; // + 0x100: the HP, its maximum, the WHP, its maximum (floats)
    };
    static_assert(sizeof(DngComStatusFrame) == 0x110);
    static_assert(offsetof(DngComStatusFrame, gaugeY) == 0xC0);
    static_assert(offsetof(DngComStatusFrame, pairOffset) == 0xD0);
    static_assert(offsetof(DngComStatusFrame, gauges) == 0x100);
    // </view DngComStatusFrame>

    // <view WeaponLevelUpDrawMesFrame>
    // CWeaponLevelUp::DrawMes's stack frame: the message's text variable and number for the level-up message picked by the stat that rose (each pair cleared from the small data first), compared with the shown message's to rebuild it only on a change.
    struct WeaponLevelUpDrawMesFrame
    {
        uint8_t gap000[0x30];
        uint32_t textVar; // + 0x30: the message's text variable (an item's message + 0x64, a stat's name ...)
        uint8_t gap034[0x4];
        uint32_t number; // + 0x38: the message's number (the new level, the stat's value)
        uint8_t gap03C[0x4];
    };
    static_assert(sizeof(WeaponLevelUpDrawMesFrame) == 0x40);
    static_assert(offsetof(WeaponLevelUpDrawMesFrame, textVar) == 0x30);
    static_assert(offsetof(WeaponLevelUpDrawMesFrame, number) == 0x38);
    // </view WeaponLevelUpDrawMesFrame>

    // <view CharacterStepFrame>
    // CCharacter::Step's stack frame: GetMotionParam's answers for the character's motion (its index in its slot, the slot holding it) and the character's position (its virtual slot 0xA4) for the footstep sounds.
    struct CharacterStepFrame
    {
        uint8_t gap000[0x40];
        FVector position; // + 0x40: the character's position (SndPlayFootSound's float *)
        uint8_t gap050[0x8];
        uint32_t motionIndex; // + 0x58: the motion's number less its slot's first (GetMotionParam's int *offset; -1 before): its index in the slot's motion infos
        uint32_t motionSlot; // + 0x5C: the motion slot whose window holds the frame (GetMotionParam's int *index)
    };
    static_assert(sizeof(CharacterStepFrame) == 0x60);
    static_assert(offsetof(CharacterStepFrame, position) == 0x40);
    static_assert(offsetof(CharacterStepFrame, motionIndex) == 0x58);
    static_assert(offsetof(CharacterStepFrame, motionSlot) == 0x5C);
    // </view CharacterStepFrame>

    // <view EditAreaClipFrame>
    // CEditGround::EditAreaClip(CCamera *, float)'s stack frame: the camera's position, reference point and view direction (the reference moved along the flattened direction), and each edit area's box (from its offset, width, height and altitude) tested against the view (MGClipBox) and by its centre's side of the camera.
    struct EditAreaClipFrame
    {
        uint8_t gap000[0x90];
        FVector box[2]; // + 0x90: the area's box: its least and greatest corners (MGClipBox's float (*)[4])
        FVector cameraPos; // + 0xB0: the camera's position (CCamera::GetPos)
        FVector cameraRef; // + 0xC0: the camera's reference point (CCamera::GetRef), moved
        FVector viewDir; // + 0xD0: the reference less the position
        FVector flatDir; // + 0xE0: the view direction with y cleared, normalised and scaled
        uint8_t gap0F0[0x20];
        FVector toCenter; // + 0x110: the box's centre less the camera's position (dotted with the view direction)
        FVector center; // + 0x120: the box's centre (its corners' sum halved)
    };
    static_assert(sizeof(EditAreaClipFrame) == 0x130);
    static_assert(offsetof(EditAreaClipFrame, box) == 0x90);
    static_assert(offsetof(EditAreaClipFrame, cameraPos) == 0xB0);
    static_assert(offsetof(EditAreaClipFrame, cameraRef) == 0xC0);
    static_assert(offsetof(EditAreaClipFrame, viewDir) == 0xD0);
    static_assert(offsetof(EditAreaClipFrame, flatDir) == 0xE0);
    static_assert(offsetof(EditAreaClipFrame, toCenter) == 0x110);
    static_assert(offsetof(EditAreaClipFrame, center) == 0x120);
    // </view EditAreaClipFrame>

    // <view ItemShopKey2Frame>
    // ItemShopKey2's stack frame (the item shop's buy and sell keys): three MENU_ITEMDATA records (0xF8 bytes: an item's count, or a weapon's or an attachment's record): the icon's to fly (ShopIconMove::IconMoveTarSet), the shop good's and the bag good's for a swap (both cleared together, 0x1F0 bytes); and the goods' kinds (WhatIsKindofItem) handed to GetBoardSpace.
    struct ItemShopKey2Frame
    {
        uint8_t gap000[0xA0];
        uint32_t iconData[62]; // + 0xA0: the flying icon's MENU_ITEMDATA (IconMoveTarSet's MENU_ITEMDATA *): an item's count first
        uint8_t gap198[0x8];
        uint32_t shopData[62]; // + 0x1A0: the shop good's MENU_ITEMDATA (its count, or its weapon's or attachment's record copied)
        uint32_t bagData[62]; // + 0x298: the bag good's MENU_ITEMDATA (its count, or its weapon's or attachment's record copied)
        uint8_t gap390[0x4];
        uint32_t buyKind; // + 0x394: the bought good's kind (WhatIsKindofItem; GetBoardSpace's int *)
        uint32_t sellKind; // + 0x398: the sold good's board kind (GetBoardSpace's int *)
        uint32_t swapKind; // + 0x39C: the swapped good's kind (WhatIsKindofItem; GetBoardSpace's int *, PersonalRetMax's argument)
    };
    static_assert(sizeof(ItemShopKey2Frame) == 0x3A0);
    static_assert(offsetof(ItemShopKey2Frame, iconData) == 0xA0);
    static_assert(offsetof(ItemShopKey2Frame, shopData) == 0x1A0);
    static_assert(offsetof(ItemShopKey2Frame, bagData) == 0x298);
    static_assert(offsetof(ItemShopKey2Frame, buyKind) == 0x394);
    static_assert(offsetof(ItemShopKey2Frame, sellKind) == 0x398);
    static_assert(offsetof(ItemShopKey2Frame, swapKind) == 0x39C);
    // </view ItemShopKey2Frame>

    // <view EffectDrawFrame>
    // CEffect::Draw's stack frame: a flat effect's four world corners (its position, widened by half its width and height) put through MGRotTransPers to four screen corners, or a billboard's two screen corners (MGRotTransPers3DSprite); the GS ZBUF and ALPHA it sets; its texture rectangle and colour for set3DSprite.
    struct EffectDrawFrame
    {
        uint8_t gap000[0x40];
        IntVector spriteMin; // + 0x40: the billboard's first screen corner (MGRotTransPers3DSprite's int *)
        uint8_t gap04C[0x4];
        IntVector spriteMax; // + 0x50: the billboard's second screen corner (MGRotTransPers3DSprite's int *)
        uint8_t gap05C[0x4];
        IntVector corner0; // + 0x60: the flat effect's first screen corner (MGRotTransPers' int *; set3DSprite's)
        uint8_t gap06C[0x4];
        IntVector corner1; // + 0x70: the second screen corner
        uint8_t gap07C[0x4];
        IntVector corner2; // + 0x80: the third screen corner
        uint8_t gap08C[0x4];
        IntVector corner3; // + 0x90: the fourth screen corner
        uint8_t gap09C[0x4];
        FVector worldCorners[4]; // + 0xA0: the flat effect's corners in the world (its position less / plus half its width and height)
        IntRect texRect; // + 0xE0: the texture's rectangle (set3DSprite's CRect<i> &)
        uint8_t gap0F0[0x8];
        GsZbufFields zbuf; // + 0xF8: the GS ZBUF (MGSetGsZBUF's)
        GsAlphaFields alpha; // + 0x100: the GS ALPHA (MGSetGsALPHA's)
        uint8_t gap108[0x4];
        SpriteRgba color; // + 0x10C: the sprite's colour (the small data's default, alpha 128 x the effect's)
    };
    static_assert(sizeof(EffectDrawFrame) == 0x110);
    static_assert(offsetof(EffectDrawFrame, spriteMin) == 0x40);
    static_assert(offsetof(EffectDrawFrame, spriteMax) == 0x50);
    static_assert(offsetof(EffectDrawFrame, corner0) == 0x60);
    static_assert(offsetof(EffectDrawFrame, corner1) == 0x70);
    static_assert(offsetof(EffectDrawFrame, corner2) == 0x80);
    static_assert(offsetof(EffectDrawFrame, corner3) == 0x90);
    static_assert(offsetof(EffectDrawFrame, worldCorners) == 0xA0);
    static_assert(offsetof(EffectDrawFrame, texRect) == 0xE0);
    static_assert(offsetof(EffectDrawFrame, zbuf) == 0xF8);
    static_assert(offsetof(EffectDrawFrame, alpha) == 0x100);
    static_assert(offsetof(EffectDrawFrame, color) == 0x10C);
    // </view EffectDrawFrame>

    // <view ShotEffectStepFrame>
    // CSHOT_EFFECT::Step's stack frame (each live shot's step): the shot character's position twice (its virtual getPositionPtr): the segment checkCollision tests, the end moved by the shot's step; the player's place and the flattened direction to it, normalised into the collision entry; the addresses and the collision kept across the calls.
    struct ShotEffectStepFrame
    {
        uint8_t gap000[0xBC];
        uint32_t hit; // + 0xBC: checkCollision's result (0 before)
        uint32_t collisionA; // + 0xC0: the dungeon collision (dunCollision), kept across sceVu0Normalize
        uint8_t gap0C4[0xC];
        uint32_t collisionB; // + 0xD0: the dungeon collision, kept across sceVu0Normalize (the other path)
        uint8_t gap0D4[0xC];
        uint32_t shotOffset; // + 0xE0: the shot's index x 2 (its offset in the int16 tables)
        uint8_t gap0E4[0xC];
        uint32_t keyDataAddr; // + 0xF0: the address of the shot character's keyData (+ 0x1504)
        uint8_t gap0F4[0xC];
        uint32_t hitFlagAddr; // + 0x100: the address of the shot's hit byte (its signed byte above 0: skipped)
        uint8_t gap104[0xC];
        FVector from; // + 0x110: the shot's position (getPositionPtr): checkCollision's segment start
        FVector to; // + 0x120: the shot's position again, its step added: checkCollision's segment end
        FVector playerPos; // + 0x130: the player's place (copied from 0x1EA1D30)
        FVector toPlayer; // + 0x140: the player's place less the segment's end, y 0, w 1, normalised
        FVector direction; // + 0x150: toPlayer normalised again, scaled into the collision entry's + 0x20
        FVector shotDir; // + 0x160: the shot's own direction normalised (the other path)
    };
    static_assert(sizeof(ShotEffectStepFrame) == 0x170);
    static_assert(offsetof(ShotEffectStepFrame, hit) == 0xBC);
    static_assert(offsetof(ShotEffectStepFrame, collisionA) == 0xC0);
    static_assert(offsetof(ShotEffectStepFrame, collisionB) == 0xD0);
    static_assert(offsetof(ShotEffectStepFrame, shotOffset) == 0xE0);
    static_assert(offsetof(ShotEffectStepFrame, keyDataAddr) == 0xF0);
    static_assert(offsetof(ShotEffectStepFrame, hitFlagAddr) == 0x100);
    static_assert(offsetof(ShotEffectStepFrame, from) == 0x110);
    static_assert(offsetof(ShotEffectStepFrame, to) == 0x120);
    static_assert(offsetof(ShotEffectStepFrame, playerPos) == 0x130);
    static_assert(offsetof(ShotEffectStepFrame, toPlayer) == 0x140);
    static_assert(offsetof(ShotEffectStepFrame, direction) == 0x150);
    static_assert(offsetof(ShotEffectStepFrame, shotDir) == 0x160);
    // </view ShotEffectStepFrame>

    // <view ClothInitializeMdtFrame>
    // CCloth::Initialize(MDT_HEADER *, CDataAlloc2<1> *)'s stack frame: the MDT's tables' addresses (vertices, normals, records; the polygon list after its 0x10-byte head and its count), and the cloth point being set (its vertex number) with the number of polygon references found for it.
    struct ClothInitializeMdtFrame
    {
        uint8_t gap000[0xA0];
        uint32_t vertices; // + 0xA0: the MDT's vertex table (header + vertexOffset): 16 bytes a vertex
        uint8_t gap0A4[0xC];
        uint32_t vectors; // + 0xB0: the MDT's vector table (header + vectorTableOffset): 16 bytes a vector
        uint8_t gap0B4[0xC];
        uint32_t records; // + 0xC0: the MDT's record table (header + recordTableOffset): 0x60 bytes a record
        uint8_t gap0C4[0x18];
        uint32_t polygons; // + 0xDC: the MDT's polygon list (header + polygonOffset + 0x10)
        uint32_t polygonCount; // + 0xE0: the polygon lists' count (the polygon head's + 8)
        uint8_t gap0E4[0xC];
        uint32_t refCount; // + 0xF0: the references found to the cloth point's vertex (counted up)
        uint8_t gap0F4[0xC];
        uint32_t vertexNo; // + 0x100: the cloth point's vertex number (row x the row's length + column)
        uint8_t gap104[0xC];
    };
    static_assert(sizeof(ClothInitializeMdtFrame) == 0x110);
    static_assert(offsetof(ClothInitializeMdtFrame, vertices) == 0xA0);
    static_assert(offsetof(ClothInitializeMdtFrame, vectors) == 0xB0);
    static_assert(offsetof(ClothInitializeMdtFrame, records) == 0xC0);
    static_assert(offsetof(ClothInitializeMdtFrame, polygons) == 0xDC);
    static_assert(offsetof(ClothInitializeMdtFrame, polygonCount) == 0xE0);
    static_assert(offsetof(ClothInitializeMdtFrame, refCount) == 0xF0);
    static_assert(offsetof(ClothInitializeMdtFrame, vertexNo) == 0x100);
    // </view ClothInitializeMdtFrame>

    // <view EdSetVillagerNextPosFrame>
    // EdSetVillagerNextPos's stack frame (a walking villager's next step): its place and turn; the other shown villagers near it (their places, their offsets from it, their distances); the four step directions (from the table at 0x2699F0) with each one's weight for the random pick (40, 20, 5, 20, then 15); the part under it; the candidate place and its part's box; the place picked.
    struct EdSetVillagerNextPosFrame
    {
        uint8_t gap000[0xAC];
        uint32_t partsHere; // + 0xAC: the part under the villager (CEditGround::GetParts)
        uint32_t facing; // + 0xB0: the candidate direction's dot with the turn, as an int (fptosi)
        uint8_t gap0B4[0xC];
        uint32_t dirAddr; // + 0xC0: the address of the candidate direction (one of dirs)
        uint8_t gap0C4[0x1C];
        FVector rotation; // + 0xE0: the villager's turn (its virtual getRotationPtr)
        FVector position; // + 0xF0: the villager's place (its virtual getPositionPtr)
        FVector others[10]; // + 0x100: the near villagers' places (getPositionPtr)
        FVector offsets[10]; // + 0x1A0: each near villager's place less this one's (DistVector's)
        uint32_t distances[12]; // + 0x240: each near villager's distance (float bits; kept while within 210)
        FVector dirs[4]; // + 0x270: the four step directions (copied from the table at 0x2699F0)
        uint32_t weights[4]; // + 0x2B0: each direction's weight for the random pick (40, 20, 5, 20; 0 for a blocked one)
        uint32_t weightRest; // + 0x2C0: the last weight (15)
        uint8_t gap2C4[0xC];
        FVector candidate; // + 0x2D0: the candidate place (the place plus a direction)
        BoxCorners partBox; // + 0x2E0: the candidate's part's box (CEditGround::GetPartsBox), widened
        FVector nextPos; // + 0x300: the place picked (the place plus the chosen direction): CNPCharacter::SetSeq's
    };
    static_assert(sizeof(EdSetVillagerNextPosFrame) == 0x310);
    static_assert(offsetof(EdSetVillagerNextPosFrame, partsHere) == 0xAC);
    static_assert(offsetof(EdSetVillagerNextPosFrame, facing) == 0xB0);
    static_assert(offsetof(EdSetVillagerNextPosFrame, dirAddr) == 0xC0);
    static_assert(offsetof(EdSetVillagerNextPosFrame, rotation) == 0xE0);
    static_assert(offsetof(EdSetVillagerNextPosFrame, position) == 0xF0);
    static_assert(offsetof(EdSetVillagerNextPosFrame, others) == 0x100);
    static_assert(offsetof(EdSetVillagerNextPosFrame, offsets) == 0x1A0);
    static_assert(offsetof(EdSetVillagerNextPosFrame, distances) == 0x240);
    static_assert(offsetof(EdSetVillagerNextPosFrame, dirs) == 0x270);
    static_assert(offsetof(EdSetVillagerNextPosFrame, weights) == 0x2B0);
    static_assert(offsetof(EdSetVillagerNextPosFrame, weightRest) == 0x2C0);
    static_assert(offsetof(EdSetVillagerNextPosFrame, candidate) == 0x2D0);
    static_assert(offsetof(EdSetVillagerNextPosFrame, partBox) == 0x2E0);
    static_assert(offsetof(EdSetVillagerNextPosFrame, nextPos) == 0x300);
    // </view EdSetVillagerNextPosFrame>

    // <view LoadPTSFrame>
    // LoadPTS(CMapParts *, unsigned int *)'s stack frame: the PTS file's sections' addresses (cleared from the table at 0x26A7B0 first; each set where its size is above 0): the four LOD models, an extra, the collision, another extra, the sub model and the second collision; then the part's place for its virtual setPositionPtr.
    struct LoadPTSFrame
    {
        uint8_t gap000[0x30];
        uint32_t lods[4]; // + 0x30: the LOD models (the first given to LoadMDSFile; none: the load fails)
        uint32_t extraA; // + 0x40: the first extra section
        uint32_t collision; // + 0x44: the collision (LoadCollisionFile's)
        uint32_t extraB; // + 0x48: the second extra section
        uint32_t sub; // + 0x4C: the sub model section
        uint32_t collision2; // + 0x50: the second collision (LoadCollisionFile's)
        uint8_t gap054[0xC];
        FVector position; // + 0x60: the part's place (the PTS info's position): setPositionPtr's float *
    };
    static_assert(sizeof(LoadPTSFrame) == 0x70);
    static_assert(offsetof(LoadPTSFrame, lods) == 0x30);
    static_assert(offsetof(LoadPTSFrame, extraA) == 0x40);
    static_assert(offsetof(LoadPTSFrame, collision) == 0x44);
    static_assert(offsetof(LoadPTSFrame, extraB) == 0x48);
    static_assert(offsetof(LoadPTSFrame, sub) == 0x4C);
    static_assert(offsetof(LoadPTSFrame, collision2) == 0x50);
    static_assert(offsetof(LoadPTSFrame, position) == 0x60);
    // </view LoadPTSFrame>

    // <view SetMapPartsFrame>
    // CEditGround::SetMapParts(int, float, float, float, int)'s stack frame: the edit area the place is in, the part's width and height in cells, DeleteMapParts' two answers, the grid point (CEditArea::GetGrid) moved to the part's middle and set on the ground (GetAlt), and the part's place for its virtual setPositionVec.
    struct SetMapPartsFrame
    {
        uint8_t gap000[0xC4];
        uint32_t areaCode; // + 0xC4: the edit area at the place (CEditGround::GetAreaCode)
        uint32_t width; // + 0xC8: the part's width in cells (CMapParts::GetWidth)
        uint32_t height; // + 0xCC: the part's height in cells (CMapParts::GetHeight)
        FVector3 grid; // + 0xD0: the grid point (CEditArea::GetGrid's CVector3<f> *), moved by half the part
        uint8_t gap0DC[0x4];
        FVector3 position; // + 0xE0: the part's place (the grid point; y from GetAlt): setPositionVec's CVector3<f>
        uint8_t gap0EC[0xC];
        uint32_t deletedA; // + 0xF8: DeleteMapParts' first int *
        uint32_t deletedB; // + 0xFC: DeleteMapParts' second int *
    };
    static_assert(sizeof(SetMapPartsFrame) == 0x100);
    static_assert(offsetof(SetMapPartsFrame, areaCode) == 0xC4);
    static_assert(offsetof(SetMapPartsFrame, width) == 0xC8);
    static_assert(offsetof(SetMapPartsFrame, height) == 0xCC);
    static_assert(offsetof(SetMapPartsFrame, grid) == 0xD0);
    static_assert(offsetof(SetMapPartsFrame, position) == 0xE0);
    static_assert(offsetof(SetMapPartsFrame, deletedA) == 0xF8);
    static_assert(offsetof(SetMapPartsFrame, deletedB) == 0xFC);
    // </view SetMapPartsFrame>

    // <view LoadPTSPartsFrame>
    // LoadPTS(CMapParts *, unsigned *, MAP_PARTS_INFO *, ...)'s stack frame: the PTS file's sections' addresses (cleared from the table at 0x2698F0 first) handed to LoadMapObject; the part's nine frames (its four LODs, its extra model, its collision frame, the second extra, the sub frame, the second collision) handed to InitObjAnime; the bounds of its collision frames (GetBoundBox, merged by VectorMaxMin, copied to the part's bbox); the part's place for its virtual setPositionPtr.
    struct LoadPTSPartsFrame
    {
        uint8_t gap000[0xB0];
        uint32_t lods[4]; // + 0xB0: the LOD models' sections (LoadMapObject's unsigned int **)
        uint32_t extraA; // + 0xC0: the first extra section
        uint32_t collision; // + 0xC4: the collision section
        uint32_t extraB; // + 0xC8: the second extra section
        uint32_t sub; // + 0xCC: the sub model section
        uint32_t collision2; // + 0xD0: the second collision section
        uint8_t gap0D4[0xC];
        uint32_t frames[4]; // + 0xE0: the part's LOD frames (CMapParts frames; InitObjAnime's CFrame **)
        uint32_t extraModelA; // + 0xF0: the part's extra model frame
        uint32_t collisionFrame; // + 0xF4: its collision frame (CMapObject::GetCollisionFrame)
        uint32_t extraModelB; // + 0xF8: the second extra model frame
        uint32_t subFrame; // + 0xFC: the sub frame
        uint32_t collisionFrame2; // + 0x100: the second collision frame (placed and turned as the part first)
        uint8_t gap104[0xC];
        FVector boundsMax; // + 0x110: the bounds' largest corner (CFrame::GetBoundBox's CBoxVu0, then VectorMaxMin's; copied to the part's bbox)
        FVector boundsMin; // + 0x120: the bounds' smallest corner
        FVector frameMax; // + 0x130: one collision frame's largest corner (GetBoundBox)
        FVector frameMin; // + 0x140: its smallest corner
        FVector position; // + 0x150: the part's place (the PTS info's): setPositionPtr's float *
    };
    static_assert(sizeof(LoadPTSPartsFrame) == 0x160);
    static_assert(offsetof(LoadPTSPartsFrame, lods) == 0xB0);
    static_assert(offsetof(LoadPTSPartsFrame, extraA) == 0xC0);
    static_assert(offsetof(LoadPTSPartsFrame, collision) == 0xC4);
    static_assert(offsetof(LoadPTSPartsFrame, extraB) == 0xC8);
    static_assert(offsetof(LoadPTSPartsFrame, sub) == 0xCC);
    static_assert(offsetof(LoadPTSPartsFrame, collision2) == 0xD0);
    static_assert(offsetof(LoadPTSPartsFrame, frames) == 0xE0);
    static_assert(offsetof(LoadPTSPartsFrame, extraModelA) == 0xF0);
    static_assert(offsetof(LoadPTSPartsFrame, collisionFrame) == 0xF4);
    static_assert(offsetof(LoadPTSPartsFrame, extraModelB) == 0xF8);
    static_assert(offsetof(LoadPTSPartsFrame, subFrame) == 0xFC);
    static_assert(offsetof(LoadPTSPartsFrame, collisionFrame2) == 0x100);
    static_assert(offsetof(LoadPTSPartsFrame, boundsMax) == 0x110);
    static_assert(offsetof(LoadPTSPartsFrame, boundsMin) == 0x120);
    static_assert(offsetof(LoadPTSPartsFrame, frameMax) == 0x130);
    static_assert(offsetof(LoadPTSPartsFrame, frameMin) == 0x140);
    static_assert(offsetof(LoadPTSPartsFrame, position) == 0x150);
    // </view LoadPTSPartsFrame>

    // <view TexScrollFrame>
    // setTexScroll()'s stack frame (the title's scrolling smoke texture): the two source rectangles MoveImageTest copies (the rows below the scroll position to the top, then the rows above it below them).
    struct TexScrollFrame
    {
        uint8_t gap000[0x80];
        IntRect lower; // + 0x80: the rows from the scroll position down (x 0, y the position, 128 wide, 128 less the position high)
        IntRect upper; // + 0x90: the rows above the scroll position (x 0, y 0, 128 wide, the position high)
    };
    static_assert(sizeof(TexScrollFrame) == 0xA0);
    static_assert(offsetof(TexScrollFrame, lower) == 0x80);
    static_assert(offsetof(TexScrollFrame, upper) == 0x90);
    // </view TexScrollFrame>

    // <view FireOmniDrawFireFrame>
    // CFireOmni::DrawFire's stack frame: the camera's direction to the fire (GetPos less GetRef, normalized, scaled); the flame's place and its projected screen corners (MGRotTransPers3DSprite), the two other corners made from them, a second, smaller sprite's corners; the texture windows; the GS TEST, ZBUF and ALPHA fields put in the packet; the fog value.
    struct FireOmniDrawFireFrame
    {
        uint8_t gap000[0x90];
        FVector toCamera; // + 0x90: the camera's place less its reference point, normalized and scaled
        FVector cameraRef; // + 0xA0: the camera's reference point (CCamera::GetRef)
        IntVector innerMin; // + 0xB0: the inner sprite's projected first corner (MGRotTransPers3DSprite)
        uint8_t gap0BC[0x4];
        IntVector innerMax; // + 0xC0: its other corner
        uint8_t gap0CC[0x4];
        FVector center; // + 0xD0: the flame's place (the fire's x and z, its y raised)
        IntVector spriteMin; // + 0xE0: the flame's projected first corner (MGRotTransPers3DSprite)
        uint8_t gap0EC[0x4];
        IntVector spriteMax; // + 0xF0: its other corner
        uint8_t gap0FC[0x4];
        IntVector cornerB; // + 0x100: the corner at the second's x and the first's y (z and w the first's)
        uint8_t gap10C[0x4];
        IntVector cornerC; // + 0x110: the corner at the first's x and the second's y (z and w the second's)
        uint8_t gap11C[0x4];
        IntRect texRect; // + 0x120: the first texture's window (0, 0, its size)
        IntRect texRect2; // + 0x130: the second texture's window
        IntRect texRect3; // + 0x140: the inner sprite's window (0, 0, 64, 64)
        GsTestFields test; // + 0x150: the GS TEST register's fields put in the packet
        GsZbufFields zbuf; // + 0x158: the GS ZBUF register's fields
        GsAlphaFields alpha; // + 0x160: the GS ALPHA register's fields (blendTextuer's blend)
        uint8_t gap168[0x4];
        uint32_t fog; // + 0x16C: the fog value set3DSpriteFog takes (float bits, gp - 0x78F8's)
    };
    static_assert(sizeof(FireOmniDrawFireFrame) == 0x170);
    static_assert(offsetof(FireOmniDrawFireFrame, toCamera) == 0x90);
    static_assert(offsetof(FireOmniDrawFireFrame, cameraRef) == 0xA0);
    static_assert(offsetof(FireOmniDrawFireFrame, innerMin) == 0xB0);
    static_assert(offsetof(FireOmniDrawFireFrame, innerMax) == 0xC0);
    static_assert(offsetof(FireOmniDrawFireFrame, center) == 0xD0);
    static_assert(offsetof(FireOmniDrawFireFrame, spriteMin) == 0xE0);
    static_assert(offsetof(FireOmniDrawFireFrame, spriteMax) == 0xF0);
    static_assert(offsetof(FireOmniDrawFireFrame, cornerB) == 0x100);
    static_assert(offsetof(FireOmniDrawFireFrame, cornerC) == 0x110);
    static_assert(offsetof(FireOmniDrawFireFrame, texRect) == 0x120);
    static_assert(offsetof(FireOmniDrawFireFrame, texRect2) == 0x130);
    static_assert(offsetof(FireOmniDrawFireFrame, texRect3) == 0x140);
    static_assert(offsetof(FireOmniDrawFireFrame, test) == 0x150);
    static_assert(offsetof(FireOmniDrawFireFrame, zbuf) == 0x158);
    static_assert(offsetof(FireOmniDrawFireFrame, alpha) == 0x160);
    static_assert(offsetof(FireOmniDrawFireFrame, fog) == 0x16C);
    // </view FireOmniDrawFireFrame>

    // <view SeireiKingDraw2Frame>
    // CSeireiKing::Draw2's stack frame (the spirit king's light): the camera's direction to it (GetPos less the place, normalized, scaled); the light's place and its projected screen corners (MGRotTransPers3DSprite), the two other corners made from them, a second, smaller sprite's corners; the texture window; the GS ALPHA and ZBUF fields.
    struct SeireiKingDraw2Frame
    {
        uint8_t gap000[0xA0];
        FVector toCamera; // + 0xA0: the camera's place less the light's, normalized and scaled
        FVector center; // + 0xB0: the light's place (the king's light at + 0x130)
        IntVector spriteMin; // + 0xC0: the light's projected first corner (MGRotTransPers3DSprite)
        uint8_t gap0CC[0x4];
        IntVector spriteMax; // + 0xD0: its other corner
        uint8_t gap0DC[0x4];
        IntVector innerMin; // + 0xE0: the inner sprite's projected first corner
        uint8_t gap0EC[0x4];
        IntVector innerMax; // + 0xF0: its other corner
        uint8_t gap0FC[0x4];
        IntVector cornerB; // + 0x100: the corner at the second's x and the first's y (z and w the first's)
        uint8_t gap10C[0x4];
        IntVector cornerC; // + 0x110: the corner at the first's x and the second's y (z and w the second's)
        uint8_t gap11C[0x4];
        IntRect texRect; // + 0x120: the light texture's window
        GsAlphaFields alpha; // + 0x130: the GS ALPHA fields (MGSetGsALPHA)
        GsZbufFields zbuf; // + 0x138: the GS ZBUF fields (MGSetGsZBUF)
    };
    static_assert(sizeof(SeireiKingDraw2Frame) == 0x140);
    static_assert(offsetof(SeireiKingDraw2Frame, toCamera) == 0xA0);
    static_assert(offsetof(SeireiKingDraw2Frame, center) == 0xB0);
    static_assert(offsetof(SeireiKingDraw2Frame, spriteMin) == 0xC0);
    static_assert(offsetof(SeireiKingDraw2Frame, spriteMax) == 0xD0);
    static_assert(offsetof(SeireiKingDraw2Frame, innerMin) == 0xE0);
    static_assert(offsetof(SeireiKingDraw2Frame, innerMax) == 0xF0);
    static_assert(offsetof(SeireiKingDraw2Frame, cornerB) == 0x100);
    static_assert(offsetof(SeireiKingDraw2Frame, cornerC) == 0x110);
    static_assert(offsetof(SeireiKingDraw2Frame, texRect) == 0x120);
    static_assert(offsetof(SeireiKingDraw2Frame, alpha) == 0x130);
    static_assert(offsetof(SeireiKingDraw2Frame, zbuf) == 0x138);
    // </view SeireiKingDraw2Frame>

    // <view EdDrawSkyFrame>
    // EdDrawSky's stack frame (the town's sky by the time of day): this period's sky model and the next one's (from the list by the hour / 3), the period; the ambient light blended for the sky and the one it found (put back after); the sky's transform (a unit matrix lifted 2100); the camera's place and the sky's centre under it.
    struct EdDrawSkyFrame
    {
        uint8_t gap000[0xB0];
        uint32_t skyNow; // + 0xB0: this period's sky model (CFrameVu1 *, the list's entry at the period)
        uint8_t gap0B4[0xC];
        uint32_t skyNext; // + 0xC0: the next period's sky model (0 after the fourth)
        uint8_t gap0C4[0x18];
        uint32_t period; // + 0xDC: the period (the hour / 3, as an int; 0 when the map's time is stopped)
        FVector ambient; // + 0xE0: the ambient light set for the sky (from the saved one, blended by the hour)
        FVector savedAmbient; // + 0xF0: the ambient light found (MGGetAmbient), put back at the end
        FMatrix transform; // + 0x100: the sky's transform (sceVu0UnitMatrix; its m31 2100): C::SetTransMatrix's
        FVector cameraPos; // + 0x140: the camera's place (CCamera::GetPos; x, y and z zeroed for the fixed sky)
        FVector center; // + 0x150: the clouds' place (the camera's, its y moved)
    };
    static_assert(sizeof(EdDrawSkyFrame) == 0x160);
    static_assert(offsetof(EdDrawSkyFrame, skyNow) == 0xB0);
    static_assert(offsetof(EdDrawSkyFrame, skyNext) == 0xC0);
    static_assert(offsetof(EdDrawSkyFrame, period) == 0xDC);
    static_assert(offsetof(EdDrawSkyFrame, ambient) == 0xE0);
    static_assert(offsetof(EdDrawSkyFrame, savedAmbient) == 0xF0);
    static_assert(offsetof(EdDrawSkyFrame, transform) == 0x100);
    static_assert(offsetof(EdDrawSkyFrame, cameraPos) == 0x140);
    static_assert(offsetof(EdDrawSkyFrame, center) == 0x150);
    // </view EdDrawSkyFrame>

    // <view CheckHitsFrame>
    // CheckHits(CCPoly *, int, float *, float *, ...)'s stack frame: the line's box and each polygon's box (VectorMaxMin, the largest corner first; a polygon whose box misses the line's is skipped), the line's direction, the point the line meets a polygon (IntersectionPoint_line_poly3), and a vector kept while two hits swap places (nearest first).
    struct CheckHitsFrame
    {
        uint8_t gap000[0xC0];
        FVector hitPoint; // + 0xC0: where the line meets the polygon (IntersectionPoint_line_poly3)
        FVector polyMin; // + 0xD0: the polygon's smallest corner (VectorMaxMin of its three points)
        FVector polyMax; // + 0xE0: the polygon's largest corner
        FVector lineMax; // + 0xF0: the line's largest corner (VectorMaxMin of its two points)
        FVector lineMin; // + 0x100: the line's smallest corner
        FVector direction; // + 0x110: the line's end less its start (sceVu0SubVector)
        FVector swap; // + 0x120: a hit point kept while two hits change places
    };
    static_assert(sizeof(CheckHitsFrame) == 0x130);
    static_assert(offsetof(CheckHitsFrame, hitPoint) == 0xC0);
    static_assert(offsetof(CheckHitsFrame, polyMin) == 0xD0);
    static_assert(offsetof(CheckHitsFrame, polyMax) == 0xE0);
    static_assert(offsetof(CheckHitsFrame, lineMax) == 0xF0);
    static_assert(offsetof(CheckHitsFrame, lineMin) == 0x100);
    static_assert(offsetof(CheckHitsFrame, direction) == 0x110);
    static_assert(offsetof(CheckHitsFrame, swap) == 0x120);
    // </view CheckHitsFrame>

    // <view WeaponMenuDrawFrame>
    // WeaponMenuDraw()'s stack frame: the cursor's rectangle (picked from the table below by the screen, or set by the step), the screens' list positions (x, y pairs from the table at 0x293370, the rest by the board's cursor and choices), and the cursor's rectangles by screen (from the table at 0x2933A0, the rest by the list's place).
    struct WeaponMenuDrawFrame
    {
        uint8_t gap000[0xB0];
        IntRect cursor; // + 0xB0: the cursor's rectangle (x, y, w, h; drawn at the end)
        uint16_t screenXY[24]; // + 0xC0: each screen's list position: x then y (int16), two a screen
        IntRect cursorRects[12]; // + 0xF0: the cursor's rectangle for each screen (its x and y)
    };
    static_assert(sizeof(WeaponMenuDrawFrame) == 0x1B0);
    static_assert(offsetof(WeaponMenuDrawFrame, cursor) == 0xB0);
    static_assert(offsetof(WeaponMenuDrawFrame, screenXY) == 0xC0);
    static_assert(offsetof(WeaponMenuDrawFrame, cursorRects) == 0xF0);
    // </view WeaponMenuDrawFrame>

    // <view GetRectPartsFrame>
    // CEditGround::GetRectParts(CRect<i> *, CMapParts *, int, int)'s stack frame: the part's width in cells, the x offset turned by the part's rotation, the part's place (CMapParts::GetPosition), its grid cell (CEditArea::GetPos), and the empty rectangle the answer starts as.
    struct GetRectPartsFrame
    {
        uint8_t gap000[0xAC];
        uint32_t width; // + 0xAC: the part's width in cells (CMapParts::GetWidth)
        uint32_t offsetX; // + 0xB0: the rectangle's x offset for the part's rotation (the given x or y, negated by the turn)
        uint8_t gap0B4[0xC];
        FVector position; // + 0xC0: the part's place (CMapParts::GetPosition's float *)
        IntVector cell; // + 0xD0: the part's grid cell (CEditArea::GetPos's CVector3<i> *)
        uint8_t gap0DC[0x4];
        IntRect empty; // + 0xE0: an empty rectangle, copied to the answer first
    };
    static_assert(sizeof(GetRectPartsFrame) == 0xF0);
    static_assert(offsetof(GetRectPartsFrame, width) == 0xAC);
    static_assert(offsetof(GetRectPartsFrame, offsetX) == 0xB0);
    static_assert(offsetof(GetRectPartsFrame, position) == 0xC0);
    static_assert(offsetof(GetRectPartsFrame, cell) == 0xD0);
    static_assert(offsetof(GetRectPartsFrame, empty) == 0xE0);
    // </view GetRectPartsFrame>

    // </views>
}
