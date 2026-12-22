// The monsters' units (CMonstorUnit): the lock-on cursor drawn over the monster locked on (world.h: dunLockOnFrame).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CMonstorUnit::DrawMonstorCursor(): the lock-on cursor over this monster when it is the one locked.
    DC_FUNCTION(0x1d9210, "DrawMonstorCursor__12CMonstorUnitFv", void, CMonstorUnit_DrawMonstorCursor, (int self))
    {
        Frame<0x50> frame;
        World &w = world();
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = (i << 2) + i;
            if (Member(MonsterSlot, woken, uint32_t(((n + (n << 2)) << 4) + self + 0x1e4b8)))
            {
                int n2 = i * 13584;
                Pointer<MonsterModel> monsterModel(self + n2 + 0x1fcd0);
                callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x40));
                *Pointer<uint32_t>(frame + 0x44) = (asFloat(*Pointer<uint32_t>(frame + 0x44)) + asFloat(Member(MonsterModel, charas[0].shopTalkScale, uint32_t(n2 + self + 0x1fd84)))).bits;
                CFrame_SetPosition(w.dunLockOnFrame, frame + 0x40);
                MGDraw(w.dunLockOnFrame);
            }
            i++;
        }
    }

    // void CMonstorUnit::SetKey(): the monsters' keys (their AI's moves) set.
    DC_FUNCTION(0x1d7c80, "SetKey__12CMonstorUnitFv", void, CMonstorUnit_SetKey, (Pointer<CMonstorUnit> self))
    {
        Frame<0x90> frame;
        World &w = world();
        int i = 0;
        int n = frame + 0x80;
        Float choice2 = asFloat(keyChoices().choice2);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2917f0);
        *Pointer<uint32_t>(n + 8) = choice2.bits;
        if (self->uraDungeon)
            return;
        int dunNumber = w.dunNumber;
        if (dunNumber == 2 && int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) == 16)
            return;
        int i2 = 1;
        if (dunNumber == 1)
            i2 = 3;
        if (int(self->liveCount) < 2)
            return;
        int i3 = 0;
        int n4;
        for (;;)
        {
            int at_1046f82 = at_1046f8();
            int liveCount = self->liveCount;
            int fptosi2 = fptosi(Float(liveCount) * Float(at_1046f82) / 2.1474836e+09f);
            if (fptosi2 < 0 || fptosi2 >= liveCount)
                fptosi2 = 0;
            int n2 = (fptosi2 << 2) + fptosi2;
            int n3 = (n2 + (n2 << 2)) << 4;
            if (Pointer<MonsterSlot>(n3 + self.address + 0x1e3d0)->state != 0xffffffff)
            {
                int dunNumber2 = w.dunNumber;
                if (uint32_t(dunNumber2) < 7)
                {
                    jumpTable();
                    switch (dunNumber2)
                    {
                    case 0:
                        n4 = 195;
                        break;
                    case 1:
                        n4 = *Pointer<uint32_t>((i << 2) + (frame + 0) + 128);
                        break;
                    case 2:
                        n4 = 201;
                        break;
                    case 3:
                        n4 = 202;
                        break;
                    case 4:
                        n4 = 203;
                        break;
                    case 5:
                        n4 = 204;
                        break;
                    default:
                        n4 = 206;
                        break;
                    }
                }
                else
                    n4 = -1;
                int n5 = n3 + self.address;
                int n6 = n5 + 0x1e470;
                if (int16_t(Member(MonsterSlot, dropItem2, uint32_t(n6))) == -1 && Member(MonsterSlot, half0DA, uint32_t(n5 + 0x1e4aa)))
                {
                    CDngStatusData_SearchItemIndexNo(w.dunStatus, n4);
                    at_104698(0x29cf10);
                    if (CDngStatusData_SearchItemIndexNo(w.dunStatus, n4) < 0 && !CRandomItem_CheckItemNo(w.dunRandomItem, n4))
                        Member(MonsterSlot, dropItem2, uint32_t(n6)) = n4;
                    i++;
                    i2--;
                    if (i2 <= 0)
                        return;
                }
                i3++;
                if (i3 < 9999)
                    loopTurned();
                else
                {
                    Member(MonsterSlot, half0DA, uint32_t(n3 + self.address + 0x1e4aa)) = 1;
                    loopTurned();
                }
            }
            else
                loopTurned();
        }
    }

    // void CMonstorUnit::SetupBaseModel(int, int, int, CDataAlloc2<1> *): a monster's base model set up.
    DC_ROUTINE(0x1dfe90, "SetupBaseModel__12CMonstorUnitFiiiP14CDataAlloc2<1>", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dfef8: goto L1dfef8;
        case 0x1dff18: goto L1dff18;
        case 0x1dff2c: goto L1dff2c;
        case 0x1dff34: goto L1dff34;
        case 0x1dff5c: goto L1dff5c;
        case 0x1dff90: goto L1dff90;
        case 0x1dffb0: goto L1dffb0;
        case 0x1dffc0: goto L1dffc0;
        case 0x1e0000: goto L1e0000;
        case 0x1e0014: goto L1e0014;
        case 0x1e001c: goto L1e001c;
        case 0x1e0054: goto L1e0054;
        case 0x1e0080: goto L1e0080;
        case 0x1e0090: goto L1e0090;
        case 0x1dffcc: goto L1dffcc;
        case 0x1e00b8: goto L1e00b8;
        case 0x1e00cc: goto L1e00cc;
        case 0x1e00d4: goto L1e00d4;
        case 0x1e011c: goto L1e011c;
        case 0x1e0130: goto L1e0130;
        case 0x1e0164: goto L1e0164;
        case 0x1e01b8: goto L1e01b8;
        case 0x1e01d4: goto L1e01d4;
        case 0x1e022c: goto L1e022c;
        case 0x1e0248: goto L1e0248;
        default: break;
        }
        call.open(0x150, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[22] = r[7];
        r[17] = r[8];
        r[3].ud[0] = sx(((((r[6].uw[0] << 2) + r[6].uw[0]) << 3) - r[6].uw[0]) << 2);
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = 0x27fb00;
        r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x127d40, 0x1dfef8)) // C::__ct
            return;
    L1dfef8:
        DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0xec) = static_cast<uint8_t>(1);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29cfc0;
        r[6] = r[20];
        if (call.callGuest(8, 0x105058, 0x1dff18)) // sprintf
            return;
    L1dff18:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1dff2c)) // LoadFile
            return;
    L1dff2c:
        if (call.callGuest(8, 0x153f70, 0x1dff34)) // wait_now_loading_vsync
            return;
    L1dff34:
        r[2].ud[0] = 0x3510;
        r[16].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
        r[23].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
        r[21].ud[0] = sx(r[23].uw[0] + 0xa0);
        r[4] = r[21];
        r[2].ud[0] = 0x1d90000;
        r[5].ud[0] = 0x1d88c80;
        r[6].ud[0] = 0x140;
        if (call.callGuest(8, 0x137ff0, 0x1dff5c)) // CCharacter::InitializeTexAnime
            return;
    L1dff5c:
        r[4] = r[21];
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = 0x29cfd8;
        r[7] = r[17];
        r[8].ud[0] = 0x2a;
        r[9] = r[17];
        r[10].ud[0] = 1;
        r[11] = {};
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData3, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[21].uw[0]) + 0xc0));
        if (call.callGuest(8, r[25].uw[0], 0x1dff90))
            return;
    L1dff90:
        r[2] = r[23];
        r[21].ud[0] = sx(r[2].uw[0] + 0x15c);
        r[4].ud[0] = sx(DC_MEMBER(MonsterModel, charas[0].rootFrame, call.ram, r[2].uw[0] + 0x15c));
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dffb0)) // C::SetAttr
            return;
    L1dffb0:
        r[4].ud[0] = sx(DC_MEMBER(MonsterModel, charas[0].rootFrame, call.ram, r[21].uw[0]));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dffc0)) // SetFrameAttr
            return;
    L1dffc0:
        r[21] = {};
        goto L1e0094;
        for (;;)
        {
        L1dffcc:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, ((r[21].uw[0] << 4) + r[20].uw[0]) + 0x10)));
            if (r[2].ud[0] != 0)
            {
                r[6].ud[0] = sx(r[20].uw[0] + ((r[21].uw[0] + 0x1) << 4));
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29cfc0;
                if (call.callGuest(8, 0x105058, 0x1e0000)) // sprintf
                    return;
            L1e0000:
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(world().readBuffer);
                r[6] = {};
                if (call.callGuest(8, 0x13f360, 0x1e0014)) // LoadFile
                    return;
            L1e0014:
                if (call.callGuest(8, 0x153f70, 0x1e001c)) // wait_now_loading_vsync
                    return;
            L1e001c:
                r[3].ud[0] = sx(r[21].uw[0] + 0x1);
                r[2].ud[0] = 0x11b0;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[3].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0xa0);
                r[5].ud[0] = sx(world().readBuffer);
                r[2].ud[0] = 0x2a0000;
                r[6].ud[0] = 0x29cfd8;
                r[7] = r[17];
                r[8] = r[17];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[3].uw[0] + 0x140) + 0xb4));
                if (call.callGuest(8, r[25].uw[0], 0x1e0054))
                    return;
            L1e0054:
                r[3].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
                r[2].ud[0] = 0x11b0;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[30].ud[0] = sx(r[2].uw[0] + 0x130c);
                r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0] + 0x130c));
                r[5].ud[0] = sx(call.sp() + 0xe0);
                r[6].ud[0] = 1;
                r[7].ud[0] = 0x40;
                if (call.callGuest(8, 0x128b50, 0x1e0080)) // C::SetAttr
                    return;
            L1e0080:
                r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[30].uw[0]));
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x125ef0, 0x1e0090)) // SetFrameAttr
                    return;
            }
        L1e0090:
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        L1e0094:
            r[2].ud[0] = sd(r[21].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dffcc))
                return;
        }
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29cff0;
        r[6].ud[0] = sx(r[20].uw[0] + 0x40);
        if (call.callGuest(8, 0x105058, 0x1e00b8)) // sprintf
            return;
    L1e00b8:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(world().readBuffer);
        r[6].ud[0] = sx(call.sp() + 0x14c);
        if (call.callGuest(8, 0x13f360, 0x1e00cc)) // LoadFile
            return;
    L1e00cc:
        if (call.callGuest(8, 0x153f70, 0x1e00d4)) // wait_now_loading_vsync
            return;
    L1e00d4:
        r[3].ud[0] = sx(DC_FIELD(CDataAlloc2, base, call.ram, r[17].uw[0]) + (DC_FIELD(CDataAlloc2, used, call.ram, r[17].uw[0]) << 4));
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe3ac;
        r[16].ud[0] = sx(((r[18].uw[0] << 2) + r[19].uw[0]) + r[1].uw[0]);
        DC_ELEMENT(CMonstorUnit, baseData, call.ram, r[16].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x14c)) >> 6) + 0x1) << 6);
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[4] = r[17];
        if (call.callGuest(8, 0x1278a0, 0x1e011c)) // CDataAlloc2_1_::Alloc
            return;
    L1e011c:
        r[6].ud[0] = sx(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x14c));
        r[4].ud[0] = sx(DC_ELEMENT(CMonstorUnit, baseData, call.ram, r[16].uw[0]));
        r[5].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x1033b0, 0x1e0130)) // memcpy
            return;
    L1e0130:
        r[18].ud[0] = sx(((((r[18].uw[0] << 2) + r[18].uw[0]) << 3) - r[18].uw[0]) << 2);
        r[2].ud[0] = sx(r[19].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xde30;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5] = r[20];
        r[6].ud[0] = 0x9c;
        if (call.callGuest(8, 0x1033b0, 0x1e0164)) // memcpy
            return;
    L1e0164:
        r[16].ud[0] = 2;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterParams, half078, call.ram, r[20].uw[0] + 0x78)));
        if (r[2].ud[0] == r[16].ud[0])
        {
            r[16].ud[0] = 6;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterParams, shot, call.ram, r[20].uw[0] + 0x68)));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = 0x280000;
            r[2].ud[0] = sx(0x27fa70u + r[3].uw[0]);
            r[4].ud[0] = sx(w.dunMonsterData);
            r[5].ud[0] = sx(DC_ELEMENT(MonsterShotEffects, effects, call.ram, r[2].uw[0]));
            r[6].ud[0] = sx(world().readBuffer);
            r[7] = r[22];
            r[8] = r[17];
            r[9] = r[16];
            if (call.callGuest(8, 0x1ae4c0, 0x1e01b8)) // CSHOT_E::Entry
                return;
        L1e01b8:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29d010;
                if (call.callGuest(8, 0x104698, 0x1e01d4)) // printf
                    return;
            L1e01d4:
                goto L1e01ec;
            }
            r[3].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            DC_MEMBER(MonsterParams, shot, call.ram, r[1].uw[0] - 0x2168) = static_cast<uint16_t>(r[2].uw[0]);
        }
    L1e01ec:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterParams, shot2, call.ram, r[20].uw[0] + 0x6a)));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = 0x280000;
            r[2].ud[0] = sx(0x27fa70u + r[3].uw[0]);
            r[4].ud[0] = sx(w.dunMonsterData);
            r[5].ud[0] = sx(DC_ELEMENT(MonsterShotEffects, effects, call.ram, r[2].uw[0]));
            r[6].ud[0] = sx(world().readBuffer);
            r[7] = r[22];
            r[8] = r[17];
            r[9] = r[16];
            if (call.callGuest(8, 0x1ae4c0, 0x1e022c)) // CSHOT_E::Entry
                return;
        L1e022c:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29d010;
                if (call.callGuest(8, 0x104698, 0x1e0248)) // printf
                    return;
            L1e0248:
                goto L1e0260;
            }
            r[3].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            DC_MEMBER(MonsterParams, shot2, call.ram, r[1].uw[0] - 0x2166) = static_cast<uint16_t>(r[2].uw[0]);
        }
    L1e0260:
        DC_FIELD(CMonstorUnit, baseModelCount, call.ram, r[19].uw[0]) = DC_FIELD(CMonstorUnit, baseModelCount, call.ram, r[19].uw[0]) + 0x1;
        r[2].ud[0] = 1;
        call.close(0x150, saves);
    }
    DC_RESUMES(0x1dfe90, 0x1dfef8, 0x1dff18, 0x1dff2c, 0x1dff34, 0x1dff5c, 0x1dff90, 0x1dffb0, 0x1dffc0, 0x1e0000,
               0x1e0014, 0x1e001c, 0x1e0054, 0x1e0080, 0x1e0090, 0x1dffcc, 0x1e00b8, 0x1e00cc, 0x1e00d4, 0x1e011c,
               0x1e0130, 0x1e0164, 0x1e01b8, 0x1e01d4, 0x1e022c, 0x1e0248);
    DC_WAITS(0x1dfe90);

    // void CMonstorUnit::Step(int): the monsters' frame: their moves, attacks, deaths and drops. The ABS gain's
    // instruction (0x1DF2A0) stays the port's cheats' hook.
    DC_ROUTINE(0x1dd540, "Step__12CMonstorUnitFi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dd578: goto L1dd578;
        case 0x1dd680: goto L1dd680;
        case 0x1dd78c: goto L1dd78c;
        case 0x1dd5a8: goto L1dd5a8;
        case 0x1dd984: goto L1dd984;
        case 0x1ddaac: goto L1ddaac;
        case 0x1ddc14: goto L1ddc14;
        case 0x1ddc6c: goto L1ddc6c;
        case 0x1ddcb4: goto L1ddcb4;
        case 0x1dddd0: goto L1dddd0;
        case 0x1ddde0: goto L1ddde0;
        case 0x1dde1c: goto L1dde1c;
        case 0x1dde70: goto L1dde70;
        case 0x1ddd68: goto L1ddd68;
        case 0x1ddefc: goto L1ddefc;
        case 0x1ddf08: goto L1ddf08;
        case 0x1ddf5c: goto L1ddf5c;
        case 0x1ddfa4: goto L1ddfa4;
        case 0x1ddff4: goto L1ddff4;
        case 0x1de088: goto L1de088;
        case 0x1de0e4: goto L1de0e4;
        case 0x1de124: goto L1de124;
        case 0x1de18c: goto L1de18c;
        case 0x1de1ec: goto L1de1ec;
        case 0x1de310: goto L1de310;
        case 0x1de34c: goto L1de34c;
        case 0x1de4ec: goto L1de4ec;
        case 0x1de594: goto L1de594;
        case 0x1de7a8: goto L1de7a8;
        case 0x1de808: goto L1de808;
        case 0x1de894: goto L1de894;
        case 0x1de8c4: goto L1de8c4;
        case 0x1de930: goto L1de930;
        case 0x1de980: goto L1de980;
        case 0x1de9d8: goto L1de9d8;
        case 0x1dea40: goto L1dea40;
        case 0x1dec48: goto L1dec48;
        case 0x1deca4: goto L1deca4;
        case 0x1ded10: goto L1ded10;
        case 0x1ded40: goto L1ded40;
        case 0x1ded78: goto L1ded78;
        case 0x1ded88: goto L1ded88;
        case 0x1dedcc: goto L1dedcc;
        case 0x1dee00: goto L1dee00;
        case 0x1dee14: goto L1dee14;
        case 0x1def50: goto L1def50;
        case 0x1def6c: goto L1def6c;
        case 0x1defa4: goto L1defa4;
        case 0x1df058: goto L1df058;
        case 0x1df074: goto L1df074;
        case 0x1df0ac: goto L1df0ac;
        case 0x1df0d8: goto L1df0d8;
        case 0x1df0e4: goto L1df0e4;
        case 0x1df158: goto L1df158;
        case 0x1df184: goto L1df184;
        case 0x1df1d4: goto L1df1d4;
        case 0x1df25c: goto L1df25c;
        case 0x1df2d0: goto L1df2d0;
        case 0x1df364: goto L1df364;
        case 0x1df3c0: goto L1df3c0;
        case 0x1df458: goto L1df458;
        case 0x1df4e4: goto L1df4e4;
        case 0x1df534: goto L1df534;
        case 0x1df5ec: goto L1df5ec;
        case 0x1df624: goto L1df624;
        case 0x1df698: goto L1df698;
        case 0x1df6ac: goto L1df6ac;
        case 0x1df718: goto L1df718;
        case 0x1df768: goto L1df768;
        case 0x1df7e8: goto L1df7e8;
        case 0x1df81c: goto L1df81c;
        case 0x1df864: goto L1df864;
        case 0x1df8a8: goto L1df8a8;
        case 0x1df904: goto L1df904;
        case 0x1df918: goto L1df918;
        case 0x1df924: goto L1df924;
        case 0x1df954: goto L1df954;
        case 0x1df9a4: goto L1df9a4;
        case 0x1dd838: goto L1dd838;
        default: break;
        }
        call.open(0x180, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x1d99a0, 0x1dd578)) // CMonstorUnit::CheckViewLevel
            return;
    L1dd578:
        if (r[16].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            DC_FIELD(CMonstorUnit, stepHeld, call.ram, r[21].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, stepHeld, call.ram, r[21].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[3] = {};
                goto L1dd810;
                for (;;)
                {
                L1dd5a8:
                    r[5].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[4].ud[0] = sx((r[5].uw[0] + (r[5].uw[0] << 2)) << 4);
                    r[9].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = sx(r[9].uw[0] + 0x20000u);
                    r[5].ud[0] = sx(DC_MEMBER(MonsterSlot, state, call.ram, r[1].uw[0] - 0x1c30));
                    r[8].ud[0] = 2;
                    if (r[5].ud[0] == r[8].ud[0])
                    {
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe4be;
                        r[7].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, nextMotionFlags, call.ram, r[7].uw[0])));
                        r[5].ud[0] = r[6].ud[0] & sx(0xfffffffb);
                        DC_MEMBER(MonsterSlot, nextMotionFlags, call.ram, r[7].uw[0]) = static_cast<uint16_t>(r[5].uw[0]);
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, nextMotionFlags, call.ram, r[7].uw[0])));
                        if (r[5].ud[0] == r[8].ud[0])
                        {
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xe4bc;
                            r[11].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
                            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, nextMotion, call.ram, r[11].uw[0])));
                            r[5].ud[0] = 0x3510;
                            r[10].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[5].uw[0]);
                            r[6].ud[0] = sx(r[10].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                            DC_MEMBER(MonsterModel, charas[0].motionNo, call.ram, r[1].uw[0] + 0x938) = r[7].uw[0];
                            r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                            DC_MEMBER(MonsterModel, charas[0].motionFlags, call.ram, r[1].uw[0] + 0x934) = r[8].uw[0];
                            r[5].ud[0] = 0xffffffffbf800000ull;
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = r[1].ud[0] | 0x930;
                            r[6].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                            DC_MEMBER(MonsterModel, charas[0].motionOverride, call.ram, r[6].uw[0]) = r[5].uw[0];
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xe4c0;
                            r[9].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
                            f[1] = DC_MEMBER(MonsterSlot, nextMotionOverride, call.ram, r[9].uw[0]);
                            f[0] = 0;
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1dd674;
                            }
                            DC_MEMBER(MonsterModel, charas[0].motionOverride, call.ram, r[6].uw[0]) = f[1];
                        L1dd674:
                            r[8] = {};
                            goto L1dd6e8;
                            for (;;)
                            {
                            L1dd680:
                                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, nextMotion, call.ram, r[11].uw[0])));
                                r[6].ud[0] = sx(r[10].uw[0] + r[21].uw[0]);
                                r[5].ud[0] = 0x11b0;
                                r[5].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[5].uw[0]);
                                r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                                r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                                DC_MEMBER(CCharacter, motionNo, call.ram, r[1].uw[0] + 0x1ae8) = r[7].uw[0];
                                r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                                DC_MEMBER(CCharacter, motionFlags, call.ram, r[1].uw[0] + 0x1ae4) = 2;
                                r[5].ud[0] = 0xffffffffbf800000ull;
                                r[1].ud[0] = 0x20000;
                                r[1].ud[0] = r[1].ud[0] | 0x1ae0;
                                r[6].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                                DC_MEMBER(CCharacter, motionOverride, call.ram, r[6].uw[0]) = r[5].uw[0];
                                f[1] = DC_MEMBER(MonsterSlot, nextMotionOverride, call.ram, r[9].uw[0]);
                                f[0] = 0;
                                {
                                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L1dd6e4;
                                }
                                DC_MEMBER(CCharacter, motionOverride, call.ram, r[6].uw[0]) = f[1];
                            L1dd6e4:
                                r[8].ud[0] = sx(r[8].uw[0] + 0x1);
                            L1dd6e8:
                                r[1].ud[0] = sx((r[4].uw[0] + r[21].uw[0]) + 0x20000u);
                                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, partCount, call.ram, r[1].uw[0] - 0x1b7c)));
                                r[5].ud[0] = sd(r[8].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
                                if (r[5].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x1dd680))
                                    return;
                            }
                            goto L1dd80c;
                        }
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe4bc;
                        r[11].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
                        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, nextMotion, call.ram, r[11].uw[0])));
                        r[5].ud[0] = 0x3510;
                        r[10].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[5].uw[0]);
                        r[6].ud[0] = sx(r[10].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                        DC_MEMBER(MonsterModel, charas[0].motionNo, call.ram, r[1].uw[0] + 0x938) = r[7].uw[0];
                        r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                        DC_MEMBER(MonsterModel, charas[0].motionFlags, call.ram, r[1].uw[0] + 0x934) = 0;
                        r[5].ud[0] = 0xffffffffbf800000ull;
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = r[1].ud[0] | 0x930;
                        r[6].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                        DC_MEMBER(MonsterModel, charas[0].motionOverride, call.ram, r[6].uw[0]) = r[5].uw[0];
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe4c0;
                        r[9].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
                        f[1] = DC_MEMBER(MonsterSlot, nextMotionOverride, call.ram, r[9].uw[0]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dd780;
                        }
                        DC_MEMBER(MonsterModel, charas[0].motionOverride, call.ram, r[6].uw[0]) = f[1];
                    L1dd780:
                        r[8] = {};
                        goto L1dd7f0;
                        for (;;)
                        {
                        L1dd78c:
                            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, nextMotion, call.ram, r[11].uw[0])));
                            r[6].ud[0] = sx(r[10].uw[0] + r[21].uw[0]);
                            r[5].ud[0] = 0x11b0;
                            r[5].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[5].uw[0]);
                            r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                            r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                            DC_MEMBER(CCharacter, motionNo, call.ram, r[1].uw[0] + 0x1ae8) = r[7].uw[0];
                            r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                            DC_MEMBER(CCharacter, motionFlags, call.ram, r[1].uw[0] + 0x1ae4) = 0;
                            r[5].ud[0] = 0xffffffffbf800000ull;
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = r[1].ud[0] | 0x1ae0;
                            r[6].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                            DC_MEMBER(CCharacter, motionOverride, call.ram, r[6].uw[0]) = r[5].uw[0];
                            f[1] = DC_MEMBER(MonsterSlot, nextMotionOverride, call.ram, r[9].uw[0]);
                            f[0] = 0;
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1dd7ec;
                            }
                            DC_MEMBER(CCharacter, motionOverride, call.ram, r[6].uw[0]) = f[1];
                        L1dd7ec:
                            r[8].ud[0] = sx(r[8].uw[0] + 0x1);
                        L1dd7f0:
                            r[1].ud[0] = sx((r[4].uw[0] + r[21].uw[0]) + 0x20000u);
                            r[5].ud[0] = sd(r[8].ud[0]) < sd(static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, partCount, call.ram, r[1].uw[0] - 0x1b7c)))) ? 1 : 0;
                            if (r[5].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1dd78c))
                                return;
                        }
                    }
                L1dd80c:
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                L1dd810:
                    r[4].ud[0] = sd(r[3].ud[0]) < 16 ? 1 : 0;
                    if (r[4].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1dd5a8))
                        return;
                }
                DC_FIELD(CMonstorUnit, stepHeld, call.ram, r[21].uw[0]) = 0;
            }
            r[3].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).wordA8 = r[3].uw[0];
            r[16] = {};
            goto L1df9a8;
            for (;;)
            {
            L1dd838:
                r[4].ud[0] = sx((r[16].uw[0] << 2) + r[16].uw[0]);
                r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                r[4].ud[0] = sx(DC_MEMBER(MonsterSlot, state, call.ram, r[1].uw[0] - 0x1c30));
                r[3].ud[0] = 2;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]) = r[16].uw[0];
                    r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[5].ud[0] = sx((r[5].uw[0] << 2) + r[5].uw[0]);
                    r[6].ud[0] = sx(((r[5].uw[0] + (r[5].uw[0] << 2)) << 4) + r[21].uw[0]);
                    r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, half0F4, call.ram, r[1].uw[0] - 0x1b3c)));
                    if (r[4].ud[0] != 0)
                    {
                        r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, nextMotionFlags, call.ram, r[1].uw[0] - 0x1b42))) & sx(0xfffffffb);
                        r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                        DC_MEMBER(MonsterSlot, nextMotionFlags, call.ram, r[1].uw[0] - 0x1b42) = static_cast<uint16_t>(r[4].uw[0]);
                        r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[5].ud[0] = sx((r[7].uw[0] << 2) + r[7].uw[0]);
                        r[5].ud[0] = sx(((r[5].uw[0] + (r[5].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[5].uw[0] + 0x20000u);
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, nextMotionFlags, call.ram, r[1].uw[0] - 0x1b42)));
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[1].ud[0] = sx(r[5].uw[0] + 0x20000u);
                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, nextMotion, call.ram, r[1].uw[0] - 0x1b44)));
                            r[5].ud[0] = 0x3510;
                            r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[5].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx((r[21].uw[0] + r[4].uw[0]) + r[1].uw[0]);
                            DC_MEMBER(MonsterModel, charas[0].motionNo, call.ram, r[4].uw[0] + 0xc68) = r[6].uw[0];
                            DC_MEMBER(MonsterModel, charas[0].motionFlags, call.ram, r[4].uw[0] + 0xc64) = r[3].uw[0];
                            r[3].ud[0] = 0xffffffffbf800000ull;
                            DC_MEMBER(MonsterModel, charas[0].motionOverride, call.ram, r[4].uw[0] + 0xc60) = r[3].uw[0];
                            r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx((r[6].uw[0] << 2) + r[6].uw[0]);
                            r[3].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                            f[1] = DC_MEMBER(MonsterSlot, nextMotionOverride, call.ram, r[1].uw[0] - 0x1b40);
                            f[0] = 0;
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1dd978;
                            }
                            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[5].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[3].ud[0] = sx((r[21].uw[0] + r[3].uw[0]) + r[1].uw[0]);
                            DC_MEMBER(MonsterModel, charas[0].motionOverride, call.ram, r[3].uw[0] + 0xc60) = f[1];
                        L1dd978:
                            r[3] = {};
                            goto L1dda30;
                            for (;;)
                            {
                            L1dd984:
                                r[4].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CMonstorUnit, slots[0].nextMotion, call.ram, r[1].uw[0] - 0x1b44)));
                                r[7].ud[0] = 0x3510;
                                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
                                r[6].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                                r[5].ud[0] = sx(r[3].uw[0] + 0x1);
                                r[4].ud[0] = 0x11b0;
                                r[9].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[5].uw[0], r[4].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                r[5].ud[0] = sx((r[6].uw[0] + r[9].uw[0]) + r[1].uw[0]);
                                DC_MEMBER(CCharacter, motionNo, call.ram, r[5].uw[0] + 0xc68) = r[8].uw[0];
                                DC_MEMBER(CCharacter, motionFlags, call.ram, r[5].uw[0] + 0xc64) = 2;
                                r[4].ud[0] = 0xffffffffbf800000ull;
                                DC_MEMBER(CCharacter, motionOverride, call.ram, r[5].uw[0] + 0xc60) = r[4].uw[0];
                                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[5].ud[0] = sx((r[6].uw[0] << 2) + r[6].uw[0]);
                                r[4].ud[0] = sx(((r[5].uw[0] + (r[5].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                f[1] = DC_MEMBER(MonsterSlot, nextMotionOverride, call.ram, r[1].uw[0] - 0x1b40);
                                f[0] = 0;
                                {
                                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L1dda2c;
                                }
                                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                r[4].ud[0] = sx(((r[21].uw[0] + r[4].uw[0]) + r[9].uw[0]) + r[1].uw[0]);
                                DC_MEMBER(CCharacter, motionOverride, call.ram, r[4].uw[0] + 0xc60) = f[1];
                            L1dda2c:
                                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                            L1dda30:
                                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[5].ud[0] = sx((r[6].uw[0] << 2) + r[6].uw[0]);
                                r[5].ud[0] = sx((r[5].uw[0] + (r[5].uw[0] << 2)) << 4);
                                r[1].ud[0] = sx((r[5].uw[0] + r[21].uw[0]) + 0x20000u);
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, partCount, call.ram, r[1].uw[0] - 0x1b7c)));
                                r[4].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                                if (r[4].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x1dd984))
                                    return;
                            }
                        }
                        else
                        {
                            r[1].ud[0] = sx(r[5].uw[0] + 0x20000u);
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, nextMotion, call.ram, r[1].uw[0] - 0x1b44)));
                            r[3].ud[0] = 0x3510;
                            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[3].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[5].ud[0] = sx((r[21].uw[0] + r[3].uw[0]) + r[1].uw[0]);
                            DC_MEMBER(MonsterModel, charas[0].motionNo, call.ram, r[5].uw[0] + 0xc68) = r[4].uw[0];
                            DC_MEMBER(MonsterModel, charas[0].motionFlags, call.ram, r[5].uw[0] + 0xc64) = 0;
                            r[3].ud[0] = 0xffffffffbf800000ull;
                            DC_MEMBER(MonsterModel, charas[0].motionOverride, call.ram, r[5].uw[0] + 0xc60) = r[3].uw[0];
                            r[3] = {};
                            goto L1ddb54;
                            for (;;)
                            {
                            L1ddaac:
                                r[4].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CMonstorUnit, slots[0].nextMotion, call.ram, r[1].uw[0] - 0x1b44)));
                                r[7].ud[0] = 0x3510;
                                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
                                r[6].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                                r[5].ud[0] = sx(r[3].uw[0] + 0x1);
                                r[4].ud[0] = 0x11b0;
                                r[9].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[5].uw[0], r[4].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                r[5].ud[0] = sx((r[6].uw[0] + r[9].uw[0]) + r[1].uw[0]);
                                DC_MEMBER(CCharacter, motionNo, call.ram, r[5].uw[0] + 0xc68) = r[8].uw[0];
                                DC_MEMBER(CCharacter, motionFlags, call.ram, r[5].uw[0] + 0xc64) = 0;
                                r[4].ud[0] = 0xffffffffbf800000ull;
                                DC_MEMBER(CCharacter, motionOverride, call.ram, r[5].uw[0] + 0xc60) = r[4].uw[0];
                                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[5].ud[0] = sx((r[6].uw[0] << 2) + r[6].uw[0]);
                                r[4].ud[0] = sx(((r[5].uw[0] + (r[5].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                f[1] = DC_MEMBER(MonsterSlot, nextMotionOverride, call.ram, r[1].uw[0] - 0x1b40);
                                f[0] = 0;
                                {
                                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L1ddb50;
                                }
                                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                r[4].ud[0] = sx(((r[21].uw[0] + r[4].uw[0]) + r[9].uw[0]) + r[1].uw[0]);
                                DC_MEMBER(CCharacter, motionOverride, call.ram, r[4].uw[0] + 0xc60) = f[1];
                            L1ddb50:
                                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                            L1ddb54:
                                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[5].ud[0] = sx((r[6].uw[0] << 2) + r[6].uw[0]);
                                r[5].ud[0] = sx((r[5].uw[0] + (r[5].uw[0] << 2)) << 4);
                                r[1].ud[0] = sx((r[5].uw[0] + r[21].uw[0]) + 0x20000u);
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, partCount, call.ram, r[1].uw[0] - 0x1b7c)));
                                r[4].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                                if (r[4].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x1ddaac))
                                    return;
                            }
                        }
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                        r[3].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        DC_MEMBER(MonsterSlot, half0F4, call.ram, r[1].uw[0] - 0x1b3c) = static_cast<uint16_t>(0);
                    }
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                    r[4].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]);
                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, mimicState, call.ram, r[1].uw[0] - 0x1b5c)));
                    if (r[3].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, uraDungeon, call.ram, r[21].uw[0]));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 0xb4;
                            r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                            DC_MEMBER(MonsterSlot, bin2, call.ram, r[1].uw[0] - 0x1c20) = r[2].uw[0];
                        }
                        r[2].ud[0] = sx(world().workBuffer);
                        DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
                        r[4].ud[0] = sx(world().workBuffer);
                        r[5].ud[0] = 0x7d0;
                        if (call.callGuest(8, 0x1278a0, 0x1ddc14)) // CDataAlloc2_1_::Alloc
                            return;
                    L1ddc14:
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                        r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                        DC_MEMBER(MonsterSlot, polys, call.ram, r[1].uw[0] - 0x1be4) = r[2].uw[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1ddc6c))
                            return;
                    L1ddc6c:
                        f[13] = 0x40a00000;
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[2].ud[0] = 0x41f00000;
                        f[12] = r[2].uw[0];
                        r[4].ud[0] = sx(world().nowDngMap);
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        r[5].ud[0] = sx(DC_MEMBER(MonsterSlot, polys, call.ram, r[1].uw[0] - 0x1be4));
                        r[6].ud[0] = sx(call.sp() + 0x90);
                        if (call.callGuest(8, 0x1c0fc0, 0x1ddcb4)) // setCollisionData
                            return;
                    L1ddcb4:
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                        r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                        DC_MEMBER(MonsterSlot, polyCount, call.ram, r[1].uw[0] - 0x1be0) = r[2].uw[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                        r[22].ud[0] = sx(DC_MEMBER(MonsterSlot, polyCount, call.ram, r[1].uw[0] - 0x1be0));
                        f[2] = 0x41f00000;
                        f[3] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90);
                        DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0xc0) = bozo::fadd(call.ctx, f[2], f[3]);
                        r[19].ud[0] = sx(call.sp() + 0x94);
                        f[4] = DC_MEMBER(FVector, y, call.ram, r[19].uw[0]);
                        r[2].ud[0] = 0x42a00000;
                        f[1] = r[2].uw[0];
                        DC_MEMBER(BoxCorners, maxY, call.ram, call.sp() + 0xc4) = bozo::fadd(call.ctx, f[1], f[4]);
                        r[20].ud[0] = sx(call.sp() + 0x98);
                        f[5] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                        DC_MEMBER(BoxCorners, maxZ, call.ram, call.sp() + 0xc8) = bozo::fadd(call.ctx, f[2], f[5]);
                        DC_MEMBER(BoxCorners, minX, call.ram, call.sp() + 0xd0) = bozo::fsub(call.ctx, f[3], f[2]);
                        DC_MEMBER(BoxCorners, minY, call.ram, call.sp() + 0xd4) = bozo::fsub(call.ctx, f[4], f[1]);
                        f[0] = bozo::fsub(call.ctx, f[5], f[2]);
                        DC_MEMBER(BoxCorners, minZ, call.ram, call.sp() + 0xd8) = f[0];
                        r[17] = {};
                        goto L1ddeac;
                        for (;;)
                        {
                        L1ddd68:
                            r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            if (r[17].ud[0] != r[2].ud[0])
                            {
                                r[3].ud[0] = sx((r[17].uw[0] << 2) + r[17].uw[0]);
                                r[18].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 4);
                                r[1].ud[0] = sx((r[18].uw[0] + r[21].uw[0]) + 0x20000u);
                                r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, state, call.ram, r[1].uw[0] - 0x1c30));
                                r[2].ud[0] = 2;
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x3510;
                                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                    r[1].ud[0] = 0x10000;
                                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    r[5].ud[0] = sx(call.sp() + 0xe0);
                                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                                    if (call.callGuest(8, r[25].uw[0], 0x1dddd0))
                                        return;
                                L1dddd0:
                                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, frame, call.ram, r[21].uw[0]));
                                    r[5].ud[0] = sx(call.sp() + 0xe0);
                                    if (call.callGuest(8, 0x127ee0, 0x1ddde0)) // CFrame::SetPosition
                                        return;
                                L1ddde0:
                                    r[1].ud[0] = sx((r[18].uw[0] + r[21].uw[0]) + 0x20000u);
                                    f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7f80), DC_MEMBER(MonsterSlot, collisionWidth, call.ram, r[1].uw[0] - 0x1be8));
                                    r[2].ud[0] = 0x40000000;
                                    f[0] = r[2].uw[0];
                                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, frame, call.ram, r[21].uw[0]));
                                    f[13] = f[12];
                                    f[14] = f[12];
                                    if (call.callGuest(8, 0x127f50, 0x1dde1c)) // CFrame::SetScale
                                        return;
                                L1dde1c:
                                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                    r[4].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                    r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, polyCount, call.ram, r[1].uw[0] - 0x1be0));
                                    r[3].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 4);
                                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                    r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, polys, call.ram, r[1].uw[0] - 0x1be4));
                                    r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, frame, call.ram, r[21].uw[0]));
                                    r[6].ud[0] = sx(call.sp() + 0xc0);
                                    if (call.callGuest(8, 0x12a390, 0x1dde70)) // C::PickUpNearPoly
                                        return;
                                L1dde70:
                                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                                    r[4].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]);
                                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                    r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, polyCount, call.ram, r[1].uw[0] - 0x1be0));
                                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                    DC_MEMBER(MonsterSlot, polyCount, call.ram, r[1].uw[0] - 0x1be0) = r[2].uw[0];
                                }
                            }
                            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                        L1ddeac:
                            r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1ddd68))
                                return;
                        }
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                        r[5].ud[0] = sx(DC_MEMBER(MonsterSlot, polyCount, call.ram, r[1].uw[0] - 0x1be0));
                        r[2].ud[0] = sd(r[5].ud[0]) < 400 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29cf88;
                            if (call.callGuest(8, 0x104698, 0x1ddefc)) // printf
                                return;
                        }
                    L1ddefc:
                        r[4] = r[21];
                        if (call.callGuest(8, 0x1d9f10, 0x1ddf08)) // CMonstorUnit::CheckDmg
                            return;
                    L1ddf08:
                        r[3].ud[0] = 2;
                        if (r[2].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 1;
                            if (r[2].ud[0] != r[3].ud[0])
                            {
                                if (r[2].ud[0] == 0)
                                    goto L1ddfb8;
                                goto L1ddfb8;
                            }
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[21].uw[0] + (((r[3].uw[0] << 3) + r[3].uw[0]) << 3));
                            r[1].ud[0] = 0x50000;
                            r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = 0x6e;
                            if (call.callGuest(8, 0x23de70, 0x1ddf5c)) // CRunScript::run
                                return;
                        L1ddf5c:
                            r[3].ud[0] = 1;
                            r[2].ud[0] = sx((DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]) << 2) + r[21].uw[0]);
                            DC_ELEMENT(CMonstorUnit, word50, call.ram, r[2].uw[0] + 0x50) = r[3].uw[0];
                        }
                        else
                        {
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[21].uw[0] + (((r[3].uw[0] << 3) + r[3].uw[0]) << 3));
                            r[1].ud[0] = 0x50000;
                            r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = 0x78;
                            if (call.callGuest(8, 0x23de70, 0x1ddfa4)) // CRunScript::run
                                return;
                        L1ddfa4:
                            r[3].ud[0] = 1;
                            r[2].ud[0] = sx((DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]) << 2) + r[21].uw[0]);
                            DC_ELEMENT(CMonstorUnit, word50, call.ram, r[2].uw[0] + 0x50) = r[3].uw[0];
                        }
                    L1ddfb8:
                        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx(r[5].uw[0] << 2);
                        r[3].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                        r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer08, call.ram, r[1].uw[0] - 0x1c28));
                        if (sd(r[2].ud[0]) > 0)
                        {
                            r[4] = r[21];
                            if (call.callGuest(8, 0x1d8570, 0x1ddff4)) // CMonstorUnit::PalletStep
                                return;
                        L1ddff4:
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xe468;
                            r[4].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + r[1].uw[0]);
                            r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, muteki, call.ram, r[4].uw[0]));
                            if (sd(r[3].ud[0]) <= 0)
                                goto L1df9a4;
                            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                            DC_MEMBER(MonsterSlot, muteki, call.ram, r[4].uw[0]) = r[3].uw[0];
                            goto L1df9a4;
                        }
                        r[2].ud[0] = sx(DC_ELEMENT(CMonstorUnit, word50, call.ram, (r[4].uw[0] + r[21].uw[0]) + 0x50));
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, mimicState, call.ram, r[1].uw[0] - 0x1b5c)));
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = sx(r[21].uw[0] + (((r[5].uw[0] << 3) + r[5].uw[0]) << 3));
                                r[1].ud[0] = 0x50000;
                                r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = 0x32;
                                if (call.callGuest(8, 0x23de70, 0x1de088)) // CRunScript::run
                                    return;
                            L1de088:
                                r[4].ud[0] = sx(0xffffffff);
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                DC_MEMBER(MonsterSlot, mimicState, call.ram, r[1].uw[0] - 0x1b5c) = static_cast<uint16_t>(r[4].uw[0]);
                            }
                            else
                            {
                                r[2].ud[0] = sx(r[21].uw[0] + (((r[5].uw[0] << 3) + r[5].uw[0]) << 3));
                                r[1].ud[0] = 0x50000;
                                r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = 0x64;
                                if (call.callGuest(8, 0x23de70, 0x1de0e4)) // CRunScript::run
                                    return;
                            }
                        L1de0e4:
                            r[3].ud[0] = 1;
                            r[2].ud[0] = sx((DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]) << 2) + r[21].uw[0]);
                            DC_ELEMENT(CMonstorUnit, word50, call.ram, r[2].uw[0] + 0x50) = r[3].uw[0];
                        }
                        else
                        {
                            r[2].ud[0] = sx(r[21].uw[0] + (((r[5].uw[0] << 3) + r[5].uw[0]) << 3));
                            r[1].ud[0] = 0x50000;
                            r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            if (call.callGuest(8, 0x23de40, 0x1de124)) // CRunScript::resume
                                return;
                        L1de124:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[1].ud[0] = 0x50000;
                            r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                            r[2].ud[0] = sx(DC_MEMBER(CRunScript, finished, call.ram, ((r[21].uw[0] + (((r[3].uw[0] << 3) + r[3].uw[0]) << 3)) + r[1].uw[0]) + 0x34));
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = sx((r[3].uw[0] << 2) + r[21].uw[0]);
                                DC_ELEMENT(CMonstorUnit, word50, call.ram, r[2].uw[0] + 0x50) = 0;
                            }
                        }
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1de18c))
                            return;
                    L1de18c:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        f[1] = DC_MEMBER(MonsterSlot, push, call.ram, r[1].uw[0] - 0x1ab0);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1de2d4;
                        }
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe430;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe540;
                        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        if (call.callGuest(8, 0x121830, 0x1de1ec)) // sceVu0CopyVector
                            return;
                    L1de1ec:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        f[0] = DC_MEMBER(MonsterSlot, push, call.ram, r[1].uw[0] - 0x1ab0);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0) = f[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        f[1] = DC_MEMBER(MonsterSlot, pushDecel, call.ram, r[1].uw[0] - 0x1aac);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        f[0] = bozo::fsub(call.ctx, DC_MEMBER(MonsterSlot, push, call.ram, r[1].uw[0] - 0x1ab0), f[1]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        DC_MEMBER(MonsterSlot, push, call.ram, r[1].uw[0] - 0x1ab0) = f[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe550;
                        r[2].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + r[1].uw[0]);
                        f[1] = DC_MEMBER(MonsterSlot, push, call.ram, r[2].uw[0]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1de2d4;
                        }
                        DC_MEMBER(MonsterSlot, push, call.ram, r[2].uw[0]) = 0;
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0) = 0;
                    L1de2d4:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                        r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, colOff, call.ram, r[1].uw[0] - 0x1b88));
                        if (sd(r[2].ud[0]) <= 0)
                        {
                            r[4] = r[21];
                            if (call.callGuest(8, 0x1dcdd0, 0x1de310)) // CMonstorUnit::MoveCheck2
                                return;
                        }
                    L1de310:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                        r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, colOff, call.ram, r[1].uw[0] - 0x1b88));
                        if (sd(r[2].ud[0]) <= 0)
                        {
                            r[4] = r[21];
                            if (call.callGuest(8, 0x1dd140, 0x1de34c)) // CMonstorUnit::MoveChecMonster
                                return;
                        }
                    L1de34c:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                        DC_MEMBER(MonsterSlot, polyCount, call.ram, r[1].uw[0] - 0x1be0) = r[22].uw[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 4);
                        r[2].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        f[1] = DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::eq(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1de3d8;
                        }
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, fall, call.ram, r[1].uw[0] - 0x1ba8));
                        if (r[2].ud[0] != 0)
                        {
                            {
                                const bool c = bozo::ps2f::eq(f[0], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1de980;
                            }
                        L1de3d8:
                            f[2] = 0x41200000;
                            r[1].ud[0] = sx((r[3].uw[0] + r[21].uw[0]) + 0x20000u);
                            f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90);
                            f[0] = bozo::fadd(call.ctx, f[0], bozo::fmul(call.ctx, f[2], DC_MEMBER(MonsterSlot, dirX, call.ram, r[1].uw[0] - 0x1bd0)));
                            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[19].uw[0]), bozo::fmul(call.ctx, f[2], DC_MEMBER(MonsterSlot, dirY, call.ram, r[1].uw[0] - 0x1bcc)));
                            r[17].ud[0] = sx(call.sp() + 0xa4);
                            DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[20].uw[0]), bozo::fmul(call.ctx, f[2], DC_MEMBER(MonsterSlot, dirZ, call.ram, r[1].uw[0] - 0x1bc8)));
                            r[18].ud[0] = sx(call.sp() + 0xa8);
                            DC_MEMBER(FVector, z, call.ram, r[18].uw[0]) = f[0];
                            f[1] = 0x40a00000;
                            DC_MEMBER(FVector, y, call.ram, r[19].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[19].uw[0]), f[1]);
                            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[17].uw[0]), f[1]);
                            DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                            r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                            r[4].ud[0] = sx(DC_MEMBER(MonsterSlot, polys, call.ram, r[1].uw[0] - 0x1be4));
                            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                            r[5].ud[0] = sx(DC_MEMBER(MonsterSlot, polyCount, call.ram, r[1].uw[0] - 0x1be0));
                            r[6].ud[0] = sx(call.sp() + 0x90);
                            r[7].ud[0] = sx(call.sp() + 0xa0);
                            r[8].ud[0] = sx(call.sp() + 0xb0);
                            r[9] = {};
                            r[10] = {};
                            if (call.callGuest(8, 0x149d50, 0x1de4ec)) // CheckHit
                                return;
                        L1de4ec:
                            if (sd(r[2].ud[0]) >= 0)
                            {
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                                r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, colOff, call.ram, r[1].uw[0] - 0x1b88));
                                if (sd(r[2].ud[0]) <= 0)
                                {
                                    f[1] = DC_MEMBER(FVector, y, call.ram, r[19].uw[0]);
                                    f[0] = bozo::fsub(call.ctx, f[1], 0x40a00000u);
                                    DC_MEMBER(FVector, y, call.ram, r[19].uw[0]) = f[0];
                                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                    r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                                    DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0) = 0;
                                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[2].ud[0] = 0x3510;
                                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                    r[1].ud[0] = 0x10000;
                                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    r[5].ud[0] = sx(call.sp() + 0x90);
                                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0x14));
                                    if (call.callGuest(8, r[25].uw[0], 0x1de594))
                                        return;
                                L1de594:
                                    goto L1de894;
                                }
                            }
                            f[1] = DC_MEMBER(FVector, y, call.ram, r[19].uw[0]);
                            f[0] = bozo::fsub(call.ctx, f[1], 0x40a00000u);
                            DC_MEMBER(FVector, y, call.ram, r[19].uw[0]) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                            r[4].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 4);
                            r[3].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, fall, call.ram, r[1].uw[0] - 0x1ba8));
                            if (r[2].ud[0] != 0)
                            {
                                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                                f[1] = DC_MEMBER(MonsterSlot, height, call.ram, r[1].uw[0] - 0x1b78);
                                f[0] = gpWord(call, -0x7f58);
                                {
                                    const bool c = bozo::ps2f::le(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L1de6c4;
                                }
                                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                                f[1] = DC_MEMBER(MonsterSlot, dirX, call.ram, r[1].uw[0] - 0x1bd0);
                                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                                f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90);
                                f[0] = bozo::fadd(call.ctx, f[0], bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0)));
                                DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0) = f[0];
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[1] = DC_MEMBER(MonsterSlot, dirY, call.ram, r[1].uw[0] - 0x1bcc);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[1] = bozo::fsub(call.ctx, bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0)), gpWord(call, -0x7ae4));
                                DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[19].uw[0]), f[1]);
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[1] = DC_MEMBER(MonsterSlot, dirZ, call.ram, r[1].uw[0] - 0x1bc8);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[1] = bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0));
                                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[20].uw[0]), f[1]);
                                DC_MEMBER(FVector, z, call.ram, r[18].uw[0]) = f[0];
                            }
                            else
                            {
                            L1de6c4:
                                r[2].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[1] = DC_MEMBER(MonsterSlot, dirX, call.ram, r[1].uw[0] - 0x1bd0);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90);
                                f[0] = bozo::fadd(call.ctx, f[0], bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0)));
                                DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0) = f[0];
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[1] = DC_MEMBER(MonsterSlot, dirY, call.ram, r[1].uw[0] - 0x1bcc);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[0] = DC_MEMBER(FVector, y, call.ram, r[19].uw[0]);
                                f[0] = bozo::fadd(call.ctx, f[0], bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0)));
                                DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = f[0];
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[1] = DC_MEMBER(MonsterSlot, dirZ, call.ram, r[1].uw[0] - 0x1bc8);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[1] = bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0));
                                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[20].uw[0]), f[1]);
                                DC_MEMBER(FVector, z, call.ram, r[18].uw[0]) = f[0];
                            }
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = 0x3510;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0xa0);
                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0x14));
                            if (call.callGuest(8, r[25].uw[0], 0x1de7a8))
                                return;
                        L1de7a8:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                            r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, fall, call.ram, r[1].uw[0] - 0x1ba8));
                            if (r[2].ud[0] != 0)
                            {
                                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                                f[1] = DC_MEMBER(MonsterSlot, height, call.ram, r[1].uw[0] - 0x1b78);
                                f[0] = gpWord(call, -0x7f58);
                                {
                                    const bool c = bozo::ps2f::le(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L1de894;
                                }
                                r[4].ud[0] = sx(call.sp() + 0xa0);
                                r[5].ud[0] = sx(call.sp() + 0x90);
                                if (call.callGuest(8, 0x123590, 0x1de808)) // DistVector
                                    return;
                            L1de808:
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                                DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0) = f[0];
                                DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0), DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90));
                                DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, r[17].uw[0]), DC_MEMBER(FVector, y, call.ram, r[19].uw[0]));
                                f[1] = DC_MEMBER(FVector, z, call.ram, r[18].uw[0]);
                                f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, r[20].uw[0]));
                                DC_MEMBER(FVector, z, call.ram, r[18].uw[0]) = f[0];
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[2].ud[0] = sx(r[21].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 2)) << 4));
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xe430;
                                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = sx(call.sp() + 0xa0);
                                if (call.callGuest(8, 0x121648, 0x1de894)) // sceVu0Normalize
                                    return;
                            }
                        L1de894:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = 0x3510;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0xf0);
                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x1de8c4))
                                return;
                        L1de8c4:
                            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
                            f[0] = bozo::fadd(call.ctx, f[1], 0x40a00000u);
                            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                            r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                            r[4].ud[0] = sx(DC_MEMBER(MonsterSlot, polys, call.ram, r[1].uw[0] - 0x1be4));
                            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                            r[5].ud[0] = sx(DC_MEMBER(MonsterSlot, polyCount, call.ram, r[1].uw[0] - 0x1be0));
                            r[6].ud[0] = sx(call.sp() + 0xf0);
                            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                            f[12] = DC_MEMBER(MonsterSlot, radius, call.ram, r[1].uw[0] - 0x1bec);
                            r[7].ud[0] = sx(call.sp() + 0x100);
                            r[8] = {};
                            if (call.callGuest(8, 0x14af70, 0x1de930)) // CheckWidth
                                return;
                        L1de930:
                            if (r[2].ud[0] != 0)
                            {
                                f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x104);
                                f[0] = bozo::fsub(call.ctx, f[1], 0x40a00000u);
                                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x104) = f[0];
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[2].ud[0] = 0x3510;
                                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = sx(call.sp() + 0x100);
                                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0x14));
                                if (call.callGuest(8, r[25].uw[0], 0x1de980))
                                    return;
                            }
                        }
                    L1de980:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                        DC_MEMBER(MonsterSlot, height, call.ram, r[1].uw[0] - 0x1b78) = 0;
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1de9d8))
                            return;
                    L1de9d8:
                        f[1] = DC_MEMBER(FVector, y, call.ram, r[19].uw[0]);
                        f[0] = bozo::fadd(call.ctx, f[1], 0x41200000u);
                        DC_MEMBER(FVector, y, call.ram, r[19].uw[0]) = f[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[2].ud[0] = 0xffffffffc3020000ull;
                        f[12] = r[2].uw[0];
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        r[4].ud[0] = sx(DC_MEMBER(MonsterSlot, polys, call.ram, r[1].uw[0] - 0x1be4));
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        r[5].ud[0] = sx(DC_MEMBER(MonsterSlot, polyCount, call.ram, r[1].uw[0] - 0x1be0));
                        r[6].ud[0] = sx(call.sp() + 0x90);
                        r[7].ud[0] = sx(call.sp() + 0xb0);
                        r[8] = {};
                        if (call.callGuest(8, 0x14a080, 0x1dea40)) // CheckHitVertical
                            return;
                    L1dea40:
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, r[19].uw[0]), 0x41200000u);
                            DC_MEMBER(FVector, y, call.ram, r[19].uw[0]) = f[0];
                            r[2].ud[0] = sx(call.sp() + 0xb4);
                            f[1] = word(call, r[2].uw[0]);
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1deb8c;
                            }
                            DC_MEMBER(FVector, y, call.ram, r[19].uw[0]) = f[1];
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                            r[4].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                            r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, fall, call.ram, r[1].uw[0] - 0x1ba8));
                            if (r[3].ud[0] != 0)
                            {
                                r[3].ud[0] = 0xffffffffbf800000ull;
                                f[1] = r[3].uw[0];
                                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                f[0] = bozo::fmul(call.ctx, DC_MEMBER(MonsterSlot, dirY, call.ram, r[1].uw[0] - 0x1bcc), f[1]);
                                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                DC_MEMBER(MonsterSlot, dirY, call.ram, r[1].uw[0] - 0x1bcc) = f[0];
                                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                                r[3].ud[0] = sx((r[4].uw[0] + (r[4].uw[0] << 2)) << 4);
                                r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                f[2] = DC_MEMBER(MonsterSlot, dirY, call.ram, r[1].uw[0] - 0x1bcc);
                                f[0] = 0;
                                {
                                    const bool c = bozo::ps2f::le(f[2], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L1deb8c;
                                }
                                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                f[0] = DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0);
                                f[0] = bozo::fmul(call.ctx, f[0], bozo::fmul(call.ctx, 0x3f000000u, bozo::fsub(call.ctx, 0x40000000u, f[2])));
                                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0) = f[0];
                                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xe450;
                                r[3].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + r[1].uw[0]);
                                f[1] = DC_MEMBER(MonsterSlot, move, call.ram, r[3].uw[0]);
                                f[0] = gpWord(call, -0x7ae4);
                                {
                                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (!c)
                                        goto L1deb8c;
                                }
                                DC_MEMBER(MonsterSlot, move, call.ram, r[3].uw[0]) = 0;
                            }
                        L1deb8c:
                            f[1] = DC_MEMBER(FVector, y, call.ram, r[19].uw[0]);
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                            r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                            DC_MEMBER(MonsterSlot, height, call.ram, r[1].uw[0] - 0x1b78) = bozo::fsub(call.ctx, f[1], word(call, r[2].uw[0]));
                            f[0] = word(call, r[2].uw[0]);
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                            DC_MEMBER(MonsterSlot, groundY, call.ram, r[1].uw[0] - 0x1b74) = f[0];
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, fall, call.ram, r[1].uw[0] - 0x1ba8));
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x3510;
                                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = sx(call.sp() + 0x90);
                                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0x14));
                                if (call.callGuest(8, r[25].uw[0], 0x1dec48))
                                    return;
                            L1dec48:
                                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, gravity, call.ram, r[1].uw[0] - 0x1b5a)));
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = 0x3510;
                                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                    r[1].ud[0] = 0x10000;
                                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    r[5].ud[0] = sx(call.sp() + 0xb0);
                                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0x14));
                                    if (call.callGuest(8, r[25].uw[0], 0x1deca4))
                                        return;
                                }
                            }
                        }
                    L1deca4:
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        f[1] = DC_MEMBER(MonsterSlot, rotation, call.ram, r[1].uw[0] - 0x1bac);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::eq(f[0], f[1]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dee44;
                        }
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x110);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1ded10))
                            return;
                    L1ded10:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x120);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0x58));
                        if (call.callGuest(8, r[25].uw[0], 0x1ded40))
                            return;
                    L1ded40:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 2)) << 4));
                        r[4].ud[0] = sx(call.sp() + 0x130);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe440;
                        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[6].ud[0] = sx(call.sp() + 0x110);
                        if (call.callGuest(8, 0x1217b8, 0x1ded78)) // sceVu0SubVector
                            return;
                    L1ded78:
                        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x130);
                        f[13] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x138);
                        if (call.callGuest(8, 0x11dd40, 0x1ded88)) // atan2f
                            return;
                    L1ded88:
                        f[20] = f[0];
                        r[17].ud[0] = sx(call.sp() + 0x124);
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                        f[12] = DC_MEMBER(FVector, y, call.ram, r[17].uw[0]);
                        f[13] = f[20];
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        f[14] = DC_MEMBER(MonsterSlot, rotation, call.ram, r[1].uw[0] - 0x1bac);
                        r[4] = {};
                        if (call.callGuest(8, 0x1239d0, 0x1dedcc)) // AngleInterpolate
                            return;
                    L1dedcc:
                        DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = f[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x120);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0x34));
                        if (call.callGuest(8, r[25].uw[0], 0x1dee00))
                            return;
                    L1dee00:
                        f[12] = DC_MEMBER(FVector, y, call.ram, r[17].uw[0]);
                        f[13] = f[20];
                        f[14] = gpWord(call, -0x7a64);
                        if (call.callGuest(8, 0x123b30, 0x1dee14)) // AngleCmp
                            return;
                    L1dee14:
                        if (r[2].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                            r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                            DC_MEMBER(MonsterSlot, rotation, call.ram, r[1].uw[0] - 0x1bac) = 0;
                        }
                    L1dee44:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe468;
                        r[3].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + r[1].uw[0]);
                        r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, muteki, call.ram, r[3].uw[0]));
                        if (sd(r[2].ud[0]) > 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            DC_MEMBER(MonsterSlot, muteki, call.ram, r[3].uw[0]) = r[2].uw[0];
                        }
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe478;
                        r[3].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + r[1].uw[0]);
                        r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, colOff, call.ram, r[3].uw[0]));
                        if (sd(r[2].ud[0]) > 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            DC_MEMBER(MonsterSlot, colOff, call.ram, r[3].uw[0]) = r[2].uw[0];
                        }
                        r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx((((r[7].uw[0] << 1) + r[7].uw[0]) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[4].uw[0] + 0x60000u);
                        r[3].ud[0] = sx(DC_MEMBER(MonsterShot, state, call.ram, r[1].uw[0] - 0x8c));
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[1].ud[0] = 0x50000;
                            r[1].ud[0] = r[1].ud[0] | 0xff50;
                            r[6].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[1].ud[0] = 0x50000;
                            r[1].ud[0] = r[1].ud[0] | 0xff60;
                            r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[3].ud[0] = sx((r[7].uw[0] << 2) + r[7].uw[0]);
                            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, shot, call.ram, r[1].uw[0] - 0x1b84)));
                            r[18].ud[0] = sx(w.dunMonsterData);
                            r[2].ud[0] = 0xa160;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                            r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                            r[7].ud[0] = sx(0xffffffff);
                            r[8] = r[7];
                            r[9] = {};
                            r[10] = {};
                            r[11] = r[7];
                            if (call.callGuest(8, 0x1add60, 0x1def50)) // CSHOT_E::Set
                                return;
                        L1def50:
                            r[1].ud[0] = sx(r[18].uw[0] + 0x30000u);
                            DC_MEMBER(CShotEffectPack, lastEffect, call.ram, r[1].uw[0] + 0x26e0) = r[17].uw[0];
                            r[4].ud[0] = sx(w.dunMonsterData);
                            r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            if (call.callGuest(8, 0x1ae5c0, 0x1def6c)) // CSHOT_E::SetUserID2
                                return;
                        L1def6c:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[1].ud[0] = sx(((((r[3].uw[0] << 1) + r[3].uw[0]) << 4) + r[21].uw[0]) + 0x60000u);
                            r[5].ud[0] = sx(DC_MEMBER(MonsterShot, dmg, call.ram, r[1].uw[0] - 0x88));
                            r[2].ud[0] = sx(0xffffffff);
                            if (r[5].ud[0] != r[2].ud[0])
                            {
                                r[4].ud[0] = sx(w.dunMonsterData);
                                if (call.callGuest(8, 0x1ae610, 0x1defa4)) // CSHOT_E::SetDmg
                                    return;
                            }
                        L1defa4:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx((((r[3].uw[0] << 1) + r[3].uw[0]) << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[2].uw[0] + 0x60000u);
                            DC_MEMBER(MonsterShot, state, call.ram, r[1].uw[0] - 0x8c) = 0;
                        }
                        r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx((((r[7].uw[0] << 1) + r[7].uw[0]) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[4].uw[0] + 0x60000u);
                        r[3].ud[0] = sx(DC_MEMBER(MonsterShot, state, call.ram, r[1].uw[0] + 0x274));
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[1].ud[0] = 0x60000;
                            r[1].ud[0] = r[1].ud[0] | 0x250;
                            r[6].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[1].ud[0] = 0x60000;
                            r[1].ud[0] = r[1].ud[0] | 0x260;
                            r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[3].ud[0] = sx((r[7].uw[0] << 2) + r[7].uw[0]);
                            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, shot2, call.ram, r[1].uw[0] - 0x1b82)));
                            r[18].ud[0] = sx(w.dunMonsterData);
                            r[2].ud[0] = 0xa160;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                            r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                            r[7].ud[0] = sx(0xffffffff);
                            r[8] = r[7];
                            r[9] = {};
                            r[10] = {};
                            r[11] = r[7];
                            if (call.callGuest(8, 0x1add60, 0x1df058)) // CSHOT_E::Set
                                return;
                        L1df058:
                            r[1].ud[0] = sx(r[18].uw[0] + 0x30000u);
                            DC_MEMBER(CShotEffectPack, lastEffect, call.ram, r[1].uw[0] + 0x26e0) = r[17].uw[0];
                            r[4].ud[0] = sx(w.dunMonsterData);
                            r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            if (call.callGuest(8, 0x1ae5c0, 0x1df074)) // CSHOT_E::SetUserID2
                                return;
                        L1df074:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[1].ud[0] = sx(((((r[3].uw[0] << 1) + r[3].uw[0]) << 4) + r[21].uw[0]) + 0x60000u);
                            r[5].ud[0] = sx(DC_MEMBER(MonsterShot, dmg, call.ram, r[1].uw[0] + 0x278));
                            r[2].ud[0] = sx(0xffffffff);
                            if (r[5].ud[0] != r[2].ud[0])
                            {
                                r[4].ud[0] = sx(w.dunMonsterData);
                                if (call.callGuest(8, 0x1ae610, 0x1df0ac)) // CSHOT_E::SetDmg
                                    return;
                            }
                        L1df0ac:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx((((r[3].uw[0] << 1) + r[3].uw[0]) << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[2].uw[0] + 0x60000u);
                            DC_MEMBER(MonsterShot, state, call.ram, r[1].uw[0] + 0x274) = 0;
                        }
                        r[4] = r[21];
                        if (call.callGuest(8, 0x1d8570, 0x1df0d8)) // CMonstorUnit::PalletStep
                            return;
                    L1df0d8:
                        r[4] = r[21];
                        if (call.callGuest(8, 0x1d8990, 0x1df0e4)) // CMonstorUnit::SoundCheck
                            return;
                    L1df0e4:
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                        r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                        r[4].ud[0] = sx(DC_MEMBER(MonsterSlot, state, call.ram, r[1].uw[0] - 0x1c30));
                        r[3].ud[0] = sx(0xffffffff);
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = sx(world().dunStatus);
                            r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[17].uw[0] + r[4].uw[0]) + 0x4340)));
                            r[3].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
                            r[2].ud[0] = 0xaa8;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + r[3].uw[0]);
                            r[19].ud[0] = sx(r[2].uw[0] + 0x450c);
                            r[18] = {};
                            r[5] = r[17];
                            if (call.callGuest(8, 0x1be4b0, 0x1df158)) // CDngStatusData::CheckDefaultWeapon
                                return;
                        L1df158:
                            if (r[2].ud[0] == 0)
                            {
                                r[18].ud[0] = 1;
                            }
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[19].uw[0])));
                            r[3].ud[0] = 0x10c;
                            if (r[4].ud[0] == r[3].ud[0])
                            {
                                r[4].ud[0] = sx(world().saveDataPtr);
                                r[5].ud[0] = 0x30;
                                if (call.callGuest(8, 0x158200, 0x1df184)) // CSaveData::GetGameFlag
                                    return;
                            L1df184:
                                if (r[2].ud[0] == 0)
                                {
                                    r[18].ud[0] = 1;
                                }
                            }
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                            r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                            r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, killedBy, call.ram, r[1].uw[0] - 0x1c2c));
                            if (r[3].ud[0] == r[17].ud[0])
                            {
                                if (r[18].ud[0] == 0)
                                {
                                    r[4] = r[19];
                                    if (call.callGuest(8, 0x232080, 0x1df1d4)) // GetWeaponMaxExp
                                        return;
                                L1df1d4:
                                    r[18] = r[2];
                                    r[8].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[6].ud[0] = sx((r[8].uw[0] << 2) + r[8].uw[0]);
                                    r[1].ud[0] = sx((((r[6].uw[0] + (r[6].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                                    r[7].ud[0] = sx(DC_MEMBER(MonsterSlot, points, call.ram, r[1].uw[0] - 0x1b80));
                                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, uraDungeon, call.ram, r[21].uw[0]));
                                    if (r[3].ud[0] != 0)
                                    {
                                        r[7].ud[0] = sx(r[7].uw[0] << 1);
                                    }
                                    r[6].ud[0] = sx((r[8].uw[0] << 3) + r[8].uw[0]);
                                    r[1].ud[0] = sx((((r[6].uw[0] + (r[6].uw[0] << 3)) << 4) + r[21].uw[0]) + 0x50000u);
                                    r[3].ud[0] = sx(DC_MEMBER(MonsterUnitWork, hitStatus, call.ram, r[1].uw[0] + 0x5754)) & 0x2000;
                                    if (r[3].ud[0] != 0)
                                    {
                                        f[1] = bozo::ps2f::fromInt(r[7].uw[0]);
                                        f[0] = gpWord(call, -0x7cf8);
                                        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                                        if (call.callGuest(8, 0x1110b0, 0x1df25c)) // fptosi
                                            return;
                                    L1df25c:
                                        r[7] = r[2];
                                    }
                                    r[1].ud[0] = sx(world().dunStatus + 0x10000u);
                                    r[4].ud[0] = sx(DC_MEMBER(CDngStatusData, limitZone, call.ram, r[1].uw[0] - 0x74f0));
                                    r[3].ud[0] = 0xa;
                                    if (r[4].ud[0] == r[3].ud[0])
                                    {
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, abs, call.ram, r[19].uw[0] + 0x14)));
                                        DC_MEMBER(WeaponHave, abs, call.ram, r[19].uw[0] + 0x14) = static_cast<uint16_t>(r[3].uw[0] - r[7].uw[0]);
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, abs, call.ram, r[19].uw[0] + 0x14)));
                                        if (sd(r[3].ud[0]) > 0)
                                            goto L1df314;
                                        DC_MEMBER(WeaponHave, abs, call.ram, r[19].uw[0] + 0x14) = static_cast<uint16_t>(0);
                                        goto L1df314;
                                    }
                                    if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x1df2a0)) // the port's ABS gain site (cheats)
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, abs, call.ram, r[19].uw[0] + 0x14)));
                                    r[1].ud[0] = sd(r[3].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[4].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
                                        r[3].ud[0] = sd(r[4].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                                        if (r[3].ud[0] == 0)
                                        {
                                            DC_MEMBER(WeaponHave, abs, call.ram, r[19].uw[0] + 0x14) = static_cast<uint16_t>(r[18].uw[0]);
                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[19].uw[0])));
                                            if (call.callGuest(8, 0x1d1000, 0x1df2d0)) // GetCommonItemDataSystemMsg
                                                return;
                                        L1df2d0:
                                            r[1].ud[0] = 0x1ea0000;
                                            dngMessMan(call.ram).itemName1 = r[2].uw[0];
                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, level, call.ram, r[19].uw[0] + 0x2)));
                                            r[1].ud[0] = 0x1ea0000;
                                            dngMessMan(call.ram).itemValue1 = r[3].uw[0];
                                            r[1].ud[0] = 0x1ea0000;
                                            dngMessMan(call.ram).messageId = 0x96;
                                            r[3].ud[0] = 0x1e0;
                                            r[1].ud[0] = 0x1ea0000;
                                            dngMessMan(call.ram).framesLeft = r[3].uw[0];
                                            r[1].ud[0] = 0x1ea0000;
                                            dngMessMan(call.ram).altWindow = 0;
                                            DC_MEMBER(WeaponHave, abs, call.ram, r[19].uw[0] + 0x14) = static_cast<uint16_t>(r[18].uw[0]);
                                            goto L1df314;
                                        }
                                        DC_MEMBER(WeaponHave, abs, call.ram, r[19].uw[0] + 0x14) = static_cast<uint16_t>(r[4].uw[0]);
                                    }
                                }
                            }
                        L1df314:
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx((r[4].uw[0] << 3) + r[4].uw[0]);
                            r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 3)) << 4) + r[21].uw[0]) + 0x50000u);
                            r[3].ud[0] = sx(DC_MEMBER(MonsterUnitWork, hitStatus, call.ram, r[1].uw[0] + 0x5754)) & 0x10;
                            if (r[3].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x437f0000;
                                f[12] = r[2].uw[0];
                                r[4].ud[0] = sx(world().dunStatus);
                                r[5] = r[17];
                                r[6].ud[0] = 0xa;
                                if (call.callGuest(8, 0x1be510, 0x1df364)) // CUserStatus::AddDrink
                                    return;
                            }
                        L1df364:
                            r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx((r[5].uw[0] << 2) + r[5].uw[0]);
                            r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                            r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, dropItem, call.ram, r[1].uw[0] - 0x1bf4));
                            if (sd(r[3].ud[0]) > 0)
                            {
                                r[2].ud[0] = 0x3510;
                                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = sx(call.sp() + 0x140);
                                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                                if (call.callGuest(8, r[25].uw[0], 0x1df3c0))
                                    return;
                            L1df3c0:
                                f[2] = 0x3fc00000;
                                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140), f[2]);
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                                f[1] = DC_MEMBER(MonsterSlot, height, call.ram, r[1].uw[0] - 0x1b78);
                                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x144) = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x144), f[1]);
                                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140), f[2]);
                                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140) = f[0];
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[4].ud[0] = sx(w.dunRandomItem);
                                r[5].ud[0] = sx(call.sp() + 0x140);
                                r[6].ud[0] = 1;
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                r[7].ud[0] = sx(DC_MEMBER(MonsterSlot, dropItem, call.ram, r[1].uw[0] - 0x1bf4));
                                r[8].ud[0] = sx(0xffffffff);
                                if (call.callGuest(8, 0x1d71f0, 0x1df458)) // CRandomItem::Set
                                    return;
                            L1df458:
                                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                                r[3].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                                DC_MEMBER(MonsterSlot, dropChance, call.ram, r[1].uw[0] - 0x1bf8) = 0;
                            }
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                            r[5].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[5].uw[0] + 0x20000u);
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, half040, call.ram, r[1].uw[0] - 0x1bf0)));
                            r[3].ud[0] = 2;
                            if (r[4].ud[0] != r[3].ud[0])
                            {
                                r[1].ud[0] = sx(r[5].uw[0] + 0x20000u);
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, half0DA, call.ram, r[1].uw[0] - 0x1b56)));
                                if (r[3].ud[0] != 0)
                                {
                                    r[1].ud[0] = sx(r[5].uw[0] + 0x20000u);
                                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, dropItem2, call.ram, r[1].uw[0] - 0x1b90)));
                                    r[2].ud[0] = 0x2a0000;
                                    r[4].ud[0] = 0x29cf90;
                                    if (call.callGuest(8, 0x104698, 0x1df4e4)) // printf
                                        return;
                                L1df4e4:
                                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                    r[4].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, dropItem2, call.ram, r[1].uw[0] - 0x1b90)));
                                    r[3].ud[0] = sx(0xffffffff);
                                    if (r[2].ud[0] == r[3].ud[0])
                                    {
                                        r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, item0E0, call.ram, r[1].uw[0] - 0x1b50)));
                                        if (r[2].ud[0] != r[3].ud[0])
                                        {
                                            if (call.callGuest(8, 0x1046f8, 0x1df534)) // rand
                                                return;
                                        L1df534:
                                            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                                            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x42c80000u, f[1]), 0x4f000000u);
                                            r[2].ud[0] = 0x41200000;
                                            f[0] = r[2].uw[0];
                                            {
                                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                                call.leaveCondition(c);
                                                if (!c)
                                                    goto L1df5b0;
                                            }
                                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                            r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, item0E0, call.ram, r[1].uw[0] - 0x1b50)));
                                            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                                            DC_MEMBER(MonsterSlot, dropItem2, call.ram, r[1].uw[0] - 0x1b90) = static_cast<uint16_t>(r[2].uw[0]);
                                        }
                                    }
                                L1df5b0:
                                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                    r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, dropItem2, call.ram, r[1].uw[0] - 0x1b90)));
                                    r[2].ud[0] = sx(0xffffffff);
                                    if (r[4].ud[0] != r[2].ud[0])
                                    {
                                        if (call.callGuest(8, 0x1b5680, 0x1df5ec)) // SetGateKeyStack
                                            return;
                                    L1df5ec:
                                        if (r[2].ud[0] == 0)
                                            goto L1df7ac;
                                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                        r[2].ud[0] = 0x3510;
                                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                        r[1].ud[0] = 0x10000;
                                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                        r[5].ud[0] = sx(call.sp() + 0x150);
                                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                                        if (call.callGuest(8, r[25].uw[0], 0x1df624))
                                            return;
                                    L1df624:
                                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                        r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                                        f[1] = DC_MEMBER(MonsterSlot, height, call.ram, r[1].uw[0] - 0x1b78);
                                        f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x154), f[1]);
                                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x154) = f[0];
                                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                        r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, dropItem2, call.ram, r[1].uw[0] - 0x1b90)));
                                        r[4].ud[0] = sx(w.dunRandomItem);
                                        r[5].ud[0] = sx(call.sp() + 0x150);
                                        r[6].ud[0] = 1;
                                        r[7].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x1d71f0, 0x1df698)) // CRandomItem::Set
                                            return;
                                    L1df698:
                                    }
                                    else
                                    {
                                        r[4] = r[21];
                                        if (call.callGuest(8, 0x1d9d60, 0x1df6ac)) // CMonstorUnit::SelectAttachi
                                            return;
                                    L1df6ac:
                                        r[17] = r[2];
                                        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                        r[4].ud[0] = sx((r[5].uw[0] << 2) + r[5].uw[0]);
                                        r[6].ud[0] = sx((r[4].uw[0] + (r[4].uw[0] << 2)) << 4);
                                        r[1].ud[0] = sx((r[6].uw[0] + r[21].uw[0]) + 0x20000u);
                                        r[4].ud[0] = sx(DC_MEMBER(MonsterSlot, killedBy, call.ram, r[1].uw[0] - 0x1c2c));
                                        r[3].ud[0] = sx(0xffffffff);
                                        if (r[4].ud[0] == r[3].ud[0])
                                        {
                                            if (r[17].ud[0] != r[3].ud[0])
                                            {
                                                r[2].ud[0] = 0x3510;
                                                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                                                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                                r[1].ud[0] = 0x10000;
                                                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                r[5].ud[0] = sx(call.sp() + 0x160);
                                                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                                                if (call.callGuest(8, r[25].uw[0], 0x1df718))
                                                    return;
                                            L1df718:
                                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                                f[1] = DC_MEMBER(MonsterSlot, height, call.ram, r[1].uw[0] - 0x1b78);
                                                f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x164), f[1]);
                                                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x164) = f[0];
                                                r[4].ud[0] = sx(w.dunRandomItem);
                                                r[5].ud[0] = sx(call.sp() + 0x160);
                                                r[6].ud[0] = 1;
                                                r[7].ud[0] = sx(0xffffffff);
                                                r[8] = r[17];
                                                if (call.callGuest(8, 0x1d71f0, 0x1df768)) // CRandomItem::Set
                                                    return;
                                            L1df768:
                                                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                                r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                                                r[3].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]);
                                                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                                                DC_MEMBER(MonsterSlot, dropItem2, call.ram, r[1].uw[0] - 0x1b90) = static_cast<uint16_t>(r[17].uw[0]);
                                                goto L1df7ac;
                                            }
                                        }
                                        r[4].ud[0] = sx(0xffffffff);
                                        r[3].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
                                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                                        DC_MEMBER(MonsterSlot, dropItem2, call.ram, r[1].uw[0] - 0x1b90) = static_cast<uint16_t>(r[4].uw[0]);
                                    }
                                L1df7ac:
                                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                                    r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, dropItem2, call.ram, r[1].uw[0] - 0x1b90)));
                                    r[3].ud[0] = sx(0xffffffff);
                                    if (r[4].ud[0] == r[3].ud[0])
                                    {
                                        if (call.callGuest(8, 0x1046f8, 0x1df7e8)) // rand
                                            return;
                                    L1df7e8:
                                        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                                        f[1] = bozo::fmul(call.ctx, 0x42c80000u, f[1]);
                                        r[2].ud[0] = 0x4f000000;
                                        f[0] = r[2].uw[0];
                                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                        if (call.callGuest(8, 0x1110b0, 0x1df81c)) // fptosi
                                            return;
                                    L1df81c:
                                        r[18].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                        r[4].ud[0] = sx((r[18].uw[0] << 2) + r[18].uw[0]);
                                        r[4].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]);
                                        r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                        r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, dropChance, call.ram, r[1].uw[0] - 0x1bf8));
                                        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                        if (r[1].ud[0] != 0)
                                        {
                                            r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                            r[17].ud[0] = sx(DC_MEMBER(MonsterSlot, dropAmount, call.ram, r[1].uw[0] - 0x1bfc));
                                            if (call.callGuest(8, 0x1046f8, 0x1df864)) // rand
                                                return;
                                        L1df864:
                                            f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[17].uw[0]), bozo::ps2f::fromInt(r[2].uw[0]));
                                            f[1] = bozo::fdiv(call.ctx, f[1], 0x40000000u);
                                            r[2].ud[0] = 0x4f000000;
                                            f[0] = r[2].uw[0];
                                            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                            if (call.callGuest(8, 0x1110b0, 0x1df8a8)) // fptosi
                                                return;
                                        L1df8a8:
                                            r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                                            r[3].ud[0] = sx((r[18].uw[0] << 3) + r[18].uw[0]);
                                            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 3)) << 4) + r[21].uw[0]) + 0x50000u);
                                            r[3].ud[0] = sx(DC_MEMBER(MonsterUnitWork, hitStatus, call.ram, r[1].uw[0] + 0x5754));
                                            r[2].ud[0] = r[3].ud[0] & 0x2;
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[17].ud[0] = sx(r[17].uw[0] << 1);
                                            }
                                            r[2].ud[0] = r[3].ud[0] & 0x4;
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[2].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[4] = r[17];
                                                    if (call.callGuest(8, 0x1103f0, 0x1df904)) // litodp
                                                        return;
                                                L1df904:
                                                    r[3].ud[0] = 0x3fe00000;
                                                    r[5].ud[0] = r[3].ud[0] << 32;
                                                    r[4] = r[2];
                                                    if (call.callGuest(8, 0x10fe78, 0x1df918)) // dpmul
                                                        return;
                                                L1df918:
                                                    r[4] = r[2];
                                                    if (call.callGuest(8, 0x1104a8, 0x1df924)) // dptoli
                                                        return;
                                                L1df924:
                                                    r[17] = r[2];
                                                }
                                            }
                                            r[2].ud[0] = 0x3510;
                                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
                                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                            r[1].ud[0] = 0x10000;
                                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                            r[5].ud[0] = sx(call.sp() + 0x170);
                                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                                            if (call.callGuest(8, r[25].uw[0], 0x1df954))
                                                return;
                                        L1df954:
                                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                            r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                            f[1] = DC_MEMBER(MonsterSlot, height, call.ram, r[1].uw[0] - 0x1b78);
                                            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x174), f[1]);
                                            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x174) = f[0];
                                            r[4].ud[0] = sx(w.dunRandomItem);
                                            r[5].ud[0] = sx(call.sp() + 0x170);
                                            r[6].ud[0] = 1;
                                            r[7] = r[17];
                                            r[8].ud[0] = sx(0xffffffff);
                                            if (call.callGuest(8, 0x1d71f0, 0x1df9a4)) // CRandomItem::Set
                                                return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            L1df9a4:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1df9a8:
                r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1dd838))
                    return;
            }
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x180, saves);
    }
    DC_RESUMES(0x1dd540, 0x1dd578, 0x1dd680, 0x1dd78c, 0x1dd5a8, 0x1dd984, 0x1ddaac, 0x1ddc14, 0x1ddc6c, 0x1ddcb4,
               0x1dddd0, 0x1ddde0, 0x1dde1c, 0x1dde70, 0x1ddd68, 0x1ddefc, 0x1ddf08, 0x1ddf5c, 0x1ddfa4, 0x1ddff4,
               0x1de088, 0x1de0e4, 0x1de124, 0x1de18c, 0x1de1ec, 0x1de310, 0x1de34c, 0x1de4ec, 0x1de594, 0x1de7a8,
               0x1de808, 0x1de894, 0x1de8c4, 0x1de930, 0x1de980, 0x1de9d8, 0x1dea40, 0x1dec48, 0x1deca4, 0x1ded10,
               0x1ded40, 0x1ded78, 0x1ded88, 0x1dedcc, 0x1dee00, 0x1dee14, 0x1def50, 0x1def6c, 0x1defa4, 0x1df058,
               0x1df074, 0x1df0ac, 0x1df0d8, 0x1df0e4, 0x1df158, 0x1df184, 0x1df1d4, 0x1df25c, 0x1df2d0, 0x1df364,
               0x1df3c0, 0x1df458, 0x1df4e4, 0x1df534, 0x1df5ec, 0x1df624, 0x1df698, 0x1df6ac, 0x1df718, 0x1df768,
               0x1df7e8, 0x1df81c, 0x1df864, 0x1df8a8, 0x1df904, 0x1df918, 0x1df924, 0x1df954, 0x1df9a4, 0x1dd838);

    // void CMonstorUnit::CheckDmg(): the monsters hit: the damage, its elements, the hit values shown. The HP's
    // subtraction (0x1DC3F4) stays the port's cheats' hook.
    DC_ROUTINE(0x1d9f10, "CheckDmg__12CMonstorUnitFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1da0a0: goto L1da0a0;
        case 0x1da14c: goto L1da14c;
        case 0x1da17c: goto L1da17c;
        case 0x1da1b8: goto L1da1b8;
        case 0x1da1cc: goto L1da1cc;
        case 0x1da1f4: goto L1da1f4;
        case 0x1da258: goto L1da258;
        case 0x1da2b4: goto L1da2b4;
        case 0x1da2c8: goto L1da2c8;
        case 0x1da2dc: goto L1da2dc;
        case 0x1da2f0: goto L1da2f0;
        case 0x1da318: goto L1da318;
        case 0x1d9f8c: goto L1d9f8c;
        case 0x1da830: goto L1da830;
        case 0x1da898: goto L1da898;
        case 0x1da8c8: goto L1da8c8;
        case 0x1da8fc: goto L1da8fc;
        case 0x1da918: goto L1da918;
        case 0x1daaa8: goto L1daaa8;
        case 0x1daa5c: goto L1daa5c;
        case 0x1dab38: goto L1dab38;
        case 0x1dac3c: goto L1dac3c;
        case 0x1dad24: goto L1dad24;
        case 0x1dad34: goto L1dad34;
        case 0x1dad74: goto L1dad74;
        case 0x1dada8: goto L1dada8;
        case 0x1dae9c: goto L1dae9c;
        case 0x1daf4c: goto L1daf4c;
        case 0x1daf98: goto L1daf98;
        case 0x1dafc0: goto L1dafc0;
        case 0x1dac60: goto L1dac60;
        case 0x1db0e4: goto L1db0e4;
        case 0x1db200: goto L1db200;
        case 0x1db234: goto L1db234;
        case 0x1db274: goto L1db274;
        case 0x1db2ac: goto L1db2ac;
        case 0x1db300: goto L1db300;
        case 0x1db390: goto L1db390;
        case 0x1db468: goto L1db468;
        case 0x1db478: goto L1db478;
        case 0x1db4b8: goto L1db4b8;
        case 0x1db4ec: goto L1db4ec;
        case 0x1db618: goto L1db618;
        case 0x1db668: goto L1db668;
        case 0x1db788: goto L1db788;
        case 0x1db7b4: goto L1db7b4;
        case 0x1db81c: goto L1db81c;
        case 0x1db934: goto L1db934;
        case 0x1dbdcc: goto L1dbdcc;
        case 0x1dbddc: goto L1dbddc;
        case 0x1dbe24: goto L1dbe24;
        case 0x1dbe88: goto L1dbe88;
        case 0x1dbe9c: goto L1dbe9c;
        case 0x1dc1b4: goto L1dc1b4;
        case 0x1dc268: goto L1dc268;
        case 0x1dc274: goto L1dc274;
        case 0x1dc294: goto L1dc294;
        case 0x1dc300: goto L1dc300;
        case 0x1dc3c4: goto L1dc3c4;
        case 0x1dc484: goto L1dc484;
        case 0x1dc610: goto L1dc610;
        case 0x1dc624: goto L1dc624;
        case 0x1dc670: goto L1dc670;
        case 0x1dc780: goto L1dc780;
        case 0x1da96c: goto L1da96c;
        default: break;
        }
        call.open(0x270, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[16] = {};
        r[23] = {};
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
        r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[4].uw[0]) + 0x20000u);
        r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer08, call.ram, r[1].uw[0] - 0x1c28));
        if (sd(r[2].ud[0]) <= 0)
        {
            r[17] = {};
            goto L1da31c;
            for (;;)
            {
            L1d9f8c:
                r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = 0x350;
                r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
                r[19].ud[0] = sx(r[17].uw[0] << 2);
                r[3].ud[0] = sx(r[19].uw[0] + (r[8].uw[0] + r[21].uw[0]));
                r[1].ud[0] = sx(r[3].uw[0] + 0x60000u);
                r[2].ud[0] = sx(DC_ELEMENT(DamageCols, used, call.ram, r[1].uw[0] - 0x59b0));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                    f[1] = DC_MEMBER(MonsterModel, charas[0].motionFrame, call.ram, r[1].uw[0] - 0x40);
                    r[1].ud[0] = sx(r[3].uw[0] + 0x60000u);
                    f[0] = DC_ELEMENT(DamageCols, frameFrom, call.ram, r[1].uw[0] - 0x5a30);
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1da318;
                    }
                    r[1].ud[0] = sx(r[3].uw[0] + 0x60000u);
                    f[0] = DC_ELEMENT(DamageCols, frameTo, call.ram, r[1].uw[0] - 0x59f0);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1da318;
                    }
                    r[1].ud[0] = sx(r[3].uw[0] + 0x60000u);
                    r[6].ud[0] = sx(DC_ELEMENT(DamageCols, damage, call.ram, r[1].uw[0] - 0x5b30));
                    r[3].ud[0] = sx((r[7].uw[0] << 2) + r[7].uw[0]);
                    r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                    r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, bin2, call.ram, r[1].uw[0] - 0x1c20));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[6].ud[0] = sx(r[6].uw[0] << 1);
                    }
                    r[4].ud[0] = sx(r[21].uw[0] + r[8].uw[0]);
                    r[3].ud[0] = sx(r[4].uw[0] + (r[17].uw[0] << 4));
                    r[2].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
                    f[13] = 0;
                    r[4].ud[0] = sx(world().dunCollision);
                    r[1].ud[0] = 0x50000;
                    r[1].ud[0] = r[1].ud[0] | 0xa350;
                    r[5].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[7].ud[0] = 2;
                    r[1].ud[0] = sx(r[2].uw[0] + 0x60000u);
                    f[12] = DC_ELEMENT(DamageCols, radius, call.ram, r[1].uw[0] - 0x5b70);
                    r[8].ud[0] = 1;
                    r[1].ud[0] = sx(r[2].uw[0] + 0x60000u);
                    r[9].ud[0] = sx(DC_ELEMENT(DamageCols, kind, call.ram, r[1].uw[0] - 0x5af0));
                    r[1].ud[0] = sx(r[2].uw[0] + 0x60000u);
                    r[10].ud[0] = sx(DC_ELEMENT(DamageCols, attribute, call.ram, r[1].uw[0] - 0x5a70));
                    r[11] = {};
                    if (call.callGuest(8, 0x1b57a0, 0x1da0a0)) // CCollisionData::Set
                        return;
                L1da0a0:
                    r[18] = r[2];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[6].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) + 0xc8);
                    r[7].ud[0] = sx(world().dunCollision);
                    r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[7].uw[0]));
                    DC_MEMBER(CollisionEntry, tagKind, call.ram, ((((r[3].uw[0] << 2) + r[3].uw[0]) << 5) + r[7].uw[0]) + 0x58) = r[6].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[7].uw[0]));
                    DC_MEMBER(CollisionEntry, tagId, call.ram, ((((r[3].uw[0] << 2) + r[3].uw[0]) << 5) + r[7].uw[0]) + 0x60) = r[17].uw[0];
                    r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = 0x350;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
                    r[6].ud[0] = sx(r[19].uw[0] + (r[2].uw[0] + r[21].uw[0]));
                    r[1].ud[0] = sx(r[6].uw[0] + 0x60000u);
                    r[3].ud[0] = sx(DC_ELEMENT(DamageCols, kind, call.ram, r[1].uw[0] - 0x5af0));
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = sx(r[6].uw[0] + 0x60000u);
                        f[20] = DC_ELEMENT(DamageCols, knockAngle, call.ram, r[1].uw[0] - 0x5ab0);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::eq(f[0], f[20]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1da1fc;
                        }
                        r[4].ud[0] = sx(call.sp() + 0x110);
                        r[2].ud[0] = 0x1ea0000;
                        r[5].ud[0] = 0x1ea1d30;
                        if (call.callGuest(8, 0x121830, 0x1da14c)) // sceVu0CopyVector
                            return;
                    L1da14c:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x120);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1da17c))
                            return;
                    L1da17c:
                        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x110) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x110), DC_MEMBER(FVector, x, call.ram, call.sp() + 0x120));
                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x114) = 0;
                        f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x118);
                        f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0x128));
                        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x118) = f[0];
                        r[2].ud[0] = 0x3f800000;
                        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x11c) = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0x110);
                        r[5] = r[4];
                        if (call.callGuest(8, 0x121648, 0x1da1b8)) // sceVu0Normalize
                            return;
                    L1da1b8:
                        r[19].ud[0] = sx(world().dunCollision);
                        r[4].ud[0] = sx(call.sp() + 0x250);
                        r[5].ud[0] = sx(call.sp() + 0x110);
                        if (call.callGuest(8, 0x121648, 0x1da1cc)) // sceVu0Normalize
                            return;
                    L1da1cc:
                        r[3].ud[0] = sx(r[19].uw[0] + (((r[18].uw[0] << 2) + r[18].uw[0]) << 5));
                        r[2].ud[0] = 0x3f800000;
                        f[12] = r[2].uw[0];
                        r[4].ud[0] = sx(r[3].uw[0] + 0x20);
                        r[5].ud[0] = sx(call.sp() + 0x250);
                        if (call.callGuest(8, 0x122118, 0x1da1f4)) // sceVu0ScaleVectorXYZ
                            return;
                    L1da1f4:
                        goto L1da318;
                    L1da1fc:
                        r[2].ud[0] = 0x43340000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1da228;
                        }
                        r[2].ud[0] = 0x43b40000;
                        f[0] = r[2].uw[0];
                        f[20] = bozo::fsub(call.ctx, f[20], f[0]);
                    L1da228:
                        f[0] = gpWord(call, -0x7e88);
                        f[20] = bozo::fmul(call.ctx, f[0], f[20]);
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotation, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0x78));
                        if (call.callGuest(8, r[25].uw[0], 0x1da258))
                            return;
                    L1da258:
                        f[20] = bozo::fadd(call.ctx, f[20], word(call, r[2].uw[0] + 0x4));
                        f[0] = gpWord(call, -0x7a88);
                        {
                            const bool c = bozo::ps2f::le(f[20], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1da278;
                        }
                        f[20] = bozo::fsub(call.ctx, f[20], f[0]);
                    L1da278:
                        f[0] = gpWord(call, -0x7a84);
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1da294;
                        }
                        f[0] = gpWord(call, -0x7a80);
                        f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                    L1da294:
                        r[2].ud[0] = 0x290000;
                        r[2].ud[0] = 0x291820;
                        r[3].ud[0] = sx(call.sp() + 0x130);
                        lq(call.ram, r[2].uw[0], &r[2]);
                        sq(call.ram, r[3].uw[0], &r[2]);
                        r[4].ud[0] = sx(call.sp() + 0x180);
                        if (call.callGuest(8, 0x1218a8, 0x1da2b4)) // sceVu0UnitMatrix
                            return;
                    L1da2b4:
                        r[4].ud[0] = sx(call.sp() + 0x140);
                        r[5].ud[0] = sx(call.sp() + 0x180);
                        f[12] = f[20];
                        if (call.callGuest(8, 0x121a98, 0x1da2c8)) // sceVu0RotMatrixY
                            return;
                    L1da2c8:
                        r[4].ud[0] = sx(call.sp() + 0x130);
                        r[5].ud[0] = sx(call.sp() + 0x140);
                        r[6] = r[4];
                        if (call.callGuest(8, 0x121588, 0x1da2dc)) // sceVu0ApplyMatrix
                            return;
                    L1da2dc:
                        r[19].ud[0] = sx(world().dunCollision);
                        r[4].ud[0] = sx(call.sp() + 0x260);
                        r[5].ud[0] = sx(call.sp() + 0x130);
                        if (call.callGuest(8, 0x121648, 0x1da2f0)) // sceVu0Normalize
                            return;
                    L1da2f0:
                        r[3].ud[0] = sx(r[19].uw[0] + (((r[18].uw[0] << 2) + r[18].uw[0]) << 5));
                        r[2].ud[0] = 0x3f800000;
                        f[12] = r[2].uw[0];
                        r[4].ud[0] = sx(r[3].uw[0] + 0x20);
                        r[5].ud[0] = sx(call.sp() + 0x260);
                        if (call.callGuest(8, 0x122118, 0x1da318)) // sceVu0ScaleVectorXYZ
                            return;
                    }
                }
            L1da318:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1da31c:
                r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1d9f8c))
                    return;
            }
        }
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
        r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
        r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, life, call.ram, r[1].uw[0] - 0x1c0c));
        if (sd(r[2].ud[0]) <= 0)
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xe3d8;
            r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer08, call.ram, r[3].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                DC_MEMBER(MonsterSlot, timer08, call.ram, r[3].uw[0]) = 0;
                r[4].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, half0F4, call.ram, r[1].uw[0] - 0x1b3c) = static_cast<uint16_t>(r[4].uw[0]);
            }
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            DC_MEMBER(MonsterSlot, dmgId, call.ram, r[1].uw[0] - 0x1b6c) = 0xffffffff;
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer08, call.ram, r[1].uw[0] - 0x1c28));
            if (sd(r[2].ud[0]) > 0)
            {
                r[6].ud[0] = 0x43200000;
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, tintR, call.ram, r[1].uw[0] - 0x1ae0) = r[6].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, tintG, call.ram, r[1].uw[0] - 0x1adc) = r[6].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, tintB, call.ram, r[1].uw[0] - 0x1ad8) = r[6].uw[0];
                r[2].ud[0] = 1;
                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[6].ud[0] = sx((r[6].uw[0] << 2) + r[6].uw[0]);
                r[1].ud[0] = sx((((r[6].uw[0] + (r[6].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, tintOn, call.ram, r[1].uw[0] - 0x1ad0) = r[2].uw[0];
                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[6].ud[0] = sx((r[6].uw[0] << 2) + r[6].uw[0]);
                r[6].ud[0] = sx(((r[6].uw[0] + (r[6].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, timer08, call.ram, r[1].uw[0] - 0x1c28) - 0x1);
                r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, timer08, call.ram, r[1].uw[0] - 0x1c28) = r[3].uw[0];
                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[6].ud[0] = sx((r[6].uw[0] << 2) + r[6].uw[0]);
                r[6].ud[0] = sx(((r[6].uw[0] + (r[6].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, timer08, call.ram, r[1].uw[0] - 0x1c28));
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = sx(r[6].uw[0] + 0x20000u);
                    DC_MEMBER(MonsterSlot, half0F4, call.ram, r[1].uw[0] - 0x1b3c) = static_cast<uint16_t>(r[2].uw[0]);
                }
            }
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer14, call.ram, r[1].uw[0] - 0x1c1c));
            if (sd(r[2].ud[0]) > 0)
            {
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, tintR, call.ram, r[1].uw[0] - 0x1ae0) = 0x41c80000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, tintG, call.ram, r[1].uw[0] - 0x1adc) = 0x42160000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, tintB, call.ram, r[1].uw[0] - 0x1ad8) = 0x427f0000;
                r[6].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, tintOn, call.ram, r[1].uw[0] - 0x1ad0) = r[6].uw[0];
            }
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, bin2, call.ram, r[1].uw[0] - 0x1c20));
            if (sd(r[2].ud[0]) > 0)
            {
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, tintR, call.ram, r[1].uw[0] - 0x1ae0) = 0x42ff0000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, tintG, call.ram, r[1].uw[0] - 0x1adc) = 0x42a00000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, tintB, call.ram, r[1].uw[0] - 0x1ad8) = 0x41700000;
                r[6].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, tintOn, call.ram, r[1].uw[0] - 0x1ad0) = r[6].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, bin2, call.ram, r[1].uw[0] - 0x1c20) - 0x1);
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, bin2, call.ram, r[1].uw[0] - 0x1c20) = r[2].uw[0];
            }
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer0C, call.ram, r[1].uw[0] - 0x1c24));
            if (sd(r[2].ud[0]) > 0)
            {
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, tintR, call.ram, r[1].uw[0] - 0x1ae0) = 0x423c0000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, tintG, call.ram, r[1].uw[0] - 0x1adc) = 0x3f000000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, tintB, call.ram, r[1].uw[0] - 0x1ad8) = 0x427f0000;
                r[6].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, tintOn, call.ram, r[1].uw[0] - 0x1ad0) = r[6].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer0C, call.ram, r[1].uw[0] - 0x1c24) - 0x1);
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, timer0C, call.ram, r[1].uw[0] - 0x1c24) = r[2].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe3dc;
                r[3].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + r[1].uw[0]);
                r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer0C, call.ram, r[3].uw[0]));
                if (r[2].ud[0] == 0)
                {
                    DC_MEMBER(MonsterSlot, timer0C, call.ram, r[3].uw[0]) = 0xb4;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[2].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 4);
                    r[17].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = sx(r[17].uw[0] + 0x20000u);
                    f[1] = bozo::ps2f::fromInt(DC_MEMBER(MonsterSlot, maxLife, call.ram, r[1].uw[0] - 0x1c10));
                    f[0] = gpWord(call, -0x7f80);
                    f[20] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[1].ud[0] = sx(r[17].uw[0] + 0x20000u);
                    r[16].ud[0] = sx(DC_MEMBER(MonsterSlot, life, call.ram, r[1].uw[0] - 0x1c0c));
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x1da830)) // fptosi
                        return;
                L1da830:
                    r[1].ud[0] = sx(r[17].uw[0] + 0x20000u);
                    DC_MEMBER(MonsterSlot, life, call.ram, r[1].uw[0] - 0x1c0c) = r[16].uw[0] - r[2].uw[0];
                    r[16].ud[0] = 1;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe3f4;
                    r[3].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + r[1].uw[0]);
                    r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, life, call.ram, r[3].uw[0]));
                    if (sd(r[2].ud[0]) <= 0)
                    {
                        DC_MEMBER(MonsterSlot, life, call.ram, r[3].uw[0]) = 0;
                        r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, liveCount, call.ram, r[21].uw[0]) - 0x1);
                        DC_FIELD(CMonstorUnit, liveCount, call.ram, r[21].uw[0]) = r[2].uw[0];
                        r[16].ud[0] = 2;
                        r[4].ud[0] = sx(world().dunStatus);
                        if (call.callGuest(8, 0x1bf700, 0x1da898)) // CDngStatusData::AddKills
                            return;
                    }
                L1da898:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x1c0);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1da8c8))
                        return;
                L1da8c8:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                    f[1] = DC_MEMBER(MonsterModel, charas[0].shopTalkScale, call.ram, r[1].uw[0] - 0x27c);
                    f[0] = bozo::fadd(call.ctx, word(call, call.sp() + 0x1c4), f[1]);
                    word(call, call.sp() + 0x1c4) = f[0];
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x1da8fc)) // fptosi
                        return;
                L1da8fc:
                    r[4].ud[0] = sx(w.dunHitValues);
                    r[5].ud[0] = sx(call.sp() + 0x1c0);
                    r[6] = r[2];
                    r[7] = {};
                    r[8] = {};
                    if (call.callGuest(8, 0x1b6300, 0x1da918)) // HitValueEntry
                        return;
                }
            }
        L1da918:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, muteki, call.ram, r[1].uw[0] - 0x1b98));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2] = r[16];
                goto L1dc7d8;
            }
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            DC_MEMBER(MonsterSlot, wordE4, call.ram, r[1].uw[0] - 0x1b4c) = 0;
            DC_MEMBER(CheckDmgFrame, hit, call.ram, call.sp() + 0xb0) = 0;
            goto L1dc7c4;
        L1da96c:
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[7].uw[0] << 3) + r[7].uw[0]);
            r[6].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 3)) << 4);
            r[5].ud[0] = sx(DC_MEMBER(CheckDmgFrame, hit, call.ram, call.sp() + 0xb0) << 2);
            r[3].ud[0] = sx(r[5].uw[0] + (r[6].uw[0] + r[21].uw[0]));
            r[1].ud[0] = sx(r[3].uw[0] + 0x50000u);
            r[2].ud[0] = sx(DC_MEMBER(CMonstorUnit, work[0].used[0], call.ram, r[1].uw[0] + 0x5450));
            if (r[2].ud[0] == 0)
                goto L1dc7b8;
            r[4].ud[0] = 1;
            r[1].ud[0] = sx(r[3].uw[0] + 0x50000u);
            f[2] = DC_MEMBER(CMonstorUnit, work[0].frameFrom[0], call.ram, r[1].uw[0] + 0x53d0);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::eq(f[0], f[2]);
                call.leaveCondition(c);
                if (c)
                    goto L1daa18;
            }
            r[2].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
            f[1] = DC_MEMBER(MonsterModel, charas[0].motionFrame, call.ram, r[1].uw[0] - 0x40);
            {
                const bool c = bozo::ps2f::lt(f[2], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1daa14;
            }
            r[1].ud[0] = sx(r[3].uw[0] + 0x50000u);
            f[0] = DC_MEMBER(CMonstorUnit, work[0].frameTo[0], call.ram, r[1].uw[0] + 0x5410);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1daa18;
            }
        L1daa14:
            r[4] = {};
        L1daa18:
            if (r[4].ud[0] == 0)
                goto L1dc7b8;
            r[3].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
            r[1].ud[0] = sx((r[5].uw[0] + r[3].uw[0]) + 0x50000u);
            f[20] = DC_MEMBER(CMonstorUnit, work[0].radius[0], call.ram, r[1].uw[0] + 0x5390);
            r[30].ud[0] = sx(DC_MEMBER(CheckDmgFrame, hit, call.ram, call.sp() + 0xb0) << 4);
            r[2].ud[0] = sx(r[3].uw[0] + r[30].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = r[1].ud[0] | 0x5250;
            r[20].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[17].ud[0] = sx(world().dunCollision);
            r[18] = {};
            goto L1daad0;
            for (;;)
            {
            L1daa5c:
                r[3].ud[0] = sx(r[18].uw[0] << 2);
                r[2].ud[0] = sx(DC_ELEMENT(CCollisionData, used, call.ram, (r[3].uw[0] + r[17].uw[0]) + 0x3c00));
                if (r[2].ud[0] != 0)
                {
                    r[19].ud[0] = sx((r[3].uw[0] + r[18].uw[0]) << 5);
                    r[5].ud[0] = sx(r[19].uw[0] + r[17].uw[0]);
                    r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, targetMask, call.ram, r[5].uw[0] + 0x48)) & 0x2;
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, hitTimer, call.ram, r[5].uw[0] + 0x70));
                        r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, hitInterval, call.ram, r[5].uw[0] + 0x74));
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[4] = r[20];
                            if (call.callGuest(8, 0x123590, 0x1daaa8)) // DistVector
                                return;
                        L1daaa8:
                            r[2].ud[0] = sx(r[19].uw[0] + r[17].uw[0]);
                            f[1] = bozo::fadd(call.ctx, f[20], DC_MEMBER(CollisionEntry, radius, call.ram, r[2].uw[0] + 0x3c));
                            {
                                const bool c = bozo::ps2f::le(f[0], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1daacc;
                            }
                            goto L1daae0;
                        }
                    }
                }
            L1daacc:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1daad0:
                r[2].ud[0] = sd(r[18].ud[0]) < 96 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1daa5c))
                    return;
            }
            r[18].ud[0] = sx(0xffffffff);
        L1daae0:
            r[5] = {};
            r[2].ud[0] = sx(0xffffffff);
            if (r[18].ud[0] != r[2].ud[0])
            {
                r[4].ud[0] = sx(world().dunCollision);
                r[7].ud[0] = sx(((r[18].uw[0] << 2) + r[18].uw[0]) << 5);
                r[2].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, ownerUnit, call.ram, r[2].uw[0] + 0x5c));
                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                if (r[3].ud[0] == r[6].ud[0])
                {
                    r[5].ud[0] = 1;
                }
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (r[3].ud[0] != r[6].ud[0])
                    {
                        r[17].ud[0] = sx(r[4].uw[0] + r[7].uw[0]);
                        if (call.callGuest(8, 0x1046f8, 0x1dab38)) // rand
                            return;
                    L1dab38:
                        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                        f[0] = 0x4f000000;
                        f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x42c80000u, f[1]), f[0]);
                        r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, r[17].uw[0] + 0x50)) & 0x1000;
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                            r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, statusChance, call.ram, r[1].uw[0] - 0x1b52)));
                            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1dac3c;
                            }
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xe3e0;
                            r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, bin2, call.ram, r[3].uw[0]));
                            if (r[2].ud[0] == 0)
                            {
                                DC_MEMBER(MonsterSlot, bin2, call.ram, r[3].uw[0]) = 0x708;
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                                DC_MEMBER(MonsterSlot, timer0C, call.ram, r[1].uw[0] - 0x1c24) = 0;
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                DC_MEMBER(MonsterSlot, timer14, call.ram, r[1].uw[0] - 0x1c1c) = 0;
                                r[4].ud[0] = 0x6f;
                                r[5].ud[0] = sx(0xffffffff);
                                r[6] = {};
                                if (call.callGuest(8, 0x15a6b0, 0x1dac3c)) // SndSePlay
                                    return;
                            }
                        }
                    L1dac3c:
                        r[5].ud[0] = 1;
                    }
                }
            }
            r[2].ud[0] = sx(0xffffffff);
            if (r[18].ud[0] != r[2].ud[0])
            {
                if (r[5].ud[0] == 0)
                {
                    r[6] = {};
                    goto L1dafcc;
                    for (;;)
                    {
                    L1dac60:
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[4].uw[0] << 5) + r[21].uw[0]);
                        r[1].ud[0] = sx(((r[6].uw[0] << 1) + r[3].uw[0]) + 0x60000u);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(MonsterGuard, used, call.ram, r[1].uw[0] + 0x550)));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 0x3510;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                            r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                            f[1] = DC_MEMBER(MonsterModel, charas[0].motionFrame, call.ram, r[1].uw[0] - 0x40);
                            r[2].ud[0] = sx((r[6].uw[0] << 2) + r[3].uw[0]);
                            r[1].ud[0] = sx(r[2].uw[0] + 0x60000u);
                            f[0] = DC_ELEMENT(MonsterGuard, frameFrom, call.ram, r[1].uw[0] + 0x558);
                            {
                                const bool c = bozo::ps2f::le(f[0], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1dafc8;
                            }
                            r[1].ud[0] = sx(r[2].uw[0] + 0x60000u);
                            f[0] = DC_ELEMENT(MonsterGuard, frameTo, call.ram, r[1].uw[0] + 0x564);
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1dafc8;
                            }
                            r[17].ud[0] = sx(((r[18].uw[0] << 2) + r[18].uw[0]) << 5);
                            r[20].ud[0] = sx(world().dunCollision + r[17].uw[0]);
                            r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, kickBackKind, call.ram, r[20].uw[0] + 0x98));
                            r[2].ud[0] = 2;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = sx(call.sp() + 0x1d0);
                                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                                if (call.callGuest(8, r[25].uw[0], 0x1dad24))
                                    return;
                            L1dad24:
                                r[4].ud[0] = sx(call.sp() + 0x1e0);
                                r[5].ud[0] = sx(r[20].uw[0] + 0x80);
                                if (call.callGuest(8, 0x121830, 0x1dad34)) // sceVu0CopyVector
                                    return;
                            L1dad34:
                                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1d4) = 0;
                                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1e4) = 0;
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[2].ud[0] = sx(r[21].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 2)) << 4));
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xe540;
                                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = sx(call.sp() + 0x1d0);
                                r[6].ud[0] = sx(call.sp() + 0x1e0);
                                if (call.callGuest(8, 0x1217b8, 0x1dad74)) // sceVu0SubVector
                                    return;
                            L1dad74:
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[2].ud[0] = sx(r[21].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 2)) << 4));
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xe540;
                                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[5] = r[4];
                                if (call.callGuest(8, 0x121648, 0x1dada8)) // sceVu0Normalize
                                    return;
                            L1dada8:
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                f[2] = 0x3fc00000;
                                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[0] = DC_MEMBER(MonsterSlot, pushScale, call.ram, r[1].uw[0] - 0x1aa8);
                                f[0] = bozo::fmul(call.ctx, bozo::fmul(call.ctx, f[2], DC_MEMBER(CollisionEntry, word90, call.ram, r[20].uw[0] + 0x90)), f[0]);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                DC_MEMBER(MonsterSlot, push, call.ram, r[1].uw[0] - 0x1ab0) = f[0];
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                f[1] = bozo::fmul(call.ctx, f[2], DC_MEMBER(CollisionEntry, word94, call.ram, r[20].uw[0] + 0x94));
                                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, pushScale, call.ram, r[1].uw[0] - 0x1aa8));
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                DC_MEMBER(MonsterSlot, pushDecel, call.ram, r[1].uw[0] - 0x1aac) = f[0];
                            }
                            r[2].ud[0] = sx(r[17].uw[0] + world().dunCollision);
                            r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, tagKind, call.ram, r[2].uw[0] + 0x58));
                            r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, tagId, call.ram, r[2].uw[0] + 0x60));
                            if (r[2].ud[0] == 0)
                            {
                                if (r[3].ud[0] != 0)
                                {
                                    r[2].ud[0] = 2;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 4;
                                        if (r[3].ud[0] != r[2].ud[0])
                                            goto L1dae9c;
                                    }
                                }
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, half092, call.ram, r[1].uw[0] - 0x1b9e)));
                                f[12] = gpWord(call, -0x7f80);
                                if (call.callGuest(8, 0x1db9b30, 0x1dae9c)) // SwordDmgCheck1
                                    return;
                            }
                        L1dae9c:
                            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x1f0) = 0;
                            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1f4) = 0x40200000;
                            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x1f8) = 0;
                            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x1fc) = 0x3f800000;
                            r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx(w.monDmgKind);
                            r[3].ud[0] = sx((r[3].uw[0] << 4) + r[3].uw[0]);
                            r[2].ud[0] = 0x1ec0000;
                            r[4].ud[0] = sx(0x1ebe140u + (((r[3].uw[0] << 2) - r[3].uw[0]) << 5));
                            r[3].ud[0] = sx((r[6].uw[0] << 3) + r[6].uw[0]);
                            r[5].ud[0] = sx((r[21].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 3)) << 4)) + r[30].uw[0]);
                            r[3].ud[0] = sx((r[6].uw[0] << 2) + r[6].uw[0]);
                            r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                            r[1].ud[0] = 0x50000;
                            r[1].ud[0] = r[1].ud[0] | 0x5250;
                            r[5].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                            r[6].ud[0] = sx(call.sp() + 0x1f0);
                            r[7].ud[0] = 2;
                            f[12] = gpWord(call, -0x7c24);
                            f[13] = gpWord(call, -0x7a7c);
                            f[14] = gpWord(call, -0x7ab4);
                            f[15] = gpWord(call, -0x7a78);
                            r[8].ud[0] = 0x20;
                            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                            f[16] = DC_MEMBER(MonsterSlot, groundY, call.ram, r[1].uw[0] - 0x1b74);
                            if (call.callGuest(8, 0x1b2e90, 0x1daf4c)) // CHitMark::Set
                                return;
                        L1daf4c:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 3) + r[3].uw[0]);
                            r[1].ud[0] = 0x50000;
                            r[1].ud[0] = r[1].ud[0] | 0x5250;
                            r[5].ud[0] = sx(((r[21].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 3)) << 4)) + r[30].uw[0]) + r[1].uw[0]);
                            r[3].ud[0] = sx(w.monDmgKind << 5);
                            r[2].ud[0] = 0x1ec0000;
                            r[2].ud[0] = 0x1ec4740;
                            r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[4] = r[17];
                            if (call.callGuest(8, 0x121830, 0x1daf98)) // sceVu0CopyVector
                                return;
                        L1daf98:
                            DC_FIELD(CHitPointMark, shown, call.ram, r[17].uw[0]) = 1;
                            DC_FIELD(CHitPointMark, blink, call.ram, r[17].uw[0]) = 0;
                            r[2].ud[0] = 0x10;
                            DC_FIELD(CHitPointMark, timer, call.ram, r[17].uw[0]) = r[2].uw[0];
                            r[4].ud[0] = 0xa2;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1dafc0)) // SndSePlay
                                return;
                        L1dafc0:
                            r[5].ud[0] = 1;
                            r[6].ud[0] = 3;
                        }
                    L1dafc8:
                        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                    L1dafcc:
                        r[2].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1dac60))
                            return;
                    }
                }
            }
            r[2].ud[0] = sx(0xffffffff);
            if (r[18].ud[0] == r[2].ud[0])
                goto L1dc7b8;
            if (r[5].ud[0] != 0)
                goto L1dc7b8;
            r[22].ud[0] = sx(((r[18].uw[0] << 2) + r[18].uw[0]) << 5);
            DC_MEMBER(CheckDmgFrame, collision, call.ram, call.sp() + 0xd0) = world().dunCollision + r[22].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[4].ud[0] = sx((r[4].uw[0] << 3) + r[4].uw[0]);
            r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 3)) << 4) + r[21].uw[0]) + 0x50000u);
            DC_MEMBER(MonsterUnitWork, word500, call.ram, r[1].uw[0] + 0x5750) = DC_MEMBER(CheckDmgFrame, hit, call.ram, call.sp() + 0xb0);
            r[3].ud[0] = sx(r[22].uw[0] + world().dunCollision);
            r[4].ud[0] = sx(DC_MEMBER(CollisionEntry, tagId, call.ram, r[3].uw[0] + 0x60));
            r[19].ud[0] = sx(DC_MEMBER(CollisionEntry, tagKind, call.ram, r[3].uw[0] + 0x58));
            if (r[19].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(((r[19].uw[0] << 2) + r[19].uw[0]) << 1);
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            }
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
            r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
            DC_MEMBER(MonsterSlot, dmgId, call.ram, r[1].uw[0] - 0x1b6c) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 3) + r[3].uw[0]);
            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 3)) << 4) + r[21].uw[0]) + 0x50000u);
            DC_MEMBER(MonsterUnitWork, hitStatus, call.ram, r[1].uw[0] + 0x5754) = DC_MEMBER(CollisionEntry, word6C, call.ram, (r[22].uw[0] + world().dunCollision) + 0x6c);
            DC_MEMBER(CheckDmgFrame, collisionFlags, call.ram, call.sp() + 0xe0) = DC_MEMBER(CollisionEntry, attribute, call.ram, (r[22].uw[0] + world().dunCollision) + 0x50);
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29cf68;
            r[5].ud[0] = sx(DC_MEMBER(CheckDmgFrame, collisionFlags, call.ram, call.sp() + 0xe0));
            if (call.callGuest(8, 0x104698, 0x1db0e4)) // printf
                return;
        L1db0e4:
            r[3].ud[0] = 0x10;
            r[2].ud[0] = sx(DC_MEMBER(CheckDmgFrame, collisionFlags, call.ram, call.sp() + 0xe0));
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 8;
                if (r[2].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 4;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 2;
                        if (r[2].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 1;
                            if (r[2].ud[0] != r[3].ud[0])
                            {
                                goto L1db168;
                            }
                            r[17] = {};
                            goto L1db16c;
                        }
                        r[17].ud[0] = 1;
                        goto L1db16c;
                    }
                    r[17].ud[0] = 2;
                    goto L1db16c;
                }
                r[17].ud[0] = 3;
            }
            else
            {
                r[17].ud[0] = 4;
                goto L1db16c;
            L1db168:
                r[17].ud[0] = 5;
            }
        L1db16c:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
            DC_MEMBER(MonsterSlot, wordC8, call.ram, r[1].uw[0] - 0x1b68) = r[17].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, stealItem, call.ram, r[1].uw[0] - 0x1b58)));
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[3].ud[0] = sx((r[4].uw[0] << 3) + r[4].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 3)) << 4) + r[21].uw[0]) + 0x50000u);
                r[2].ud[0] = sx(DC_MEMBER(MonsterUnitWork, hitStatus, call.ram, r[1].uw[0] + 0x5754)) & 0x80;
                if (r[2].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x1046f8, 0x1db200)) // rand
                        return;
                L1db200:
                    f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                    f[1] = bozo::fmul(call.ctx, 0x42c80000u, f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1db234)) // fptosi
                        return;
                L1db234:
                    r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, stealItem, call.ram, r[1].uw[0] - 0x1b58)));
                        r[4].ud[0] = sx(world().dunStatus);
                        if (call.callGuest(8, 0x1bdd40, 0x1db274)) // CDngStatusData::CheckItemGet
                            return;
                    L1db274:
                        if (r[2].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = 0x3510;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0x200);
                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x1db2ac))
                                return;
                        L1db2ac:
                            f[1] = word(call, call.sp() + 0x204);
                            f[0] = bozo::fadd(call.ctx, f[1], 0x41400000u);
                            word(call, call.sp() + 0x204) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, stealItem, call.ram, r[1].uw[0] - 0x1b58)));
                            r[2].ud[0] = 0x1eb0000;
                            r[4].ud[0] = 0x1ea8300;
                            r[5].ud[0] = sx(call.sp() + 0x200);
                            if (call.callGuest(8, 0x1d7520, 0x1db300)) // CStealItem::Set
                                return;
                        L1db300:
                            r[4].ud[0] = sx(0xffffffff);
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                            r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                            DC_MEMBER(MonsterSlot, stealItem, call.ram, r[1].uw[0] - 0x1b58) = static_cast<uint16_t>(r[4].uw[0]);
                        }
                    }
                }
            }
            r[2].ud[0] = sx(r[22].uw[0] + world().dunCollision);
            r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, tagKind, call.ram, r[2].uw[0] + 0x58));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L1db390;
                }
            }
            f[12] = 0x3f800000;
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, half092, call.ram, r[1].uw[0] - 0x1b9e)));
            if (call.callGuest(8, 0x1db9b30, 0x1db390)) // SwordDmgCheck1
                return;
        L1db390:
            r[16].ud[0] = 1;
            r[4] = {};
            r[5].ud[0] = sx(world().dunNumber);
            if (r[5].ud[0] == 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, world().dunStatus)));
                r[2].ud[0] = 0xe;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4] = r[16];
                }
            }
            r[2].ud[0] = 5;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, world().dunStatus)));
                r[2].ud[0] = 0x18;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = 1;
                }
            }
            if (r[4].ud[0] == 0)
            {
                r[2].ud[0] = 5;
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, tagId, call.ram, (r[22].uw[0] + world().dunCollision) + 0x60));
                    r[2].ud[0] = 6;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[16] = {};
                    }
                }
                r[2].ud[0] = 1;
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[16] = {};
                }
            }
            r[20].ud[0] = sx(world().dunCollision + r[22].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, kickBackKind, call.ram, r[20].uw[0] + 0x98));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = 0x3510;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(call.sp() + 0x210);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1db468))
                    return;
            L1db468:
                r[4].ud[0] = sx(call.sp() + 0x220);
                r[5].ud[0] = sx(r[20].uw[0] + 0x80);
                if (call.callGuest(8, 0x121830, 0x1db478)) // sceVu0CopyVector
                    return;
            L1db478:
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x214) = 0;
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x224) = 0;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[2].ud[0] = sx(r[21].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 2)) << 4));
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe540;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(call.sp() + 0x210);
                r[6].ud[0] = sx(call.sp() + 0x220);
                if (call.callGuest(8, 0x1217b8, 0x1db4b8)) // sceVu0SubVector
                    return;
            L1db4b8:
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[2].ud[0] = sx(r[21].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 2)) << 4));
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe540;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5] = r[4];
                if (call.callGuest(8, 0x121648, 0x1db4ec)) // sceVu0Normalize
                    return;
            L1db4ec:
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                f[0] = bozo::fmul(call.ctx, DC_MEMBER(CollisionEntry, word90, call.ram, r[20].uw[0] + 0x90), DC_MEMBER(MonsterSlot, pushScale, call.ram, r[1].uw[0] - 0x1aa8));
                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, push, call.ram, r[1].uw[0] - 0x1ab0) = f[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                f[1] = DC_MEMBER(CollisionEntry, word94, call.ram, r[20].uw[0] + 0x94);
                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, pushScale, call.ram, r[1].uw[0] - 0x1aa8));
                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, pushDecel, call.ram, r[1].uw[0] - 0x1aac) = f[0];
            }
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x230) = 0;
            f[0] = gpWord(call, -0x7f0c);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x234) = f[0];
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x238) = 0;
            r[2].ud[0] = 0x3f800000;
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x23c) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[5].ud[0] = sx(w.monDmgKind);
            r[5].ud[0] = sx((r[5].uw[0] << 4) + r[5].uw[0]);
            r[4].ud[0] = 0x1ec0000;
            r[4].ud[0] = sx(0x1ebe140u + (((r[5].uw[0] << 2) - r[5].uw[0]) << 5));
            r[6].ud[0] = sx((r[3].uw[0] << 3) + r[3].uw[0]);
            f[12] = 0x3f000000;
            f[15] = r[2].uw[0];
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = r[1].ud[0] | 0x5250;
            r[5].ud[0] = sx(((r[21].uw[0] + ((r[6].uw[0] + (r[6].uw[0] << 3)) << 4)) + r[30].uw[0]) + r[1].uw[0]);
            r[6].ud[0] = sx(call.sp() + 0x230);
            r[7] = {};
            f[13] = gpWord(call, -0x7bec);
            f[14] = gpWord(call, -0x7ab4);
            r[8].ud[0] = 0x20;
            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
            f[16] = DC_MEMBER(MonsterSlot, groundY, call.ram, r[1].uw[0] - 0x1b74);
            if (call.callGuest(8, 0x1b2e90, 0x1db618)) // CHitMark::Set
                return;
        L1db618:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 3) + r[3].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = r[1].ud[0] | 0x5250;
            r[5].ud[0] = sx(((r[21].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 3)) << 4)) + r[30].uw[0]) + r[1].uw[0]);
            r[3].ud[0] = sx(w.monDmgKind << 5);
            r[2].ud[0] = 0x1ec0000;
            r[2].ud[0] = sx(0x1ec4740u + r[3].uw[0]);
            DC_MEMBER(CheckDmgFrame, dmgEffect, call.ram, call.sp() + 0xc0) = r[2].uw[0];
            r[4].ud[0] = sx(DC_MEMBER(CheckDmgFrame, dmgEffect, call.ram, call.sp() + 0xc0));
            if (call.callGuest(8, 0x121830, 0x1db668)) // sceVu0CopyVector
                return;
        L1db668:
            r[2].ud[0] = sx(DC_MEMBER(CheckDmgFrame, dmgEffect, call.ram, call.sp() + 0xc0));
            DC_FIELD(CHitPointMark, shown, call.ram, r[2].uw[0]) = 1;
            DC_FIELD(CHitPointMark, blink, call.ram, r[2].uw[0]) = 0;
            DC_FIELD(CHitPointMark, timer, call.ram, r[2].uw[0]) = 0x10;
            r[3].ud[0] = sx(w.monDmgKind);
            r[2].ud[0] = 0xf;
            if (r[3].ud[0] == r[2].ud[0])
            {
                w.monDmgKind = 0;
            }
            else
            {
                r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                w.monDmgKind = r[2].uw[0];
            }
            r[1].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[19].uw[0] + r[4].uw[0]) + 0x4340)));
                r[3].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
                r[2].ud[0] = 0xaa8;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + r[3].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + 0x450c);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(WeaponHave, element, call.ram, r[2].uw[0] + 0x4522)));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, elementValues, call.ram, (r[2].uw[0] + r[3].uw[0]) + 0x17)));
                f[0] = r[2].uw[0];
                f[12] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.monDmgStaticSet));
                if (r[2].ud[0] == 0)
                {
                    w.monDmgStatic = 0;
                    r[2].ud[0] = 1;
                    w.monDmgStaticSet = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[4].ud[0] = sx((r[2].uw[0] << 3) + r[2].uw[0]);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0x5250;
                r[5].ud[0] = sx(((r[21].uw[0] + ((r[4].uw[0] + (r[4].uw[0] << 3)) << 4)) + r[30].uw[0]) + r[1].uw[0]);
                r[4].ud[0] = sx(w.monDmgStatic);
                r[3].ud[0] = 0x1e60000;
                r[4].ud[0] = sx(0x1e59480u + (((r[4].uw[0] << 5) - r[4].uw[0]) << 6));
                r[3].ud[0] = sx((r[2].uw[0] << 2) + r[2].uw[0]);
                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[6] = r[5];
                r[7] = r[17];
                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                f[13] = DC_MEMBER(MonsterSlot, radius, call.ram, r[1].uw[0] - 0x1bec);
                if (call.callGuest(8, 0x1b7840, 0x1db788)) // CWeaponElement::Set
                    return;
            L1db788:
                r[3].ud[0] = sx(w.monDmgStatic);
                r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    w.monDmgStatic = 0;
                    goto L1db7ac;
                }
                r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                w.monDmgStatic = r[2].uw[0];
            }
        L1db7ac:
            if (call.callGuest(8, 0x1046f8, 0x1db7b4)) // rand
                return;
        L1db7b4:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x42c80000u, f[1]);
            f[0] = 0x4f000000;
            f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 3) + r[3].uw[0]);
            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 3)) << 4) + r[21].uw[0]) + 0x50000u);
            r[2].ud[0] = sx(DC_MEMBER(MonsterUnitWork, hitStatus, call.ram, r[1].uw[0] + 0x5754)) & 0x20;
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1046f8, 0x1db81c)) // rand
                    return;
            L1db81c:
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x42c80000u, f[1]), 0x4f000000u);
                r[2].ud[0] = 0x41200000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1db8e8;
                }
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, statusChance, call.ram, r[1].uw[0] - 0x1b52)));
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1db8e8;
                }
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, timer0C, call.ram, r[1].uw[0] - 0x1c24) = 0xb4;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, timer14, call.ram, r[1].uw[0] - 0x1c1c) = 0;
                goto L1db8f8;
            L1db8e8:
                r[2].ud[0] = sx(0xffffffff);
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[23].ud[0] = 1;
                }
            }
        L1db8f8:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 3) + r[3].uw[0]);
            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 3)) << 4) + r[21].uw[0]) + 0x50000u);
            r[2].ud[0] = sx(DC_MEMBER(MonsterUnitWork, hitStatus, call.ram, r[1].uw[0] + 0x5754)) & 0x40;
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1046f8, 0x1db934)) // rand
                    return;
            L1db934:
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x42c80000u, f[1]), 0x4f000000u);
                r[2].ud[0] = 0x40800000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dba94;
                }
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, statusChance, call.ram, r[1].uw[0] - 0x1b52)));
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dba94;
                }
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe3d8;
                r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer08, call.ram, r[3].uw[0]));
                if (sd(r[2].ud[0]) <= 0)
                {
                    DC_MEMBER(MonsterSlot, timer08, call.ram, r[3].uw[0]) = 0x12c;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                    DC_MEMBER(MonsterSlot, timer0C, call.ram, r[1].uw[0] - 0x1c24) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                    DC_MEMBER(MonsterSlot, timer14, call.ram, r[1].uw[0] - 0x1c1c) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                    DC_MEMBER(MonsterSlot, bin2, call.ram, r[1].uw[0] - 0x1c20) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                    r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                    DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0) = 0;
                    goto L1dbaa4;
                }
                DC_MEMBER(MonsterSlot, timer08, call.ram, r[3].uw[0]) = 0;
                goto L1dbaa4;
            L1dba94:
                r[2].ud[0] = sx(0xffffffff);
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[23].ud[0] = 1;
                }
            }
        L1dbaa4:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[6].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 4);
            r[2].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, statusChance, call.ram, r[1].uw[0] - 0x1b52)));
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = 0x42c80000;
                f[20] = r[2].uw[0];
            }
            else
            {
                f[20] = 0;
            }
            r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, DC_MEMBER(CheckDmgFrame, collision, call.ram, call.sp() + 0xd0) + 0x50)) & 0x200;
            if (r[2].ud[0] != 0)
            {
                f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbb84;
                }
                r[3].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer08, call.ram, r[1].uw[0] - 0x1c28));
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                    r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, bin2, call.ram, r[1].uw[0] - 0x1c20));
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        DC_MEMBER(MonsterSlot, timer0C, call.ram, r[1].uw[0] - 0x1c24) = 0xb4;
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                        DC_MEMBER(MonsterSlot, timer14, call.ram, r[1].uw[0] - 0x1c1c) = 0;
                        goto L1dbb94;
                    L1dbb84:
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[19].ud[0] == r[2].ud[0])
                        {
                            r[23].ud[0] = 1;
                        }
                    }
                }
            }
        L1dbb94:
            r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, DC_MEMBER(CheckDmgFrame, collision, call.ram, call.sp() + 0xd0) + 0x50)) & 0x100;
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, statusChance, call.ram, r[1].uw[0] - 0x1b52)));
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbcc0;
                }
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe3d8;
                r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer08, call.ram, r[3].uw[0]));
                if (sd(r[2].ud[0]) <= 0)
                {
                    DC_MEMBER(MonsterSlot, timer08, call.ram, r[3].uw[0]) = 0x12c;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                    DC_MEMBER(MonsterSlot, timer0C, call.ram, r[1].uw[0] - 0x1c24) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                    DC_MEMBER(MonsterSlot, timer14, call.ram, r[1].uw[0] - 0x1c1c) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                    DC_MEMBER(MonsterSlot, bin2, call.ram, r[1].uw[0] - 0x1c20) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                    r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                    DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0) = 0;
                    goto L1dbcd0;
                }
                DC_MEMBER(MonsterSlot, timer08, call.ram, r[3].uw[0]) = 0;
                goto L1dbcd0;
            L1dbcc0:
                r[2].ud[0] = sx(0xffffffff);
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[23].ud[0] = 1;
                }
            }
        L1dbcd0:
            r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, DC_MEMBER(CheckDmgFrame, collision, call.ram, call.sp() + 0xd0) + 0x50)) & 0x800;
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, statusChance, call.ram, r[1].uw[0] - 0x1b52)));
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbd7c;
                }
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer08, call.ram, r[1].uw[0] - 0x1c28));
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                    r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, timer0C, call.ram, r[1].uw[0] - 0x1c24));
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, bin2, call.ram, r[1].uw[0] - 0x1c20));
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0xb4;
                            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                            DC_MEMBER(MonsterSlot, timer14, call.ram, r[1].uw[0] - 0x1c1c) = r[2].uw[0];
                            goto L1dbd8c;
                        L1dbd7c:
                            r[2].ud[0] = sx(0xffffffff);
                            if (r[19].ud[0] == r[2].ud[0])
                            {
                                r[23].ud[0] = 1;
                            }
                        }
                    }
                }
            }
        L1dbd8c:
            f[0] = DC_MEMBER(CollisionEntry, word34, call.ram, r[20].uw[0] + 0x34);
            f[20] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 1;
            if (r[19].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[19].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 5;
                    if (r[19].ud[0] != r[2].ud[0])
                        goto L1dbe9c;
                }
            }
            r[4].ud[0] = sx(call.sp() + 0x240);
            r[2].ud[0] = 0x1ea0000;
            r[5].ud[0] = 0x1ea1d30;
            if (call.callGuest(8, 0x121830, 0x1dbdcc)) // sceVu0CopyVector
                return;
        L1dbdcc:
            r[4].ud[0] = sx(call.sp() + 0x240);
            r[5] = r[20];
            if (call.callGuest(8, 0x123590, 0x1dbddc)) // DistVector
                return;
        L1dbddc:
            f[21] = f[0];
            r[2].ud[0] = 0x41a00000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[21], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbe24;
            }
            f[0] = 0x3fc00000;
            f[20] = bozo::fmul(call.ctx, f[20], f[0]);
            r[2].ud[0] = 0x3ff80000;
            r[5].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29cf78;
            if (call.callGuest(8, 0x104698, 0x1dbe24)) // printf
                return;
        L1dbe24:
            r[2].ud[0] = 0x42480000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[21], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbe9c;
            }
            f[1] = 0x42c80000;
            f[21] = bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[1], bozo::fsub(call.ctx, f[21], f[0])), f[1]);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[21], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbe78;
            }
            f[21] = f[0];
        L1dbe78:
            f[20] = bozo::fmul(call.ctx, f[20], f[21]);
            f[12] = f[21];
            if (call.callGuest(8, 0x111240, 0x1dbe88)) // fptodp
                return;
        L1dbe88:
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29cf78;
            r[5] = r[2];
            if (call.callGuest(8, 0x104698, 0x1dbe9c)) // printf
                return;
        L1dbe9c:
            DC_MEMBER(CheckDmgFrame, unit, call.ram, call.sp() + 0xf0) = DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]);
            r[2].ud[0] = sx(DC_MEMBER(CheckDmgFrame, unit, call.ram, call.sp() + 0xf0));
            r[3].ud[0] = sx((r[2].uw[0] << 2) + r[2].uw[0]);
            r[2].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 4);
            r[1].ud[0] = sx((r[2].uw[0] + r[21].uw[0]) + 0x20000u);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, half090, call.ram, r[1].uw[0] - 0x1ba0)));
            f[0] = r[3].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 3;
            if (r[19].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 0x40000000;
                f[0] = r[3].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            }
            f[20] = bozo::fsub(call.ctx, f[20], f[1]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbf18;
            }
            r[3].ud[0] = 0x3f800000;
            f[20] = r[3].uw[0];
        L1dbf18:
            r[3].ud[0] = sx(DC_MEMBER(CheckDmgFrame, collisionFlags, call.ram, call.sp() + 0xe0));
            if (r[3].ud[0] != 0)
            {
                f[2] = f[20];
                f[0] = 0;
                r[3].ud[0] = sx(0xffffffff);
                if (r[19].ud[0] != r[3].ud[0])
                {
                    r[7].ud[0] = sx(world().dunStatus);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[19].uw[0] + r[7].uw[0]) + 0x4340)));
                    r[6].ud[0] = sx(((r[6].uw[0] << 5) - r[6].uw[0]) << 3);
                    r[3].ud[0] = 0xaa8;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[3].uw[0]);
                    r[3].ud[0] = sx((r[7].uw[0] + r[3].uw[0]) + r[6].uw[0]);
                    r[6].ud[0] = sx(r[3].uw[0] + 0x450c);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, magic, call.ram, r[3].uw[0] + 0x4516)));
                    f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
                    f[0] = gpWord(call, -0x7a7c);
                    call.ctx->facc = bozo::fmul(call.ctx, f[0], f[1]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(WeaponHave, elementValues, call.ram, (r[17].uw[0] + r[6].uw[0]) + 0x17)));
                    f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
                    f[0] = gpWord(call, -0x7a6c);
                    f[0] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[1]);
                    f[0] = bozo::fmul(call.ctx, f[20], f[0]);
                }
                f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                r[6].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = sx(((r[17].uw[0] << 1) + r[6].uw[0]) + 0x20000u);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CMonstorUnit, slots[0].halves02A[0], call.ram, r[1].uw[0] - 0x1c06)));
                f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
                f[20] = bozo::fmul(call.ctx, f[20], bozo::fmul(call.ctx, gpWord(call, -0x7bec), f[1]));
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbffc;
                }
                {
                    const bool c = bozo::ps2f::le(f[2], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbffc;
                }
                r[23].ud[0] = 1;
            }
        L1dbffc:
            r[6].ud[0] = sx(DC_MEMBER(CollisionEntry, word64, call.ram, r[20].uw[0] + 0x64));
            if (r[6].ud[0] != 0)
            {
                r[1].ud[0] = sx((r[2].uw[0] + r[21].uw[0]) + 0x20000u);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, half028, call.ram, r[1].uw[0] - 0x1c08)));
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0] + r[3].uw[0])));
                f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
                f[0] = bozo::fmul(call.ctx, f[20], bozo::fmul(call.ctx, gpWord(call, -0x7c78), f[1]));
                f[20] = bozo::fadd(call.ctx, f[20], f[0]);
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[19].ud[0] != r[3].ud[0])
            {
                f[2] = f[20];
                r[3].ud[0] = sx(DC_MEMBER(CheckDmgFrame, unit, call.ram, call.sp() + 0xf0));
                r[6].ud[0] = sx((r[3].uw[0] << 3) + r[3].uw[0]);
                r[7].ud[0] = sx(((r[6].uw[0] + (r[6].uw[0] << 3)) << 4) + r[21].uw[0]);
                r[3].ud[0] = sx(DC_MEMBER(CheckDmgFrame, hit, call.ram, call.sp() + 0xb0));
                r[6].ud[0] = sx((((r[3].uw[0] << 1) + r[3].uw[0]) << 3) + r[7].uw[0]);
                r[1].ud[0] = sx(((r[19].uw[0] << 2) + r[6].uw[0]) + 0x50000u);
                r[6].ud[0] = sx(DC_MEMBER(CMonstorUnit, work[0].charRate[0], call.ram, r[1].uw[0] + 0x55d0));
                r[3].ud[0] = 0x42c80000;
                f[1] = bozo::fdiv(call.ctx, f[20], r[3].uw[0]);
                f[20] = bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[6].uw[0]));
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dc0cc;
                }
                f[20] = f[0];
            L1dc0cc:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dc0f8;
                }
                {
                    const bool c = bozo::ps2f::le(f[2], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dc0f8;
                }
                r[23].ud[0] = 1;
            }
        L1dc0f8:
            r[6].ud[0] = sx(DC_MEMBER(CollisionEntry, word68, call.ram, (r[22].uw[0] + world().dunCollision) + 0x68));
            r[3].ud[0] = sx(0xffffffff);
            if (r[6].ud[0] != r[3].ud[0])
            {
                r[1].ud[0] = sx((r[2].uw[0] + r[21].uw[0]) + 0x20000u);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, half028, call.ram, r[1].uw[0] - 0x1c08)));
                if (r[3].ud[0] != r[6].ud[0])
                {
                    f[20] = 0;
                    r[23].ud[0] = 1;
                }
            }
            r[1].ud[0] = sx((r[2].uw[0] + r[21].uw[0]) + 0x20000u);
            r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, bin2, call.ram, r[1].uw[0] - 0x1c20));
            if (sd(r[3].ud[0]) > 0)
            {
                r[3].ud[0] = 0x40000000;
                f[0] = r[3].uw[0];
                f[20] = bozo::fdiv(call.ctx, f[20], f[0]);
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[19].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = sx((r[2].uw[0] + r[21].uw[0]) + 0x20000u);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, half0DC, call.ram, r[1].uw[0] - 0x1b54)));
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7bec), f[1]);
                f[20] = bozo::fmul(call.ctx, f[20], f[0]);
            }
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dc1a8;
            }
            f[20] = f[0];
        L1dc1a8:
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1dc1b4)) // fptosi
                return;
        L1dc1b4:
            r[20] = r[2];
            f[1] = bozo::fsub(call.ctx, f[20], bozo::ps2f::fromInt(r[2].uw[0]));
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dc1e4;
            }
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L1dc1e4:
            r[2].ud[0] = sx(DC_MEMBER(CheckDmgFrame, unit, call.ram, call.sp() + 0xf0));
            r[3].ud[0] = sx((r[2].uw[0] << 3) + r[2].uw[0]);
            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 3)) << 4) + r[21].uw[0]) + 0x50000u);
            r[2].ud[0] = sx(DC_MEMBER(MonsterUnitWork, hitStatus, call.ram, r[1].uw[0] + 0x5754)) & 0x400;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x42c80000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dc294;
                }
                DC_MEMBER(CheckDmgFrame, dunStatus, call.ram, call.sp() + 0x100) = world().dunStatus;
                r[3].ud[0] = sx(r[19].uw[0] << 1);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, (r[3].uw[0] + DC_MEMBER(CheckDmgFrame, dunStatus, call.ram, call.sp() + 0x100)) + 0x12)));
                if (sd(r[2].ud[0]) > 0)
                {
                    f[0] = gpWord(call, -0x7bec);
                    f[20] = bozo::fmul(call.ctx, f[0], f[20]);
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x1dc268)) // fptosi
                        return;
                L1dc268:
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x1dc274)) // fptosi
                        return;
                L1dc274:
                    r[6].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 48) >> 48);
                    r[2].ud[0] = 0x437f0000;
                    f[12] = r[2].uw[0];
                    r[4].ud[0] = sx(DC_MEMBER(CheckDmgFrame, dunStatus, call.ram, call.sp() + 0x100));
                    r[5] = r[19];
                    if (call.callGuest(8, 0x1be710, 0x1dc294)) // CUserStatus::AddNowLife
                        return;
                }
            }
        L1dc294:
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[4].uw[0] << 3) + r[4].uw[0]);
            r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 3)) << 4) + r[21].uw[0]) + 0x50000u);
            r[2].ud[0] = sx(DC_MEMBER(MonsterUnitWork, hitStatus, call.ram, r[1].uw[0] + 0x5754)) & 0x1000;
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, half040, call.ram, r[1].uw[0] - 0x1bf0)));
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (call.callGuest(8, 0x1046f8, 0x1dc300)) // rand
                        return;
                L1dc300:
                    f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                    f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x42c80000u, f[1]), 0x4f000000u);
                    r[2].ud[0] = 0x3f800000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dc374;
                    }
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                    r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                    r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                    r[20].ud[0] = sx(DC_MEMBER(MonsterSlot, life, call.ram, r[1].uw[0] - 0x1c0c));
                }
            }
        L1dc374:
            if (sd(r[20].ud[0]) > 0)
            {
                if (r[19].ud[0] != 0)
                {
                    r[2].ud[0] = 2;
                    if (r[19].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 4;
                        if (r[19].ud[0] != r[2].ud[0])
                            goto L1dc3c4;
                    }
                }
                if (sd(r[17].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(r[17].uw[0] + 0x65);
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1dc3c4)) // SndSePlay
                            return;
                    }
                }
            }
        L1dc3c4:
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).wordA8 = r[19].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, life, call.ram, r[1].uw[0] - 0x1c0c));
            if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x1dc3f4)) // the port's monster HP site (cheats)
                r[2].ud[0] = sx(r[2].uw[0] - r[20].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            DC_MEMBER(MonsterSlot, life, call.ram, r[1].uw[0] - 0x1c0c) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, life, call.ram, r[1].uw[0] - 0x1c0c));
            if (sd(r[2].ud[0]) <= 0)
            {
                r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, killedBy, call.ram, r[1].uw[0] - 0x1c2c) = r[19].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, life, call.ram, r[1].uw[0] - 0x1c0c) = 0;
                r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, liveCount, call.ram, r[21].uw[0]) - 0x1);
                DC_FIELD(CMonstorUnit, liveCount, call.ram, r[21].uw[0]) = r[2].uw[0];
                r[16].ud[0] = 2;
                r[4].ud[0] = sx(world().dunStatus);
                if (call.callGuest(8, 0x1bf700, 0x1dc484)) // CDngStatusData::AddKills
                    return;
            L1dc484:
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[4].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, half0F6, call.ram, r[1].uw[0] - 0x1b3a)));
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                    DC_MEMBER(MonsterSlot, half0F8, call.ram, r[1].uw[0] - 0x1b38) = static_cast<uint16_t>(r[2].uw[0]);
                }
            }
            if (r[23].ud[0] == 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, flashR, call.ram, r[1].uw[0] - 0x1b00) = 0x437f0000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, flashG, call.ram, r[1].uw[0] - 0x1afc) = 0;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, flashB, call.ram, r[1].uw[0] - 0x1af8) = 0;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, pallet, call.ram, r[1].uw[0] - 0x1acc) = 1;
                f[0] = gpWord(call, -0x7a68);
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, pulseStep, call.ram, r[1].uw[0] - 0x1ac8) = f[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, pulse, call.ram, r[1].uw[0] - 0x1ac4) = 0;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 3) + r[3].uw[0]);
                r[2].ud[0] = sx((r[21].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 3)) << 4)) + r[30].uw[0]);
                r[4].ud[0] = sx(w.dunHitValues);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0x5250;
                r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[6] = r[20];
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1b6300, 0x1dc610)) // HitValueEntry
                    return;
            L1dc610:
                r[4].ud[0] = 0xa0;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dc624)) // SndSePlay
                    return;
            L1dc624:
            }
            else
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 3) + r[3].uw[0]);
                r[2].ud[0] = sx((r[21].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 3)) << 4)) + r[30].uw[0]);
                r[4].ud[0] = sx(w.dunHitValues);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0x5250;
                r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[6] = {};
                r[7].ud[0] = sx(0xffffffff);
                r[8] = {};
                if (call.callGuest(8, 0x1b6300, 0x1dc670)) // HitValueEntry
                    return;
            L1dc670:
                r[2].ud[0] = 0x437f0000;
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, flashR, call.ram, r[1].uw[0] - 0x1b00) = r[2].uw[0];
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, flashG, call.ram, r[1].uw[0] - 0x1afc) = r[2].uw[0];
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, flashB, call.ram, r[1].uw[0] - 0x1af8) = r[2].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, pallet, call.ram, r[1].uw[0] - 0x1acc) = 1;
                f[0] = gpWord(call, -0x7a68);
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = sx((((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]) + 0x20000u);
                DC_MEMBER(MonsterSlot, pulseStep, call.ram, r[1].uw[0] - 0x1ac8) = f[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[21].uw[0]);
                r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                DC_MEMBER(MonsterSlot, pulse, call.ram, r[1].uw[0] - 0x1ac4) = 0;
                r[4].ud[0] = 0x9f;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dc780)) // SndSePlay
                    return;
            }
        L1dc780:
            r[4].ud[0] = sx(world().dunCollision);
            r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, targetMask, call.ram, (r[22].uw[0] + r[4].uw[0]) + 0x48));
            r[2].ud[0] = 3;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx((r[18].uw[0] << 2) + r[4].uw[0]);
                DC_ELEMENT(CCollisionData, used, call.ram, r[2].uw[0] + 0x3c00) = 0;
            }
            r[2].ud[0] = 2;
            if (r[16].ud[0] == r[2].ud[0])
            {
                goto L1dc7d8;
            L1dc7b8:
                r[2].ud[0] = sx(DC_MEMBER(CheckDmgFrame, hit, call.ram, call.sp() + 0xb0) + 0x1);
                DC_MEMBER(CheckDmgFrame, hit, call.ram, call.sp() + 0xb0) = r[2].uw[0];
            L1dc7c4:
                r[2].ud[0] = sd(sx(DC_MEMBER(CheckDmgFrame, hit, call.ram, call.sp() + 0xb0))) < 16 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1da96c))
                        return;
                    goto L1da96c;
                }
            }
            r[2] = r[16];
        }
    L1dc7d8:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x270, saves);
    }
    DC_RESUMES(0x1d9f10, 0x1da0a0, 0x1da14c, 0x1da17c, 0x1da1b8, 0x1da1cc, 0x1da1f4, 0x1da258, 0x1da2b4, 0x1da2c8,
               0x1da2dc, 0x1da2f0, 0x1da318, 0x1d9f8c, 0x1da830, 0x1da898, 0x1da8c8, 0x1da8fc, 0x1da918, 0x1daaa8,
               0x1daa5c, 0x1dab38, 0x1dac3c, 0x1dad24, 0x1dad34, 0x1dad74, 0x1dada8, 0x1dae9c, 0x1daf4c, 0x1daf98,
               0x1dafc0, 0x1dac60, 0x1db0e4, 0x1db200, 0x1db234, 0x1db274, 0x1db2ac, 0x1db300, 0x1db390, 0x1db468,
               0x1db478, 0x1db4b8, 0x1db4ec, 0x1db618, 0x1db668, 0x1db788, 0x1db7b4, 0x1db81c, 0x1db934, 0x1dbdcc,
               0x1dbddc, 0x1dbe24, 0x1dbe88, 0x1dbe9c, 0x1dc1b4, 0x1dc268, 0x1dc274, 0x1dc294, 0x1dc300, 0x1dc3c4,
               0x1dc484, 0x1dc610, 0x1dc624, 0x1dc670, 0x1dc780, 0x1da96c);

    // int CRandomItem::CheckPosition(): whether a random item's place is free.
    DC_FUNCTION(0x1d6fa0, "CheckPosition__11CRandomItemFv", int, CRandomItem_CheckPosition, (int self))
    {
        Frame<0xd0> frame;
        World &w = world();
        int i, i2, n, n3, n4, n5, n6, n7, n8, itemNos;
        int itemGet, n10, n11;
        Pointer<CRandomItem> randomItem, randomItem2, randomItem3;
        uint32_t n2, n9;
        Float distVector2;
        i = 0;
        sceVu0CopyVector(frame + 0xc0, 0x1ea1d30);
        i2 = 0;
        for (;;)
        {
            if (i2 >= 32)
                return i;
            loopTurned();
            n = i2 << 2;
            randomItem = Pointer<CRandomItem>(n + self);
            n2 = randomItem.address + 656;
            if (randomItem->kinds[0] != 0xffffffff)
            {
                n3 = randomItem.address + 912;
                if (randomItem->states[0] == 1)
                {
                    n4 = i2 << 4;
                    n5 = self + n4 + 16;
                    distVector2 = DistVector2(n5, frame + 0xc0);
                    randomItem2 = Pointer<CRandomItem>(n + self);
                    n6 = randomItem2.address + 528;
                    randomItem2->dists[0] = distVector2.bits;
                    n7 = randomItem2.address + 1300;
                    if (int(randomItem2->getErrors[0]) > 0 && asFloat(Element(CRandomItem, dists, uint32_t(n6))) >= 8.5f)
                        Element(CRandomItem, getErrors, uint32_t(n7)) = 0;
                    if (!Element(CRandomItem, getErrors, uint32_t(n7)) && asFloat(Element(CRandomItem, dists, uint32_t(n6))) <= 5.0f)
                    {
                        randomItem3 = Pointer<CRandomItem>(n + self);
                        n8 = randomItem3.address + 784;
                        if (randomItem3->amounts[0] == 0xffffffff)
                        {
                            n9 = randomItem3.address + 1428;
                            itemNos = randomItem3->itemNos[0];
                            if (itemNos != -1)
                            {
                                itemGet = CDngStatusData_CheckItemGet(w.dunStatus, itemNos);
                                if (itemGet)
                                {
                                    Element(CRandomItem, getErrors, uint32_t(n7)) = itemGet;
                                    goto L1;
                                }
                                Pointer<CRandomItem>(n + self)->pendingItems[0] = *Pointer<uint32_t>(n9);
                                *Pointer<uint32_t>(n2) = -1;
                                goto L1;
                            }
                        }
                        Element(CRandomItem, states, uint32_t(n3)) = 2;
                        if (Pointer<CRandomItem>(n + self)->itemNos[0] == 0xffffffff)
                            SndSePlay(223, -1, 0);
                        i += int(Element(CRandomItem, amounts, uint32_t(n8)));
                        n10 = n4 + self;
                        n11 = n10 + 20;
                        Member(FVector, y, uint32_t(n10 + 20)) = (asFloat(Member(FVector, y, uint32_t(n10 + 20))) + 5.0f).bits;
                        HitValueEntry(w.dunHitValues, n5, i, 1, 0);
                        Member(FVector, y, uint32_t(n11)) = (asFloat(Member(FVector, y, uint32_t(n11))) - 5.0f).bits;
                    }
                }
            }
        L1:
            i2++;
        }
    }

    // void CMonstorUnit::CheckViewLevel(): the monsters' view levels by their distance.
    DC_FUNCTION(0x1d99a0, "CheckViewLevel__12CMonstorUnitFv", void, CMonstorUnit_CheckViewLevel, (int self))
    {
        Frame<0x100> frame;
        World &w = world();
        sceVu0CopyVector(frame + 0x60, 0x1ea1d30);
        int i = 0;
        for (int i2 = 0; turn(i2 < 16); i2++)
            Pointer<CheckViewLevelFrame>(frame + 0)->inView[i2] = -1;
        for (int i3 = 0; turn(i3 < 16); i3++)
        {
            int n = i3 << 2;
            Pointer<CheckViewLevelFrame>(n + (frame + 0))->levels[0] = -1;
            int n2 = n + i3;
            int n3 = (n2 + (n2 << 2)) << 4;
            int n4 = n3 + self;
            Member(MonsterSlot, woken, uint32_t(n4 + 0x1e4b8)) = 0;
            Pointer<MonsterSlot> monsterSlot(n4 + 0x1e3d0);
            if (monsterSlot->state != 0xffffffff && Member(MonsterSlot, mimicState, uint32_t(n4 + 0x1e4a4)))
            {
                Pointer<MonsterModel> monsterModel(self + i3 * 13584 + 0x1fcd0);
                callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x70));
                *Pointer<uint32_t>(frame + 0x7c) = 0x3f800000;
                Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
                Float distVector2 = DistVector2(frame + 0x60, frame + 0x70);
                int n5 = n3 + self;
                Member(MonsterSlot, viewDistance, uint32_t(n5 + 0x1e3e8)) = distVector2.bits;
                if (monsterSlot->state == 1 && distVector2 < asFloat(Member(MonsterSlot, clipLevel, uint32_t(n5 + 0x1e474))))
                    monsterSlot->state = 2;
                if (monsterSlot->state == 2 && distVector2 > 10.0f + asFloat(Member(MonsterSlot, clipLevel, uint32_t(n3 + self + 0x1e474))))
                    monsterSlot->state = 1;
                if (int(Member(MonsterSlot, life, uint32_t(n3 + self + 0x1e3f4))) <= 0)
                    monsterSlot->state = 2;
                if (monsterSlot->state == 2)
                {
                    Pointer<CheckViewLevelFrame>(frame + 0)->inView[i] = i3;
                    i++;
                }
            }
        }
        int i4 = 0;
        if (i < 5)
            return;
        if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) + 1 == *Pointer<uint32_t>((w.dunNumber << 2) + 0x27eb50))
            return;
        int inView;
        int n7;
        Float viewDistance;
        for (int i5 = 0; turn(i5 < i); i5++)
        {
            int n6 = -1;
            Float f = 3200.0f;
            for (int i6 = 0; turn(i6 < i); i6++)
            {
                inView = Pointer<CheckViewLevelFrame>(frame + 0)->inView[i6];
                if (inView != -1)
                {
                    n7 = (inView << 2) + inView;
                    viewDistance = asFloat(Member(MonsterSlot, viewDistance, uint32_t(((n7 + (n7 << 2)) << 4) + self + 0x1e3e8)));
                    if (f > viewDistance)
                    {
                        f = viewDistance;
                        n6 = i6;
                    }
                }
            }
            if (n6 != -1)
            {
                int n8 = (n6 << 2) + (frame + 0) + 192;
                Pointer<CheckViewLevelFrame>(frame + 0)->levels[i4] = Element(CheckViewLevelFrame, inView, uint32_t(n8));
                Element(CheckViewLevelFrame, inView, uint32_t(n8)) = -1;
                i4++;
            }
        }
        int i7 = 4;
        for (;;)
        {
            if (i7 >= i)
                return;
            loopTurned();
            int levels = Pointer<CheckViewLevelFrame>(frame + 0)->levels[i7];
            if (levels != -1)
            {
                int n9 = (levels << 2) + levels;
                int n10 = ((n9 + (n9 << 2)) << 4) + self;
                Pointer<MonsterSlot> monsterSlot2(n10 + 0x1e3d0);
                if (monsterSlot2->state == 2 && int(Member(MonsterSlot, life, uint32_t(n10 + 0x1e3f4))) > 0 && int16_t(Member(MonsterSlot, half040, uint32_t(n10 + 0x1e410))) != 2)
                {
                    monsterSlot2->state = 1;
                    Member(MonsterSlot, woken, uint32_t(n10 + 0x1e4b8)) = 1;
                }
            }
            i7++;
        }
    }

    // void CMainItemModel::Step(): the floor's item models stepped (16).
    DC_FUNCTION(0x1d4e20, "Step__14CMainItemModelFv", void, CMainItemModel_Step, (Pointer<CMainItemModel> self))
    {
        Frame<0x80> frame;
        World &w = world();
        int i, n, states, n2, itemThrowStep, n3, cashItems, n4, n5;
        Pointer<CMainItemModel> mainItemModel2;
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x27eb00);
        i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            n = i << 2;
            states = Pointer<CMainItemModel>(n + self.address)->states[0];
            if (states && states != -1 && states != 3 && states == 2)
            {
                n2 = self.address + (((((i << 3) + i) << 1) + i) << 5) + 208;
                sceVu0CopyVector(frame + 0x60, n2 + 544);
                itemThrowStep = ItemThrowStep(frame + 0x60, self.address + (i << 4) + 9936);
                CFrame_SetPosition(n2, frame + 0x60);
                if (itemThrowStep == 2)
                    Pointer<CMainItemModel>(n + self.address)->throwTimers[0] = 45;
                mainItemModel2 = Pointer<CMainItemModel>(n + self.address);
                n3 = mainItemModel2.address + 10192;
                mainItemModel2->throwTimers[0]++;
                if (int(mainItemModel2->throwTimers[0]) >= 45)
                {
                    Element(CMainItemModel, throwTimers, uint32_t(n3)) = 0;
                    cashItems = self->cashItems[int(mainItemModel2->cashes[0])];
                    if (cashItems != 165 && cashItems != 164 && cashItems != 163 && cashItems != 162 && cashItems != 161)
                    {
                        if (cashItems != 152)
                        {
                            if (cashItems != 159)
                            {
                                if (cashItems == 169)
                                {
                                    CCollisionData_Set(w.dunCollision, frame + 0x60, 2, 5, 8.0f, 1.0f, 2, 2, 512, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                                if (cashItems == 166)
                                {
                                    CCollisionData_Set(w.dunCollision, frame + 0x60, 2, 5, 8.0f, 1.0f, 2, 2, 256, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                                if (cashItems == 167)
                                {
                                    CCollisionData_Set(w.dunCollision, frame + 0x60, 8, 5, 8.0f, 1.0f, 2, 2, 2048, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                                if (cashItems == 160)
                                {
                                    CCollisionData_Set(w.dunCollision, frame + 0x60, 8, 5, 8.0f, 1.0f, 2, 2, 0, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                            }
                            n4 = w.dunNumber + 1;
                            SetBombEffect(frame + 0x60, 3, ((n4 << 4) - n4) << 1, 1.0f);
                            CMainItemModel_DeleteModel(self, i);
                        }
                        else
                        {
                            SndSePlay(105, -1, 0);
                            SndSePlay(108, -1, 0);
                            CSHOT_EFFECT_Set(0x1e83900, frame + 0x60, frame + 0x70, -1, -1, 0, 0, -1);
                            CSHOT_EFFECT_SetDmg(0x1e83900, fptosi(30.0f * Float(int(w.dunNumber + 1))));
                            CSHOT_EFFECT_SetEnemyAttr(0x1e83900, 1);
                            CSHOT_EFFECT_SetWait(0x1e83900, 2);
                            CMainItemModel_DeleteModel(self, i);
                        }
                    }
                    else
                    {
                        SndSePlay(cashItems - 60, -1, 0);
                        SndSePlay(108, -1, 0);
                        n5 = (cashItems - 161) * 41312 + 0x1e5b380;
                        CSHOT_EFFECT_Set(n5, frame + 0x60, frame + 0x70, -1, -1, 0, 0, -1);
                        CSHOT_EFFECT_SetDmg(n5, fptosi(30.0f * Float(int(w.dunNumber + 1))));
                        CSHOT_EFFECT_SetLifeTime(n5, 10);
                        CSHOT_EFFECT_SetWait(n5, 5);
                        CMainItemModel_DeleteModel(self, i);
                    }
                }
            }
        L1:
            i++;
        }
    }

    // int CMonstorUnit::SetupViewMonstor(int, float *, int): the monsters in view of a point set up (their distance and
    // angle, the active character's reach).
    DC_FUNCTION(0x1e02b0, "SetupViewMonstor__12CMonstorUnitFiPfi", int, CMonstorUnit_SetupViewMonstor, (Pointer<CMonstorUnit> self, int a1, Pointer<FVector> a2, int a3))
    {
        World &w = world();
        int i, n, currentUnit, currentUnit2, n2, n3, i2, i3, i4, n4;
        int n5, n6, i5, i6, i7, i8, i9, i10, i11, i12;
        int i13, n7, n8, i14, i15, i16, n9, n10, i17, i18;
        int i19, n11, n12, i20, i21, i22, n13, n14, i23, i24;
        int i25, n15, n16, i26, i27, i28, n17, n18, n19, i29;
        int i30, i31, n20, n21, n22, i32, i33, i34, n23, n24;
        int i35, i36, i37, n25, n26, i38, i39, i40, n27, n28;
        int n29, i41, i42, i43, n30, n31, i44, i45, i46, n32;
        int n33, n34, currentUnit3, n35, i47, n36, n37, n38, i48, i49;
        int i50, n39, n40, n41, i51, i52, i53, i54, i55, i56;
        int i57, i58, i59, n42, n43, i60, i61, i62, n44, n45;
        int i63, i64, i65, n46, n47, i66, i67, i68, n48, n49;
        int i69, i70, i71, n50, n51, i72, i73, i74, n52, n53;
        int n54, i75, i76, i77, n55, n56, n57, i78, i79, i80;
        int n58, n59, i81, i82, i83, n60, n61, i84, i85, i86;
        int n62, n63, n64, i87, i88, i89, n65, n66, i90, i91;
        int i92, n67, n68, n69, n70, currentUnit4, n71, n72, currentUnit5, n73;
        int currentUnit6, n74, n75, n76, n77, currentUnit7, n78, currentUnit8, n79, n80;
        int currentUnit9, n81, i93, n82, currentUnit10, n83, n84, currentUnit11, n85, currentUnit12;
        int n86, currentUnit13, n87, currentUnit14, n88, n89, currentUnit15, n90, currentUnit16, n91;
        int n92, currentUnit17, n93, currentUnit18, n94, currentUnit19, n95, currentUnit20, n96, currentUnit21;
        int n97, currentUnit22, n98, currentUnit23, n99, currentUnit24, n100, currentUnit25, n101, currentUnit26;
        int n102, currentUnit27, n103, currentUnit28, n104, i94, i95, currentUnit29, n105, currentUnit30;
        int n106, half078, currentUnit31, n107, i96, currentUnit32, currentUnit33;
        Pointer<MonsterModel> monsterModel, monsterModel2, monsterModel3, monsterModel4;
        Float texName1, texName2, texName3, tint, tint2, tint3, ambientAddG, ambientAddB, ambientAlpha, wordCF4;
        Float wordCF8, lightScaleMin, tint4, tint5, tint6;
        Quad quad, quad2, quad3, quad4, quad5, quad6, quad7, quad8;
        Pointer<CDngStatusData> dunStatus;
        Pointer<CCharacter> character, character2;
        self->currentUnit = -1;
        i = 0;
        for (;;)
        {
            if (i >= 16)
                goto L1;
            loopTurned();
            n = (i << 2) + i;
            if (Pointer<MonsterSlot>(((n + (n << 2)) << 4) + self.address + 0x1e3d0)->state == 0xffffffff)
                break;
            i++;
        }
        self->currentUnit = i;
    L1:
        currentUnit = self->currentUnit;
        if (currentUnit == -1)
            return 0;
        *Pointer<uint32_t>(self->allocs[currentUnit] + 8) = 0;
        currentUnit2 = self->currentUnit;
        BtSetEventScript(self.address + (((currentUnit2 << 3) + currentUnit2) << 3) + 0x54dd0, self->baseData[a1], self->allocs[currentUnit2]);
        monsterModel = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
        n2 = a1 * 13584;
        n3 = self.address + n2;
        CObject_assign(monsterModel, n3 + 160);
        monsterModel->charas[0].bodyRadius = Member(MonsterModel, charas[0].bodyRadius, uint32_t(n3 + 336));
        monsterModel->charas[0].shopTalkScale = Member(MonsterModel, charas[0].shopTalkScale, uint32_t(n3 + 340));
        monsterModel->charas[0].bodySizeC = Member(MonsterModel, charas[0].bodySizeC, uint32_t(n3 + 344));
        monsterModel->charas[0].rootFrame = Member(MonsterModel, charas[0].rootFrame, uint32_t(n3 + 348));
        monsterModel->charas[0].partFrame = Member(MonsterModel, charas[0].partFrame, uint32_t(n3 + 352));
        texName1 = asFloat(Member(MonsterModel, charas[0].texName1, uint32_t(n3 + 360)));
        texName2 = asFloat(Member(MonsterModel, charas[0].texName2, uint32_t(n3 + 364)));
        texName3 = asFloat(Member(MonsterModel, charas[0].texName3, uint32_t(n3 + 368)));
        monsterModel->charas[0].texName0 = Member(MonsterModel, charas[0].texName0, uint32_t(n3 + 356));
        monsterModel->charas[0].texName1 = texName1.bits;
        monsterModel->charas[0].texName2 = texName2.bits;
        monsterModel->charas[0].texName3 = texName3.bits;
        monsterModel->charas[0].infoCopy = Member(MonsterModel, charas[0].infoCopy, uint32_t(n3 + 372));
        monsterModel->charas[0].infoSize = Member(MonsterModel, charas[0].infoSize, uint32_t(n3 + 376));
        i2 = n3 + 380;
        i3 = monsterModel.address + 220;
        i4 = 62;
        do
        {
            n4 = *Pointer<uint32_t>(i2);
            n5 = *Pointer<uint32_t>(i2 + 4);
            i2 += 8;
            i4--;
            *Pointer<uint32_t>(i3) = n4;
            *Pointer<uint32_t>(i3 + 4) = n5;
            i3 += 8;
        } while (turn(i4 > 0));
        n6 = n2 + self.address;
        monsterModel->charas[0].frameData = Member(MonsterModel, charas[0].frameData, uint32_t(n6 + 876));
        monsterModel->charas[0].shadowFrameData = Member(MonsterModel, charas[0].shadowFrameData, uint32_t(n6 + 880));
        i5 = n6 + 896;
        i6 = monsterModel.address + 736;
        i7 = 4;
        do
        {
            quad = *Pointer<Quad>(i5);
            quad2 = *Pointer<Quad>(i5 + 16);
            i5 += 32;
            i7--;
            *Pointer<Quad>(i6) = quad;
            *Pointer<Quad>(i6 + 16) = quad2;
            i6 += 32;
        } while (turn(i7 > 0));
        i8 = n2 + self.address + 1024;
        i9 = monsterModel.address + 864;
        i10 = 4;
        do
        {
            quad3 = *Pointer<Quad>(i8);
            quad4 = *Pointer<Quad>(i8 + 16);
            i8 += 32;
            i10--;
            *Pointer<Quad>(i9) = quad3;
            *Pointer<Quad>(i9 + 16) = quad4;
            i9 += 32;
        } while (turn(i10 > 0));
        i11 = n2 + self.address + 1152;
        i12 = monsterModel.address + 992;
        i13 = 4;
        do
        {
            n7 = *Pointer<uint32_t>(i11);
            n8 = *Pointer<uint32_t>(i11 + 4);
            i11 += 8;
            i13--;
            *Pointer<uint32_t>(i12) = n7;
            *Pointer<uint32_t>(i12 + 4) = n8;
            i12 += 8;
        } while (turn(i13 > 0));
        i14 = n2 + self.address + 1184;
        i15 = monsterModel.address + 1024;
        i16 = 4;
        do
        {
            n9 = *Pointer<uint32_t>(i14);
            n10 = *Pointer<uint32_t>(i14 + 4);
            i14 += 8;
            i16--;
            *Pointer<uint32_t>(i15) = n9;
            *Pointer<uint32_t>(i15 + 4) = n10;
            i15 += 8;
        } while (turn(i16 > 0));
        i17 = n2 + self.address + 1216;
        i18 = monsterModel.address + 1056;
        i19 = 128;
        do
        {
            n11 = *Pointer<uint32_t>(i17);
            n12 = *Pointer<uint32_t>(i17 + 4);
            i17 += 8;
            i19--;
            *Pointer<uint32_t>(i18) = n11;
            *Pointer<uint32_t>(i18 + 4) = n12;
            i18 += 8;
        } while (turn(i19 > 0));
        i20 = n2 + self.address + 2240;
        i21 = monsterModel.address + 2080;
        i22 = 128;
        do
        {
            n13 = *Pointer<uint32_t>(i20);
            n14 = *Pointer<uint32_t>(i20 + 4);
            i20 += 8;
            i22--;
            *Pointer<uint32_t>(i21) = n13;
            *Pointer<uint32_t>(i21 + 4) = n14;
            i21 += 8;
        } while (turn(i22 > 0));
        i23 = n2 + self.address + 3264;
        i24 = monsterModel.address + 3104;
        i25 = 4;
        do
        {
            n15 = *Pointer<uint32_t>(i23);
            n16 = *Pointer<uint32_t>(i23 + 4);
            i23 += 8;
            i25--;
            *Pointer<uint32_t>(i24) = n15;
            *Pointer<uint32_t>(i24 + 4) = n16;
            i24 += 8;
        } while (turn(i25 > 0));
        i26 = n2 + self.address + 3296;
        i27 = monsterModel.address + 3136;
        i28 = 4;
        do
        {
            n17 = *Pointer<uint32_t>(i26);
            n18 = *Pointer<uint32_t>(i26 + 4);
            i26 += 8;
            i28--;
            *Pointer<uint32_t>(i27) = n17;
            *Pointer<uint32_t>(i27 + 4) = n18;
            i27 += 8;
        } while (turn(i28 > 0));
        n19 = n2 + self.address;
        monsterModel->charas[0].motionOverride = Member(MonsterModel, charas[0].motionOverride, uint32_t(n19 + 3328));
        monsterModel->charas[0].motionFlags = Member(MonsterModel, charas[0].motionFlags, uint32_t(n19 + 3332));
        monsterModel->charas[0].motionNo = Member(MonsterModel, charas[0].motionNo, uint32_t(n19 + 3336));
        monsterModel->charas[0].wordC6C = Member(MonsterModel, charas[0].wordC6C, uint32_t(n19 + 3340));
        monsterModel->charas[0].motionState = Member(MonsterModel, charas[0].motionState, uint32_t(n19 + 3344));
        monsterModel->charas[0].cloths = Member(MonsterModel, charas[0].cloths, uint32_t(n19 + 3348));
        i29 = n19 + 3352;
        i30 = monsterModel.address + 3192;
        i31 = 4;
        do
        {
            n20 = *Pointer<uint32_t>(i29);
            n21 = *Pointer<uint32_t>(i29 + 4);
            i29 += 8;
            i31--;
            *Pointer<uint32_t>(i30) = n20;
            *Pointer<uint32_t>(i30 + 4) = n21;
            i30 += 8;
        } while (turn(i31 > 0));
        n22 = n2 + self.address;
        monsterModel->charas[0].clothWind = Member(MonsterModel, charas[0].clothWind, uint32_t(n22 + 3384));
        monsterModel->charas[0].lightDim = Member(MonsterModel, charas[0].lightDim, uint32_t(n22 + 3388));
        monsterModel->charas[0].tintTarget = Member(MonsterModel, charas[0].tintTarget, uint32_t(n22 + 3392));
        i32 = n22 + 3408;
        i33 = monsterModel.address + 3248;
        i34 = 4;
        do
        {
            n23 = *Pointer<uint32_t>(i32);
            n24 = *Pointer<uint32_t>(i32 + 4);
            i32 += 8;
            i34--;
            *Pointer<uint32_t>(i33) = n23;
            *Pointer<uint32_t>(i33 + 4) = n24;
            i33 += 8;
        } while (turn(i34 > 0));
        monsterModel2 = Pointer<MonsterModel>(n2 + self.address);
        tint = asFloat(monsterModel2->charas[0].tint[41]);
        tint2 = asFloat(monsterModel2->charas[0].tint[42]);
        tint3 = asFloat(monsterModel2->charas[0].tint[43]);
        monsterModel->charas[0].tint[0] = monsterModel2->charas[0].tint[40];
        monsterModel->charas[0].tint[1] = tint.bits;
        monsterModel->charas[0].tint[2] = tint2.bits;
        monsterModel->charas[0].tint[3] = tint3.bits;
        ambientAddG = asFloat(Member(MonsterModel, charas[0].ambientAddG, uint32_t(monsterModel2.address + 3460)));
        ambientAddB = asFloat(Member(MonsterModel, charas[0].ambientAddB, uint32_t(monsterModel2.address + 3464)));
        ambientAlpha = asFloat(Member(MonsterModel, charas[0].ambientAlpha, uint32_t(monsterModel2.address + 3468)));
        monsterModel->charas[0].ambientAddR = Member(MonsterModel, charas[0].ambientAddR, uint32_t(monsterModel2.address + 3456));
        monsterModel->charas[0].ambientAddG = ambientAddG.bits;
        monsterModel->charas[0].ambientAddB = ambientAddB.bits;
        monsterModel->charas[0].ambientAlpha = ambientAlpha.bits;
        wordCF4 = asFloat(Member(MonsterModel, charas[0].wordCF4, uint32_t(monsterModel2.address + 3476)));
        wordCF8 = asFloat(Member(MonsterModel, charas[0].wordCF8, uint32_t(monsterModel2.address + 3480)));
        lightScaleMin = asFloat(Member(MonsterModel, charas[0].lightScaleMin, uint32_t(monsterModel2.address + 3484)));
        monsterModel->charas[0].lightScale = Member(MonsterModel, charas[0].lightScale, uint32_t(monsterModel2.address + 3472));
        monsterModel->charas[0].wordCF4 = wordCF4.bits;
        monsterModel->charas[0].wordCF8 = wordCF8.bits;
        monsterModel->charas[0].lightScaleMin = lightScaleMin.bits;
        i35 = monsterModel2.address + 3488;
        i36 = monsterModel.address + 3328;
        i37 = 12;
        do
        {
            n25 = *Pointer<uint32_t>(i35);
            n26 = *Pointer<uint32_t>(i35 + 4);
            i35 += 8;
            i37--;
            *Pointer<uint32_t>(i36) = n25;
            *Pointer<uint32_t>(i36 + 4) = n26;
            i36 += 8;
        } while (turn(i37 > 0));
        i38 = n2 + self.address + 3584;
        i39 = monsterModel.address + 3424;
        i40 = 15;
        do
        {
            n27 = *Pointer<uint32_t>(i38);
            n28 = *Pointer<uint32_t>(i38 + 4);
            i38 += 8;
            i40--;
            *Pointer<uint32_t>(i39) = n27;
            *Pointer<uint32_t>(i39 + 4) = n28;
            i39 += 8;
        } while (turn(i40 > 0));
        n29 = n2 + self.address;
        monsterModel->charas[0].footSoundId = Member(MonsterModel, charas[0].footSoundId, uint32_t(n29 + 3704));
        monsterModel->charas[0].footSoundOn = Member(MonsterModel, charas[0].footSoundOn, uint32_t(n29 + 3708));
        monsterModel->charas[0].footSoundWait = Member(MonsterModel, charas[0].footSoundWait, uint32_t(n29 + 3712));
        monsterModel->charas[0].eventsOn = Member(MonsterModel, charas[0].eventsOn, uint32_t(n29 + 3716));
        i41 = n29 + 3720;
        i42 = monsterModel.address + 3560;
        i43 = 80;
        do
        {
            n30 = *Pointer<uint32_t>(i41);
            n31 = *Pointer<uint32_t>(i41 + 4);
            i41 += 8;
            i43--;
            *Pointer<uint32_t>(i42) = n30;
            *Pointer<uint32_t>(i42 + 4) = n31;
            i42 += 8;
        } while (turn(i43 > 0));
        i44 = n2 + self.address + 4360;
        i45 = monsterModel.address + 4200;
        i46 = 40;
        do
        {
            n32 = *Pointer<uint32_t>(i44);
            n33 = *Pointer<uint32_t>(i44 + 4);
            i44 += 8;
            i46--;
            *Pointer<uint32_t>(i45) = n32;
            *Pointer<uint32_t>(i45 + 4) = n33;
            i45 += 8;
        } while (turn(i46 > 0));
        n34 = self.address + self->currentUnit * 13584;
        Member(MonsterModel, charas[0].motionTypes[0], uint32_t(n34 + 0x208f0)) = n34 + 0x1ffb0;
        monsterModel3 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel3->charas[0].vtable)->setPositionPtr, int(monsterModel3.address), int(a2.address), i44);
        monsterModel4 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel4->charas[0].vtable)->setRotationXyz, int(monsterModel4.address), Float(0.0f), Float(0.0f), Float(0.0f));
        dunStatus = Pointer<CDngStatusData>(w.dunStatus);
        if (int8_t(dunStatus->dungeon) == 3 && int8_t(dunStatus->floor) == 17 && self->currentUnit == 1)
            InitBee(self->units[1].charas[0].rootFrame, 15);
        currentUnit3 = self->currentUnit;
        n35 = (currentUnit3 << 2) + currentUnit3;
        Member(MonsterSlot, partCount, uint32_t(((n35 + (n35 << 2)) << 4) + self.address + 0x1e484)) = 0;
        for (i47 = 0; turn(i47 < 3); i47++)
        {
            if (self->params[a1].partNames[i47].name[0])
            {
                n36 = (i47 + 1) * 4528;
                character = Pointer<CCharacter>(self.address + self->currentUnit * 13584 + n36 + 0x1fcd0);
                CObject_assign(character, n3 + n36 + 160);
                n37 = i47 * 4528;
                n38 = n37 + (n2 + self.address);
                character->bodyRadius = Member(CCharacter, bodyRadius, uint32_t(n38 + 4864));
                character->shopTalkScale = Member(CCharacter, shopTalkScale, uint32_t(n38 + 4868));
                character->bodySizeC = Member(CCharacter, bodySizeC, uint32_t(n38 + 4872));
                character->rootFrame = Member(CCharacter, rootFrame, uint32_t(n38 + 4876));
                character->partFrame = Member(CCharacter, partFrame, uint32_t(n38 + 4880));
                character->texName0 = Member(CCharacter, texName0, uint32_t(n38 + 4884));
                character->texName1 = Member(CCharacter, texName1, uint32_t(n38 + 4888));
                character->texName2 = Member(CCharacter, texName2, uint32_t(n38 + 4892));
                character->texName3 = Member(CCharacter, texName3, uint32_t(n38 + 4896));
                character->infoCopy = Member(CCharacter, infoCopy, uint32_t(n38 + 4900));
                character->infoSize = Member(CCharacter, infoSize, uint32_t(n38 + 4904));
                i48 = n38 + 4908;
                i49 = character.address + 220;
                i50 = 62;
                do
                {
                    n39 = *Pointer<uint32_t>(i48);
                    n40 = *Pointer<uint32_t>(i48 + 4);
                    i48 += 8;
                    i50--;
                    *Pointer<uint32_t>(i49) = n39;
                    *Pointer<uint32_t>(i49 + 4) = n40;
                    i49 += 8;
                } while (turn(i50 > 0));
                n41 = n37 + (n2 + self.address);
                character->frameData = Member(CCharacter, frameData, uint32_t(n41 + 5404));
                character->shadowFrameData = Member(CCharacter, shadowFrameData, uint32_t(n41 + 5408));
                i51 = n41 + 5424;
                i52 = character.address + 736;
                i53 = 4;
                do
                {
                    quad5 = *Pointer<Quad>(i51);
                    quad6 = *Pointer<Quad>(i51 + 16);
                    i51 += 32;
                    i53--;
                    *Pointer<Quad>(i52) = quad5;
                    *Pointer<Quad>(i52 + 16) = quad6;
                    i52 += 32;
                } while (turn(i53 > 0));
                i54 = n37 + (n2 + self.address) + 5552;
                i55 = character.address + 864;
                i56 = 4;
                do
                {
                    quad7 = *Pointer<Quad>(i54);
                    quad8 = *Pointer<Quad>(i54 + 16);
                    i54 += 32;
                    i56--;
                    *Pointer<Quad>(i55) = quad7;
                    *Pointer<Quad>(i55 + 16) = quad8;
                    i55 += 32;
                } while (turn(i56 > 0));
                i57 = n37 + (n2 + self.address) + 5680;
                i58 = character.address + 992;
                i59 = 4;
                do
                {
                    n42 = *Pointer<uint32_t>(i57);
                    n43 = *Pointer<uint32_t>(i57 + 4);
                    i57 += 8;
                    i59--;
                    *Pointer<uint32_t>(i58) = n42;
                    *Pointer<uint32_t>(i58 + 4) = n43;
                    i58 += 8;
                } while (turn(i59 > 0));
                i60 = n37 + (n2 + self.address) + 5712;
                i61 = character.address + 1024;
                i62 = 4;
                do
                {
                    n44 = *Pointer<uint32_t>(i60);
                    n45 = *Pointer<uint32_t>(i60 + 4);
                    i60 += 8;
                    i62--;
                    *Pointer<uint32_t>(i61) = n44;
                    *Pointer<uint32_t>(i61 + 4) = n45;
                    i61 += 8;
                } while (turn(i62 > 0));
                i63 = n37 + (n2 + self.address) + 5744;
                i64 = character.address + 1056;
                i65 = 128;
                do
                {
                    n46 = *Pointer<uint32_t>(i63);
                    n47 = *Pointer<uint32_t>(i63 + 4);
                    i63 += 8;
                    i65--;
                    *Pointer<uint32_t>(i64) = n46;
                    *Pointer<uint32_t>(i64 + 4) = n47;
                    i64 += 8;
                } while (turn(i65 > 0));
                i66 = n37 + (n2 + self.address) + 6768;
                i67 = character.address + 2080;
                i68 = 128;
                do
                {
                    n48 = *Pointer<uint32_t>(i66);
                    n49 = *Pointer<uint32_t>(i66 + 4);
                    i66 += 8;
                    i68--;
                    *Pointer<uint32_t>(i67) = n48;
                    *Pointer<uint32_t>(i67 + 4) = n49;
                    i67 += 8;
                } while (turn(i68 > 0));
                i69 = n37 + (n2 + self.address) + 7792;
                i70 = character.address + 3104;
                i71 = 4;
                do
                {
                    n50 = *Pointer<uint32_t>(i69);
                    n51 = *Pointer<uint32_t>(i69 + 4);
                    i69 += 8;
                    i71--;
                    *Pointer<uint32_t>(i70) = n50;
                    *Pointer<uint32_t>(i70 + 4) = n51;
                    i70 += 8;
                } while (turn(i71 > 0));
                i72 = n37 + (n2 + self.address) + 7824;
                i73 = character.address + 3136;
                i74 = 4;
                do
                {
                    n52 = *Pointer<uint32_t>(i72);
                    n53 = *Pointer<uint32_t>(i72 + 4);
                    i72 += 8;
                    i74--;
                    *Pointer<uint32_t>(i73) = n52;
                    *Pointer<uint32_t>(i73 + 4) = n53;
                    i73 += 8;
                } while (turn(i74 > 0));
                n54 = n37 + (n2 + self.address);
                character->motionOverride = Member(CCharacter, motionOverride, uint32_t(n54 + 7856));
                character->motionFlags = Member(CCharacter, motionFlags, uint32_t(n54 + 7860));
                character->motionNo = Member(CCharacter, motionNo, uint32_t(n54 + 7864));
                character->wordC6C = Member(CCharacter, wordC6C, uint32_t(n54 + 7868));
                character->motionState = Member(CCharacter, motionState, uint32_t(n54 + 7872));
                character->cloths = Member(CCharacter, cloths, uint32_t(n54 + 7876));
                i75 = n54 + 7880;
                i76 = character.address + 3192;
                i77 = 4;
                do
                {
                    n55 = *Pointer<uint32_t>(i75);
                    n56 = *Pointer<uint32_t>(i75 + 4);
                    i75 += 8;
                    i77--;
                    *Pointer<uint32_t>(i76) = n55;
                    *Pointer<uint32_t>(i76 + 4) = n56;
                    i76 += 8;
                } while (turn(i77 > 0));
                n57 = n37 + (n2 + self.address);
                character->clothWind = Member(CCharacter, clothWind, uint32_t(n57 + 7912));
                character->lightDim = Member(CCharacter, lightDim, uint32_t(n57 + 7916));
                character->tintTarget = Member(CCharacter, tintTarget, uint32_t(n57 + 7920));
                i78 = n57 + 7936;
                i79 = character.address + 3248;
                i80 = 4;
                do
                {
                    n58 = *Pointer<uint32_t>(i78);
                    n59 = *Pointer<uint32_t>(i78 + 4);
                    i78 += 8;
                    i80--;
                    *Pointer<uint32_t>(i79) = n58;
                    *Pointer<uint32_t>(i79 + 4) = n59;
                    i79 += 8;
                } while (turn(i80 > 0));
                character2 = Pointer<CCharacter>(n37 + (n2 + self.address));
                tint4 = asFloat(character2->tint[1173]);
                tint5 = asFloat(character2->tint[1174]);
                tint6 = asFloat(character2->tint[1175]);
                character->tint[0] = character2->tint[1172];
                character->tint[1] = tint4.bits;
                character->tint[2] = tint5.bits;
                character->tint[3] = tint6.bits;
                character->ambientAddR = Member(CCharacter, ambientAddR, uint32_t(character2.address + 7984));
                character->ambientAddG = Member(CCharacter, ambientAddG, uint32_t(character2.address + 7988));
                character->ambientAddB = Member(CCharacter, ambientAddB, uint32_t(character2.address + 7992));
                character->ambientAlpha = Member(CCharacter, ambientAlpha, uint32_t(character2.address + 7996));
                character->lightScale = Member(CCharacter, lightScale, uint32_t(character2.address + 8000));
                character->wordCF4 = Member(CCharacter, wordCF4, uint32_t(character2.address + 8004));
                character->wordCF8 = Member(CCharacter, wordCF8, uint32_t(character2.address + 8008));
                character->lightScaleMin = Member(CCharacter, lightScaleMin, uint32_t(character2.address + 8012));
                i81 = character2.address + 8016;
                i82 = character.address + 3328;
                i83 = 12;
                do
                {
                    n60 = *Pointer<uint32_t>(i81);
                    n61 = *Pointer<uint32_t>(i81 + 4);
                    i81 += 8;
                    i83--;
                    *Pointer<uint32_t>(i82) = n60;
                    *Pointer<uint32_t>(i82 + 4) = n61;
                    i82 += 8;
                } while (turn(i83 > 0));
                i84 = n37 + (n2 + self.address) + 8112;
                i85 = character.address + 3424;
                i86 = 15;
                do
                {
                    n62 = *Pointer<uint32_t>(i84);
                    n63 = *Pointer<uint32_t>(i84 + 4);
                    i84 += 8;
                    i86--;
                    *Pointer<uint32_t>(i85) = n62;
                    *Pointer<uint32_t>(i85 + 4) = n63;
                    i85 += 8;
                } while (turn(i86 > 0));
                n64 = n37 + (n2 + self.address);
                character->footSoundId = Member(CCharacter, footSoundId, uint32_t(n64 + 8232));
                character->footSoundOn = Member(CCharacter, footSoundOn, uint32_t(n64 + 8236));
                character->footSoundWait = Member(CCharacter, footSoundWait, uint32_t(n64 + 8240));
                character->eventsOn = Member(CCharacter, eventsOn, uint32_t(n64 + 8244));
                i87 = n64 + 8248;
                i88 = character.address + 3560;
                i89 = 80;
                do
                {
                    n65 = *Pointer<uint32_t>(i87);
                    n66 = *Pointer<uint32_t>(i87 + 4);
                    i87 += 8;
                    i89--;
                    *Pointer<uint32_t>(i88) = n65;
                    *Pointer<uint32_t>(i88 + 4) = n66;
                    i88 += 8;
                } while (turn(i89 > 0));
                i90 = n37 + (n2 + self.address) + 8888;
                i91 = character.address + 4200;
                i92 = 40;
                do
                {
                    n67 = *Pointer<uint32_t>(i90);
                    n68 = *Pointer<uint32_t>(i90 + 4);
                    i90 += 8;
                    i92--;
                    *Pointer<uint32_t>(i91) = n67;
                    *Pointer<uint32_t>(i91 + 4) = n68;
                    i91 += 8;
                } while (turn(i92 > 0));
                n69 = self.address + self->currentUnit * 13584;
                Element(CCharacter, motionTypes, uint32_t(n37 + n69 + 0x21aa0)) = n69 + n36 + 0x1ffb0;
                n70 = self->currentUnit * 13584 + self.address;
                CFrame_SetParent(Member(CCharacter, rootFrame, uint32_t(n37 + n70 + 0x20f3c)), Member(MonsterModel, charas[0].rootFrame, uint32_t(n70 + 0x1fd8c)));
                currentUnit4 = self->currentUnit;
                n71 = (currentUnit4 << 2) + currentUnit4;
                n72 = ((n71 + (n71 << 2)) << 4) + self.address;
                Member(MonsterSlot, partCount, uint32_t(n72 + 0x1e484))++;
            }
        }
        currentUnit5 = self->currentUnit;
        n73 = (currentUnit5 << 2) + currentUnit5;
        Pointer<MonsterSlot>(((n73 + (n73 << 2)) << 4) + self.address + 0x1e3d0)->state = 1;
        currentUnit6 = self->currentUnit;
        n74 = (currentUnit6 << 2) + currentUnit6;
        Member(MonsterSlot, baseModel, uint32_t(((n74 + (n74 << 2)) << 4) + self.address + 0x1e3ec)) = a1;
        n75 = ((((a1 << 2) + a1) << 3) - a1) << 2;
        n76 = n75 + self.address;
        n77 = n76 + 0x1de80;
        currentUnit7 = self->currentUnit;
        n78 = (currentUnit7 << 2) + currentUnit7;
        Member(MonsterSlot, maxLife, uint32_t(((n78 + (n78 << 2)) << 4) + self.address + 0x1e3f0)) = Member(MonsterParams, life, uint32_t(n77));
        currentUnit8 = self->currentUnit;
        n79 = (currentUnit8 << 2) + currentUnit8;
        Member(MonsterSlot, life, uint32_t(((n79 + (n79 << 2)) << 4) + self.address + 0x1e3f4)) = Member(MonsterParams, life, uint32_t(n77));
        n80 = n76 + 0x1de84;
        currentUnit9 = self->currentUnit;
        n81 = (currentUnit9 << 2) + currentUnit9;
        Member(MonsterSlot, half028, uint32_t(((n81 + (n81 << 2)) << 4) + self.address + 0x1e3f8)) = Member(MonsterParams, half054, uint32_t(n80));
        for (i93 = 0; turn(i93 < 5); i93++)
        {
            n82 = i93 << 1;
            currentUnit10 = self->currentUnit;
            n83 = (currentUnit10 << 2) + currentUnit10;
            Pointer<CMonstorUnit>(n82 + self.address)->slots[0].halves02A[n83 * 40] = Pointer<CMonstorUnit>(n82 + n75 + self.address)->params[0].halves056[0];
        }
        n84 = n75 + self.address;
        currentUnit11 = self->currentUnit;
        n85 = (currentUnit11 << 2) + currentUnit11;
        Member(MonsterSlot, half090, uint32_t(((n85 + (n85 << 2)) << 4) + self.address + 124000)) = Member(MonsterParams, half064, uint32_t(n84 + 0x1de94));
        currentUnit12 = self->currentUnit;
        n86 = (currentUnit12 << 2) + currentUnit12;
        Member(MonsterSlot, half092, uint32_t(((n86 + (n86 << 2)) << 4) + self.address + 0x1e462)) = Member(MonsterParams, half066, uint32_t(n84 + 0x1de96));
        currentUnit13 = self->currentUnit;
        n87 = (currentUnit13 << 2) + currentUnit13;
        Member(MonsterSlot, dropAmount, uint32_t(((n87 + (n87 << 2)) << 4) + self.address + 0x1e404)) = Member(MonsterParams, dropAmount, uint32_t(n84 + 0x1dea0));
        currentUnit14 = self->currentUnit;
        n88 = (currentUnit14 << 2) + currentUnit14;
        Member(MonsterSlot, dropChance, uint32_t(((n88 + (n88 << 2)) << 4) + self.address + 0x1e408)) = Member(MonsterParams, dropChance, uint32_t(n84 + 0x1dea4));
        n89 = n84 + 0x1dea8;
        currentUnit15 = self->currentUnit;
        n90 = (currentUnit15 << 2) + currentUnit15;
        Member(MonsterSlot, half040, uint32_t(((n90 + (n90 << 2)) << 4) + self.address + 0x1e410)) = Member(MonsterParams, half078, uint32_t(n89));
        currentUnit16 = self->currentUnit;
        n91 = (currentUnit16 << 2) + currentUnit16;
        Member(MonsterSlot, half042, uint32_t(((n91 + (n91 << 2)) << 4) + self.address + 0x1e412)) = Member(MonsterParams, half07C, uint32_t(n84 + 0x1deac));
        n92 = n84 + 0x1de90;
        currentUnit17 = self->currentUnit;
        n93 = (currentUnit17 << 2) + currentUnit17;
        Member(MonsterSlot, radius, uint32_t(((n93 + (n93 << 2)) << 4) + self.address + 0x1e414)) = Member(MonsterParams, radius, uint32_t(n92));
        currentUnit18 = self->currentUnit;
        n94 = (currentUnit18 << 2) + currentUnit18;
        Member(MonsterSlot, collisionWidth, uint32_t(((n94 + (n94 << 2)) << 4) + self.address + 0x1e418)) = Member(MonsterParams, radius, uint32_t(n92));
        currentUnit19 = self->currentUnit;
        n95 = (currentUnit19 << 2) + currentUnit19;
        Member(MonsterSlot, shot, uint32_t(((n95 + (n95 << 2)) << 4) + self.address + 0x1e47c)) = Member(MonsterParams, shot, uint32_t(n84 + 0x1de98));
        currentUnit20 = self->currentUnit;
        n96 = (currentUnit20 << 2) + currentUnit20;
        Member(MonsterSlot, shot2, uint32_t(((n96 + (n96 << 2)) << 4) + self.address + 0x1e47e)) = Member(MonsterParams, shot2, uint32_t(n84 + 0x1de9a));
        currentUnit21 = self->currentUnit;
        n97 = (currentUnit21 << 2) + currentUnit21;
        Member(MonsterSlot, points, uint32_t(((n97 + (n97 << 2)) << 4) + self.address + 0x1e480)) = int16_t(Member(MonsterParams, points, uint32_t(n84 + 0x1de9c)));
        currentUnit22 = self->currentUnit;
        n98 = (currentUnit22 << 2) + currentUnit22;
        Member(MonsterSlot, stealItem, uint32_t(((n98 + (n98 << 2)) << 4) + self.address + 0x1e4a8)) = Member(MonsterParams, stealItem, uint32_t(n84 + 0x1deb0));
        currentUnit23 = self->currentUnit;
        n99 = (currentUnit23 << 2) + currentUnit23;
        Member(MonsterSlot, half0DA, uint32_t(((n99 + (n99 << 2)) << 4) + self.address + 0x1e4aa)) = Member(MonsterParams, half082, uint32_t(n84 + 0x1deb2));
        currentUnit24 = self->currentUnit;
        n100 = (currentUnit24 << 2) + currentUnit24;
        Member(MonsterSlot, half0DC, uint32_t(((n100 + (n100 << 2)) << 4) + self.address + 0x1e4ac)) = Member(MonsterParams, half084, uint32_t(n84 + 0x1deb4));
        currentUnit25 = self->currentUnit;
        n101 = (currentUnit25 << 2) + currentUnit25;
        Member(MonsterSlot, statusChance, uint32_t(((n101 + (n101 << 2)) << 4) + self.address + 0x1e4ae)) = Member(MonsterParams, half086, uint32_t(n84 + 0x1deb6));
        currentUnit26 = self->currentUnit;
        n102 = (currentUnit26 << 2) + currentUnit26;
        Member(MonsterSlot, item0E0, uint32_t(((n102 + (n102 << 2)) << 4) + self.address + 0x1e4b0)) = Member(MonsterParams, item088, uint32_t(n84 + 0x1deb8));
        currentUnit27 = self->currentUnit;
        n103 = (currentUnit27 << 2) + currentUnit27;
        Member(MonsterSlot, half0F6, uint32_t(((n103 + (n103 << 2)) << 4) + self.address + 0x1e4c6)) = a3;
        currentUnit28 = self->currentUnit;
        n104 = (currentUnit28 << 2) + currentUnit28;
        Member(MonsterSlot, pushScale, uint32_t(((n104 + (n104 << 2)) << 4) + self.address + 0x1e558)) = Member(MonsterParams, pushScale, uint32_t(n84 + 0x1dec8));
        for (i94 = 0; turn(i94 < 16); i94++)
        {
            for (i95 = 0; turn(i95 < 6); i95++)
            {
                currentUnit29 = self->currentUnit;
                n105 = (currentUnit29 << 3) + currentUnit29;
                Element(MonsterUnitWork, charRate, uint32_t((i95 << 2) + ((((i94 << 1) + i94) << 3) + (((n105 + (n105 << 3)) << 4) + self.address)) + 0x555d0)) = int16_t(Pointer<CMonstorUnit>(n75 + self.address)->params[0].halves08A[i95]);
            }
        }
        if (int16_t(Member(MonsterParams, half054, uint32_t(n80))) == 8)
        {
            currentUnit30 = self->currentUnit;
            n106 = (currentUnit30 << 2) + currentUnit30;
            Member(MonsterSlot, mimicState, uint32_t(((n106 + (n106 << 2)) << 4) + self.address + 0x1e4a4)) = 0;
            half078 = int16_t(Member(MonsterParams, half078, uint32_t(n89)));
            if (half078 != 4)
            {
                if (half078 == 3)
                    CDungeonMap_SetMimicEvent(w.nowDngMap, asFloat(a2->x), asFloat(a2->y), asFloat(a2->z), self->currentUnit, 1);
            }
            else
                CDungeonMap_SetMimicEvent(w.nowDngMap, asFloat(a2->x), asFloat(a2->y), asFloat(a2->z), self->currentUnit, 0);
        }
        else
        {
            currentUnit31 = self->currentUnit;
            n107 = (currentUnit31 << 2) + currentUnit31;
            Member(MonsterSlot, mimicState, uint32_t(((n107 + (n107 << 2)) << 4) + self.address + 0x1e4a4)) = 65535;
        }
        for (i96 = 0; turn(i96 < 3); i96++)
            self->guards[int(self->currentUnit)].used[i96] = 0;
        currentUnit32 = self->currentUnit;
        if (CRunScript_check_program(self.address + (((currentUnit32 << 3) + currentUnit32) << 3) + 0x54dd0, 1))
        {
            currentUnit33 = self->currentUnit;
            CRunScript_run(self.address + (((currentUnit33 << 3) + currentUnit33) << 3) + 0x54dd0, 1);
        }
        self->word50[int(self->currentUnit)] = 0;
        self->liveCount++;
        return 1;
    }

    // int CMonstorUnit::MoveCheck(float *, float *, int): a move checked against the monsters (the player's, by the
    // cheats' hook too).
    DC_ROUTINE(0x1dc820, "MoveCheck__12CMonstorUnitFPfPfi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dc86c: goto L1dc86c;
        case 0x1dc8bc: goto L1dc8bc;
        case 0x1dc8d4: goto L1dc8d4;
        case 0x1dc8e4: goto L1dc8e4;
        case 0x1dc9dc: goto L1dc9dc;
        case 0x1dc9f4: goto L1dc9f4;
        case 0x1dca1c: goto L1dca1c;
        case 0x1dcb3c: goto L1dcb3c;
        case 0x1dcb4c: goto L1dcb4c;
        case 0x1dcbbc: goto L1dcbbc;
        case 0x1dcbcc: goto L1dcbcc;
        case 0x1dcbe4: goto L1dcbe4;
        case 0x1dcd1c: goto L1dcd1c;
        case 0x1dcd2c: goto L1dcd2c;
        case 0x1dcb94: goto L1dcb94;
        case 0x1dc940: goto L1dc940;
        default: break;
        }
        call.open(0x150, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[6];
        r[19] = r[7];
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x121830, 0x1dc86c)) // sceVu0CopyVector
            return;
    L1dc86c:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0), DC_FIELD(FVector, x, call.ram, r[20].uw[0]));
        r[16].ud[0] = sx(call.sp() + 0xe4);
        DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4), DC_FIELD(FVector, y, call.ram, r[20].uw[0]));
        r[30].ud[0] = sx(call.sp() + 0xb8);
        f[1] = DC_MEMBER(FVector, z, call.ram, r[30].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], DC_FIELD(FVector, z, call.ram, r[20].uw[0]));
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0xe8) = f[0];
        r[2].ud[0] = 0x3f800000;
        DC_FIELD(FVector, w, call.ram, r[20].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5] = r[20];
        if (call.callGuest(8, 0x121648, 0x1dc8bc)) // sceVu0Normalize
            return;
    L1dc8bc:
        r[2].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x104) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x121830, 0x1dc8d4)) // sceVu0CopyVector
            return;
    L1dc8d4:
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x121830, 0x1dc8e4)) // sceVu0CopyVector
            return;
    L1dc8e4:
        r[6].ud[0] = sx(w.dunStatus);
        r[3].ud[0] = 0x280000;
        r[3].ud[0] = 0x27eb70;
        r[5].ud[0] = sx(call.sp() + 0x130);
        lq(call.ram, r[3].uw[0], &r[4]);
        r[3].ud[0] = unitCharaHitHeights(call.ram).heights45;
        sq(call.ram, r[5].uw[0], &r[4]);
        dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[6].uw[0])));
        f[1] = DC_ELEMENT(UnitMoveCheckFrame, heights, call.ram, ((r[3].uw[0] << 2) + call.sp()) + 0x130);
        r[4].ud[0] = sx(call.sp() + 0x114);
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[4].uw[0]), f[1]);
        DC_MEMBER(FVector, y, call.ram, r[4].uw[0]) = f[0];
        r[3].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x124) = r[3].uw[0];
        f[20] = DC_MEMBER(FVector, y, call.ram, r[4].uw[0]);
        f[21] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
        r[16] = {};
        goto L1dcd80;
        for (;;)
        {
        L1dc940:
            r[6].ud[0] = sx((r[16].uw[0] << 2) + r[16].uw[0]);
            r[17].ud[0] = sx((r[6].uw[0] + (r[6].uw[0] << 2)) << 4);
            r[5].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            r[1].ud[0] = sx(r[5].uw[0] + 0x20000u);
            r[4].ud[0] = sx(DC_MEMBER(MonsterSlot, state, call.ram, r[1].uw[0] - 0x1c30));
            r[3].ud[0] = 2;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = sx(r[5].uw[0] + 0x20000u);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, mimicState, call.ram, r[1].uw[0] - 0x1b5c)));
                if (r[3].ud[0] != 0)
                {
                    r[18].ud[0] = sx(((r[6].uw[0] << 1) + r[16].uw[0]) << 5);
                    r[1].ud[0] = 0x50000;
                    r[1].ud[0] = r[1].ud[0] | 0xd9a0;
                    r[23].ud[0] = sx((r[18].uw[0] + r[21].uw[0]) + r[1].uw[0]);
                    r[3].ud[0] = sx(DC_MEMBER(MoveCols, count, call.ram, r[23].uw[0]));
                    if (r[3].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[18].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[18].uw[0] + 0xa0) + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1dc9dc))
                            return;
                    L1dc9dc:
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0xd0);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[18].uw[0] + 0xa0) + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1dc9f4))
                            return;
                    L1dc9f4:
                        r[2].ud[0] = 0x3f800000;
                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4) = r[2].uw[0];
                        if (r[19].ud[0] != 0)
                        {
                            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4) = r[2].uw[0];
                            f[21] = r[2].uw[0];
                        }
                        r[4].ud[0] = sx(call.sp() + 0xd0);
                        r[5].ud[0] = sx(call.sp() + 0x120);
                        if (call.callGuest(8, 0x123590, 0x1dca1c)) // DistVector
                            return;
                    L1dca1c:
                        r[1].ud[0] = sx((r[17].uw[0] + r[21].uw[0]) + 0x20000u);
                        f[2] = DC_MEMBER(MonsterSlot, radius, call.ram, r[1].uw[0] - 0x1bec);
                        r[3].ud[0] = 0x40c00000;
                        f[1] = bozo::fadd(call.ctx, r[3].uw[0], f[2]);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dcd7c;
                        }
                        r[4].ud[0] = 1;
                        f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4);
                        r[3].ud[0] = 0x40000000;
                        f[0] = bozo::fadd(call.ctx, f[1], bozo::fmul(call.ctx, r[3].uw[0], f[2]));
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[20]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dca8c;
                        }
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[20]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dca8c;
                        }
                        r[4] = {};
                    L1dca8c:
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[21]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dcab0;
                        }
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[21]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dcab0;
                        }
                        r[4] = {};
                    L1dcab0:
                        {
                            const bool c = bozo::ps2f::le(f[0], f[20]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dcad4;
                        }
                        {
                            const bool c = bozo::ps2f::le(f[1], f[21]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dcad4;
                        }
                        r[4] = {};
                    L1dcad4:
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[20]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dcaf8;
                        }
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[21]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dcaf8;
                        }
                        r[4] = {};
                    L1dcaf8:
                        if (r[4].ud[0] != 0)
                            goto L1dcd7c;
                        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0));
                        f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8);
                        f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, r[30].uw[0]));
                        DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8) = f[0];
                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4) = 0;
                        r[2].ud[0] = 0x3f800000;
                        DC_MEMBER(FVector, w, call.ram, call.sp() + 0xfc) = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0xf0);
                        r[5] = r[4];
                        if (call.callGuest(8, 0x121648, 0x1dcb3c)) // sceVu0Normalize
                            return;
                    L1dcb3c:
                        r[4].ud[0] = sx(call.sp() + 0x100);
                        r[5].ud[0] = sx(call.sp() + 0xf0);
                        if (call.callGuest(8, 0x121620, 0x1dcb4c)) // sceVu0InnerProduct
                            return;
                    L1dcb4c:
                        f[1] = gpWord(call, -0x7ac4);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dcd7c;
                        }
                        DC_FIELD(FVector, x, call.ram, r[20].uw[0]) = 0;
                        f[1] = DC_FIELD(FVector, y, call.ram, r[20].uw[0]);
                        r[3].ud[0] = 0x40000000;
                        f[0] = bozo::fsub(call.ctx, f[1], r[3].uw[0]);
                        DC_FIELD(FVector, y, call.ram, r[20].uw[0]) = f[0];
                        DC_FIELD(FVector, z, call.ram, r[20].uw[0]) = 0;
                        goto L1dcd8c;
                    }
                    r[17] = {};
                    goto L1dcd6c;
                    for (;;)
                    {
                    L1dcb94:
                        r[3].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] + (r[17].uw[0] << 4));
                        r[1].ud[0] = 0x50000;
                        r[1].ud[0] = r[1].ud[0] | 0xd850;
                        r[22].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[4].ud[0] = sx(call.sp() + 0xc0);
                        r[5] = r[22];
                        if (call.callGuest(8, 0x121830, 0x1dcbbc)) // sceVu0CopyVector
                            return;
                    L1dcbbc:
                        r[4].ud[0] = sx(call.sp() + 0xd0);
                        r[5] = r[22];
                        if (call.callGuest(8, 0x121830, 0x1dcbcc)) // sceVu0CopyVector
                            return;
                    L1dcbcc:
                        r[2].ud[0] = 0x3f800000;
                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4) = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0xd0);
                        r[5].ud[0] = sx(call.sp() + 0x120);
                        if (call.callGuest(8, 0x123590, 0x1dcbe4)) // DistVector
                            return;
                    L1dcbe4:
                        r[1].ud[0] = 0x50000;
                        r[1].ud[0] = r[1].ud[0] | 0xd940;
                        r[4].ud[0] = sx(((r[17].uw[0] << 2) + (r[18].uw[0] + r[21].uw[0])) + r[1].uw[0]);
                        f[2] = DC_ELEMENT(MoveCols, radius, call.ram, r[4].uw[0]);
                        r[3].ud[0] = 0x40c00000;
                        f[1] = bozo::fadd(call.ctx, r[3].uw[0], f[2]);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dcd68;
                        }
                        if (r[19].ud[0] != 0)
                        {
                            r[3].ud[0] = 0x3f800000;
                            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4) = r[3].uw[0];
                            f[21] = r[3].uw[0];
                        }
                        r[3].ud[0] = 1;
                        f[2] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4);
                        f[1] = DC_ELEMENT(MoveCols, radius, call.ram, r[4].uw[0]);
                        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
                        f[1] = bozo::fadd(call.ctx, f[2], f[1]);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[20]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dcc6c;
                        }
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[20]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dcc6c;
                        }
                        r[3] = {};
                    L1dcc6c:
                        {
                            const bool c = bozo::ps2f::le(f[0], f[21]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dcc90;
                        }
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[21]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dcc90;
                        }
                        r[3] = {};
                    L1dcc90:
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[20]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dccb4;
                        }
                        {
                            const bool c = bozo::ps2f::le(f[1], f[21]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dccb4;
                        }
                        r[3] = {};
                    L1dccb4:
                        {
                            const bool c = bozo::ps2f::le(f[0], f[20]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dccd8;
                        }
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[21]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dccd8;
                        }
                        r[3] = {};
                    L1dccd8:
                        if (r[3].ud[0] == 0)
                        {
                            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0));
                            f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8);
                            f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, r[30].uw[0]));
                            DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8) = f[0];
                            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4) = 0;
                            r[2].ud[0] = 0x3f800000;
                            DC_MEMBER(FVector, w, call.ram, call.sp() + 0xfc) = r[2].uw[0];
                            r[4].ud[0] = sx(call.sp() + 0xf0);
                            r[5] = r[4];
                            if (call.callGuest(8, 0x121648, 0x1dcd1c)) // sceVu0Normalize
                                return;
                        L1dcd1c:
                            r[4].ud[0] = sx(call.sp() + 0x100);
                            r[5].ud[0] = sx(call.sp() + 0xf0);
                            if (call.callGuest(8, 0x121620, 0x1dcd2c)) // sceVu0InnerProduct
                                return;
                        L1dcd2c:
                            f[1] = gpWord(call, -0x7ac4);
                            {
                                const bool c = bozo::ps2f::le(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1dcd68;
                            }
                            DC_FIELD(FVector, x, call.ram, r[20].uw[0]) = 0;
                            f[1] = DC_FIELD(FVector, y, call.ram, r[20].uw[0]);
                            r[3].ud[0] = 0x40000000;
                            f[0] = bozo::fsub(call.ctx, f[1], r[3].uw[0]);
                            DC_FIELD(FVector, y, call.ram, r[20].uw[0]) = f[0];
                            DC_FIELD(FVector, z, call.ram, r[20].uw[0]) = 0;
                            goto L1dcd8c;
                        }
                    L1dcd68:
                        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    L1dcd6c:
                        r[3].ud[0] = sd(r[17].ud[0]) < sd(sx(DC_MEMBER(MoveCols, count, call.ram, r[23].uw[0]))) ? 1 : 0;
                        if (r[3].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1dcb94))
                            return;
                    }
                }
            }
        L1dcd7c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dcd80:
            r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dc940))
                return;
        }
    L1dcd8c:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x150, saves);
    }
    DC_RESUMES(0x1dc820, 0x1dc86c, 0x1dc8bc, 0x1dc8d4, 0x1dc8e4, 0x1dc9dc, 0x1dc9f4, 0x1dca1c, 0x1dcb3c, 0x1dcb4c,
               0x1dcbbc, 0x1dcbcc, 0x1dcbe4, 0x1dcd1c, 0x1dcd2c, 0x1dcb94, 0x1dc940);

    // void CMonstorUnit::DrawMonstor(): the monsters drawn.
    DC_FUNCTION(0x1d8cd0, "DrawMonstor__12CMonstorUnitFv", void, CMonstorUnit_DrawMonstor, (Pointer<CMonstorUnit> self))
    {
        Frame<0x90> frame;
        World &w = world();
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x291800);
        MGGetAmbient(frame + 0x80);
        CTextureManager_ReloadTexture(0x1c75870, 0, 42);
        int i = 0;
        int n8;
        int n9;
        Pointer<CCharacter> character;
        int n10;
        int n11;
        int n12;
        int n13;
        int n14;
        int n21;
        int n22;
        int frame2;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = (i << 2) + i;
            int n2 = (n + (n << 2)) << 4;
            int n3 = n2 + self.address;
            if (Pointer<MonsterSlot>(n3 + 0x1e3d0)->state == 2 && Member(MonsterSlot, mimicState, uint32_t(n3 + 0x1e4a4)))
            {
                self->currentUnit = i;
                int n4 = i * 13584;
                int n5 = self.address + n4;
                Pointer<MonsterModel> monsterModel(n5 + 0x1fcd0);
                CCharacter_TextureAnime(monsterModel, 42);
                CMonstorUnit_PalletSet(self);
                if (self->stepHeld || int(Member(MonsterSlot, timer08, uint32_t(n2 + self.address + 0x1e3d8))) > 0)
                {
                    int n6 = n4 + self.address;
                    int n7 = n6 + 0x20938;
                    Member(MonsterModel, charas[0].motionNo, uint32_t(n7)) = Member(MonsterModel, charas[0].motionNo, uint32_t(n7));
                    Member(MonsterModel, charas[0].motionFlags, uint32_t(n6 + 0x20934)) = 1;
                    Member(MonsterModel, charas[0].motionOverride, uint32_t(n6 + 0x20930)) = Float(-1.0f).bits;
                    for (int i2 = 0; turn(i2 < int16_t(Member(MonsterSlot, partCount, uint32_t(n2 + self.address + 0x1e484)))); i2++)
                    {
                        n8 = i2 * 4528 + (n4 + self.address);
                        if (Member(CCharacter, rootFrame, uint32_t(n8 + 0x20f3c)))
                        {
                            n9 = n8 + 0x21ae8;
                            Member(CCharacter, motionNo, uint32_t(n9)) = Member(CCharacter, motionNo, uint32_t(n9));
                            Member(CCharacter, motionFlags, uint32_t(n8 + 0x21ae4)) = 1;
                            Member(CCharacter, motionOverride, uint32_t(n8 + 0x21ae0)) = Float(-1.0f).bits;
                        }
                    }
                }
                callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->step, int(monsterModel.address));
                callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->draw, int(monsterModel.address));
                for (int i3 = 0; turn(i3 < int16_t(Member(MonsterSlot, partCount, uint32_t(n2 + self.address + 0x1e484)))); i3++)
                {
                    if (Member(CCharacter, rootFrame, uint32_t(i3 * 4528 + (n4 + self.address) + 0x20f3c)))
                    {
                        character = Pointer<CCharacter>(n5 + (i3 + 1) * 4528 + 0x1fcd0);
                        callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->step, int(character.address));
                    }
                }
                Pointer<CDngStatusData> dunStatus(w.dunStatus);
                if (int8_t(dunStatus->dungeon) == 3 && int8_t(dunStatus->floor) == 17 && i == 1)
                    DrawBee(Member(MonsterModel, charas[0].rootFrame, uint32_t(n4 + self.address + 0x1fd8c)), 15);
                MGSetAmbient(frame + 0x80);
                for (int i4 = 0; turn(i4 < 16); i4++)
                {
                    n10 = (i << 3) + i;
                    n11 = ((n10 + (n10 << 3)) << 4) + self.address;
                    n12 = (i4 << 2) + n11;
                    if (Element(MonsterUnitWork, used, uint32_t(n12 + 0x55450)))
                        CFrame_GetWorldPosition(Element(MonsterUnitWork, frame, uint32_t(n12 + 0x55350)), n11 + (i4 << 4) + 0x55250, frame + 0x70);
                }
                for (int i5 = 0; turn(i5 < 16); i5++)
                {
                    n13 = i * 848 + self.address;
                    n14 = (i5 << 2) + n13;
                    if (Element(DamageCols, used, uint32_t(n14 + 0x5a650)))
                        CFrame_GetWorldPosition(Element(DamageCols, frame, uint32_t(n14 + 0x5a450)), n13 + (i5 << 4) + 0x5a350, frame + 0x70);
                }
                int n15 = ((i << 1) + i) << 4;
                int n16 = n15 + self.address;
                int n17 = n16 + 0x5ff74;
                if (Member(MonsterShot, state, uint32_t(n17)) == 1)
                {
                    CFrame_GetWorldPosition(Member(MonsterShot, frame, uint32_t(n16 + 0x5ff70)), n16 + 0x5ff60, frame + 0x70);
                    Member(MonsterShot, state, uint32_t(n17)) = 2;
                }
                int n18 = n15 + self.address;
                int n19 = n18 + 0x60274;
                if (Member(MonsterShot, state, uint32_t(n19)) == 1)
                {
                    CFrame_GetWorldPosition(Member(MonsterShot, frame, uint32_t(n18 + 0x60270)), n18 + 0x60260, frame + 0x70);
                    Member(MonsterShot, state, uint32_t(n19)) = 2;
                }
                int n20 = n2 + self.address;
                int lockOnTrg = Member(MonsterSlot, lockOnTrg, uint32_t(n20 + 0x1e4cc));
                if (lockOnTrg)
                    CFrame_GetWorldPosition(lockOnTrg, n20 + 0x1e4d0, frame + 0x70);
                int i6 = 0;
                for (;;)
                {
                    n21 = ((((i << 2) + i) << 1) + i) << 5;
                    if (i6 >= int(Member(MoveCols, count, uint32_t(n21 + self.address + 0x5d9a0))))
                        break;
                    loopTurned();
                    n22 = n21 + self.address;
                    frame2 = Element(MoveCols, frame, uint32_t((i6 << 2) + n22 + 0x5d910));
                    if (!frame2)
                        break;
                    CFrame_GetWorldPosition(frame2, n22 + (i6 << 4) + 0x5d850, frame + 0x70);
                    i6++;
                }
            }
            i++;
        }
    }

    // void CMonstorUnit::DrawMapSymbol(float *): the dungeon's monsters drawn on the minimap.
    DC_ROUTINE(0x1d7aa0, "DrawMapSymbol__12CMonstorUnitFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1d7adc: goto L1d7adc;
        case 0x1d7bac: goto L1d7bac;
        case 0x1d7bc4: goto L1d7bc4;
        case 0x1d7bdc: goto L1d7bdc;
        case 0x1d7c04: goto L1d7c04;
        case 0x1d7c18: goto L1d7c18;
        case 0x1d7c44: goto L1d7c44;
        case 0x1d7aec: goto L1d7aec;
        default: break;
        }
        call.open(0x80, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[18] = r[4];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29cf00;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1d7adc)) // CTextureManager::GetTexture
            return;
    L1d7adc:
        r[17] = r[2];
        r[16] = {};
        goto L1d7c48;
        for (;;)
        {
        L1d7aec:
            r[4].ud[0] = sx((r[16].uw[0] << 2) + r[16].uw[0]);
            r[4].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[18].uw[0]);
            r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
            r[5].ud[0] = sx(DC_MEMBER(MonsterSlot, state, call.ram, r[1].uw[0] - 0x1c30));
            r[3].ud[0] = sx(0xffffffff);
            if (r[5].ud[0] != r[3].ud[0])
            {
                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, mimicState, call.ram, r[1].uw[0] - 0x1b5c)));
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(world().equipMasuisyou);
                    if (r[3].ud[0] != 0)
                        goto L1d7b4c;
                    r[1].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(world().debugStatus.setting0C);
                    if (r[3].ud[0] != 0)
                    {
                    L1d7b4c:
                        r[4].ud[0] = 1;
                    }
                    else
                    {
                        r[3].ud[0] = 2;
                        if (r[5].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = 1;
                            goto L1d7b74;
                        }
                        r[4] = {};
                    }
                L1d7b74:
                    r[3].ud[0] = 1;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x50);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1d7bac))
                            return;
                    L1d7bac:
                        f[1] = gpWord(call, -0x7f80);
                        f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50);
                        f[20] = bozo::fmul(call.ctx, f[1], f[0]);
                        f[12] = f[20];
                        if (call.callGuest(8, 0x1110b0, 0x1d7bc4)) // fptosi
                            return;
                    L1d7bc4:
                        f[1] = gpWord(call, -0x7f80);
                        f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x58);
                        f[21] = bozo::fmul(call.ctx, f[1], f[0]);
                        f[12] = f[21];
                        if (call.callGuest(8, 0x1110b0, 0x1d7bdc)) // fptosi
                            return;
                    L1d7bdc:
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0x48;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = 0x60;
                        r[2].ud[0] = 8;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[2].uw[0];
                        f[12] = f[20];
                        if (call.callGuest(8, 0x1110b0, 0x1d7c04)) // fptosi
                            return;
                    L1d7c04:
                        r[2].ud[0] = sx(r[2].uw[0] + 0x180);
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = r[2].uw[0];
                        f[12] = f[21];
                        if (call.callGuest(8, 0x1110b0, 0x1d7c18)) // fptosi
                            return;
                    L1d7c18:
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[2].uw[0] + 0x44;
                        r[2].ud[0] = 8;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[2].uw[0];
                        r[4].ud[0] = 0;
                        r[5] = r[17];
                        r[6].ud[0] = sx(call.sp() + 0x60);
                        r[7].ud[0] = sx(call.sp() + 0x70);
                        if (call.callGuest(8, 0x15c000, 0x1d7c44)) // set2DSprite
                            return;
                    }
                }
            }
        L1d7c44:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1d7c48:
            r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1d7aec))
                return;
        }
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1d7aa0, 0x1d7adc, 0x1d7bac, 0x1d7bc4, 0x1d7bdc, 0x1d7c04, 0x1d7c18, 0x1d7c44, 0x1d7aec);

    // CMainItemModel::AllReleasItem(): it calls CMainItemModel::DeleteModel.
    DC_FUNCTION(0x1d4940, "AllReleasItem__14CMainItemModelFv", void, CMainItemModel_AllReleasItem, (Pointer<CMainItemModel> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            if (self->states[i] == 1)
                CMainItemModel_DeleteModel(self, i);
            i++;
        }
    }

    // CMainItemModel::SetThrowModel(int, float *, float *): it calls CMainItemModel::GetFreeModelNo, sceVu0CopyVector,
    // CFrame::SetPosition, CFrame::SetRotation.
    DC_FUNCTION(0x1d49c0, "SetThrowModel__14CMainItemModelFiPfPf", int, CMainItemModel_SetThrowModel, (int self, int a1, int a2, int a3))
    {
        int freeModelNo = CMainItemModel_GetFreeModelNo(self);
        int n = freeModelNo << 2;
        Pointer<CMainItemModel>(n + self)->states[0] = 2;
        sceVu0CopyVector(self + (freeModelNo << 4) + 9936, a3);
        int n2 = self + (((((freeModelNo << 3) + freeModelNo) << 1) + freeModelNo) << 5) + 208;
        CFrame_SetPosition(n2, a2);
        CFrame_SetRotation(n2, asFloat(*Pointer<uint32_t>(0x2a18b8)), 0.0f, 0.0f);
        Pointer<CMainItemModel> mainItemModel2(n + self);
        mainItemModel2->throwTimers[0] = 0;
        Pointer<CMainItemModel> mainItemModel3((a1 << 2) + self);
        mainItemModel2->cashes[0] = mainItemModel3->cashes[0];
        Pointer<CMainItemModel> mainItemModel4((mainItemModel3->cashes[0] << 2) + self);
        mainItemModel4->cashRefs[0]++;
        return freeModelNo;
    }

    // CMainItemModel::Draw(): it calls CFrame::SearchFrame, CTextureManager::ReloadTexture, sceVu0CopyVector,
    // CFrame::GetRotation, CFrame::SetPosition, CFrame::SetRotation, CFrame::SetReference, MGDraw and others.
    DC_FUNCTION(0x1d4ad0, "Draw__14CMainItemModelFv", void, CMainItemModel_Draw, (Pointer<CMainItemModel> self))
    {
        Frame<0x80> frame;
        int frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x29ce80);
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            Pointer<CMainItemModel> mainItemModel2((i << 2) + self.address);
            int states = mainItemModel2->states[0];
            if (states && states != -1)
            {
                if (states != 3)
                {
                    if (states != 2)
                    {
                        if (states == 1)
                        {
                            int n = mainItemModel2.address + 136;
                            CTextureManager_ReloadTexture(0x1c75870, 0, mainItemModel2->cashes[0] + 56);
                            int n2 = self.address + (((((i << 3) + i) << 1) + i) << 5) + 208;
                            sceVu0CopyVector(frame + 0x60, n2 + 544);
                            CFrame_GetRotation(n2, frame + 0x70);
                            CFrame_SetPosition(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n)))], frame + 0x60);
                            CFrame_SetRotation(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n)))], asFloat(Pointer<FVector>(frame + 0x70)->x), asFloat(Member(FVector, y, frame + 0x74)), asFloat(Member(FVector, z, frame + 0x78)));
                            CFrame_SetReference(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n)))], frame2);
                            MGDraw(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n)))]);
                        }
                    }
                    else
                    {
                        int n3 = mainItemModel2.address + 136;
                        CTextureManager_ReloadTexture(0x1c75870, 0, mainItemModel2->cashes[0] + 56);
                        int n4 = self.address + (((((i << 3) + i) << 1) + i) << 5) + 208;
                        sceVu0CopyVector(frame + 0x60, n4 + 544);
                        CFrame_GetRotation(n4, frame + 0x70);
                        CFrame_SetPosition(n4, frame + 0x60);
                        CFrame_SetPosition(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n3)))], frame + 0x60);
                        CFrame_SetRotation(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n3)))], asFloat(Pointer<FVector>(frame + 0x70)->x), asFloat(Member(FVector, y, frame + 0x74)), asFloat(Member(FVector, z, frame + 0x78)));
                        CFrame_DeleteReference(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n3)))]);
                        MGDraw(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n3)))]);
                    }
                }
                else
                {
                    int n5 = mainItemModel2.address + 136;
                    CTextureManager_ReloadTexture(0x1c75870, 0, mainItemModel2->cashes[0] + 56);
                    CFrame_DeleteReference(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n5)))]);
                    int n6 = self.address + (((((i << 3) + i) << 1) + i) << 5) + 208;
                    sceVu0CopyVector(frame + 0x60, n6 + 544);
                    CFrame_GetRotation(n6, frame + 0x70);
                    CFrame_SetPosition(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n5)))], frame + 0x60);
                    CFrame_SetRotation(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n5)))], asFloat(Pointer<FVector>(frame + 0x70)->x), asFloat(Member(FVector, y, frame + 0x74)), asFloat(Member(FVector, z, frame + 0x78)));
                    MGDraw(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n5)))]);
                }
            }
            i++;
        }
    }

    // CShockWave::Step(): it calls sinf.
    DC_FUNCTION(0x1d64e0, "Step__10CShockWaveFv", void, CShockWave_Step, (Pointer<CShockWave> self))
    {
        if (!self->active)
            return;
        Float phase = asFloat(self->phase);
        Float f = asFloat(*Pointer<uint32_t>(0x2a18b8));
        if (phase < f)
        {
            Float f2 = phase + f / asFloat(self->duration);
            self->phase = f2.bits;
            Float sinf2 = sinf(f2);
            self->alpha = (160.0f * sinf2).bits;
            self->size = (asFloat(self->baseSize) + asFloat(self->sizeGrowth) * sinf2).bits;
        }
        if (asFloat(self->phase) < asFloat(*Pointer<uint32_t>(0x2a18b8)))
            return;
        Float f3 = asFloat(self->alpha) - 5.0f;
        self->alpha = f3.bits;
        if (f3 > 0.0f)
            return;
        self->alpha = 0;
        self->active = 0;
    }

    // CWeaponEffect::InitSet(CFrame *, char *, char *): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x1d65c0, "InitSet__13CWeaponEffectFP6CFramePcPc", void, CWeaponEffect_InitSet, (Pointer<CWeaponEffect> self, int a1, int a2, int a3))
    {
        self->frameB = 0;
        self->frameA = 0;
        if (!a1)
            return;
        self->frameA = CFrame_SearchFrame(a1, a2);
        self->frameB = CFrame_SearchFrame(a1, a3);
    }

    // CWeaponEffect::Set(int, float, float): it calls CFrame::GetWorldPosition.
    DC_FUNCTION(0x1d6640, "Set__13CWeaponEffectFiff", void, CWeaponEffect_Set, (Pointer<CWeaponEffect> self, int a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        int n = frame + 0x20;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x27eb30);
        if (!self->frameA)
            return;
        if (!self->frameB)
            return;
        self->holdFrames = a1;
        self->pairFade = a2.bits;
        self->fade = Float(255.0f).bits;
        self->holdCount = 0;
        self->fadeFall = a3.bits;
        CFrame_GetWorldPosition(self->frameA, self.address + (self->head << 5) + 16, n);
        CFrame_GetWorldPosition(self->frameB, self.address + (((self->head << 1) + 1) << 4) + 16, frame + 0x20);
        self->pairs[int(self->head)].b.w = Float(1.0f).bits;
        Member(CWeaponEffect, pairs[0].a.w, uint32_t((self->head << 5) + self.address + 28)) = Float(1.0f).bits;
        self->pairFades[int(self->head)] = Float(128.0f).bits;
        self->pairLive[int(self->head)] = 1;
        self->head++;
        if (int(self->head) < 32)
            return;
        self->head = 0;
    }

    // CWeaponEffect::Step(): it calls CFrame::GetWorldPosition.
    DC_FUNCTION(0x1d6760, "Step__13CWeaponEffectFv", void, CWeaponEffect_Step, (Pointer<CWeaponEffect> self))
    {
        Frame<0x30> frame;
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x27eb40);
        if (!self->frameA)
            return;
        if (!self->frameB)
            return;
        int holdCount = self->holdCount;
        if (holdCount < int(self->holdFrames))
            self->holdCount = holdCount + 1;
        else
        {
            Float f = asFloat(self->fade) - asFloat(self->fadeFall);
            self->fade = f.bits;
            if (f <= 0.0f)
                self->fade = 0;
        }
        if (asFloat(self->fade) > 0.0f)
        {
            self->head++;
            if (int(self->head) >= 32)
                self->head = 0;
            CFrame_GetWorldPosition(self->frameA, self.address + (self->head << 5) + 16, frame + 0x20);
            CFrame_GetWorldPosition(self->frameB, self.address + (((self->head << 1) + 1) << 4) + 16, frame + 0x20);
            self->pairs[int(self->head)].b.w = Float(1.0f).bits;
            Member(CWeaponEffect, pairs[0].a.w, uint32_t((self->head << 5) + self.address + 28)) = Float(1.0f).bits;
            self->pairFades[int(self->head)] = self->fade;
            self->pairLive[int(self->head)] = 1;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Pointer<CWeaponEffect> weaponEffect((i << 2) + self.address);
            int n = weaponEffect.address + 1168;
            if (weaponEffect->pairLive[0])
            {
                Float f2 = asFloat(weaponEffect->pairFades[0]) - asFloat(self->pairFade);
                weaponEffect->pairFades[0] = f2.bits;
                if (f2 <= 0.0f)
                    Element(CWeaponEffect, pairLive, uint32_t(n)) = 0;
            }
            i++;
        }
    }

    // CWeaponEffect::Draw(): it calls MGSetGsALPHA, MGSetGsZBUF, MGRotTransPers, fptoui, set3DColSprite.
    DC_ROUTINE(0x1d6940, "Draw__13CWeaponEffectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1d69f4: goto L1d69f4;
        case 0x1d6a20: goto L1d6a20;
        case 0x1d6a88: goto L1d6a88;
        case 0x1d6ab4: goto L1d6ab4;
        case 0x1d6ad8: goto L1d6ad8;
        case 0x1d6b04: goto L1d6b04;
        case 0x1d6b20: goto L1d6b20;
        case 0x1d6b30: goto L1d6b30;
        case 0x1d6b48: goto L1d6b48;
        case 0x1d6b58: goto L1d6b58;
        case 0x1d6b8c: goto L1d6b8c;
        case 0x1d6a2c: goto L1d6a2c;
        case 0x1d6ba8: goto L1d6ba8;
        case 0x1d6bb4: goto L1d6bb4;
        default: break;
        }
        call.open(0xc0, saves);
        r[20] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, frameA, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
            goto L1d6978;
        r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, frameB, call.ram, r[20].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L1d6978:
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0xb0);
            DC_FIELD(GsAlphaReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7408));
            r[3].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xb0);
            r[6].ud[0] = 0 & 0x3;
            r[2].ud[0] = (r[3].ud[0] & sx(0xfffffffc)) | r[6].ud[0];
            DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xb0) = static_cast<uint8_t>(r[2].uw[0]);
            r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xb0);
            r[3].ud[0] = 0 + 0x8;
            r[2].ud[0] = (r[5].ud[0] & sx(0xfffffff3)) | r[3].ud[0];
            DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xb0) = static_cast<uint8_t>(r[2].uw[0]);
            r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xb0);
            r[2].ud[0] = (r[5].ud[0] & sx(0xffffffcf)) | sx(r[6].uw[0] << 4);
            DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xb0) = static_cast<uint8_t>(r[2].uw[0]);
            r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xb0);
            r[3].ud[0] = 0 + 0x40;
            r[2].ud[0] = (r[5].ud[0] & sx(0xffffff3f)) | r[3].ud[0];
            DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xb0) = static_cast<uint8_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x12ef90, 0x1d69f4)) // MGSetGsALPHA
                return;
        L1d69f4:
            r[4].ud[0] = sx(call.sp() + 0xb8);
            DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7410));
            r[5].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0xbc);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = (r[5].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
            DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0xbc) = static_cast<uint8_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x12eec0, 0x1d6a20)) // MGSetGsZBUF
                return;
        L1d6a20:
            r[17] = {};
            goto L1d6b90;
            for (;;)
            {
            L1d6a2c:
                if (r[17].ud[0] == 0)
                {
                    r[16].ud[0] = 0x1f;
                }
                else
                {
                    r[16].ud[0] = sx(r[17].uw[0] - 0x1);
                }
                r[19].ud[0] = sx(r[17].uw[0] << 2);
                r[2].ud[0] = sx(DC_ELEMENT(CWeaponEffect, pairLive, call.ram, (r[19].uw[0] + r[20].uw[0]) + 0x490));
                if (r[2].ud[0] != 0)
                {
                    r[18].ud[0] = sx(r[16].uw[0] << 2);
                    r[2].ud[0] = sx(DC_ELEMENT(CWeaponEffect, pairLive, call.ram, (r[18].uw[0] + r[20].uw[0]) + 0x490));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[20].uw[0] + (r[16].uw[0] << 5));
                        r[4].ud[0] = sx(call.sp() + 0x70);
                        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                        r[6] = {};
                        if (call.callGuest(8, 0x12e290, 0x1d6a88)) // MGRotTransPers
                            return;
                    L1d6a88:
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[20].uw[0] + (((r[16].uw[0] << 1) + 0x1) << 4));
                            r[4].ud[0] = sx(call.sp() + 0x80);
                            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                            r[6] = {};
                            if (call.callGuest(8, 0x12e290, 0x1d6ab4)) // MGRotTransPers
                                return;
                        L1d6ab4:
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(r[20].uw[0] + (r[17].uw[0] << 5));
                                r[4].ud[0] = sx(call.sp() + 0x90);
                                r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                                r[6] = {};
                                if (call.callGuest(8, 0x12e290, 0x1d6ad8)) // MGRotTransPers
                                    return;
                            L1d6ad8:
                                if (r[2].ud[0] != 0)
                                {
                                    r[2].ud[0] = sx(r[20].uw[0] + (((r[17].uw[0] << 1) + 0x1) << 4));
                                    r[4].ud[0] = sx(call.sp() + 0xa0);
                                    r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                                    r[6] = {};
                                    if (call.callGuest(8, 0x12e290, 0x1d6b04)) // MGRotTransPers
                                        return;
                                L1d6b04:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
                                        r[16].ud[0] = sx(r[2].uw[0] + 0x410);
                                        f[12] = DC_ELEMENT(CWeaponEffect, pairFades, call.ram, r[2].uw[0] + 0x410);
                                        if (call.callGuest(8, 0x111140, 0x1d6b20)) // fptoui
                                            return;
                                    L1d6b20:
                                        DC_FIELD(CWeaponEffect, color0Alpha, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                                        f[12] = DC_ELEMENT(CWeaponEffect, pairFades, call.ram, r[16].uw[0]);
                                        if (call.callGuest(8, 0x111140, 0x1d6b30)) // fptoui
                                            return;
                                    L1d6b30:
                                        DC_FIELD(CWeaponEffect, color1Alpha, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                                        r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                                        r[16].ud[0] = sx(r[2].uw[0] + 0x410);
                                        f[12] = DC_ELEMENT(CWeaponEffect, pairFades, call.ram, r[2].uw[0] + 0x410);
                                        if (call.callGuest(8, 0x111140, 0x1d6b48)) // fptoui
                                            return;
                                    L1d6b48:
                                        DC_FIELD(CWeaponEffect, color2Alpha, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                                        f[12] = DC_ELEMENT(CWeaponEffect, pairFades, call.ram, r[16].uw[0]);
                                        if (call.callGuest(8, 0x111140, 0x1d6b58)) // fptoui
                                            return;
                                    L1d6b58:
                                        DC_FIELD(CWeaponEffect, color3Alpha, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                                        r[2].ud[0] = sx(r[20].uw[0] + 0x51c);
                                        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
                                        r[4].ud[0] = 0;
                                        r[5].ud[0] = sx(call.sp() + 0x70);
                                        r[6].ud[0] = sx(call.sp() + 0x90);
                                        r[7].ud[0] = sx(call.sp() + 0x80);
                                        r[8].ud[0] = sx(call.sp() + 0xa0);
                                        r[9].ud[0] = sx(r[20].uw[0] + 0x510);
                                        r[10].ud[0] = sx(r[20].uw[0] + 0x518);
                                        r[11].ud[0] = sx(r[20].uw[0] + 0x514);
                                        if (call.callGuest(8, 0x15d1b0, 0x1d6b8c)) // set3DColSprite
                                            return;
                                    }
                                }
                            }
                        }
                    }
                }
            L1d6b8c:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1d6b90:
                r[2].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1d6a2c))
                    return;
            }
            r[4] = {};
            if (call.callGuest(8, 0x12ef90, 0x1d6ba8)) // MGSetGsALPHA
                return;
        L1d6ba8:
            r[4] = {};
            if (call.callGuest(8, 0x12eec0, 0x1d6bb4)) // MGSetGsZBUF
                return;
        }
    L1d6bb4:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1d6940, 0x1d69f4, 0x1d6a20, 0x1d6a88, 0x1d6ab4, 0x1d6ad8, 0x1d6b04, 0x1d6b20, 0x1d6b30, 0x1d6b48,
               0x1d6b58, 0x1d6b8c, 0x1d6a2c, 0x1d6ba8, 0x1d6bb4);

    // CRandomItem::Draw(): it calls sceVu0CopyVector, sinf, BtSet3DCellModel.
    DC_FUNCTION(0x1d6be0, "Draw__11CRandomItemFv", void, CRandomItem_Draw, (Pointer<CRandomItem> self))
    {
        Frame<0x50> frame;
        int i, n, n2, n3, itemNos, n4;
        Pointer<CRandomItem> randomItem, randomItem2;
        Float f;
        i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            n = i << 2;
            randomItem = Pointer<CRandomItem>(n + self.address);
            if (randomItem->kinds[0] != 0xffffffff && asFloat(randomItem->dists[0]) <= 200.0f)
            {
                sceVu0CopyVector(frame + 0x40, self.address + (i << 4) + 16);
                f = 8.0f * sinf(asFloat(Pointer<CRandomItem>(n + self.address)->phases[0]));
                Member(FVector, y, frame + 0x44) = (asFloat(Member(FVector, y, frame + 0x44)) + f).bits;
                randomItem2 = Pointer<CRandomItem>(n + self.address);
                if (randomItem2->amounts[0] != 0xffffffff)
                {
                    n2 = 64;
                    n3 = 0;
                }
                else
                {
                    itemNos = randomItem2->itemNos[0];
                    n4 = itemNos - 195;
                    if (uint32_t(n4) < 12)
                    {
                        jumpTable();
                        switch (n4)
                        {
                        case 1:
                            n2 = 64;
                            n3 = 64;
                            goto L1;
                        case 2:
                        case 4:
                        case 5:
                            break;
                        case 3:
                            n2 = 0;
                            n3 = 64;
                            goto L1;
                        default:
                            n2 = 0;
                            n3 = 0;
                            goto L1;
                        }
                    }
                    n2 = 64;
                    n3 = 192;
                L1:
                    if (itemNos >= 81 && itemNos < 86)
                    {
                        n2 = 0;
                        n3 = 128;
                    }
                    if (itemNos >= 111 && itemNos < 121)
                    {
                        n2 = 64;
                        n3 = 128;
                    }
                }
                BtSet3DCellModel(frame + 0x40, self->freeMapTexture, 3.5f, n2, n3, 64, 64, 128);
            }
            i++;
        }
    }

    // CRandomItem::MapSymbolDraw(): it calls CTextureManager::GetTexture, fptosi, set2DSprite.
    DC_FUNCTION(0x1d6da0, "MapSymbolDraw__11CRandomItemFv", void, CRandomItem_MapSymbolDraw, (int self))
    {
        Frame<0x80> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29cef0, -1);
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Pointer<CRandomItem> randomItem((i << 2) + self);
            if (randomItem->kinds[0] != 0xffffffff && randomItem->amounts[0] == 0xffffffff)
            {
                int n = i << 4;
                int fptosi2 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1870)) * (asFloat(Pointer<FVector>(n + self + 16)->x) - 80.0f));
                int fptosi3 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1870)) * (asFloat(Member(FVector, z, uint32_t(n + self + 24))) - 80.0f));
                Pointer<IntRect>(frame + 0x70)->x = 80;
                Member(IntRect, y, frame + 0x74) = 104;
                Member(IntRect, w, frame + 0x78) = 8;
                Member(IntRect, h, frame + 0x7c) = 8;
                Pointer<IntRect>(frame + 0x60)->x = fptosi2 + 388;
                Member(IntRect, y, frame + 0x64) = fptosi3 + 72;
                Member(IntRect, w, frame + 0x68) = 8;
                Member(IntRect, h, frame + 0x6c) = 8;
                set2DSprite(0, texture2, frame + 0x60, frame + 0x70);
            }
            i++;
        }
    }

    // CRandomItem::checkEvent(): a leaf (no calls).
    DC_FUNCTION(0x1d6ef0, "checkEvent__11CRandomItemFv", int, CRandomItem_checkEvent, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return -1;
            loopTurned();
            Pointer<CRandomItem> randomItem((i << 2) + self);
            int n = randomItem.address + 1172;
            int pendingItems = randomItem->pendingItems[0];
            if (pendingItems != -1)
            {
                Element(CRandomItem, pendingItems, uint32_t(n)) = -1;
                return pendingItems;
            }
            i++;
        }
    }

    // CRandomItem::checkErr(): a leaf (no calls).
    DC_FUNCTION(0x1d6f40, "checkErr__11CRandomItemFv", int, CRandomItem_checkErr, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return 0;
            loopTurned();
            Pointer<CRandomItem> randomItem((i << 2) + self);
            int n = randomItem.address + 1300;
            int getErrors = randomItem->getErrors[0];
            if (getErrors > 0 && getErrors < 3)
            {
                Element(CRandomItem, getErrors, uint32_t(n)) = 3;
                return 1;
            }
            i++;
        }
    }

    // CRandomItem::Set(float *, int, int, int): it calls CRandomItem::CheckID, sceVu0CopyVector.
    DC_FUNCTION(0x1d71f0, "Set__11CRandomItemFPfiii", int, CRandomItem_Set, (int self, int a1, int a2, int a3, int a4))
    {
        int iD = CRandomItem_CheckID(self);
        if (iD == -1)
            return iD;
        int n = iD << 4;
        int n2 = self + n;
        sceVu0CopyVector(n2 + 16, a1);
        int n3 = n + self;
        Member(FVector, y, uint32_t(n3 + 20)) = (asFloat(Member(FVector, y, uint32_t(n3 + 20))) + 1.75f).bits;
        Pointer<CRandomItem> randomItem((iD << 2) + self);
        randomItem->kinds[0] = a2;
        randomItem->amounts[0] = a3;
        randomItem->itemNos[0] = a4;
        randomItem->pendingItems[0] = -1;
        randomItem->states[0] = 0;
        randomItem->phases[0] = 0;
        randomItem->getErrors[0] = 0;
        return n2;
    }

    // CRandomItem::CheckID(): a leaf (no calls).
    DC_FUNCTION(0x1d72d0, "CheckID__11CRandomItemFv", int, CRandomItem_CheckID, (Pointer<CRandomItem> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
            {
                self->phase = 0;
                return -1;
            }
            loopTurned();
            if (self->kinds[i] == 0xffffffff)
                return i;
            i++;
        }
    }

    // CRandomItem::CheckItemNo(int): a leaf (no calls).
    DC_FUNCTION(0x1d7320, "CheckItemNo__11CRandomItemFi", int, CRandomItem_CheckItemNo, (int self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return 0;
            loopTurned();
            Pointer<CRandomItem> randomItem((i << 2) + self);
            if (randomItem->kinds[0] != 0xffffffff && randomItem->itemNos[0] == a1)
                return a1;
            i++;
        }
    }

    // CRandomItem::Step(): it calls SndSePlay.
    DC_FUNCTION(0x1d7380, "Step__11CRandomItemFv", void, CRandomItem_Step, (Pointer<CRandomItem> self))
    {
        Float f = asFloat(self->phase) + asFloat(*Pointer<uint32_t>(0x2a1d8c));
        self->phase = f.bits;
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a18a0));
        if (f > f2)
            self->phase = (asFloat(self->phase) - f2).bits;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Pointer<CRandomItem> randomItem((i << 2) + self.address);
            int n = randomItem.address + 656;
            if (randomItem->kinds[0] != 0xffffffff)
            {
                int n2 = randomItem.address + 912;
                int states = randomItem->states[0];
                if (states != 2)
                {
                    if (states != 1 && !states)
                    {
                        int n3 = randomItem.address + 1040;
                        Float f3 = asFloat(randomItem->phases[0]) + asFloat(*Pointer<uint32_t>(0x2a1d98));
                        randomItem->phases[0] = f3.bits;
                        if (f3 > asFloat(*Pointer<uint32_t>(0x2a18a0)))
                        {
                            Element(CRandomItem, states, uint32_t(n2)) = 1;
                            Element(CRandomItem, phases, uint32_t(n3)) = 0;
                            if (randomItem->itemNos[0] == 0xffffffff)
                                SndSePlay(221, -1, 0);
                            else
                                SndSePlay(222, -1, 0);
                        }
                    }
                }
                else
                {
                    Float f4 = asFloat(randomItem->phases[0]) + asFloat(*Pointer<uint32_t>(0x2a1d98));
                    randomItem->phases[0] = f4.bits;
                    if (f4 > asFloat(*Pointer<uint32_t>(0x2a1dac)))
                        Element(CRandomItem, kinds, uint32_t(n)) = -1;
                }
            }
            i++;
        }
    }

    // CStealItem::Initialize(CFrameVu1 *): a leaf (no calls).
    DC_FUNCTION(0x1d74e0, "Initialize__10CStealItemFP9CFrameVu1", void, CStealItem_Initialize, (Pointer<CStealItem> self, int a1))
    {
        self->model = a1;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            Pointer<CStealItem> stealItem((i << 2) + self.address);
            stealItem->state[0] = -1;
            stealItem->wordF0[0] = -1;
            i++;
        }
    }

    // CStealItem::Set(float *, int): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1d7520, "Set__10CStealItemFPfi", void, CStealItem_Set, (Pointer<CStealItem> self, int a1, int a2))
    {
        int n, i;
        Pointer<CStealItem> stealItem;
        n = -1;
        i = 0;
        for (;;)
        {
            if (i >= 8)
                goto L1;
            loopTurned();
            if (self->state[i] == 0xffffffff)
                break;
            i++;
        }
        n = i;
    L1:
        if (n == -1)
            return;
        sceVu0CopyVector(self.address + (n << 4) + 16, a1);
        stealItem = Pointer<CStealItem>((n << 2) + self.address);
        stealItem->baseY[0] = *Pointer<uint32_t>(a1 + 4);
        stealItem->state[0] = 0;
        stealItem->speed[0] = Float(0.5f).bits;
        stealItem->phase[0] = 0;
        stealItem->item[0] = a2;
        self->spinAngle = 0;
    }

    // CStealItem::Step(): it calls sceVu0CopyVector, sinf, sceVu0Normalize, sceVu0ScaleVectorXYZ, DistVector.
    DC_ROUTINE(0x1d7600, "Step__10CStealItemFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d7644: goto L1d7644;
        case 0x1d76f4: goto L1d76f4;
        case 0x1d7788: goto L1d7788;
        case 0x1d779c: goto L1d779c;
        case 0x1d7814: goto L1d7814;
        case 0x1d78b8: goto L1d78b8;
        case 0x1d78cc: goto L1d78cc;
        case 0x1d768c: goto L1d768c;
        default: break;
        }
        call.open(0xc0, saves);
        r[21] = r[4];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1d7644)) // sceVu0CopyVector
            return;
    L1d7644:
        r[3].ud[0] = 0x41700000;
        r[30].ud[0] = sx(call.sp() + 0xa4);
        DC_MEMBER(FVector, y, call.ram, r[30].uw[0]) = r[3].uw[0];
        f[0] = bozo::fadd(call.ctx, DC_FIELD(CStealItem, spinAngle, call.ram, r[21].uw[0]), gpWord(call, -0x7a40));
        DC_FIELD(CStealItem, spinAngle, call.ram, r[21].uw[0]) = f[0];
        f[1] = gpWord(call, -0x7a80);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1d7680;
        }
        f[0] = bozo::fsub(call.ctx, DC_FIELD(CStealItem, spinAngle, call.ram, r[21].uw[0]), f[1]);
        DC_FIELD(CStealItem, spinAngle, call.ram, r[21].uw[0]) = f[0];
    L1d7680:
        r[16] = {};
        goto L1d7900;
        for (;;)
        {
        L1d768c:
            r[18].ud[0] = sx(r[16].uw[0] << 2);
            r[4].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
            r[20].ud[0] = sx(r[4].uw[0] + 0xd0);
            r[5].ud[0] = sx(DC_ELEMENT(CStealItem, state, call.ram, r[4].uw[0] + 0xd0));
            r[3].ud[0] = sx(0xffffffff);
            if (r[5].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[5].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[5].ud[0] != r[3].ud[0])
                    {
                        if (r[5].ud[0] != 0)
                        {
                            goto L1d78fc;
                        }
                        r[23].ud[0] = sx(r[4].uw[0] + 0xb0);
                        f[1] = DC_ELEMENT(CStealItem, speed, call.ram, r[4].uw[0] + 0xb0);
                        f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7b40));
                        DC_ELEMENT(CStealItem, speed, call.ram, r[4].uw[0] + 0xb0) = f[0];
                        r[17].ud[0] = sx(r[4].uw[0] + 0x114);
                        f[12] = DC_ELEMENT(CStealItem, phase, call.ram, r[4].uw[0] + 0x114);
                        if (call.callGuest(8, 0x11d8a0, 0x1d76f4)) // sinf
                            return;
                    L1d76f4:
                        f[1] = bozo::fmul(call.ctx, 0x41400000u, f[0]);
                        r[3].ud[0] = sx((r[16].uw[0] << 4) + r[21].uw[0]);
                        r[22].ud[0] = sx(r[3].uw[0] + 0x14);
                        DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x14) = bozo::fadd(call.ctx, DC_ELEMENT(CStealItem, baseY, call.ram, (r[18].uw[0] + r[21].uw[0]) + 0x90), f[1]);
                        DC_ELEMENT(CStealItem, phase, call.ram, r[17].uw[0]) = bozo::fadd(call.ctx, DC_ELEMENT(CStealItem, phase, call.ram, r[17].uw[0]), gpWord(call, -0x7ac0));
                        r[18].ud[0] = sx(r[3].uw[0] + 0x10);
                        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0), DC_MEMBER(FVector, x, call.ram, r[3].uw[0] + 0x10));
                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4) = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, r[30].uw[0]), DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x14));
                        r[19].ud[0] = sx(r[3].uw[0] + 0x18);
                        f[1] = DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x18);
                        f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xa8), f[1]);
                        DC_MEMBER(FVector, z, call.ram, call.sp() + 0xb8) = f[0];
                        r[2].ud[0] = 0x3f800000;
                        DC_MEMBER(FVector, w, call.ram, call.sp() + 0xbc) = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        r[5] = r[4];
                        if (call.callGuest(8, 0x121648, 0x1d7788)) // sceVu0Normalize
                            return;
                    L1d7788:
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        r[5] = r[4];
                        f[12] = DC_ELEMENT(CStealItem, speed, call.ram, r[23].uw[0]);
                        if (call.callGuest(8, 0x122118, 0x1d779c)) // sceVu0ScaleVectorXYZ
                            return;
                    L1d779c:
                        DC_MEMBER(FVector, x, call.ram, r[18].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, r[18].uw[0]), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0));
                        DC_MEMBER(FVector, y, call.ram, r[22].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[22].uw[0]), DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4));
                        r[3].ud[0] = sx(call.sp() + 0xb8);
                        DC_MEMBER(FVector, z, call.ram, r[19].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[19].uw[0]), DC_MEMBER(FVector, z, call.ram, r[3].uw[0]));
                        f[1] = DC_ELEMENT(CStealItem, phase, call.ram, r[17].uw[0]);
                        f[0] = gpWord(call, -0x7f38);
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1d78fc;
                        }
                        r[3].ud[0] = 1;
                        DC_ELEMENT(CStealItem, state, call.ram, r[20].uw[0]) = r[3].uw[0];
                        goto L1d78fc;
                    }
                    r[17].ud[0] = sx(r[16].uw[0] << 4);
                    r[2].ud[0] = sx(r[21].uw[0] + r[17].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                    if (call.callGuest(8, 0x123590, 0x1d7814)) // DistVector
                        return;
                L1d7814:
                    r[3].ud[0] = 0x40a00000;
                    f[1] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1d7840;
                    }
                    r[3].ud[0] = 2;
                    DC_ELEMENT(CStealItem, state, call.ram, r[20].uw[0]) = r[3].uw[0];
                    goto L1d78fc;
                L1d7840:
                    r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                    r[18].ud[0] = sx(r[2].uw[0] + 0xb0);
                    DC_ELEMENT(CStealItem, speed, call.ram, r[2].uw[0] + 0xb0) = bozo::fadd(call.ctx, DC_ELEMENT(CStealItem, speed, call.ram, r[2].uw[0] + 0xb0), gpWord(call, -0x7ab4));
                    r[2].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
                    r[17].ud[0] = sx(r[2].uw[0] + 0x10);
                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0), DC_MEMBER(FVector, x, call.ram, r[2].uw[0] + 0x10));
                    r[19].ud[0] = sx(r[2].uw[0] + 0x14);
                    r[23].ud[0] = sx(call.sp() + 0xb4);
                    DC_MEMBER(FVector, y, call.ram, r[23].uw[0]) = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, r[30].uw[0]), DC_MEMBER(FVector, y, call.ram, r[2].uw[0] + 0x14));
                    r[20].ud[0] = sx(r[2].uw[0] + 0x18);
                    f[1] = DC_MEMBER(FVector, z, call.ram, r[2].uw[0] + 0x18);
                    f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xa8), f[1]);
                    r[22].ud[0] = sx(call.sp() + 0xb8);
                    DC_MEMBER(FVector, z, call.ram, r[22].uw[0]) = f[0];
                    r[2].ud[0] = 0x3f800000;
                    DC_MEMBER(FVector, w, call.ram, call.sp() + 0xbc) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0xb0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x1d78b8)) // sceVu0Normalize
                        return;
                L1d78b8:
                    r[4].ud[0] = sx(call.sp() + 0xb0);
                    r[5] = r[4];
                    f[12] = DC_ELEMENT(CStealItem, speed, call.ram, r[18].uw[0]);
                    if (call.callGuest(8, 0x122118, 0x1d78cc)) // sceVu0ScaleVectorXYZ
                        return;
                L1d78cc:
                    DC_MEMBER(FVector, x, call.ram, r[17].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, r[17].uw[0]), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0));
                    DC_MEMBER(FVector, y, call.ram, r[19].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[19].uw[0]), DC_MEMBER(FVector, y, call.ram, r[23].uw[0]));
                    f[1] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                    f[0] = bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, r[22].uw[0]));
                    DC_MEMBER(FVector, z, call.ram, r[20].uw[0]) = f[0];
                }
            }
        L1d78fc:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1d7900:
            r[3].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1d768c))
                return;
        }
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1d7600, 0x1d7644, 0x1d76f4, 0x1d7788, 0x1d779c, 0x1d7814, 0x1d78b8, 0x1d78cc, 0x1d768c);

    // CStealItem::Draw(): it calls CFrame::SetPosition, CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1d7940, "Draw__10CStealItemFv", void, CStealItem_Draw, (Pointer<CStealItem> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            if (self->state[i] != 0xffffffff)
            {
                CFrame_SetPosition(self->model, self.address + (i << 4) + 16);
                CFrame_SetRotation(self->model, asFloat(self->spinAngle), 0.0f, 0.0f);
                MGDraw(self->model);
            }
            i++;
        }
    }

    // CStealItem::checkEvent(): a leaf (no calls).
    DC_FUNCTION(0x1d79e0, "checkEvent__10CStealItemFv", int, CStealItem_checkEvent, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return -1;
            loopTurned();
            Pointer<CStealItem> stealItem((i << 2) + self);
            int n = stealItem.address + 208;
            int state = stealItem->state[0];
            if (state != -1 && state == 2)
            {
                Element(CStealItem, state, uint32_t(n)) = -1;
                return stealItem->item[0];
            }
            i++;
        }
    }

    // CMonstorUnit::GetMonstorNum(): a leaf (no calls).
    DC_FUNCTION(0x1d7a40, "GetMonstorNum__12CMonstorUnitFv", int, CMonstorUnit_GetMonstorNum, (int self))
    {
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 16)
                return i;
            loopTurned();
            int n = (i2 << 2) + i2;
            if (Pointer<MonsterSlot>(((n + (n << 2)) << 4) + self + 0x1e3d0)->state != 0xffffffff)
                i++;
            i2++;
        }
    }

    // CMonstorUnit::CheckEventFlag2(): a leaf (no calls).
    DC_FUNCTION(0x1d7f30, "CheckEventFlag2__12CMonstorUnitFv", int, CMonstorUnit_CheckEventFlag2, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return -1;
            loopTurned();
            int n = (i << 2) + i;
            int n2 = ((n + (n << 2)) << 4) + self;
            if (Pointer<MonsterSlot>(n2 + 0x1e3d0)->state == 2)
            {
                int n3 = n2 + 0x1e4c8;
                if (Member(MonsterSlot, half0F8, uint32_t(n3)))
                {
                    Member(MonsterSlot, half0F8, uint32_t(n3)) = 0;
                    return int16_t(Member(MonsterSlot, half0F6, uint32_t(n2 + 0x1e4c6)));
                }
            }
            i++;
        }
    }

    // CMonstorUnit::ArrangementPos(CDungeonMap *, int, int, int): it calls SearchiDoPutArea,
    // CDungeonMap::CheckTreasureBox, CDungeonMap::CheckAtra, CDungeonMap::CheckTrapCircle, DistVector, rand, fptosi,
    // CMonstorUnit::SetupViewMonstor and others.
    DC_FUNCTION(0x1d7fc0, "ArrangementPos__12CMonstorUnitFP11CDungeonMapiii", void, CMonstorUnit_ArrangementPos, (Pointer<CMonstorUnit> self, int a1, int a2, int a3, int a4))
    {
        Frame<0xf0> frame;
        for (int i = 0; turn(i < 10); i++)
            *Pointer<uint32_t>((i << 2) + (frame + 0) + 192) = 0;
        int i2 = 0;
        int n2;
        int i4;
        int n3;
        Pointer<MonsterModel> monsterModel;
        int i5;
        int i6;
        int n4;
        Pointer<MonsterModel> monsterModel2;
        int fptosi2;
        int at_1046f82;
        int n5;
        int half078;
        int n6;
        for (;;)
        {
            if (i2 >= a2)
            {
                CMonstorUnit_SetKey(self);
                return;
            }
            loopTurned();
            int n = 0;
            int i3 = 0;
            while (turn(!n))
            {
                i3++;
                if (i3 >= 65000)
                    n = 1;
                SearchiDoPutArea(a1 + 40016, 0, 0, 20, 20, frame + 0xa0);
                if (CDungeonMap_CheckTreasureBox(a1, frame + 0xa0, 20.0f) && CDungeonMap_CheckAtra(a1, frame + 0xa0, 20.0f) && !CDungeonMap_CheckTrapCircle(a1, frame + 0xa0, 20.0f))
                {
                    n2 = 0;
                    for (i4 = 0; turn(i4 < 16); i4++)
                    {
                        n3 = (i4 << 2) + i4;
                        if (Pointer<MonsterSlot>(((n3 + (n3 << 2)) << 4) + self.address + 0x1e3d0)->state != 0xffffffff)
                        {
                            monsterModel = Pointer<MonsterModel>(self.address + i4 * 13584 + 0x1fcd0);
                            callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0xb0));
                            if (DistVector2(frame + 0xb0, frame + 0xa0) <= 25.0f)
                                n2 = 1;
                        }
                    }
                    if (!n2)
                    {
                        i5 = 0;
                        for (i6 = 0; turn(i6 < 16); i6++)
                        {
                            n4 = (i6 << 2) + i6;
                            if (Pointer<MonsterSlot>(((n4 + (n4 << 2)) << 4) + self.address + 0x1e3d0)->state != 0xffffffff)
                            {
                                monsterModel2 = Pointer<MonsterModel>(self.address + i6 * 13584 + 0x1fcd0);
                                callAt<void>(Pointer<CCharacterVtbl>(monsterModel2->charas[0].vtable)->getPositionPtr, int(monsterModel2.address), int(frame + 0xb0));
                                if (DistVector2(frame + 0xb0, frame + 0xa0) <= 480.0f)
                                    i5++;
                            }
                        }
                        if (i5 < 3)
                        {
                            fptosi2 = a3;
                            if (a3 == -1)
                            {
                                at_1046f82 = at_1046f8();
                                fptosi2 = fptosi(Float(int(self->baseModelCount)) * Float(at_1046f82) / 2.1474836e+09f);
                                n5 = fptosi2 << 2;
                                half078 = int16_t(Member(MonsterParams, half078, uint32_t(((((n5 + fptosi2) << 3) - fptosi2) << 2) + self.address + 0x1dea8)));
                                if (half078 && half078 != 3)
                                {
                                    n6 = n5 + (frame + 0) + 192;
                                    if (*Pointer<uint32_t>(n6))
                                        continue;
                                    *Pointer<uint32_t>(n6) = 1;
                                }
                            }
                            CMonstorUnit_SetupViewMonstor(self, fptosi2, frame + 0xa0, -1);
                            n = 1;
                        }
                    }
                }
            }
            i2++;
        }
    }

    // CMonstorUnit::AllBin2(): a leaf (no calls).
    DC_FUNCTION(0x1d8360, "AllBin2__12CMonstorUnitFv", void, CMonstorUnit_AllBin2, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = (i << 2) + i;
            Member(MonsterSlot, bin2, uint32_t(((n + (n << 2)) << 4) + self + 0x1e3e0)) = 300;
            i++;
        }
    }

    // CMonstorUnit::PalletSet(): it calls MGGetAmbient, MGSetAmbient.
    DC_FUNCTION(0x1d83b0, "PalletSet__12CMonstorUnitFv", void, CMonstorUnit_PalletSet, (Pointer<CMonstorUnit> self))
    {
        Frame<0x30> frame;
        MGGetAmbient(frame + 0x20);
        int currentUnit = self->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        int n2 = ((n + (n << 2)) << 4) + self.address;
        if (int(Member(MonsterSlot, pallet, uint32_t(n2 + 0x1e534))) > 0)
        {
            Pointer<FVector>(frame + 0x20)->x = Member(MonsterSlot, colorR, uint32_t(n2 + 0x1e510));
            int currentUnit2 = self->currentUnit;
            int n3 = (currentUnit2 << 2) + currentUnit2;
            Member(FVector, y, frame + 0x24) = Member(MonsterSlot, colorG, uint32_t(((n3 + (n3 << 2)) << 4) + self.address + 0x1e514));
            int currentUnit3 = self->currentUnit;
            int n4 = (currentUnit3 << 2) + currentUnit3;
            Member(FVector, z, frame + 0x28) = Member(MonsterSlot, colorB, uint32_t(((n4 + (n4 << 2)) << 4) + self.address + 0x1e518));
        }
        int currentUnit4 = self->currentUnit;
        int n5 = (currentUnit4 << 2) + currentUnit4;
        Member(FVector, w, frame + 0x2c) = Member(MonsterSlot, alphaNow, uint32_t(((n5 + (n5 << 2)) << 4) + self.address + 0x1e4f0));
        int currentUnit5 = self->currentUnit;
        int n6 = (currentUnit5 << 2) + currentUnit5;
        int n7 = ((n6 + (n6 << 2)) << 4) + self.address;
        if (Member(MonsterSlot, tintOn, uint32_t(n7 + 0x1e530)))
        {
            Pointer<FVector>(frame + 0x20)->x = Member(MonsterSlot, tintR, uint32_t(n7 + 0x1e520));
            int currentUnit6 = self->currentUnit;
            int n8 = (currentUnit6 << 2) + currentUnit6;
            Member(FVector, y, frame + 0x24) = Member(MonsterSlot, tintG, uint32_t(((n8 + (n8 << 2)) << 4) + self.address + 0x1e524));
            int currentUnit7 = self->currentUnit;
            int n9 = (currentUnit7 << 2) + currentUnit7;
            Member(FVector, z, frame + 0x28) = Member(MonsterSlot, tintB, uint32_t(((n9 + (n9 << 2)) << 4) + self.address + 0x1e528));
            int currentUnit8 = self->currentUnit;
            int n10 = (currentUnit8 << 2) + currentUnit8;
            Member(MonsterSlot, tintOn, uint32_t(((n10 + (n10 << 2)) << 4) + self.address + 0x1e530)) = 0;
        }
        MGSetAmbient(frame + 0x20);
    }

    // CMonstorUnit::PalletStep(): it calls MGGetAmbient, sceVu0CopyVector.
    DC_FUNCTION(0x1d8570, "PalletStep__12CMonstorUnitFv", int, CMonstorUnit_PalletStep, (Pointer<CMonstorUnit> self))
    {
        Frame<0x30> frame;
        int currentUnit = self->currentUnit;
        int n = (currentUnit << 2) + currentUnit;
        int n2 = ((n + (n << 2)) << 4) + self.address;
        int n3 = n2 + 0x1e4f8;
        int alphaWait = Member(MonsterSlot, alphaWait, uint32_t(n3));
        if (!alphaWait)
        {
            Member(MonsterSlot, alphaNow, uint32_t(n2 + 0x1e4f0)) = (asFloat(Member(MonsterSlot, alphaNow, uint32_t(n2 + 0x1e4f0))) - asFloat(Member(MonsterSlot, alpha, uint32_t(n2 + 0x1e4f4)))).bits;
            int currentUnit2 = self->currentUnit;
            int n4 = (currentUnit2 << 2) + currentUnit2;
            int n5 = ((n4 + (n4 << 2)) << 4) + self.address + 0x1e4f0;
            if (asFloat(Member(MonsterSlot, alphaNow, uint32_t(n5))) <= 0.0f)
                Member(MonsterSlot, alphaNow, uint32_t(n5)) = 0;
            int currentUnit3 = self->currentUnit;
            int n6 = (currentUnit3 << 2) + currentUnit3;
            int n7 = ((n6 + (n6 << 2)) << 4) + self.address + 0x1e4f0;
            if (asFloat(Member(MonsterSlot, alphaNow, uint32_t(n7))) >= 128.0f)
                Member(MonsterSlot, alphaNow, uint32_t(n7)) = Float(128.0f).bits;
        }
        else
            Member(MonsterSlot, alphaWait, uint32_t(n3)) = alphaWait - 1;
        int currentUnit4 = self->currentUnit;
        int n8 = (currentUnit4 << 2) + currentUnit4;
        int n9 = ((n8 + (n8 << 2)) << 4) + self.address;
        Member(MonsterSlot, shadowOn, uint32_t(n9 + 0x1e4a0)) = Member(MonsterSlot, shadowFlag, uint32_t(n9 + 0x1e4a2));
        int currentUnit5 = self->currentUnit;
        int n10 = (currentUnit5 << 2) + currentUnit5;
        int n11 = ((n10 + (n10 << 2)) << 4) + self.address;
        if (asFloat(Member(MonsterSlot, alphaNow, uint32_t(n11 + 0x1e4f0))) <= 32.0f)
            Member(MonsterSlot, shadowOn, uint32_t(n11 + 0x1e4a0)) = 0;
        MGGetAmbient(frame + 0x20);
        int currentUnit6 = self->currentUnit;
        int n12 = (currentUnit6 << 2) + currentUnit6;
        int n13 = self.address + ((n12 + (n12 << 2)) << 4);
        sceVu0CopyVector(n13 + 0x1e510, frame + 0x20);
        int currentUnit7 = self->currentUnit;
        int n14 = (currentUnit7 << 2) + currentUnit7;
        int n15 = ((n14 + (n14 << 2)) << 4) + self.address;
        if (int(Member(MonsterSlot, pallet, uint32_t(n15 + 0x1e534))) <= 0)
            return n13;
        Member(MonsterSlot, pulse, uint32_t(n15 + 0x1e53c)) = (asFloat(Member(MonsterSlot, pulse, uint32_t(n15 + 0x1e53c))) + asFloat(Member(MonsterSlot, pulseStep, uint32_t(n15 + 0x1e538)))).bits;
        int currentUnit8 = self->currentUnit;
        int n16 = (currentUnit8 << 2) + currentUnit8;
        int n17 = ((n16 + (n16 << 2)) << 4) + self.address;
        if (asFloat(Member(MonsterSlot, pulseStep, uint32_t(n17 + 0x1e538))) <= 0.0f)
        {
            int n18 = n17 + 0x1e53c;
            if (asFloat(Member(MonsterSlot, pulse, uint32_t(n18))) <= 0.0f)
            {
                Member(MonsterSlot, pulse, uint32_t(n18)) = 0;
                int currentUnit9 = self->currentUnit;
                int n19 = (currentUnit9 << 2) + currentUnit9;
                int n20 = ((n19 + (n19 << 2)) << 4) + self.address;
                Member(MonsterSlot, pulseStep, uint32_t(n20 + 0x1e538)) = (asFloat(Member(MonsterSlot, pulseStep, uint32_t(n20 + 0x1e538))) * -1.0f).bits;
                int currentUnit10 = self->currentUnit;
                int n21 = (currentUnit10 << 2) + currentUnit10;
                int n22 = ((n21 + (n21 << 2)) << 4) + self.address;
                Member(MonsterSlot, pallet, uint32_t(n22 + 0x1e534))--;
            }
        }
        else
        {
            int n23 = n17 + 0x1e53c;
            if (asFloat(Member(MonsterSlot, pulse, uint32_t(n23))) >= 1.0f)
            {
                Member(MonsterSlot, pulse, uint32_t(n23)) = Float(1.0f).bits;
                int currentUnit11 = self->currentUnit;
                int n24 = (currentUnit11 << 2) + currentUnit11;
                int n25 = ((n24 + (n24 << 2)) << 4) + self.address;
                Member(MonsterSlot, pulseStep, uint32_t(n25 + 0x1e538)) = (asFloat(Member(MonsterSlot, pulseStep, uint32_t(n25 + 0x1e538))) * -1.0f).bits;
            }
        }
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return n13;
            loopTurned();
            int n26 = i << 2;
            int currentUnit12 = self->currentUnit;
            int n27 = (currentUnit12 << 2) + currentUnit12;
            int n28 = ((n27 + (n27 << 2)) << 4) + self.address;
            int n29 = n26 + n28;
            *Pointer<uint32_t>(n29 + 0x1e510) = (asFloat(*Pointer<uint32_t>(n29 + 0x1e510)) + asFloat(Member(MonsterSlot, pulse, uint32_t(n28 + 0x1e53c))) * (asFloat(*Pointer<uint32_t>(n29 + 0x1e500)) - asFloat(*Pointer<uint32_t>(n26 + (frame + 0) + 32)))).bits;
            i++;
        }
    }

    // CMonstorUnit::SoundCheck(): it calls SndSeSeqPlayStop, SndGetVolPan, SndSetSeVolf, SndSetSePanf, SndSePlay.
    DC_FUNCTION(0x1d8990, "SoundCheck__12CMonstorUnitFv", int, CMonstorUnit_SoundCheck, (Pointer<CMonstorUnit> self))
    {
        Frame<0x70> frame;
        Pointer<MonsterModel> monsterModel(self.address + self->currentUnit * 13584 + 0x1fcd0);
        int sndSetSePanf = callAt<int>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x50));
        int currentUnit = self->currentUnit;
        Float motionFrame = asFloat(Member(MonsterModel, charas[0].motionFrame, uint32_t(currentUnit * 13584 + self.address + 0x1ffc0)));
        Float f = 50.0f;
        Float f2 = 500.0f;
        int n = (currentUnit << 2) + currentUnit;
        if (int16_t(Member(MonsterSlot, half040, uint32_t(((n + (n << 2)) << 4) + self.address + 0x1e410))) == 2)
        {
            f = 350.0f;
            f2 = 1000.0f;
        }
        int n2 = (((currentUnit << 4) + currentUnit) << 4) + self.address;
        if (asFloat(Member(MonsterSounds, loopFrom, uint32_t(n2 + 0x5ef50))) <= motionFrame && asFloat(Member(MonsterSounds, loopTo, uint32_t(n2 + 0x5ef54))) > motionFrame)
        {
            SndSeSeqPlayStop(Member(MonsterSounds, loopSe, uint32_t(n2 + 0x5ef5c)), Member(MonsterSounds, loopLength, uint32_t(n2 + 0x5ef58)), currentUnit << 1);
            SndGetVolPan(frame + 0x60, frame + 0x64, frame + 0x50, f, f2);
            int currentUnit2 = self->currentUnit;
            SndSetSeVolf(Member(MonsterSounds, loopSe, uint32_t((((currentUnit2 << 4) + currentUnit2) << 4) + self.address + 0x5ef5c)), asFloat(Member(MonstorSoundCheckFrame, volume, frame + 0x60)), currentUnit2 << 1);
            int currentUnit3 = self->currentUnit;
            sndSetSePanf = SndSetSePanf(Member(MonsterSounds, loopSe, uint32_t((((currentUnit3 << 4) + currentUnit3) << 4) + self.address + 0x5ef5c)), asFloat(Member(MonstorSoundCheckFrame, pan, frame + 0x64)), currentUnit3 << 1);
        }
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return sndSetSePanf;
            loopTurned();
            int currentUnit4 = self->currentUnit;
            int n3 = i << 2;
            int n4 = n3 + ((((currentUnit4 << 4) + currentUnit4) << 4) + self.address);
            int n5 = n4 + 0x5ef10;
            int frameWait = Element(MonsterSounds, frameWait, uint32_t(n5));
            if (frameWait > 0)
                Element(MonsterSounds, frameWait, uint32_t(n5)) = frameWait - 1;
            else
            {
                int frameSe = Element(MonsterSounds, frameSe, uint32_t(n4 + 0x5eed0));
                if (frameSe != -1 && asFloat(Element(MonsterSounds, frameFrom, uint32_t(n4 + 0x5ee50))) <= motionFrame && asFloat(Element(MonsterSounds, frameTo, uint32_t(n4 + 0x5ee90))) > motionFrame)
                {
                    SndSePlay(frameSe, -1, 0);
                    SndGetVolPan(frame + 0x68, frame + 0x6c, frame + 0x50, f, f2);
                    int currentUnit5 = self->currentUnit;
                    SndSetSeVolf(Element(MonsterSounds, frameSe, uint32_t(n3 + ((((currentUnit5 << 4) + currentUnit5) << 4) + self.address) + 0x5eed0)), asFloat(Member(MonstorSoundCheckFrame, volume2, frame + 0x68)), 0);
                    int currentUnit6 = self->currentUnit;
                    sndSetSePanf = SndSetSePanf(Element(MonsterSounds, frameSe, uint32_t(n3 + ((((currentUnit6 << 4) + currentUnit6) << 4) + self.address) + 0x5eed0)), asFloat(Member(MonstorSoundCheckFrame, pan2, frame + 0x6c)), 0);
                    int currentUnit7 = self->currentUnit;
                    Element(MonsterSounds, frameWait, uint32_t(n3 + ((((currentUnit7 << 4) + currentUnit7) << 4) + self.address) + 0x5ef10)) = 10;
                }
            }
            i++;
        }
    }

    // set3DCellModel(float *, char *, float, int, int, int, int): it calls CTextureManager::GetTexture,
    // MGRotTransPers3DSprite, set3DSprite.
    DC_FUNCTION(0x1d92f0, "set3DCellModel__FPfPcfiiii", void, set3DCellModel, (int a0, int a1, Float a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xd0> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, a1, -1);
        *Pointer<uint32_t>(a0 + 12) = 0x3f800000;
        if (MGRotTransPers3DSprite(frame + 0x80, frame + 0xb0, a0, a2, a2 / 2.0f, 0) != 1)
            return;
        Pointer<IntVector>(frame + 0x90)->x = Pointer<IntVector>(frame + 0xb0)->x;
        Member(IntVector, y, frame + 0x94) = Member(IntVector, y, frame + 0x84);
        Member(IntVector, z, frame + 0x98) = Member(IntVector, z, frame + 0x88);
        Pointer<IntVector>(frame + 0xa0)->x = Pointer<IntVector>(frame + 0x80)->x;
        Member(IntVector, y, frame + 0xa4) = Member(IntVector, y, frame + 0xb4);
        Member(IntVector, z, frame + 0xa8) = Member(IntVector, z, frame + 0xb8);
        Pointer<IntRect>(frame + 0xc0)->x = a3;
        Member(IntRect, y, frame + 0xc4) = a4;
        Member(IntRect, w, frame + 0xc8) = a5;
        Member(IntRect, h, frame + 0xcc) = a6;
        set3DSprite2(0, texture2, frame + 0xc0, frame + 0x80, frame + 0x90, frame + 0xa0, frame + 0xb0, 128);
    }

    // InitBee(CFrame *, int): it calls CFrame::GetFrameNum, printf, rand, fptosi.
    DC_FUNCTION(0x1d9420, "InitBee__FP6CFramei", int, InitBee, (int a0, int a1))
    {
        int frameNum = CFrame_GetFrameNum(a0);
        at_104698(0x29cf40);
        for (int i = 0; turn(i < frameNum * a1); i++)
        {
            Float f = 6.0f * Float(at_1046f8()) / 2.1474836e+09f;
            int n = i << 3;
            Member(BeeCell, frame, uint32_t(n + 0x1d87384)) = f.bits;
            Pointer<BeeCell>(n + 0x1d87380)->row = fptosi(2.0f * Float(at_1046f8()) / 2.1474836e+09f);
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= frameNum)
                return at_104698(0x29cf50);
            loopTurned();
            *Pointer<uint16_t>(a0 + (((((i2 << 2) + i2) << 3) - i2) << 4) + 176) = 0;
            i2++;
        }
    }

    // DrawBee(CFrame *, int): it calls CFrame::GetFrameNum, MGSetGsZBUF, setAlphaFlag, CFrame::GetLWMatrix,
    // sceVu0InterVectorXYZ, fptosi, set3DCellModel, MGSetGsALPHA.
    DC_FUNCTION(0x1d9590, "DrawBee__FP6CFramei", int, DrawBee, (int a0, int a1))
    {
        Frame<0x130> frame;
        int frameNum = CFrame_GetFrameNum(a0);
        Pointer<GsZbufReg> gsZbufReg(frame + 0x120);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x124) = (Member(GsZbufFields, mask, frame + 0x124) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0x128);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x128)->blend = (Pointer<GsAlphaFields>(frame + 0x128)->blend & -4) | 2;
        Pointer<GsAlphaFields>(frame + 0x128)->blend &= -13;
        Pointer<GsAlphaFields>(frame + 0x128)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0x128)->blend = (Pointer<GsAlphaFields>(frame + 0x128)->blend & -193) | 64;
        setAlphaFlag(0, gsAlphaReg);
        int i = 0;
        int i2 = 2;
        int n;
        int n2;
        int fptosi2;
        int n3;
        int n4;
        Float f;
        for (;;)
        {
            if (i2 >= frameNum)
            {
                MGSetGsALPHA(0);
                return MGSetGsZBUF(0);
            }
            loopTurned();
            Pointer<CFrame> frame2(a0 + (((((i2 << 2) + i2) << 3) - i2) << 4));
            CFrame_GetLWMatrix(frame2, frame + 0x90);
            CFrame_GetLWMatrix(frame2->parent, frame + 0xd0);
            for (int i3 = 0; turn(i3 < a1); i3++)
            {
                sceVu0InterVectorXYZ(frame + 0x110, frame + 0x100, frame + 0xc0, 1.0f / Float(a1) * Float(i3));
                Member(FVector, w, frame + 0x11c) = Float(1.0f).bits;
                n = i << 3;
                n2 = n + 0x1d87384;
                fptosi2 = fptosi(asFloat(Member(BeeCell, frame, uint32_t(n2))));
                n3 = Pointer<BeeCell>(n + 0x1d87380)->row << 6;
                n4 = fptosi2 << 6;
                set3DCellModel(frame + 0x110, 0x29cf60, 7.0f, n4, n3, n4 + 64, n3 + 64);
                f = asFloat(Member(BeeCell, frame, uint32_t(n2))) + asFloat(*Pointer<uint32_t>(0x2a1d0c));
                Member(BeeCell, frame, uint32_t(n2)) = f.bits;
                if (f > 5.0f)
                    Member(BeeCell, frame, uint32_t(n2)) = 0;
                i++;
            }
            i2++;
        }
    }

    // CMonstorUnit::DrawShadowMonstor(): it calls CFrame::SetPosition, CFrame::SetRotation, MGDrawShadowFast.
    DC_FUNCTION(0x1d9800, "DrawShadowMonstor__12CMonstorUnitFv", void, CMonstorUnit_DrawShadowMonstor, (int self))
    {
        Frame<0x90> frame;
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x291810);
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = (i << 2) + i;
            int n2 = (n + (n << 2)) << 4;
            int n3 = n2 + self;
            if (Pointer<MonsterSlot>(n3 + 0x1e3d0)->state == 2 && Member(MonsterSlot, shadowOn, uint32_t(n3 + 0x1e4a0)) && Member(MonsterSlot, mimicState, uint32_t(n3 + 0x1e4a4)))
            {
                int n4 = i * 13584 + self;
                int n5 = n4 + 0x1fd90;
                if (Member(MonsterModel, charas[0].partFrame, uint32_t(n5)))
                {
                    Pointer<MonsterModel> monsterModel(n4 + 0x1fcd0);
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->shadowStep, int(monsterModel.address), n3);
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x60));
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getRotationPtr, int(monsterModel.address), int(frame + 0x70));
                    CFrame_SetPosition(Member(MonsterModel, charas[0].partFrame, uint32_t(n5)), frame + 0x60);
                    CFrame_SetRotation(Member(MonsterModel, charas[0].partFrame, uint32_t(n5)), 0.0f, asFloat(*Pointer<uint32_t>(frame + 0x74)), 0.0f);
                    *Pointer<uint32_t>(frame + 0x64) = (asFloat(*Pointer<uint32_t>(frame + 0x64)) - asFloat(Member(MonsterSlot, shadowLen, uint32_t(n2 + self + 0x1e49c)))).bits;
                    MGDrawShadowFast(Member(MonsterModel, charas[0].partFrame, uint32_t(n5)), frame + 0x60, frame + 0x80);
                }
            }
            i++;
        }
    }

    // CMonstorUnit::SelectAttachi(): it calls rand, fptosi.
    DC_FUNCTION(0x1d9d60, "SelectAttachi__12CMonstorUnitFv", int, CMonstorUnit_SelectAttachi, (Pointer<CMonstorUnit> self))
    {
        if (fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f) >= 71)
            return -1;
        int fptosi2 = fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f);
        int n = 0;
        int n2 = 0;
        for (int i = 1; turn(i < 5); i++)
        {
            int currentUnit = self->currentUnit;
            int n3 = (currentUnit << 2) + currentUnit;
            Pointer<MonsterSlot> monsterSlot(((n3 + (n3 << 2)) << 4) + self.address + 0x1e3fa);
            if (int16_t(monsterSlot->halves02A[n2 - 21]) < int16_t(monsterSlot->halves02A[i - 21]))
            {
                n2 = i;
                n = 1;
            }
        }
        if (fptosi2 < 30 && n)
        {
            int n4 = n2 + 81;
            if (n4 >= 81 && n4 < 86)
                return n4;
            return -1;
        }
        int currentUnit2 = self->currentUnit;
        int n5 = (currentUnit2 << 2) + currentUnit2;
        int n6 = int16_t(Member(MonsterSlot, half028, uint32_t(((n5 + (n5 << 2)) << 4) + self.address + 0x1e3f8))) + 111;
        if (n6 >= 111 && n6 < 121)
            return n6;
        return -1;
    }

    // CMonstorUnit::MoveCheck2(): it calls sceVu0CopyVector, sceVu0Normalize, DistVector, sceVu0InnerProduct.
    DC_ROUTINE(0x1dcdd0, "MoveCheck2__12CMonstorUnitFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dcdfc: goto L1dcdfc;
        case 0x1dce2c: goto L1dce2c;
        case 0x1dcf38: goto L1dcf38;
        case 0x1dcf6c: goto L1dcf6c;
        case 0x1dcf7c: goto L1dcf7c;
        case 0x1dcf8c: goto L1dcf8c;
        case 0x1dcfa8: goto L1dcfa8;
        case 0x1dd050: goto L1dd050;
        case 0x1dd060: goto L1dd060;
        default: break;
        }
        call.open(0xc0, saves);
        r[18] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1dcdfc)) // sceVu0CopyVector
            return;
    L1dcdfc:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1dce2c))
            return;
    L1dce2c:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[18].uw[0]);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[1] = DC_MEMBER(MonsterSlot, dirX, call.ram, r[1].uw[0] - 0x1bd0);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[2] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50) = bozo::fadd(call.ctx, f[2], bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0)));
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[18].uw[0]);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[1] = DC_MEMBER(MonsterSlot, dirY, call.ram, r[1].uw[0] - 0x1bcc);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64), bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0)));
        r[16].ud[0] = sx(call.sp() + 0x54);
        DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = f[0];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[18].uw[0]);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[1] = DC_MEMBER(MonsterSlot, dirZ, call.ram, r[1].uw[0] - 0x1bc8);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0));
        r[17].ud[0] = sx(call.sp() + 0x68);
        f[1] = DC_MEMBER(FVector, z, call.ram, r[17].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0x58);
        DC_MEMBER(FVector, z, call.ram, r[2].uw[0]) = bozo::fadd(call.ctx, f[1], f[0]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50), f[2]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84) = 0;
        f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, r[2].uw[0]), f[1]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x88) = f[0];
        r[2].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x8c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dcf38)) // sceVu0Normalize
            return;
    L1dcf38:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
        r[2].ud[0] = sx(r[18].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 2)) << 4));
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe430;
        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        if (call.callGuest(8, 0x121648, 0x1dcf6c)) // sceVu0Normalize
            return;
    L1dcf6c:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x121830, 0x1dcf7c)) // sceVu0CopyVector
            return;
    L1dcf7c:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121830, 0x1dcf8c)) // sceVu0CopyVector
            return;
    L1dcf8c:
        r[2].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4) = r[2].uw[0];
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x123590, 0x1dcfa8)) // DistVector
            return;
    L1dcfa8:
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
        r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[18].uw[0]) + 0x20000u);
        f[2] = DC_MEMBER(MonsterSlot, radius, call.ram, r[1].uw[0] - 0x1bec);
        r[3].ud[0] = 0x40c00000;
        f[1] = bozo::fadd(call.ctx, r[3].uw[0], f[2]);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd120;
        }
        f[2] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
        r[3].ud[0] = 0x41900000;
        f[1] = r[3].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, y, call.ram, call.sp() + 0x44));
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd120;
        }
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40), DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60));
        f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x48);
        f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, r[17].uw[0]));
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98) = f[0];
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94) = 0;
        r[2].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dd050)) // sceVu0Normalize
            return;
    L1dd050:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x121620, 0x1dd060)) // sceVu0InnerProduct
            return;
    L1dd060:
        f[1] = 0;
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1dd120;
        }
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
        r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[18].uw[0]) + 0x20000u);
        DC_MEMBER(MonsterSlot, dirX, call.ram, r[1].uw[0] - 0x1bd0) = 0;
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
        r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[18].uw[0]) + 0x20000u);
        DC_MEMBER(MonsterSlot, dirY, call.ram, r[1].uw[0] - 0x1bcc) = 0;
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
        r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[18].uw[0]) + 0x20000u);
        DC_MEMBER(MonsterSlot, dirZ, call.ram, r[1].uw[0] - 0x1bc8) = 0;
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
        r[3].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[18].uw[0]);
        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
        DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0) = 0;
    L1dd120:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1dcdd0, 0x1dcdfc, 0x1dce2c, 0x1dcf38, 0x1dcf6c, 0x1dcf7c, 0x1dcf8c, 0x1dcfa8, 0x1dd050, 0x1dd060);

    // CMonstorUnit::MoveChecMonster(): it calls sceVu0Normalize, sceVu0CopyVector, DistVector, sceVu0InnerProduct.
    DC_ROUTINE(0x1dd140, "MoveChecMonster__12CMonstorUnitFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dd190: goto L1dd190;
        case 0x1dd29c: goto L1dd29c;
        case 0x1dd2d0: goto L1dd2d0;
        case 0x1dd2e0: goto L1dd2e0;
        case 0x1dd35c: goto L1dd35c;
        case 0x1dd36c: goto L1dd36c;
        case 0x1dd384: goto L1dd384;
        case 0x1dd438: goto L1dd438;
        case 0x1dd448: goto L1dd448;
        case 0x1dd2f4: goto L1dd2f4;
        default: break;
        }
        call.open(0xe0, saves);
        r[20] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1dd190))
            return;
    L1dd190:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[20].uw[0]);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[1] = DC_MEMBER(MonsterSlot, dirX, call.ram, r[1].uw[0] - 0x1bd0);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[2] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70) = bozo::fadd(call.ctx, f[2], bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0)));
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[20].uw[0]);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[1] = DC_MEMBER(MonsterSlot, dirY, call.ram, r[1].uw[0] - 0x1bcc);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84), bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0)));
        r[18].ud[0] = sx(call.sp() + 0x74);
        DC_MEMBER(FVector, y, call.ram, r[18].uw[0]) = f[0];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
        r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[20].uw[0]);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[1] = DC_MEMBER(MonsterSlot, dirZ, call.ram, r[1].uw[0] - 0x1bc8);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
        f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0));
        r[19].ud[0] = sx(call.sp() + 0x88);
        f[1] = DC_MEMBER(FVector, z, call.ram, r[19].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0x78);
        DC_MEMBER(FVector, z, call.ram, r[2].uw[0]) = bozo::fadd(call.ctx, f[1], f[0]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70), f[2]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4) = 0;
        f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, r[2].uw[0]), f[1]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0xa8) = f[0];
        r[2].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0xac) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dd29c)) // sceVu0Normalize
            return;
    L1dd29c:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
        r[2].ud[0] = sx(r[20].uw[0] + ((r[3].uw[0] + (r[3].uw[0] << 2)) << 4));
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe430;
        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        if (call.callGuest(8, 0x121648, 0x1dd2d0)) // sceVu0Normalize
            return;
    L1dd2d0:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121830, 0x1dd2e0)) // sceVu0CopyVector
            return;
    L1dd2e0:
        r[3].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4) = r[3].uw[0];
        r[16] = {};
        goto L1dd50c;
        for (;;)
        {
        L1dd2f4:
            r[4].ud[0] = sx((r[16].uw[0] << 2) + r[16].uw[0]);
            r[17].ud[0] = sx((r[4].uw[0] + (r[4].uw[0] << 2)) << 4);
            r[1].ud[0] = sx((r[17].uw[0] + r[20].uw[0]) + 0x20000u);
            r[4].ud[0] = sx(DC_MEMBER(MonsterSlot, state, call.ram, r[1].uw[0] - 0x1c30));
            r[3].ud[0] = 2;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
                if (r[16].ud[0] != r[3].ud[0])
                {
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1dd35c))
                        return;
                L1dd35c:
                    r[4].ud[0] = sx(call.sp() + 0xc0);
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x121830, 0x1dd36c)) // sceVu0CopyVector
                        return;
                L1dd36c:
                    r[2].ud[0] = 0x3f800000;
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0xc0);
                    r[5].ud[0] = sx(call.sp() + 0xd0);
                    if (call.callGuest(8, 0x123590, 0x1dd384)) // DistVector
                        return;
                L1dd384:
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
                    r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                    r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[20].uw[0]) + 0x20000u);
                    f[1] = DC_MEMBER(MonsterSlot, collisionWidth, call.ram, r[1].uw[0] - 0x1be8);
                    r[3].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
                    r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                    f[3] = DC_MEMBER(MonsterSlot, collisionWidth, call.ram, r[1].uw[0] - 0x1be8);
                    f[1] = bozo::fadd(call.ctx, f[3], f[1]);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dd508;
                    }
                    f[2] = DC_MEMBER(FVector, y, call.ram, r[18].uw[0]);
                    f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64);
                    r[3].ud[0] = 0x40000000;
                    f[0] = bozo::fadd(call.ctx, f[1], bozo::fmul(call.ctx, r[3].uw[0], f[3]));
                    {
                        const bool c = bozo::ps2f::lt(f[2], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dd508;
                    }
                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60), DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80));
                    f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68);
                    f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, r[19].uw[0]));
                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0xb8) = f[0];
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4) = 0;
                    r[2].ud[0] = 0x3f800000;
                    DC_MEMBER(FVector, w, call.ram, call.sp() + 0xbc) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0xb0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x1dd438)) // sceVu0Normalize
                        return;
                L1dd438:
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x121620, 0x1dd448)) // sceVu0InnerProduct
                        return;
                L1dd448:
                    f[1] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dd508;
                    }
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
                    r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                    r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[20].uw[0]) + 0x20000u);
                    DC_MEMBER(MonsterSlot, dirX, call.ram, r[1].uw[0] - 0x1bd0) = 0;
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
                    r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                    r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[20].uw[0]) + 0x20000u);
                    DC_MEMBER(MonsterSlot, dirY, call.ram, r[1].uw[0] - 0x1bcc) = 0;
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
                    r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                    r[1].ud[0] = sx((((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[20].uw[0]) + 0x20000u);
                    DC_MEMBER(MonsterSlot, dirZ, call.ram, r[1].uw[0] - 0x1bc8) = 0;
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
                    r[4].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                    r[3].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 4) + r[20].uw[0]);
                    r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                    DC_MEMBER(MonsterSlot, move, call.ram, r[1].uw[0] - 0x1bb0) = 0;
                    goto L1dd518;
                }
            }
        L1dd508:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dd50c:
            r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dd2f4))
                return;
        }
    L1dd518:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1dd140, 0x1dd190, 0x1dd29c, 0x1dd2d0, 0x1dd2e0, 0x1dd35c, 0x1dd36c, 0x1dd384, 0x1dd438, 0x1dd448,
               0x1dd2f4);

    // CMonstorUnit::CleanViewMonstor(int): a leaf (no calls).
    DC_FUNCTION(0x1df9f0, "CleanViewMonstor__12CMonstorUnitFi", void, CMonstorUnit_CleanViewMonstor, (Pointer<CMonstorUnit> self, int a1))
    {
        int i = 0;
        int n4;
        int n5;
        int n6;
        int n7;
        int n8;
        for (;;)
        {
            if (i >= 16)
            {
                self->uraDungeon = a1;
                self->liveCount = 0;
                return;
            }
            loopTurned();
            int n = i << 2;
            int n2 = n + i;
            int n3 = ((n2 + (n2 << 2)) << 4) + self.address;
            Pointer<MonsterSlot>(n3 + 0x1e3d0)->state = -1;
            Member(MonsterSlot, timer08, uint32_t(n3 + 0x1e3d8)) = 0;
            Member(MonsterSlot, timer0C, uint32_t(n3 + 0x1e3dc)) = 0;
            Member(MonsterSlot, bin2, uint32_t(n3 + 0x1e3e0)) = 0;
            Member(MonsterSlot, timer14, uint32_t(n3 + 0x1e3e4)) = 0;
            Member(MonsterSlot, polyCount, uint32_t(n3 + 0x1e420)) = 0;
            Member(MonsterSlot, dirZ, uint32_t(n3 + 0x1e438)) = 0;
            Member(MonsterSlot, dirY, uint32_t(n3 + 0x1e434)) = 0;
            Member(MonsterSlot, dirX, uint32_t(n3 + 0x1e430)) = 0;
            Member(MonsterSlot, lookAtZ, uint32_t(n3 + 0x1e448)) = 0;
            Member(MonsterSlot, lookAtY, uint32_t(n3 + 0x1e444)) = 0;
            Member(MonsterSlot, lookAtX, uint32_t(n3 + 0x1e440)) = 0;
            Member(MonsterSlot, move, uint32_t(n3 + 0x1e450)) = 0;
            Member(MonsterSlot, rotation, uint32_t(n3 + 0x1e454)) = 0;
            Member(MonsterSlot, fall, uint32_t(n3 + 0x1e458)) = 1;
            Member(MonsterSlot, radius, uint32_t(n3 + 0x1e414)) = Float(13.0f).bits;
            Member(MonsterSlot, collisionWidth, uint32_t(n3 + 0x1e418)) = Float(13.0f).bits;
            Member(MonsterSlot, half094, uint32_t(n3 + 0x1e464)) = 0;
            Member(MonsterSlot, muteki, uint32_t(n3 + 0x1e468)) = 0;
            Member(MonsterSlot, dropItem2, uint32_t(n3 + 0x1e470)) = 65535;
            Member(MonsterSlot, clipLevel, uint32_t(n3 + 0x1e474)) = Float(300.0f).bits;
            Member(MonsterSlot, colOff, uint32_t(n3 + 0x1e478)) = 0;
            Member(MonsterSlot, shot, uint32_t(n3 + 0x1e47c)) = 65535;
            Member(MonsterSlot, shot2, uint32_t(n3 + 0x1e47e)) = 65535;
            Member(MonsterSlot, hitDmgVol, uint32_t(n3 + 0x1e490)) = -1;
            Member(MonsterSlot, shadowLen, uint32_t(n3 + 0x1e49c)) = Float(1.0f).bits;
            Member(MonsterSlot, lockOnTrg, uint32_t(n3 + 0x1e4cc)) = 0;
            Member(MonsterSlot, lockOnWidth, uint32_t(n3 + 0x1e4e0)) = Float(1.0f).bits;
            Member(MonsterSlot, lockOnHeight, uint32_t(n3 + 0x1e4e4)) = Float(1.0f).bits;
            Member(MonsterSlot, lockOnDist, uint32_t(n3 + 0x1e4e8)) = Float(120.0f).bits;
            Member(MonsterSlot, lockOnSw, uint32_t(n3 + 0x1e4ec)) = 1;
            Member(MonsterSlot, mimicState, uint32_t(n3 + 0x1e4a4)) = 65535;
            Member(MonsterSlot, stealItem, uint32_t(n3 + 0x1e4a8)) = 65535;
            Member(MonsterSlot, dropItem, uint32_t(n3 + 0x1e40c)) = 0;
            Member(MonsterSlot, half0F6, uint32_t(n3 + 0x1e4c6)) = 65535;
            Member(MonsterSlot, half0F8, uint32_t(n3 + 0x1e4c8)) = 0;
            Member(MonsterSlot, alphaNow, uint32_t(n3 + 0x1e4f0)) = Float(128.0f).bits;
            Member(MonsterSlot, alpha, uint32_t(n3 + 0x1e4f4)) = 0;
            Member(MonsterSlot, alphaWait, uint32_t(n3 + 0x1e4f8)) = 0;
            Member(MonsterSlot, pallet, uint32_t(n3 + 0x1e534)) = 0;
            Member(MonsterSlot, gravity, uint32_t(n3 + 0x1e4a6)) = 0;
            Member(MonsterSlot, tintOn, uint32_t(n3 + 0x1e530)) = 0;
            Member(MonsterSlot, half0F4, uint32_t(n3 + 0x1e4c4)) = 0;
            Member(MonsterSlot, woken, uint32_t(n3 + 0x1e4b8)) = 0;
            Member(MonsterSlot, partCount, uint32_t(n3 + 0x1e484)) = 0;
            Member(MonsterSlot, shadowOn, uint32_t(n3 + 0x1e4a0)) = 1;
            Member(MonsterSlot, shadowFlag, uint32_t(n3 + 0x1e4a2)) = 1;
            Member(MonsterSlot, vec170.x, uint32_t(n3 + 0x1e540)) = 0;
            Member(MonsterSlot, vec170.y, uint32_t(n3 + 0x1e544)) = 0;
            Member(MonsterSlot, vec170.z, uint32_t(n3 + 0x1e548)) = 0;
            Member(MonsterSlot, vec170.w, uint32_t(n3 + 0x1e54c)) = Float(1.0f).bits;
            Member(MonsterSlot, push, uint32_t(n3 + 0x1e550)) = 0;
            Member(MonsterSlot, pushDecel, uint32_t(n3 + 0x1e554)) = 0;
            Member(MonsterSlot, pushScale, uint32_t(n3 + 0x1e558)) = Float(1.0f).bits;
            Pointer<CMonstorUnit> monstorUnit(n + self.address);
            monstorUnit->word50[0] = 0;
            Pointer<CDataAlloc2> allocs(monstorUnit->allocs[0]);
            if (allocs)
                allocs->used = 0;
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                n4 = (i << 3) + i;
                n5 = (i2 << 2) + (((n4 + (n4 << 3)) << 4) + self.address);
                Element(MonsterUnitWork, used, uint32_t(n5 + 0x55450)) = 0;
                Element(MonsterUnitWork, frameFrom, uint32_t(n5 + 0x553d0)) = 0;
            }
            for (int i3 = 0; turn(i3 < 16); i3++)
                Element(DamageCols, used, uint32_t((i3 << 2) + (i * 848 + self.address) + 0x5a650)) = 0;
            for (int i4 = 0; turn(i4 < 12); i4++)
            {
                n6 = (((((i << 2) + i) << 1) + i) << 5) + self.address;
                n7 = (i4 << 2) + n6;
                Element(MoveCols, frame, uint32_t(n7 + 0x5d910)) = 0;
                Element(MoveCols, used, uint32_t(n7 + 0x5d970)) = 0;
                Member(MoveCols, count, uint32_t(n6 + 0x5d9a0)) = 0;
            }
            for (int i5 = 0; turn(i5 < 16); i5++)
            {
                n8 = (i5 << 2) + ((((i << 4) + i) << 4) + self.address);
                Element(MonsterSounds, frameSe, uint32_t(n8 + 0x5eed0)) = -1;
                Element(MonsterSounds, frameWait, uint32_t(n8 + 0x5ef10)) = 0;
            }
            Member(MonsterSounds, loopSe, uint32_t((((i << 4) + i) << 4) + self.address + 0x5ef5c)) = -1;
            int n9 = (((i << 1) + i) << 4) + self.address;
            Member(MonsterShot, frame, uint32_t(n9 + 0x5ff70)) = 0;
            Member(MonsterShot, state, uint32_t(n9 + 0x5ff74)) = 0;
            Member(MonsterShot, frame, uint32_t(n9 + 0x60270)) = 0;
            Member(MonsterShot, state, uint32_t(n9 + 0x60274)) = 0;
            i++;
        }
    }
}
