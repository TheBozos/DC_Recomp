// The dungeon's monster script commands (each _NAME(RS_STACKDATA *, int) returns 1): the current monster unit's
// motion, move, rotation, position, collisions, damage, shots, sounds, status and lock-on, the distances and
// directions to the player and the objects, the script's globals. Each reaches its unit through the units' table
// (world.h: nowMonstorUnit) and its current unit (+ 0x90, 0x510 bytes each). The body colour commands are in
// bodycol.cpp.
#include "dc/decomp/ps2float.h"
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

    // int _CHK_MOTION_FRM(RS_STACKDATA *, int): the monster script's CHK_MOTION_FRM.
    DC_FUNCTION(0x1e1b90, "_CHK_MOTION_FRM__FP12RS_STACKDATAi", int, _CHK_MOTION_FRM, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        Float motionFrame = nowMonstorUnit->units[currentUnit].charas[0].motionFrame;
        Float endFrame = Float(nowMonstorUnit->units[currentUnit].charas[0].keyData->motions[int(nowMonstorUnit->units[currentUnit].charas[0].motionNo)].endFrame);
        int argCount2 = 0;
        if (motionFrame >= endFrame - 1.0f && motionFrame < endFrame)
            argCount2 = 1;
        SetStack5(args, argCount2);
        if (argCount != 2)
            return 1;
        SetStack6(args + 1, motionFrame);
        return 1;
    }

    // int _CHK_MOVE(RS_STACKDATA *, int): the monster script's CHK_MOVE.
    DC_FUNCTION(0x1e2120, "_CHK_MOVE__FP12RS_STACKDATAi", int, _CHK_MOVE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> out(frame + 0x30);
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int argCount2 = 0;
        if (0.0f == nowMonstorUnit->slots[currentUnit].move)
            argCount2 = 1;
        SetStack5(args, argCount2);
        if (argCount != 2)
            return 1;
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        nowMonstorUnit2->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit2, units[currentUnit]), out);
        SetStack6(args + 1, DistVector2(AddressOf(w.nowMonstorUnit, slots[currentUnit].dirX), out));
        return 1;
    }

    // int _CHK_MOVE_INFO(RS_STACKDATA *, int): the monster script's CHK_MOVE_INFO.
    DC_FUNCTION(0x1e2920, "_CHK_MOVE_INFO__FP12RS_STACKDATAi", int, _CHK_MOVE_INFO, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x70> frame;
        Pointer<ChkMoveInfoScriptFrame> chkMoveInfoScriptFrame(frame + 0x0);
        Pointer<FVector> out(frame + 0x40);
        Pointer<FVector> q(frame + 0x50);
        Pointer<FVector> vector(frame + 0x60);
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int argCount2 = 1;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[currentUnit]), out);
        q->x = GetStackFloat3(args);
        q->y = GetStackFloat3(args + 1);
        q->z = GetStackFloat3(args + 2);
        chkMoveInfoScriptFrame->pos.y += 5.0f;
        q->y += 5.0f;
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        if (CheckHit(nowMonstorUnit2->slots[currentUnit].polys, nowMonstorUnit2->slots[currentUnit].polyCount, out, q, vector, 0, 0) >= 0)
            argCount2 = 0;
        SetStack5(args + 3, argCount2);
        return 1;
    }

    // int _CHK_ROTATION(RS_STACKDATA *, int): the monster script's CHK_ROTATION.
    DC_FUNCTION(0x1e20b0, "_CHK_ROTATION__FP12RS_STACKDATAi", int, _CHK_ROTATION, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        int argCount2 = 0;
        if (0.0f == nowMonstorUnit->slots[nowMonstorUnit->currentUnit].rotation)
            argCount2 = 1;
        SetStack5(args, argCount2);
        return 1;
    }

    // int _CHK_USER_INNER_PRODUCT(RS_STACKDATA *, int): the monster script's CHK_USER_INNER_PRODUCT.
    DC_FUNCTION(0x1e2220, "_CHK_USER_INNER_PRODUCT__FP12RS_STACKDATAi", int, _CHK_USER_INNER_PRODUCT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x130> frame;
        Pointer<FVector> out(frame + 0x60);
        Pointer<FVector> xyz(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> direction(frame + 0x90);
        Pointer<FVector> direction2(frame + 0xa0);
        Pointer<FMatrix> matrix(frame + 0xb0);
        Pointer<FMatrix> matrix2(frame + 0xf0);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int argCount2 = 0;
        Pointer<ScriptStackData> arg = args + 1;
        Float stackInt = 1.0f - 0.011111111f * Float(GetStackInt3(args));
        Float stackFloat = Float(100000);
        if (argCount == 3)
            stackFloat = GetStackFloat3(arg++);
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[currentUnit]), out);
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        nowMonstorUnit2->units[currentUnit].charas[0].vtable->getRotationPtr(AddressOf(nowMonstorUnit2, units[currentUnit]), xyz);
        copyBytes(direction2, 0x291830, 16);
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix2, matrix, xyz->y);
        sceVu0ApplyMatrix(direction2, matrix2, direction2);
        sceVu0Normalize(direction2, direction2);
        direction->x = out->x - vector->x;
        direction->z = out->z - vector->z;
        direction->y = 0.0f;
        direction->w = 1.0f;
        sceVu0Normalize(direction, direction);
        Float sceVu0InnerProduct2 = sceVu0InnerProduct(direction2, direction);
        int n = sceVu0InnerProduct2.bits;
        if (sceVu0InnerProduct2 >= stackInt)
        {
            Float distVector = DistVector2(out, vector);
            n = distVector.bits;
            if (distVector < stackFloat)
                argCount2 = 1;
        }
        SetStack5(arg, argCount2);
        return n;
    }

    // int _DEL_LOOP_SND(RS_STACKDATA *, int): the monster script's DEL_LOOP_SND.
    DC_FUNCTION(0x1e47b0, "_DEL_LOOP_SND__FP12RS_STACKDATAi", int, _DEL_LOOP_SND, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        nowMonstorUnit->sounds[nowMonstorUnit->currentUnit].loopSe = -1;
        return 1;
    }

    // int _DEL_REFERENCE(RS_STACKDATA *, int): the monster script's DEL_REFERENCE.
    DC_FUNCTION(0x1e6630, "_DEL_REFERENCE__FP12RS_STACKDATAi", int, _DEL_REFERENCE, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt3(args) * 13584;
        Pointer<CFrame> rootFrame = Member(MonsterModel, charas[0].rootFrame, stackInt + world().nowMonstorUnit.address + 0x1fd8c);
        if (!rootFrame)
            return 1;
        CFrame_DeleteReference(rootFrame);
        return 1;
    }

    // int _GET_COL_HIT_ID(RS_STACKDATA *, int): the monster script's GET_COL_HIT_ID.
    DC_FUNCTION(0x1e48a0, "_GET_COL_HIT_ID__FP12RS_STACKDATAi", int, _GET_COL_HIT_ID, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        SetStack5(args, nowMonstorUnit->work[nowMonstorUnit->currentUnit].word500);
        return 1;
    }

    // int _GET_DIRECTION(RS_STACKDATA *, int): the monster script's GET_DIRECTION.
    DC_FUNCTION(0x1e2640, "_GET_DIRECTION__FP12RS_STACKDATAi", int, _GET_DIRECTION, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0xd0> frame;
        Pointer<FVector> xyz(frame + 0x30);
        Pointer<FMatrix> matrix(frame + 0x40);
        Pointer<FMatrix> matrix2(frame + 0x80);
        Pointer<FVector> direction(frame + 0xc0);
        Pointer<ScriptStackData> arg = args;
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->getRotationPtr(AddressOf(nowMonstorUnit, units[currentUnit]), xyz);
        if (argCount == 4)
        {
            Float stackFloat = GetStackFloat3(arg++);
            Float y = xyz->y + 0.017453292f * stackFloat;
            xyz->y = y;
            if (y > 3.1415927f)
                xyz->y -= 6.2831855f;
            Float y2 = xyz->y;
            if (y2 < -3.1415927f)
                xyz->y = y2 + 6.2831855f;
        }
        copyBytes(direction, 0x291840, 16);
        sceVu0UnitMatrix(matrix2);
        sceVu0RotMatrixY(matrix, matrix2, xyz->y);
        sceVu0ApplyMatrix(direction, matrix, direction);
        direction->w = 1.0f;
        sceVu0Normalize(direction, direction);
        Pointer<ScriptStackData> arg2 = arg + 1;
        SetStack6(arg, direction->x);
        SetStack6(arg2, direction->y);
        SetStack6(arg2 + 1, direction->z);
        return 1;
    }

    // int _GET_DISTANCE(RS_STACKDATA *, int): the monster script's GET_DISTANCE.
    DC_FUNCTION(0x1e1d00, "_GET_DISTANCE__FP12RS_STACKDATAi", int, _GET_DISTANCE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x50> frame;
        Pointer<FVector> out(frame + 0x30);
        Pointer<FVector> vector(frame + 0x40);
        Pointer<ScriptStackData> arg = args;
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[currentUnit]), out);
        if (argCount == 1)
            sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        else
        {
            vector->x = GetStackFloat3(arg++);
            vector->y = GetStackFloat3(arg++);
            vector->z = GetStackFloat3(arg++);
        }
        SetStack6(arg, DistVector2(out, vector));
        return 1;
    }

    // int _GET_MONSTOR_FRM(RS_STACKDATA *, int): the monster script's GET_MONSTOR_FRM.
    DC_FUNCTION(0x1e49c0, "_GET_MONSTOR_FRM__FP12RS_STACKDATAi", int, _GET_MONSTOR_FRM, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt3(args) * 13584;
        SetStack6(args + 1, Member(MonsterModel, charas[0].motionFrame, stackInt + world().nowMonstorUnit.address + 0x1ffc0));
        return 1;
    }

    // int _GET_MONSTOR_POS(RS_STACKDATA *, int): the monster script's GET_MONSTOR_POS.
    DC_FUNCTION(0x1e4920, "_GET_MONSTOR_POS__FP12RS_STACKDATAi", int, _GET_MONSTOR_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<FVector> out(frame + 0x20);
        int stackInt = GetStackInt3(args) * 13584;
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        Member(MonsterModel, charas[0].vtable, nowMonstorUnit.address + stackInt + 0x1fd70)->getPositionPtr(nowMonstorUnit.address + stackInt + 0x1fcd0, out);
        SetStack6(args + 1, out->x);
        SetStack6(args + 2, out->y);
        SetStack6(args + 3, out->z);
        return 1;
    }

    // int _GET_MONSTOR_VECTOR(RS_STACKDATA *, int): the monster script's GET_MONSTOR_VECTOR.
    DC_FUNCTION(0x1e5870, "_GET_MONSTOR_VECTOR__FP12RS_STACKDATAi", int, _GET_MONSTOR_VECTOR, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x100> frame;
        Pointer<FVector> direction(frame + 0x60);
        Pointer<FVector> out(frame + 0x70);
        Pointer<FMatrix> matrix(frame + 0x80);
        Pointer<FMatrix> matrix2(frame + 0xc0);
        int stackInt = GetStackInt3(args);
        Float f = 0.0f;
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        nowMonstorUnit->units[stackInt].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[stackInt]), out);
        direction->x = GetStackFloat3(args + 1);
        direction->y = GetStackFloat3(args + 2);
        Pointer<ScriptStackData> arg = args + 4;
        direction->z = GetStackFloat3(args + 3);
        direction->w = 1.0f;
        if (argCount == 8)
        {
            Float stackFloat = GetStackFloat3(arg++);
            if (stackFloat >= 180.0f)
                stackFloat -= 360.0f;
            f = 0.017453292f * stackFloat;
            if (f > 6.2831855f)
                f -= 6.2831855f;
            if (f < -3.1415927f)
                f += 6.2831855f;
        }
        direction->x -= out->x;
        direction->y -= out->y;
        direction->z -= out->z;
        sceVu0Normalize(direction, direction);
        if (argCount == 8)
        {
            sceVu0UnitMatrix(matrix2);
            sceVu0RotMatrixY(matrix, matrix2, f);
            sceVu0ApplyMatrix(direction, matrix, direction);
        }
        Pointer<ScriptStackData> arg2 = arg + 1;
        SetStack6(arg, direction->x);
        SetStack6(arg2, direction->y);
        SetStack6(arg2 + 1, direction->z);
        return 1;
    }

    // int _GET_MOTION_FRM(RS_STACKDATA *, int): the monster script's GET_MOTION_FRM.
    DC_FUNCTION(0x1e1c60, "_GET_MOTION_FRM__FP12RS_STACKDATAi", int, _GET_MOTION_FRM, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        SetStack6(args, nowMonstorUnit->units[nowMonstorUnit->currentUnit].charas[0].motionFrame);
        return 1;
    }

    // int _GET_NEAR_MONSTER(RS_STACKDATA *, int): the monster script's GET_NEAR_MONSTER.
    DC_FUNCTION(0x1e5e20, "_GET_NEAR_MONSTER__FP12RS_STACKDATAi", int, _GET_NEAR_MONSTER, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> out(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        Float f = 240.0f;
        int nearest = -1;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[currentUnit]), vector);
        int n = 1; // what the original leaves here is never 0 (0 has the interpreter say the call was illegal)
        for (int slot = 0; turn(slot < 16); slot++)
        {
            if (slot != currentUnit)
            {
                Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
                if (nowMonstorUnit2->slots[slot].state == 2)
                {
                    nowMonstorUnit2->units[slot].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit2, units[slot]), out);
                    Float distVector = DistVector2(vector, out);
                    n = distVector.bits;
                    if (distVector < f)
                    {
                        sceVu0CopyVector(vector2, out);
                        f = distVector;
                        nearest = slot;
                    }
                }
            }
        }
        SetStack6(args, vector2->x);
        SetStack6(args + 1, vector2->y);
        SetStack6(args + 2, vector2->z);
        SetStack5(args + 3, nearest);
        return n;
    }

    // int _GET_OBJ_POS(RS_STACKDATA *, int): the monster script's GET_OBJ_POS.
    DC_FUNCTION(0x1e5240, "_GET_OBJ_POS__FP12RS_STACKDATAi", int, _GET_OBJ_POS2, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x50> frame;
        Pointer<FVector> local(frame + 0x30);
        Pointer<FVector> out(frame + 0x40);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackString = GetStackString3(args);
        Pointer<CFrame> frame2 = CFrame_SearchFrame(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, stackString);
        sceVu0CopyVector(local, AddressOf(frame2, posX));
        CFrame_GetWorldPosition(frame2, out, local);
        SetStack6(args + 1, out->x);
        SetStack6(args + 2, out->y);
        SetStack6(args + 3, out->z);
        return 1;
    }

    // int _GET_POSITION(RS_STACKDATA *, int): the monster script's GET_POSITION.
    DC_FUNCTION(0x1e1df0, "_GET_POSITION__FP12RS_STACKDATAi", int, _GET_POSITION, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x50> frame;
        Pointer<FVector> out(frame + 0x40);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackFloat = fptosi(GetStackFloat3(args));
        if (stackFloat == -1)
        {
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[currentUnit]), out);
        }
        if (stackFloat == -2)
            sceVu0CopyVector(out, AddressOf(CharaMain, posX));
        SetStack6(args + 1, out->x);
        SetStack6(args + 2, out->y);
        SetStack6(args + 3, out->z);
        return 1;
    }

    // int _GET_SCRIPT_ID(RS_STACKDATA *, int): the monster script's GET_SCRIPT_ID.
    DC_FUNCTION(0x1e48f0, "_GET_SCRIPT_ID__FP12RS_STACKDATAi", int, _GET_SCRIPT_ID, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack5(args, world().nowMonstorUnit->currentUnit);
        return 1;
    }

    // int _GET_STATUS_BIN2(RS_STACKDATA *, int): the monster script's GET_STATUS_BIN2.
    DC_FUNCTION(0x1e5d60, "_GET_STATUS_BIN2__FP12RS_STACKDATAi", int, _GET_STATUS_BIN2, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int bin2 = nowMonstorUnit->slots[currentUnit].bin2;
        nowMonstorUnit->slots[currentUnit].bin2 = bin2;
        SetStack5(args, bin2);
        return 1;
    }

    // int _GET_VECTOR(RS_STACKDATA *, int): the monster script's GET_VECTOR.
    DC_FUNCTION(0x1e2430, "_GET_VECTOR__FP12RS_STACKDATAi", int, _GET_VECTOR, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x100> frame;
        Pointer<FVector> direction(frame + 0x60);
        Pointer<FVector> out(frame + 0x70);
        Pointer<FMatrix> matrix(frame + 0x80);
        Pointer<FMatrix> matrix2(frame + 0xc0);
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        Float f = 0.0f;
        int currentUnit = nowMonstorUnit->currentUnit;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[currentUnit]), out);
        direction->x = GetStackFloat3(args);
        direction->y = GetStackFloat3(args + 1);
        Pointer<ScriptStackData> arg = args + 3;
        direction->z = GetStackFloat3(args + 2);
        direction->w = 1.0f;
        if (argCount == 7)
        {
            Float stackFloat = GetStackFloat3(arg++);
            if (stackFloat >= 180.0f)
                stackFloat -= 360.0f;
            f = 0.017453292f * stackFloat;
            if (f > 6.2831855f)
                f -= 6.2831855f;
            if (f < -3.1415927f)
                f += 6.2831855f;
        }
        direction->x -= out->x;
        direction->y -= out->y;
        direction->z -= out->z;
        sceVu0Normalize(direction, direction);
        if (argCount == 7)
        {
            sceVu0UnitMatrix(matrix2);
            sceVu0RotMatrixY(matrix, matrix2, f);
            sceVu0ApplyMatrix(direction, matrix, direction);
        }
        Pointer<ScriptStackData> arg2 = arg + 1;
        SetStack6(arg, direction->x);
        SetStack6(arg2, direction->y);
        SetStack6(arg2 + 1, direction->z);
        return 1;
    }

    // int _LOOKAT(RS_STACKDATA *, int): the monster script's LOOKAT.
    DC_FUNCTION(0x1e5480, "_LOOKAT__FP12RS_STACKDATAi", int, _LOOKAT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0xe0> frame;
        Pointer<FVector> out(frame + 0x40);
        Pointer<FVector> xyz(frame + 0x50);
        Pointer<FMatrix> matrix(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<FVector> delta(frame + 0xa0);
        Pointer<FVector> normal(frame + 0xb0);
        Pointer<FVector> normal2(frame + 0xc0);
        Pointer<FVector> normal3(frame + 0xd0);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->slots[currentUnit].lookAtX = stackFloat;
        Float stackFloat2 = GetStackFloat3(args + 1);
        w.nowMonstorUnit->slots[currentUnit].lookAtY = stackFloat2;
        Float stackFloat3 = GetStackFloat3(args + 2);
        w.nowMonstorUnit->slots[currentUnit].lookAtZ = stackFloat3;
        int stackInt = GetStackInt3(args + 3);
        sceVu0UnitMatrix(matrix);
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[currentUnit]), out);
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        nowMonstorUnit2->units[currentUnit].charas[0].vtable->getRotationPtr(AddressOf(nowMonstorUnit2, units[currentUnit]), xyz);
        sceVu0CopyMatrix(matrix, AddressOf(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, gap144[140]));
        sceVu0SubVector(delta, AddressOf(w.nowMonstorUnit, slots[currentUnit].lookAtX), out);
        if (!stackInt)
        {
            sceVu0Normalize(normal, delta);
            sceVu0OuterProduct(normal3, normal, vector);
            sceVu0OuterProduct(normal2, normal, normal3);
            sceVu0CopyVector(matrix, normal);
            sceVu0CopyVector(vector, normal2);
            sceVu0CopyVector(vector2, normal3);
            CFrame_SetTransMatrix(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, matrix);
        }
        if (stackInt == 1)
        {
            sceVu0Normalize(normal2, delta);
            sceVu0OuterProduct(normal, normal2, vector2);
            sceVu0OuterProduct(normal3, normal, normal3);
            sceVu0CopyVector(matrix, normal);
            sceVu0CopyVector(vector, normal2);
            sceVu0CopyVector(vector2, normal3);
            CFrame_SetTransMatrix(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, matrix);
        }
        if (stackInt != 2)
            return 1;
        sceVu0Normalize(normal3, delta);
        sceVu0OuterProduct(normal, normal3, vector);
        sceVu0OuterProduct(normal2, normal, normal3);
        sceVu0CopyVector(matrix, normal);
        sceVu0CopyVector(vector, normal2);
        sceVu0CopyVector(vector2, normal3);
        CFrame_SetTransMatrix(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, matrix);
        return 1;
    }

    // int _POP_IGLOBAL(RS_STACKDATA *, int): the monster script's POP_IGLOBAL.
    DC_FUNCTION(0x1e6460, "_POP_IGLOBAL__FP12RS_STACKDATAi", int, _POP_IGLOBAL, (Pointer<ScriptStackData> args, int argCount))
    {
        int currentUnit = world().nowMonstorUnit->currentUnit;
        int stackInt = GetStackInt3(args);
        if (stackInt < 0 || stackInt >= 8)
            return 0;
        SetStack5(args + 1, PUSH_INT_DATA[stackInt + currentUnit * 8]);
        return 1;
    }

    // int _PUSH_IGLOBAL(RS_STACKDATA *, int): the monster script's PUSH_IGLOBAL.
    DC_FUNCTION(0x1e63c0, "_PUSH_IGLOBAL__FP12RS_STACKDATAi", int, _PUSH_IGLOBAL, (Pointer<ScriptStackData> args, int argCount))
    {
        int currentUnit = world().nowMonstorUnit->currentUnit;
        int stackInt = GetStackInt3(args);
        if (stackInt < 0 || stackInt >= 8)
            return 0;
        PUSH_INT_DATA[stackInt + currentUnit * 8] = GetStackInt3(args + 1);
        return 1;
    }

    // int _RUN_SCRIPT(RS_STACKDATA *, int): the monster script's RUN_SCRIPT.
    DC_FUNCTION(0x1e2eb0, "_RUN_SCRIPT__FP12RS_STACKDATAi", int, _RUN_SCRIPT, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt3(args);
        world().nowMonstorUnit->pendingEvent = stackInt;
        printf(0x29d038 /* "run script !!\n" */);
        return 1;
    }

    // int _SET_BIN2(RS_STACKDATA *, int): the monster script's SET_BIN2.
    DC_FUNCTION(0x1e5b20, "_SET_BIN2__FP12RS_STACKDATAi", int, _SET_BIN2, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt = GetStackInt3(args);
        w.nowMonstorUnit->slots[currentUnit].bin2 = stackInt;
        return 1;
    }

    // int _SET_COLLISION_WIDTH(RS_STACKDATA *, int): the monster script's SET_COLLISION_WIDTH.
    DC_FUNCTION(0x1e5dc0, "_SET_COLLISION_WIDTH__FP12RS_STACKDATAi", int, _SET_COLLISION_WIDTH, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->slots[currentUnit].collisionWidth = stackFloat;
        return 1;
    }

    // int _SET_DMG_COL(RS_STACKDATA *, int): the monster script's SET_DMG_COL.
    DC_FUNCTION(0x1e3db0, "_SET_DMG_COL__FP12RS_STACKDATAi", int, _SET_DMG_COL, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int stackString = GetStackString3(args);
        Float stackFloat = GetStackFloat3(args + 1);
        Float stackFloat2 = GetStackFloat3(args + 2);
        Float stackFloat3 = GetStackFloat3(args + 3);
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int lastSlot = 0;
        for (;;)
        {
            if (lastSlot >= 16)
                return 1;
            loopTurned();
            if (!nowMonstorUnit->dmgCols[currentUnit].used[lastSlot])
                break;
            lastSlot++;
        }
        Pointer<CFrame> frame2 = CFrame_SearchFrame(nowMonstorUnit->units[currentUnit].charas[0].rootFrame, stackString);
        if (frame2)
        {
            w.nowMonstorUnit->dmgCols[currentUnit].used[lastSlot] = 1;
            w.nowMonstorUnit->dmgCols[currentUnit].frame[lastSlot] = frame2;
            w.nowMonstorUnit->dmgCols[currentUnit].radius[lastSlot] = stackFloat;
            w.nowMonstorUnit->dmgCols[currentUnit].frameFrom[lastSlot] = stackFloat2;
            w.nowMonstorUnit->dmgCols[currentUnit].frameTo[lastSlot] = stackFloat3;
            w.nowMonstorUnit->dmgCols[currentUnit].lastSlot = lastSlot;
        }
        else
        {
            printf(0x29d0b0 /* "[%d] dcol -> %s\n" */, w.nowMonstorUnit->slots[currentUnit].baseModel, stackString);
            w.nowMonstorUnit->dmgCols[currentUnit].lastSlot = -1;
        }
        return 1;
    }

    // int _SET_DMG_PARA(RS_STACKDATA *, int): the monster script's SET_DMG_PARA.
    DC_FUNCTION(0x1e3fd0, "_SET_DMG_PARA__FP12RS_STACKDATAi", int, _SET_DMG_PARA, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int lastSlot = nowMonstorUnit->dmgCols[currentUnit].lastSlot;
        if (lastSlot == -1)
            return 1;
        int stackInt = GetStackInt3(args);
        w.nowMonstorUnit->dmgCols[currentUnit].damage[lastSlot] = stackInt;
        int stackInt2 = GetStackInt3(args + 1);
        w.nowMonstorUnit->dmgCols[currentUnit].attribute[lastSlot] = stackInt2;
        int stackInt3 = GetStackInt3(args + 2);
        w.nowMonstorUnit->dmgCols[currentUnit].kind[lastSlot] = stackInt3;
        w.nowMonstorUnit->dmgCols[currentUnit].knockAngle[lastSlot] = 0.0f;
        if (w.nowMonstorUnit->dmgCols[currentUnit].kind[lastSlot] != 3)
            return 1;
        if (argCount != 4)
            return 1;
        Float stackFloat = GetStackFloat3(args + 3);
        w.nowMonstorUnit->dmgCols[currentUnit].knockAngle[lastSlot] = stackFloat;
        return 1;
    }

    // int _SET_GRAVITY(RS_STACKDATA *, int): the monster script's SET_GRAVITY.
    DC_FUNCTION(0x1e6050, "_SET_GRAVITY__FP12RS_STACKDATAi", int, _SET_GRAVITY, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt = GetStackInt3(args);
        w.nowMonstorUnit->slots[currentUnit].gravity = stackInt;
        return 1;
    }

    // int _SET_GUARD_FRAME(RS_STACKDATA *, int): the monster script's SET_GUARD_FRAME.
    DC_FUNCTION(0x1e60b0, "_SET_GUARD_FRAME__FP12RS_STACKDATAi", int, _SET_GUARD_FRAME, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackFloat = fptosi(GetStackFloat3(args));
        int stackFloat2 = fptosi(GetStackFloat3(args + 1));
        int n = -1;
        for (int i = 0; turn(i < 3); i++)
        {
            if (!w.nowMonstorUnit->guards[currentUnit].used[i])
            {
                n = i;
                break;
            }
        }
        if (n == -1)
            return 1;
        w.nowMonstorUnit->guards[currentUnit].used[n] = 1;
        w.nowMonstorUnit->guards[currentUnit].frameFrom[n] = Float(stackFloat);
        w.nowMonstorUnit->guards[currentUnit].frameTo[n] = Float(stackFloat2);
        return 1;
    }

    // int _SET_LOCKON_DIST(RS_STACKDATA *, int): the monster script's SET_LOCKON_DIST.
    DC_FUNCTION(0x1e4d10, "_SET_LOCKON_DIST__FP12RS_STACKDATAi", int, _SET_LOCKON_DIST, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->slots[currentUnit].lockOnDist = stackFloat;
        return 1;
    }

    // int _SET_LOCKON_SW(RS_STACKDATA *, int): the monster script's SET_LOCKON_SW.
    DC_FUNCTION(0x1e4d70, "_SET_LOCKON_SW__FP12RS_STACKDATAi", int, _SET_LOCKON_SW, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt = GetStackInt3(args);
        w.nowMonstorUnit->slots[currentUnit].lockOnSw = stackInt;
        return 1;
    }

    // int _SET_LOOP_SND(RS_STACKDATA *, int): the monster script's SET_LOOP_SND.
    DC_FUNCTION(0x1e4670, "_SET_LOOP_SND__FP12RS_STACKDATAi", int, _SET_LOOP_SND, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->sounds[currentUnit].loopFrom = stackFloat;
        Float stackFloat2 = GetStackFloat3(args + 1);
        w.nowMonstorUnit->sounds[currentUnit].loopTo = stackFloat2;
        int stackInt = GetStackInt3(args + 2);
        w.nowMonstorUnit->sounds[currentUnit].loopLength = stackInt;
        int stackInt2 = GetStackInt3(args + 3);
        w.nowMonstorUnit->sounds[currentUnit].loopSe = stackInt2;
        return 1;
    }

    // int _SET_MONSTOR_ID(RS_STACKDATA *, int): the monster script's SET_MONSTOR_ID.
    DC_FUNCTION(0x1bc630, "_SET_MONSTOR_ID__FP12RS_STACKDATAi", int, _SET_MONSTOR_ID, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x50);
        World &w = world();
        Pointer<ScriptStackData> arg = args + 1;
        int stackInt = GetStackInt2(args);
        int stackInt2 = -1;
        if (argCount == 2)
        {
            if (GetStackInt2(arg++))
            {
                BtLoadMonstor(0);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, 0);
            }
        }
        if (argCount == 5)
        {
            int stackInt3 = GetStackInt2(arg++);
            vector->x = GetStackFloat2(arg++);
            vector->y = GetStackFloat2(arg++);
            vector->z = GetStackFloat2(arg++);
            if (stackInt3)
            {
                BtLoadMonstor(0);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, 0);
            }
        }
        if (argCount == 6)
        {
            Pointer<ScriptStackData> arg2 = arg + 1;
            int stackInt3 = GetStackInt2(arg);
            Pointer<ScriptStackData> arg3 = arg2 + 1;
            vector->x = GetStackFloat2(arg2);
            Pointer<ScriptStackData> arg4 = arg3 + 1;
            vector->y = GetStackFloat2(arg3);
            vector->z = GetStackFloat2(arg4);
            stackInt2 = GetStackInt2(arg4 + 1);
            if (stackInt3)
            {
                BtLoadMonstor(0);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, 0);
            }
        }
        CMonstorUnit_SetupViewMonstor(w.nowMonstorUnit, stackInt, vector, stackInt2);
        return 1;
    }

    // int _SET_MONSTOR_LINK_MOVE(RS_STACKDATA *, int): the monster script's SET_MONSTOR_LINK_MOVE.
    DC_FUNCTION(0x1e4c00, "_SET_MONSTOR_LINK_MOVE__FP12RS_STACKDATAi", int, _SET_MONSTOR_LINK_MOVE, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int stackInt = GetStackInt3(args);
        int stackInt2 = GetStackInt3(args + 1);
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        sceVu0CopyVector(AddressOf(nowMonstorUnit, slots[stackInt].dirX), AddressOf(nowMonstorUnit, slots[stackInt2].dirX));
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        nowMonstorUnit2->slots[stackInt].move = nowMonstorUnit2->slots[stackInt2].move;
        return 1;
    }

    // int _SET_MONSTOR_MOTION(RS_STACKDATA *, int): the monster script's SET_MONSTOR_MOTION.
    DC_FUNCTION(0x1e4dd0, "_SET_MONSTOR_MOTION__FP12RS_STACKDATAi", int, _SET_MONSTOR_MOTION, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int stackInt = GetStackInt3(args);
        Pointer<ScriptStackData> arg = args + 2;
        int stackInt2 = GetStackInt3(args + 1);
        w.nowMonstorUnit->slots[stackInt].hitDmgVol = -1;
        w.nowMonstorUnit->slots[stackInt].nextMotionOverride = -1.0f;
        if (argCount == 2)
        {
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            nowMonstorUnit->units[stackInt].charas[0].motionNo = stackInt2;
            nowMonstorUnit->units[stackInt].charas[0].motionFlags = 0;
            nowMonstorUnit->units[stackInt].charas[0].motionOverride = -1.0f;
            w.nowMonstorUnit->slots[stackInt].nextMotion = stackInt2;
            w.nowMonstorUnit->slots[stackInt].nextMotionFlags = 0;
            int partCount = 0;
            for (;;)
            {
                Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
                if (partCount >= nowMonstorUnit2->slots[stackInt].partCount)
                    break;
                loopTurned();
                nowMonstorUnit2->units[stackInt].charas[partCount + 1].motionNo = stackInt2;
                nowMonstorUnit2->units[stackInt].charas[partCount + 1].motionFlags = 0;
                nowMonstorUnit2->units[stackInt].charas[partCount + 1].motionOverride = -1.0f;
                partCount++;
            }
        }
        if (argCount == 3)
        {
            Float stackFloat = GetStackFloat3(arg++);
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            nowMonstorUnit->units[stackInt].charas[0].motionNo = stackInt2;
            nowMonstorUnit->units[stackInt].charas[0].motionFlags = 0;
            nowMonstorUnit->units[stackInt].charas[0].motionOverride = -1.0f;
            w.nowMonstorUnit->units[stackInt].charas[0].motionOverride = stackFloat;
            w.nowMonstorUnit->slots[stackInt].nextMotion = stackInt2;
            w.nowMonstorUnit->slots[stackInt].nextMotionFlags = 0;
            w.nowMonstorUnit->slots[stackInt].nextMotionOverride = stackFloat;
            int partCount = 0;
            for (;;)
            {
                Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
                if (partCount >= nowMonstorUnit2->slots[stackInt].partCount)
                    break;
                loopTurned();
                nowMonstorUnit2->units[stackInt].charas[partCount + 1].motionNo = stackInt2;
                nowMonstorUnit2->units[stackInt].charas[partCount + 1].motionFlags = 0;
                nowMonstorUnit2->units[stackInt].charas[partCount + 1].motionOverride = -1.0f;
                w.nowMonstorUnit->units[stackInt].charas[partCount + 1].motionOverride = stackFloat;
                partCount++;
            }
        }
        if (argCount != 4)
            return 1;
        Float stackFloat = GetStackFloat3(arg);
        int stackInt3 = GetStackInt3(arg + 1);
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->units[stackInt].charas[0].motionNo = stackInt2;
        nowMonstorUnit->units[stackInt].charas[0].motionFlags = stackInt3;
        nowMonstorUnit->units[stackInt].charas[0].motionOverride = -1.0f;
        w.nowMonstorUnit->units[stackInt].charas[0].motionOverride = stackFloat;
        w.nowMonstorUnit->slots[stackInt].nextMotion = stackInt2;
        w.nowMonstorUnit->slots[stackInt].nextMotionFlags = stackInt3;
        w.nowMonstorUnit->slots[stackInt].nextMotionOverride = stackFloat;
        int partCount = 0;
        for (;;)
        {
            Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
            if (partCount >= nowMonstorUnit2->slots[stackInt].partCount)
                return 1;
            loopTurned();
            nowMonstorUnit2->units[stackInt].charas[partCount + 1].motionNo = stackInt2;
            nowMonstorUnit2->units[stackInt].charas[partCount + 1].motionFlags = stackInt3;
            nowMonstorUnit2->units[stackInt].charas[partCount + 1].motionOverride = -1.0f;
            w.nowMonstorUnit->units[stackInt].charas[partCount + 1].motionOverride = stackFloat;
            partCount++;
        }
    }

    // int _SET_MONSTOR_MOVE(RS_STACKDATA *, int): the monster script's SET_MONSTOR_MOVE.
    DC_FUNCTION(0x1e4ac0, "_SET_MONSTOR_MOVE__FP12RS_STACKDATAi", int, _SET_MONSTOR_MOVE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> out(frame + 0x40);
        World &w = world();
        int stackInt = GetStackInt3(args);
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->units[stackInt].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[stackInt]), out);
        vector->x = GetStackFloat3(args + 1);
        vector->y = GetStackFloat3(args + 2);
        vector->z = GetStackFloat3(args + 3);
        vector->x -= out->x;
        vector->y -= out->y;
        vector->z -= out->z;
        vector->w = 1.0f;
        sceVu0Normalize(AddressOf(w.nowMonstorUnit, slots[stackInt].dirX), vector);
        Float stackFloat = GetStackFloat3(args + 4);
        w.nowMonstorUnit->slots[stackInt].move = stackFloat;
        return 1;
    }

    // int _SET_MONSTOR_MOVE_CANSEL(RS_STACKDATA *, int): the monster script's SET_MONSTOR_MOVE_CANSEL.
    DC_FUNCTION(0x1e4cc0, "_SET_MONSTOR_MOVE_CANSEL__FP12RS_STACKDATAi", int, _SET_MONSTOR_MOVE_CANSEL, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt3(args);
        world().nowMonstorUnit->slots[stackInt].move = 0.0f;
        return 1;
    }

    // int _SET_MONSTOR_POS(RS_STACKDATA *, int): the monster script's SET_MONSTOR_POS.
    DC_FUNCTION(0x1e4a20, "_SET_MONSTOR_POS__FP12RS_STACKDATAi", int, _SET_MONSTOR_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        int stackInt = GetStackInt3(args);
        vector->x = GetStackFloat3(args + 1);
        vector->y = GetStackFloat3(args + 2);
        vector->z = GetStackFloat3(args + 3);
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        nowMonstorUnit->units[stackInt].charas[0].vtable->setPositionPtr(AddressOf(nowMonstorUnit, units[stackInt]), vector);
        return 1;
    }

    // int _SET_MOTION(RS_STACKDATA *, int): the monster script's SET_MOTION.
    DC_FUNCTION(0x1e1710, "_SET_MOTION__FP12RS_STACKDATAi", int, _SET_MOTION, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Pointer<ScriptStackData> arg = args + 1;
        int stackInt = GetStackInt3(args);
        w.nowMonstorUnit->slots[currentUnit].hitDmgVol = -1;
        w.nowMonstorUnit->slots[currentUnit].nextMotionOverride = -1.0f;
        int flag = 0;
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        if (nowMonstorUnit->slots[currentUnit].timer14 > 0)
            flag = 1;
        if (argCount == 1)
        {
            Float motionOverride = nowMonstorUnit->units[currentUnit].charas[0].keyData->motions[stackInt].step;
            if (flag)
                motionOverride *= 0.5f;
            nowMonstorUnit->units[currentUnit].charas[0].motionNo = stackInt;
            nowMonstorUnit->units[currentUnit].charas[0].motionFlags = 0;
            nowMonstorUnit->units[currentUnit].charas[0].motionOverride = -1.0f;
            w.nowMonstorUnit->units[currentUnit].charas[0].motionOverride = motionOverride;
            w.nowMonstorUnit->slots[currentUnit].nextMotion = stackInt;
            w.nowMonstorUnit->slots[currentUnit].nextMotionFlags = 0;
            w.nowMonstorUnit->slots[currentUnit].nextMotionOverride = motionOverride;
            int partCount = 0;
            for (;;)
            {
                Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
                if (partCount >= nowMonstorUnit2->slots[currentUnit].partCount)
                    break;
                loopTurned();
                nowMonstorUnit2->units[currentUnit].charas[partCount + 1].motionNo = stackInt;
                nowMonstorUnit2->units[currentUnit].charas[partCount + 1].motionFlags = 0;
                nowMonstorUnit2->units[currentUnit].charas[partCount + 1].motionOverride = -1.0f;
                w.nowMonstorUnit->units[currentUnit].charas[partCount + 1].motionOverride = motionOverride;
                partCount++;
            }
        }
        if (argCount == 2)
        {
            Float motionOverride = GetStackFloat3(arg++);
            if (flag)
                motionOverride *= 0.5f;
            Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
            nowMonstorUnit2->units[currentUnit].charas[0].motionNo = stackInt;
            nowMonstorUnit2->units[currentUnit].charas[0].motionFlags = 0;
            nowMonstorUnit2->units[currentUnit].charas[0].motionOverride = -1.0f;
            w.nowMonstorUnit->units[currentUnit].charas[0].motionOverride = motionOverride;
            w.nowMonstorUnit->slots[currentUnit].nextMotion = stackInt;
            w.nowMonstorUnit->slots[currentUnit].nextMotionFlags = 0;
            w.nowMonstorUnit->slots[currentUnit].nextMotionOverride = motionOverride;
            int partCount = 0;
            for (;;)
            {
                Pointer<CMonstorUnit> nowMonstorUnit3 = w.nowMonstorUnit;
                if (partCount >= nowMonstorUnit3->slots[currentUnit].partCount)
                    break;
                loopTurned();
                nowMonstorUnit3->units[currentUnit].charas[partCount + 1].motionNo = stackInt;
                nowMonstorUnit3->units[currentUnit].charas[partCount + 1].motionFlags = 0;
                nowMonstorUnit3->units[currentUnit].charas[partCount + 1].motionOverride = -1.0f;
                w.nowMonstorUnit->units[currentUnit].charas[partCount + 1].motionOverride = motionOverride;
                partCount++;
            }
        }
        if (argCount != 3)
            return 1;
        Pointer<ScriptStackData> arg2 = arg + 1;
        Float motionOverride = GetStackFloat3(arg);
        if (flag)
            motionOverride *= 0.5f;
        int stackInt2 = GetStackInt3(arg2);
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        nowMonstorUnit2->units[currentUnit].charas[0].motionNo = stackInt;
        nowMonstorUnit2->units[currentUnit].charas[0].motionFlags = stackInt2;
        nowMonstorUnit2->units[currentUnit].charas[0].motionOverride = -1.0f;
        w.nowMonstorUnit->units[currentUnit].charas[0].motionOverride = motionOverride;
        w.nowMonstorUnit->slots[currentUnit].nextMotion = stackInt;
        w.nowMonstorUnit->slots[currentUnit].nextMotionFlags = stackInt2;
        w.nowMonstorUnit->slots[currentUnit].nextMotionOverride = motionOverride;
        int partCount = 0;
        for (;;)
        {
            Pointer<CMonstorUnit> nowMonstorUnit3 = w.nowMonstorUnit;
            if (partCount >= nowMonstorUnit3->slots[currentUnit].partCount)
                return 1;
            loopTurned();
            nowMonstorUnit3->units[currentUnit].charas[partCount + 1].motionNo = stackInt;
            nowMonstorUnit3->units[currentUnit].charas[partCount + 1].motionFlags = stackInt2;
            nowMonstorUnit3->units[currentUnit].charas[partCount + 1].motionOverride = -1.0f;
            w.nowMonstorUnit->units[currentUnit].charas[partCount + 1].motionOverride = motionOverride;
            partCount++;
        }
    }

    // int _SET_MOTION_CHANGE_STEP(RS_STACKDATA *, int): the monster script's SET_MOTION_CHANGE_STEP.
    DC_FUNCTION(0x1e57c0, "_SET_MOTION_CHANGE_STEP__FP12RS_STACKDATAi", int, _SET_MOTION_CHANGE_STEP, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->units[currentUnit].charas[0].motionSpeed = stackFloat;
        int partCount = 0;
        for (;;)
        {
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            if (partCount >= nowMonstorUnit->slots[currentUnit].partCount)
                return 1;
            loopTurned();
            nowMonstorUnit->units[currentUnit].charas[partCount + 1].motionSpeed = stackFloat;
            partCount++;
        }
    }

    // int _SET_MOTION_FRM(RS_STACKDATA *, int): the monster script's SET_MOTION_FRM.
    DC_FUNCTION(0x1e1cb0, "_SET_MOTION_FRM__FP12RS_STACKDATAi", int, _SET_MOTION_FRM, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->units[currentUnit].charas[0].motionFrame = stackFloat;
        return 1;
    }

    // int _SET_MOVE(RS_STACKDATA *, int): the monster script's SET_MOVE.
    DC_FUNCTION(0x1e27c0, "_SET_MOVE__FP12RS_STACKDATAi", int, _SET_MOVE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> out(frame + 0x40);
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[currentUnit]), out);
        vector->x = GetStackFloat3(args);
        vector->y = GetStackFloat3(args + 1);
        vector->z = GetStackFloat3(args + 2);
        vector->x -= out->x;
        vector->y -= out->y;
        vector->z -= out->z;
        vector->w = 1.0f;
        sceVu0Normalize(AddressOf(w.nowMonstorUnit, slots[currentUnit].dirX), vector);
        Float move = GetStackFloat3(args + 3);
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        if (nowMonstorUnit2->slots[currentUnit].timer14 > 0)
            move *= 0.5f;
        nowMonstorUnit2->slots[currentUnit].move = move;
        return 1;
    }

    // int _SET_MOVE_CANSEL(RS_STACKDATA *, int): the monster script's SET_MOVE_CANSEL.
    DC_FUNCTION(0x1e2a60, "_SET_MOVE_CANSEL__FP12RS_STACKDATAi", int, _SET_MOVE_CANSEL, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        nowMonstorUnit->slots[nowMonstorUnit->currentUnit].move = 0.0f;
        return 1;
    }

    // int _SET_MOV_COL(RS_STACKDATA *, int): the monster script's SET_MOV_COL.
    DC_FUNCTION(0x1e3840, "_SET_MOV_COL__FP12RS_STACKDATAi", int, _SET_MOV_COL, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int stackString = GetStackString3(args);
        Float stackFloat = GetStackFloat3(args + 1);
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int radiu = 0;
        Pointer<CFrame> frame2;
        for (;;)
        {
            if (radiu >= 12)
                return 1;
            loopTurned();
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            if (!nowMonstorUnit->movCols[currentUnit].used[radiu])
            {
                frame2 = CFrame_SearchFrame(nowMonstorUnit->units[currentUnit].charas[0].rootFrame, stackString);
                if (frame2)
                    break;
                printf(0x29d070 /* "[%d]mov col -> %s\n" */, w.nowMonstorUnit->slots[currentUnit].baseModel, stackString);
            }
            radiu++;
        }
        w.nowMonstorUnit->movCols[currentUnit].used[radiu] = 1;
        w.nowMonstorUnit->movCols[currentUnit].frame[radiu] = frame2;
        w.nowMonstorUnit->movCols[currentUnit].radius[radiu] = stackFloat;
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->movCols[currentUnit].count++;
        return 1;
    }

    // int _SET_POSITION(RS_STACKDATA *, int): the monster script's SET_POSITION.
    DC_FUNCTION(0x1e2ae0, "_SET_POSITION__FP12RS_STACKDATAi", int, _SET_POSITION, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        Float stackFloat2 = GetStackFloat3(args + 1);
        Float stackFloat3 = GetStackFloat3(args + 2);
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->setPositionXyz(AddressOf(nowMonstorUnit, units[currentUnit]), stackFloat, stackFloat2, stackFloat3);
        return 1;
    }

    // int _SET_REFERENCE(RS_STACKDATA *, int): the monster script's SET_REFERENCE.
    DC_FUNCTION(0x1e6570, "_SET_REFERENCE__FP12RS_STACKDATAi", int, _SET_REFERENCE, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt = GetStackInt3(args);
        int stackString = GetStackString3(args + 1);
        if (!stackString)
            return 1;
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        Pointer<CFrame> rootFrame = nowMonstorUnit->units[currentUnit].charas[0].rootFrame;
        Pointer<CFrame> frame2 = CFrame_SearchFrame(nowMonstorUnit->units[stackInt].charas[0].rootFrame, stackString);
        if (!frame2)
            return 1;
        CFrame_SetReference(rootFrame, frame2);
        return 1;
    }

    // int _SET_ROTATION(RS_STACKDATA *, int): the monster script's SET_ROTATION.
    DC_FUNCTION(0x1e1ee0, "_SET_ROTATION__FP12RS_STACKDATAi", int, _SET_ROTATION, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<FVector> out(frame + 0x30);
        Pointer<FVector> xyz(frame + 0x40);
        Pointer<FVector> delta(frame + 0x50);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->slots[currentUnit].lookAtX = stackFloat;
        Float stackFloat2 = GetStackFloat3(args + 1);
        w.nowMonstorUnit->slots[currentUnit].lookAtY = stackFloat2;
        Float stackFloat3 = GetStackFloat3(args + 2);
        w.nowMonstorUnit->slots[currentUnit].lookAtZ = stackFloat3;
        Float stackFloat4 = GetStackFloat3(args + 3);
        w.nowMonstorUnit->slots[currentUnit].rotation = stackFloat4;
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        if (nowMonstorUnit->slots[currentUnit].rotation >= 0.0f)
            return 1;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[currentUnit]), out);
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        nowMonstorUnit2->units[currentUnit].charas[0].vtable->getRotationPtr(AddressOf(nowMonstorUnit2, units[currentUnit]), xyz);
        sceVu0SubVector(delta, AddressOf(w.nowMonstorUnit, slots[currentUnit].lookAtX), out);
        xyz->y = atan2f(delta->x, delta->z);
        Pointer<CMonstorUnit> nowMonstorUnit3 = w.nowMonstorUnit;
        nowMonstorUnit3->units[currentUnit].charas[0].vtable->setRotationPtr(AddressOf(nowMonstorUnit3, units[currentUnit]), xyz);
        w.nowMonstorUnit->slots[currentUnit].rotation = 0.0f;
        return 1;
    }

    // int _SET_ROTATION_X(RS_STACKDATA *, int): the monster script's SET_ROTATION_X.
    DC_FUNCTION(0x1e5310, "_SET_ROTATION_X__FP12RS_STACKDATAi", int, _SET_ROTATION_X, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<FVector> out(frame + 0x30);
        Pointer<FVector> xyz(frame + 0x40);
        Pointer<FVector> delta(frame + 0x50);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->slots[currentUnit].lookAtX = stackFloat;
        Float stackFloat2 = GetStackFloat3(args + 1);
        w.nowMonstorUnit->slots[currentUnit].lookAtY = stackFloat2;
        Float stackFloat3 = GetStackFloat3(args + 2);
        w.nowMonstorUnit->slots[currentUnit].lookAtZ = stackFloat3;
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[currentUnit]), out);
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        nowMonstorUnit2->units[currentUnit].charas[0].vtable->getRotationPtr(AddressOf(nowMonstorUnit2, units[currentUnit]), xyz);
        sceVu0SubVector(delta, AddressOf(w.nowMonstorUnit, slots[currentUnit].lookAtX), out);
        xyz->x = -atan2f(delta->y, delta->z);
        Pointer<CMonstorUnit> nowMonstorUnit3 = w.nowMonstorUnit;
        nowMonstorUnit3->units[currentUnit].charas[0].vtable->setRotationPtr(AddressOf(nowMonstorUnit3, units[currentUnit]), xyz);
        return 1;
    }

    // int _SET_ROT_CANSEL(RS_STACKDATA *, int): the monster script's SET_ROT_CANSEL.
    DC_FUNCTION(0x1e2aa0, "_SET_ROT_CANSEL__FP12RS_STACKDATAi", int, _SET_ROT_CANSEL, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        nowMonstorUnit->slots[nowMonstorUnit->currentUnit].rotation = 0.0f;
        return 1;
    }

    // int _SET_SHADOW_FLAG(RS_STACKDATA *, int): the monster script's SET_SHADOW_FLAG.
    DC_FUNCTION(0x1e6690, "_SET_SHADOW_FLAG__FP12RS_STACKDATAi", int, _SET_SHADOW_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt = GetStackInt3(args);
        w.nowMonstorUnit->slots[currentUnit].shadowFlag = stackInt;
        return 1;
    }

    // int _SET_SHOT(RS_STACKDATA *, int): the monster script's SET_SHOT.
    DC_FUNCTION(0x1e4120, "_SET_SHOT__FP12RS_STACKDATAi", int, _SET_SHOT, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        if (nowMonstorUnit->slots[currentUnit].shot == -1)
            return 1;
        int stackString = GetStackString3(args);
        Float stackFloat = GetStackFloat3(args + 1);
        w.nowMonstorUnit->shots[currentUnit].offsetX = stackFloat;
        Float stackFloat2 = GetStackFloat3(args + 2);
        w.nowMonstorUnit->shots[currentUnit].offsetY = stackFloat2;
        Float stackFloat3 = GetStackFloat3(args + 3);
        w.nowMonstorUnit->shots[currentUnit].offsetZ = stackFloat3;
        w.nowMonstorUnit->shots[currentUnit].offsetW = 0x3f800000;
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        if (!nowMonstorUnit2->shots[currentUnit].state)
        {
            Pointer<CFrame> frame2 = CFrame_SearchFrame(nowMonstorUnit2->units[currentUnit].charas[0].rootFrame, stackString);
            if (!frame2)
            {
                printf(0x29d0d0 /* "not shot null !!\n" */);
                return 1;
            }
            w.nowMonstorUnit->shots[currentUnit].frame = frame2;
            w.nowMonstorUnit->shots[currentUnit].state = 1;
        }
        w.nowMonstorUnit->shots[currentUnit].dmg = -1;
        if (argCount == 5)
        {
            int stackInt = GetStackInt3(args + 4);
            w.nowMonstorUnit->shots[currentUnit].dmg = stackInt;
        }
        return 1;
    }

    // int _SET_SHOT2(RS_STACKDATA *, int): the monster script's SET_SHOT2.
    DC_FUNCTION(0x1e4310, "_SET_SHOT2__FP12RS_STACKDATAi", int, _SET_SHOT2, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        if (nowMonstorUnit->slots[currentUnit].shot2 == -1)
            return 1;
        printf(0x29d0e8 /* "shot !!\n" */, argCount);
        int stackString = GetStackString3(args);
        Float stackFloat = GetStackFloat3(args + 1);
        w.nowMonstorUnit->shots2[currentUnit].offsetX = stackFloat;
        Float stackFloat2 = GetStackFloat3(args + 2);
        w.nowMonstorUnit->shots2[currentUnit].offsetY = stackFloat2;
        Float stackFloat3 = GetStackFloat3(args + 3);
        w.nowMonstorUnit->shots2[currentUnit].offsetZ = stackFloat3;
        w.nowMonstorUnit->shots2[currentUnit].offsetW = 0x3f800000;
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        if (!nowMonstorUnit2->shots2[currentUnit].state)
        {
            Pointer<CFrame> frame2 = CFrame_SearchFrame(nowMonstorUnit2->units[currentUnit].charas[0].rootFrame, stackString);
            if (!frame2)
            {
                printf(0x29d0d0 /* "not shot null !!\n" */);
                return 1;
            }
            w.nowMonstorUnit->shots2[currentUnit].frame = frame2;
            w.nowMonstorUnit->shots2[currentUnit].state = 1;
        }
        w.nowMonstorUnit->shots2[currentUnit].dmg = -1;
        if (argCount == 5)
        {
            int stackInt = GetStackInt3(args + 4);
            w.nowMonstorUnit->shots2[currentUnit].dmg = stackInt;
        }
        return 1;
    }

    // int _SET_SND_FRM(RS_STACKDATA *, int): the monster script's SET_SND_FRM.
    DC_FUNCTION(0x1e4520, "_SET_SND_FRM__FP12RS_STACKDATAi", int, _SET_SND_FRM, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = -1;
        for (int i = 0; turn(i < 16); i++)
        {
            if (nowMonstorUnit->sounds[currentUnit].frameSe[i] == -1)
            {
                if (!nowMonstorUnit->sounds[currentUnit].frameWait[i])
                    n = i;
                break;
            }
        }
        if (n == -1)
            return 1;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->sounds[currentUnit].frameFrom[n] = stackFloat;
        Float stackFloat2 = GetStackFloat3(args + 1);
        w.nowMonstorUnit->sounds[currentUnit].frameTo[n] = stackFloat2;
        int stackInt = GetStackInt3(args + 2);
        w.nowMonstorUnit->sounds[currentUnit].frameSe[n] = stackInt;
        return 1;
    }

    // int _SET_STATUS_CHANGE(RS_STACKDATA *, int): the monster script's SET_STATUS_CHANGE.
    DC_FUNCTION(0x1e5b80, "_SET_STATUS_CHANGE__FP12RS_STACKDATAi", int, _SET_STATUS_CHANGE, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt3(args);
        int stackInt2 = GetStackInt3(args + 1);
        int stackInt3 = GetStackInt3(args + 2);
        if (stackInt3 < 0 || stackInt3 >= 16)
            return 1;
        if (stackInt < 0 || stackInt >= 5)
            stackInt = 0;
        world().nowMonstorUnit->slots[stackInt3].halves02A[stackInt] = stackInt2;
        return 1;
    }

    // int _SET_TEX_ANIME_SW(RS_STACKDATA *, int): the monster script's SET_TEX_ANIME_SW.
    DC_FUNCTION(0x1e5c50, "_SET_TEX_ANIME_SW__FP12RS_STACKDATAi", int, _SET_TEX_ANIME_SW, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int stackInt = GetStackInt3(args);
        int stackInt2 = GetStackInt3(args + 1);
        int stackInt3 = GetStackInt3(args + 2);
        if (stackInt3 < 0 || stackInt3 >= 16)
            return 2;
        if (stackInt2)
        {
            CCharacter_TexAnimeOn(AddressOf(w.nowMonstorUnit, units[stackInt3]), stackInt);
            printf(0x29d0f8 /* "animOn %d\n" */, stackInt);
        }
        else
        {
            CCharacter_TexAnimeOff(AddressOf(w.nowMonstorUnit, units[stackInt3]), stackInt);
            printf(0x29d108 /* "animOff %d\n" */, stackInt);
        }
        return 1;
    }

    // int _STATUS_CHK_ALPHA(RS_STACKDATA *, int): the monster script's STATUS_CHK_ALPHA.
    DC_FUNCTION(0x1e2d20, "_STATUS_CHK_ALPHA__FP12RS_STACKDATAi", int, _STATUS_CHK_ALPHA, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        Pointer<ScriptStackData> arg = args;
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int argCount2 = 0;
        int stackInt = 0;
        if (argCount == 2)
        {
            arg = args + 1;
            stackInt = GetStackInt3(args);
        }
        if (!stackInt)
        {
            if (w.nowMonstorUnit->slots[currentUnit].alphaNow <= 0.0f)
                argCount2 = 1;
        }
        else if (w.nowMonstorUnit->slots[currentUnit].alphaNow >= 128.0f)
            argCount2 = 1;
        SetStack5(arg, argCount2);
        return 1;
    }

    // int _STATUS_GET_DMG_ID(RS_STACKDATA *, int): the monster script's STATUS_GET_DMG_ID.
    DC_FUNCTION(0x1e3600, "_STATUS_GET_DMG_ID__FP12RS_STACKDATAi", int, _STATUS_GET_DMG_ID, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        SetStack5(args, nowMonstorUnit->slots[nowMonstorUnit->currentUnit].dmgId);
        return 1;
    }

    // int _STATUS_GET_HEIGHT(RS_STACKDATA *, int): the monster script's STATUS_GET_HEIGHT.
    DC_FUNCTION(0x1e30f0, "_STATUS_GET_HEIGHT__FP12RS_STACKDATAi", int, _STATUS_GET_HEIGHT, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        SetStack6(args, nowMonstorUnit->slots[nowMonstorUnit->currentUnit].height);
        return 1;
    }

    // int _STATUS_GET_HITDMG_VOL(RS_STACKDATA *, int): the monster script's STATUS_GET_HITDMG_VOL.
    DC_FUNCTION(0x1e3560, "_STATUS_GET_HITDMG_VOL__FP12RS_STACKDATAi", int, _STATUS_GET_HITDMG_VOL, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        SetStack5(args, nowMonstorUnit->slots[nowMonstorUnit->currentUnit].hitDmgVol);
        return 1;
    }

    // int _STATUS_GET_LIFE_RATE(RS_STACKDATA *, int): the monster script's STATUS_GET_LIFE_RATE.
    DC_FUNCTION(0x1e2f50, "_STATUS_GET_LIFE_RATE__FP12RS_STACKDATAi", int, _STATUS_GET_LIFE_RATE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        SetStack6(args, 100.0f * (Float(nowMonstorUnit->slots[currentUnit].life) / Float(nowMonstorUnit->slots[currentUnit].maxLife)));
        return 1;
    }

    // int _STATUS_GET_MOTION_ID(RS_STACKDATA *, int): the monster script's STATUS_GET_MOTION_ID.
    DC_FUNCTION(0x1e35b0, "_STATUS_GET_MOTION_ID__FP12RS_STACKDATAi", int, _STATUS_GET_MOTION_ID, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        SetStack5(args, nowMonstorUnit->units[nowMonstorUnit->currentUnit].charas[0].motionNo);
        return 1;
    }

    // int _STATUS_SET_ALPHA(RS_STACKDATA *, int): the monster script's STATUS_SET_ALPHA.
    DC_FUNCTION(0x1e2c60, "_STATUS_SET_ALPHA__FP12RS_STACKDATAi", int, _STATUS_SET_ALPHA, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->slots[currentUnit].alpha = stackFloat;
        if (argCount != 2)
        {
            w.nowMonstorUnit->slots[currentUnit].alphaWait = 0;
            return 1;
        }
        Float alpha = Float(GetStackInt3(args + 1));
        w.nowMonstorUnit->slots[currentUnit].alpha = alpha;
        return 1;
    }

    // int _STATUS_SET_CLIPLEVEL(RS_STACKDATA *, int): the monster script's STATUS_SET_CLIPLEVEL.
    DC_FUNCTION(0x1e3500, "_STATUS_SET_CLIPLEVEL__FP12RS_STACKDATAi", int, _STATUS_SET_CLIPLEVEL, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->slots[currentUnit].clipLevel = stackFloat;
        return 1;
    }

    // int _STATUS_SET_COL_OFF(RS_STACKDATA *, int): the monster script's STATUS_SET_COL_OFF.
    DC_FUNCTION(0x1e2ef0, "_STATUS_SET_COL_OFF__FP12RS_STACKDATAi", int, _STATUS_SET_COL_OFF, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt = GetStackInt3(args);
        w.nowMonstorUnit->slots[currentUnit].colOff = stackInt;
        return 1;
    }

    // int _STATUS_SET_DEAD(RS_STACKDATA *, int): the monster script's STATUS_SET_DEAD.
    DC_FUNCTION(0x1e2e30, "_STATUS_SET_DEAD__FP12RS_STACKDATAi", int, _STATUS_SET_DEAD, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->slots[nowMonstorUnit->currentUnit].state = -1;
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        nowMonstorUnit2->liveCount--;
        return 1;
    }

    // int _STATUS_SET_EVENT(RS_STACKDATA *, int): the monster script's STATUS_SET_EVENT.
    DC_FUNCTION(0x1e2e80, "_STATUS_SET_EVENT__FP12RS_STACKDATAi", int, _STATUS_SET_EVENT, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt3(args);
        world().nowMonstorUnit->pendingEvent = stackInt;
        return 1;
    }

    // int _STATUS_SET_FALL(RS_STACKDATA *, int): the monster script's STATUS_SET_FALL.
    DC_FUNCTION(0x1e2b70, "_STATUS_SET_FALL__FP12RS_STACKDATAi", int, _STATUS_SET_FALL, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt = GetStackInt3(args);
        w.nowMonstorUnit->slots[currentUnit].fall = stackInt;
        return 1;
    }

    // int _STATUS_SET_LIFE(RS_STACKDATA *, int): the monster script's STATUS_SET_LIFE.
    DC_FUNCTION(0x1e5a90, "_STATUS_SET_LIFE__FP12RS_STACKDATAi", int, _STATUS_SET_LIFE, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->slots[currentUnit].life = fptosi(Float(nowMonstorUnit->slots[currentUnit].maxLife) * stackFloat);
        return 1;
    }

    // int _STATUS_SET_LOCKON_DIST(RS_STACKDATA *, int): the monster script's STATUS_SET_LOCKON_DIST.
    DC_FUNCTION(0x1e3650, "_STATUS_SET_LOCKON_DIST__FP12RS_STACKDATAi", int, _STATUS_SET_LOCKON_DIST, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->slots[currentUnit].lockOnDist = stackFloat;
        return 1;
    }

    // int _STATUS_SET_LOCKON_TRG(RS_STACKDATA *, int): the monster script's STATUS_SET_LOCKON_TRG.
    DC_FUNCTION(0x1e3710, "_STATUS_SET_LOCKON_TRG__FP12RS_STACKDATAi", int, _STATUS_SET_LOCKON_TRG, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = 1.0f;
        Float stackFloat2 = 1.0f;
        int stackString = GetStackString3(args);
        if (argCount == 3)
        {
            stackFloat = GetStackFloat3(args + 1);
            stackFloat2 = GetStackFloat3(args + 2);
        }
        Pointer<CFrame> frame2 = CFrame_SearchFrame(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, stackString);
        if (!frame2)
            printf(0x29d050 /* "lock:NofFountNull %s\n" */, stackString);
        else
        {
            w.nowMonstorUnit->slots[currentUnit].lockOnTrg = frame2;
            w.nowMonstorUnit->slots[currentUnit].lockOnWidth = stackFloat;
            w.nowMonstorUnit->slots[currentUnit].lockOnHeight = stackFloat2;
        }
        return 1;
    }

    // int _STATUS_SET_MUTEKI(RS_STACKDATA *, int): the monster script's STATUS_SET_MUTEKI.
    DC_FUNCTION(0x1e2bd0, "_STATUS_SET_MUTEKI__FP12RS_STACKDATAi", int, _STATUS_SET_MUTEKI, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt = GetStackInt3(args);
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        if (nowMonstorUnit->slots[currentUnit].life > 0 && nowMonstorUnit->slots[currentUnit].wordE4)
            stackInt = 0;
        nowMonstorUnit->slots[currentUnit].muteki = stackInt;
        return 1;
    }

    // int _STATUS_SET_PALLET(RS_STACKDATA *, int): the monster script's STATUS_SET_PALLET.
    DC_FUNCTION(0x1e3320, "_STATUS_SET_PALLET__FP12RS_STACKDATAi", int, _STATUS_SET_PALLET, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        Pointer<ScriptStackData> arg = args;
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        if (argCount == 5)
        {
            Float stackFloat = GetStackFloat3(args);
            w.nowMonstorUnit->slots[currentUnit].flashR = stackFloat;
            Float stackFloat2 = GetStackFloat3(args + 1);
            w.nowMonstorUnit->slots[currentUnit].flashG = stackFloat2;
            arg = args + 3;
            Float stackFloat3 = GetStackFloat3(args + 2);
            w.nowMonstorUnit->slots[currentUnit].flashB = stackFloat3;
        }
        else
        {
            int wordC8 = nowMonstorUnit->slots[currentUnit].wordC8.address;
            nowMonstorUnit->slots[currentUnit].flashR = Float(elmColor[wordC8].red);
            w.nowMonstorUnit->slots[currentUnit].flashG = Float(elmColor[wordC8].green);
            w.nowMonstorUnit->slots[currentUnit].flashB = Float(elmColor[wordC8].blue);
        }
        int stackInt = GetStackInt3(arg);
        w.nowMonstorUnit->slots[currentUnit].pallet = stackInt;
        Float stackFloat = GetStackFloat3(arg + 1);
        w.nowMonstorUnit->slots[currentUnit].pulseStep = stackFloat;
        w.nowMonstorUnit->slots[currentUnit].pulse = 0.0f;
        return 1;
    }

    // int _STATUS_SET_SHADOW_LEN(RS_STACKDATA *, int): the monster script's STATUS_SET_SHADOW_LEN.
    DC_FUNCTION(0x1e36b0, "_STATUS_SET_SHADOW_LEN__FP12RS_STACKDATAi", int, _STATUS_SET_SHADOW_LEN, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat = GetStackFloat3(args);
        w.nowMonstorUnit->slots[currentUnit].shadowLen = stackFloat;
        return 1;
    }

    // int _STOP_LOOP_SND(RS_STACKDATA *, int): the monster script's STOP_LOOP_SND.
    DC_FUNCTION(0x1e4740, "_STOP_LOOP_SND__FP12RS_STACKDATAi", int, _STOP_LOOP_SND, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int loopSe = nowMonstorUnit->sounds[currentUnit].loopSe;
        if (loopSe == -1)
            return 1;
        nowMonstorUnit->sounds[currentUnit].loopSe = -1;
        SndSeStop(loopSe, currentUnit << 1);
        return 1;
    }

    // _STATUS_GET_USER_VECTOR(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, getCharacterVector,
    // sceVu0Normalize, SetStack.
    DC_FUNCTION(0x1e2fe0, "_STATUS_GET_USER_VECTOR__FP12RS_STACKDATAi", int, _STATUS_GET_USER_VECTOR, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> direction(frame + 0x30);
        Pointer<ScriptStackData> arg = args;
        int stackInt = 0;
        if (argCount == 4)
        {
            arg = args + 1;
            stackInt = GetStackInt3(args);
        }
        Pointer<ScriptStackData> arg2 = arg + 1;
        Float stackFloat = 0.0f + 0.017453292f * GetStackFloat3(arg);
        if (stackFloat > 3.1415927f)
            stackFloat -= 6.2831855f;
        if (stackFloat < -3.1415927f)
            stackFloat += 6.2831855f;
        getCharacterVector(direction, stackFloat);
        if (stackInt)
            sceVu0Normalize(direction, direction);
        Pointer<ScriptStackData> arg3 = arg2 + 1;
        SetStack6(arg2, direction->x);
        SetStack6(arg3, direction->y);
        SetStack6(arg3 + 1, direction->z);
        return 1;
    }

    // _GET_RAND(RS_STACKDATA *, int): it calls GetStackInt, rand, fptosi, SetStack.
    DC_FUNCTION(0x1e3140, "_GET_RAND__FP12RS_STACKDATAi", int, _GET_RAND, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt3(args);
        SetStack5(args + 1, fptosi(Float(stackInt) * Float(rand()) / 2.1474836e+09f));
        return 1;
    }

    // _GET_RANDF(RS_STACKDATA *, int): it calls GetStackFloat, rand, fptosi, SetStack.
    DC_FUNCTION(0x1e31d0, "_GET_RANDF__FP12RS_STACKDATAi", int, _GET_RANDF, (Pointer<ScriptStackData> args, int argCount))
    {
        Float stackFloat = GetStackFloat3(args);
        SetStack6(args + 1, Float(fptosi(stackFloat * Float(rand()) / 2.1474836e+09f)));
        return 1;
    }

    // _SIN_DEG(RS_STACKDATA *, int): it calls GetStackFloat, sinf, SetStack.
    DC_FUNCTION(0x1e3260, "_SIN_DEG__FP12RS_STACKDATAi", int, _SIN_DEG, (Pointer<ScriptStackData> args, int argCount))
    {
        Float stackFloat = GetStackFloat3(args);
        SetStack6(args + 1, sinf(0.017453292f * stackFloat));
        return 1;
    }

    // _COS_DEG(RS_STACKDATA *, int): it calls GetStackFloat, cosf, SetStack.
    DC_FUNCTION(0x1e32c0, "_COS_DEG__FP12RS_STACKDATAi", int, _COS_DEG, (Pointer<ScriptStackData> args, int argCount))
    {
        Float stackFloat = GetStackFloat3(args);
        SetStack6(args + 1, cosf(0.017453292f * stackFloat));
        return 1;
    }

    // _SET_SND_NOW(RS_STACKDATA *, int): it calls GetStackInt, SndSePlay.
    DC_FUNCTION(0x1e47f0, "_SET_SND_NOW__FP12RS_STACKDATAi", int, _SET_SND_NOW, (Pointer<ScriptStackData> args, int argCount))
    {
        SndSePlay(GetStackInt3(args), -1, 0);
        return 1;
    }

    // _SET_GLOBAL_INT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1e5190, "_SET_GLOBAL_INT__FP12RS_STACKDATAi", int, _SET_GLOBAL_INT, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt3(args);
        GL_INT[stackInt] = GetStackInt3(args + 1);
        return 1;
    }

    // _GET_GLOBAL_INT(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x1e51f0, "_GET_GLOBAL_INT__FP12RS_STACKDATAi", int, _GET_GLOBAL_INT, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<BtScriptGlobals> btScriptGlobals = (GL_INT + GetStackInt3(args)).as<BtScriptGlobals>();
        SetStack5(args + 1, btScriptGlobals->globals[0]);
        return 1;
    }

    // _BOSS_FADE_OUT(RS_STACKDATA *, int): it calls EdFadeInit, EdFadeOut.
    DC_FUNCTION(0x1e5fc0, "_BOSS_FADE_OUT__FP12RS_STACKDATAi", int, _BOSS_FADE_OUT, (Pointer<ScriptStackData> args, int argCount))
    {
        EdFadeInit();
        EdFadeOut(120, 0.0f, 0.0f, 0.0f);
        btActStatus().padOn = 0;
        btActStatus().frozen = 1;
        return 1;
    }

    // _CHEKC_FADE_OUT(RS_STACKDATA *, int): it calls EdFadeOutCheck, SetStack.
    DC_FUNCTION(0x1e6010, "_CHEKC_FADE_OUT__FP12RS_STACKDATAi", int, _CHEKC_FADE_OUT, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack5(args, EdFadeOutCheck());
        return 1;
    }

    // _GET_MOVE_VEC(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1e6360, "_GET_MOVE_VEC__FP12RS_STACKDATAi", int, _GET_MOVE_VEC, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack6(args, btActStatus().scriptVecX);
        SetStack6(args + 1, btActStatus().scriptVecY);
        SetStack6(args + 2, btActStatus().scriptVecZ);
        return 1;
    }

    // BtSetEventExtendTable(): it calls printf.
    DC_FUNCTION(0x1e67a0, "BtSetEventExtendTable__Fv", void, BtSetEventExtendTable, ())
    {
        for (int i = 0; turn(i < 256); i++)
            ext_func_2[i] = 0;
        int i = 0;
        do
        {
            int func2 = ext_func_info_3[i].func;
            if (!func2)
                return;
            for (int i2 = 0; turn(i2 < i); i2++)
            {
                int no = ext_func_info_3[i].no;
                if (no == ext_func_info_3[i2].no)
                {
                    printf(0x29d120 /* "same ext_func_no!!!\n" */, no, i2, i * 8, func2);
                    do
                    {
                    } while (turn(true));
                }
            }
            int no = ext_func_info_3[i].no;
            if (no >= 0 && no < 256)
                ext_func_2[no] = func2;
            else
                printf(0x29d140 /* "ext func over!!" */);
            i++;
        } while (turn(true));
    }

    // BtSetEventScript(CRunScript *, char *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, CRunScript::load,
    // CRunScript::ext_func.
    DC_FUNCTION(0x1e66f0, "BtSetEventScript__FP10CRunScriptPcP14CDataAlloc2<1>", void, BtSetEventScript, (Pointer<CRunScript> runScript, Pointer<char> program, Pointer<CDataAlloc2> dataAlloc2))
    {
        Pointer<ScriptStackData> n1_Alloc(CDataAlloc2_1_Alloc(dataAlloc2, 64));
        CRunScript_load(runScript, program, n1_Alloc, 128, CDataAlloc2_1_Alloc(dataAlloc2, 384), 512);
        CRunScript_ext_func(runScript, ext_func_2, 256);
    }
}
