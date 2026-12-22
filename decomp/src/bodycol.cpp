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
    DC_FUNCTION(0x1e39f0, "_SET_BODY_COL__FP12RS_STACKDATAi", int, _SET_BODY_COL, (Pointer<ScriptStackData> args, int count2))
    {
        World &w = world();
        int stackString = GetStackString3(args);
        Float stackFloat = GetStackFloat3(args + 1);
        Float stackFloat2 = 0.0f;
        Float stackFloat3 = 0.0f;
        if (count2 == 4)
        {
            stackFloat2 = GetStackFloat3(args + 2);
            stackFloat3 = GetStackFloat3(args + 3);
        }
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int bodyColourSlot = 0;
        Pointer<CFrame> frame2;
        for (;;)
        {
            if (bodyColourSlot >= 16)
                return 1;
            loopTurned();
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            if (!nowMonstorUnit->work[currentUnit].used[bodyColourSlot])
            {
                frame2 = CFrame_SearchFrame(nowMonstorUnit->units[currentUnit].charas[0].rootFrame, stackString);
                if (frame2)
                    break;
                printf(0x29d090 /* "[%d]body col -> %s\n" */, w.nowMonstorUnit->slots[currentUnit].baseModel, stackString);
                w.bodyColourSlot = -1;
            }
            bodyColourSlot++;
        }
        w.nowMonstorUnit->work[currentUnit].used[bodyColourSlot] = 1;
        w.nowMonstorUnit->work[currentUnit].frame[bodyColourSlot] = frame2;
        w.nowMonstorUnit->work[currentUnit].radius[bodyColourSlot] = stackFloat;
        w.nowMonstorUnit->work[currentUnit].frameFrom[bodyColourSlot] = stackFloat2;
        w.nowMonstorUnit->work[currentUnit].frameTo[bodyColourSlot] = stackFloat3;
        for (int i = 0; turn(i < 5); i++)
            w.nowMonstorUnit->work[currentUnit].para5[i + bodyColourSlot * 5] = 100;
        for (int i = 0; turn(i < 6); i++)
            w.nowMonstorUnit->work[currentUnit].charRate[i + bodyColourSlot * 6] = 100;
        w.bodyColourSlot = bodyColourSlot;
        return 1;
    }

    // int _SET_BODY_COL_PARA(RS_STACKDATA *args, int count): 1. Parameter i of the slot set last to value: below 10
    // word i from the five's start, from 10 word i - 10 of the six's; nothing when the last _SET_BODY_COL found no
    // frame. s0 i; s1 the next argument.
    DC_FUNCTION(0x1e3ca0, "_SET_BODY_COL_PARA__FP12RS_STACKDATAi", int, _SET_BODY_COL_PARA, (Pointer<ScriptStackData> args, int count2))
    {
        World &w = world();
        int stackInt = GetStackInt3(args);
        int stackInt2 = GetStackInt3(args + 1);
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int bodyColourSlot = w.bodyColourSlot;
        if (bodyColourSlot == -1)
            return 1;
        if (stackInt < 10)
            nowMonstorUnit->work[currentUnit].para5[stackInt + bodyColourSlot * 5] = stackInt2;
        if (stackInt < 10)
            return 1;
        w.nowMonstorUnit->work[currentUnit].para5[stackInt + w.bodyColourSlot * 6 + 70] = stackInt2;
        return 1;
    }
}
