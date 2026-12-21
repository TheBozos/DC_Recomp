// A map's info script (LoadInfo): read by a CScriptInterpreter tag by tag (its 15 tags at 0x26A7F0: AMBIENT, LIGHT_C,
// FOG, BG_COL, PROJECTION, PEOPLE, CD, OBJ_ANIME, FIRE, FLAME, BRIGHT, DEBUG, MOTION_PARTS, WATER_SURFACE, WATER_SHAKE;
// their handlers at 0x26ADD0), each tag's handler called with its arguments. Its counters and the DEBUG flag left guest
// RAM for the native world (world.h: mapInfo...): LoadInfo, DEBUG, MOTION_PARTS and WATER_SURFACE / WATER_SHAKE are
// their only accessors. SetCameraPos puts the camera in the map's camera boxes (its 60-frame counter: cameraPosCount).
// The map's records (world.h: mapRecords, mapRecordCount; LoadData in src/editin.cpp makes them) are searched for a map
// jump near a point (SearchMapJump), the jump a character arrives at (GetMapJumpPos) and a door (GetDoorPos).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <tuple>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kStrcpy = 0x105568, kStrcat = 0x1052f0;
        constexpr uint32_t kTags = 0x26a7f0, kHandlers = 0x26add0, kPartsPrefix = 0x1d54950;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t get(uint32_t v) { return sx(v); }
    }

    // void LoadInfo(char *script, int size): the interpreter at sp + 0x30 made and handed the script and the tags; the
    // parts' name prefix (0x1D54950) emptied, the counters and the DEBUG flag 0. Each tag's handler is called with
    // the arguments at sp + 0x454 until none is left; two counters are then kept (interiorObjAnimes, mapEffectCount).
    DC_ROUTINE(0x19fb70, "LoadInfo__FPci", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19fb94: goto made;
        case 0x19fba8: goto handed;
        case 0x19fbc0: goto tagged;
        case 0x19fbe4: goto next;
        case 0x19fbf0: goto got;
        case 0x19fc18: goto handled;
        default: break;
        }
        call.open(0x8c0, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x15f2b0, 0x19fb94)) // CScriptInterpreter::CScriptInterpreter
            return;
    made:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[17];
        r[6] = r[16];
        if (call.callGuest(8, 0x15f270, 0x19fba8)) // CScriptInterpreter::SetScript
            return;
    handed:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x270000;
        r[5].ud[0] = sx(kTags);
        r[6].ud[0] = 0xf;
        if (call.callGuest(8, 0x15f250, 0x19fbc0)) // CScriptInterpreter::SetTAG
            return;
    tagged:
        r[1].ud[0] = 0x1d50000;
        *Ptr<uint8_t>{call.ram, kPartsPrefix} = 0;
        w.mapInfoA = 0;
        w.mapInfoB = 0;
        w.mapInfoC = 0;
        w.mapInfoMotionParts = 0;
        w.mapInfoWater = 0;
        w.mapInfoLastWater = 0;
        w.mapInfoDebug = 0;
        for (;;)
        {
        next:
            r[4].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x15f100, 0x19fbf0)) // CScriptInterpreter::GetNextTAG
                return;
        got:
            if (sd(r[2].ud[0]) < 0)
                break;
            r[4].ud[0] = sx(call.sp() + 0x454);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(kHandlers + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            if (call.callGuest(8, r[2].uw[0], 0x19fc18)) // the tag's handler
                return;
        handled:
            if (call.checkpoint(32, 0x19fbe4))
                return;
        }
        r[3].ud[0] = get(w.mapInfoB);
        world().interiorObjAnimes = r[3].uw[0];
        r[3].ud[0] = get(w.mapInfoC);
        w.mapEffectCount = static_cast<int32_t>(r[3].uw[0]);
        call.close(0x8c0, saves);
    }
    DC_RESUMES(0x19fb70, 0x19fb94, 0x19fba8, 0x19fbc0, 0x19fbe4, 0x19fbf0, 0x19fc18);

    // void CommandDEBUG(void **args): the DEBUG flag set.
    DC_ROUTINE(0x1a0130, "CommandDEBUG__FPPv", leaf, none)
    {
        call.ctx->r[3].ud[0] = 1;
        world().mapInfoDebug = 1;
    }

    // void CommandMOTION_PARTS(void **args): the next of four motion parts (100 bytes each from interiorInfo's +
    // 0x3D30): its name the prefix (0x1D54950) and args[0], its nine floats args[1..9] at + 0x40.
    DC_ROUTINE(0x1a0140, "CommandMOTION_PARTS__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1a01a0: goto copied;
        case 0x1a01b0: goto named;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[4].ud[0] = get(w.mapInfoMotionParts);
        r[1].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
        r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
        r[16].ud[0] = sx((world().interiorInfo + r[3].uw[0]) + 0x3d30);
        w.mapInfoMotionParts = r[4].uw[0] + 1;
        r[4] = r[16];
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = sx(kPartsPrefix);
        if (call.callGuest(8, kStrcpy, 0x1a01a0))
            return;
    copied:
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[17].uw[0]));
        r[4] = r[16];
        if (call.callGuest(8, kStrcat, 0x1a01b0))
            return;
    named:
        for (uint32_t i = 0; i < 9; ++i)
        {
            r[3].ud[0] = sx(word(call, r[17].uw[0] + 4 + 4 * i));
            f[0] = word(call, r[3].uw[0]);
            word(call, r[16].uw[0] + 0x40 + 4 * i) = f[0];
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a0140, 0x1a01a0, 0x1a01b0);
    // void CommandWATER_SURFACE(void **args): the next of eight water surfaces (0xC0 bytes each from interiorInfo's +
    // 0x3EC0): its name args[0], two ints, three vectors of three floats (w 1), four floats, six ints; - 1 at + 0x18;
    // it becomes the last surface.
    DC_ROUTINE(0x1a0240, "CommandWATER_SURFACE__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        // Each argument's word to the surface: its offset there, and whether the original moves it through f0.
        struct Copy
        {
            uint8_t to;
            bool viaFloat;
        };
        static constexpr Copy kCopies[21] = {{0x10, false}, {0x14, false}, {0x20, true}, {0x24, true}, {0x28, true},
                                             {0x2c, false}, {0x30, true},  {0x34, true},  {0x38, true}, {0x3c, false},
                                             {0x40, true},  {0x44, true},  {0x48, true},  {0x4c, false}, {0x60, true},
                                             {0x64, true},  {0x68, true},  {0x6c, true},  {0x50, false}, {0x54, false},
                                             {0x58, false}};
        uint32_t arg = 4;
        if (call.from == 0x1a0294)
            goto named;
        call.open(0x30, saves);
        r[17] = r[4];
        r[4].ud[0] = sx(w.mapInfoWater);
        r[1].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(((r[4].uw[0] << 1) + r[4].uw[0]) << 6);
        r[16].ud[0] = sx((world().interiorInfo + r[3].uw[0]) + 0x3ec0);
        r[2].ud[0] = sx(r[4].uw[0] + 1);
        w.mapInfoWater = r[2].uw[0];
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[17].uw[0]));
        r[4] = r[16];
        if (call.callGuest(8, kStrcpy, 0x1a0294))
            return;
    named:
        for (const Copy &c : kCopies)
        {
            if (c.to == 0x2c || c.to == 0x3c || c.to == 0x4c) // the vectors' w: 1.0f
            {
                if (c.to == 0x2c)
                    r[4].ud[0] = 0x3f800000;
                word(call, r[16].uw[0] + c.to) = r[4].uw[0];
                continue;
            }
            r[3].ud[0] = sx(word(call, r[17].uw[0] + arg));
            arg += 4;
            if (c.viaFloat)
            {
                f[0] = word(call, r[3].uw[0]);
                word(call, r[16].uw[0] + c.to) = f[0];
            }
            else
            {
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
                word(call, r[16].uw[0] + c.to) = r[3].uw[0];
            }
        }
        for (const uint8_t to : {0x70, 0x74, 0x78})
        {
            r[3].ud[0] = sx(word(call, r[17].uw[0] + arg));
            arg += 4;
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            word(call, r[16].uw[0] + to) = r[3].uw[0];
        }
        r[3].ud[0] = sx(0xffffffff);
        word(call, r[16].uw[0] + 0x18) = 0xffffffff;
        w.mapInfoLastWater = r[16].uw[0];
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1a0240, 0x1a0294);
    // void CommandWATER_SHAKE(void **args): on the last water surface, the first of its shakes (16 bytes each from
    // + 0x80) whose two floats (+ 0x88, + 0x8C) are both 0 takes args[0..1] (ints, as floats) and args[3], args[2].
    // The search is unbounded, as in the original.
    DC_ROUTINE(0x1a03d0, "CommandWATER_SHAKE__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        if (call.from == 0x1a03e0)
            goto shake;
        r[6].ud[0] = sx(world().mapInfoLastWater);
        if (r[6].ud[0] == 0)
            return;
        r[3] = {};
        for (;;)
        {
        shake:
            r[5].ud[0] = sx((r[3].uw[0] << 4) + r[6].uw[0]);
            f[0] = word(call, r[5].uw[0] + 0x8c);
            f[1] = 0;
            call.leaveCondition(bozo::ps2f::eq(f[1], f[0]));
            if (bozo::ps2f::eq(f[1], f[0]))
            {
                f[0] = word(call, r[5].uw[0] + 0x88);
                call.leaveCondition(bozo::ps2f::eq(f[1], f[0]));
                if (bozo::ps2f::eq(f[1], f[0]))
                    break;
            }
            r[3].ud[0] = sx(r[3].uw[0] + 1);
            if (call.checkpoint(32, 0x1a03e0))
                return;
        }
        for (const auto [from, to, toFloat] : {std::tuple{0u, 0x80u, true}, std::tuple{4u, 0x84u, true},
                                               std::tuple{0xcu, 0x88u, false}, std::tuple{8u, 0x8cu, false}})
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + from));
            f[0] = word(call, r[3].uw[0]);
            if (toFloat)
                f[0] = bozo::ps2f::fromInt(f[0]);
            word(call, r[5].uw[0] + to) = f[0];
        }
    }
    DC_RESUMES(0x1a03d0, 0x1a03e0);

    // void SetCameraPos(CFrame *frame, CCamera *camera, CCharacter *who): the map's camera boxes: the first 8 records
    // of kind 7 among the map's info (gp - 0x6D40, its count gp - 0x6D3C) copied into 8 stack frames (the flag at
    // +0x20, the box's corners at +0x60 and +0x70, the frame's matrix: the named frame's (+0x14, +0x30) world matrix x
    // the record's +0x80); the first flagged box holding who's position (in its frame's inverse space; else the last
    // flagless box) becomes the camera's frame (world.h: interiorCameraFrame, which EditInInit clears), kept 20
    // frames past leaving it (interiorMapWord, which EditInLoop clears too); the camera then sits at that frame's world
    // position 17 up from the default (0x26A6A0) and looks at who. Its 60-frame counter (a function static with its
    // started byte) left guest RAM for the native world (world.h: cameraPosCount).
    DC_ROUTINE(0x19e520, "SetCameraPos__FP6CFrameP7CCameraP10CCharacter", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        static constexpr uint32_t kFrames[8] = {0xf0, 0x3e0, 0x6d0, 0x9c0, 0xcb0, 0xfa0, 0x1290, 0x1580};
        static constexpr uint32_t kMade[8] = {0x19e56c, 0x19e578, 0x19e584, 0x19e590, 0x19e59c, 0x19e5a8, 0x19e5b4,
                                              0x19e5c0};
        uint32_t made = 0;
        switch (call.from)
        {
        case 0x19e560: goto posed;
        case 0x19e56c: made = 1; goto construct;
        case 0x19e578: made = 2; goto construct;
        case 0x19e584: made = 3; goto construct;
        case 0x19e590: made = 4; goto construct;
        case 0x19e59c: made = 5; goto construct;
        case 0x19e5a8: made = 6; goto construct;
        case 0x19e5b4: made = 7; goto construct;
        case 0x19e5c0: made = 8; goto construct;
        case 0x19e5d0: goto record;
        case 0x19e618: goto corner1;
        case 0x19e628: goto corner2;
        case 0x19e634: goto unit;
        case 0x19e64c: goto searched;
        case 0x19e664: goto matrixGot;
        case 0x19e678: goto multiplied;
        case 0x19e688: goto boxSet;
        case 0x19e6e0: goto box;
        case 0x19e720: goto inverted;
        case 0x19e73c: goto applied;
        case 0x19e87c: goto worldPos;
        case 0x19e8a8: goto camPos;
        case 0x19e8b8: goto camRef;
        case 0x19e8d4: goto camNextPos;
        case 0x19e8f0: goto out;
        default: break;
        }
        call.open(0x1860, saves);
        r[20] = r[5];
        r[17].ud[0] = sx(w.mapRecords);
        r[4] = r[6];
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[6].uw[0]) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x19e560)) // who's position (virtual)
            return;
    posed:
    construct:
        for (; made < 8; ++made)
        {
            r[4].ud[0] = sx(call.sp() + kFrames[made]);
            if (call.callGuest(8, 0x12a1c0, kMade[made])) // CFrame::CFrame
                return;
        }
        r[18] = {};
        r[16] = {};
        goto recordTest;
    record:
        r[4].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[17].uw[0]));
        r[3].ud[0] = 7;
        if (r[4].ud[0] != 7)
            goto recordNext;
        r[19].ud[0] = sx(((((((r[18].uw[0] << 1) + r[18].uw[0]) << 4) - r[18].uw[0]) << 4) + call.sp()) + 0x90);
        r[2].ud[0] = sx(DC_FIELD(EditPartFunction, id, call.ram, r[17].uw[0]));
        DC_FIELD(CameraBox, id, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[21].ud[0] = sx(DC_FIELD(EditPartFunction, frame, call.ram, r[17].uw[0]));
        r[4].ud[0] = sx(r[19].uw[0] + 0x2d0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x60);
        if (call.callGuest(8, 0x121830, 0x19e618)) // sceVu0CopyVector
            return;
    corner1:
        r[4].ud[0] = sx(r[19].uw[0] + 0x2c0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x70);
        if (call.callGuest(8, 0x121830, 0x19e628))
            return;
    corner2:
        r[4].ud[0] = sx(call.sp() + 0x1810);
        if (call.callGuest(8, 0x1218a8, 0x19e634)) // sceVu0UnitMatrix
            return;
    unit:
        if (r[21].ud[0] != 0)
        {
            r[5].ud[0] = sx(r[17].uw[0] + 0x30);
            r[4] = r[21];
            if (call.callGuest(8, 0x128700, 0x19e64c)) // CFrame::SearchFrame
                return;
        searched:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x1810);
                if (call.callGuest(8, 0x1281b0, 0x19e664)) // CFrame::GetLWMatrix
                    return;
            }
        }
    matrixGot:
        r[4].ud[0] = sx(call.sp() + 0x1810);
        r[5] = r[4];
        r[6].ud[0] = sx(r[17].uw[0] + 0x80);
        if (call.callGuest(8, 0x1215b8, 0x19e678)) // sceVu0MulMatrix
            return;
    multiplied:
        r[4].ud[0] = sx(r[19].uw[0] + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x1810);
        if (call.callGuest(8, 0x128560, 0x19e688)) // CFrame::SetTransMatrix
            return;
    boxSet:
        r[18].ud[0] = sx(r[18].uw[0] + 1);
        r[1].ud[0] = static_cast<int64_t>(r[18].ud[0]) < 8 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
        recordNext:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
            r[17].ud[0] = sx(r[17].uw[0] + 0xc0);
        recordTest:
            r[3].ud[0] = static_cast<int64_t>(r[16].ud[0]) < static_cast<int64_t>(sx(static_cast<uint32_t>(w.mapRecordCount))) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19e5d0))
                    return;
                goto record;
            }
        }
        if (static_cast<int64_t>(r[18].ud[0]) <= 0)
            goto out;
        r[17] = {};
        r[3].ud[0] = sx(w.cameraPosCountStarted);
        if (r[3].ud[0] == 0)
        {
            w.cameraPosCount = 0;
            r[3].ud[0] = 1;
            w.cameraPosCountStarted = 1;
        }
        r[16] = {};
        goto boxTest;
    box:
        r[19].ud[0] = sx(((((((r[16].uw[0] << 1) + r[16].uw[0]) << 4) - r[16].uw[0]) << 4) + call.sp()) + 0x90);
        r[3].ud[0] = sx(DC_FIELD(CameraBox, id, call.ram, r[19].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[17] = r[19];
            goto boxNext;
        }
        r[4].ud[0] = sx(r[19].uw[0] + 0x60);
        if (call.callGuest(8, 0x128510, 0x19e720)) // CFrame::GetInverseMatrix
            return;
    inverted:
        r[3].ud[0] = 0x3f800000;
        local(0x7c) = 0x3f800000; // 1.0f
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121588, 0x19e73c)) // sceVu0ApplyMatrix
            return;
    applied:
    {
        f[1] = local(0x80);
        f[0] = DC_FIELD(CameraBox, boxMin.x, call.ram, r[19].uw[0]);
        bool c = bozo::ps2f::lt(f[1], f[0]);
        call.leaveCondition(c);
        if (c)
            goto boxNext;
        f[2] = local(0x84);
        f[0] = DC_FIELD(CameraBox, boxMin.y, call.ram, r[19].uw[0]);
        c = bozo::ps2f::lt(f[2], f[0]);
        call.leaveCondition(c);
        if (c)
            goto boxNext;
        f[3] = local(0x88);
        f[0] = DC_FIELD(CameraBox, boxMin.z, call.ram, r[19].uw[0]);
        c = bozo::ps2f::lt(f[3], f[0]);
        call.leaveCondition(c);
        if (c)
            goto boxNext;
        f[0] = DC_FIELD(CameraBox, boxMax.x, call.ram, r[19].uw[0]);
        c = bozo::ps2f::le(f[1], f[0]);
        call.leaveCondition(c);
        if (!c)
            goto boxNext;
        f[0] = DC_FIELD(CameraBox, boxMax.y, call.ram, r[19].uw[0]);
        c = bozo::ps2f::le(f[2], f[0]);
        call.leaveCondition(c);
        if (!c)
            goto boxNext;
        f[0] = DC_FIELD(CameraBox, boxMax.z, call.ram, r[19].uw[0]);
        c = bozo::ps2f::le(f[3], f[0]);
        call.leaveCondition(c);
        if (!c)
            goto boxNext;
        r[17] = r[19];
        goto found;
    }
    boxNext:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    boxTest:
        r[3].ud[0] = static_cast<int64_t>(r[16].ud[0]) < static_cast<int64_t>(r[18].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19e6e0))
                return;
            goto box;
        }
    found:
        w.cameraPosCount += 1;
        r[3].ud[0] = sx(static_cast<uint32_t>(w.cameraPosCount));
        r[1].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 61 ? 1 : 0;
        if (r[1].ud[0] == 0)
            w.cameraPosCount = 0;
        r[3].ud[0] = sx(w.interiorCameraFrame);
        if (r[3].ud[0] == 0)
            w.interiorCameraFrame = r[17].uw[0];
        if (r[17].ud[0] == 0)
            goto out;
        r[3].ud[0] = sx(world().interiorMapWord);
        if (static_cast<int64_t>(r[3].ud[0]) <= 0)
        {
            w.interiorCameraFrame = r[17].uw[0];
            world().interiorMapWord = 0;
        }
        r[4].ud[0] = sx(w.interiorCameraFrame);
        if (r[17].ud[0] == r[4].ud[0])
        {
            r[3].ud[0] = 0x14;
            world().interiorMapWord = 0x14;
        }
        else
        {
            r[3].ud[0] = sx(world().interiorMapWord);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            world().interiorMapWord = r[3].uw[0];
        }
        if (r[4].ud[0] == 0)
            goto out;
        r[2].ud[0] = sx(0x26a6a0);
        r[5].ud[0] = sx(call.sp() + 0x1850);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x60);
        r[6] = r[5];
        if (call.callGuest(8, 0x128d60, 0x19e87c)) // CFrame::GetWorldPosition
            return;
    worldPos:
        r[16].ud[0] = sx(call.sp() + 0x74);
        f[1] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
        r[2].ud[0] = 0x41880000;
        f[0] = 0x41880000; // 17.0f
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = f[0];
        r[4] = r[20];
        r[5].ud[0] = sx(call.sp() + 0x1850);
        if (call.callGuest(8, 0x124290, 0x19e8a8)) // CCamera::SetPos
            return;
    camPos:
        r[4] = r[20];
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x124310, 0x19e8b8)) // CCamera::SetRef
            return;
    camRef:
        r[4] = r[20];
        r[5] = {};
        f[12] = local(0x1850);
        f[13] = local(0x1854);
        f[14] = local(0x1858);
        if (call.callGuest(8, 0x1242d0, 0x19e8d4)) // CCamera::SetNextPos
            return;
    camNextPos:
        r[4] = r[20];
        r[5] = {};
        f[12] = local(0x70);
        f[13] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
        f[14] = local(0x78);
        if (call.callGuest(8, 0x124380, 0x19e8f0)) // CCamera::SetNextRef
            return;
    out:
        call.close(0x1860, saves);
    }
    DC_RESUMES(0x19e520, 0x19e560, 0x19e56c, 0x19e578, 0x19e584, 0x19e590, 0x19e59c, 0x19e5a8, 0x19e5b4, 0x19e5c0,
               0x19e5d0, 0x19e618, 0x19e628, 0x19e634, 0x19e64c, 0x19e664, 0x19e678, 0x19e688, 0x19e6e0, 0x19e720,
               0x19e73c, 0x19e87c, 0x19e8a8, 0x19e8b8, 0x19e8d4, 0x19e8f0);

    // CMapPartsInfo *SearchMapJump(float *pos, float *dir): the map's first jump record (kind 2; world.h:
    // mapRecords, mapRecordCount) whose point (its frame's world position of + 0x40, w 1) is under 10 from pos and
    // whose angle (+ 0x54) matches dir's y (AngleCmp, within gp - 0x7D60's); each one tried leaves its jump number
    // (+ 0x20) at edDoorObjects. 0 when none.
    DC_ROUTINE(0x19e1f0, "SearchMapJump__FPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                     {16, 0}};
        switch (call.from)
        {
        case 0x19e220: goto record;
        case 0x19e24c: goto placed;
        case 0x19e264: goto distance;
        case 0x19e294: goto angle;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17].ud[0] = sx(w.mapRecords);
        r[16] = {};
        goto test;
    record:
        r[3].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[17].uw[0]));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
            goto next;
        r[4].ud[0] = sx(DC_FIELD(EditPartFunction, frame, call.ram, r[17].uw[0]));
        r[2].ud[0] = 0x3f800000;
        DC_FIELD(EditPartFunction, point.w, call.ram, r[17].uw[0]) = 0x3f800000;
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(r[17].uw[0] + 0x40);
        if (call.callGuest(8, 0x128d60, 0x19e24c)) // CFrame::GetWorldPosition
            return;
    placed:
        r[2].ud[0] = sx(DC_FIELD(EditPartFunction, id, call.ram, r[17].uw[0]));
        world().edDoorObjects = r[2].uw[0];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x123590, 0x19e264)) // DistVector
            return;
    distance:
        r[2].ud[0] = 0x41200000;
        f[1] = 0x41200000; // 10.0f
        call.leaveCondition(bozo::ps2f::lt(f[0], f[1]));
        if (!bozo::ps2f::lt(f[0], f[1]))
            goto next;
        f[12] = word(call, r[18].uw[0] + 4);
        f[13] = DC_FIELD(EditPartFunction, dir.y, call.ram, r[17].uw[0]);
        f[14] = gpWord(call, -0x7d60);
        if (call.callGuest(8, 0x123b30, 0x19e294)) // AngleCmp
            return;
    angle:
        if (r[2].ud[0] == 0)
        {
            r[2] = r[17];
            goto out;
        }
    next:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[17].ud[0] = sx(r[17].uw[0] + 0xc0);
    test:
        r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(static_cast<uint32_t>(w.mapRecordCount))) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19e220))
                return;
            goto record;
        }
        r[2] = {};
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x19e1f0, 0x19e220, 0x19e24c, 0x19e264, 0x19e294);

    // void GetMapJumpPos(CCharacter *chara): the character put at the map's jump record (kind 2) numbered gp -
    // 0x6FCC: placed at its point (+ 0x40, virtual + 0x18), the point printed ("%f %f %f"-style, 0x29B320) and
    // turned to its angle (+ 0x54) plus gp - 0x7ED8's (AngleLimit; virtual + 0x30, x and z 0).
    DC_ROUTINE(0x19e2f0, "GetMapJumpPos__FP10CCharacter", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                     {16, 0}};
        const auto vcall = [&](uint32_t slot, uint32_t ret) {
            r[25].ud[0] = sx(word(call, DC_FIELD(CCharacter, vtable, call.ram, r[17].uw[0]) + slot));
            return call.callGuest(8, r[25].uw[0], ret);
        };
        switch (call.from)
        {
        case 0x19e31c: goto record;
        case 0x19e35c: goto placed;
        case 0x19e368: goto x;
        case 0x19e378: goto y;
        case 0x19e388: goto z;
        case 0x19e3a4: goto printed;
        case 0x19e3b8: goto limited;
        case 0x19e3dc: goto out;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16].ud[0] = sx(w.mapRecords);
        r[5] = {};
        goto test;
    record:
        r[4].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[16].uw[0]));
        r[3].ud[0] = 2;
        if (r[4].ud[0] != r[3].ud[0])
            goto next;
        r[4].ud[0] = sx(DC_FIELD(EditPartFunction, id, call.ram, r[16].uw[0]));
        r[3].ud[0] = sx(world().edDoorObjects);
        if (r[4].ud[0] != r[3].ud[0])
            goto next;
        r[4] = r[17];
        f[12] = DC_FIELD(EditPartFunction, point.x, call.ram, r[16].uw[0]);
        f[13] = DC_FIELD(EditPartFunction, point.y, call.ram, r[16].uw[0]);
        f[14] = DC_FIELD(EditPartFunction, point.z, call.ram, r[16].uw[0]);
        if (vcall(0x18, 0x19e35c)) // SetPosition
            return;
    placed:
        f[12] = DC_FIELD(EditPartFunction, point.x, call.ram, r[16].uw[0]);
        if (call.callGuest(8, 0x111240, 0x19e368)) // fptodp
            return;
    x:
        r[19] = r[2];
        f[12] = DC_FIELD(EditPartFunction, point.y, call.ram, r[16].uw[0]);
        if (call.callGuest(8, 0x111240, 0x19e378))
            return;
    y:
        r[18] = r[2];
        f[12] = DC_FIELD(EditPartFunction, point.z, call.ram, r[16].uw[0]);
        if (call.callGuest(8, 0x111240, 0x19e388))
            return;
    z:
        r[3].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29b320);
        r[5] = r[19];
        r[6] = r[18];
        r[7] = r[2];
        if (call.callGuest(8, 0x104698, 0x19e3a4)) // printf
            return;
    printed:
        f[1] = DC_FIELD(EditPartFunction, dir.y, call.ram, r[16].uw[0]);
        f[0] = gpWord(call, -0x7ed8);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x123be0, 0x19e3b8)) // AngleLimit
            return;
    limited:
        f[12] = 0;
        f[14] = f[12];
        r[4] = r[17];
        f[13] = f[0];
        if (vcall(0x30, 0x19e3dc)) // SetRotation
            return;
        goto out;
    next:
        r[5].ud[0] = sx(r[5].uw[0] + 1);
        r[16].ud[0] = sx(r[16].uw[0] + 0xc0);
    test:
        r[3].ud[0] = sd(r[5].ud[0]) < sd(sx(static_cast<uint32_t>(w.mapRecordCount))) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19e31c))
                return;
            goto record;
        }
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x19e2f0, 0x19e31c, 0x19e35c, 0x19e368, 0x19e378, 0x19e388, 0x19e3a4, 0x19e3b8, 0x19e3dc);

    // int GetDoorPos(int door, float *pos, float *dir, int *motion, int *kind): the map's door record (kind 10, or 11)
    // numbered door: its point (+ 0x40) and direction (+ 0x50) copied, its motion (+ 0x70, a float) as an int and the
    // door's motion for it (EdGetDoorMotion, kind 10 or not) stored; 1 for kind 11, else 0. -1 when none.
    DC_ROUTINE(0x19e420, "GetDoorPos__FiPfPfPiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                     {16, 0}};
        switch (call.from)
        {
        case 0x19e454: goto record;
        case 0x19e48c: goto pos;
        case 0x19e49c: goto dir;
        case 0x19e4a8: goto motion;
        case 0x19e4c4: goto door;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[16].ud[0] = sx(w.mapRecords);
        r[3] = {};
        goto test;
    record:
        r[6].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[16].uw[0]));
        r[2].ud[0] = 0xa;
        if (r[6].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0xb;
            if (r[6].ud[0] != r[2].ud[0])
                goto next;
        }
        r[2].ud[0] = sx(DC_FIELD(EditPartFunction, id, call.ram, r[16].uw[0]));
        if (r[2].ud[0] != r[4].ud[0])
            goto next;
        r[4] = r[5];
        r[5].ud[0] = sx(r[16].uw[0] + 0x40);
        if (call.callGuest(8, 0x121830, 0x19e48c)) // sceVu0CopyVector
            return;
    pos:
        r[4] = r[19];
        r[5].ud[0] = sx(r[16].uw[0] + 0x50);
        if (call.callGuest(8, 0x121830, 0x19e49c))
            return;
    dir:
        f[12] = DC_FIELD(EditPartFunction, params.x, call.ram, r[16].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x19e4a8)) // fptosi
            return;
    motion:
        word(call, r[18].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[16].uw[0]));
        r[2].ud[0] ^= 0xa;
        r[5].ud[0] = r[2].ud[0] < 1 ? 1 : 0;
        r[4].ud[0] = sx(word(call, r[18].uw[0]));
        if (call.callGuest(8, 0x1721c0, 0x19e4c4)) // EdGetDoorMotion
            return;
    door:
        word(call, r[17].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(EditPartFunction, kind, call.ram, r[16].uw[0]));
        r[2].ud[0] ^= 0xb;
        r[2].ud[0] = r[2].ud[0] < 1 ? 1 : 0;
        goto out;
    next:
        r[3].ud[0] = sx(r[3].uw[0] + 1);
        r[16].ud[0] = sx(r[16].uw[0] + 0xc0);
    test:
        r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(static_cast<uint32_t>(w.mapRecordCount))) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x19e454))
                return;
            goto record;
        }
        r[2].ud[0] = sx(0xffffffff);
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x19e420, 0x19e454, 0x19e48c, 0x19e49c, 0x19e4a8, 0x19e4c4);

    // void CommandAMBIENT(void **): the inside view's own AMBIENT tag: the ambient light.
    DC_ROUTINE(0x19fc50, "CommandAMBIENT__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        DC_FIELD(InteriorInfo, ambientR, call.ram, w.interiorInfo) = word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        DC_FIELD(InteriorInfo, ambientG, call.ram, w.interiorInfo) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        f[0] = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x8));
        DC_FIELD(InteriorInfo, ambientB, call.ram, w.interiorInfo) = f[0];
        r[4].ud[0] = 0x43000000;
        r[3].ud[0] = sx(w.interiorInfo);
        DC_FIELD(InteriorInfo, ambientW, call.ram, r[3].uw[0]) = r[4].uw[0];
        return;
    }

    // void CommandLIGHT_C(void **): the inside view's own LIGHT_C tag: a light's colour and direction.
    DC_ROUTINE(0x19fca0, "CommandLIGHT_C__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19fd0c: goto L19fd0c;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[4];
        r[16].ud[0] = sx(word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x18)));
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60) = word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[17].ud[0] = sx(call.sp() + 0x64);
        DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        r[2].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x8));
        f[0] = word(call, r[2].uw[0]);
        r[18].ud[0] = sx(call.sp() + 0x68);
        DC_MEMBER(FVector, z, call.ram, r[18].uw[0]) = f[0];
        r[19].ud[0] = sx(call.sp() + 0x6c);
        DC_MEMBER(FVector, w, call.ram, r[19].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x19fd0c)) // sceVu0Normalize
            return;
    L19fd0c:
        r[4].ud[0] = sx(r[16].uw[0] - 0x1);
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        DC_MEMBER(InteriorInfo, lights.dirX[0], call.ram, (r[5].uw[0] + w.interiorInfo) + 0x4e0) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
        DC_MEMBER(InteriorInfo, lights.dirY[0], call.ram, (r[5].uw[0] + w.interiorInfo) + 0x4f0) = DC_MEMBER(FVector, y, call.ram, r[17].uw[0]);
        DC_MEMBER(InteriorInfo, lights.dirZ[0], call.ram, (r[5].uw[0] + w.interiorInfo) + 0x500) = DC_MEMBER(FVector, z, call.ram, r[18].uw[0]);
        DC_MEMBER(InteriorInfo, lights.dirW[0], call.ram, (r[5].uw[0] + w.interiorInfo) + 0x510) = DC_MEMBER(FVector, w, call.ram, r[19].uw[0]);
        r[5].ud[0] = sx(r[4].uw[0] << 4);
        DC_MEMBER(InteriorInfo, lights.colours[0].x, call.ram, (r[5].uw[0] + w.interiorInfo) + 0x520) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[20].uw[0] + 0xc));
        DC_MEMBER(InteriorInfo, lights.colours[0].y, call.ram, (r[5].uw[0] + w.interiorInfo) + 0x524) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[20].uw[0] + 0x10));
        f[0] = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[20].uw[0] + 0x14));
        DC_MEMBER(InteriorInfo, lights.colours[0].z, call.ram, (r[5].uw[0] + w.interiorInfo) + 0x528) = f[0];
        r[4].ud[0] = 0x43000000;
        r[3].ud[0] = sx(r[5].uw[0] + w.interiorInfo);
        DC_MEMBER(InteriorInfo, lights.colours[0].w, call.ram, r[3].uw[0] + 0x52c) = r[4].uw[0];
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x19fca0, 0x19fd0c);

    // void CommandFOG(void **): the inside view's own FOG tag.
    DC_ROUTINE(0x19fdd0, "CommandFOG__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        DC_FIELD(InteriorInfo, fogNear, call.ram, w.interiorInfo) = word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        DC_FIELD(InteriorInfo, fogFar, call.ram, w.interiorInfo) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        r[5].ud[0] = byte(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x8));
        DC_FIELD(InteriorInfo, fogR, call.ram, w.interiorInfo) = static_cast<uint8_t>(r[5].uw[0]);
        r[5].ud[0] = byte(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0xc));
        DC_FIELD(InteriorInfo, fogG, call.ram, w.interiorInfo) = static_cast<uint8_t>(r[5].uw[0]);
        r[5].ud[0] = byte(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x10));
        DC_FIELD(InteriorInfo, fogB, call.ram, w.interiorInfo) = static_cast<uint8_t>(r[5].uw[0]);
        DC_FIELD(InteriorInfo, fog5, call.ram, w.interiorInfo) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x14));
        f[0] = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x18));
        r[3].ud[0] = sx(w.interiorInfo);
        DC_FIELD(InteriorInfo, fog6, call.ram, r[3].uw[0]) = f[0];
        return;
    }

    // void CommandBG_COL(void **): the inside view's own BG_COL tag: the background colour.
    DC_ROUTINE(0x19fe50, "CommandBG_COL__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        DC_FIELD(InteriorInfo, bgColorR, call.ram, w.interiorInfo) = word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        DC_FIELD(InteriorInfo, bgColorG, call.ram, w.interiorInfo) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        f[0] = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x8));
        DC_FIELD(InteriorInfo, bgColorB, call.ram, w.interiorInfo) = f[0];
        r[4].ud[0] = 0x43000000;
        r[3].ud[0] = sx(w.interiorInfo);
        DC_FIELD(InteriorInfo, bgColorW, call.ram, r[3].uw[0]) = r[4].uw[0];
        return;
    }

    // void CommandPROJECTION(void **): the inside view's PROJECTION tag: the projection's distance.
    DC_ROUTINE(0x19fea0, "CommandPROJECTION__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        f[0] = word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(w.interiorInfo);
        DC_FIELD(InteriorInfo, projection, call.ram, r[3].uw[0]) = f[0];
        return;
    }

    // LoadPTS(CMapParts *, unsigned int *): it calls LoadMDSFile, CObjectFrame::SetFrame, LoadCollisionFile.
    DC_ROUTINE(0x19f6f0, "LoadPTS__FP9CMapPartsPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19f71c: goto L19f71c;
        case 0x19f84c: goto L19f84c;
        case 0x19f860: goto L19f860;
        case 0x19f87c: goto L19f87c;
        case 0x19f89c: goto L19f89c;
        case 0x19f8ec: goto L19f8ec;
        case 0x19f90c: goto L19f90c;
        default: break;
        }
        call.open(0x70, saves);
        r[17] = r[4];
        r[16].ud[0] = sx(r[5].uw[0] + DC_FIELD(PtsPart, infoOffset, call.ram, r[5].uw[0]));
        r[2].ud[0] = 0x270000;
        r[6].ud[0] = 0x26a7b0;
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 2;
        for (;;)
        {
        L19f71c:
            lq(call.ram, r[6].uw[0], &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x19f71c))
                return;
        }
        dword(call, r[4].uw[0]) = dword(call, r[6].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[0], call.ram, r[5].uw[0]));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[5].uw[0] + DC_FIELD(PtsPart, lodOffsets[0], call.ram, r[5].uw[0]));
            DC_MEMBER(LoadPTSFrame, lods[0], call.ram, call.sp() + 0x30) = r[2].uw[0];
        }
        else
        {
            r[2] = {};
            goto L19f910;
        }
        r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[1], call.ram, r[5].uw[0]));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[5].uw[0] + DC_FIELD(PtsPart, lodOffsets[1], call.ram, r[5].uw[0]));
            DC_MEMBER(LoadPTSFrame, lods[1], call.ram, call.sp() + 0x34) = r[2].uw[0];
        }
        r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[2], call.ram, r[5].uw[0]));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[5].uw[0] + DC_FIELD(PtsPart, lodOffsets[2], call.ram, r[5].uw[0]));
            DC_MEMBER(LoadPTSFrame, lods[2], call.ram, call.sp() + 0x38) = r[2].uw[0];
        }
        r[2].ud[0] = sx(DC_FIELD(PtsPart, lodSizes[3], call.ram, r[5].uw[0]));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[5].uw[0] + DC_FIELD(PtsPart, lodOffsets[3], call.ram, r[5].uw[0]));
            DC_MEMBER(LoadPTSFrame, lods[3], call.ram, call.sp() + 0x3c) = r[2].uw[0];
        }
        r[2].ud[0] = sx(DC_FIELD(PtsPart, extraASize, call.ram, r[5].uw[0]));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[5].uw[0] + DC_FIELD(PtsPart, extraAOffset, call.ram, r[5].uw[0]));
            DC_MEMBER(LoadPTSFrame, extraA, call.ram, call.sp() + 0x40) = r[2].uw[0];
        }
        r[2].ud[0] = sx(DC_FIELD(PtsPart, collisionSize, call.ram, r[5].uw[0]));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[5].uw[0] + DC_FIELD(PtsPart, collisionOffset, call.ram, r[5].uw[0]));
            DC_MEMBER(LoadPTSFrame, collision, call.ram, call.sp() + 0x44) = r[2].uw[0];
        }
        r[2].ud[0] = sx(DC_FIELD(PtsPart, extraBSize, call.ram, r[5].uw[0]));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[5].uw[0] + DC_FIELD(PtsPart, extraBOffset, call.ram, r[5].uw[0]));
            DC_MEMBER(LoadPTSFrame, extraB, call.ram, call.sp() + 0x48) = r[2].uw[0];
        }
        r[2].ud[0] = sx(DC_FIELD(PtsPart, subSize, call.ram, r[5].uw[0]));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[5].uw[0] + DC_FIELD(PtsPart, subOffset, call.ram, r[5].uw[0]));
            DC_MEMBER(LoadPTSFrame, sub, call.ram, call.sp() + 0x4c) = r[2].uw[0];
        }
        r[2].ud[0] = sx(DC_FIELD(PtsPart, collision2Size, call.ram, r[5].uw[0]));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[5].uw[0] + DC_FIELD(PtsPart, collision2Offset, call.ram, r[5].uw[0]));
            DC_MEMBER(LoadPTSFrame, collision2, call.ram, call.sp() + 0x50) = r[2].uw[0];
        }
        r[4].ud[0] = sx(DC_MEMBER(LoadPTSFrame, lods[0], call.ram, call.sp() + 0x30));
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = 0x1d1b350;
        r[6] = {};
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x19f84c)) // LoadMDSFile
            return;
    L19f84c:
        r[4] = r[17];
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x1570c0, 0x19f860)) // CObject::SetFrame
            return;
    L19f860:
        r[4].ud[0] = sx(DC_MEMBER(LoadPTSFrame, collision, call.ram, call.sp() + 0x44));
        if (r[4].ud[0] != 0)
        {
            r[2].ud[0] = 0x1d20000;
            r[5].ud[0] = 0x1d1b350;
            if (call.callGuest(8, 0x126f70, 0x19f87c)) // LoadCollisionFile
                return;
        L19f87c:
            DC_FIELD(CMapParts, collisionFrame, call.ram, r[17].uw[0]) = r[2].uw[0];
        }
        r[4].ud[0] = sx(DC_MEMBER(LoadPTSFrame, collision2, call.ram, call.sp() + 0x50));
        if (r[4].ud[0] != 0)
        {
            r[2].ud[0] = 0x1d20000;
            r[5].ud[0] = 0x1d1b350;
            if (call.callGuest(8, 0x126f70, 0x19f89c)) // LoadCollisionFile
                return;
        L19f89c:
            DC_FIELD(CMapParts, collisionFrame2, call.ram, r[17].uw[0]) = r[2].uw[0];
        }
        else
        {
            DC_FIELD(CMapParts, collisionFrame2, call.ram, r[17].uw[0]) = 0;
        }
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26a7e0;
        r[5].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60) = DC_FIELD(PtsInfo, positionX, call.ram, r[16].uw[0]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64) = DC_FIELD(PtsInfo, positionY, call.ram, r[16].uw[0]);
        f[0] = DC_FIELD(PtsInfo, positionZ, call.ram, r[16].uw[0]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68) = f[0];
        r[4] = r[17];
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[17].uw[0]) + 0x14));
        if (call.callGuest(8, r[25].uw[0], 0x19f8ec))
            return;
    L19f8ec:
        r[4] = r[17];
        f[12] = DC_FIELD(PtsInfo, rotationX, call.ram, r[16].uw[0]);
        f[13] = DC_FIELD(PtsInfo, rotationY, call.ram, r[16].uw[0]);
        f[14] = DC_FIELD(PtsInfo, rotationZ, call.ram, r[16].uw[0]);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationXyz, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[17].uw[0]) + 0x30));
        if (call.callGuest(8, r[25].uw[0], 0x19f90c))
            return;
    L19f90c:
        r[2] = {};
    L19f910:
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x19f6f0, 0x19f71c, 0x19f84c, 0x19f860, 0x19f87c, 0x19f89c, 0x19f8ec, 0x19f90c);

    // GetFuncPoint(int, unsigned int *, EPARTS_FUNC_DATA *): a leaf (no calls).
    DC_ROUTINE(0x19f930, "GetFuncPoint__FiPUiP16EPARTS_FUNC_DATA", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x19f958: goto L19f958;
        case 0x19f94c: goto L19f94c;
        default: break;
        }
        r[9].ud[0] = sx(r[5].uw[0] + DC_FIELD(PtsPart, infoOffset, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(PtsInfo, functions, call.ram, r[9].uw[0]));
        r[11].ud[0] = sx(r[9].uw[0] + r[2].uw[0]);
        r[10] = {};
        goto L19f98c;
        for (;;)
        {
        L19f94c:
            r[5].ud[0] = 0x18;
            r[8] = r[11];
            r[7] = r[6];
            for (;;)
            {
            L19f958:
                r[3].ud[0] = sx(word(call, r[8].uw[0]));
                r[2].ud[0] = sx(word(call, r[8].uw[0] + 0x4));
                r[8].ud[0] = sx(r[8].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[7].uw[0]) = r[3].uw[0];
                word(call, r[7].uw[0] + 0x4) = r[2].uw[0];
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                if (sd(r[5].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x19f958))
                    return;
            }
            r[11].ud[0] = sx(r[11].uw[0] + 0xc0);
            DC_FIELD(EditPartFunction, frame, call.ram, r[6].uw[0]) = r[4].uw[0];
            r[10].ud[0] = sx(r[10].uw[0] + 0x1);
            r[6].ud[0] = sx(r[6].uw[0] + 0xc0);
        L19f98c:
            r[2].ud[0] = sx(DC_FIELD(PtsInfo, functionCount, call.ram, r[9].uw[0]));
            r[3].ud[0] = sd(r[10].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x19f94c))
                return;
        }
        return;
    }
    DC_RESUMES(0x19f930, 0x19f958, 0x19f94c);

    // setTexAnim(): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, fptosi, CTextureManager::GetTexture and others.
    DC_ROUTINE(0x19f9b0, "setTexAnim__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19f9cc: goto L19f9cc;
        case 0x19f9dc: goto L19f9dc;
        case 0x19f9f4: goto L19f9f4;
        case 0x19fa08: goto L19fa08;
        case 0x19fa14: goto L19fa14;
        case 0x19fa20: goto L19fa20;
        case 0x19fa64: goto L19fa64;
        case 0x19fa84: goto L19fa84;
        case 0x19faa4: goto L19faa4;
        case 0x19faf8: goto L19faf8;
        case 0x19fb08: goto L19fb08;
        case 0x19fb18: goto L19fb18;
        case 0x19fb30: goto L19fb30;
        case 0x19fb44: goto L19fb44;
        case 0x19fb50: goto L19fb50;
        case 0x19fb5c: goto L19fb5c;
        default: break;
        }
        call.open(0x30, saves);
        r[5] = {};
        goto L19fa20;
        if (call.callGuest(8, 0x120c80, 0x19f9cc)) // sceVif1PkCnt
            return;
    L19f9cc:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x19f9dc)) // sceVif1PkOpenDirectCode
            return;
    L19f9dc:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x19f9f4)) // sceVif1PkOpenGifTag
            return;
    L19f9f4:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x19fa08)) // sceVif1PkAddGsAD
            return;
    L19fa08:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x19fa14)) // sceVif1PkCloseGifTag
            return;
    L19fa14:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x19fa20)) // sceVif1PkCloseDirectCode
            return;
    L19fa20:
        f[1] = world().setTexAnimTime;
        r[2].ud[0] = 0x40e00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L19fa4c;
        }
        world().setTexAnimTime = 0;
        goto L19fa58;
    L19fa4c:
        f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7d64));
        world().setTexAnimTime = f[0];
    L19fa58:
        f[12] = world().setTexAnimTime;
        if (call.callGuest(8, 0x1110b0, 0x19fa64)) // fptosi
            return;
    L19fa64:
        world().setTexAnimCount = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b368;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x19fa84)) // CTextureManager::GetTexture
            return;
    L19fa84:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b378;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x19faa4)) // CTextureManager::GetTexture
            return;
    L19faa4:
        if (r[16].ud[0] != 0)
        {
            if (r[2].ud[0] != 0)
                goto L19fabc;
        }
        goto L19fb5c;
    L19fabc:
        r[3].ud[0] = sx(world().setTexAnimCount << 6);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x20) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x24) = r[3].uw[0];
        r[3].ud[0] = 0x40;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x28) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2c) = r[3].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0x28);
        r[6].ud[0] = sx(r[2].uw[0] + 0x28);
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[7] = {};
        r[8] = {};
        r[9] = {};
        if (call.callGuest(8, 0x12f210, 0x19faf8)) // MGMoveImage
            return;
    L19faf8:
        r[5] = {};
        goto L19fb5c;
        if (call.callGuest(8, 0x120c80, 0x19fb08)) // sceVif1PkCnt
            return;
    L19fb08:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x19fb18)) // sceVif1PkOpenDirectCode
            return;
    L19fb18:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x19fb30)) // sceVif1PkOpenGifTag
            return;
    L19fb30:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x19fb44)) // sceVif1PkAddGsAD
            return;
    L19fb44:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x19fb50)) // sceVif1PkCloseGifTag
            return;
    L19fb50:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x19fb5c)) // sceVif1PkCloseDirectCode
            return;
    L19fb5c:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x19f9b0, 0x19f9cc, 0x19f9dc, 0x19f9f4, 0x19fa08, 0x19fa14, 0x19fa20, 0x19fa64, 0x19fa84, 0x19faa4,
               0x19faf8, 0x19fb08, 0x19fb18, 0x19fb30, 0x19fb44, 0x19fb50, 0x19fb5c);

    // CommandPEOPLE(void **): a leaf (no calls).
    DC_ROUTINE(0x19fec0, "CommandPEOPLE__FPPv", leaf, v0)
    {
        return;
    }

    // CommandCD(void **): it calls GetEditDataDir, strcat.
    DC_ROUTINE(0x19fed0, "CommandCD__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19fef0: goto L19fef0;
        case 0x19ff08: goto L19ff08;
        case 0x19ff1c: goto L19ff1c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d54950;
        if (call.callGuest(8, 0x1777d0, 0x19fef0)) // GetEditDataDir
            return;
    L19fef0:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d54950;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b420;
        if (call.callGuest(8, 0x1052f0, 0x19ff08)) // strcat
            return;
    L19ff08:
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[16].uw[0]));
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d54950;
        if (call.callGuest(8, 0x1052f0, 0x19ff1c)) // strcat
            return;
    L19ff1c:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x19fed0, 0x19fef0, 0x19ff08, 0x19ff1c);

    // CommandOBJ_ANIME(void **): a leaf (no calls).
    DC_ROUTINE(0x19ff30, "CommandOBJ_ANIME__FPPv", leaf, v0)
    {
        return;
    }

    // SetEffect(EFFECT_TYPE, char *, float *, float *, float *): a leaf (no calls).
    DC_ROUTINE(0x19ff40, "SetEffect__F11EFFECT_TYPEPcPfPfPf", leaf, v0)
    {
        return;
    }

    // CommandFIRE(void **): it calls SetEffect.
    DC_ROUTINE(0x19ff50, "CommandFIRE__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x19ffd4: goto L19ffd4;
        default: break;
        }
        call.open(0x40, saves);
        r[3].ud[0] = 0x270000;
        r[3].ud[0] = 0x26ae10;
        r[8].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[8].uw[0], &r[3]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x10) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x14) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x8));
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x18) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0xc));
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x1c) = 0x3f800000;
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x20) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x10));
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x10));
        r[3].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x10));
        f[0] = word(call, r[3].uw[0]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x28) = f[0];
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = 1;
        r[6].ud[0] = sx(call.sp() + 0x10);
        r[7].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x19ff40, 0x19ffd4)) // SetEffect
            return;
    L19ffd4:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x19ff50, 0x19ffd4);

    // CommandFLAME(void **): it calls SetEffect.
    DC_ROUTINE(0x19fff0, "CommandFLAME__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1a0074: goto L1a0074;
        default: break;
        }
        call.open(0x40, saves);
        r[3].ud[0] = 0x270000;
        r[3].ud[0] = 0x26ae20;
        r[8].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[8].uw[0], &r[3]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x10) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x14) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x8));
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x18) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0xc));
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x1c) = 0x3f800000;
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x20) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x10));
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x10));
        r[3].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x10));
        f[0] = word(call, r[3].uw[0]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x28) = f[0];
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = 2;
        r[6].ud[0] = sx(call.sp() + 0x10);
        r[7].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x19ff40, 0x1a0074)) // SetEffect
            return;
    L1a0074:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x19fff0, 0x1a0074);

    // CommandBRIGHT(void **): it calls SetEffect.
    DC_ROUTINE(0x1a0090, "CommandBRIGHT__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1a0114: goto L1a0114;
        default: break;
        }
        call.open(0x40, saves);
        r[3].ud[0] = 0x270000;
        r[3].ud[0] = 0x26ae30;
        r[8].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[8].uw[0], &r[3]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x10) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x14) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x8));
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x18) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0xc));
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x1c) = 0x3f800000;
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x20) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x10));
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24) = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x10));
        r[3].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x10));
        f[0] = word(call, r[3].uw[0]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x28) = f[0];
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = 3;
        r[6].ud[0] = sx(call.sp() + 0x10);
        r[7].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x19ff40, 0x1a0114)) // SetEffect
            return;
    L1a0114:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1a0090, 0x1a0114);

    // CEditGround::SetMapParts(int, float, float, float, int): it calls CEditGround::CheckEffect,
    // CEditGround::GetAreaCode, CEditArea::CheckParts, CEditArea::SearchPartsID, CheckDelete, CMapParts::GetRotY,
    // CEditPartsInfo::GetPartsInfo, CMapParts::GetWidth and others.
    DC_ROUTINE(0x1a0470, "SetMapParts__11CEditGroundFifffi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {30, 0xa0}, {23, 0x90}, {22, 0x80},
                                                                    {21, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x1a04d0: goto L1a04d0;
        case 0x1a056c: goto L1a056c;
        case 0x1a05d0: goto L1a05d0;
        case 0x1a0618: goto L1a0618;
        case 0x1a0640: goto L1a0640;
        case 0x1a0690: goto L1a0690;
        case 0x1a071c: goto L1a071c;
        case 0x1a075c: goto L1a075c;
        case 0x1a07b8: goto L1a07b8;
        case 0x1a07c8: goto L1a07c8;
        case 0x1a07f0: goto L1a07f0;
        case 0x1a081c: goto L1a081c;
        case 0x1a0854: goto L1a0854;
        case 0x1a0880: goto L1a0880;
        case 0x1a07e4: goto L1a07e4;
        case 0x1a07d8: goto L1a07d8;
        case 0x1a08bc: goto L1a08bc;
        case 0x1a08cc: goto L1a08cc;
        case 0x1a08e8: goto L1a08e8;
        case 0x1a08f4: goto L1a08f4;
        case 0x1a0904: goto L1a0904;
        case 0x1a0938: goto L1a0938;
        case 0x1a0984: goto L1a0984;
        case 0x1a09c0: goto L1a09c0;
        case 0x1a09d0: goto L1a09d0;
        case 0x1a0a14: goto L1a0a14;
        case 0x1a0a24: goto L1a0a24;
        case 0x1a0a50: goto L1a0a50;
        case 0x1a0a90: goto L1a0a90;
        case 0x1a0ab0: goto L1a0ab0;
        case 0x1a0ad0: goto L1a0ad0;
        case 0x1a0af0: goto L1a0af0;
        case 0x1a0b10: goto L1a0b10;
        case 0x1a0b40: goto L1a0b40;
        case 0x1a0b60: goto L1a0b60;
        case 0x1a0b80: goto L1a0b80;
        case 0x1a0ba0: goto L1a0ba0;
        case 0x1a0bc0: goto L1a0bc0;
        default: break;
        }
        call.open(0x100, saves);
        DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10) = f[24];
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[21] = r[5];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        r[20] = r[6];
        if (call.callGuest(8, 0x1a19c0, 0x1a04d0)) // CEditGround::CheckEffect
            return;
    L1a04d0:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            if (sd(r[21].ud[0]) >= 0)
            {
                r[2].ud[0] = sd(r[21].ud[0]) < 24 ? 1 : 0;
                if (r[2].ud[0] != 0)
                    goto L1a0504;
            }
            r[2].ud[0] = sx(0xffffffff);
            goto L1a0bc4;
        L1a0504:
            r[1].ud[0] = sx(r[22].uw[0] + 0x10000u);
            r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsTable, call.ram, r[1].uw[0] + 0x5f30));
            if (r[4].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L1a0bc4;
            }
            r[3].ud[0] = sx((r[21].uw[0] << 3) - r[21].uw[0]);
            r[16].ud[0] = sx(r[4].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
            r[2].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[16].uw[0]));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L1a0bc4;
            }
            r[4] = r[22];
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x1a16b0, 0x1a056c)) // CEditGround::GetAreaCode
                return;
        L1a056c:
            DC_MEMBER(SetMapPartsFrame, areaCode, call.ram, call.sp() + 0xc4) = r[2].uw[0];
            r[2].ud[0] = sx(DC_MEMBER(SetMapPartsFrame, areaCode, call.ram, call.sp() + 0xc4));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L1a0bc4;
            }
            r[2].ud[0] = sx((r[2].uw[0] << 2) + r[22].uw[0]);
            r[18].ud[0] = sx(r[2].uw[0] + 0x4);
            r[23].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            r[2].ud[0] = sx(DC_FIELD(CMapParts, partsInfo, call.ram, r[16].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L1a0bc4;
            }
            r[4] = r[23];
            r[5] = r[16];
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            r[6] = r[20];
            if (call.callGuest(8, 0x16f200, 0x1a05d0)) // CEditArea::CheckParts
                return;
        L1a05d0:
            r[30] = r[2];
            r[19].ud[0] = sx(r[22].uw[0] + 0x30);
            r[17].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[16].uw[0]));
            r[2].ud[0] = 5;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L1a06e8;
                }
            }
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[18].uw[0]));
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x16ebe0, 0x1a0618)) // CEditArea::SearchPartsID
                return;
        L1a0618:
            r[17] = r[2];
            if (sd(r[17].ud[0]) >= 0)
            {
                r[4] = r[23];
                r[5] = r[16];
                f[12] = f[22];
                f[13] = f[21];
                f[14] = f[20];
                if (call.callGuest(8, 0x1a5b20, 0x1a0640)) // CheckDelete
                    return;
            L1a0640:
                if (r[2].ud[0] == 0)
                {
                    r[3].ud[0] = sx((r[17].uw[0] << 3) - r[17].uw[0]);
                    r[4].ud[0] = sx((((r[3].uw[0] << 2) - r[3].uw[0]) << 5) + r[22].uw[0]);
                    r[3].ud[0] = sx(DC_MEMBER(CMapParts, partsKind, call.ram, r[4].uw[0] + 0x148));
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[3].ud[0] = sx(DC_MEMBER(CMapParts, index, call.ram, r[4].uw[0] + 0x118));
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[19].ud[0] = sx(r[4].uw[0] + 0x30);
                            r[4] = r[19];
                            if (call.callGuest(8, 0x19a8b0, 0x1a0690)) // CMapParts::GetRotY
                                return;
                        L1a0690:
                            r[20] = r[2];
                            r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[16].uw[0]));
                            r[2].ud[0] = 5;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[1].ud[0] = sx(r[22].uw[0] + 0x10000u);
                                r[2].ud[0] = sx(DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34));
                                r[16].ud[0] = sx(r[2].uw[0] + 0xfc0);
                            }
                            r[21].ud[0] = sx(DC_FIELD(CMapParts, partsNo, call.ram, r[16].uw[0]));
                            goto L1a06fc;
                        }
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    goto L1a0bc4;
                }
            }
            r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[16].uw[0]));
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L1a0bc4;
            L1a06e8:
                if (r[30].ud[0] == 0)
                {
                    r[2] = r[17];
                    goto L1a0bc4;
                }
            }
        L1a06fc:
            r[1].ud[0] = sx(r[22].uw[0] + 0x10000u);
            r[4].ud[0] = sx(DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[21];
                if (call.callGuest(8, 0x199fd0, 0x1a071c)) // CEditPartsInfo::GetPartsInfo
                    return;
            L1a071c:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(DC_FIELD(EditPartRecord, placedCount, call.ram, r[2].uw[0]));
                    r[3].ud[0] = sx(DC_FIELD(EditPartRecord, totalCount, call.ram, r[2].uw[0]));
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        goto L1a0bc4;
                    }
                    r[3].ud[0] = sx(r[4].uw[0] + 0x1);
                    DC_FIELD(EditPartRecord, placedCount, call.ram, r[2].uw[0]) = r[3].uw[0];
                }
            }
            if (sd(r[17].ud[0]) < 0)
            {
                r[17] = {};
                goto L1a0770;
            L1a075c:
                r[2].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[19].uw[0]));
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[19].ud[0] = sx(r[19].uw[0] + 0x2a0);
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L1a0770:
                    r[2].ud[0] = sd(r[17].ud[0]) < 128 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1a075c))
                            return;
                        goto L1a075c;
                    }
                }
                r[2].ud[0] = 0x80;
                if (r[17].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffffff);
                    goto L1a0bc4;
                }
            }
            if (r[30].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[16].uw[0]));
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[4] = r[16];
                    if (call.callGuest(8, 0x19aa20, 0x1a07b8)) // CMapParts::GetWidth
                        return;
                L1a07b8:
                    DC_MEMBER(SetMapPartsFrame, width, call.ram, call.sp() + 0xc8) = r[2].uw[0];
                    r[4] = r[16];
                    if (call.callGuest(8, 0x19aa80, 0x1a07c8)) // CMapParts::GetHeight
                        return;
                L1a07c8:
                    DC_MEMBER(SetMapPartsFrame, height, call.ram, call.sp() + 0xcc) = r[2].uw[0];
                    r[30] = {};
                    goto L1a0898;
                    for (;;)
                    {
                    L1a07d8:
                        r[21] = {};
                        goto L1a0884;
                        for (;;)
                        {
                        L1a07e4:
                            r[4] = r[23];
                            if (call.callGuest(8, 0x170200, 0x1a07f0)) // CEditArea::GetUnitSize
                                return;
                        L1a07f0:
                            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(SetMapPartsFrame, width, call.ram, call.sp() + 0xc8)) >> 1) - r[30].uw[0]);
                            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[23] = bozo::fsub(call.ctx, f[22], f[0]);
                            r[4] = r[23];
                            if (call.callGuest(8, 0x170200, 0x1a081c)) // CEditArea::GetUnitSize
                                return;
                        L1a081c:
                            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(SetMapPartsFrame, height, call.ram, call.sp() + 0xcc)) >> 1) - r[21].uw[0]);
                            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[24] = bozo::fsub(call.ctx, f[20], f[0]);
                            r[4] = r[23];
                            f[12] = f[23];
                            f[13] = f[21];
                            f[14] = f[24];
                            if (call.callGuest(8, 0x16ec40, 0x1a0854)) // CEditArea::SearchPartsExtra
                                return;
                        L1a0854:
                            r[3].ud[0] = 1;
                            if (r[2].ud[0] == r[3].ud[0])
                            {
                                r[4] = r[22];
                                r[5].ud[0] = sx(call.sp() + 0xf8);
                                r[6].ud[0] = sx(call.sp() + 0xfc);
                                f[12] = f[23];
                                f[13] = f[21];
                                f[14] = f[24];
                                if (call.callGuest(8, 0x1a1290, 0x1a0880)) // CEditGround::DeleteMapParts
                                    return;
                            }
                        L1a0880:
                            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
                        L1a0884:
                            r[2].ud[0] = sd(r[21].ud[0]) < sd(sx(DC_MEMBER(SetMapPartsFrame, height, call.ram, call.sp() + 0xcc))) ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1a07e4))
                                return;
                        }
                        r[30].ud[0] = sx(r[30].uw[0] + 0x1);
                    L1a0898:
                        r[2].ud[0] = sd(r[30].ud[0]) < sd(sx(DC_MEMBER(SetMapPartsFrame, width, call.ram, call.sp() + 0xc8))) ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1a07d8))
                            return;
                    }
                }
            }
            r[4] = r[19];
            r[5] = r[16];
            r[6].ud[0] = 0x2a0;
            if (call.callGuest(8, 0x1033b0, 0x1a08bc)) // memcpy
                return;
        L1a08bc:
            r[4] = r[19];
            r[5] = r[20];
            if (call.callGuest(8, 0x19a850, 0x1a08cc)) // CMapParts::SetRotY
                return;
        L1a08cc:
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[18].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0xd0);
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x16ec90, 0x1a08e8)) // CEditArea::GetGrid
                return;
        L1a08e8:
            r[4] = r[16];
            if (call.callGuest(8, 0x19aa20, 0x1a08f4)) // CMapParts::GetWidth
                return;
        L1a08f4:
            r[21] = r[2];
            r[4] = r[16];
            if (call.callGuest(8, 0x19aa80, 0x1a0904)) // CMapParts::GetHeight
                return;
        L1a0904:
            r[16] = r[2];
            r[3].ud[0] = r[21].ud[0] & 0x1;
            if (sd(r[21].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                }
            }
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[18].uw[0]));
                if (call.callGuest(8, 0x170200, 0x1a0938)) // CEditArea::GetUnitSize
                    return;
            L1a0938:
                r[2].ud[0] = 0x3f000000;
                f[1] = bozo::fmul(call.ctx, r[2].uw[0], f[0]);
                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector3, x, call.ram, call.sp() + 0xd0), f[1]);
                DC_MEMBER(FVector3, x, call.ram, call.sp() + 0xd0) = f[0];
            }
            r[3].ud[0] = r[16].ud[0] & 0x1;
            if (sd(r[16].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                }
            }
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[18].uw[0]));
                if (call.callGuest(8, 0x170200, 0x1a0984)) // CEditArea::GetUnitSize
                    return;
            L1a0984:
                r[2].ud[0] = 0x3f000000;
                f[1] = bozo::fmul(call.ctx, r[2].uw[0], f[0]);
                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector3, z, call.ram, call.sp() + 0xd8), f[1]);
                DC_MEMBER(FVector3, z, call.ram, call.sp() + 0xd8) = f[0];
            }
            r[16].ud[0] = sx(call.sp() + 0xd4);
            r[21].ud[0] = sx(call.sp() + 0xd8);
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[18].uw[0]));
            f[12] = DC_MEMBER(FVector3, x, call.ram, call.sp() + 0xd0);
            f[13] = DC_MEMBER(FVector3, y, call.ram, r[16].uw[0]);
            f[14] = DC_MEMBER(FVector3, z, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x16ddf0, 0x1a09c0)) // CEditArea::GetAlt
                return;
        L1a09c0:
            DC_MEMBER(FVector3, y, call.ram, r[16].uw[0]) = f[0];
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[18].uw[0]));
            if (call.callGuest(8, 0x170200, 0x1a09d0)) // CEditArea::GetUnitSize
                return;
        L1a09d0:
            DC_FIELD(CMapParts, unitSize, call.ram, r[19].uw[0]) = f[0];
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x26ae40;
            r[5].ud[0] = sx(call.sp() + 0xe0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[5].uw[0], &r[2]);
            DC_MEMBER(SetMapPartsFrame, position.x, call.ram, call.sp() + 0xe0) = DC_MEMBER(FVector3, x, call.ram, call.sp() + 0xd0);
            DC_MEMBER(SetMapPartsFrame, position.y, call.ram, call.sp() + 0xe4) = DC_MEMBER(FVector3, y, call.ram, r[16].uw[0]);
            f[0] = DC_MEMBER(FVector3, z, call.ram, r[21].uw[0]);
            DC_MEMBER(SetMapPartsFrame, position.z, call.ram, call.sp() + 0xe8) = f[0];
            r[4] = r[19];
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[19].uw[0]) + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x1a0a14))
                return;
        L1a0a14:
            r[4] = r[19];
            r[5] = r[20];
            if (call.callGuest(8, 0x19a850, 0x1a0a24)) // CMapParts::SetRotY
                return;
        L1a0a24:
            r[2].ud[0] = sx(DC_MEMBER(SetMapPartsFrame, areaCode, call.ram, call.sp() + 0xc4));
            DC_FIELD(CMapParts, areaNo, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[18].uw[0]));
            r[5] = r[17];
            r[6].ud[0] = sx(r[22].uw[0] + 0x30);
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            r[7] = r[20];
            if (call.callGuest(8, 0x16e010, 0x1a0a50)) // CEditArea::SetMapParts
                return;
        L1a0a50:
            r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[19].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(DC_FIELD(CMapParts, index, call.ram, r[19].uw[0]));
                r[2].ud[0] = 6;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[4] = r[22];
                    f[12] = f[22];
                    f[13] = f[21];
                    f[14] = f[20];
                    r[5] = {};
                    r[6] = {};
                    if (call.callGuest(8, 0x1a0c10, 0x1a0a90)) // CEditGround::SetRiverParts
                        return;
                L1a0a90:
                    r[4] = r[22];
                    f[12] = f[22];
                    f[13] = f[21];
                    f[14] = f[20];
                    r[5].ud[0] = 1;
                    r[6] = {};
                    if (call.callGuest(8, 0x1a0c10, 0x1a0ab0)) // CEditGround::SetRiverParts
                        return;
                L1a0ab0:
                    r[4] = r[22];
                    f[12] = f[22];
                    f[13] = f[21];
                    f[14] = f[20];
                    r[5] = {};
                    r[6].ud[0] = 1;
                    if (call.callGuest(8, 0x1a0c10, 0x1a0ad0)) // CEditGround::SetRiverParts
                        return;
                L1a0ad0:
                    r[4] = r[22];
                    f[12] = f[22];
                    f[13] = f[21];
                    f[14] = f[20];
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x1a0c10, 0x1a0af0)) // CEditGround::SetRiverParts
                        return;
                L1a0af0:
                    r[4] = r[22];
                    f[12] = f[22];
                    f[13] = f[21];
                    f[14] = f[20];
                    r[5] = {};
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1a0c10, 0x1a0b10)) // CEditGround::SetRiverParts
                        return;
                }
            }
        L1a0b10:
            r[3].ud[0] = sx(DC_FIELD(CMapParts, partsKind, call.ram, r[19].uw[0]));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4] = r[22];
                f[12] = f[22];
                f[13] = f[21];
                f[14] = f[20];
                r[5] = {};
                r[6] = {};
                if (call.callGuest(8, 0x1a0fe0, 0x1a0b40)) // CEditGround::SetRoadParts
                    return;
            L1a0b40:
                r[4] = r[22];
                f[12] = f[22];
                f[13] = f[21];
                f[14] = f[20];
                r[5].ud[0] = 1;
                r[6] = {};
                if (call.callGuest(8, 0x1a0fe0, 0x1a0b60)) // CEditGround::SetRoadParts
                    return;
            L1a0b60:
                r[4] = r[22];
                f[12] = f[22];
                f[13] = f[21];
                f[14] = f[20];
                r[5] = {};
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x1a0fe0, 0x1a0b80)) // CEditGround::SetRoadParts
                    return;
            L1a0b80:
                r[4] = r[22];
                f[12] = f[22];
                f[13] = f[21];
                f[14] = f[20];
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x1a0fe0, 0x1a0ba0)) // CEditGround::SetRoadParts
                    return;
            L1a0ba0:
                r[4] = r[22];
                f[12] = f[22];
                f[13] = f[21];
                f[14] = f[20];
                r[5] = {};
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1a0fe0, 0x1a0bc0)) // CEditGround::SetRoadParts
                    return;
            }
        L1a0bc0:
            r[2] = r[17];
        }
    L1a0bc4:
        f[24] = DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10);
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x1a0470, 0x1a04d0, 0x1a056c, 0x1a05d0, 0x1a0618, 0x1a0640, 0x1a0690, 0x1a071c, 0x1a075c, 0x1a07b8,
               0x1a07c8, 0x1a07f0, 0x1a081c, 0x1a0854, 0x1a0880, 0x1a07e4, 0x1a07d8, 0x1a08bc, 0x1a08cc, 0x1a08e8,
               0x1a08f4, 0x1a0904, 0x1a0938, 0x1a0984, 0x1a09c0, 0x1a09d0, 0x1a0a14, 0x1a0a24, 0x1a0a50, 0x1a0a90,
               0x1a0ab0, 0x1a0ad0, 0x1a0af0, 0x1a0b10, 0x1a0b40, 0x1a0b60, 0x1a0b80, 0x1a0ba0, 0x1a0bc0);

    // CEditGround::SetRiverParts(float, float, float, int, int): it calls CEditGround::GetAreaCode, CEditArea::GetPos,
    // CEditArea::GetPartsID, CEditGround::DeleteMapParts, CEditArea::SetRiverParts, CObjectFrame::SetFrame,
    // CMapObject::GetCollisionFrame, CFrame::SetPosition and others.
    DC_ROUTINE(0x1a0c10, "SetRiverParts__11CEditGroundFfffii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1a0c58: goto L1a0c58;
        case 0x1a0c94: goto L1a0c94;
        case 0x1a0cc4: goto L1a0cc4;
        case 0x1a0d70: goto L1a0d70;
        case 0x1a0da0: goto L1a0da0;
        case 0x1a0db4: goto L1a0db4;
        case 0x1a0e58: goto L1a0e58;
        case 0x1a0e14: goto L1a0e14;
        case 0x1a0e98: goto L1a0e98;
        case 0x1a0f08: goto L1a0f08;
        case 0x1a0f20: goto L1a0f20;
        case 0x1a0fa4: goto L1a0fa4;
        default: break;
        }
        call.open(0xa0, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        r[19] = r[5];
        r[18] = r[6];
        if (call.callGuest(8, 0x1a16b0, 0x1a0c58)) // CEditGround::GetAreaCode
            return;
    L1a0c58:
        if (sd(r[2].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx((r[2].uw[0] << 2) + r[16].uw[0]);
            r[17].ud[0] = sx(DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4));
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x70);
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x16d880, 0x1a0c94)) // CEditArea::GetPos
                return;
        L1a0c94:
            DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70) + r[19].uw[0];
            r[19].ud[0] = sx(call.sp() + 0x78);
            r[2].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[19].uw[0]) + r[18].uw[0]);
            DC_MEMBER(IntVector, z, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[4] = r[17];
            r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70));
            r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[19].uw[0]));
            if (call.callGuest(8, 0x16db50, 0x1a0cc4)) // CEditArea::GetPartsID
                return;
        L1a0cc4:
            if (sd(r[2].ud[0]) < 0)
            {
                r[2] = {};
                goto L1a0fa8;
            }
            r[3].ud[0] = sx((r[2].uw[0] << 3) - r[2].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
            r[18].ud[0] = sx(r[2].uw[0] + 0x30);
            r[3].ud[0] = sx(DC_MEMBER(CMapParts, partsKind, call.ram, r[2].uw[0] + 0x148));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L1a0d30;
                }
            }
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34));
            if (r[2].ud[0] == 0)
            {
            L1a0d30:
                r[2] = {};
                goto L1a0fa8;
            }
            r[2].ud[0] = 3;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L1a0da0;
            }
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x80);
            r[6].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70));
            r[7].ud[0] = sx(DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x74));
            r[8].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[19].uw[0]));
            if (call.callGuest(8, 0x16d920, 0x1a0d70)) // CEditArea::GetPos
                return;
        L1a0d70:
            r[2].ud[0] = 0x3f800000;
            f[1] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x80));
            f[0] = DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x88);
            f[14] = bozo::fadd(call.ctx, f[1], f[0]);
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x98);
            r[6].ud[0] = sx(call.sp() + 0x9c);
            f[13] = DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x84);
            if (call.callGuest(8, 0x1a1290, 0x1a0da0)) // CEditGround::DeleteMapParts
                return;
        L1a0da0:
            r[4] = r[17];
            r[5].ud[0] = sx(DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70));
            r[6].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, r[19].uw[0]));
            if (call.callGuest(8, 0x16e470, 0x1a0db4)) // CEditArea::SetRiverParts
                return;
        L1a0db4:
            if (sd(r[2].ud[0]) < 0)
            {
                r[2] = {};
                goto L1a0fa8;
            }
            r[3].ud[0] = r[2].ud[0] & 0xff0;
            r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 4));
            r[19].ud[0] = r[2].ud[0] & 0xf;
            r[2].ud[0] = sx(r[17].uw[0] - 0x1);
            if (sd(r[2].ud[0]) >= 0)
            {
                r[2].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
                if (r[2].ud[0] != 0)
                    goto L1a0df8;
            }
            r[2] = {};
            goto L1a0fa8;
        L1a0df8:
            r[2].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[19].ud[0] = sx(0xffffffff);
            }
            r[20] = {};
            goto L1a0e5c;
            for (;;)
            {
            L1a0e14:
                r[3].ud[0] = sx(r[17].uw[0] - 0x1);
                r[3].ud[0] = sx((r[3].uw[0] << 3) - r[3].uw[0]);
                r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
                r[3].ud[0] = sx(DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34) + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
                r[2].ud[0] = sx((r[20].uw[0] << 2) + r[3].uw[0]);
                r[5].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
                r[4] = r[18];
                r[6] = r[20];
                if (call.callGuest(8, 0x1570c0, 0x1a0e58)) // CObject::SetFrame
                    return;
            L1a0e58:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L1a0e5c:
                r[2].ud[0] = sd(r[20].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1a0e14))
                    return;
            }
            r[3].ud[0] = sx(r[17].uw[0] - 0x1);
            r[3].ud[0] = sx((r[3].uw[0] << 3) - r[3].uw[0]);
            r[17].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34));
            r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            if (call.callGuest(8, 0x1574f0, 0x1a0e98)) // CMapObject::GetCollisionFrame
                return;
        L1a0e98:
            DC_MEMBER(CMapParts, collisionFrame, call.ram, r[18].uw[0] + 0xd0) = r[2].uw[0];
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CMapParts, extraModelA, call.ram, r[18].uw[0] + 0xd4) = word(call, (DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34) + r[17].uw[0]) + 0xd4);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CMapParts, extraModelB, call.ram, r[18].uw[0] + 0xd8) = word(call, (DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34) + r[17].uw[0]) + 0xd8);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34));
            r[20].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[20].uw[0]));
            if (r[4].ud[0] == 0)
            {
                r[2] = {};
            }
            else
            {
                f[12] = DC_FIELD(CMapParts, positionX, call.ram, r[20].uw[0]);
                f[13] = DC_FIELD(CMapParts, positionY, call.ram, r[20].uw[0]);
                f[14] = DC_FIELD(CMapParts, positionZ, call.ram, r[20].uw[0]);
                if (call.callGuest(8, 0x127e80, 0x1a0f08)) // CFrame::SetPosition
                    return;
            L1a0f08:
                r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[20].uw[0]));
                f[12] = DC_FIELD(CMapParts, rotationX, call.ram, r[20].uw[0]);
                f[13] = DC_FIELD(CMapParts, rotationY, call.ram, r[20].uw[0]);
                f[14] = DC_FIELD(CMapParts, rotationZ, call.ram, r[20].uw[0]);
                if (call.callGuest(8, 0x128dc0, 0x1a0f20)) // CFrame::SetRotation
                    return;
            L1a0f20:
                r[2].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[20].uw[0]));
            }
            DC_MEMBER(CMapParts, collisionFrame2, call.ram, r[18].uw[0] + 0xdc) = r[2].uw[0];
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CMapParts, subFrame, call.ram, r[18].uw[0] + 0x104) = word(call, (DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34) + r[17].uw[0]) + 0x104);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CMapParts, index, call.ram, r[18].uw[0] + 0xe8) = word(call, (r[17].uw[0] + DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34)) + 0xe8);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CMapParts, partsKind, call.ram, r[18].uw[0] + 0x118) = word(call, (r[17].uw[0] + DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34)) + 0x118);
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[2].ud[0] = sx(r[17].uw[0] + DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34));
            lq(call.ram, (r[2].uw[0] + 0x130), &r[3]);
            lq(call.ram, (r[2].uw[0] + 0x140), &r[2]);
            sq(call.ram, (r[18].uw[0] + 0x130), &r[3]);
            sq(call.ram, (r[18].uw[0] + 0x140), &r[2]);
            r[4] = r[18];
            r[5] = r[19];
            if (call.callGuest(8, 0x19a850, 0x1a0fa4)) // CMapParts::SetRotY
                return;
        L1a0fa4:
            r[2].ud[0] = 1;
        }
    L1a0fa8:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1a0c10, 0x1a0c58, 0x1a0c94, 0x1a0cc4, 0x1a0d70, 0x1a0da0, 0x1a0db4, 0x1a0e58, 0x1a0e14, 0x1a0e98,
               0x1a0f08, 0x1a0f20, 0x1a0fa4);
}
