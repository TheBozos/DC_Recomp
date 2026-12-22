// The dungeon script's body colour commands (_SET_BODY_COL, _SET_BODY_COL_PARA): a frame of the current monster unit
// (the unit table at 0x2A34D0, its current unit at +0x90, 0x510 bytes each) found by name and given a colour, kept
// in the first of its 16 colour slots that is free; then the slot's parameters, five at 100, six at 100, which
// _SET_BODY_COL_PARA sets one at a time (below 10 counted from the five's start, from 10 the six's).
// The slot set last (-1 when the frame was not found) left guest RAM for the native world (world.h: bodyColourSlot):
// these two commands are its only reader and writer.
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        constexpr uint32_t kGetStackInt = 0x1e1640, kGetStackFloat = 0x1e1690, kGetStackString = 0x1e16c0,
                           kSearchFrame = 0x128700, kPrintf = 0x104698;
    }

    // int _SET_BODY_COL(RS_STACKDATA *args, int count): 1. The frame's name, then its colour (r, and g, b when four
    // arguments are given, else 0). s0 the name; s1 the slot; s2 the unit; s3 the slot x 4; s4 the unit's offset;
    // f20..f22 the colour (saved at sp + 0, 4, 8).
    DC_FUNCTION(0x1e39f0, "_SET_BODY_COL__FP12RS_STACKDATAi", int, _SET_BODY_COL, (int args, int count))
    {
        World &w = world();
        int n, stackString3, n2, currentUnit, i, nowMonstorUnit, n3, n4, n5, frame;
        int i2, i3;
        Float stackFloat3, stackFloat32, stackFloat33;
        n = args + 8;
        stackString3 = GetStackString3(args);
        n2 = n + 8;
        stackFloat3 = GetStackFloat3(n);
        stackFloat32 = 0.0f;
        stackFloat33 = 0.0f;
        if (count == 4)
        {
            stackFloat32 = GetStackFloat3(n2);
            stackFloat33 = GetStackFloat3(n2 + 8);
        }
        currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        i = 0;
        for (;;)
        {
            if (i >= 16)
                goto L1;
            loopTurned();
            nowMonstorUnit = w.nowMonstorUnit;
            n3 = (currentUnit << 3) + currentUnit;
            n4 = (n3 + (n3 << 3)) << 4;
            n5 = i << 2;
            if (!Element(MonsterUnitWork, used, uint32_t(n5 + (n4 + nowMonstorUnit) + 0x55450)))
            {
                frame = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(currentUnit * 13584 + nowMonstorUnit + 0x1fd8c)), stackString3);
                if (frame)
                    break;
                at_104698(0x29d090 /* "[%d]body col -> %s\n" */);
                w.bodyColourSlot = -1;
            }
            i++;
        }
        *Pointer<uint32_t>(n5 + (n4 + w.nowMonstorUnit) + 0x55450) = 1;
        *Pointer<uint32_t>(n5 + (n4 + w.nowMonstorUnit) + 0x55350) = frame;
        *Pointer<uint32_t>(n5 + (n4 + w.nowMonstorUnit) + 0x55390) = stackFloat3.bits;
        *Pointer<uint32_t>(n5 + (n4 + w.nowMonstorUnit) + 0x553d0) = stackFloat32.bits;
        *Pointer<uint32_t>(n5 + (n4 + w.nowMonstorUnit) + 0x55410) = stackFloat33.bits;
        for (i2 = 0; turn(i2 < 5); i2++)
            Element(MonsterUnitWork, para5, uint32_t((i2 << 2) + ((((i << 2) + i) << 2) + (n4 + w.nowMonstorUnit)) + 0x55490)) = 100;
        for (i3 = 0; turn(i3 < 6); i3++)
            Element(MonsterUnitWork, charRate, uint32_t((i3 << 2) + ((((i << 1) + i) << 3) + (n4 + w.nowMonstorUnit)) + 0x555d0)) = 100;
        w.bodyColourSlot = i;
    L1:
        return 1;
    }

    // int _SET_BODY_COL_PARA(RS_STACKDATA *args, int count): 1. Parameter i of the slot set last to value: below 10
    // word i from the five's start, from 10 word i - 10 of the six's; nothing when the last _SET_BODY_COL found no
    // frame. s0 i; s1 the next argument.
    DC_FUNCTION(0x1e3ca0, "_SET_BODY_COL_PARA__FP12RS_STACKDATAi", int, _SET_BODY_COL_PARA, (int args, int count))
    {
        World &w = world();
        int stackInt3 = GetStackInt3(args);
        int stackInt32 = GetStackInt3(args + 8);
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int bodyColourSlot = w.bodyColourSlot;
        if (bodyColourSlot == -1)
            return 1;
        if (stackInt3 < 10)
        {
            int n = (currentUnit << 3) + currentUnit;
            Element(MonsterUnitWork, para5, uint32_t((stackInt3 << 2) + ((((bodyColourSlot << 2) + bodyColourSlot) << 2) + (((n + (n << 3)) << 4) + nowMonstorUnit.address)) + 0x55490)) = stackInt32;
        }
        if (stackInt3 < 10)
            return 1;
        int n2 = (currentUnit << 3) + currentUnit;
        int bodyColourSlot2 = w.bodyColourSlot;
        *Pointer<uint32_t>((stackInt3 << 2) + ((((bodyColourSlot2 << 1) + bodyColourSlot2) << 3) + (((n2 + (n2 << 3)) << 4) + w.nowMonstorUnit)) + 0x555a8) = stackInt32;
        return 1;
    }
}
