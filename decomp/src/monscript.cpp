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
    DC_FUNCTION(0x1e1b90, "_CHK_MOTION_FRM__FP12RS_STACKDATAi", int, _CHK_MOTION_FRM, (int a0, int a1))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        int n = nowMonstorUnit->currentUnit * 13584 + nowMonstorUnit.address;
        Float motionFrame = Member(MonsterModel, charas[0].motionFrame, uint32_t(n + 0x1ffc0));
        Float f2 = Float(Member(MonsterModel, charas[0].keyData, uint32_t(n + 0x20014))->motions[int(Member(MonsterModel, charas[0].motionNo, uint32_t(n + 0x20938)))].endFrame);
        int n2 = 0;
        if (motionFrame >= f2 - 1.0f && motionFrame < f2)
            n2 = 1;
        int n3 = a0 + 8;
        SetStack5(a0, n2);
        if (a1 != 2)
            return 1;
        SetStack6(n3, motionFrame);
        return 1;
    }

    // int _CHK_MOVE(RS_STACKDATA *, int): the monster script's CHK_MOVE.
    DC_FUNCTION(0x1e2120, "_CHK_MOVE__FP12RS_STACKDATAi", int, _CHK_MOVE, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = 0;
        if (0.0f == nowMonstorUnit->slots[currentUnit].move)
            n = 1;
        int n2 = a0 + 8;
        SetStack5(a0, n);
        if (a1 != 2)
            return 1;
        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[currentUnit]);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector);
        SetStack6(n2, DistVector2(AddressOf(w.nowMonstorUnit, slots[currentUnit].dirX), vector));
        return 1;
    }

    // int _CHK_MOVE_INFO(RS_STACKDATA *, int): the monster script's CHK_MOVE_INFO.
    DC_FUNCTION(0x1e2920, "_CHK_MOVE_INFO__FP12RS_STACKDATAi", int, _CHK_MOVE_INFO, (int a0, int a1))
    {
        Frame<0x70> frame;
        Pointer<ChkMoveInfoScriptFrame> chkMoveInfoScriptFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        Pointer<FVector> vector3(frame + 0x60);
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = 1;
        callAt<void>(nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr, AddressOf(nowMonstorUnit, units[currentUnit]), vector);
        int n2 = a0 + 8;
        vector2->x = GetStackFloat3(a0);
        int n3 = n2 + 8;
        vector2->y = GetStackFloat3(n2);
        int n4 = n3 + 8;
        vector2->z = GetStackFloat3(n3);
        chkMoveInfoScriptFrame->pos.y += 5.0f;
        vector2->y += 5.0f;
        int n5 = currentUnit * 5;
        int n6 = n5 * 80 + w.nowMonstorUnit.address;
        if (CheckHit(Member(MonsterSlot, polys, uint32_t(n6 + 0x1e41c)), Member(MonsterSlot, polyCount, uint32_t(n6 + 0x1e420)), vector, vector2, vector3, 0, 0) >= 0)
            n = 0;
        SetStack5(n4, n);
        return 1;
    }

    // int _CHK_ROTATION(RS_STACKDATA *, int): the monster script's CHK_ROTATION.
    DC_FUNCTION(0x1e20b0, "_CHK_ROTATION__FP12RS_STACKDATAi", int, _CHK_ROTATION, (int a0, int a1))
    {
        Pointer<MonsterSlot> nowMonstorUnit = world().nowMonstorUnit.as<MonsterSlot>();
        int n = 0;
        if (0.0f == Member(MonsterSlot, rotation, Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit * 400 + nowMonstorUnit.address + 0x1e454))
            n = 1;
        SetStack5(a0, n);
        return 1;
    }

    // int _CHK_USER_INNER_PRODUCT(RS_STACKDATA *, int): the monster script's CHK_USER_INNER_PRODUCT.
    DC_FUNCTION(0x1e2220, "_CHK_USER_INNER_PRODUCT__FP12RS_STACKDATAi", int, _CHK_USER_INNER_PRODUCT, (int a0, int a1))
    {
        Frame<0x130> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<uint32_t> values(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<FVector> vector3(frame + 0x90);
        Pointer<FVector> vector4(frame + 0xa0);
        Pointer<FMatrix> matrix(frame + 0xb0);
        Pointer<FMatrix> matrix2(frame + 0xf0);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int n = 0;
        int n2 = a0 + 8;
        Float f2 = 1.0f - 0.011111111f * Float(GetStackInt3(a0));
        Float stackFloat3 = Float(100000);
        if (a1 == 3)
        {
            int n3 = n2;
            n2 = n3 + 8;
            stackFloat3 = GetStackFloat3(n3);
        }
        sceVu0CopyVector(vector2, AddressOf(CharaMain, posX));
        int n3 = currentUnit * 13584;
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit.address + n3 + 0x1fcd0);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector);
        Pointer<MonsterModel> monsterModel2(w.nowMonstorUnit.address + n3 + 0x1fcd0);
        callAt<void>(monsterModel2->charas[0].vtable->getRotationPtr, monsterModel2, values);
        copyBytes(vector4, 0x291830, 16);
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix2, matrix, asFloat(values[1]));
        sceVu0ApplyMatrix(vector4, matrix2, vector4);
        sceVu0Normalize(vector4, vector4);
        vector3->x = vector->x - vector2->x;
        vector3->z = vector->z - vector2->z;
        vector3->y = 0.0f;
        vector3->w = 1.0f;
        sceVu0Normalize(vector3, vector3);
        Float sceVu0InnerProduct2 = sceVu0InnerProduct(vector4, vector3);
        int n4 = sceVu0InnerProduct2.bits;
        if (sceVu0InnerProduct2 >= f2)
        {
            Float distVector2 = DistVector2(vector, vector2);
            n4 = distVector2.bits;
            if (distVector2 < stackFloat3)
                n = 1;
        }
        SetStack5(n2, n);
        return n4;
    }

    // int _DEL_LOOP_SND(RS_STACKDATA *, int): the monster script's DEL_LOOP_SND.
    DC_FUNCTION(0x1e47b0, "_DEL_LOOP_SND__FP12RS_STACKDATAi", int, _DEL_LOOP_SND, (int a0, int a1))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        nowMonstorUnit->sounds[nowMonstorUnit->currentUnit].loopSe = -1;
        return 1;
    }

    // int _DEL_REFERENCE(RS_STACKDATA *, int): the monster script's DEL_REFERENCE.
    DC_FUNCTION(0x1e6630, "_DEL_REFERENCE__FP12RS_STACKDATAi", int, _DEL_REFERENCE, (int a0, int a1))
    {
        int n = GetStackInt3(a0) * 13584;
        int rootFrame = Member(MonsterModel, charas[0].rootFrame, n + world().nowMonstorUnit.address + 0x1fd8c).address;
        if (!rootFrame)
            return 1;
        CFrame_DeleteReference(rootFrame);
        return 1;
    }

    // int _GET_COL_HIT_ID(RS_STACKDATA *, int): the monster script's GET_COL_HIT_ID.
    DC_FUNCTION(0x1e48a0, "_GET_COL_HIT_ID__FP12RS_STACKDATAi", int, _GET_COL_HIT_ID, (int a0, int a1))
    {
        Pointer<MonsterUnitWork> nowMonstorUnit = world().nowMonstorUnit.as<MonsterUnitWork>();
        SetStack5(a0, Member(MonsterUnitWork, word500, Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit * 1296 + nowMonstorUnit.address + 0x55750));
        return 1;
    }

    // int _GET_DIRECTION(RS_STACKDATA *, int): the monster script's GET_DIRECTION.
    DC_FUNCTION(0x1e2640, "_GET_DIRECTION__FP12RS_STACKDATAi", int, _GET_DIRECTION, (int a0, int a1))
    {
        Frame<0xd0> frame;
        Pointer<uint32_t> values(frame + 0x30);
        Pointer<FMatrix> matrix(frame + 0x40);
        Pointer<FMatrix> matrix2(frame + 0x80);
        Pointer<FVector> vector(frame + 0xc0);
        int n = a0;
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        Pointer<MonsterModel> monsterModel = AddressOf(nowMonstorUnit, units[nowMonstorUnit->currentUnit]);
        callAt<void>(monsterModel->charas[0].vtable->getRotationPtr, monsterModel, values);
        if (a1 == 4)
        {
            int n2 = n;
            n = n2 + 8;
            Float stackFloat3 = GetStackFloat3(n2);
            Float f2 = asFloat(values[1]) + 0.017453292f * stackFloat3;
            values[1] = f2.bits;
            if (f2 > 3.1415927f)
                values[1] = (asFloat(values[1]) - 6.2831855f).bits;
            Float f3 = asFloat(values[1]);
            if (f3 < -3.1415927f)
                values[1] = (f3 + 6.2831855f).bits;
        }
        copyBytes(vector, 0x291840, 16);
        sceVu0UnitMatrix(matrix2);
        sceVu0RotMatrixY(matrix, matrix2, asFloat(values[1]));
        sceVu0ApplyMatrix(vector, matrix, vector);
        vector->w = 1.0f;
        sceVu0Normalize(vector, vector);
        int n2 = n;
        int n3 = n2 + 8;
        SetStack6(n2, vector->x);
        SetStack6(n3, vector->y);
        SetStack6(n3 + 8, vector->z);
        return 1;
    }

    // int _GET_DISTANCE(RS_STACKDATA *, int): the monster script's GET_DISTANCE.
    DC_FUNCTION(0x1e1d00, "_GET_DISTANCE__FP12RS_STACKDATAi", int, _GET_DISTANCE, (int a0, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> vector2(frame + 0x40);
        int n = a0;
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        Pointer<MonsterModel> monsterModel = AddressOf(nowMonstorUnit, units[nowMonstorUnit->currentUnit]);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector);
        if (a1 == 1)
            sceVu0CopyVector(vector2, AddressOf(CharaMain, posX));
        else
        {
            int n2 = n;
            int n3 = n2 + 8;
            vector2->x = GetStackFloat3(n2);
            int n4 = n3 + 8;
            vector2->y = GetStackFloat3(n3);
            n = n4 + 8;
            vector2->z = GetStackFloat3(n4);
        }
        SetStack6(n, DistVector2(vector, vector2));
        return 1;
    }

    // int _GET_MONSTOR_FRM(RS_STACKDATA *, int): the monster script's GET_MONSTOR_FRM.
    DC_FUNCTION(0x1e49c0, "_GET_MONSTOR_FRM__FP12RS_STACKDATAi", int, _GET_MONSTOR_FRM, (int a0, int a1))
    {
        int n = GetStackInt3(a0) * 13584;
        SetStack6(a0 + 8, Member(MonsterModel, charas[0].motionFrame, n + world().nowMonstorUnit.address + 0x1ffc0));
        return 1;
    }

    // int _GET_MONSTOR_POS(RS_STACKDATA *, int): the monster script's GET_MONSTOR_POS.
    DC_FUNCTION(0x1e4920, "_GET_MONSTOR_POS__FP12RS_STACKDATAi", int, _GET_MONSTOR_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        World &w = world();
        int n = a0 + 8;
        int n2 = GetStackInt3(a0) * 13584;
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit.address + n2 + 0x1fcd0);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector);
        int n3 = n + 8;
        SetStack6(n, vector->x);
        SetStack6(n3, vector->y);
        SetStack6(n3 + 8, vector->z);
        return 1;
    }

    // int _GET_MONSTOR_VECTOR(RS_STACKDATA *, int): the monster script's GET_MONSTOR_VECTOR.
    DC_FUNCTION(0x1e5870, "_GET_MONSTOR_VECTOR__FP12RS_STACKDATAi", int, _GET_MONSTOR_VECTOR, (int a0, int a1))
    {
        Frame<0x100> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FMatrix> matrix(frame + 0x80);
        Pointer<FMatrix> matrix2(frame + 0xc0);
        World &w = world();
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        Float f2 = 0.0f;
        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[stackInt3]);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector2);
        int n2 = n + 8;
        vector->x = GetStackFloat3(n);
        int n3 = n2 + 8;
        vector->y = GetStackFloat3(n2);
        int n4 = n3 + 8;
        vector->z = GetStackFloat3(n3);
        vector->w = 1.0f;
        if (a1 == 8)
        {
            int n5 = n4;
            n4 = n5 + 8;
            Float stackFloat3 = GetStackFloat3(n5);
            if (stackFloat3 >= 180.0f)
                stackFloat3 -= 360.0f;
            f2 = 0.017453292f * stackFloat3;
            if (f2 > 6.2831855f)
                f2 -= 6.2831855f;
            if (f2 < -3.1415927f)
                f2 += 6.2831855f;
        }
        vector->x -= vector2->x;
        vector->y -= vector2->y;
        vector->z -= vector2->z;
        sceVu0Normalize(vector, vector);
        if (a1 == 8)
        {
            sceVu0UnitMatrix(matrix2);
            sceVu0RotMatrixY(matrix, matrix2, f2);
            sceVu0ApplyMatrix(vector, matrix, vector);
        }
        int n5 = n4;
        int n6 = n5 + 8;
        SetStack6(n5, vector->x);
        SetStack6(n6, vector->y);
        SetStack6(n6 + 8, vector->z);
        return 1;
    }

    // int _GET_MOTION_FRM(RS_STACKDATA *, int): the monster script's GET_MOTION_FRM.
    DC_FUNCTION(0x1e1c60, "_GET_MOTION_FRM__FP12RS_STACKDATAi", int, _GET_MOTION_FRM, (int a0, int a1))
    {
        Pointer<MonsterModel> nowMonstorUnit = world().nowMonstorUnit.as<MonsterModel>();
        SetStack6(a0, Member(MonsterModel, charas[0].motionFrame, Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit * 13584 + nowMonstorUnit.address + 0x1ffc0));
        return 1;
    }

    // int _GET_NEAR_MONSTER(RS_STACKDATA *, int): the monster script's GET_NEAR_MONSTER.
    DC_FUNCTION(0x1e5e20, "_GET_NEAR_MONSTER__FP12RS_STACKDATAi", int, _GET_NEAR_MONSTER, (int a0, int a1))
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        Float f2 = 240.0f;
        int n = -1;
        int n2 = callAt<int>(nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr, AddressOf(nowMonstorUnit, units[currentUnit]), vector);
        for (int i = 0; turn(i < 16); i++)
        {
            if (i != currentUnit)
            {
                int nowMonstorUnit2 = w.nowMonstorUnit.address;
                if (Pointer<MonsterSlot>(i * 400 + nowMonstorUnit2 + 0x1e3d0)->state == 2)
                {
                    callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(nowMonstorUnit2 + i * 13584 + 0x1fd70))->getPositionPtr, nowMonstorUnit2 + i * 13584 + 0x1fcd0, vector2);
                    Float distVector2 = DistVector2(vector, vector2);
                    n2 = distVector2.bits;
                    if (distVector2 < f2)
                    {
                        sceVu0CopyVector(vector3, vector2);
                        f2 = distVector2;
                        n = i;
                    }
                }
            }
        }
        int n3 = a0 + 8;
        SetStack6(a0, vector3->x);
        int n4 = n3 + 8;
        SetStack6(n3, vector3->y);
        SetStack6(n4, vector3->z);
        SetStack5(n4 + 8, n);
        return n2;
    }

    // int _GET_OBJ_POS(RS_STACKDATA *, int): the monster script's GET_OBJ_POS.
    DC_FUNCTION(0x1e5240, "_GET_OBJ_POS__FP12RS_STACKDATAi", int, _GET_OBJ_POS2, (int a0, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> vector2(frame + 0x40);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int n = a0 + 8;
        int stackString3 = GetStackString3(a0);
        int frame2 = CFrame_SearchFrame(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, stackString3);
        sceVu0CopyVector(vector, frame2 + 544);
        CFrame_GetWorldPosition(frame2, vector2, vector);
        int n2 = n + 8;
        SetStack6(n, vector2->x);
        SetStack6(n2, vector2->y);
        SetStack6(n2 + 8, vector2->z);
        return 1;
    }

    // int _GET_POSITION(RS_STACKDATA *, int): the monster script's GET_POSITION.
    DC_FUNCTION(0x1e1df0, "_GET_POSITION__FP12RS_STACKDATAi", int, _GET_POSITION, (int a0, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x40);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        int fptosi2 = fptosi(stackFloat3);
        if (fptosi2 == -1)
        {
            Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[currentUnit]);
            callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector, Float(stackFloat3));
        }
        if (fptosi2 == -2)
            sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        int n2 = n + 8;
        SetStack6(n, vector->x);
        SetStack6(n2, vector->y);
        SetStack6(n2 + 8, vector->z);
        return 1;
    }

    // int _GET_SCRIPT_ID(RS_STACKDATA *, int): the monster script's GET_SCRIPT_ID.
    DC_FUNCTION(0x1e48f0, "_GET_SCRIPT_ID__FP12RS_STACKDATAi", int, _GET_SCRIPT_ID, (int a0, int a1))
    {
        SetStack5(a0, world().nowMonstorUnit->currentUnit);
        return 1;
    }

    // int _GET_STATUS_BIN2(RS_STACKDATA *, int): the monster script's GET_STATUS_BIN2.
    DC_FUNCTION(0x1e5d60, "_GET_STATUS_BIN2__FP12RS_STACKDATAi", int, _GET_STATUS_BIN2, (int a0, int a1))
    {
        Pointer<MonsterSlot> nowMonstorUnit = world().nowMonstorUnit.as<MonsterSlot>();
        int currentUnit = Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit;
        int bin2 = Member(MonsterSlot, bin2, currentUnit * 400 + nowMonstorUnit.address + 0x1e3e0);
        Member(MonsterSlot, bin2, currentUnit * 400 + nowMonstorUnit.address + 0x1e3e0) = bin2;
        SetStack5(a0, bin2);
        return 1;
    }

    // int _GET_VECTOR(RS_STACKDATA *, int): the monster script's GET_VECTOR.
    DC_FUNCTION(0x1e2430, "_GET_VECTOR__FP12RS_STACKDATAi", int, _GET_VECTOR, (int a0, int a1))
    {
        Frame<0x100> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FMatrix> matrix(frame + 0x80);
        Pointer<FMatrix> matrix2(frame + 0xc0);
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        Float f2 = 0.0f;
        Pointer<MonsterModel> monsterModel = AddressOf(nowMonstorUnit, units[nowMonstorUnit->currentUnit]);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector2);
        int n = a0 + 8;
        vector->x = GetStackFloat3(a0);
        int n2 = n + 8;
        vector->y = GetStackFloat3(n);
        int n3 = n2 + 8;
        vector->z = GetStackFloat3(n2);
        vector->w = 1.0f;
        if (a1 == 7)
        {
            int n4 = n3;
            n3 = n4 + 8;
            Float stackFloat3 = GetStackFloat3(n4);
            if (stackFloat3 >= 180.0f)
                stackFloat3 -= 360.0f;
            f2 = 0.017453292f * stackFloat3;
            if (f2 > 6.2831855f)
                f2 -= 6.2831855f;
            if (f2 < -3.1415927f)
                f2 += 6.2831855f;
        }
        vector->x -= vector2->x;
        vector->y -= vector2->y;
        vector->z -= vector2->z;
        sceVu0Normalize(vector, vector);
        if (a1 == 7)
        {
            sceVu0UnitMatrix(matrix2);
            sceVu0RotMatrixY(matrix, matrix2, f2);
            sceVu0ApplyMatrix(vector, matrix, vector);
        }
        int n4 = n3;
        int n5 = n4 + 8;
        SetStack6(n4, vector->x);
        SetStack6(n5, vector->y);
        SetStack6(n5 + 8, vector->z);
        return 1;
    }

    // int _LOOKAT(RS_STACKDATA *, int): the monster script's LOOKAT.
    DC_FUNCTION(0x1e5480, "_LOOKAT__FP12RS_STACKDATAi", int, _LOOKAT, (int a0, int a1))
    {
        Frame<0xe0> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<uint8_t> bytes(frame + 0x50);
        Pointer<FMatrix> matrix(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> vector4(frame + 0xa0);
        Pointer<FVector> vector5(frame + 0xb0);
        Pointer<FVector> vector6(frame + 0xc0);
        Pointer<FVector> vector7(frame + 0xd0);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->slots[currentUnit].lookAtX = stackFloat3;
        int n2 = n + 8;
        Float stackFloat32 = GetStackFloat3(n);
        w.nowMonstorUnit->slots[currentUnit].lookAtY = stackFloat32;
        Float stackFloat33 = GetStackFloat3(n2);
        w.nowMonstorUnit->slots[currentUnit].lookAtZ = stackFloat33;
        int stackInt3 = GetStackInt3(n2 + 8);
        sceVu0UnitMatrix(matrix);
        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[currentUnit]);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector);
        Pointer<MonsterModel> monsterModel2 = AddressOf(w.nowMonstorUnit, units[currentUnit]);
        callAt<void>(monsterModel2->charas[0].vtable->getRotationPtr, monsterModel2, bytes);
        sceVu0CopyMatrix(matrix, AddressOf(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, gap144[140]));
        sceVu0SubVector(vector4, AddressOf(w.nowMonstorUnit, slots[currentUnit].lookAtX), vector);
        if (!stackInt3)
        {
            sceVu0Normalize(vector5, vector4);
            sceVu0OuterProduct(vector7, vector5, vector2);
            sceVu0OuterProduct(vector6, vector5, vector7);
            sceVu0CopyVector(matrix, vector5);
            sceVu0CopyVector(vector2, vector6);
            sceVu0CopyVector(vector3, vector7);
            CFrame_SetTransMatrix(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, matrix);
        }
        if (stackInt3 == 1)
        {
            sceVu0Normalize(vector6, vector4);
            sceVu0OuterProduct(vector5, vector6, vector3);
            sceVu0OuterProduct(vector7, vector5, vector7);
            sceVu0CopyVector(matrix, vector5);
            sceVu0CopyVector(vector2, vector6);
            sceVu0CopyVector(vector3, vector7);
            CFrame_SetTransMatrix(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, matrix);
        }
        if (stackInt3 != 2)
            return 1;
        sceVu0Normalize(vector7, vector4);
        sceVu0OuterProduct(vector5, vector7, vector2);
        sceVu0OuterProduct(vector6, vector5, vector7);
        sceVu0CopyVector(matrix, vector5);
        sceVu0CopyVector(vector2, vector6);
        sceVu0CopyVector(vector3, vector7);
        CFrame_SetTransMatrix(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, matrix);
        return 1;
    }

    // int _POP_IGLOBAL(RS_STACKDATA *, int): the monster script's POP_IGLOBAL.
    DC_FUNCTION(0x1e6460, "_POP_IGLOBAL__FP12RS_STACKDATAi", int, _POP_IGLOBAL, (int a0, int a1))
    {
        int currentUnit = world().nowMonstorUnit->currentUnit;
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        if (stackInt3 < 0 || stackInt3 >= 8)
            return 0;
        SetStack5(n, PUSH_INT_DATA[stackInt3 + currentUnit * 8]);
        return 1;
    }

    // int _PUSH_IGLOBAL(RS_STACKDATA *, int): the monster script's PUSH_IGLOBAL.
    DC_FUNCTION(0x1e63c0, "_PUSH_IGLOBAL__FP12RS_STACKDATAi", int, _PUSH_IGLOBAL, (int a0, int a1))
    {
        int currentUnit = world().nowMonstorUnit->currentUnit;
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        if (stackInt3 < 0 || stackInt3 >= 8)
            return 0;
        PUSH_INT_DATA[stackInt3 + currentUnit * 8] = GetStackInt3(n);
        return 1;
    }

    // int _RUN_SCRIPT(RS_STACKDATA *, int): the monster script's RUN_SCRIPT.
    DC_FUNCTION(0x1e2eb0, "_RUN_SCRIPT__FP12RS_STACKDATAi", int, _RUN_SCRIPT, (int a0, int a1))
    {
        int stackInt3 = GetStackInt3(a0);
        world().nowMonstorUnit->pendingEvent = stackInt3;
        printf(0x29d038 /* "run script !!\n" */);
        return 1;
    }

    // int _SET_BIN2(RS_STACKDATA *, int): the monster script's SET_BIN2.
    DC_FUNCTION(0x1e5b20, "_SET_BIN2__FP12RS_STACKDATAi", int, _SET_BIN2, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        w.nowMonstorUnit->slots[currentUnit].bin2 = stackInt3;
        return 1;
    }

    // int _SET_COLLISION_WIDTH(RS_STACKDATA *, int): the monster script's SET_COLLISION_WIDTH.
    DC_FUNCTION(0x1e5dc0, "_SET_COLLISION_WIDTH__FP12RS_STACKDATAi", int, _SET_COLLISION_WIDTH, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->slots[currentUnit].collisionWidth = stackFloat3;
        return 1;
    }

    // int _SET_DMG_COL(RS_STACKDATA *, int): the monster script's SET_DMG_COL.
    DC_FUNCTION(0x1e3db0, "_SET_DMG_COL__FP12RS_STACKDATAi", int, _SET_DMG_COL, (int a0, int a1))
    {
        World &w = world();
        int n = a0 + 8;
        int stackString3 = GetStackString3(a0);
        int n2 = n + 8;
        Float stackFloat3 = GetStackFloat3(n);
        Float stackFloat32 = GetStackFloat3(n2);
        Float stackFloat33 = GetStackFloat3(n2 + 8);
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return 1;
            loopTurned();
            if (!nowMonstorUnit->dmgCols[currentUnit].used[i])
                break;
            i++;
        }
        int frame2 = CFrame_SearchFrame(nowMonstorUnit->units[currentUnit].charas[0].rootFrame, stackString3);
        if (frame2)
        {
            w.nowMonstorUnit->dmgCols[currentUnit].used[i] = 1;
            w.nowMonstorUnit->dmgCols[currentUnit].frame[i] = Pointer<CFrame>(frame2);
            w.nowMonstorUnit->dmgCols[currentUnit].radius[i] = stackFloat3;
            w.nowMonstorUnit->dmgCols[currentUnit].frameFrom[i] = stackFloat32;
            w.nowMonstorUnit->dmgCols[currentUnit].frameTo[i] = stackFloat33;
            w.nowMonstorUnit->dmgCols[currentUnit].lastSlot = i;
        }
        else
        {
            printf(0x29d0b0 /* "[%d] dcol -> %s\n" */, w.nowMonstorUnit->slots[currentUnit].baseModel, stackString3);
            w.nowMonstorUnit->dmgCols[currentUnit].lastSlot = -1;
        }
        return 1;
    }

    // int _SET_DMG_PARA(RS_STACKDATA *, int): the monster script's SET_DMG_PARA.
    DC_FUNCTION(0x1e3fd0, "_SET_DMG_PARA__FP12RS_STACKDATAi", int, _SET_DMG_PARA, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int n = nowMonstorUnit->currentUnit * 848;
        int lastSlot = Member(DamageCols, lastSlot, n + nowMonstorUnit.address + 0x5a690);
        if (lastSlot == -1)
            return 1;
        int n2 = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        Element(DamageCols, damage, lastSlot * 4 + (n + w.nowMonstorUnit.address) + 0x5a4d0) = stackInt3;
        int n3 = n2 + 8;
        int stackInt32 = GetStackInt3(n2);
        Element(DamageCols, attribute, lastSlot * 4 + (n + w.nowMonstorUnit.address) + 0x5a590) = stackInt32;
        int n4 = n3 + 8;
        int stackInt33 = GetStackInt3(n3);
        Element(DamageCols, kind, lastSlot * 4 + (n + w.nowMonstorUnit.address) + 0x5a510) = stackInt33;
        Element(DamageCols, knockAngle, lastSlot * 4 + (n + w.nowMonstorUnit.address) + 370000) = 0.0f;
        if (Element(DamageCols, kind, lastSlot * 4 + (n + w.nowMonstorUnit.address) + 0x5a510) != 3)
            return 1;
        if (a1 != 4)
            return 1;
        Float stackFloat3 = GetStackFloat3(n4);
        Element(DamageCols, knockAngle, lastSlot * 4 + (n + w.nowMonstorUnit.address) + 370000) = stackFloat3;
        return 1;
    }

    // int _SET_GRAVITY(RS_STACKDATA *, int): the monster script's SET_GRAVITY.
    DC_FUNCTION(0x1e6050, "_SET_GRAVITY__FP12RS_STACKDATAi", int, _SET_GRAVITY, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        w.nowMonstorUnit->slots[currentUnit].gravity = stackInt3;
        return 1;
    }

    // int _SET_GUARD_FRAME(RS_STACKDATA *, int): the monster script's SET_GUARD_FRAME.
    DC_FUNCTION(0x1e60b0, "_SET_GUARD_FRAME__FP12RS_STACKDATAi", int, _SET_GUARD_FRAME, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int fptosi2 = fptosi(GetStackFloat3(a0));
        int fptosi3 = fptosi(GetStackFloat3(a0 + 8));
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
        w.nowMonstorUnit->guards[currentUnit].frameFrom[n] = Float(fptosi2);
        w.nowMonstorUnit->guards[currentUnit].frameTo[n] = Float(fptosi3);
        return 1;
    }

    // int _SET_LOCKON_DIST(RS_STACKDATA *, int): the monster script's SET_LOCKON_DIST.
    DC_FUNCTION(0x1e4d10, "_SET_LOCKON_DIST__FP12RS_STACKDATAi", int, _SET_LOCKON_DIST, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->slots[currentUnit].lockOnDist = stackFloat3;
        return 1;
    }

    // int _SET_LOCKON_SW(RS_STACKDATA *, int): the monster script's SET_LOCKON_SW.
    DC_FUNCTION(0x1e4d70, "_SET_LOCKON_SW__FP12RS_STACKDATAi", int, _SET_LOCKON_SW, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        w.nowMonstorUnit->slots[currentUnit].lockOnSw = stackInt3;
        return 1;
    }

    // int _SET_LOOP_SND(RS_STACKDATA *, int): the monster script's SET_LOOP_SND.
    DC_FUNCTION(0x1e4670, "_SET_LOOP_SND__FP12RS_STACKDATAi", int, _SET_LOOP_SND, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->sounds[currentUnit].loopFrom = stackFloat3;
        int n2 = n + 8;
        Float stackFloat32 = GetStackFloat3(n);
        w.nowMonstorUnit->sounds[currentUnit].loopTo = stackFloat32;
        int stackInt3 = GetStackInt3(n2);
        w.nowMonstorUnit->sounds[currentUnit].loopLength = stackInt3;
        int stackInt32 = GetStackInt3(n2 + 8);
        w.nowMonstorUnit->sounds[currentUnit].loopSe = stackInt32;
        return 1;
    }

    // int _SET_MONSTOR_ID(RS_STACKDATA *, int): the monster script's SET_MONSTOR_ID.
    DC_FUNCTION(0x1bc630, "_SET_MONSTOR_ID__FP12RS_STACKDATAi", int, _SET_MONSTOR_ID, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x50);
        World &w = world();
        int n = a0 + 8;
        int stackInt2 = GetStackInt2(a0);
        int stackInt22 = -1;
        if (a1 == 2)
        {
            int n2 = n;
            n = n2 + 8;
            if (GetStackInt2(n2))
            {
                BtLoadMonstor(0);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, 0);
            }
        }
        if (a1 == 5)
        {
            int n2 = n;
            int n3 = n2 + 8;
            int stackInt23 = GetStackInt2(n2);
            int n4 = n3 + 8;
            vector->x = GetStackFloat2(n3);
            int n5 = n4 + 8;
            vector->y = GetStackFloat2(n4);
            n = n5 + 8;
            vector->z = GetStackFloat2(n5);
            if (stackInt23)
            {
                BtLoadMonstor(0);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, 0);
            }
        }
        if (a1 == 6)
        {
            int n2 = n;
            int n3 = n2 + 8;
            int stackInt23 = GetStackInt2(n2);
            int n4 = n3 + 8;
            vector->x = GetStackFloat2(n3);
            int n5 = n4 + 8;
            vector->y = GetStackFloat2(n4);
            vector->z = GetStackFloat2(n5);
            stackInt22 = GetStackInt2(n5 + 8);
            if (stackInt23)
            {
                BtLoadMonstor(0);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, 0);
            }
        }
        CMonstorUnit_SetupViewMonstor(w.nowMonstorUnit, stackInt2, vector, stackInt22);
        return 1;
    }

    // int _SET_MONSTOR_LINK_MOVE(RS_STACKDATA *, int): the monster script's SET_MONSTOR_LINK_MOVE.
    DC_FUNCTION(0x1e4c00, "_SET_MONSTOR_LINK_MOVE__FP12RS_STACKDATAi", int, _SET_MONSTOR_LINK_MOVE, (int a0, int a1))
    {
        World &w = world();
        int stackInt3 = GetStackInt3(a0);
        int stackInt32 = GetStackInt3(a0 + 8);
        int nowMonstorUnit = w.nowMonstorUnit.address;
        sceVu0CopyVector(nowMonstorUnit + stackInt3 * 400 + 0x1e430, nowMonstorUnit + stackInt32 * 400 + 0x1e430);
        int n = AddressOf(w.nowMonstorUnit, slots[0].move).address;
        Member(MonsterSlot, move, uint32_t(n + stackInt3 * 400)) = Member(MonsterSlot, move, uint32_t(n + stackInt32 * 400));
        return 1;
    }

    // int _SET_MONSTOR_MOTION(RS_STACKDATA *, int): the monster script's SET_MONSTOR_MOTION.
    DC_FUNCTION(0x1e4dd0, "_SET_MONSTOR_MOTION__FP12RS_STACKDATAi", int, _SET_MONSTOR_MOTION, (int a0, int a1))
    {
        World &w = world();
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        int n2 = n + 8;
        int stackInt32 = GetStackInt3(n);
        w.nowMonstorUnit->slots[stackInt3].hitDmgVol = -1;
        w.nowMonstorUnit->slots[stackInt3].nextMotionOverride = -1.0f;
        if (a1 == 2)
        {
            Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[stackInt3]);
            monsterModel->charas[0].motionNo = stackInt32;
            monsterModel->charas[0].motionFlags = 0;
            monsterModel->charas[0].motionOverride = -1.0f;
            w.nowMonstorUnit->slots[stackInt3].nextMotion = stackInt32;
            w.nowMonstorUnit->slots[stackInt3].nextMotionFlags = 0;
            int i = 0;
            for (;;)
            {
                int nowMonstorUnit = w.nowMonstorUnit.address;
                if (i >= Member(MonsterSlot, partCount, uint32_t(stackInt3 * 400 + nowMonstorUnit + 0x1e484)))
                    break;
                loopTurned();
                Member(MonsterModel, charas[0].motionNo, uint32_t(nowMonstorUnit + stackInt3 * 13584 + (i + 1) * 4528 + 0x20938)) = stackInt32;
                Member(MonsterModel, charas[0].motionFlags, uint32_t(nowMonstorUnit + stackInt3 * 13584 + (i + 1) * 4528 + 0x20934)) = 0;
                Member(MonsterModel, charas[0].motionOverride, uint32_t(nowMonstorUnit + stackInt3 * 13584 + (i + 1) * 4528 + 0x20930)) = -1.0f;
                i++;
            }
        }
        if (a1 == 3)
        {
            int n3 = n2;
            n2 = n3 + 8;
            Float stackFloat3 = GetStackFloat3(n3);
            Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[stackInt3]);
            monsterModel->charas[0].motionNo = stackInt32;
            monsterModel->charas[0].motionFlags = 0;
            monsterModel->charas[0].motionOverride = -1.0f;
            w.nowMonstorUnit->units[stackInt3].charas[0].motionOverride = stackFloat3;
            w.nowMonstorUnit->slots[stackInt3].nextMotion = stackInt32;
            w.nowMonstorUnit->slots[stackInt3].nextMotionFlags = 0;
            w.nowMonstorUnit->slots[stackInt3].nextMotionOverride = stackFloat3;
            int i = 0;
            for (;;)
            {
                int nowMonstorUnit = w.nowMonstorUnit.address;
                if (i >= Member(MonsterSlot, partCount, uint32_t(stackInt3 * 400 + nowMonstorUnit + 0x1e484)))
                    break;
                loopTurned();
                Member(MonsterModel, charas[0].motionNo, uint32_t(nowMonstorUnit + stackInt3 * 13584 + (i + 1) * 4528 + 0x20938)) = stackInt32;
                Member(MonsterModel, charas[0].motionFlags, uint32_t(nowMonstorUnit + stackInt3 * 13584 + (i + 1) * 4528 + 0x20934)) = 0;
                Member(MonsterModel, charas[0].motionOverride, uint32_t(nowMonstorUnit + stackInt3 * 13584 + (i + 1) * 4528 + 0x20930)) = -1.0f;
                w.nowMonstorUnit->units[stackInt3].charas[i + 1].motionOverride = stackFloat3;
                i++;
            }
        }
        if (a1 != 4)
            return 1;
        int n3 = n2;
        Float stackFloat3 = GetStackFloat3(n3);
        int stackInt33 = GetStackInt3(n3 + 8);
        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[stackInt3]);
        monsterModel->charas[0].motionNo = stackInt32;
        monsterModel->charas[0].motionFlags = stackInt33;
        monsterModel->charas[0].motionOverride = -1.0f;
        w.nowMonstorUnit->units[stackInt3].charas[0].motionOverride = stackFloat3;
        w.nowMonstorUnit->slots[stackInt3].nextMotion = stackInt32;
        w.nowMonstorUnit->slots[stackInt3].nextMotionFlags = stackInt33;
        w.nowMonstorUnit->slots[stackInt3].nextMotionOverride = stackFloat3;
        int i = 0;
        for (;;)
        {
            int nowMonstorUnit = w.nowMonstorUnit.address;
            if (i >= Member(MonsterSlot, partCount, uint32_t(stackInt3 * 400 + nowMonstorUnit + 0x1e484)))
                return 1;
            loopTurned();
            Member(MonsterModel, charas[0].motionNo, uint32_t(nowMonstorUnit + stackInt3 * 13584 + (i + 1) * 4528 + 0x20938)) = stackInt32;
            Member(MonsterModel, charas[0].motionFlags, uint32_t(nowMonstorUnit + stackInt3 * 13584 + (i + 1) * 4528 + 0x20934)) = stackInt33;
            Member(MonsterModel, charas[0].motionOverride, uint32_t(nowMonstorUnit + stackInt3 * 13584 + (i + 1) * 4528 + 0x20930)) = -1.0f;
            w.nowMonstorUnit->units[stackInt3].charas[i + 1].motionOverride = stackFloat3;
            i++;
        }
    }

    // int _SET_MONSTOR_MOVE(RS_STACKDATA *, int): the monster script's SET_MONSTOR_MOVE.
    DC_FUNCTION(0x1e4ac0, "_SET_MONSTOR_MOVE__FP12RS_STACKDATAi", int, _SET_MONSTOR_MOVE, (int a0, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> vector2(frame + 0x40);
        World &w = world();
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[stackInt3]);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector2);
        int n2 = n + 8;
        vector->x = GetStackFloat3(n);
        int n3 = n2 + 8;
        vector->y = GetStackFloat3(n2);
        vector->z = GetStackFloat3(n3);
        vector->x -= vector2->x;
        vector->y -= vector2->y;
        vector->z -= vector2->z;
        vector->w = 1.0f;
        sceVu0Normalize(AddressOf(w.nowMonstorUnit, slots[stackInt3].dirX), vector);
        Float stackFloat3 = GetStackFloat3(n3 + 8);
        w.nowMonstorUnit->slots[stackInt3].move = stackFloat3;
        return 1;
    }

    // int _SET_MONSTOR_MOVE_CANSEL(RS_STACKDATA *, int): the monster script's SET_MONSTOR_MOVE_CANSEL.
    DC_FUNCTION(0x1e4cc0, "_SET_MONSTOR_MOVE_CANSEL__FP12RS_STACKDATAi", int, _SET_MONSTOR_MOVE_CANSEL, (int a0, int a1))
    {
        int stackInt3 = GetStackInt3(a0);
        world().nowMonstorUnit->slots[stackInt3].move = 0.0f;
        return 1;
    }

    // int _SET_MONSTOR_POS(RS_STACKDATA *, int): the monster script's SET_MONSTOR_POS.
    DC_FUNCTION(0x1e4a20, "_SET_MONSTOR_POS__FP12RS_STACKDATAi", int, _SET_MONSTOR_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        World &w = world();
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        int n2 = n + 8;
        vector->x = GetStackFloat3(n);
        vector->y = GetStackFloat3(n2);
        vector->z = GetStackFloat3(n2 + 8);
        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[stackInt3]);
        callAt<void>(monsterModel->charas[0].vtable->setPositionPtr, monsterModel, vector);
        return 1;
    }

    // int _SET_MOTION(RS_STACKDATA *, int): the monster script's SET_MOTION.
    DC_FUNCTION(0x1e1710, "_SET_MOTION__FP12RS_STACKDATAi", int, _SET_MOTION, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        w.nowMonstorUnit->slots[currentUnit].hitDmgVol = -1;
        w.nowMonstorUnit->slots[currentUnit].nextMotionOverride = -1.0f;
        int n2 = 0;
        int nowMonstorUnit = w.nowMonstorUnit.address;
        if (Member(MonsterSlot, timer14, uint32_t(currentUnit * 400 + nowMonstorUnit + 0x1e3e4)) > 0)
            n2 = 1;
        if (a1 == 1)
        {
            Float step2 = Member(MonsterModel, charas[0].keyData, uint32_t(currentUnit * 13584 + nowMonstorUnit + 0x20014))->motions[stackInt3].step;
            if (n2)
                step2 *= 0.5f;
            Member(MonsterModel, charas[0].motionNo, uint32_t(nowMonstorUnit + currentUnit * 13584 + 0x20938)) = stackInt3;
            Member(MonsterModel, charas[0].motionFlags, uint32_t(nowMonstorUnit + currentUnit * 13584 + 0x20934)) = 0;
            Member(MonsterModel, charas[0].motionOverride, uint32_t(nowMonstorUnit + currentUnit * 13584 + 0x20930)) = -1.0f;
            w.nowMonstorUnit->units[currentUnit].charas[0].motionOverride = step2;
            w.nowMonstorUnit->slots[currentUnit].nextMotion = stackInt3;
            w.nowMonstorUnit->slots[currentUnit].nextMotionFlags = 0;
            w.nowMonstorUnit->slots[currentUnit].nextMotionOverride = step2;
            int i = 0;
            for (;;)
            {
                int nowMonstorUnit2 = w.nowMonstorUnit.address;
                if (i >= Member(MonsterSlot, partCount, uint32_t(currentUnit * 400 + nowMonstorUnit2 + 0x1e484)))
                    break;
                loopTurned();
                Member(MonsterModel, charas[0].motionNo, uint32_t(nowMonstorUnit2 + currentUnit * 13584 + (i + 1) * 4528 + 0x20938)) = stackInt3;
                Member(MonsterModel, charas[0].motionFlags, uint32_t(nowMonstorUnit2 + currentUnit * 13584 + (i + 1) * 4528 + 0x20934)) = 0;
                Member(MonsterModel, charas[0].motionOverride, uint32_t(nowMonstorUnit2 + currentUnit * 13584 + (i + 1) * 4528 + 0x20930)) = -1.0f;
                w.nowMonstorUnit->units[currentUnit].charas[i + 1].motionOverride = step2;
                i++;
            }
        }
        if (a1 == 2)
        {
            int n3 = n;
            n = n3 + 8;
            Float stackFloat3 = GetStackFloat3(n3);
            if (n2)
                stackFloat3 *= 0.5f;
            Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[currentUnit]);
            monsterModel->charas[0].motionNo = stackInt3;
            monsterModel->charas[0].motionFlags = 0;
            monsterModel->charas[0].motionOverride = -1.0f;
            w.nowMonstorUnit->units[currentUnit].charas[0].motionOverride = stackFloat3;
            w.nowMonstorUnit->slots[currentUnit].nextMotion = stackInt3;
            w.nowMonstorUnit->slots[currentUnit].nextMotionFlags = 0;
            w.nowMonstorUnit->slots[currentUnit].nextMotionOverride = stackFloat3;
            int i = 0;
            for (;;)
            {
                int nowMonstorUnit2 = w.nowMonstorUnit.address;
                if (i >= Member(MonsterSlot, partCount, uint32_t(currentUnit * 400 + nowMonstorUnit2 + 0x1e484)))
                    break;
                loopTurned();
                Member(MonsterModel, charas[0].motionNo, uint32_t(nowMonstorUnit2 + currentUnit * 13584 + (i + 1) * 4528 + 0x20938)) = stackInt3;
                Member(MonsterModel, charas[0].motionFlags, uint32_t(nowMonstorUnit2 + currentUnit * 13584 + (i + 1) * 4528 + 0x20934)) = 0;
                Member(MonsterModel, charas[0].motionOverride, uint32_t(nowMonstorUnit2 + currentUnit * 13584 + (i + 1) * 4528 + 0x20930)) = -1.0f;
                w.nowMonstorUnit->units[currentUnit].charas[i + 1].motionOverride = stackFloat3;
                i++;
            }
        }
        if (a1 != 3)
            return 1;
        int n3 = n;
        int n4 = n3 + 8;
        Float stackFloat3 = GetStackFloat3(n3);
        if (n2)
            stackFloat3 *= 0.5f;
        int stackInt32 = GetStackInt3(n4);
        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[currentUnit]);
        monsterModel->charas[0].motionNo = stackInt3;
        monsterModel->charas[0].motionFlags = stackInt32;
        monsterModel->charas[0].motionOverride = -1.0f;
        w.nowMonstorUnit->units[currentUnit].charas[0].motionOverride = stackFloat3;
        w.nowMonstorUnit->slots[currentUnit].nextMotion = stackInt3;
        w.nowMonstorUnit->slots[currentUnit].nextMotionFlags = stackInt32;
        w.nowMonstorUnit->slots[currentUnit].nextMotionOverride = stackFloat3;
        int i = 0;
        for (;;)
        {
            int nowMonstorUnit2 = w.nowMonstorUnit.address;
            if (i >= Member(MonsterSlot, partCount, uint32_t(currentUnit * 400 + nowMonstorUnit2 + 0x1e484)))
                return 1;
            loopTurned();
            Member(MonsterModel, charas[0].motionNo, uint32_t(nowMonstorUnit2 + currentUnit * 13584 + (i + 1) * 4528 + 0x20938)) = stackInt3;
            Member(MonsterModel, charas[0].motionFlags, uint32_t(nowMonstorUnit2 + currentUnit * 13584 + (i + 1) * 4528 + 0x20934)) = stackInt32;
            Member(MonsterModel, charas[0].motionOverride, uint32_t(nowMonstorUnit2 + currentUnit * 13584 + (i + 1) * 4528 + 0x20930)) = -1.0f;
            w.nowMonstorUnit->units[currentUnit].charas[i + 1].motionOverride = stackFloat3;
            i++;
        }
    }

    // int _SET_MOTION_CHANGE_STEP(RS_STACKDATA *, int): the monster script's SET_MOTION_CHANGE_STEP.
    DC_FUNCTION(0x1e57c0, "_SET_MOTION_CHANGE_STEP__FP12RS_STACKDATAi", int, _SET_MOTION_CHANGE_STEP, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->units[currentUnit].charas[0].motionSpeed = stackFloat3;
        int i = 0;
        for (;;)
        {
            int nowMonstorUnit = w.nowMonstorUnit.address;
            if (i >= Member(MonsterSlot, partCount, uint32_t(currentUnit * 400 + nowMonstorUnit + 0x1e484)))
                return 1;
            loopTurned();
            *Pointer<uint32_t>(i * 4528 + (currentUnit * 13584 + nowMonstorUnit) + 0x21178) = stackFloat3.bits;
            i++;
        }
    }

    // int _SET_MOTION_FRM(RS_STACKDATA *, int): the monster script's SET_MOTION_FRM.
    DC_FUNCTION(0x1e1cb0, "_SET_MOTION_FRM__FP12RS_STACKDATAi", int, _SET_MOTION_FRM, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->units[currentUnit].charas[0].motionFrame = stackFloat3;
        return 1;
    }

    // int _SET_MOVE(RS_STACKDATA *, int): the monster script's SET_MOVE.
    DC_FUNCTION(0x1e27c0, "_SET_MOVE__FP12RS_STACKDATAi", int, _SET_MOVE, (int a0, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> vector2(frame + 0x40);
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        callAt<void>(nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr, AddressOf(nowMonstorUnit, units[currentUnit]), vector2);
        int n = a0 + 8;
        vector->x = GetStackFloat3(a0);
        int n2 = n + 8;
        vector->y = GetStackFloat3(n);
        vector->z = GetStackFloat3(n2);
        vector->x -= vector2->x;
        vector->y -= vector2->y;
        vector->z -= vector2->z;
        vector->w = 1.0f;
        sceVu0Normalize(AddressOf(w.nowMonstorUnit, slots[currentUnit].dirX), vector);
        Float stackFloat3 = GetStackFloat3(n2 + 8);
        int nowMonstorUnit2 = w.nowMonstorUnit.address;
        if (Member(MonsterSlot, timer14, uint32_t(currentUnit * 400 + nowMonstorUnit2 + 0x1e3e4)) > 0)
            stackFloat3 *= 0.5f;
        Member(MonsterSlot, move, uint32_t(currentUnit * 400 + nowMonstorUnit2 + 0x1e450)) = stackFloat3;
        return 1;
    }

    // int _SET_MOVE_CANSEL(RS_STACKDATA *, int): the monster script's SET_MOVE_CANSEL.
    DC_FUNCTION(0x1e2a60, "_SET_MOVE_CANSEL__FP12RS_STACKDATAi", int, _SET_MOVE_CANSEL, (int a0, int a1))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        nowMonstorUnit->slots[nowMonstorUnit->currentUnit].move = 0.0f;
        return 1;
    }

    // int _SET_MOV_COL(RS_STACKDATA *, int): the monster script's SET_MOV_COL.
    DC_FUNCTION(0x1e3840, "_SET_MOV_COL__FP12RS_STACKDATAi", int, _SET_MOV_COL, (int a0, int a1))
    {
        World &w = world();
        int stackString3 = GetStackString3(a0);
        Float stackFloat3 = GetStackFloat3(a0 + 8);
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int i = 0;
        int frame2;
        for (;;)
        {
            if (i >= 12)
                return 1;
            loopTurned();
            int nowMonstorUnit = w.nowMonstorUnit.address;
            if (!Element(MoveCols, used, uint32_t(i * 4 + (currentUnit * 352 + nowMonstorUnit) + 0x5d970)))
            {
                frame2 = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(currentUnit * 13584 + nowMonstorUnit + 0x1fd8c)), stackString3);
                if (frame2)
                    break;
                printf(0x29d070 /* "[%d]mov col -> %s\n" */, w.nowMonstorUnit->slots[currentUnit].baseModel, stackString3);
            }
            i++;
        }
        w.nowMonstorUnit->movCols[currentUnit].used[i] = 1;
        w.nowMonstorUnit->movCols[currentUnit].frame[i] = Pointer<CFrame>(frame2);
        w.nowMonstorUnit->movCols[currentUnit].radius[i] = stackFloat3;
        int n = currentUnit * 352 + w.nowMonstorUnit.address;
        Member(MoveCols, count, uint32_t(n + 0x5d9a0))++;
        return 1;
    }

    // int _SET_POSITION(RS_STACKDATA *, int): the monster script's SET_POSITION.
    DC_FUNCTION(0x1e2ae0, "_SET_POSITION__FP12RS_STACKDATAi", int, _SET_POSITION, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        int n2 = n + 8;
        Float stackFloat32 = GetStackFloat3(n);
        Float stackFloat33 = GetStackFloat3(n2);
        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[currentUnit]);
        callAt<void>(monsterModel->charas[0].vtable->setPositionXyz, monsterModel, n2, Float(stackFloat3), Float(stackFloat32), Float(stackFloat33));
        return 1;
    }

    // int _SET_REFERENCE(RS_STACKDATA *, int): the monster script's SET_REFERENCE.
    DC_FUNCTION(0x1e6570, "_SET_REFERENCE__FP12RS_STACKDATAi", int, _SET_REFERENCE, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        int stackString3 = GetStackString3(a0 + 8);
        if (!stackString3)
            return 1;
        int n = int(AddressOf(w.nowMonstorUnit, units[0].charas[0].rootFrame).address);
        int rootFrame = Member(MonsterModel, charas[0].rootFrame, uint32_t(n + currentUnit * 13584)).address;
        int frame2 = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(n + stackInt3 * 13584)), stackString3);
        if (!frame2)
            return 1;
        CFrame_SetReference(rootFrame, frame2);
        return 1;
    }

    // int _SET_ROTATION(RS_STACKDATA *, int): the monster script's SET_ROTATION.
    DC_FUNCTION(0x1e1ee0, "_SET_ROTATION__FP12RS_STACKDATAi", int, _SET_ROTATION, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<uint32_t> values(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->slots[currentUnit].lookAtX = stackFloat3;
        int n2 = n + 8;
        Float stackFloat32 = GetStackFloat3(n);
        w.nowMonstorUnit->slots[currentUnit].lookAtY = stackFloat32;
        int n3 = n2 + 8;
        Float stackFloat33 = GetStackFloat3(n2);
        w.nowMonstorUnit->slots[currentUnit].lookAtZ = stackFloat33;
        Float stackFloat34 = GetStackFloat3(n3);
        w.nowMonstorUnit->slots[currentUnit].rotation = stackFloat34;
        int nowMonstorUnit = w.nowMonstorUnit.address;
        if (Member(MonsterSlot, rotation, uint32_t(currentUnit * 400 + nowMonstorUnit + 0x1e454)) >= 0.0f)
            return 1;
        callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(nowMonstorUnit + currentUnit * 13584 + 0x1fd70))->getPositionPtr, nowMonstorUnit + currentUnit * 13584 + 0x1fcd0, vector, n3);
        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[currentUnit]);
        callAt<void>(monsterModel->charas[0].vtable->getRotationPtr, monsterModel, values);
        sceVu0SubVector(vector2, AddressOf(w.nowMonstorUnit, slots[currentUnit].lookAtX), vector);
        values[1] = atan2f(vector2->x, vector2->z).bits;
        Pointer<MonsterModel> monsterModel2 = AddressOf(w.nowMonstorUnit, units[currentUnit]);
        callAt<void>(monsterModel2->charas[0].vtable->setRotationPtr, monsterModel2, values);
        w.nowMonstorUnit->slots[currentUnit].rotation = 0.0f;
        return 1;
    }

    // int _SET_ROTATION_X(RS_STACKDATA *, int): the monster script's SET_ROTATION_X.
    DC_FUNCTION(0x1e5310, "_SET_ROTATION_X__FP12RS_STACKDATAi", int, _SET_ROTATION_X, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<uint32_t> value(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->slots[currentUnit].lookAtX = stackFloat3;
        int n2 = n + 8;
        Float stackFloat32 = GetStackFloat3(n);
        w.nowMonstorUnit->slots[currentUnit].lookAtY = stackFloat32;
        Float stackFloat33 = GetStackFloat3(n2);
        w.nowMonstorUnit->slots[currentUnit].lookAtZ = stackFloat33;
        int n3 = currentUnit * 13584;
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit.address + n3 + 0x1fcd0);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector, n2);
        Pointer<MonsterModel> monsterModel2(w.nowMonstorUnit.address + n3 + 0x1fcd0);
        callAt<void>(monsterModel2->charas[0].vtable->getRotationPtr, monsterModel2, value);
        sceVu0SubVector(vector2, AddressOf(w.nowMonstorUnit, slots[currentUnit].lookAtX), vector);
        *value = (-atan2f(vector2->y, vector2->z)).bits;
        Pointer<MonsterModel> monsterModel3(w.nowMonstorUnit.address + n3 + 0x1fcd0);
        callAt<void>(monsterModel3->charas[0].vtable->setRotationPtr, monsterModel3, value);
        return 1;
    }

    // int _SET_ROT_CANSEL(RS_STACKDATA *, int): the monster script's SET_ROT_CANSEL.
    DC_FUNCTION(0x1e2aa0, "_SET_ROT_CANSEL__FP12RS_STACKDATAi", int, _SET_ROT_CANSEL, (int a0, int a1))
    {
        Pointer<CMonstorUnit> nowMonstorUnit = world().nowMonstorUnit;
        nowMonstorUnit->slots[nowMonstorUnit->currentUnit].rotation = 0.0f;
        return 1;
    }

    // int _SET_SHADOW_FLAG(RS_STACKDATA *, int): the monster script's SET_SHADOW_FLAG.
    DC_FUNCTION(0x1e6690, "_SET_SHADOW_FLAG__FP12RS_STACKDATAi", int, _SET_SHADOW_FLAG, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        w.nowMonstorUnit->slots[currentUnit].shadowFlag = stackInt3;
        return 1;
    }

    // int _SET_SHOT(RS_STACKDATA *, int): the monster script's SET_SHOT.
    DC_FUNCTION(0x1e4120, "_SET_SHOT__FP12RS_STACKDATAi", int, _SET_SHOT, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        if (nowMonstorUnit->slots[currentUnit].shot == -1)
            return 1;
        int n = a0 + 8;
        int stackString3 = GetStackString3(a0);
        int n2 = n + 8;
        Float stackFloat3 = GetStackFloat3(n);
        w.nowMonstorUnit->shots[currentUnit].offsetX = stackFloat3;
        int n3 = n2 + 8;
        Float stackFloat32 = GetStackFloat3(n2);
        w.nowMonstorUnit->shots[currentUnit].offsetY = stackFloat32;
        int n4 = n3 + 8;
        Float stackFloat33 = GetStackFloat3(n3);
        w.nowMonstorUnit->shots[currentUnit].offsetZ = stackFloat33;
        w.nowMonstorUnit->shots[currentUnit].offsetW = 0x3f800000;
        int nowMonstorUnit2 = w.nowMonstorUnit.address;
        if (!Member(MonsterShot, state, uint32_t(currentUnit * 48 + nowMonstorUnit2 + 0x5ff74)))
        {
            int frame2 = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(currentUnit * 13584 + nowMonstorUnit2 + 0x1fd8c)), stackString3);
            if (!frame2)
            {
                printf(0x29d0d0 /* "not shot null !!\n" */);
                return 1;
            }
            w.nowMonstorUnit->shots[currentUnit].frame = frame2;
            w.nowMonstorUnit->shots[currentUnit].state = 1;
        }
        w.nowMonstorUnit->shots[currentUnit].dmg = -1;
        if (a1 == 5)
        {
            int stackInt3 = GetStackInt3(n4);
            w.nowMonstorUnit->shots[currentUnit].dmg = stackInt3;
        }
        return 1;
    }

    // int _SET_SHOT2(RS_STACKDATA *, int): the monster script's SET_SHOT2.
    DC_FUNCTION(0x1e4310, "_SET_SHOT2__FP12RS_STACKDATAi", int, _SET_SHOT2, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int currentUnit = nowMonstorUnit->currentUnit;
        if (nowMonstorUnit->slots[currentUnit].shot2 == -1)
            return 1;
        printf(0x29d0e8 /* "shot !!\n" */, a1);
        int n = a0 + 8;
        int stackString3 = GetStackString3(a0);
        int n2 = n + 8;
        Float stackFloat3 = GetStackFloat3(n);
        w.nowMonstorUnit->shots2[currentUnit].offsetX = stackFloat3;
        int n3 = n2 + 8;
        Float stackFloat32 = GetStackFloat3(n2);
        w.nowMonstorUnit->shots2[currentUnit].offsetY = stackFloat32;
        int n4 = n3 + 8;
        Float stackFloat33 = GetStackFloat3(n3);
        w.nowMonstorUnit->shots2[currentUnit].offsetZ = stackFloat33;
        w.nowMonstorUnit->shots2[currentUnit].offsetW = 0x3f800000;
        int nowMonstorUnit2 = w.nowMonstorUnit.address;
        if (!Member(MonsterShot, state, uint32_t(currentUnit * 48 + nowMonstorUnit2 + 0x60274)))
        {
            int frame2 = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(currentUnit * 13584 + nowMonstorUnit2 + 0x1fd8c)), stackString3);
            if (!frame2)
            {
                printf(0x29d0d0 /* "not shot null !!\n" */);
                return 1;
            }
            w.nowMonstorUnit->shots2[currentUnit].frame = frame2;
            w.nowMonstorUnit->shots2[currentUnit].state = 1;
        }
        w.nowMonstorUnit->shots2[currentUnit].dmg = -1;
        if (a1 == 5)
        {
            int stackInt3 = GetStackInt3(n4);
            w.nowMonstorUnit->shots2[currentUnit].dmg = stackInt3;
        }
        return 1;
    }

    // int _SET_SND_FRM(RS_STACKDATA *, int): the monster script's SET_SND_FRM.
    DC_FUNCTION(0x1e4520, "_SET_SND_FRM__FP12RS_STACKDATAi", int, _SET_SND_FRM, (int a0, int a1))
    {
        World &w = world();
        Pointer<MonsterSounds> nowMonstorUnit = w.nowMonstorUnit.as<MonsterSounds>();
        int currentUnit = Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit;
        int n = -1;
        for (int i = 0; turn(i < 16); i++)
        {
            if (Element(MonsterSounds, frameSe, i * 4 + (currentUnit * 272 + nowMonstorUnit.address) + 0x5eed0) == -1)
            {
                if (!Element(MonsterSounds, frameWait, i * 4 + (currentUnit * 272 + nowMonstorUnit.address) + 0x5ef10))
                    n = i;
                break;
            }
        }
        if (n == -1)
            return 1;
        int n2 = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->sounds[currentUnit].frameFrom[n] = stackFloat3;
        Float stackFloat32 = GetStackFloat3(n2);
        w.nowMonstorUnit->sounds[currentUnit].frameTo[n] = stackFloat32;
        int stackInt3 = GetStackInt3(n2 + 8);
        w.nowMonstorUnit->sounds[currentUnit].frameSe[n] = stackInt3;
        return 1;
    }

    // int _SET_STATUS_CHANGE(RS_STACKDATA *, int): the monster script's SET_STATUS_CHANGE.
    DC_FUNCTION(0x1e5b80, "_SET_STATUS_CHANGE__FP12RS_STACKDATAi", int, _SET_STATUS_CHANGE, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        int stackInt32 = GetStackInt3(n);
        int stackInt33 = GetStackInt3(n + 8);
        if (stackInt33 < 0 || stackInt33 >= 16)
            return 1;
        if (stackInt3 < 0 || stackInt3 >= 5)
            stackInt3 = 0;
        world().nowMonstorUnit->slots[stackInt33].halves02A[stackInt3] = stackInt32;
        return 1;
    }

    // int _SET_TEX_ANIME_SW(RS_STACKDATA *, int): the monster script's SET_TEX_ANIME_SW.
    DC_FUNCTION(0x1e5c50, "_SET_TEX_ANIME_SW__FP12RS_STACKDATAi", int, _SET_TEX_ANIME_SW, (int a0, int a1))
    {
        World &w = world();
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        int stackInt32 = GetStackInt3(n);
        int stackInt33 = GetStackInt3(n + 8);
        if (stackInt33 < 0 || stackInt33 >= 16)
            return 2;
        if (stackInt32)
        {
            CCharacter_TexAnimeOn(AddressOf(w.nowMonstorUnit, units[stackInt33]), stackInt3);
            printf(0x29d0f8 /* "animOn %d\n" */, stackInt3);
        }
        else
        {
            CCharacter_TexAnimeOff(AddressOf(w.nowMonstorUnit, units[stackInt33]), stackInt3);
            printf(0x29d108 /* "animOff %d\n" */, stackInt3);
        }
        return 1;
    }

    // int _STATUS_CHK_ALPHA(RS_STACKDATA *, int): the monster script's STATUS_CHK_ALPHA.
    DC_FUNCTION(0x1e2d20, "_STATUS_CHK_ALPHA__FP12RS_STACKDATAi", int, _STATUS_CHK_ALPHA, (int a0, int a1))
    {
        World &w = world();
        int n = a0;
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int n2 = 0;
        int stackInt3 = 0;
        if (a1 == 2)
        {
            n = a0 + 8;
            stackInt3 = GetStackInt3(a0);
        }
        if (!stackInt3)
        {
            if (w.nowMonstorUnit->slots[currentUnit].alphaNow <= 0.0f)
                n2 = 1;
        }
        else if (w.nowMonstorUnit->slots[currentUnit].alphaNow >= 128.0f)
            n2 = 1;
        SetStack5(n, n2);
        return 1;
    }

    // int _STATUS_GET_DMG_ID(RS_STACKDATA *, int): the monster script's STATUS_GET_DMG_ID.
    DC_FUNCTION(0x1e3600, "_STATUS_GET_DMG_ID__FP12RS_STACKDATAi", int, _STATUS_GET_DMG_ID, (int a0, int a1))
    {
        Pointer<MonsterSlot> nowMonstorUnit = world().nowMonstorUnit.as<MonsterSlot>();
        SetStack5(a0, Member(MonsterSlot, dmgId, Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit * 400 + nowMonstorUnit.address + 0x1e494));
        return 1;
    }

    // int _STATUS_GET_HEIGHT(RS_STACKDATA *, int): the monster script's STATUS_GET_HEIGHT.
    DC_FUNCTION(0x1e30f0, "_STATUS_GET_HEIGHT__FP12RS_STACKDATAi", int, _STATUS_GET_HEIGHT, (int a0, int a1))
    {
        Pointer<MonsterSlot> nowMonstorUnit = world().nowMonstorUnit.as<MonsterSlot>();
        SetStack6(a0, Member(MonsterSlot, height, Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit * 400 + nowMonstorUnit.address + 0x1e488));
        return 1;
    }

    // int _STATUS_GET_HITDMG_VOL(RS_STACKDATA *, int): the monster script's STATUS_GET_HITDMG_VOL.
    DC_FUNCTION(0x1e3560, "_STATUS_GET_HITDMG_VOL__FP12RS_STACKDATAi", int, _STATUS_GET_HITDMG_VOL, (int a0, int a1))
    {
        Pointer<MonsterSlot> nowMonstorUnit = world().nowMonstorUnit.as<MonsterSlot>();
        SetStack5(a0, Member(MonsterSlot, hitDmgVol, Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit * 400 + nowMonstorUnit.address + 0x1e490));
        return 1;
    }

    // int _STATUS_GET_LIFE_RATE(RS_STACKDATA *, int): the monster script's STATUS_GET_LIFE_RATE.
    DC_FUNCTION(0x1e2f50, "_STATUS_GET_LIFE_RATE__FP12RS_STACKDATAi", int, _STATUS_GET_LIFE_RATE, (int a0, int a1))
    {
        Pointer<MonsterSlot> nowMonstorUnit = world().nowMonstorUnit.as<MonsterSlot>();
        int currentUnit = Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit;
        SetStack6(a0, 100.0f * (Float(Member(MonsterSlot, life, currentUnit * 400 + nowMonstorUnit.address + 0x1e3f4)) / Float(Member(MonsterSlot, maxLife, currentUnit * 400 + nowMonstorUnit.address + 0x1e3f0))));
        return 1;
    }

    // int _STATUS_GET_MOTION_ID(RS_STACKDATA *, int): the monster script's STATUS_GET_MOTION_ID.
    DC_FUNCTION(0x1e35b0, "_STATUS_GET_MOTION_ID__FP12RS_STACKDATAi", int, _STATUS_GET_MOTION_ID, (int a0, int a1))
    {
        Pointer<MonsterModel> nowMonstorUnit = world().nowMonstorUnit.as<MonsterModel>();
        SetStack5(a0, Member(MonsterModel, charas[0].motionNo, Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit * 13584 + nowMonstorUnit.address + 0x20938));
        return 1;
    }

    // int _STATUS_SET_ALPHA(RS_STACKDATA *, int): the monster script's STATUS_SET_ALPHA.
    DC_FUNCTION(0x1e2c60, "_STATUS_SET_ALPHA__FP12RS_STACKDATAi", int, _STATUS_SET_ALPHA, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->slots[currentUnit].alpha = stackFloat3;
        if (a1 != 2)
        {
            w.nowMonstorUnit->slots[currentUnit].alphaWait = 0;
            return 1;
        }
        Float f2 = Float(GetStackInt3(n));
        w.nowMonstorUnit->slots[currentUnit].alpha = f2;
        return 1;
    }

    // int _STATUS_SET_CLIPLEVEL(RS_STACKDATA *, int): the monster script's STATUS_SET_CLIPLEVEL.
    DC_FUNCTION(0x1e3500, "_STATUS_SET_CLIPLEVEL__FP12RS_STACKDATAi", int, _STATUS_SET_CLIPLEVEL, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->slots[currentUnit].clipLevel = stackFloat3;
        return 1;
    }

    // int _STATUS_SET_COL_OFF(RS_STACKDATA *, int): the monster script's STATUS_SET_COL_OFF.
    DC_FUNCTION(0x1e2ef0, "_STATUS_SET_COL_OFF__FP12RS_STACKDATAi", int, _STATUS_SET_COL_OFF, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        w.nowMonstorUnit->slots[currentUnit].colOff = stackInt3;
        return 1;
    }

    // int _STATUS_SET_DEAD(RS_STACKDATA *, int): the monster script's STATUS_SET_DEAD.
    DC_FUNCTION(0x1e2e30, "_STATUS_SET_DEAD__FP12RS_STACKDATAi", int, _STATUS_SET_DEAD, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->slots[nowMonstorUnit->currentUnit].state = -1;
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        nowMonstorUnit2->liveCount--;
        return 1;
    }

    // int _STATUS_SET_EVENT(RS_STACKDATA *, int): the monster script's STATUS_SET_EVENT.
    DC_FUNCTION(0x1e2e80, "_STATUS_SET_EVENT__FP12RS_STACKDATAi", int, _STATUS_SET_EVENT, (int a0, int a1))
    {
        int stackInt3 = GetStackInt3(a0);
        world().nowMonstorUnit->pendingEvent = stackInt3;
        return 1;
    }

    // int _STATUS_SET_FALL(RS_STACKDATA *, int): the monster script's STATUS_SET_FALL.
    DC_FUNCTION(0x1e2b70, "_STATUS_SET_FALL__FP12RS_STACKDATAi", int, _STATUS_SET_FALL, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        w.nowMonstorUnit->slots[currentUnit].fall = stackInt3;
        return 1;
    }

    // int _STATUS_SET_LIFE(RS_STACKDATA *, int): the monster script's STATUS_SET_LIFE.
    DC_FUNCTION(0x1e5a90, "_STATUS_SET_LIFE__FP12RS_STACKDATAi", int, _STATUS_SET_LIFE, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        int nowMonstorUnit = w.nowMonstorUnit.address;
        Member(MonsterSlot, life, uint32_t(currentUnit * 400 + nowMonstorUnit + 0x1e3f4)) = fptosi(Float(Member(MonsterSlot, maxLife, uint32_t(currentUnit * 400 + nowMonstorUnit + 0x1e3f0))) * stackFloat3);
        return 1;
    }

    // int _STATUS_SET_LOCKON_DIST(RS_STACKDATA *, int): the monster script's STATUS_SET_LOCKON_DIST.
    DC_FUNCTION(0x1e3650, "_STATUS_SET_LOCKON_DIST__FP12RS_STACKDATAi", int, _STATUS_SET_LOCKON_DIST, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->slots[currentUnit].lockOnDist = stackFloat3;
        return 1;
    }

    // int _STATUS_SET_LOCKON_TRG(RS_STACKDATA *, int): the monster script's STATUS_SET_LOCKON_TRG.
    DC_FUNCTION(0x1e3710, "_STATUS_SET_LOCKON_TRG__FP12RS_STACKDATAi", int, _STATUS_SET_LOCKON_TRG, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat3 = 1.0f;
        Float stackFloat32 = 1.0f;
        int n = a0 + 8;
        int stackString3 = GetStackString3(a0);
        if (a1 == 3)
        {
            stackFloat3 = GetStackFloat3(n);
            stackFloat32 = GetStackFloat3(n + 8);
        }
        int frame2 = CFrame_SearchFrame(w.nowMonstorUnit->units[currentUnit].charas[0].rootFrame, stackString3);
        if (!frame2)
            printf(0x29d050 /* "lock:NofFountNull %s\n" */, stackString3);
        else
        {
            w.nowMonstorUnit->slots[currentUnit].lockOnTrg = frame2;
            w.nowMonstorUnit->slots[currentUnit].lockOnWidth = stackFloat3;
            w.nowMonstorUnit->slots[currentUnit].lockOnHeight = stackFloat32;
        }
        return 1;
    }

    // int _STATUS_SET_MUTEKI(RS_STACKDATA *, int): the monster script's STATUS_SET_MUTEKI.
    DC_FUNCTION(0x1e2bd0, "_STATUS_SET_MUTEKI__FP12RS_STACKDATAi", int, _STATUS_SET_MUTEKI, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        int nowMonstorUnit = w.nowMonstorUnit.address;
        if (Member(MonsterSlot, life, uint32_t(currentUnit * 400 + nowMonstorUnit + 0x1e3f4)) > 0 && Member(MonsterSlot, wordE4, uint32_t(currentUnit * 400 + nowMonstorUnit + 0x1e4b4)))
            stackInt3 = 0;
        Member(MonsterSlot, muteki, uint32_t(currentUnit * 400 + nowMonstorUnit + 0x1e468)) = stackInt3;
        return 1;
    }

    // int _STATUS_SET_PALLET(RS_STACKDATA *, int): the monster script's STATUS_SET_PALLET.
    DC_FUNCTION(0x1e3320, "_STATUS_SET_PALLET__FP12RS_STACKDATAi", int, _STATUS_SET_PALLET, (int a0, int a1))
    {
        World &w = world();
        int n = a0;
        Pointer<MonsterSlot> nowMonstorUnit = w.nowMonstorUnit.as<MonsterSlot>();
        int currentUnit = Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit;
        if (a1 == 5)
        {
            int n2 = a0 + 8;
            Float stackFloat3 = GetStackFloat3(a0);
            w.nowMonstorUnit->slots[currentUnit].flashR = stackFloat3;
            int n3 = n2 + 8;
            Float stackFloat32 = GetStackFloat3(n2);
            w.nowMonstorUnit->slots[currentUnit].flashG = stackFloat32;
            n = n3 + 8;
            Float stackFloat33 = GetStackFloat3(n3);
            w.nowMonstorUnit->slots[currentUnit].flashB = stackFloat33;
        }
        else
        {
            int wordC8 = Member(MonsterSlot, wordC8, currentUnit * 400 + nowMonstorUnit.address + 0x1e498).address;
            Member(MonsterSlot, flashR, currentUnit * 400 + nowMonstorUnit.address + 0x1e500) = Float(elmColor[wordC8].red);
            w.nowMonstorUnit->slots[currentUnit].flashG = Float(elmColor[wordC8].green);
            w.nowMonstorUnit->slots[currentUnit].flashB = Float(elmColor[wordC8].blue);
        }
        int n2 = n;
        int stackInt3 = GetStackInt3(n2);
        w.nowMonstorUnit->slots[currentUnit].pallet = stackInt3;
        Float stackFloat3 = GetStackFloat3(n2 + 8);
        w.nowMonstorUnit->slots[currentUnit].pulseStep = stackFloat3;
        w.nowMonstorUnit->slots[currentUnit].pulse = 0.0f;
        return 1;
    }

    // int _STATUS_SET_SHADOW_LEN(RS_STACKDATA *, int): the monster script's STATUS_SET_SHADOW_LEN.
    DC_FUNCTION(0x1e36b0, "_STATUS_SET_SHADOW_LEN__FP12RS_STACKDATAi", int, _STATUS_SET_SHADOW_LEN, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        w.nowMonstorUnit->slots[currentUnit].shadowLen = stackFloat3;
        return 1;
    }

    // int _STOP_LOOP_SND(RS_STACKDATA *, int): the monster script's STOP_LOOP_SND.
    DC_FUNCTION(0x1e4740, "_STOP_LOOP_SND__FP12RS_STACKDATAi", int, _STOP_LOOP_SND, (int a0, int a1))
    {
        Pointer<MonsterSounds> nowMonstorUnit = world().nowMonstorUnit.as<MonsterSounds>();
        int currentUnit = Pointer<CMonstorUnit>(nowMonstorUnit.address)->currentUnit;
        int loopSe = Member(MonsterSounds, loopSe, currentUnit * 272 + nowMonstorUnit.address + 0x5ef5c);
        if (loopSe == -1)
            return 1;
        Member(MonsterSounds, loopSe, currentUnit * 272 + nowMonstorUnit.address + 0x5ef5c) = -1;
        SndSeStop(loopSe, currentUnit << 1);
        return 1;
    }

    // _STATUS_GET_USER_VECTOR(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, getCharacterVector,
    // sceVu0Normalize, SetStack.
    DC_FUNCTION(0x1e2fe0, "_STATUS_GET_USER_VECTOR__FP12RS_STACKDATAi", int, _STATUS_GET_USER_VECTOR, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int n = a0;
        int stackInt3 = 0;
        if (a1 == 4)
        {
            n = a0 + 8;
            stackInt3 = GetStackInt3(a0);
        }
        int n2 = n;
        int n3 = n2 + 8;
        Float f2 = 0.0f + 0.017453292f * GetStackFloat3(n2);
        if (f2 > 3.1415927f)
            f2 -= 6.2831855f;
        if (f2 < -3.1415927f)
            f2 += 6.2831855f;
        getCharacterVector(vector, f2);
        if (stackInt3)
            sceVu0Normalize(vector, vector);
        int n4 = n3 + 8;
        SetStack6(n3, vector->x);
        SetStack6(n4, vector->y);
        SetStack6(n4 + 8, vector->z);
        return 1;
    }

    // _GET_RAND(RS_STACKDATA *, int): it calls GetStackInt, rand, fptosi, SetStack.
    DC_FUNCTION(0x1e3140, "_GET_RAND__FP12RS_STACKDATAi", int, _GET_RAND, (int a0, int a1))
    {
        int stackInt3 = GetStackInt3(a0);
        SetStack5(a0 + 8, fptosi(Float(stackInt3) * Float(rand()) / 2.1474836e+09f));
        return 1;
    }

    // _GET_RANDF(RS_STACKDATA *, int): it calls GetStackFloat, rand, fptosi, SetStack.
    DC_FUNCTION(0x1e31d0, "_GET_RANDF__FP12RS_STACKDATAi", int, _GET_RANDF, (int a0, int a1))
    {
        Float stackFloat3 = GetStackFloat3(a0);
        SetStack6(a0 + 8, Float(fptosi(stackFloat3 * Float(rand()) / 2.1474836e+09f)));
        return 1;
    }

    // _SIN_DEG(RS_STACKDATA *, int): it calls GetStackFloat, sinf, SetStack.
    DC_FUNCTION(0x1e3260, "_SIN_DEG__FP12RS_STACKDATAi", int, _SIN_DEG, (int a0, int a1))
    {
        Float stackFloat3 = GetStackFloat3(a0);
        SetStack6(a0 + 8, sinf(0.017453292f * stackFloat3));
        return 1;
    }

    // _COS_DEG(RS_STACKDATA *, int): it calls GetStackFloat, cosf, SetStack.
    DC_FUNCTION(0x1e32c0, "_COS_DEG__FP12RS_STACKDATAi", int, _COS_DEG, (int a0, int a1))
    {
        Float stackFloat3 = GetStackFloat3(a0);
        SetStack6(a0 + 8, cosf(0.017453292f * stackFloat3));
        return 1;
    }

    // _SET_SND_NOW(RS_STACKDATA *, int): it calls GetStackInt, SndSePlay.
    DC_FUNCTION(0x1e47f0, "_SET_SND_NOW__FP12RS_STACKDATAi", int, _SET_SND_NOW, (int a0, int a1))
    {
        SndSePlay(GetStackInt3(a0), -1, 0);
        return 1;
    }

    // _SET_GLOBAL_INT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1e5190, "_SET_GLOBAL_INT__FP12RS_STACKDATAi", int, _SET_GLOBAL_INT, (int a0, int a1))
    {
        int stackInt3 = GetStackInt3(a0);
        Element(BtScriptGlobals, globals, (GL_INT + stackInt3 * 4).address) = GetStackInt3(a0 + 8);
        return 1;
    }

    // _GET_GLOBAL_INT(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x1e51f0, "_GET_GLOBAL_INT__FP12RS_STACKDATAi", int, _GET_GLOBAL_INT, (int a0, int a1))
    {
        Pointer<BtScriptGlobals> btScriptGlobals = (GL_INT + GetStackInt3(a0) * 4).as<BtScriptGlobals>();
        SetStack5(a0 + 8, btScriptGlobals->globals[0]);
        return 1;
    }

    // _BOSS_FADE_OUT(RS_STACKDATA *, int): it calls EdFadeInit, EdFadeOut.
    DC_FUNCTION(0x1e5fc0, "_BOSS_FADE_OUT__FP12RS_STACKDATAi", int, _BOSS_FADE_OUT, (int a0, int a1))
    {
        EdFadeInit();
        EdFadeOut(120, 0.0f, 0.0f, 0.0f);
        btActStatus().padOn = 0;
        btActStatus().frozen = 1;
        return 1;
    }

    // _CHEKC_FADE_OUT(RS_STACKDATA *, int): it calls EdFadeOutCheck, SetStack.
    DC_FUNCTION(0x1e6010, "_CHEKC_FADE_OUT__FP12RS_STACKDATAi", int, _CHEKC_FADE_OUT, (int a0, int a1))
    {
        SetStack5(a0, EdFadeOutCheck());
        return 1;
    }

    // _GET_MOVE_VEC(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1e6360, "_GET_MOVE_VEC__FP12RS_STACKDATAi", int, _GET_MOVE_VEC, (int a0, int a1))
    {
        int n = a0 + 8;
        SetStack6(a0, btActStatus().scriptVecX);
        SetStack6(n, btActStatus().scriptVecY);
        SetStack6(n + 8, btActStatus().scriptVecZ);
        return 1;
    }

    // BtSetEventExtendTable(): it calls printf.
    DC_FUNCTION(0x1e67a0, "BtSetEventExtendTable__Fv", void, BtSetEventExtendTable, ())
    {
        for (int i = 0; turn(i < 256); i++)
            Element(BtScriptGlobals, extFuncs, (ext_func_2 + i * 4).address) = 0;
        int i = 0;
        do
        {
            int func2 = ext_func_info_3[i].func;
            if (!func2)
                return;
            for (int i2 = 0; turn(i2 < i); i2++)
            {
                int no2 = ext_func_info_3[i].no;
                if (no2 == ext_func_info_3[i2].no)
                {
                    printf(0x29d120 /* "same ext_func_no!!!\n" */, no2, i2, i * 8, func2);
                    do
                    {
                    } while (turn(true));
                }
            }
            int no2 = ext_func_info_3[i].no;
            if (no2 >= 0 && no2 < 256)
                Element(BtScriptGlobals, extFuncs, (ext_func_2 + no2 * 4).address) = func2;
            else
                printf(0x29d140 /* "ext func over!!" */);
            i++;
        } while (turn(true));
    }

    // BtSetEventScript(CRunScript *, char *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, CRunScript::load,
    // CRunScript::ext_func.
    DC_FUNCTION(0x1e66f0, "BtSetEventScript__FP10CRunScriptPcP14CDataAlloc2<1>", void, BtSetEventScript, (int a0, int a1, int a2))
    {
        int n1_Alloc = CDataAlloc2_1_Alloc(a2, 64);
        CRunScript_load(a0, a1, n1_Alloc, 128, CDataAlloc2_1_Alloc(a2, 384), 512);
        CRunScript_ext_func(a0, ext_func_2, 256);
    }
}
