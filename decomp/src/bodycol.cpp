// The dungeon script's body colour commands (_SET_BODY_COL, _SET_BODY_COL_PARA): a frame of the current monster unit
// (the unit table at 0x2A34D0, its current unit at +0x90, 0x510 bytes each) found by name and given a colour, kept
// in the first of its 16 colour slots that is free; then the slot's parameters, five at 100, six at 100, which
// _SET_BODY_COL_PARA sets one at a time (below 10 counted from the five's start, from 10 the six's).
// The slot set last (-1 when the frame was not found) left guest RAM for the native world (world.h: bodyColourSlot):
// these two commands are its only reader and writer.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // int _SET_BODY_COL(RS_STACKDATA *args, int count): 1. The frame's name, then its colour (r, and g, b when four
    // arguments are given, else 0). s0 the name; s1 the slot; s2 the unit; s3 the slot x 4; s4 the unit's offset;
    // f20..f22 the colour (saved at sp + 0, 4, 8).
    DC_FUNCTION(0x1e39f0, "_SET_BODY_COL__FP12RS_STACKDATAi", int, _SET_BODY_COL, (int args, int count2))
    {
        World &w = world();
        int n = args + 8;
        int stackString3 = GetStackString3(args);
        int n2 = n + 8;
        Float stackFloat3 = GetStackFloat3(n);
        Float stackFloat32 = 0.0f;
        Float stackFloat33 = 0.0f;
        if (count2 == 4)
        {
            stackFloat32 = GetStackFloat3(n2);
            stackFloat33 = GetStackFloat3(n2 + 8);
        }
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int i = 0;
        int frame2;
        for (;;)
        {
            if (i >= 16)
                return 1;
            loopTurned();
            int nowMonstorUnit = w.nowMonstorUnit.address;
            if (!Element(MonsterUnitWork, used, uint32_t(i * 4 + (currentUnit * 1296 + nowMonstorUnit) + 0x55450)))
            {
                frame2 = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(currentUnit * 13584 + nowMonstorUnit + 0x1fd8c)), stackString3);
                if (frame2)
                    break;
                printf(int(0x29d090 /* "[%d]body col -> %s\n" */), int(w.nowMonstorUnit->slots[currentUnit].baseModel), stackString3);
                w.bodyColourSlot = -1;
            }
            i++;
        }
        w.nowMonstorUnit->work[currentUnit].used[i] = 1;
        w.nowMonstorUnit->work[currentUnit].frame[i] = Pointer<CFrame>(frame2);
        w.nowMonstorUnit->work[currentUnit].radius[i] = stackFloat3;
        w.nowMonstorUnit->work[currentUnit].frameFrom[i] = stackFloat32;
        w.nowMonstorUnit->work[currentUnit].frameTo[i] = stackFloat33;
        for (int i2 = 0; turn(i2 < 5); i2++)
            w.nowMonstorUnit->work[currentUnit].para5[i2 + i * 5] = 100;
        for (int i2 = 0; turn(i2 < 6); i2++)
            w.nowMonstorUnit->work[currentUnit].charRate[i2 + i * 6] = 100;
        w.bodyColourSlot = i;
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
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int bodyColourSlot = w.bodyColourSlot;
        if (bodyColourSlot == -1)
            return 1;
        if (stackInt3 < 10)
            nowMonstorUnit->work[currentUnit].para5[stackInt3 + bodyColourSlot * 5] = stackInt32;
        if (stackInt3 < 10)
            return 1;
        w.nowMonstorUnit->work[currentUnit].para5[stackInt3 + w.bodyColourSlot * 6 + 70] = stackInt32;
        return 1;
    }
}
