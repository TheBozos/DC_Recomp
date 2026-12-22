// The dungeon's monster script commands (each _NAME(RS_STACKDATA *, int) returns 1): the current monster unit's
// motion, move, rotation, position, collisions, damage, shots, sounds, status and lock-on, the distances and
// directions to the player and the objects, the script's globals. Each reaches its unit through the units' table
// (world.h: nowMonstorUnit) and its current unit (+ 0x90, 0x510 bytes each). The body colour commands are in
// bodycol.cpp.
#include "dc/decomp/ps2float.h"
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int _CHK_MOTION_FRM(RS_STACKDATA *, int): the monster script's CHK_MOTION_FRM.
    DC_FUNCTION(0x1e1b90, "_CHK_MOTION_FRM__FP12RS_STACKDATAi", int, _CHK_MOTION_FRM, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int n = nowMonstorUnit->currentUnit * 13584 + nowMonstorUnit.address;
        Float motionFrame = asFloat(Member(MonsterModel, charas[0].motionFrame, uint32_t(n + 0x1ffc0)));
        Float f = Float(int(*Pointer<uint32_t>((Member(MonsterModel, charas[0].motionNo, uint32_t(n + 0x20938)) << 4) + Member(MonsterModel, charas[0].keyData, uint32_t(n + 0x20014)) + 4)));
        int n2 = 0;
        if (motionFrame >= f - 1.0f && motionFrame < f)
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
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = 0;
        int n2 = (currentUnit << 2) + currentUnit;
        int n3 = (n2 + (n2 << 2)) << 4;
        if (0.0f == asFloat(Member(MonsterSlot, move, uint32_t(n3 + nowMonstorUnit.address + 0x1e450))))
            n = 1;
        int n4 = a0 + 8;
        SetStack5(a0, n);
        if (a1 != 2)
            return 1;
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x30));
        SetStack6(n4, DistVector2(w.nowMonstorUnit + n3 + 0x1e430, frame + 0x30));
        return 1;
    }

    // int _CHK_MOVE_INFO(RS_STACKDATA *, int): the monster script's CHK_MOVE_INFO.
    DC_FUNCTION(0x1e2920, "_CHK_MOVE_INFO__FP12RS_STACKDATAi", int, _CHK_MOVE_INFO, (int a0, int a1))
    {
        Frame<0x70> frame;
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = 1;
        Pointer<MonsterModel> monsterModel(nowMonstorUnit.address + currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x40));
        int n2 = a0 + 8;
        Pointer<FVector>(frame + 0x50)->x = GetStackFloat3(a0).bits;
        int n3 = n2 + 8;
        Float stackFloat3 = GetStackFloat3(n2);
        int n4 = frame + 0x54;
        Member(FVector, y, uint32_t(n4)) = stackFloat3.bits;
        int n5 = n3 + 8;
        Member(FVector, z, frame + 0x58) = GetStackFloat3(n3).bits;
        Member(ChkMoveInfoScriptFrame, pos.y, frame + 0x44) = (asFloat(Member(ChkMoveInfoScriptFrame, pos.y, frame + 0x44)) + 5.0f).bits;
        Member(FVector, y, uint32_t(n4)) = (asFloat(Member(FVector, y, uint32_t(n4))) + 5.0f).bits;
        int n6 = (currentUnit << 2) + currentUnit;
        int n7 = ((n6 + (n6 << 2)) << 4) + w.nowMonstorUnit;
        if (CheckHit(Member(MonsterSlot, polys, uint32_t(n7 + 0x1e41c)), Member(MonsterSlot, polyCount, uint32_t(n7 + 0x1e420)), frame + 0x40, frame + 0x50, frame + 0x60, 0, 0) >= 0)
            n = 0;
        SetStack5(n5, n);
        return 1;
    }

    // int _CHK_ROTATION(RS_STACKDATA *, int): the monster script's CHK_ROTATION.
    DC_FUNCTION(0x1e20b0, "_CHK_ROTATION__FP12RS_STACKDATAi", int, _CHK_ROTATION, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = 0;
        int n2 = (currentUnit << 2) + currentUnit;
        if (0.0f == asFloat(Member(MonsterSlot, rotation, uint32_t(((n2 + (n2 << 2)) << 4) + nowMonstorUnit.address + 0x1e454))))
            n = 1;
        SetStack5(a0, n);
        return 1;
    }

    // int _CHK_USER_INNER_PRODUCT(RS_STACKDATA *, int): the monster script's CHK_USER_INNER_PRODUCT.
    DC_ROUTINE(0x1e2220, "_CHK_USER_INNER_PRODUCT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1e225c: goto L1e225c;
        case 0x1e22b0: goto L1e22b0;
        case 0x1e22c8: goto L1e22c8;
        case 0x1e22f8: goto L1e22f8;
        case 0x1e2320: goto L1e2320;
        case 0x1e2340: goto L1e2340;
        case 0x1e2354: goto L1e2354;
        case 0x1e2368: goto L1e2368;
        case 0x1e2378: goto L1e2378;
        case 0x1e23b4: goto L1e23b4;
        case 0x1e23c4: goto L1e23c4;
        case 0x1e23e4: goto L1e23e4;
        case 0x1e2408: goto L1e2408;
        default: break;
        }
        call.open(0x130, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[18] = r[5];
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[17].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[16] = {};
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e225c)) // GetStackInt
            return;
    L1e225c:
        f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7e64), bozo::ps2f::fromInt(r[2].uw[0]));
        f[20] = bozo::fsub(call.ctx, 0x3f800000u, f[1]);
        r[2].ud[0] = 0x10000;
        r[2].ud[0] = r[2].ud[0] | 0x86a0;
        f[0] = r[2].uw[0];
        f[21] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 3;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e22b0)) // GetStackFloat
                return;
        L1e22b0:
            f[21] = f[0];
        }
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1e22c8)) // sceVu0CopyVector
            return;
    L1e22c8:
        r[2].ud[0] = 0x3510;
        r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(w.nowMonstorUnit + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e22f8))
            return;
    L1e22f8:
        r[2].ud[0] = sx(w.nowMonstorUnit + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x1e2320))
            return;
    L1e2320:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x291830;
        r[3].ud[0] = sx(call.sp() + 0xa0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1218a8, 0x1e2340)) // sceVu0UnitMatrix
            return;
    L1e2340:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        f[12] = word(call, call.sp() + 0x74);
        if (call.callGuest(8, 0x121a98, 0x1e2354)) // sceVu0RotMatrixY
            return;
    L1e2354:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6] = r[4];
        if (call.callGuest(8, 0x121588, 0x1e2368)) // sceVu0ApplyMatrix
            return;
    L1e2368:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1e2378)) // sceVu0Normalize
            return;
    L1e2378:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60), DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80));
        f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68);
        f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0x88));
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98) = f[0];
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94) = 0;
        r[2].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1e23b4)) // sceVu0Normalize
            return;
    L1e23b4:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x121620, 0x1e23c4)) // sceVu0InnerProduct
            return;
    L1e23c4:
        {
            const bool c = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(c);
            if (c)
                goto L1e23f8;
        }
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x123590, 0x1e23e4)) // DistVector
            return;
    L1e23e4:
        {
            const bool c = bozo::ps2f::lt(f[0], f[21]);
            call.leaveCondition(c);
            if (!c)
                goto L1e23f8;
        }
        r[16].ud[0] = 1;
    L1e23f8:
        r[4] = r[19];
        r[5] = r[16];
        if (call.callGuest(8, 0x1e16d0, 0x1e2408)) // SetStack
            return;
    L1e2408:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x130, saves);
    }
    DC_RESUMES(0x1e2220, 0x1e225c, 0x1e22b0, 0x1e22c8, 0x1e22f8, 0x1e2320, 0x1e2340, 0x1e2354, 0x1e2368, 0x1e2378,
               0x1e23b4, 0x1e23c4, 0x1e23e4, 0x1e2408);

    // int _DEL_LOOP_SND(RS_STACKDATA *, int): the monster script's DEL_LOOP_SND.
    DC_FUNCTION(0x1e47b0, "_DEL_LOOP_SND__FP12RS_STACKDATAi", int, _DEL_LOOP_SND, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        Member(MonsterSounds, loopSe, uint32_t((((currentUnit << 4) + currentUnit) << 4) + nowMonstorUnit.address + 0x5ef5c)) = -1;
        return 1;
    }

    // int _DEL_REFERENCE(RS_STACKDATA *, int): the monster script's DEL_REFERENCE.
    DC_FUNCTION(0x1e6630, "_DEL_REFERENCE__FP12RS_STACKDATAi", int, _DEL_REFERENCE, (int a0, int a1))
    {
        int n = GetStackInt3(a0) * 13584;
        int rootFrame = Member(MonsterModel, charas[0].rootFrame, uint32_t(n + world().nowMonstorUnit + 0x1fd8c));
        if (!rootFrame)
            return 1;
        CFrame_DeleteReference(rootFrame);
        return 1;
    }

    // int _GET_COL_HIT_ID(RS_STACKDATA *, int): the monster script's GET_COL_HIT_ID.
    DC_FUNCTION(0x1e48a0, "_GET_COL_HIT_ID__FP12RS_STACKDATAi", int, _GET_COL_HIT_ID, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (currentUnit << 3) + currentUnit;
        SetStack5(a0, Member(MonsterUnitWork, word500, uint32_t(((n + (n << 3)) << 4) + nowMonstorUnit.address + 0x55750)));
        return 1;
    }

    // int _GET_DIRECTION(RS_STACKDATA *, int): the monster script's GET_DIRECTION.
    DC_FUNCTION(0x1e2640, "_GET_DIRECTION__FP12RS_STACKDATAi", int, _GET_DIRECTION, (int a0, int a1))
    {
        Frame<0xd0> frame;
        World &w = world();
        int n = a0;
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        Pointer<MonsterModel> monsterModel(nowMonstorUnit.address + nowMonstorUnit->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getRotationPtr, int(monsterModel.address), int(frame + 0x30));
        if (a1 == 4)
        {
            int n2 = n;
            n = n2 + 8;
            Float stackFloat3 = GetStackFloat3(n2);
            int n3 = frame + 0x34;
            Float f = asFloat(*Pointer<uint32_t>(n3)) + asFloat(*Pointer<uint32_t>(0x2a1968)) * stackFloat3;
            *Pointer<uint32_t>(n3) = f.bits;
            if (f > asFloat(*Pointer<uint32_t>(0x2a18a0)))
                *Pointer<uint32_t>(n3) = (asFloat(*Pointer<uint32_t>(n3)) - asFloat(*Pointer<uint32_t>(0x2a1978))).bits;
            Float f2 = asFloat(*Pointer<uint32_t>(n3));
            if (f2 < asFloat(*Pointer<uint32_t>(0x2a197c)))
                *Pointer<uint32_t>(n3) = (f2 + asFloat(*Pointer<uint32_t>(0x2a1980))).bits;
        }
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x291840);
        sceVu0UnitMatrix(frame + 0x80);
        sceVu0RotMatrixY(frame + 0x40, frame + 0x80, asFloat(*Pointer<uint32_t>(frame + 0x34)));
        int n4 = frame + 0xc0;
        sceVu0ApplyMatrix(n4, frame + 0x40, n4);
        Member(FVector, w, frame + 0xcc) = Float(1.0f).bits;
        int n5 = frame + 0xc0;
        sceVu0Normalize(n5, n5);
        int n6 = n;
        int n7 = n6 + 8;
        SetStack6(n6, asFloat(Pointer<FVector>(frame + 0xc0)->x));
        SetStack6(n7, asFloat(Member(FVector, y, frame + 0xc4)));
        SetStack6(n7 + 8, asFloat(Member(FVector, z, frame + 0xc8)));
        return 1;
    }

    // int _GET_DISTANCE(RS_STACKDATA *, int): the monster script's GET_DISTANCE.
    DC_FUNCTION(0x1e1d00, "_GET_DISTANCE__FP12RS_STACKDATAi", int, _GET_DISTANCE, (int a0, int a1))
    {
        Frame<0x50> frame;
        World &w = world();
        int n = a0;
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        Pointer<MonsterModel> monsterModel(nowMonstorUnit.address + nowMonstorUnit->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x30));
        if (a1 == 1)
            sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
        else
        {
            int n2 = n;
            int n3 = n2 + 8;
            Pointer<FVector>(frame + 0x40)->x = GetStackFloat3(n2).bits;
            int n4 = n3 + 8;
            Member(FVector, y, frame + 0x44) = GetStackFloat3(n3).bits;
            n = n4 + 8;
            Member(FVector, z, frame + 0x48) = GetStackFloat3(n4).bits;
        }
        SetStack6(n, DistVector2(frame + 0x30, frame + 0x40));
        return 1;
    }

    // int _GET_MONSTOR_FRM(RS_STACKDATA *, int): the monster script's GET_MONSTOR_FRM.
    DC_FUNCTION(0x1e49c0, "_GET_MONSTOR_FRM__FP12RS_STACKDATAi", int, _GET_MONSTOR_FRM, (int a0, int a1))
    {
        int n = GetStackInt3(a0) * 13584;
        SetStack6(a0 + 8, asFloat(Member(MonsterModel, charas[0].motionFrame, uint32_t(n + world().nowMonstorUnit + 0x1ffc0))));
        return 1;
    }

    // int _GET_MONSTOR_POS(RS_STACKDATA *, int): the monster script's GET_MONSTOR_POS.
    DC_FUNCTION(0x1e4920, "_GET_MONSTOR_POS__FP12RS_STACKDATAi", int, _GET_MONSTOR_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        World &w = world();
        int n = a0 + 8;
        int n2 = GetStackInt3(a0) * 13584;
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + n2 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x20));
        int n3 = n + 8;
        SetStack6(n, asFloat(Pointer<FVector>(frame + 0x20)->x));
        SetStack6(n3, asFloat(Member(FVector, y, frame + 0x24)));
        SetStack6(n3 + 8, asFloat(Member(FVector, z, frame + 0x28)));
        return 1;
    }

    // int _GET_MONSTOR_VECTOR(RS_STACKDATA *, int): the monster script's GET_MONSTOR_VECTOR.
    DC_FUNCTION(0x1e5870, "_GET_MONSTOR_VECTOR__FP12RS_STACKDATAi", int, _GET_MONSTOR_VECTOR, (int a0, int a1))
    {
        Frame<0x100> frame;
        World &w = world();
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        Float f = 0.0f;
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + stackInt3 * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x70));
        int n2 = n + 8;
        Pointer<FVector>(frame + 0x60)->x = GetStackFloat3(n).bits;
        int n3 = n2 + 8;
        Float stackFloat3 = GetStackFloat3(n2);
        int n4 = frame + 0x64;
        Member(FVector, y, uint32_t(n4)) = stackFloat3.bits;
        int n5 = n3 + 8;
        Float stackFloat32 = GetStackFloat3(n3);
        int n6 = frame + 0x68;
        Member(FVector, z, uint32_t(n6)) = stackFloat32.bits;
        Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
        if (a1 == 8)
        {
            int n7 = n5;
            n5 = n7 + 8;
            Float stackFloat33 = GetStackFloat3(n7);
            if (stackFloat33 >= 180.0f)
                stackFloat33 -= 360.0f;
            f = asFloat(*Pointer<uint32_t>(0x2a1968)) * stackFloat33;
            Float f2 = asFloat(*Pointer<uint32_t>(0x2a1948));
            if (f > f2)
                f -= f2;
            if (f < asFloat(*Pointer<uint32_t>(0x2a196c)))
                f += asFloat(*Pointer<uint32_t>(0x2a1970));
        }
        Pointer<FVector>(frame + 0x60)->x = (asFloat(Pointer<FVector>(frame + 0x60)->x) - asFloat(Pointer<FVector>(frame + 0x70)->x)).bits;
        Member(FVector, y, uint32_t(n4)) = (asFloat(Member(FVector, y, uint32_t(n4))) - asFloat(Member(FVector, y, frame + 0x74))).bits;
        Member(FVector, z, uint32_t(n6)) = (asFloat(Member(FVector, z, uint32_t(n6))) - asFloat(Member(FVector, z, frame + 0x78))).bits;
        int n8 = frame + 0x60;
        sceVu0Normalize(n8, n8);
        if (a1 == 8)
        {
            sceVu0UnitMatrix(frame + 0xc0);
            sceVu0RotMatrixY(frame + 0x80, frame + 0xc0, f);
            int n9 = frame + 0x60;
            sceVu0ApplyMatrix(n9, frame + 0x80, n9);
        }
        int n10 = n5;
        int n11 = n10 + 8;
        SetStack6(n10, asFloat(Pointer<FVector>(frame + 0x60)->x));
        SetStack6(n11, asFloat(Member(FVector, y, uint32_t(n4))));
        SetStack6(n11 + 8, asFloat(Member(FVector, z, uint32_t(n6))));
        return 1;
    }

    // int _GET_MOTION_FRM(RS_STACKDATA *, int): the monster script's GET_MOTION_FRM.
    DC_FUNCTION(0x1e1c60, "_GET_MOTION_FRM__FP12RS_STACKDATAi", int, _GET_MOTION_FRM, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        SetStack6(a0, asFloat(Member(MonsterModel, charas[0].motionFrame, uint32_t(nowMonstorUnit->currentUnit * 13584 + nowMonstorUnit.address + 0x1ffc0))));
        return 1;
    }

    // int _GET_NEAR_MONSTER(RS_STACKDATA *, int): the monster script's GET_NEAR_MONSTER.
    DC_ROUTINE(0x1e5e20, "_GET_NEAR_MONSTER__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1e5e84: goto L1e5e84;
        case 0x1e5ef8: goto L1e5ef8;
        case 0x1e5f08: goto L1e5f08;
        case 0x1e5f2c: goto L1e5f2c;
        case 0x1e5e90: goto L1e5e90;
        case 0x1e5f58: goto L1e5f58;
        case 0x1e5f6c: goto L1e5f6c;
        case 0x1e5f80: goto L1e5f80;
        case 0x1e5f90: goto L1e5f90;
        default: break;
        }
        call.open(0x90, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[18].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[3].uw[0]));
        f[20] = 0x43700000;
        r[16].ud[0] = sx(0xffffffff);
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e5e84))
            return;
    L1e5e84:
        r[17] = {};
        goto L1e5f38;
        for (;;)
        {
        L1e5e90:
            if (r[17].ud[0] != r[18].ud[0])
            {
                r[5].ud[0] = sx(w.nowMonstorUnit);
                r[4].ud[0] = sx((r[17].uw[0] << 2) + r[17].uw[0]);
                r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[5].uw[0]) + 0x20000u);
                r[4].ud[0] = sx(DC_MEMBER(MonsterSlot, state, call.ram, r[1].uw[0] - 0x1c30));
                r[3].ud[0] = 2;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1e5ef8))
                        return;
                L1e5ef8:
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x123590, 0x1e5f08)) // DistVector
                        return;
                L1e5f08:
                    f[21] = f[0];
                    {
                        const bool c = bozo::ps2f::lt(f[21], f[20]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1e5f34;
                    }
                    r[4].ud[0] = sx(call.sp() + 0x80);
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x121830, 0x1e5f2c)) // sceVu0CopyVector
                        return;
                L1e5f2c:
                    f[20] = f[21];
                    r[16] = r[17];
                }
            }
        L1e5f34:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1e5f38:
            r[3].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1e5e90))
                return;
        }
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80);
        if (call.callGuest(8, 0x1e16f0, 0x1e5f58)) // SetStack
            return;
    L1e5f58:
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84);
        if (call.callGuest(8, 0x1e16f0, 0x1e5f6c)) // SetStack
            return;
    L1e5f6c:
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x88);
        if (call.callGuest(8, 0x1e16f0, 0x1e5f80)) // SetStack
            return;
    L1e5f80:
        r[4] = r[19];
        r[5] = r[16];
        if (call.callGuest(8, 0x1e16d0, 0x1e5f90)) // SetStack
            return;
    L1e5f90:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1e5e20, 0x1e5e84, 0x1e5ef8, 0x1e5f08, 0x1e5f2c, 0x1e5e90, 0x1e5f58, 0x1e5f6c, 0x1e5f80, 0x1e5f90);

    // int _GET_OBJ_POS(RS_STACKDATA *, int): the monster script's GET_OBJ_POS.
    DC_FUNCTION(0x1e5240, "_GET_OBJ_POS__FP12RS_STACKDATAi", int, _GET_OBJ_POS2, (int a0, int a1))
    {
        Frame<0x50> frame;
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int n = a0 + 8;
        int stackString3 = GetStackString3(a0);
        int frame2 = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(currentUnit * 13584 + w.nowMonstorUnit + 0x1fd8c)), stackString3);
        sceVu0CopyVector(frame + 0x30, frame2 + 544);
        CFrame_GetWorldPosition(frame2, frame + 0x40, frame + 0x30);
        int n2 = n + 8;
        SetStack6(n, asFloat(Pointer<FVector>(frame + 0x40)->x));
        SetStack6(n2, asFloat(Member(FVector, y, frame + 0x44)));
        SetStack6(n2 + 8, asFloat(Member(FVector, z, frame + 0x48)));
        return 1;
    }

    // int _GET_POSITION(RS_STACKDATA *, int): the monster script's GET_POSITION.
    DC_FUNCTION(0x1e1df0, "_GET_POSITION__FP12RS_STACKDATAi", int, _GET_POSITION, (int a0, int a1))
    {
        Frame<0x50> frame;
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        int fptosi2 = fptosi(stackFloat3);
        if (fptosi2 == -1)
        {
            Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + currentUnit * 13584 + 0x1fcd0);
            callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x40), Float(stackFloat3));
        }
        if (fptosi2 == -2)
            sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
        int n2 = n + 8;
        SetStack6(n, asFloat(Pointer<FVector>(frame + 0x40)->x));
        SetStack6(n2, asFloat(Member(FVector, y, frame + 0x44)));
        SetStack6(n2 + 8, asFloat(Member(FVector, z, frame + 0x48)));
        return 1;
    }

    // int _GET_SCRIPT_ID(RS_STACKDATA *, int): the monster script's GET_SCRIPT_ID.
    DC_FUNCTION(0x1e48f0, "_GET_SCRIPT_ID__FP12RS_STACKDATAi", int, _GET_SCRIPT_ID, (int a0, int a1))
    {
        SetStack5(a0, Pointer<CMonstorUnit>(world().nowMonstorUnit)->currentUnit);
        return 1;
    }

    // int _GET_STATUS_BIN2(RS_STACKDATA *, int): the monster script's GET_STATUS_BIN2.
    DC_FUNCTION(0x1e5d60, "_GET_STATUS_BIN2__FP12RS_STACKDATAi", int, _GET_STATUS_BIN2, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        int n2 = ((n + (n << 2)) << 4) + nowMonstorUnit.address + 0x1e3e0;
        int bin2 = Member(MonsterSlot, bin2, uint32_t(n2));
        Member(MonsterSlot, bin2, uint32_t(n2)) = bin2;
        SetStack5(a0, bin2);
        return 1;
    }

    // int _GET_VECTOR(RS_STACKDATA *, int): the monster script's GET_VECTOR.
    DC_FUNCTION(0x1e2430, "_GET_VECTOR__FP12RS_STACKDATAi", int, _GET_VECTOR, (int a0, int a1))
    {
        Frame<0x100> frame;
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        Float f = 0.0f;
        Pointer<MonsterModel> monsterModel(nowMonstorUnit.address + nowMonstorUnit->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x70));
        int n = a0 + 8;
        Pointer<FVector>(frame + 0x60)->x = GetStackFloat3(a0).bits;
        int n2 = n + 8;
        Float stackFloat3 = GetStackFloat3(n);
        int n3 = frame + 0x64;
        Member(FVector, y, uint32_t(n3)) = stackFloat3.bits;
        int n4 = n2 + 8;
        Float stackFloat32 = GetStackFloat3(n2);
        int n5 = frame + 0x68;
        Member(FVector, z, uint32_t(n5)) = stackFloat32.bits;
        Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
        if (a1 == 7)
        {
            int n6 = n4;
            n4 = n6 + 8;
            Float stackFloat33 = GetStackFloat3(n6);
            if (stackFloat33 >= 180.0f)
                stackFloat33 -= 360.0f;
            f = asFloat(*Pointer<uint32_t>(0x2a1968)) * stackFloat33;
            Float f2 = asFloat(*Pointer<uint32_t>(0x2a1980));
            if (f > f2)
                f -= f2;
            if (f < asFloat(*Pointer<uint32_t>(0x2a1984)))
                f += asFloat(*Pointer<uint32_t>(0x2a1988));
        }
        Pointer<FVector>(frame + 0x60)->x = (asFloat(Pointer<FVector>(frame + 0x60)->x) - asFloat(Pointer<FVector>(frame + 0x70)->x)).bits;
        Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) - asFloat(Member(FVector, y, frame + 0x74))).bits;
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n5))) - asFloat(Member(FVector, z, frame + 0x78))).bits;
        int n7 = frame + 0x60;
        sceVu0Normalize(n7, n7);
        if (a1 == 7)
        {
            sceVu0UnitMatrix(frame + 0xc0);
            sceVu0RotMatrixY(frame + 0x80, frame + 0xc0, f);
            int n8 = frame + 0x60;
            sceVu0ApplyMatrix(n8, frame + 0x80, n8);
        }
        int n9 = n4;
        int n10 = n9 + 8;
        SetStack6(n9, asFloat(Pointer<FVector>(frame + 0x60)->x));
        SetStack6(n10, asFloat(Member(FVector, y, uint32_t(n3))));
        SetStack6(n10 + 8, asFloat(Member(FVector, z, uint32_t(n5))));
        return 1;
    }

    // int _LOOKAT(RS_STACKDATA *, int): the monster script's LOOKAT.
    DC_FUNCTION(0x1e5480, "_LOOKAT__FP12RS_STACKDATAi", int, _LOOKAT, (int a0, int a1))
    {
        Frame<0xe0> frame;
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        int n2 = (currentUnit << 2) + currentUnit;
        int n3 = (n2 + (n2 << 2)) << 4;
        Member(MonsterSlot, lookAtX, uint32_t(n3 + w.nowMonstorUnit + 0x1e440)) = stackFloat3.bits;
        int n4 = n + 8;
        Float stackFloat32 = GetStackFloat3(n);
        Member(MonsterSlot, lookAtY, uint32_t(n3 + w.nowMonstorUnit + 0x1e444)) = stackFloat32.bits;
        Float stackFloat33 = GetStackFloat3(n4);
        Member(MonsterSlot, lookAtZ, uint32_t(n3 + w.nowMonstorUnit + 0x1e448)) = stackFloat33.bits;
        int stackInt3 = GetStackInt3(n4 + 8);
        sceVu0UnitMatrix(frame + 0x60);
        int n5 = currentUnit * 13584;
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + n5 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x40));
        Pointer<MonsterModel> monsterModel2(w.nowMonstorUnit + n5 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel2->charas[0].vtable)->getRotationPtr, int(monsterModel2.address), int(frame + 0x50));
        sceVu0CopyMatrix(frame + 0x60, Member(MonsterModel, charas[0].rootFrame, uint32_t(n5 + w.nowMonstorUnit + 0x1fd8c)) + 464);
        sceVu0SubVector(frame + 0xa0, w.nowMonstorUnit + n3 + 0x1e440, frame + 0x40);
        if (!stackInt3)
        {
            sceVu0Normalize(frame + 0xb0, frame + 0xa0);
            int n6 = frame + 0x70;
            sceVu0OuterProduct(frame + 0xd0, frame + 0xb0, n6);
            sceVu0OuterProduct(frame + 0xc0, frame + 0xb0, frame + 0xd0);
            sceVu0CopyVector(frame + 0x60, frame + 0xb0);
            sceVu0CopyVector(n6, frame + 0xc0);
            sceVu0CopyVector(frame + 0x80, frame + 0xd0);
            CFrame_SetTransMatrix(Member(MonsterModel, charas[0].rootFrame, uint32_t(n5 + w.nowMonstorUnit + 0x1fd8c)), frame + 0x60);
        }
        if (stackInt3 == 1)
        {
            sceVu0Normalize(frame + 0xc0, frame + 0xa0);
            int n7 = frame + 0x80;
            sceVu0OuterProduct(frame + 0xb0, frame + 0xc0, n7);
            int n8 = frame + 0xd0;
            sceVu0OuterProduct(n8, frame + 0xb0, n8);
            sceVu0CopyVector(frame + 0x60, frame + 0xb0);
            sceVu0CopyVector(frame + 0x70, frame + 0xc0);
            sceVu0CopyVector(n7, frame + 0xd0);
            CFrame_SetTransMatrix(Member(MonsterModel, charas[0].rootFrame, uint32_t(n5 + w.nowMonstorUnit + 0x1fd8c)), frame + 0x60);
        }
        if (stackInt3 != 2)
            return 1;
        sceVu0Normalize(frame + 0xd0, frame + 0xa0);
        int n9 = frame + 0x70;
        sceVu0OuterProduct(frame + 0xb0, frame + 0xd0, n9);
        sceVu0OuterProduct(frame + 0xc0, frame + 0xb0, frame + 0xd0);
        sceVu0CopyVector(frame + 0x60, frame + 0xb0);
        sceVu0CopyVector(n9, frame + 0xc0);
        sceVu0CopyVector(frame + 0x80, frame + 0xd0);
        CFrame_SetTransMatrix(Member(MonsterModel, charas[0].rootFrame, uint32_t(n5 + w.nowMonstorUnit + 0x1fd8c)), frame + 0x60);
        return 1;
    }

    // int _POP_IGLOBAL(RS_STACKDATA *, int): the monster script's POP_IGLOBAL.
    DC_FUNCTION(0x1e6460, "_POP_IGLOBAL__FP12RS_STACKDATAi", int, _POP_IGLOBAL, (int a0, int a1))
    {
        int currentUnit = Pointer<CMonstorUnit>(world().nowMonstorUnit)->currentUnit;
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        if (stackInt3 < 0 || stackInt3 >= 8)
            return 0;
        SetStack5(n, *Pointer<uint32_t>((stackInt3 << 2) + ((currentUnit << 5) + 0x1d8fa80)));
        return 1;
    }

    // int _PUSH_IGLOBAL(RS_STACKDATA *, int): the monster script's PUSH_IGLOBAL.
    DC_FUNCTION(0x1e63c0, "_PUSH_IGLOBAL__FP12RS_STACKDATAi", int, _PUSH_IGLOBAL, (int a0, int a1))
    {
        int currentUnit = Pointer<CMonstorUnit>(world().nowMonstorUnit)->currentUnit;
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        if (stackInt3 < 0 || stackInt3 >= 8)
            return 0;
        *Pointer<uint32_t>((stackInt3 << 2) + ((currentUnit << 5) + 0x1d8fa80)) = GetStackInt3(n);
        return 1;
    }

    // int _RUN_SCRIPT(RS_STACKDATA *, int): the monster script's RUN_SCRIPT.
    DC_FUNCTION(0x1e2eb0, "_RUN_SCRIPT__FP12RS_STACKDATAi", int, _RUN_SCRIPT, (int a0, int a1))
    {
        int stackInt3 = GetStackInt3(a0);
        Pointer<CMonstorUnit>(world().nowMonstorUnit)->pendingEvent = stackInt3;
        at_104698(0x29d038);
        return 1;
    }

    // int _SET_BIN2(RS_STACKDATA *, int): the monster script's SET_BIN2.
    DC_FUNCTION(0x1e5b20, "_SET_BIN2__FP12RS_STACKDATAi", int, _SET_BIN2, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, bin2, uint32_t(((n + (n << 2)) << 4) + w.nowMonstorUnit + 0x1e3e0)) = stackInt3;
        return 1;
    }

    // int _SET_COLLISION_WIDTH(RS_STACKDATA *, int): the monster script's SET_COLLISION_WIDTH.
    DC_FUNCTION(0x1e5dc0, "_SET_COLLISION_WIDTH__FP12RS_STACKDATAi", int, _SET_COLLISION_WIDTH, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, collisionWidth, uint32_t(((n + (n << 2)) << 4) + w.nowMonstorUnit + 0x1e418)) = stackFloat3.bits;
        return 1;
    }

    // int _SET_DMG_COL(RS_STACKDATA *, int): the monster script's SET_DMG_COL.
    DC_FUNCTION(0x1e3db0, "_SET_DMG_COL__FP12RS_STACKDATAi", int, _SET_DMG_COL, (int a0, int a1))
    {
        World &w = world();
        int n, stackString3, n2, currentUnit, i, n3, n4, frame;
        Float stackFloat3, stackFloat32, stackFloat33;
        Pointer<CMonstorUnit> nowMonstorUnit;
        n = a0 + 8;
        stackString3 = GetStackString3(a0);
        n2 = n + 8;
        stackFloat3 = GetStackFloat3(n);
        stackFloat32 = GetStackFloat3(n2);
        stackFloat33 = GetStackFloat3(n2 + 8);
        nowMonstorUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit);
        currentUnit = nowMonstorUnit->currentUnit;
        i = 0;
        for (;;)
        {
            if (i >= 16)
                goto L1;
            loopTurned();
            n3 = currentUnit * 848;
            n4 = i << 2;
            if (!Element(DamageCols, used, uint32_t(n4 + (n3 + nowMonstorUnit.address) + 0x5a650)))
                break;
            i++;
        }
        frame = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(currentUnit * 13584 + nowMonstorUnit.address + 0x1fd8c)), stackString3);
        if (frame)
        {
            Element(DamageCols, used, uint32_t(n4 + (n3 + w.nowMonstorUnit) + 0x5a650)) = 1;
            Element(DamageCols, frame, uint32_t(n4 + (n3 + w.nowMonstorUnit) + 0x5a450)) = frame;
            Element(DamageCols, radius, uint32_t(n4 + (n3 + w.nowMonstorUnit) + 0x5a490)) = stackFloat3.bits;
            Element(DamageCols, frameFrom, uint32_t(n4 + (n3 + w.nowMonstorUnit) + 0x5a5d0)) = stackFloat32.bits;
            Element(DamageCols, frameTo, uint32_t(n4 + (n3 + w.nowMonstorUnit) + 0x5a610)) = stackFloat33.bits;
            Member(DamageCols, lastSlot, uint32_t(n3 + w.nowMonstorUnit + 0x5a690)) = i;
        }
        else
        {
            at_104698(0x29d0b0);
            Member(DamageCols, lastSlot, uint32_t(n3 + w.nowMonstorUnit + 0x5a690)) = -1;
        }
    L1:
        return 1;
    }

    // int _SET_DMG_PARA(RS_STACKDATA *, int): the monster script's SET_DMG_PARA.
    DC_FUNCTION(0x1e3fd0, "_SET_DMG_PARA__FP12RS_STACKDATAi", int, _SET_DMG_PARA, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int n = nowMonstorUnit->currentUnit * 848;
        int lastSlot = Member(DamageCols, lastSlot, uint32_t(n + nowMonstorUnit.address + 0x5a690));
        if (lastSlot == -1)
            return 1;
        int n2 = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        int n3 = lastSlot << 2;
        Element(DamageCols, damage, uint32_t(n3 + (n + w.nowMonstorUnit) + 0x5a4d0)) = stackInt3;
        int n4 = n2 + 8;
        int stackInt32 = GetStackInt3(n2);
        Element(DamageCols, attribute, uint32_t(n3 + (n + w.nowMonstorUnit) + 0x5a590)) = stackInt32;
        int n5 = n4 + 8;
        int stackInt33 = GetStackInt3(n4);
        Element(DamageCols, kind, uint32_t(n3 + (n + w.nowMonstorUnit) + 0x5a510)) = stackInt33;
        Element(DamageCols, knockAngle, uint32_t(n3 + (n + w.nowMonstorUnit) + 370000)) = 0;
        if (Element(DamageCols, kind, uint32_t(n3 + (n + w.nowMonstorUnit) + 0x5a510)) != 3)
            return 1;
        if (a1 != 4)
            return 1;
        Float stackFloat3 = GetStackFloat3(n5);
        Element(DamageCols, knockAngle, uint32_t(n3 + (n + w.nowMonstorUnit) + 370000)) = stackFloat3.bits;
        return 1;
    }

    // int _SET_GRAVITY(RS_STACKDATA *, int): the monster script's SET_GRAVITY.
    DC_FUNCTION(0x1e6050, "_SET_GRAVITY__FP12RS_STACKDATAi", int, _SET_GRAVITY, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, gravity, uint32_t(((n + (n << 2)) << 4) + w.nowMonstorUnit + 0x1e4a6)) = stackInt3;
        return 1;
    }

    // int _SET_GUARD_FRAME(RS_STACKDATA *, int): the monster script's SET_GUARD_FRAME.
    DC_FUNCTION(0x1e60b0, "_SET_GUARD_FRAME__FP12RS_STACKDATAi", int, _SET_GUARD_FRAME, (int a0, int a1))
    {
        World &w = world();
        int currentUnit, fptosi2, fptosi3, n, i, n2, n3;
        currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        fptosi2 = fptosi(GetStackFloat3(a0));
        fptosi3 = fptosi(GetStackFloat3(a0 + 8));
        n = -1;
        i = 0;
        for (;;)
        {
            if (i >= 3)
                goto L1;
            loopTurned();
            if (!Element(MonsterGuard, used, uint32_t((i << 1) + ((currentUnit << 5) + w.nowMonstorUnit) + 0x60550)))
                break;
            i++;
        }
        n = i;
    L1:
        if (n == -1)
            return 1;
        n2 = currentUnit << 5;
        Element(MonsterGuard, used, uint32_t((n << 1) + (n2 + w.nowMonstorUnit) + 0x60550)) = 1;
        n3 = n << 2;
        Element(MonsterGuard, frameFrom, uint32_t(n3 + (n2 + w.nowMonstorUnit) + 0x60558)) = Float(fptosi2).bits;
        Element(MonsterGuard, frameTo, uint32_t(n3 + (n2 + w.nowMonstorUnit) + 0x60564)) = Float(fptosi3).bits;
        return 1;
    }

    // int _SET_LOCKON_DIST(RS_STACKDATA *, int): the monster script's SET_LOCKON_DIST.
    DC_FUNCTION(0x1e4d10, "_SET_LOCKON_DIST__FP12RS_STACKDATAi", int, _SET_LOCKON_DIST, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, lockOnDist, uint32_t(((n + (n << 2)) << 4) + w.nowMonstorUnit + 0x1e4e8)) = stackFloat3.bits;
        return 1;
    }

    // int _SET_LOCKON_SW(RS_STACKDATA *, int): the monster script's SET_LOCKON_SW.
    DC_FUNCTION(0x1e4d70, "_SET_LOCKON_SW__FP12RS_STACKDATAi", int, _SET_LOCKON_SW, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, lockOnSw, uint32_t(((n + (n << 2)) << 4) + w.nowMonstorUnit + 0x1e4ec)) = stackInt3;
        return 1;
    }

    // int _SET_LOOP_SND(RS_STACKDATA *, int): the monster script's SET_LOOP_SND.
    DC_FUNCTION(0x1e4670, "_SET_LOOP_SND__FP12RS_STACKDATAi", int, _SET_LOOP_SND, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        int n2 = ((currentUnit << 4) + currentUnit) << 4;
        Member(MonsterSounds, loopFrom, uint32_t(n2 + w.nowMonstorUnit + 0x5ef50)) = stackFloat3.bits;
        int n3 = n + 8;
        Float stackFloat32 = GetStackFloat3(n);
        Member(MonsterSounds, loopTo, uint32_t(n2 + w.nowMonstorUnit + 0x5ef54)) = stackFloat32.bits;
        int stackInt3 = GetStackInt3(n3);
        Member(MonsterSounds, loopLength, uint32_t(n2 + w.nowMonstorUnit + 0x5ef58)) = stackInt3;
        int stackInt32 = GetStackInt3(n3 + 8);
        Member(MonsterSounds, loopSe, uint32_t(n2 + w.nowMonstorUnit + 0x5ef5c)) = stackInt32;
        return 1;
    }

    // int _SET_MONSTOR_ID(RS_STACKDATA *, int): the monster script's SET_MONSTOR_ID.
    DC_FUNCTION(0x1bc630, "_SET_MONSTOR_ID__FP12RS_STACKDATAi", int, _SET_MONSTOR_ID, (int a0, int a1))
    {
        Frame<0x60> frame;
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
            int n3 = n;
            int n4 = n3 + 8;
            int stackInt23 = GetStackInt2(n3);
            int n5 = n4 + 8;
            Pointer<FVector>(frame + 0x50)->x = GetStackFloat2(n4).bits;
            int n6 = n5 + 8;
            Member(FVector, y, frame + 0x54) = GetStackFloat2(n5).bits;
            n = n6 + 8;
            Member(FVector, z, frame + 0x58) = GetStackFloat2(n6).bits;
            if (stackInt23)
            {
                BtLoadMonstor(0);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, 0);
            }
        }
        if (a1 == 6)
        {
            int n7 = n;
            int n8 = n7 + 8;
            int stackInt24 = GetStackInt2(n7);
            int n9 = n8 + 8;
            Pointer<FVector>(frame + 0x50)->x = GetStackFloat2(n8).bits;
            int n10 = n9 + 8;
            Member(FVector, y, frame + 0x54) = GetStackFloat2(n9).bits;
            Member(FVector, z, frame + 0x58) = GetStackFloat2(n10).bits;
            stackInt22 = GetStackInt2(n10 + 8);
            if (stackInt24)
            {
                BtLoadMonstor(0);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, 0);
            }
        }
        CMonstorUnit_SetupViewMonstor(w.nowMonstorUnit, stackInt2, frame + 0x50, stackInt22);
        return 1;
    }

    // int _SET_MONSTOR_LINK_MOVE(RS_STACKDATA *, int): the monster script's SET_MONSTOR_LINK_MOVE.
    DC_FUNCTION(0x1e4c00, "_SET_MONSTOR_LINK_MOVE__FP12RS_STACKDATAi", int, _SET_MONSTOR_LINK_MOVE, (int a0, int a1))
    {
        World &w = world();
        int stackInt3 = GetStackInt3(a0);
        int stackInt32 = GetStackInt3(a0 + 8);
        int nowMonstorUnit = w.nowMonstorUnit;
        int n = (stackInt3 << 2) + stackInt3;
        int n2 = (n + (n << 2)) << 4;
        int n3 = (stackInt32 << 2) + stackInt32;
        int n4 = (n3 + (n3 << 2)) << 4;
        sceVu0CopyVector(nowMonstorUnit + n2 + 0x1e430, nowMonstorUnit + n4 + 0x1e430);
        int n5 = w.nowMonstorUnit + 0x1e450;
        Member(MonsterSlot, move, uint32_t(n5 + n2)) = Member(MonsterSlot, move, uint32_t(n5 + n4));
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
        int n3 = (stackInt3 << 2) + stackInt3;
        int n4 = (n3 + (n3 << 2)) << 4;
        Member(MonsterSlot, hitDmgVol, uint32_t(n4 + w.nowMonstorUnit + 0x1e490)) = -1;
        Member(MonsterSlot, nextMotionOverride, uint32_t(n4 + w.nowMonstorUnit + 0x1e4c0)) = Float(-1.0f).bits;
        if (a1 == 2)
        {
            int n5 = stackInt3 * 13584;
            Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + n5 + 0x1fcd0);
            monsterModel->charas[0].motionNo = stackInt32;
            monsterModel->charas[0].motionFlags = 0;
            monsterModel->charas[0].motionOverride = Float(-1.0f).bits;
            Member(MonsterSlot, nextMotion, uint32_t(n4 + w.nowMonstorUnit + 0x1e4bc)) = stackInt32;
            Member(MonsterSlot, nextMotionFlags, uint32_t(n4 + w.nowMonstorUnit + 0x1e4be)) = 0;
            int i = 0;
            for (;;)
            {
                int nowMonstorUnit = w.nowMonstorUnit;
                if (i >= int16_t(Member(MonsterSlot, partCount, uint32_t(n4 + nowMonstorUnit + 0x1e484))))
                    break;
                loopTurned();
                Pointer<MonsterModel> monsterModel2(nowMonstorUnit + n5 + (i + 1) * 4528 + 0x1fcd0);
                monsterModel2->charas[0].motionNo = stackInt32;
                monsterModel2->charas[0].motionFlags = 0;
                monsterModel2->charas[0].motionOverride = Float(-1.0f).bits;
                i++;
            }
        }
        if (a1 == 3)
        {
            int n6 = n2;
            n2 = n6 + 8;
            Float stackFloat3 = GetStackFloat3(n6);
            int n7 = stackInt3 * 13584;
            Pointer<MonsterModel> monsterModel3(w.nowMonstorUnit + n7 + 0x1fcd0);
            monsterModel3->charas[0].motionNo = stackInt32;
            monsterModel3->charas[0].motionFlags = 0;
            monsterModel3->charas[0].motionOverride = Float(-1.0f).bits;
            Member(MonsterModel, charas[0].motionOverride, uint32_t(w.nowMonstorUnit + n7 + 0x20930)) = stackFloat3.bits;
            Member(MonsterSlot, nextMotion, uint32_t(n4 + w.nowMonstorUnit + 0x1e4bc)) = stackInt32;
            Member(MonsterSlot, nextMotionFlags, uint32_t(n4 + w.nowMonstorUnit + 0x1e4be)) = 0;
            Member(MonsterSlot, nextMotionOverride, uint32_t(n4 + w.nowMonstorUnit + 0x1e4c0)) = stackFloat3.bits;
            int i2 = 0;
            for (;;)
            {
                int nowMonstorUnit2 = w.nowMonstorUnit;
                if (i2 >= int16_t(Member(MonsterSlot, partCount, uint32_t(n4 + nowMonstorUnit2 + 0x1e484))))
                    break;
                loopTurned();
                int n8 = (i2 + 1) * 4528;
                Pointer<MonsterModel> monsterModel4(nowMonstorUnit2 + n7 + n8 + 0x1fcd0);
                monsterModel4->charas[0].motionNo = stackInt32;
                monsterModel4->charas[0].motionFlags = 0;
                monsterModel4->charas[0].motionOverride = Float(-1.0f).bits;
                Member(CCharacter, motionOverride, uint32_t(w.nowMonstorUnit + n7 + n8 + 0x20930)) = stackFloat3.bits;
                i2++;
            }
        }
        if (a1 != 4)
            return 1;
        int n9 = n2;
        Float stackFloat32 = GetStackFloat3(n9);
        int stackInt33 = GetStackInt3(n9 + 8);
        int n10 = stackInt3 * 13584;
        Pointer<MonsterModel> monsterModel5(w.nowMonstorUnit + n10 + 0x1fcd0);
        monsterModel5->charas[0].motionNo = stackInt32;
        monsterModel5->charas[0].motionFlags = stackInt33;
        monsterModel5->charas[0].motionOverride = Float(-1.0f).bits;
        Member(MonsterModel, charas[0].motionOverride, uint32_t(w.nowMonstorUnit + n10 + 0x20930)) = stackFloat32.bits;
        Member(MonsterSlot, nextMotion, uint32_t(n4 + w.nowMonstorUnit + 0x1e4bc)) = stackInt32;
        Member(MonsterSlot, nextMotionFlags, uint32_t(n4 + w.nowMonstorUnit + 0x1e4be)) = stackInt33;
        Member(MonsterSlot, nextMotionOverride, uint32_t(n4 + w.nowMonstorUnit + 0x1e4c0)) = stackFloat32.bits;
        int i3 = 0;
        for (;;)
        {
            int nowMonstorUnit3 = w.nowMonstorUnit;
            if (i3 >= int16_t(Member(MonsterSlot, partCount, uint32_t(n4 + nowMonstorUnit3 + 0x1e484))))
                return 1;
            loopTurned();
            int n11 = (i3 + 1) * 4528;
            Pointer<MonsterModel> monsterModel6(nowMonstorUnit3 + n10 + n11 + 0x1fcd0);
            monsterModel6->charas[0].motionNo = stackInt32;
            monsterModel6->charas[0].motionFlags = stackInt33;
            monsterModel6->charas[0].motionOverride = Float(-1.0f).bits;
            Member(CCharacter, motionOverride, uint32_t(w.nowMonstorUnit + n10 + n11 + 0x20930)) = stackFloat32.bits;
            i3++;
        }
    }

    // int _SET_MONSTOR_MOVE(RS_STACKDATA *, int): the monster script's SET_MONSTOR_MOVE.
    DC_FUNCTION(0x1e4ac0, "_SET_MONSTOR_MOVE__FP12RS_STACKDATAi", int, _SET_MONSTOR_MOVE, (int a0, int a1))
    {
        Frame<0x50> frame;
        World &w = world();
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + stackInt3 * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x40));
        int n2 = n + 8;
        Pointer<FVector>(frame + 0x30)->x = GetStackFloat3(n).bits;
        int n3 = n2 + 8;
        Float stackFloat3 = GetStackFloat3(n2);
        int n4 = frame + 0x34;
        Member(FVector, y, uint32_t(n4)) = stackFloat3.bits;
        Float stackFloat32 = GetStackFloat3(n3);
        int n5 = frame + 0x38;
        Member(FVector, z, uint32_t(n5)) = stackFloat32.bits;
        Pointer<FVector>(frame + 0x30)->x = (asFloat(Pointer<FVector>(frame + 0x30)->x) - asFloat(Pointer<FVector>(frame + 0x40)->x)).bits;
        Member(FVector, y, uint32_t(n4)) = (asFloat(Member(FVector, y, uint32_t(n4))) - asFloat(Member(FVector, y, frame + 0x44))).bits;
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n5))) - asFloat(Member(FVector, z, frame + 0x48))).bits;
        Member(FVector, w, frame + 0x3c) = Float(1.0f).bits;
        int n6 = (stackInt3 << 2) + stackInt3;
        int n7 = (n6 + (n6 << 2)) << 4;
        sceVu0Normalize(w.nowMonstorUnit + n7 + 0x1e430, frame + 0x30);
        Float stackFloat33 = GetStackFloat3(n3 + 8);
        Member(MonsterSlot, move, uint32_t(n7 + w.nowMonstorUnit + 0x1e450)) = stackFloat33.bits;
        return 1;
    }

    // int _SET_MONSTOR_MOVE_CANSEL(RS_STACKDATA *, int): the monster script's SET_MONSTOR_MOVE_CANSEL.
    DC_FUNCTION(0x1e4cc0, "_SET_MONSTOR_MOVE_CANSEL__FP12RS_STACKDATAi", int, _SET_MONSTOR_MOVE_CANSEL, (int a0, int a1))
    {
        int stackInt3 = GetStackInt3(a0);
        int n = (stackInt3 << 2) + stackInt3;
        Member(MonsterSlot, move, uint32_t(((n + (n << 2)) << 4) + world().nowMonstorUnit + 0x1e450)) = 0;
        return 1;
    }

    // int _SET_MONSTOR_POS(RS_STACKDATA *, int): the monster script's SET_MONSTOR_POS.
    DC_FUNCTION(0x1e4a20, "_SET_MONSTOR_POS__FP12RS_STACKDATAi", int, _SET_MONSTOR_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        World &w = world();
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        int n2 = n + 8;
        Pointer<FVector>(frame + 0x20)->x = GetStackFloat3(n).bits;
        Member(FVector, y, frame + 0x24) = GetStackFloat3(n2).bits;
        Member(FVector, z, frame + 0x28) = GetStackFloat3(n2 + 8).bits;
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + stackInt3 * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->setPositionPtr, int(monsterModel.address), int(frame + 0x20));
        return 1;
    }

    // int _SET_MOTION(RS_STACKDATA *, int): the monster script's SET_MOTION.
    DC_FUNCTION(0x1e1710, "_SET_MOTION__FP12RS_STACKDATAi", int, _SET_MOTION, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        int n2 = (currentUnit << 2) + currentUnit;
        int n3 = (n2 + (n2 << 2)) << 4;
        Member(MonsterSlot, hitDmgVol, uint32_t(n3 + w.nowMonstorUnit + 0x1e490)) = -1;
        Member(MonsterSlot, nextMotionOverride, uint32_t(n3 + w.nowMonstorUnit + 0x1e4c0)) = Float(-1.0f).bits;
        int n4 = 0;
        int nowMonstorUnit = w.nowMonstorUnit;
        if (int(Member(MonsterSlot, timer14, uint32_t(n3 + nowMonstorUnit + 0x1e3e4))) > 0)
            n4 = 1;
        if (a1 == 1)
        {
            int n5 = currentUnit * 13584;
            Float step = asFloat(Pointer<MotionInfo>((stackInt3 << 4) + Member(MonsterModel, charas[0].keyData, uint32_t(n5 + nowMonstorUnit + 0x20014)))->step);
            if (n4)
                step *= 0.5f;
            Pointer<MonsterModel> monsterModel(nowMonstorUnit + n5 + 0x1fcd0);
            monsterModel->charas[0].motionNo = stackInt3;
            monsterModel->charas[0].motionFlags = 0;
            monsterModel->charas[0].motionOverride = Float(-1.0f).bits;
            Member(MonsterModel, charas[0].motionOverride, uint32_t(w.nowMonstorUnit + n5 + 0x20930)) = step.bits;
            Member(MonsterSlot, nextMotion, uint32_t(n3 + w.nowMonstorUnit + 0x1e4bc)) = stackInt3;
            Member(MonsterSlot, nextMotionFlags, uint32_t(n3 + w.nowMonstorUnit + 0x1e4be)) = 0;
            Member(MonsterSlot, nextMotionOverride, uint32_t(n3 + w.nowMonstorUnit + 0x1e4c0)) = step.bits;
            int i = 0;
            for (;;)
            {
                int nowMonstorUnit2 = w.nowMonstorUnit;
                if (i >= int16_t(Member(MonsterSlot, partCount, uint32_t(n3 + nowMonstorUnit2 + 0x1e484))))
                    break;
                loopTurned();
                int n6 = (i + 1) * 4528;
                Pointer<MonsterModel> monsterModel2(nowMonstorUnit2 + n5 + n6 + 0x1fcd0);
                monsterModel2->charas[0].motionNo = stackInt3;
                monsterModel2->charas[0].motionFlags = 0;
                monsterModel2->charas[0].motionOverride = Float(-1.0f).bits;
                Member(CCharacter, motionOverride, uint32_t(w.nowMonstorUnit + n5 + n6 + 0x20930)) = step.bits;
                i++;
            }
        }
        if (a1 == 2)
        {
            int n7 = n;
            n = n7 + 8;
            Float stackFloat3 = GetStackFloat3(n7);
            if (n4)
                stackFloat3 *= 0.5f;
            int n8 = currentUnit * 13584;
            Pointer<MonsterModel> monsterModel3(w.nowMonstorUnit + n8 + 0x1fcd0);
            monsterModel3->charas[0].motionNo = stackInt3;
            monsterModel3->charas[0].motionFlags = 0;
            monsterModel3->charas[0].motionOverride = Float(-1.0f).bits;
            Member(MonsterModel, charas[0].motionOverride, uint32_t(w.nowMonstorUnit + n8 + 0x20930)) = stackFloat3.bits;
            Member(MonsterSlot, nextMotion, uint32_t(n3 + w.nowMonstorUnit + 0x1e4bc)) = stackInt3;
            Member(MonsterSlot, nextMotionFlags, uint32_t(n3 + w.nowMonstorUnit + 0x1e4be)) = 0;
            Member(MonsterSlot, nextMotionOverride, uint32_t(n3 + w.nowMonstorUnit + 0x1e4c0)) = stackFloat3.bits;
            int i2 = 0;
            for (;;)
            {
                int nowMonstorUnit3 = w.nowMonstorUnit;
                if (i2 >= int16_t(Member(MonsterSlot, partCount, uint32_t(n3 + nowMonstorUnit3 + 0x1e484))))
                    break;
                loopTurned();
                int n9 = (i2 + 1) * 4528;
                Pointer<MonsterModel> monsterModel4(nowMonstorUnit3 + n8 + n9 + 0x1fcd0);
                monsterModel4->charas[0].motionNo = stackInt3;
                monsterModel4->charas[0].motionFlags = 0;
                monsterModel4->charas[0].motionOverride = Float(-1.0f).bits;
                Member(CCharacter, motionOverride, uint32_t(w.nowMonstorUnit + n8 + n9 + 0x20930)) = stackFloat3.bits;
                i2++;
            }
        }
        if (a1 != 3)
            return 1;
        int n10 = n;
        int n11 = n10 + 8;
        Float stackFloat32 = GetStackFloat3(n10);
        if (n4)
            stackFloat32 *= 0.5f;
        int stackInt32 = GetStackInt3(n11);
        int n12 = currentUnit * 13584;
        Pointer<MonsterModel> monsterModel5(w.nowMonstorUnit + n12 + 0x1fcd0);
        monsterModel5->charas[0].motionNo = stackInt3;
        monsterModel5->charas[0].motionFlags = stackInt32;
        monsterModel5->charas[0].motionOverride = Float(-1.0f).bits;
        Member(MonsterModel, charas[0].motionOverride, uint32_t(w.nowMonstorUnit + n12 + 0x20930)) = stackFloat32.bits;
        Member(MonsterSlot, nextMotion, uint32_t(n3 + w.nowMonstorUnit + 0x1e4bc)) = stackInt3;
        Member(MonsterSlot, nextMotionFlags, uint32_t(n3 + w.nowMonstorUnit + 0x1e4be)) = stackInt32;
        Member(MonsterSlot, nextMotionOverride, uint32_t(n3 + w.nowMonstorUnit + 0x1e4c0)) = stackFloat32.bits;
        int i3 = 0;
        for (;;)
        {
            int nowMonstorUnit4 = w.nowMonstorUnit;
            if (i3 >= int16_t(Member(MonsterSlot, partCount, uint32_t(n3 + nowMonstorUnit4 + 0x1e484))))
                return 1;
            loopTurned();
            int n13 = (i3 + 1) * 4528;
            Pointer<MonsterModel> monsterModel6(nowMonstorUnit4 + n12 + n13 + 0x1fcd0);
            monsterModel6->charas[0].motionNo = stackInt3;
            monsterModel6->charas[0].motionFlags = stackInt32;
            monsterModel6->charas[0].motionOverride = Float(-1.0f).bits;
            Member(CCharacter, motionOverride, uint32_t(w.nowMonstorUnit + n12 + n13 + 0x20930)) = stackFloat32.bits;
            i3++;
        }
    }

    // int _SET_MOTION_CHANGE_STEP(RS_STACKDATA *, int): the monster script's SET_MOTION_CHANGE_STEP.
    DC_FUNCTION(0x1e57c0, "_SET_MOTION_CHANGE_STEP__FP12RS_STACKDATAi", int, _SET_MOTION_CHANGE_STEP, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        int n = currentUnit * 13584;
        Member(MonsterModel, charas[0].motionSpeed, uint32_t(n + w.nowMonstorUnit + 0x1ffc8)) = stackFloat3.bits;
        int i = 0;
        for (;;)
        {
            int nowMonstorUnit = w.nowMonstorUnit;
            int n2 = (currentUnit << 2) + currentUnit;
            if (i >= int16_t(Member(MonsterSlot, partCount, uint32_t(((n2 + (n2 << 2)) << 4) + nowMonstorUnit + 0x1e484))))
                return 1;
            loopTurned();
            *Pointer<uint32_t>(i * 4528 + (n + nowMonstorUnit) + 0x21178) = stackFloat3.bits;
            i++;
        }
    }

    // int _SET_MOTION_FRM(RS_STACKDATA *, int): the monster script's SET_MOTION_FRM.
    DC_FUNCTION(0x1e1cb0, "_SET_MOTION_FRM__FP12RS_STACKDATAi", int, _SET_MOTION_FRM, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        Member(MonsterModel, charas[0].motionFrame, uint32_t(currentUnit * 13584 + w.nowMonstorUnit + 0x1ffc0)) = stackFloat3.bits;
        return 1;
    }

    // int _SET_MOVE(RS_STACKDATA *, int): the monster script's SET_MOVE.
    DC_FUNCTION(0x1e27c0, "_SET_MOVE__FP12RS_STACKDATAi", int, _SET_MOVE, (int a0, int a1))
    {
        Frame<0x50> frame;
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        Pointer<MonsterModel> monsterModel(nowMonstorUnit.address + currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x40));
        int n = a0 + 8;
        Pointer<FVector>(frame + 0x30)->x = GetStackFloat3(a0).bits;
        int n2 = n + 8;
        Float stackFloat3 = GetStackFloat3(n);
        int n3 = frame + 0x34;
        Member(FVector, y, uint32_t(n3)) = stackFloat3.bits;
        Float stackFloat32 = GetStackFloat3(n2);
        int n4 = frame + 0x38;
        Member(FVector, z, uint32_t(n4)) = stackFloat32.bits;
        Pointer<FVector>(frame + 0x30)->x = (asFloat(Pointer<FVector>(frame + 0x30)->x) - asFloat(Pointer<FVector>(frame + 0x40)->x)).bits;
        Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) - asFloat(Member(FVector, y, frame + 0x44))).bits;
        Member(FVector, z, uint32_t(n4)) = (asFloat(Member(FVector, z, uint32_t(n4))) - asFloat(Member(FVector, z, frame + 0x48))).bits;
        Member(FVector, w, frame + 0x3c) = Float(1.0f).bits;
        int n5 = (currentUnit << 2) + currentUnit;
        int n6 = (n5 + (n5 << 2)) << 4;
        sceVu0Normalize(w.nowMonstorUnit + n6 + 0x1e430, frame + 0x30);
        Float stackFloat33 = GetStackFloat3(n2 + 8);
        int nowMonstorUnit2 = w.nowMonstorUnit;
        if (int(Member(MonsterSlot, timer14, uint32_t(n6 + nowMonstorUnit2 + 0x1e3e4))) > 0)
            stackFloat33 *= 0.5f;
        Member(MonsterSlot, move, uint32_t(n6 + nowMonstorUnit2 + 0x1e450)) = stackFloat33.bits;
        return 1;
    }

    // int _SET_MOVE_CANSEL(RS_STACKDATA *, int): the monster script's SET_MOVE_CANSEL.
    DC_FUNCTION(0x1e2a60, "_SET_MOVE_CANSEL__FP12RS_STACKDATAi", int, _SET_MOVE_CANSEL, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, move, uint32_t(((n + (n << 2)) << 4) + nowMonstorUnit.address + 0x1e450)) = 0;
        return 1;
    }

    // int _SET_MOV_COL(RS_STACKDATA *, int): the monster script's SET_MOV_COL.
    DC_FUNCTION(0x1e3840, "_SET_MOV_COL__FP12RS_STACKDATAi", int, _SET_MOV_COL, (int a0, int a1))
    {
        World &w = world();
        int stackString3 = GetStackString3(a0);
        Float stackFloat3 = GetStackFloat3(a0 + 8);
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int i = 0;
        int n;
        int n2;
        int frame;
        for (;;)
        {
            if (i >= 12)
                return 1;
            loopTurned();
            int nowMonstorUnit = w.nowMonstorUnit;
            n = ((((currentUnit << 2) + currentUnit) << 1) + currentUnit) << 5;
            n2 = i << 2;
            if (!Element(MoveCols, used, uint32_t(n2 + (n + nowMonstorUnit) + 0x5d970)))
            {
                frame = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(currentUnit * 13584 + nowMonstorUnit + 0x1fd8c)), stackString3);
                if (frame)
                    break;
                at_104698(0x29d070);
            }
            i++;
        }
        Element(MoveCols, used, uint32_t(n2 + (n + w.nowMonstorUnit) + 0x5d970)) = 1;
        Element(MoveCols, frame, uint32_t(n2 + (n + w.nowMonstorUnit) + 0x5d910)) = frame;
        Element(MoveCols, radius, uint32_t(n2 + (n + w.nowMonstorUnit) + 0x5d940)) = stackFloat3.bits;
        int n3 = n + w.nowMonstorUnit;
        Member(MoveCols, count, uint32_t(n3 + 0x5d9a0))++;
        return 1;
    }

    // int _SET_POSITION(RS_STACKDATA *, int): the monster script's SET_POSITION.
    DC_FUNCTION(0x1e2ae0, "_SET_POSITION__FP12RS_STACKDATAi", int, _SET_POSITION, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        int n2 = n + 8;
        Float stackFloat32 = GetStackFloat3(n);
        Float stackFloat33 = GetStackFloat3(n2);
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->setPositionXyz, int(monsterModel.address), n2, Float(stackFloat3), Float(stackFloat32), Float(stackFloat33));
        return 1;
    }

    // int _SET_REFERENCE(RS_STACKDATA *, int): the monster script's SET_REFERENCE.
    DC_FUNCTION(0x1e6570, "_SET_REFERENCE__FP12RS_STACKDATAi", int, _SET_REFERENCE, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        int stackString3 = GetStackString3(a0 + 8);
        if (!stackString3)
            return 1;
        int n = w.nowMonstorUnit + 0x1fd8c;
        int rootFrame = Member(MonsterModel, charas[0].rootFrame, uint32_t(n + currentUnit * 13584));
        int frame = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(n + stackInt3 * 13584)), stackString3);
        if (!frame)
            return 1;
        CFrame_SetReference(rootFrame, frame);
        return 1;
    }

    // int _SET_ROTATION(RS_STACKDATA *, int): the monster script's SET_ROTATION.
    DC_FUNCTION(0x1e1ee0, "_SET_ROTATION__FP12RS_STACKDATAi", int, _SET_ROTATION, (int a0, int a1))
    {
        Frame<0x60> frame;
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        int n2 = (currentUnit << 2) + currentUnit;
        int n3 = (n2 + (n2 << 2)) << 4;
        Member(MonsterSlot, lookAtX, uint32_t(n3 + w.nowMonstorUnit + 0x1e440)) = stackFloat3.bits;
        int n4 = n + 8;
        Float stackFloat32 = GetStackFloat3(n);
        Member(MonsterSlot, lookAtY, uint32_t(n3 + w.nowMonstorUnit + 0x1e444)) = stackFloat32.bits;
        int n5 = n4 + 8;
        Float stackFloat33 = GetStackFloat3(n4);
        Member(MonsterSlot, lookAtZ, uint32_t(n3 + w.nowMonstorUnit + 0x1e448)) = stackFloat33.bits;
        Float stackFloat34 = GetStackFloat3(n5);
        Member(MonsterSlot, rotation, uint32_t(n3 + w.nowMonstorUnit + 0x1e454)) = stackFloat34.bits;
        int nowMonstorUnit = w.nowMonstorUnit;
        if (asFloat(Member(MonsterSlot, rotation, uint32_t(n3 + nowMonstorUnit + 0x1e454))) >= 0.0f)
            return 1;
        int n6 = currentUnit * 13584;
        Pointer<MonsterModel> monsterModel(nowMonstorUnit + n6 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x30), n5);
        Pointer<MonsterModel> monsterModel2(w.nowMonstorUnit + n6 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel2->charas[0].vtable)->getRotationPtr, int(monsterModel2.address), int(frame + 0x40));
        sceVu0SubVector(frame + 0x50, w.nowMonstorUnit + n3 + 0x1e440, frame + 0x30);
        *Pointer<uint32_t>(frame + 0x44) = atan2f(asFloat(Pointer<FVector>(frame + 0x50)->x), asFloat(Member(FVector, z, frame + 0x58))).bits;
        Pointer<MonsterModel> monsterModel3(w.nowMonstorUnit + n6 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel3->charas[0].vtable)->setRotationPtr, int(monsterModel3.address), int(frame + 0x40));
        Member(MonsterSlot, rotation, uint32_t(n3 + w.nowMonstorUnit + 0x1e454)) = 0;
        return 1;
    }

    // int _SET_ROTATION_X(RS_STACKDATA *, int): the monster script's SET_ROTATION_X.
    DC_FUNCTION(0x1e5310, "_SET_ROTATION_X__FP12RS_STACKDATAi", int, _SET_ROTATION_X, (int a0, int a1))
    {
        Frame<0x60> frame;
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        int n2 = (currentUnit << 2) + currentUnit;
        int n3 = (n2 + (n2 << 2)) << 4;
        Member(MonsterSlot, lookAtX, uint32_t(n3 + w.nowMonstorUnit + 0x1e440)) = stackFloat3.bits;
        int n4 = n + 8;
        Float stackFloat32 = GetStackFloat3(n);
        Member(MonsterSlot, lookAtY, uint32_t(n3 + w.nowMonstorUnit + 0x1e444)) = stackFloat32.bits;
        Float stackFloat33 = GetStackFloat3(n4);
        Member(MonsterSlot, lookAtZ, uint32_t(n3 + w.nowMonstorUnit + 0x1e448)) = stackFloat33.bits;
        int n5 = currentUnit * 13584;
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + n5 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x30), n4);
        Pointer<MonsterModel> monsterModel2(w.nowMonstorUnit + n5 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel2->charas[0].vtable)->getRotationPtr, int(monsterModel2.address), int(frame + 0x40));
        sceVu0SubVector(frame + 0x50, w.nowMonstorUnit + n3 + 0x1e440, frame + 0x30);
        *Pointer<uint32_t>(frame + 0x40) = (-atan2f(asFloat(Member(FVector, y, frame + 0x54)), asFloat(Member(FVector, z, frame + 0x58)))).bits;
        Pointer<MonsterModel> monsterModel3(w.nowMonstorUnit + n5 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel3->charas[0].vtable)->setRotationPtr, int(monsterModel3.address), int(frame + 0x40));
        return 1;
    }

    // int _SET_ROT_CANSEL(RS_STACKDATA *, int): the monster script's SET_ROT_CANSEL.
    DC_FUNCTION(0x1e2aa0, "_SET_ROT_CANSEL__FP12RS_STACKDATAi", int, _SET_ROT_CANSEL, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, rotation, uint32_t(((n + (n << 2)) << 4) + nowMonstorUnit.address + 0x1e454)) = 0;
        return 1;
    }

    // int _SET_SHADOW_FLAG(RS_STACKDATA *, int): the monster script's SET_SHADOW_FLAG.
    DC_FUNCTION(0x1e6690, "_SET_SHADOW_FLAG__FP12RS_STACKDATAi", int, _SET_SHADOW_FLAG, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, shadowFlag, uint32_t(((n + (n << 2)) << 4) + w.nowMonstorUnit + 0x1e4a2)) = stackInt3;
        return 1;
    }

    // int _SET_SHOT(RS_STACKDATA *, int): the monster script's SET_SHOT.
    DC_FUNCTION(0x1e4120, "_SET_SHOT__FP12RS_STACKDATAi", int, _SET_SHOT, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        if (int16_t(Member(MonsterSlot, shot, uint32_t(((n + (n << 2)) << 4) + nowMonstorUnit.address + 0x1e47c))) == -1)
            return 1;
        int n2 = a0 + 8;
        int stackString3 = GetStackString3(a0);
        int n3 = n2 + 8;
        Float stackFloat3 = GetStackFloat3(n2);
        int n4 = ((currentUnit << 1) + currentUnit) << 4;
        Pointer<MonsterShot>(n4 + w.nowMonstorUnit + 0x5ff50)->offsetX = stackFloat3.bits;
        int n5 = n3 + 8;
        Float stackFloat32 = GetStackFloat3(n3);
        Member(MonsterShot, offsetY, uint32_t(n4 + w.nowMonstorUnit + 0x5ff54)) = stackFloat32.bits;
        int n6 = n5 + 8;
        Float stackFloat33 = GetStackFloat3(n5);
        Member(MonsterShot, offsetZ, uint32_t(n4 + w.nowMonstorUnit + 0x5ff58)) = stackFloat33.bits;
        Member(MonsterShot, offsetW, uint32_t(n4 + w.nowMonstorUnit + 0x5ff5c)) = 0x3f800000;
        int nowMonstorUnit2 = w.nowMonstorUnit;
        if (!Member(MonsterShot, state, uint32_t(n4 + nowMonstorUnit2 + 0x5ff74)))
        {
            int frame = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(currentUnit * 13584 + nowMonstorUnit2 + 0x1fd8c)), stackString3);
            if (!frame)
            {
                at_104698(0x29d0d0);
                return 1;
            }
            Member(MonsterShot, frame, uint32_t(n4 + w.nowMonstorUnit + 0x5ff70)) = frame;
            Member(MonsterShot, state, uint32_t(n4 + w.nowMonstorUnit + 0x5ff74)) = 1;
        }
        Member(MonsterShot, dmg, uint32_t(n4 + w.nowMonstorUnit + 0x5ff78)) = -1;
        if (a1 == 5)
        {
            int stackInt3 = GetStackInt3(n6);
            Member(MonsterShot, dmg, uint32_t(n4 + w.nowMonstorUnit + 0x5ff78)) = stackInt3;
        }
        return 1;
    }

    // int _SET_SHOT2(RS_STACKDATA *, int): the monster script's SET_SHOT2.
    DC_FUNCTION(0x1e4310, "_SET_SHOT2__FP12RS_STACKDATAi", int, _SET_SHOT2, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        if (int16_t(Member(MonsterSlot, shot2, uint32_t(((n + (n << 2)) << 4) + nowMonstorUnit.address + 0x1e47e))) == -1)
            return 1;
        at_104698(0x29d0e8);
        int n2 = a0 + 8;
        int stackString3 = GetStackString3(a0);
        int n3 = n2 + 8;
        Float stackFloat3 = GetStackFloat3(n2);
        int n4 = ((currentUnit << 1) + currentUnit) << 4;
        Pointer<MonsterShot>(n4 + w.nowMonstorUnit + 0x60250)->offsetX = stackFloat3.bits;
        int n5 = n3 + 8;
        Float stackFloat32 = GetStackFloat3(n3);
        Member(MonsterShot, offsetY, uint32_t(n4 + w.nowMonstorUnit + 0x60254)) = stackFloat32.bits;
        int n6 = n5 + 8;
        Float stackFloat33 = GetStackFloat3(n5);
        Member(MonsterShot, offsetZ, uint32_t(n4 + w.nowMonstorUnit + 0x60258)) = stackFloat33.bits;
        Member(MonsterShot, offsetW, uint32_t(n4 + w.nowMonstorUnit + 0x6025c)) = 0x3f800000;
        int nowMonstorUnit2 = w.nowMonstorUnit;
        if (!Member(MonsterShot, state, uint32_t(n4 + nowMonstorUnit2 + 0x60274)))
        {
            int frame = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(currentUnit * 13584 + nowMonstorUnit2 + 0x1fd8c)), stackString3);
            if (!frame)
            {
                at_104698(0x29d0d0);
                return 1;
            }
            Member(MonsterShot, frame, uint32_t(n4 + w.nowMonstorUnit + 0x60270)) = frame;
            Member(MonsterShot, state, uint32_t(n4 + w.nowMonstorUnit + 0x60274)) = 1;
        }
        Member(MonsterShot, dmg, uint32_t(n4 + w.nowMonstorUnit + 0x60278)) = -1;
        if (a1 == 5)
        {
            int stackInt3 = GetStackInt3(n6);
            Member(MonsterShot, dmg, uint32_t(n4 + w.nowMonstorUnit + 0x60278)) = stackInt3;
        }
        return 1;
    }

    // int _SET_SND_FRM(RS_STACKDATA *, int): the monster script's SET_SND_FRM.
    DC_FUNCTION(0x1e4520, "_SET_SND_FRM__FP12RS_STACKDATAi", int, _SET_SND_FRM, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit;
        int currentUnit, n, i, n2, n3, n4, n5, stackInt3;
        Float stackFloat3, stackFloat32;
        nowMonstorUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit);
        currentUnit = nowMonstorUnit->currentUnit;
        n = -1;
        i = 0;
        for (;;)
        {
            if (i >= 16)
                goto L1;
            loopTurned();
            n2 = (i << 2) + ((((currentUnit << 4) + currentUnit) << 4) + nowMonstorUnit.address);
            if (Element(MonsterSounds, frameSe, uint32_t(n2 + 0x5eed0)) == 0xffffffff)
                break;
            i++;
        }
        if (!Element(MonsterSounds, frameWait, uint32_t(n2 + 0x5ef10)))
            n = i;
    L1:
        if (n == -1)
            return 1;
        n3 = a0 + 8;
        stackFloat3 = GetStackFloat3(a0);
        n4 = ((currentUnit << 4) + currentUnit) << 4;
        n5 = n << 2;
        Element(MonsterSounds, frameFrom, uint32_t(n5 + (n4 + w.nowMonstorUnit) + 0x5ee50)) = stackFloat3.bits;
        stackFloat32 = GetStackFloat3(n3);
        Element(MonsterSounds, frameTo, uint32_t(n5 + (n4 + w.nowMonstorUnit) + 0x5ee90)) = stackFloat32.bits;
        stackInt3 = GetStackInt3(n3 + 8);
        Element(MonsterSounds, frameSe, uint32_t(n5 + (n4 + w.nowMonstorUnit) + 0x5eed0)) = stackInt3;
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
        int n2 = (stackInt33 << 2) + stackInt33;
        Element(MonsterSlot, halves02A, uint32_t((stackInt3 << 1) + (((n2 + (n2 << 2)) << 4) + world().nowMonstorUnit) + 0x1e3fa)) = stackInt32;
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
            CCharacter_TexAnimeOn(w.nowMonstorUnit + stackInt33 * 13584 + 0x1fcd0, stackInt3);
            at_104698(0x29d0f8);
        }
        else
        {
            CCharacter_TexAnimeOff(w.nowMonstorUnit + stackInt33 * 13584 + 0x1fcd0, stackInt3);
            at_104698(0x29d108);
        }
        return 1;
    }

    // int _STATUS_CHK_ALPHA(RS_STACKDATA *, int): the monster script's STATUS_CHK_ALPHA.
    DC_FUNCTION(0x1e2d20, "_STATUS_CHK_ALPHA__FP12RS_STACKDATAi", int, _STATUS_CHK_ALPHA, (int a0, int a1))
    {
        World &w = world();
        int n = a0;
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int n2 = 0;
        int stackInt3 = 0;
        if (a1 == 2)
        {
            n = a0 + 8;
            stackInt3 = GetStackInt3(a0);
        }
        if (!stackInt3)
        {
            int n3 = (currentUnit << 2) + currentUnit;
            if (asFloat(Member(MonsterSlot, alphaNow, uint32_t(((n3 + (n3 << 2)) << 4) + w.nowMonstorUnit + 0x1e4f0))) <= 0.0f)
                n2 = 1;
        }
        else
        {
            int n4 = (currentUnit << 2) + currentUnit;
            if (asFloat(Member(MonsterSlot, alphaNow, uint32_t(((n4 + (n4 << 2)) << 4) + w.nowMonstorUnit + 0x1e4f0))) >= 128.0f)
                n2 = 1;
        }
        SetStack5(n, n2);
        return 1;
    }

    // int _STATUS_GET_DMG_ID(RS_STACKDATA *, int): the monster script's STATUS_GET_DMG_ID.
    DC_FUNCTION(0x1e3600, "_STATUS_GET_DMG_ID__FP12RS_STACKDATAi", int, _STATUS_GET_DMG_ID, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        SetStack5(a0, Member(MonsterSlot, dmgId, uint32_t(((n + (n << 2)) << 4) + nowMonstorUnit.address + 0x1e494)));
        return 1;
    }

    // int _STATUS_GET_HEIGHT(RS_STACKDATA *, int): the monster script's STATUS_GET_HEIGHT.
    DC_FUNCTION(0x1e30f0, "_STATUS_GET_HEIGHT__FP12RS_STACKDATAi", int, _STATUS_GET_HEIGHT, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        SetStack6(a0, asFloat(Member(MonsterSlot, height, uint32_t(((n + (n << 2)) << 4) + nowMonstorUnit.address + 0x1e488))));
        return 1;
    }

    // int _STATUS_GET_HITDMG_VOL(RS_STACKDATA *, int): the monster script's STATUS_GET_HITDMG_VOL.
    DC_FUNCTION(0x1e3560, "_STATUS_GET_HITDMG_VOL__FP12RS_STACKDATAi", int, _STATUS_GET_HITDMG_VOL, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        SetStack5(a0, Member(MonsterSlot, hitDmgVol, uint32_t(((n + (n << 2)) << 4) + nowMonstorUnit.address + 0x1e490)));
        return 1;
    }

    // int _STATUS_GET_LIFE_RATE(RS_STACKDATA *, int): the monster script's STATUS_GET_LIFE_RATE.
    DC_FUNCTION(0x1e2f50, "_STATUS_GET_LIFE_RATE__FP12RS_STACKDATAi", int, _STATUS_GET_LIFE_RATE, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        int n2 = ((n + (n << 2)) << 4) + nowMonstorUnit.address;
        SetStack6(a0, 100.0f * (Float(int(Member(MonsterSlot, life, uint32_t(n2 + 0x1e3f4)))) / Float(int(Member(MonsterSlot, maxLife, uint32_t(n2 + 0x1e3f0))))));
        return 1;
    }

    // int _STATUS_GET_MOTION_ID(RS_STACKDATA *, int): the monster script's STATUS_GET_MOTION_ID.
    DC_FUNCTION(0x1e35b0, "_STATUS_GET_MOTION_ID__FP12RS_STACKDATAi", int, _STATUS_GET_MOTION_ID, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        SetStack5(a0, Member(MonsterModel, charas[0].motionNo, uint32_t(nowMonstorUnit->currentUnit * 13584 + nowMonstorUnit.address + 0x20938)));
        return 1;
    }

    // int _STATUS_SET_ALPHA(RS_STACKDATA *, int): the monster script's STATUS_SET_ALPHA.
    DC_FUNCTION(0x1e2c60, "_STATUS_SET_ALPHA__FP12RS_STACKDATAi", int, _STATUS_SET_ALPHA, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int n = a0 + 8;
        Float stackFloat3 = GetStackFloat3(a0);
        int n2 = (currentUnit << 2) + currentUnit;
        int n3 = (n2 + (n2 << 2)) << 4;
        Member(MonsterSlot, alpha, uint32_t(n3 + w.nowMonstorUnit + 0x1e4f4)) = stackFloat3.bits;
        if (a1 != 2)
        {
            Member(MonsterSlot, alphaWait, uint32_t(n3 + w.nowMonstorUnit + 0x1e4f8)) = 0;
            return 1;
        }
        Float f = Float(GetStackInt3(n));
        Member(MonsterSlot, alpha, uint32_t(n3 + w.nowMonstorUnit + 0x1e4f4)) = f.bits;
        return 1;
    }

    // int _STATUS_SET_CLIPLEVEL(RS_STACKDATA *, int): the monster script's STATUS_SET_CLIPLEVEL.
    DC_FUNCTION(0x1e3500, "_STATUS_SET_CLIPLEVEL__FP12RS_STACKDATAi", int, _STATUS_SET_CLIPLEVEL, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, clipLevel, uint32_t(((n + (n << 2)) << 4) + w.nowMonstorUnit + 0x1e474)) = stackFloat3.bits;
        return 1;
    }

    // int _STATUS_SET_COL_OFF(RS_STACKDATA *, int): the monster script's STATUS_SET_COL_OFF.
    DC_FUNCTION(0x1e2ef0, "_STATUS_SET_COL_OFF__FP12RS_STACKDATAi", int, _STATUS_SET_COL_OFF, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, colOff, uint32_t(((n + (n << 2)) << 4) + w.nowMonstorUnit + 0x1e478)) = stackInt3;
        return 1;
    }

    // int _STATUS_SET_DEAD(RS_STACKDATA *, int): the monster script's STATUS_SET_DEAD.
    DC_FUNCTION(0x1e2e30, "_STATUS_SET_DEAD__FP12RS_STACKDATAi", int, _STATUS_SET_DEAD, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        Pointer<MonsterSlot>(((n + (n << 2)) << 4) + nowMonstorUnit.address + 0x1e3d0)->state = -1;
        Pointer<CMonstorUnit> nowMonstorUnit2(w.nowMonstorUnit);
        nowMonstorUnit2->liveCount--;
        return 1;
    }

    // int _STATUS_SET_EVENT(RS_STACKDATA *, int): the monster script's STATUS_SET_EVENT.
    DC_FUNCTION(0x1e2e80, "_STATUS_SET_EVENT__FP12RS_STACKDATAi", int, _STATUS_SET_EVENT, (int a0, int a1))
    {
        int stackInt3 = GetStackInt3(a0);
        Pointer<CMonstorUnit>(world().nowMonstorUnit)->pendingEvent = stackInt3;
        return 1;
    }

    // int _STATUS_SET_FALL(RS_STACKDATA *, int): the monster script's STATUS_SET_FALL.
    DC_FUNCTION(0x1e2b70, "_STATUS_SET_FALL__FP12RS_STACKDATAi", int, _STATUS_SET_FALL, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, fall, uint32_t(((n + (n << 2)) << 4) + w.nowMonstorUnit + 0x1e458)) = stackInt3;
        return 1;
    }

    // int _STATUS_SET_LIFE(RS_STACKDATA *, int): the monster script's STATUS_SET_LIFE.
    DC_FUNCTION(0x1e5a90, "_STATUS_SET_LIFE__FP12RS_STACKDATAi", int, _STATUS_SET_LIFE, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        int n = (currentUnit << 2) + currentUnit;
        int n2 = (n + (n << 2)) << 4;
        int nowMonstorUnit = w.nowMonstorUnit;
        Member(MonsterSlot, life, uint32_t(n2 + nowMonstorUnit + 0x1e3f4)) = fptosi(Float(int(Member(MonsterSlot, maxLife, uint32_t(n2 + nowMonstorUnit + 0x1e3f0)))) * stackFloat3);
        return 1;
    }

    // int _STATUS_SET_LOCKON_DIST(RS_STACKDATA *, int): the monster script's STATUS_SET_LOCKON_DIST.
    DC_FUNCTION(0x1e3650, "_STATUS_SET_LOCKON_DIST__FP12RS_STACKDATAi", int, _STATUS_SET_LOCKON_DIST, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, lockOnDist, uint32_t(((n + (n << 2)) << 4) + w.nowMonstorUnit + 0x1e4e8)) = stackFloat3.bits;
        return 1;
    }

    // int _STATUS_SET_LOCKON_TRG(RS_STACKDATA *, int): the monster script's STATUS_SET_LOCKON_TRG.
    DC_FUNCTION(0x1e3710, "_STATUS_SET_LOCKON_TRG__FP12RS_STACKDATAi", int, _STATUS_SET_LOCKON_TRG, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        Float stackFloat3 = 1.0f;
        Float stackFloat32 = 1.0f;
        int n = a0 + 8;
        int stackString3 = GetStackString3(a0);
        if (a1 == 3)
        {
            stackFloat3 = GetStackFloat3(n);
            stackFloat32 = GetStackFloat3(n + 8);
        }
        int frame = CFrame_SearchFrame(Member(MonsterModel, charas[0].rootFrame, uint32_t(currentUnit * 13584 + w.nowMonstorUnit + 0x1fd8c)), stackString3);
        if (!frame)
            at_104698(0x29d050);
        else
        {
            int n2 = (currentUnit << 2) + currentUnit;
            int n3 = (n2 + (n2 << 2)) << 4;
            Member(MonsterSlot, lockOnTrg, uint32_t(n3 + w.nowMonstorUnit + 0x1e4cc)) = frame;
            Member(MonsterSlot, lockOnWidth, uint32_t(n3 + w.nowMonstorUnit + 0x1e4e0)) = stackFloat3.bits;
            Member(MonsterSlot, lockOnHeight, uint32_t(n3 + w.nowMonstorUnit + 0x1e4e4)) = stackFloat32.bits;
        }
        return 1;
    }

    // int _STATUS_SET_MUTEKI(RS_STACKDATA *, int): the monster script's STATUS_SET_MUTEKI.
    DC_FUNCTION(0x1e2bd0, "_STATUS_SET_MUTEKI__FP12RS_STACKDATAi", int, _STATUS_SET_MUTEKI, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        int stackInt3 = GetStackInt3(a0);
        int nowMonstorUnit = w.nowMonstorUnit;
        int n = (currentUnit << 2) + currentUnit;
        int n2 = (n + (n << 2)) << 4;
        int n3 = n2 + nowMonstorUnit;
        if (int(Member(MonsterSlot, life, uint32_t(n3 + 0x1e3f4))) > 0 && Member(MonsterSlot, wordE4, uint32_t(n3 + 0x1e4b4)))
            stackInt3 = 0;
        Member(MonsterSlot, muteki, uint32_t(n2 + nowMonstorUnit + 0x1e468)) = stackInt3;
        return 1;
    }

    // int _STATUS_SET_PALLET(RS_STACKDATA *, int): the monster script's STATUS_SET_PALLET.
    DC_FUNCTION(0x1e3320, "_STATUS_SET_PALLET__FP12RS_STACKDATAi", int, _STATUS_SET_PALLET, (int a0, int a1))
    {
        World &w = world();
        int n = a0;
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        if (a1 == 5)
        {
            int n2 = a0 + 8;
            Float stackFloat3 = GetStackFloat3(a0);
            int n3 = (currentUnit << 2) + currentUnit;
            int n4 = (n3 + (n3 << 2)) << 4;
            Member(MonsterSlot, flashR, uint32_t(n4 + w.nowMonstorUnit + 0x1e500)) = stackFloat3.bits;
            int n5 = n2 + 8;
            Float stackFloat32 = GetStackFloat3(n2);
            Member(MonsterSlot, flashG, uint32_t(n4 + w.nowMonstorUnit + 0x1e504)) = stackFloat32.bits;
            n = n5 + 8;
            Float stackFloat33 = GetStackFloat3(n5);
            Member(MonsterSlot, flashB, uint32_t(n4 + w.nowMonstorUnit + 0x1e508)) = stackFloat33.bits;
        }
        else
        {
            int n6 = (currentUnit << 2) + currentUnit;
            int n7 = (n6 + (n6 << 2)) << 4;
            int n8 = n7 + nowMonstorUnit.address;
            int wordC8 = Member(MonsterSlot, wordC8, uint32_t(n8 + 0x1e498));
            int n9 = ((wordC8 << 1) + wordC8) << 2;
            Member(MonsterSlot, flashR, uint32_t(n8 + 0x1e500)) = Float(int(Pointer<StatusPallet>(n9 + 0x291850)->red)).bits;
            Member(MonsterSlot, flashG, uint32_t(n7 + w.nowMonstorUnit + 0x1e504)) = Float(int(Member(StatusPallet, green, uint32_t(n9 + 0x291854)))).bits;
            Member(MonsterSlot, flashB, uint32_t(n7 + w.nowMonstorUnit + 0x1e508)) = Float(int(Member(StatusPallet, blue, uint32_t(n9 + 0x291858)))).bits;
        }
        int n10 = n;
        int stackInt3 = GetStackInt3(n10);
        int n11 = (currentUnit << 2) + currentUnit;
        int n12 = (n11 + (n11 << 2)) << 4;
        Member(MonsterSlot, pallet, uint32_t(n12 + w.nowMonstorUnit + 0x1e534)) = stackInt3;
        Float stackFloat34 = GetStackFloat3(n10 + 8);
        Member(MonsterSlot, pulseStep, uint32_t(n12 + w.nowMonstorUnit + 0x1e538)) = stackFloat34.bits;
        Member(MonsterSlot, pulse, uint32_t(n12 + w.nowMonstorUnit + 0x1e53c)) = 0;
        return 1;
    }

    // int _STATUS_SET_SHADOW_LEN(RS_STACKDATA *, int): the monster script's STATUS_SET_SHADOW_LEN.
    DC_FUNCTION(0x1e36b0, "_STATUS_SET_SHADOW_LEN__FP12RS_STACKDATAi", int, _STATUS_SET_SHADOW_LEN, (int a0, int a1))
    {
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        Float stackFloat3 = GetStackFloat3(a0);
        int n = (currentUnit << 2) + currentUnit;
        Member(MonsterSlot, shadowLen, uint32_t(((n + (n << 2)) << 4) + w.nowMonstorUnit + 0x1e49c)) = stackFloat3.bits;
        return 1;
    }

    // int _STOP_LOOP_SND(RS_STACKDATA *, int): the monster script's STOP_LOOP_SND.
    DC_FUNCTION(0x1e4740, "_STOP_LOOP_SND__FP12RS_STACKDATAi", int, _STOP_LOOP_SND, (int a0, int a1))
    {
        World &w = world();
        Pointer<CMonstorUnit> nowMonstorUnit(w.nowMonstorUnit);
        int currentUnit = nowMonstorUnit->currentUnit;
        int n = (((currentUnit << 4) + currentUnit) << 4) + nowMonstorUnit.address + 0x5ef5c;
        int loopSe = Member(MonsterSounds, loopSe, uint32_t(n));
        if (loopSe == -1)
            return 1;
        Member(MonsterSounds, loopSe, uint32_t(n)) = -1;
        SndSeStop(loopSe, currentUnit << 1);
        return 1;
    }

    // _STATUS_GET_USER_VECTOR(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, getCharacterVector,
    // sceVu0Normalize, SetStack.
    DC_FUNCTION(0x1e2fe0, "_STATUS_GET_USER_VECTOR__FP12RS_STACKDATAi", int, _STATUS_GET_USER_VECTOR, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0;
        int stackInt3 = 0;
        if (a1 == 4)
        {
            n = a0 + 8;
            stackInt3 = GetStackInt3(a0);
        }
        int n2 = n;
        int n3 = n2 + 8;
        Float stackFloat3 = GetStackFloat3(n2);
        Float f = 0.0f + asFloat(*Pointer<uint32_t>(0x2a1968)) * stackFloat3;
        if (f > asFloat(*Pointer<uint32_t>(0x2a18a0)))
            f -= asFloat(*Pointer<uint32_t>(0x2a1970));
        if (f < asFloat(*Pointer<uint32_t>(0x2a1974)))
            f += asFloat(*Pointer<uint32_t>(0x2a1978));
        getCharacterVector(frame + 0x30, f);
        if (stackInt3)
        {
            int n4 = frame + 0x30;
            sceVu0Normalize(n4, n4);
        }
        int n5 = n3 + 8;
        SetStack6(n3, asFloat(Pointer<FVector>(frame + 0x30)->x));
        SetStack6(n5, asFloat(Member(FVector, y, frame + 0x34)));
        SetStack6(n5 + 8, asFloat(Member(FVector, z, frame + 0x38)));
        return 1;
    }

    // _GET_RAND(RS_STACKDATA *, int): it calls GetStackInt, rand, fptosi, SetStack.
    DC_FUNCTION(0x1e3140, "_GET_RAND__FP12RS_STACKDATAi", int, _GET_RAND, (int a0, int a1))
    {
        int stackInt3 = GetStackInt3(a0);
        SetStack5(a0 + 8, fptosi(Float(stackInt3) * Float(at_1046f8()) / 2.1474836e+09f));
        return 1;
    }

    // _GET_RANDF(RS_STACKDATA *, int): it calls GetStackFloat, rand, fptosi, SetStack.
    DC_FUNCTION(0x1e31d0, "_GET_RANDF__FP12RS_STACKDATAi", int, _GET_RANDF, (int a0, int a1))
    {
        Float stackFloat3 = GetStackFloat3(a0);
        SetStack6(a0 + 8, Float(fptosi(stackFloat3 * Float(at_1046f8()) / 2.1474836e+09f)));
        return 1;
    }

    // _SIN_DEG(RS_STACKDATA *, int): it calls GetStackFloat, sinf, SetStack.
    DC_FUNCTION(0x1e3260, "_SIN_DEG__FP12RS_STACKDATAi", int, _SIN_DEG, (int a0, int a1))
    {
        Float stackFloat3 = GetStackFloat3(a0);
        SetStack6(a0 + 8, sinf(asFloat(*Pointer<uint32_t>(0x2a1968)) * stackFloat3));
        return 1;
    }

    // _COS_DEG(RS_STACKDATA *, int): it calls GetStackFloat, cosf, SetStack.
    DC_FUNCTION(0x1e32c0, "_COS_DEG__FP12RS_STACKDATAi", int, _COS_DEG, (int a0, int a1))
    {
        Float stackFloat3 = GetStackFloat3(a0);
        SetStack6(a0 + 8, cosf(asFloat(*Pointer<uint32_t>(0x2a1968)) * stackFloat3));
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
        Element(BtScriptGlobals, globals, uint32_t((stackInt3 << 2) + 0x1d8fc80)) = GetStackInt3(a0 + 8);
        return 1;
    }

    // _GET_GLOBAL_INT(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x1e51f0, "_GET_GLOBAL_INT__FP12RS_STACKDATAi", int, _GET_GLOBAL_INT, (int a0, int a1))
    {
        Pointer<BtScriptGlobals> btScriptGlobals((GetStackInt3(a0) << 2) + 0x1d8fc80);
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
        SetStack6(a0, asFloat(btActStatus().scriptVecX));
        SetStack6(n, asFloat(btActStatus().scriptVecY));
        SetStack6(n + 8, asFloat(btActStatus().scriptVecZ));
        return 1;
    }

    // BtSetEventExtendTable(): it calls printf.
    DC_FUNCTION(0x1e67a0, "BtSetEventExtendTable__Fv", void, BtSetEventExtendTable, ())
    {
        int i, i2, n, func2, i3, no;
        for (i = 0; turn(i < 256); i++)
            Element(BtScriptGlobals, extFuncs, uint32_t((i << 2) + 0x1d8fcb0)) = 0;
        i2 = 0;
        while (turn(true))
        {
            n = i2 << 3;
            func2 = Pointer<BtExtendFunc>(n + 0x2918a0)->func;
            if (!func2)
                return;
            for (i3 = 0; turn(i3 < i2); i3++)
            {
                if (Member(BtExtendFunc, no, uint32_t(n + 0x2918a4)) == Member(BtExtendFunc, no, uint32_t((i3 << 3) + 0x2918a4)))
                    goto L1;
            }
            no = Member(BtExtendFunc, no, uint32_t(n + 0x2918a4));
            if (no >= 0 && no < 256)
                Element(BtScriptGlobals, extFuncs, uint32_t((no << 2) + 0x1d8fcb0)) = func2;
            else
                at_104698(0x29d140);
            i2++;
        }
    L1:
        at_104698(0x29d120);
        while (turn(true))
        {
        }
    }

    // BtSetEventScript(CRunScript *, char *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, CRunScript::load,
    // CRunScript::ext_func.
    DC_ROUTINE(0x1e66f0, "BtSetEventScript__FP10CRunScriptPcP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1e6724: goto L1e6724;
        case 0x1e6738: goto L1e6738;
        case 0x1e6758: goto L1e6758;
        case 0x1e6770: goto L1e6770;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[4] = r[17];
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x1278a0, 0x1e6724)) // CDataAlloc2_1_::Alloc
            return;
    L1e6724:
        r[16] = r[2];
        r[4] = r[17];
        r[5].ud[0] = 0x180;
        if (call.callGuest(8, 0x1278a0, 0x1e6738)) // CDataAlloc2_1_::Alloc
            return;
    L1e6738:
        r[4] = r[19];
        r[5] = r[18];
        r[6] = r[16];
        r[7].ud[0] = 0x80;
        r[8] = r[2];
        r[9].ud[0] = 0x200;
        if (call.callGuest(8, 0x23ddc0, 0x1e6758)) // CRunScript::load
            return;
    L1e6758:
        r[4] = r[19];
        r[2].ud[0] = 0x1d90000;
        r[5].ud[0] = 0x1d8fcb0;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x23de30, 0x1e6770)) // CRunScript::ext_func
            return;
    L1e6770:
        r[2].ud[0] = 1;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1e66f0, 0x1e6724, 0x1e6738, 0x1e6758, 0x1e6770);
}
