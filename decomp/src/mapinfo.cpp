// A map's info script (LoadInfo): read by a CScriptInterpreter tag by tag (its 15 tags at 0x26A7F0: AMBIENT, LIGHT_C,
// FOG, BG_COL, PROJECTION, PEOPLE, CD, OBJ_ANIME, FIRE, FLAME, BRIGHT, DEBUG, MOTION_PARTS, WATER_SURFACE, WATER_SHAKE;
// their handlers at 0x26ADD0), each tag's handler called with its arguments. Its counters and the DEBUG flag left guest
// RAM for the native world (world.h: mapInfo...): LoadInfo, DEBUG, MOTION_PARTS and WATER_SURFACE / WATER_SHAKE are
// their only accessors. SetCameraPos puts the camera in the map's camera boxes (its 60-frame counter: cameraPosCount).
// The map's records (world.h: mapRecords, mapRecordCount; LoadData in src/editin.cpp makes them) are searched for a map
// jump near a point (SearchMapJump), the jump a character arrives at (GetMapJumpPos) and a door (GetDoorPos).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x19fb70, "LoadInfo__FPci", void, LoadInfo, (int script, int size))
    {
        Frame<0x8c0> frame;
        World &w = world();
        CScriptInterpreter_construct(frame + 0x30);
        CScriptInterpreter_SetScript(frame + 0x30, script, size);
        CScriptInterpreter_SetTAG(frame + 0x30, kTags, 15);
        *Pointer<uint8_t>(kPartsPrefix) = 0;
        w.mapInfoA = 0;
        w.mapInfoB = 0;
        w.mapInfoC = 0;
        w.mapInfoMotionParts = 0;
        w.mapInfoWater = 0;
        w.mapInfoLastWater = 0;
        w.mapInfoDebug = 0;
        while (turn(true))
        {
            int nextTAG = CScriptInterpreter_GetNextTAG(frame + 0x30);
            if (nextTAG < 0)
            {
                w.interiorObjAnimes = w.mapInfoB;
                w.mapEffectCount = w.mapInfoC;
                return;
            }
            callAt<void>(*Pointer<uint32_t>((nextTAG << 2) + kHandlers), int(frame + 0x454));
        }
    }

    // void CommandDEBUG(void **args): the DEBUG flag set.
    DC_FUNCTION(0x1a0130, "CommandDEBUG__FPPv", void, CommandDEBUG, (int args))
    {
        world().mapInfoDebug = 1;
    }

    // void CommandMOTION_PARTS(void **args): the next of four motion parts (100 bytes each from interiorInfo's +
    // 0x3D30): its name the prefix (0x1D54950) and args[0], its nine floats args[1..9] at + 0x40.
    DC_FUNCTION(0x1a0140, "CommandMOTION_PARTS__FPPv", void, CommandMOTION_PARTS2, (Pointer<InfoArgs> args))
    {
        World &w = world();
        int mapInfoMotionParts = w.mapInfoMotionParts;
        if (mapInfoMotionParts >= 4)
            return;
        int n = (mapInfoMotionParts << 2) + mapInfoMotionParts;
        int n2 = w.interiorInfo + ((n + (n << 2)) << 2) + 15664;
        w.mapInfoMotionParts = mapInfoMotionParts + 1;
        at_105568(n2);
        strcat(n2, args->args[0]);
        uint32_t n3 = 0;
        for (;;)
        {
            if (n3 >= 9)
                return;
            *Pointer<uint32_t>(n2 + 64 + 4 * n3) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4 + 4 * n3));
            n3++;
        }
    }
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
    DC_FUNCTION(0x19e1f0, "SearchMapJump__FPfPf", int, SearchMapJump, (int pos, int dir))
    {
        Frame<0x60> frame;
        World &w = world();
        Pointer<EditPartFunction> mapRecords(w.mapRecords);
        int i = 0;
        for (;;)
        {
            if (i >= w.mapRecordCount)
                return 0;
            loopTurned();
            if (mapRecords->kind == 2)
            {
                mapRecords->point.w = Float(1.0f).bits;
                CFrame_GetWorldPosition(mapRecords->frame, frame + 0x50, mapRecords.address + 64);
                w.edDoorObjects = mapRecords->id;
                if (DistVector2(pos, frame + 0x50) < 10.0f && !AngleCmp(asFloat(*Pointer<uint32_t>(dir + 4)), asFloat(mapRecords->dir.y), asFloat(*Pointer<uint32_t>(0x2a1a90))))
                    return mapRecords.address;
            }
            i++;
            mapRecords = Pointer<EditPartFunction>(mapRecords.address + 192);
        }
    }

    // void GetMapJumpPos(CCharacter *chara): the character put at the map's jump record (kind 2) numbered gp -
    // 0x6FCC: placed at its point (+ 0x40, virtual + 0x18), the point printed ("%f %f %f"-style, 0x29B320) and
    // turned to its angle (+ 0x54) plus gp - 0x7ED8's (AngleLimit; virtual + 0x30, x and z 0).
    DC_FUNCTION(0x19e2f0, "GetMapJumpPos__FP10CCharacter", void, GetMapJumpPos, (Pointer<CCharacter> chara))
    {
        World &w = world();
        Pointer<EditPartFunction> mapRecords(w.mapRecords);
        int i = 0;
        for (;;)
        {
            if (i >= w.mapRecordCount)
                return;
            loopTurned();
            if (mapRecords->kind == 2 && mapRecords->id == w.edDoorObjects)
                break;
            i++;
            mapRecords = Pointer<EditPartFunction>(mapRecords.address + 192);
        }
        callAt<void>(*Pointer<uint32_t>(chara->vtable + 24), int(chara.address), i, Float(asFloat(mapRecords->point.x)), Float(asFloat(mapRecords->point.y)), Float(asFloat(mapRecords->point.z)));
        fptodp(asFloat(mapRecords->point.x));
        fptodp(asFloat(mapRecords->point.y));
        fptodp(asFloat(mapRecords->point.z));
        at_104698(0x29b320);
        Float angleLimit = AngleLimit(asFloat(*Pointer<uint32_t>(0x2a1918)) + asFloat(mapRecords->dir.y));
        callAt<void>(*Pointer<uint32_t>(chara->vtable + 48), int(chara.address), Float(0.0f), Float(angleLimit), Float(0.0f));
    }

    // int GetDoorPos(int door, float *pos, float *dir, int *motion, int *kind): the map's door record (kind 10, or 11)
    // numbered door: its point (+ 0x40) and direction (+ 0x50) copied, its motion (+ 0x70, a float) as an int and the
    // door's motion for it (EdGetDoorMotion, kind 10 or not) stored; 1 for kind 11, else 0. -1 when none.
    DC_FUNCTION(0x19e420, "GetDoorPos__FiPfPfPiPi", int, GetDoorPos, (int door, int pos, int dir, int motion, int kind))
    {
        World &w = world();
        Pointer<EditPartFunction> mapRecords(w.mapRecords);
        int i = 0;
        for (;;)
        {
            if (i >= w.mapRecordCount)
                return -1;
            loopTurned();
            int kind2 = mapRecords->kind;
            if ((kind2 == 10 || kind2 == 11) && mapRecords->id == door)
                break;
            i++;
            mapRecords = Pointer<EditPartFunction>(mapRecords.address + 192);
        }
        sceVu0CopyVector(pos, mapRecords.address + 64);
        sceVu0CopyVector(dir, mapRecords.address + 80);
        *Pointer<uint32_t>(motion) = fptosi(asFloat(mapRecords->params.x));
        *Pointer<uint32_t>(kind) = EdGetDoorMotion(*Pointer<uint32_t>(motion), (mapRecords->kind ^ 10) < 1);
        return (mapRecords->kind ^ 11) < 1;
    }

    // void CommandAMBIENT(void **): the inside view's own AMBIENT tag: the ambient light.
    DC_FUNCTION(0x19fc50, "CommandAMBIENT__FPPv", void, CommandAMBIENT2, (Pointer<InfoArgs> a0))
    {
        World &w = world();
        Pointer<InteriorInfo>(w.interiorInfo)->ambientR = *Pointer<uint32_t>(a0->args[0]);
        Pointer<InteriorInfo>(w.interiorInfo)->ambientG = *Pointer<uint32_t>(a0->args[1]);
        Pointer<InteriorInfo>(w.interiorInfo)->ambientB = *Pointer<uint32_t>(a0->args[2]);
        Pointer<InteriorInfo>(w.interiorInfo)->ambientW = 0x43000000;
    }

    // void CommandLIGHT_C(void **): the inside view's own LIGHT_C tag: a light's colour and direction.
    DC_FUNCTION(0x19fca0, "CommandLIGHT_C__FPPv", void, CommandLIGHT_C2, (Pointer<InfoArgs> a0))
    {
        Frame<0x70> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(a0->args[6]);
        Pointer<FVector>(frame + 0x60)->x = *Pointer<uint32_t>(a0->args[0]);
        int n2 = frame + 0x64;
        Member(FVector, y, uint32_t(n2)) = *Pointer<uint32_t>(a0->args[1]);
        int n3 = frame + 0x68;
        Member(FVector, z, uint32_t(n3)) = *Pointer<uint32_t>(a0->args[2]);
        int n4 = frame + 0x6c;
        Member(FVector, w, uint32_t(n4)) = 0;
        int n5 = frame + 0x60;
        sceVu0Normalize(n5, n5);
        int n6 = n - 1;
        int n7 = n6 << 2;
        Pointer<InteriorInfo>(n7 + w.interiorInfo)->lights.dirX[0] = Pointer<FVector>(frame + 0x60)->x;
        Pointer<InteriorInfo>(n7 + w.interiorInfo)->lights.dirY[0] = Member(FVector, y, uint32_t(n2));
        Pointer<InteriorInfo>(n7 + w.interiorInfo)->lights.dirZ[0] = Member(FVector, z, uint32_t(n3));
        Pointer<InteriorInfo>(n7 + w.interiorInfo)->lights.dirW[0] = Member(FVector, w, uint32_t(n4));
        int n8 = n6 << 4;
        Pointer<InteriorInfo>(n8 + w.interiorInfo)->lights.colours[0].x = *Pointer<uint32_t>(a0->args[3]);
        Pointer<InteriorInfo>(n8 + w.interiorInfo)->lights.colours[0].y = *Pointer<uint32_t>(a0->args[4]);
        Pointer<InteriorInfo>(n8 + w.interiorInfo)->lights.colours[0].z = *Pointer<uint32_t>(a0->args[5]);
        Pointer<InteriorInfo>(n8 + w.interiorInfo)->lights.colours[0].w = Float(128.0f).bits;
    }

    // void CommandFOG(void **): the inside view's own FOG tag.
    DC_FUNCTION(0x19fdd0, "CommandFOG__FPPv", void, CommandFOG2, (Pointer<InfoArgs> a0))
    {
        World &w = world();
        Pointer<InteriorInfo>(w.interiorInfo)->fogNear = *Pointer<uint32_t>(a0->args[0]);
        Pointer<InteriorInfo>(w.interiorInfo)->fogFar = *Pointer<uint32_t>(a0->args[1]);
        Pointer<InteriorInfo>(w.interiorInfo)->fogR = *Pointer<uint8_t>(a0->args[2]);
        Pointer<InteriorInfo>(w.interiorInfo)->fogG = *Pointer<uint8_t>(a0->args[3]);
        Pointer<InteriorInfo>(w.interiorInfo)->fogB = *Pointer<uint8_t>(a0->args[4]);
        Pointer<InteriorInfo>(w.interiorInfo)->fog5 = *Pointer<uint32_t>(a0->args[5]);
        Pointer<InteriorInfo>(w.interiorInfo)->fog6 = *Pointer<uint32_t>(a0->args[6]);
    }

    // void CommandBG_COL(void **): the inside view's own BG_COL tag: the background colour.
    DC_FUNCTION(0x19fe50, "CommandBG_COL__FPPv", void, CommandBG_COL2, (Pointer<InfoArgs> a0))
    {
        World &w = world();
        Pointer<InteriorInfo>(w.interiorInfo)->bgColorR = *Pointer<uint32_t>(a0->args[0]);
        Pointer<InteriorInfo>(w.interiorInfo)->bgColorG = *Pointer<uint32_t>(a0->args[1]);
        Pointer<InteriorInfo>(w.interiorInfo)->bgColorB = *Pointer<uint32_t>(a0->args[2]);
        Pointer<InteriorInfo>(w.interiorInfo)->bgColorW = 0x43000000;
    }

    // void CommandPROJECTION(void **): the inside view's PROJECTION tag: the projection's distance.
    DC_FUNCTION(0x19fea0, "CommandPROJECTION__FPPv", void, CommandPROJECTION, (Pointer<InfoArgs> a0))
    {
        Pointer<InteriorInfo>(world().interiorInfo)->projection = *Pointer<uint32_t>(a0->args[0]);
    }

    // LoadPTS(CMapParts *, unsigned int *): it calls LoadMDSFile, CObjectFrame::SetFrame, LoadCollisionFile.
    DC_FUNCTION(0x19f6f0, "LoadPTS__FP9CMapPartsPUi", int, LoadPTS, (Pointer<CMapParts> a0, Pointer<PtsPart> a1))
    {
        Frame<0x70> frame;
        Pointer<PtsInfo> ptsInfo(a1.address + a1->infoOffset);
        int i = 0x26a7b0;
        int i2 = frame + 0x30;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        if (int(a1->lodSizes[0]) <= 0)
            return 0;
        Member(LoadPTSFrame, lods[0], frame + 0x30) = a1.address + a1->lodOffsets[0];
        if (int(a1->lodSizes[1]) > 0)
            Member(LoadPTSFrame, lods[1], frame + 0x34) = a1.address + a1->lodOffsets[1];
        if (int(a1->lodSizes[2]) > 0)
            Member(LoadPTSFrame, lods[2], frame + 0x38) = a1.address + a1->lodOffsets[2];
        if (int(a1->lodSizes[3]) > 0)
            Member(LoadPTSFrame, lods[3], frame + 0x3c) = a1.address + a1->lodOffsets[3];
        if (int(a1->extraASize) > 0)
            Member(LoadPTSFrame, extraA, frame + 0x40) = a1.address + a1->extraAOffset;
        if (int(a1->collisionSize) > 0)
            Member(LoadPTSFrame, collision, frame + 0x44) = a1.address + a1->collisionOffset;
        if (int(a1->extraBSize) > 0)
            Member(LoadPTSFrame, extraB, frame + 0x48) = a1.address + a1->extraBOffset;
        if (int(a1->subSize) > 0)
            Member(LoadPTSFrame, sub, frame + 0x4c) = a1.address + a1->subOffset;
        if (int(a1->collision2Size) > 0)
            Member(LoadPTSFrame, collision2, frame + 0x50) = a1.address + a1->collision2Offset;
        CObjectFrame_SetFrame(a0, LoadMDSFile2(Member(LoadPTSFrame, lods[0], frame + 0x30), 0x1d1b350, 0, 0, 0), 0);
        int collision = Member(LoadPTSFrame, collision, frame + 0x44);
        if (collision)
            a0->collisionFrame = LoadCollisionFile2(collision, 0x1d1b350);
        int collision2 = Member(LoadPTSFrame, collision2, frame + 0x50);
        if (collision2)
            a0->collisionFrame2 = LoadCollisionFile2(collision2, 0x1d1b350);
        else
            a0->collisionFrame2 = 0;
        int n = frame + 0x60;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x26a7e0);
        Pointer<FVector>(frame + 0x60)->x = ptsInfo->positionX;
        Member(FVector, y, frame + 0x64) = ptsInfo->positionY;
        Member(FVector, z, frame + 0x68) = ptsInfo->positionZ;
        callAt<void>(Pointer<CObjectFrameVtbl>(a0->vtable)->setPositionPtr, int(a0.address), n);
        callAt<void>(Pointer<CObjectFrameVtbl>(a0->vtable)->setRotationXyz, int(a0.address), Float(asFloat(ptsInfo->rotationX)), Float(asFloat(ptsInfo->rotationY)), Float(asFloat(ptsInfo->rotationZ)));
        return 0;
    }

    // GetFuncPoint(int, unsigned int *, EPARTS_FUNC_DATA *): a leaf (no calls).
    DC_FUNCTION(0x19f930, "GetFuncPoint__FiPUiP16EPARTS_FUNC_DATA", int, GetFuncPoint, (int a0, Pointer<PtsPart> a1, Pointer<EditPartFunction> a2))
    {
        Pointer<PtsInfo> ptsInfo(a1.address + a1->infoOffset);
        int i = ptsInfo.address + ptsInfo->functions;
        int i2 = 0;
        for (;;)
        {
            int functionCount = ptsInfo->functionCount;
            if (i2 >= functionCount)
                return functionCount;
            loopTurned();
            int i3 = 24;
            int i4 = i;
            int i5 = a2.address;
            do
            {
                int n = *Pointer<uint32_t>(i4);
                int n2 = *Pointer<uint32_t>(i4 + 4);
                i4 += 8;
                i3--;
                *Pointer<uint32_t>(i5) = n;
                *Pointer<uint32_t>(i5 + 4) = n2;
                i5 += 8;
            } while (turn(i3 > 0));
            i += 192;
            a2->frame = a0;
            i2++;
            a2 = Pointer<EditPartFunction>(a2.address + 192);
        }
    }

    // setTexAnim(): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, fptosi, CTextureManager::GetTexture and others.
    DC_FUNCTION(0x19f9b0, "setTexAnim__Fv", int, setTexAnim, ())
    {
        Frame<0x30> frame;
        World &w = world();
        Float setTexAnimTime = asFloat(w.setTexAnimTime);
        if (setTexAnimTime < 7.0f)
            w.setTexAnimTime = (setTexAnimTime + asFloat(*Pointer<uint32_t>(0x2a1a8c))).bits;
        else
            w.setTexAnimTime = 0;
        w.setTexAnimCount = fptosi(asFloat(w.setTexAnimTime));
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29b368, -1);
        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x29b378, -1);
        if (!texture2)
            return texture22;
        if (!texture22)
            return texture22;
        Pointer<IntRect>(frame + 0x20)->x = 0;
        Member(IntRect, y, frame + 0x24) = w.setTexAnimCount << 6;
        Member(IntRect, w, frame + 0x28) = 64;
        Member(IntRect, h, frame + 0x2c) = 64;
        return MGMoveImage(texture2 + 40, frame + 0x20, texture22 + 40, 0, 0, 0);
    }

    // CommandPEOPLE(void **): a leaf (no calls).
    DC_FUNCTION(0x19fec0, "CommandPEOPLE__FPPv", void, CommandPEOPLE2, (int a0))
    {

    }

    // CommandCD(void **): it calls GetEditDataDir, strcat.
    DC_FUNCTION(0x19fed0, "CommandCD__FPPv", int, CommandCD2, (Pointer<InfoArgs> a0))
    {
        GetEditDataDir(0x1d54950);
        strcat(0x1d54950, 0x29b420);
        return strcat(0x1d54950, a0->args[0]);
    }

    // CommandOBJ_ANIME(void **): a leaf (no calls).
    DC_FUNCTION(0x19ff30, "CommandOBJ_ANIME__FPPv", void, CommandOBJ_ANIME2, (int a0))
    {

    }

    // SetEffect(EFFECT_TYPE, char *, float *, float *, float *): a leaf (no calls).
    DC_FUNCTION(0x19ff40, "SetEffect__F11EFFECT_TYPEPcPfPfPf", void, SetEffect, (int a0, int a1, int a2, int a3, int a4))
    {

    }

    // CommandFIRE(void **): it calls SetEffect.
    DC_FUNCTION(0x19ff50, "CommandFIRE__FPPv", void, CommandFIRE2, (Pointer<InfoArgs> a0))
    {
        Frame<0x40> frame;
        int n = frame + 0x30;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x26ae10);
        Pointer<FVector>(frame + 0x10)->x = *Pointer<uint32_t>(a0->args[1]);
        Member(FVector, y, frame + 0x14) = *Pointer<uint32_t>(a0->args[2]);
        Member(FVector, z, frame + 0x18) = *Pointer<uint32_t>(a0->args[3]);
        Member(FVector, w, frame + 0x1c) = Float(1.0f).bits;
        Pointer<FVector>(frame + 0x20)->x = *Pointer<uint32_t>(a0->args[4]);
        Member(FVector, y, frame + 0x24) = *Pointer<uint32_t>(a0->args[4]);
        Member(FVector, z, frame + 0x28) = *Pointer<uint32_t>(a0->args[4]);
        SetEffect(1, a0->args[0], frame + 0x10, frame + 0x20, n);
    }

    // CommandFLAME(void **): it calls SetEffect.
    DC_FUNCTION(0x19fff0, "CommandFLAME__FPPv", void, CommandFLAME2, (Pointer<InfoArgs> a0))
    {
        Frame<0x40> frame;
        int n = frame + 0x30;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x26ae20);
        Pointer<FVector>(frame + 0x10)->x = *Pointer<uint32_t>(a0->args[1]);
        Member(FVector, y, frame + 0x14) = *Pointer<uint32_t>(a0->args[2]);
        Member(FVector, z, frame + 0x18) = *Pointer<uint32_t>(a0->args[3]);
        Member(FVector, w, frame + 0x1c) = Float(1.0f).bits;
        Pointer<FVector>(frame + 0x20)->x = *Pointer<uint32_t>(a0->args[4]);
        Member(FVector, y, frame + 0x24) = *Pointer<uint32_t>(a0->args[4]);
        Member(FVector, z, frame + 0x28) = *Pointer<uint32_t>(a0->args[4]);
        SetEffect(2, a0->args[0], frame + 0x10, frame + 0x20, n);
    }

    // CommandBRIGHT(void **): it calls SetEffect.
    DC_FUNCTION(0x1a0090, "CommandBRIGHT__FPPv", void, CommandBRIGHT2, (Pointer<InfoArgs> a0))
    {
        Frame<0x40> frame;
        int n = frame + 0x30;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x26ae30);
        Pointer<FVector>(frame + 0x10)->x = *Pointer<uint32_t>(a0->args[1]);
        Member(FVector, y, frame + 0x14) = *Pointer<uint32_t>(a0->args[2]);
        Member(FVector, z, frame + 0x18) = *Pointer<uint32_t>(a0->args[3]);
        Member(FVector, w, frame + 0x1c) = Float(1.0f).bits;
        Pointer<FVector>(frame + 0x20)->x = *Pointer<uint32_t>(a0->args[4]);
        Member(FVector, y, frame + 0x24) = *Pointer<uint32_t>(a0->args[4]);
        Member(FVector, z, frame + 0x28) = *Pointer<uint32_t>(a0->args[4]);
        SetEffect(3, a0->args[0], frame + 0x10, frame + 0x20, n);
    }

    // CEditGround::SetMapParts(int, float, float, float, int): it calls CEditGround::CheckEffect,
    // CEditGround::GetAreaCode, CEditArea::CheckParts, CEditArea::SearchPartsID, CheckDelete, CMapParts::GetRotY,
    // CEditPartsInfo::GetPartsInfo, CMapParts::GetWidth and others.
    DC_FUNCTION(0x1a0470, "SetMapParts__11CEditGroundFifffi", int, CEditGround_SetMapParts, (Pointer<CEditGround> self, int a1, Float a2, Float a3, Float a4, int a5))
    {
        Frame<0x100> frame;
        int partsNo, rotY, n, partsTable, n2, n3, n4, areas, parts, partsID;
        int partsKind, n5, n6, partsInfo, placedCount, i, i2, width2, height2, i3;
        int i4, n7, n8, n9;
        Pointer<CMapParts> mapParts, mapParts2;
        uint32_t areaCode, width, height;
        Pointer<CEditGround> editGround;
        Pointer<EditPartRecord> partsInfo2;
        Float f, f2, f3, f4;
        partsNo = a1;
        rotY = a5;
        if (CEditGround_CheckEffect(self))
            n = -1;
        else if (partsNo >= 0 && partsNo < 24)
        {
            partsTable = self->partsTable;
            if (!partsTable)
                n = -1;
            else
            {
                n2 = (partsNo << 3) - partsNo;
                mapParts = Pointer<CMapParts>(partsTable + (((n2 << 2) - n2) << 5));
                if (int(mapParts->index) < 0)
                    n = -1;
                else
                {
                    areaCode = CEditGround_GetAreaCode(self, a2, a3, a4);
                    n3 = areaCode;
                    if (n3 < 0)
                        n = -1;
                    else
                    {
                        editGround = Pointer<CEditGround>((n3 << 2) + self.address);
                        n4 = editGround.address + 4;
                        areas = editGround->areas[0];
                        if (!mapParts->partsInfo)
                            n = -1;
                        else
                        {
                            parts = CEditArea_CheckParts(areas, mapParts, a2, a3, a4, rotY);
                            mapParts2 = Pointer<CMapParts>(self.address + 48);
                            partsID = -1;
                            partsKind = mapParts->partsKind;
                            if (partsKind != 5 && partsKind != 3)
                            {
                                if (!parts)
                                {
                                    n = -1;
                                    goto L1;
                                }
                            }
                            else
                            {
                                partsID = CEditArea_SearchPartsID(Element(CEditGround, areas, uint32_t(n4)), a2, a3, a4);
                                if (partsID >= 0 && !CheckDelete(areas, mapParts, a2, a3, a4))
                                {
                                    n5 = (partsID << 3) - partsID;
                                    n6 = (((n5 << 2) - n5) << 5) + self.address;
                                    if (Member(CMapParts, partsKind, uint32_t(n6 + 328)) != 2 || Member(CMapParts, index, uint32_t(n6 + 280)) != 1)
                                    {
                                        n = -1;
                                        goto L1;
                                    }
                                    mapParts2 = Pointer<CMapParts>(n6 + 48);
                                    rotY = CMapParts_GetRotY(mapParts2);
                                    if (mapParts->partsKind != 5)
                                        mapParts = Pointer<CMapParts>(self->riverParts + 4032);
                                    partsNo = mapParts->partsNo;
                                }
                                else if (mapParts->partsKind != 1)
                                {
                                    n = -1;
                                    goto L1;
                                }
                            }
                            partsInfo = self->partsInfo;
                            if (partsInfo)
                            {
                                partsInfo2 = Pointer<EditPartRecord>(CEditPartsInfo_GetPartsInfo(partsInfo, partsNo));
                                if (partsInfo2)
                                {
                                    placedCount = partsInfo2->placedCount;
                                    if (placedCount == partsInfo2->totalCount)
                                    {
                                        n = -1;
                                        goto L1;
                                    }
                                    partsInfo2->placedCount = placedCount + 1;
                                }
                            }
                            if (partsID < 0)
                            {
                                for (partsID = 0; turn(partsID < 128); partsID++)
                                {
                                    if (int(mapParts2->index) < 0)
                                        break;
                                    mapParts2 = Pointer<CMapParts>(mapParts2.address + 672);
                                }
                                if (partsID == 128)
                                {
                                    n = -1;
                                    goto L1;
                                }
                            }
                            if (parts && mapParts->partsKind != 1)
                            {
                                width = CMapParts_GetWidth(mapParts);
                                height = CMapParts_GetHeight(mapParts);
                                for (i = 0; turn(i < int(width)); i++)
                                {
                                    for (i2 = 0; turn(i2 < int(height)); i2++)
                                    {
                                        f = a2 - Float((int(width) >> 1) - i) * CEditArea_GetUnitSize(areas);
                                        f2 = a4 - Float((int(height) >> 1) - i2) * CEditArea_GetUnitSize(areas);
                                        if (CEditArea_SearchPartsExtra(areas, f, a3, f2) == 1)
                                            CEditGround_DeleteMapParts(self, frame + 0xf8, frame + 0xfc, f, a3, f2);
                                    }
                                }
                            }
                            at_1033b0(mapParts2.address, mapParts.address, 672);
                            CMapParts_SetRotY(mapParts2, rotY);
                            CEditArea_GetGrid(Element(CEditGround, areas, uint32_t(n4)), frame + 0xd0, a2, a3, a4);
                            width2 = CMapParts_GetWidth(mapParts);
                            height2 = CMapParts_GetHeight(mapParts);
                            i3 = width2 & 1;
                            if (width2 < 0 && i3)
                                i3 -= 2;
                            if (i3 == 1)
                            {
                                f3 = 0.5f * CEditArea_GetUnitSize(Element(CEditGround, areas, uint32_t(n4)));
                                Pointer<FVector3>(frame + 0xd0)->x = (asFloat(Pointer<FVector3>(frame + 0xd0)->x) + f3).bits;
                            }
                            i4 = height2 & 1;
                            if (height2 < 0 && i4)
                                i4 -= 2;
                            if (i4 == 1)
                            {
                                f4 = 0.5f * CEditArea_GetUnitSize(Element(CEditGround, areas, uint32_t(n4)));
                                Member(FVector3, z, frame + 0xd8) = (asFloat(Member(FVector3, z, frame + 0xd8)) + f4).bits;
                            }
                            n7 = frame + 0xd4;
                            n8 = frame + 0xd8;
                            Member(FVector3, y, uint32_t(n7)) = CEditArea_GetAlt2(Element(CEditGround, areas, uint32_t(n4)), asFloat(Pointer<FVector3>(frame + 0xd0)->x), asFloat(Member(FVector3, y, uint32_t(n7))), asFloat(Member(FVector3, z, uint32_t(n8)))).bits;
                            mapParts2->unitSize = CEditArea_GetUnitSize(Element(CEditGround, areas, uint32_t(n4))).bits;
                            n9 = frame + 0xe0;
                            *Pointer<Quad>(n9) = *Pointer<Quad>(0x26ae40);
                            Member(SetMapPartsFrame, position.x, frame + 0xe0) = Pointer<FVector3>(frame + 0xd0)->x;
                            Member(SetMapPartsFrame, position.y, frame + 0xe4) = Member(FVector3, y, uint32_t(n7));
                            Member(SetMapPartsFrame, position.z, frame + 0xe8) = Member(FVector3, z, uint32_t(n8));
                            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts2->vtable)->setPositionPtr, int(mapParts2.address), n9);
                            CMapParts_SetRotY(mapParts2, rotY);
                            mapParts2->areaNo = areaCode;
                            CEditArea_SetMapParts(Element(CEditGround, areas, uint32_t(n4)), partsID, self.address + 48, a2, a3, a4, rotY);
                            if (mapParts2->partsKind == 2 && mapParts2->index != 6)
                            {
                                CEditGround_SetRiverParts(self, a2, a3, a4, 0, 0);
                                CEditGround_SetRiverParts(self, a2, a3, a4, 1, 0);
                                CEditGround_SetRiverParts(self, a2, a3, a4, 0, 1);
                                CEditGround_SetRiverParts(self, a2, a3, a4, -1, 0);
                                CEditGround_SetRiverParts(self, a2, a3, a4, 0, -1);
                            }
                            if (mapParts2->partsKind == 1)
                            {
                                CEditGround_SetRoadParts(self, a2, a3, a4, 0, 0);
                                CEditGround_SetRoadParts(self, a2, a3, a4, 1, 0);
                                CEditGround_SetRoadParts(self, a2, a3, a4, 0, 1);
                                CEditGround_SetRoadParts(self, a2, a3, a4, -1, 0);
                                CEditGround_SetRoadParts(self, a2, a3, a4, 0, -1);
                            }
                            n = partsID;
                        }
                    }
                }
            }
        }
        else
            n = -1;
    L1:
        return n;
    }

    // CEditGround::SetRiverParts(float, float, float, int, int): it calls CEditGround::GetAreaCode, CEditArea::GetPos,
    // CEditArea::GetPartsID, CEditGround::DeleteMapParts, CEditArea::SetRiverParts, CObjectFrame::SetFrame,
    // CMapObject::GetCollisionFrame, CFrame::SetPosition and others.
    DC_FUNCTION(0x1a0c10, "SetRiverParts__11CEditGroundFfffii", int, CEditGround_SetRiverParts, (Pointer<CEditGround> self, Float a1, Float a2, Float a3, int a4, int a5))
    {
        Frame<0xa0> frame;
        int areaCode = CEditGround_GetAreaCode(self, a1, a2, a3);
        int n;
        if (areaCode < 0)
            n = 0;
        else
        {
            int areas = self->areas[areaCode];
            CEditArea_GetPos(areas, frame + 0x70, a1, a2, a3);
            Pointer<IntVector>(frame + 0x70)->x += a4;
            int n2 = frame + 0x78;
            Member(IntVector, z, uint32_t(n2)) += a5;
            int partsID = CEditArea_GetPartsID(areas, Pointer<IntVector>(frame + 0x70)->x, Member(IntVector, z, uint32_t(n2)));
            if (partsID < 0)
                n = 0;
            else
            {
                int n3 = (partsID << 3) - partsID;
                int n4 = self.address + (((n3 << 2) - n3) << 5);
                Pointer<CMapParts> mapParts(n4 + 48);
                int partsKind = Member(CMapParts, partsKind, uint32_t(n4 + 328));
                if ((partsKind == 2 || partsKind == 3 || partsKind == 5) && self->riverParts)
                {
                    if (partsKind == 3 || partsKind == 5)
                    {
                        CEditArea_GetPos2(areas, frame + 0x80, Pointer<IntVector>(frame + 0x70)->x, Member(IntVector, y, frame + 0x74), Member(IntVector, z, uint32_t(n2)));
                        CEditGround_DeleteMapParts(self, frame + 0x98, frame + 0x9c, 1.0f + asFloat(Pointer<FVector3>(frame + 0x80)->x), asFloat(Member(FVector3, y, frame + 0x84)), 1.0f + asFloat(Member(FVector3, z, frame + 0x88)));
                    }
                    int setRiverParts = CEditArea_SetRiverParts(areas, Pointer<IntVector>(frame + 0x70)->x, Member(IntVector, z, uint32_t(n2)));
                    if (setRiverParts < 0)
                        n = 0;
                    else
                    {
                        int n5 = (setRiverParts & 4080) >> 4;
                        int n6 = setRiverParts & 15;
                        int n7 = n5 - 1;
                        if (n7 >= 0 && n7 < 16)
                        {
                            if (n6 >= 3)
                                n6 = -1;
                            for (int i = 0; turn(i < 4); i++)
                            {
                                int n8 = n5 - 1;
                                int n9 = (n8 << 3) - n8;
                                CObjectFrame_SetFrame(mapParts, *Pointer<uint32_t>((i << 2) + (self->riverParts + (((n9 << 2) - n9) << 5)) + 176), i);
                            }
                            int n10 = n5 - 1;
                            int n11 = (n10 << 3) - n10;
                            int n12 = ((n11 << 2) - n11) << 5;
                            mapParts->collisionFrame = CMapObject_GetCollisionFrame(self->riverParts + n12);
                            mapParts->extraModelA = *Pointer<uint32_t>(self->riverParts + n12 + 212);
                            mapParts->extraModelB = *Pointer<uint32_t>(self->riverParts + n12 + 216);
                            Pointer<CMapParts> mapParts2(self->riverParts + n12);
                            int collisionFrame2 = mapParts2->collisionFrame2;
                            int collisionFrame22;
                            if (!collisionFrame2)
                                collisionFrame22 = 0;
                            else
                            {
                                CFrame_SetPosition2(collisionFrame2, asFloat(mapParts2->positionX), asFloat(mapParts2->positionY), asFloat(mapParts2->positionZ));
                                CFrame_SetRotation(mapParts2->collisionFrame2, asFloat(mapParts2->rotationX), asFloat(mapParts2->rotationY), asFloat(mapParts2->rotationZ));
                                collisionFrame22 = mapParts2->collisionFrame2;
                            }
                            mapParts->collisionFrame2 = collisionFrame22;
                            mapParts->subFrame = *Pointer<uint32_t>(self->riverParts + n12 + 260);
                            mapParts->index = *Pointer<uint32_t>(n12 + self->riverParts + 232);
                            mapParts->partsKind = *Pointer<uint32_t>(n12 + self->riverParts + 280);
                            int n13 = n12 + self->riverParts;
                            Quad quad = *Pointer<Quad>(n13 + 320);
                            *Pointer<Quad>(mapParts.address + 304) = *Pointer<Quad>(n13 + 304);
                            *Pointer<Quad>(mapParts.address + 320) = quad;
                            CMapParts_SetRotY(mapParts, n6);
                            n = 1;
                        }
                        else
                            n = 0;
                    }
                }
                else
                    n = 0;
            }
        }
        return n;
    }
}
