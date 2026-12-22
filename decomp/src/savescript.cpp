// The town and event scripts' commands over the save data (CSaveData through its pointer, world.h: saveDataPtr): the
// time and the day, the game flags and int flags, the party, the visited maps and quest dungeons, the Atla parts and
// chips, the dungeon status, the equipped weapon, the NPCs' talk messages and request events, the skills, lost items.
// Each reads its arguments from the script's stack (GetStackInt, GetStackFloat) and returns 1.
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
            }

    // int _SGET_TIME(RS_STACKDATA *, int): the script command that pushes the play time (GetNowTime).
    DC_FUNCTION(0x195ad0, "_SGET_TIME__FP12RS_STACKDATAi", int, _SGET_TIME, (int a0, int a1))
    {
        SetStack2(a0, CSaveData_GetNowTime(world().saveDataPtr));
        return 1;
    }

    // int _SSET_TIME(RS_STACKDATA *, int): the script command that sets the play time (SetNowTime).
    DC_FUNCTION(0x195a90, "_SSET_TIME__FP12RS_STACKDATAi", int, _SSET_TIME, (int a0, int a1))
    {
        Float stackFloat = GetStackFloat(a0);
        CSaveData_SetNowTime(world().saveDataPtr, stackFloat);
        return 1;
    }

    // int _SADD_TIME(RS_STACKDATA *, int): the script command that adds to the play time (AddNowTime).
    DC_FUNCTION(0x195b20, "_SADD_TIME__FP12RS_STACKDATAi", int, _SADD_TIME, (int a0, int a1))
    {
        Float stackFloat = GetStackFloat(a0);
        CSaveData_AddNowTime(world().saveDataPtr, stackFloat);
        return 1;
    }

    // int _SGET_DAY(RS_STACKDATA *, int): the script command that pushes the day (GetDay).
    DC_FUNCTION(0x195a40, "_SGET_DAY__FP12RS_STACKDATAi", int, _SGET_DAY, (int a0, int a1))
    {
        SetStack(a0, CSaveData_GetDay(world().saveDataPtr));
        return 1;
    }

    // int _SGET_GAME_FLAG(RS_STACKDATA *, int): the script command that pushes a game flag (GetGameFlag).
    DC_FUNCTION(0x194f90, "_SGET_GAME_FLAG__FP12RS_STACKDATAi", int, _SGET_GAME_FLAG, (int a0, int a1))
    {
        if (a1 != 2)
            return 0;
        int stackInt = GetStackInt(a0);
        SetStack(a0 + 8, CSaveData_GetGameFlag(world().saveDataPtr, stackInt));
        return 1;
    }

    // int _SSET_GAME_FLAG(RS_STACKDATA *, int): the script command that sets a game flag (SetGameFlag).
    DC_FUNCTION(0x194f10, "_SSET_GAME_FLAG__FP12RS_STACKDATAi", int, _SSET_GAME_FLAG, (int a0, int a1))
    {
        if (a1 != 2)
            return 0;
        int stackInt = GetStackInt(a0);
        int stackInt2 = GetStackInt(a0 + 8);
        CSaveData_SetGameFlag(world().saveDataPtr, stackInt, stackInt2);
        return 1;
    }

    // int _SGET_GAME_INT_FLAG(RS_STACKDATA *, int): the script command that pushes an int flag (GetGameIntFlag).
    DC_FUNCTION(0x195080, "_SGET_GAME_INT_FLAG__FP12RS_STACKDATAi", int, _SGET_GAME_INT_FLAG, (int a0, int a1))
    {
        if (a1 != 2)
            return 0;
        int stackInt = GetStackInt(a0);
        SetStack(a0 + 8, CSaveData_GetGameIntFlag(world().saveDataPtr, stackInt));
        return 1;
    }

    // int _SSET_GAME_INT_FLAG(RS_STACKDATA *, int): the script command that sets an int flag (SetGameIntFlag).
    DC_FUNCTION(0x195000, "_SSET_GAME_INT_FLAG__FP12RS_STACKDATAi", int, _SSET_GAME_INT_FLAG, (int a0, int a1))
    {
        if (a1 != 2)
            return 0;
        int stackInt = GetStackInt(a0);
        int stackInt2 = GetStackInt(a0 + 8);
        CSaveData_SetGameIntFlag(world().saveDataPtr, stackInt, stackInt2);
        return 1;
    }

    // int _SGET_PARTY_NUM(RS_STACKDATA *, int): the script command that pushes the party's size (the dungeon status's).
    DC_FUNCTION(0x195430, "_SGET_PARTY_NUM__FP12RS_STACKDATAi", int, _SGET_PARTY_NUM, (int a0, int a1))
    {
        World &w = world();
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        SetStack(a0, int8_t(dngStatus->partySize));
        return 1;
    }

    // int _SSET_PARTY_NUM(RS_STACKDATA *, int): the script command that sets the party's size in the dungeon status.
    DC_FUNCTION(0x195480, "_SSET_PARTY_NUM__FP12RS_STACKDATAi", int, _SSET_PARTY_NUM, (int a0, int a1))
    {
        World &w = world();
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        dngStatus->partySize = GetStackInt(a0);
        return 1;
    }

    // int _SADD_VISIT_MAP(RS_STACKDATA *, int): the script command that marks a map visited (VisitMap) and pushes its
    // quest dungeon (QuestDungeon).
    DC_FUNCTION(0x195540, "_SADD_VISIT_MAP__FP12RS_STACKDATAi", int, _SADD_VISIT_MAP, (int a0, int a1))
    {
        World &w = world();
        int n = a0 + 8;
        int n2 = GetStackInt(a0) - 1;
        int stackInt = 1;
        if (a1 >= 2)
        {
            int n3 = n;
            n = n3 + 8;
            stackInt = GetStackInt(n3);
        }
        int visitMap;
        if (n2 < 200)
            visitMap = CSaveData_VisitMap(w.saveDataPtr, n2, stackInt);
        else
            visitMap = CSaveData_QuestDungeon(w.saveDataPtr, n2, stackInt);
        if (a1 < 3)
            return 1;
        SetStack(n, visitMap);
        return 1;
    }

    // int _SET_QUEST_DUNGEON(RS_STACKDATA *, int): the script command that sets a quest dungeon (QuestDungeon).
    DC_FUNCTION(0x1bd540, "_SET_QUEST_DUNGEON__FP12RS_STACKDATAi", int, _SET_QUEST_DUNGEON, (int a0, int a1))
    {
        int stackInt2 = GetStackInt2(a0);
        int stackInt22 = GetStackInt2(a0 + 8);
        CSaveData_QuestDungeon(world().saveDataPtr, stackInt2, stackInt22);
        return 1;
    }

    // int _SGET_DUNGEON_STATUS(RS_STACKDATA *, int): the script command that pushes a dungeon's status (QuestDungeon)
    // and the dungeon status's.
    DC_FUNCTION(0x195370, "_SGET_DUNGEON_STATUS__FP12RS_STACKDATAi", int, _SGET_DUNGEON_STATUS, (int a0, int a1))
    {
        World &w = world();
        int dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 6)
            return 0;
        SetStack(n, CSaveData_QuestDungeon(w.saveDataPtr, stackInt, 0));
        SetStack(n + 8, int8_t(Pointer<CDngStatusData>(stackInt + dngStatus)->deepestFloors[0]));
        return 1;
    }

    // int _SATRA_PARTS_GET(RS_STACKDATA *, int): the script command that gives an Atla part (AtraPartsGet).
    DC_FUNCTION(0x1957d0, "_SATRA_PARTS_GET__FP12RS_STACKDATAi", int, _SATRA_PARTS_GET, (int a0, int a1))
    {
        int n = GetStackInt(a0) - 1;
        int stackInt = GetStackInt(a0 + 8);
        return CSaveData_AtraPartsGet(world().saveDataPtr, n, stackInt);
    }

    // int _SATRA_CHIP_GET(RS_STACKDATA *, int): the script command that gives an Atla chip (AtraChipGet).
    DC_FUNCTION(0x195830, "_SATRA_CHIP_GET__FP12RS_STACKDATAi", int, _SATRA_CHIP_GET, (int a0, int a1))
    {
        int n = GetStackInt(a0) - 1;
        int stackInt = GetStackInt(a0 + 8);
        return CSaveData_AtraChipGet(world().saveDataPtr, n, stackInt);
    }

    // int _SGET_ATRA_PARTS_NUM(RS_STACKDATA *, int): the script command that pushes a village's Atla parts count (the
    // edit parts info's).
    DC_FUNCTION(0x195990, "_SGET_ATRA_PARTS_NUM__FP12RS_STACKDATAi", int, _SGET_ATRA_PARTS_NUM, (int a0, int a1))
    {
        World &w = world();
        int i = 0;
        int n = a0 + 8;
        int n2 = GetStackInt(a0) - 1;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 24)
            {
                SetStack(n, i);
                return 1;
            }
            loopTurned();
            Pointer<SavePartInfo> editPartsInfo2(CSaveData_GetEditPartsInfo(w.saveDataPtr, n2, i2));
            if (editPartsInfo2 && editPartsInfo2->inUse)
                i++;
            i2++;
        }
    }

    // int _SGET_EQUIP_WEAPON(RS_STACKDATA *, int): the script command that pushes a character's equipped weapon (in the
    // old numbering: TransWepNoNewToOld).
    DC_FUNCTION(0x195690, "_SGET_EQUIP_WEAPON__FP12RS_STACKDATAi", int, _SGET_EQUIP_WEAPON, (int a0, int a1))
    {
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 6)
            return 0;
        int weaponSlots = int8_t(Pointer<CDngStatusData>(stackInt + dngStatus)->weaponSlots[0]);
        SetStack(n, TransWepNoNewToOld(int16_t(Pointer<WeaponHave>((((weaponSlots << 5) - weaponSlots) << 3) + (stackInt * 2728 + dngStatus) + 17676)->weaponId)));
        return 1;
    }

    // int _SGET_NPC_TALK_MES(RS_STACKDATA *, int): the script command that pushes an NPC's talk message
    // (GetGrdNPCData).
    DC_FUNCTION(0x18f890, "_SGET_NPC_TALK_MES__FP12RS_STACKDATAi", int, _SGET_NPC_TALK_MES, (int a0, int a1))
    {
        World &w = world();
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        Pointer<SaveGrdNpc> grdNPCData(CSaveData_GetGrdNPCData(w.saveDataPtr, w.edNowMap, stackInt));
        if (!grdNPCData)
            return 0;
        SetStack(n, grdNPCData->talkMes);
        return 1;
    }

    // int _SSET_NPC_TALK_MES(RS_STACKDATA *, int): the script command that sets an NPC's talk message (GetGrdNPCData).
    DC_FUNCTION(0x18f910, "_SSET_NPC_TALK_MES__FP12RS_STACKDATAi", int, _SSET_NPC_TALK_MES, (int a0, int a1))
    {
        World &w = world();
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        Pointer<SaveGrdNpc> grdNPCData(CSaveData_GetGrdNPCData(w.saveDataPtr, w.edNowMap, stackInt));
        if (!grdNPCData)
            return 0;
        grdNPCData->talkMes = GetStackInt(n);
        return 1;
    }

    // int _SSET_REQUEST_EVENT_FLAG(RS_STACKDATA *, int): the script command that sets a request event flag
    // (GetGrdData).
    DC_FUNCTION(0x1954d0, "_SSET_REQUEST_EVENT_FLAG__FP12RS_STACKDATAi", int, _SSET_REQUEST_EVENT_FLAG, (int a0, int a1))
    {
        World &w = world();
        int n = a0 + 8;
        int n2 = GetStackInt(a0) - 1;
        Pointer<SaveGround> grdData(CSaveData_GetGrdData(w.saveDataPtr, n2));
        if (!grdData)
            return 0;
        grdData->requestEvent = GetStackInt(n);
        return 1;
    }

    // int _SSKILL_GET(RS_STACKDATA *, int): the script command that gives a character a skill (the dungeon status's).
    DC_FUNCTION(0x195610, "_SSKILL_GET__FP12RS_STACKDATAi", int, _SSKILL_GET, (int a0, int a1))
    {
        World &w = world();
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 6)
            return 0;
        dngStatus->specialSkills[stackInt] = 1;
        return 1;
    }

    // int _SITEM_LOST(RS_STACKDATA *, int): the script command that takes an item away (CDngStatusData::LostItem).
    DC_FUNCTION(0x195770, "_SITEM_LOST__FP12RS_STACKDATAi", int, _SITEM_LOST, (int a0, int a1))
    {
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        CDngStatusData_LostItem(dngStatus, GetStackInt(a0));
        return 1;
    }

    // int _CHECK_MARDAN(RS_STACKDATA *, int): the script command that pushes whether the Mardan sword was given (the
    // save data's flag).
    DC_FUNCTION(0x1bd400, "_CHECK_MARDAN__FP12RS_STACKDATAi", int, _CHECK_MARDAN, (int a0, int a1))
    {
        SetStack3(a0, Pointer<CSaveData>(world().saveDataPtr)->mardanCatches);
        return 1;
    }

    // int _SGET_REQUEST(RS_STACKDATA *, int): the script command that pushes a request's state (GetGrdData).
    DC_ROUTINE(0x195890, "_SGET_REQUEST__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1958a8: goto L1958a8;
        case 0x1958b8: goto L1958b8;
        case 0x1958d0: goto L1958d0;
        case 0x1958ec: goto L1958ec;
        case 0x195930: goto L195930;
        case 0x19596c: goto L19596c;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1958a8)) // GetStackInt
            return;
    L1958a8:
        r[5].ud[0] = sx(r[2].uw[0] - 0x1);
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157fb0, 0x1958b8)) // CSaveData::GetGrdData
            return;
    L1958b8:
        if (r[2].ud[0] == 0)
        {
            r[4] = r[16];
            r[5] = {};
            if (call.callGuest(8, 0x18a3e0, 0x1958d0)) // SetStack
                return;
        L1958d0:
            r[2] = {};
        }
        else
        {
            r[5] = {};
            r[4] = {};
            goto L195908;
            for (;;)
            {
            L1958ec:
                r[3].ud[0] = sx(DC_ELEMENT(SaveGround, requests, call.ram, ((r[4].uw[0] << 2) + r[2].uw[0]) + 0x4));
                if (r[3].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L195908:
                r[3].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1958ec))
                    return;
            }
            r[6].ud[0] = sx(DC_FIELD(SaveGround, goalCount, call.ram, r[2].uw[0]));
            if (r[5].ud[0] == r[6].ud[0])
            {
                r[4] = r[16];
                r[5].ud[0] = 0x64;
                if (call.callGuest(8, 0x18a3e0, 0x195930)) // SetStack
                    return;
            L195930:
            }
            else
            {
                r[4] = r[16];
                r[3].ud[0] = sx((r[5].uw[0] << 2) + r[5].uw[0]);
                r[2].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[6].uw[0]);
                if (r[6].ud[0] == 0)
                {
                    call.ctx->pc = 0x19595c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[5].ud[0] = call.ctx->lo;
                if (call.callGuest(8, 0x18a3e0, 0x19596c)) // SetStack
                    return;
            }
        L19596c:
            r[2].ud[0] = 1;
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195890, 0x1958a8, 0x1958b8, 0x1958d0, 0x1958ec, 0x195930, 0x19596c);

    // _GET_NPC_PARTS_NO(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x18e9f0, "_GET_NPC_PARTS_NO__FP12RS_STACKDATAi", int, _GET_NPC_PARTS_NO, (int a0, int a1))
    {
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 16)
            return 0;
        SetStack(n, *Pointer<uint32_t>((((stackInt << 3) + stackInt) << 4) + edEventInfo().villagerInfo + 72));
        return 1;
    }

    // _SET_NPC_MOTION(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetStackFloat.
    DC_FUNCTION(0x18ea80, "_SET_NPC_MOTION__FP12RS_STACKDATAi", int, _SET_NPC_MOTION, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        Pointer<CCharacter> player;
        if (stackInt == -1)
            player = Pointer<CCharacter>(edEventInfo().player);
        else
            player = Pointer<CCharacter>(GetNPC(stackInt));
        if (!player)
            return 0;
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        Float stackFloat = -1.0f;
        if (a1 >= 3)
        {
            int n3 = n2;
            n2 = n3 + 8;
            stackFloat = GetStackFloat(n3);
        }
        if (a1 == 4)
        {
            int stackInt3 = GetStackInt(n2);
            player->motionNo = stackInt2;
            player->motionFlags = stackInt3;
            player->motionOverride = Float(-1.0f).bits;
        }
        else
        {
            player->motionNo = stackInt2;
            player->motionFlags = 0;
            player->motionOverride = Float(-1.0f).bits;
        }
        if (stackFloat > 0.0f)
            player->motionOverride = stackFloat.bits;
        return 1;
    }

    // _SET_NPC_ANIME(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, CCharacter::ClearTexAnime,
    // CCharacter::TexAnimeOn, CCharacter::TexAnimeOff.
    DC_FUNCTION(0x18ebb0, "_SET_NPC_ANIME__FP12RS_STACKDATAi", int, _SET_NPC_ANIME, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int player;
        if (stackInt == -1)
            player = edEventInfo().player;
        else
            player = GetNPC(stackInt);
        int n2 = player;
        if (!n2)
            return 0;
        int n3 = n + 8;
        int stackInt2 = GetStackInt(n);
        int stackInt3 = 1;
        if (a1 == 3)
            stackInt3 = GetStackInt(n3);
        if (stackInt2 == -1 && !stackInt3)
            CCharacter_ClearTexAnime(n2);
        if (stackInt3)
            CCharacter_TexAnimeOn(n2, stackInt2);
        else
            CCharacter_TexAnimeOff(n2, stackInt2);
        return 1;
    }

    // _TURN_NPC(RS_STACKDATA *, int): it calls GetStackInt, _TURN_CHARA, GetNPC, GetPosition, GetStackFloat,
    // turn_chara.
    DC_FUNCTION(0x18ecd0, "_TURN_NPC__FP12RS_STACKDATAi", int, _TURN_NPC, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt == -1)
            return _TURN_CHARA(n, a1 - 1);
        int nPC = GetNPC(stackInt);
        if (!nPC)
            return 0;
        GetPosition(n, frame + 0x30);
        turn_chara(nPC, frame + 0x30, GetStackFloat(n + 24));
        return 1;
    }

    // _NPC_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18ed90, "_NPC_DRAW__FP12RS_STACKDATAi", int, _NPC_DRAW, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            if (GetChara(stackInt2))
            {
                if (stackInt2 < 0)
                    edEventInfo().npcDraw = stackInt;
                if (stackInt2 >= 0 && stackInt2 < 16)
                    Element(EdEventInfo, npcDrawOf, uint32_t((stackInt2 << 2) + 0x1d3d284)) = stackInt;
            }
            i++;
        }
    }

    // _NPC_DRAW_SHADOW(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18ee60, "_NPC_DRAW_SHADOW__FP12RS_STACKDATAi", int, _NPC_DRAW_SHADOW, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            if (GetChara(stackInt2))
            {
                if (stackInt2 < 0)
                    edEventInfo().npcDrawShadow = stackInt;
                if (stackInt2 >= 0 && stackInt2 < 16)
                    Element(EdEventInfo, npcDrawShadowOf, uint32_t((stackInt2 << 2) + 0x1d3d2c4)) = stackInt;
            }
            i++;
        }
    }

    // _SET_NPC_FOOT_SOUND(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::FootSoundEnable.
    DC_FUNCTION(0x18ef30, "_SET_NPC_FOOT_SOUND__FP12RS_STACKDATAi", int, _SET_NPC_FOOT_SOUND, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            int chara = GetChara(stackInt2);
            if (chara)
            {
                if (stackInt2 < 0)
                    edEventInfo().npcFootSound = stackInt;
                if (stackInt2 >= 0 && stackInt2 < 16)
                    Element(EdEventInfo, npcFootSoundOf, uint32_t((stackInt2 << 2) + 0x1d3d304)) = stackInt;
                if (stackInt == 2)
                    CCharacter_FootSoundEnable(chara, 1);
            }
            i++;
        }
    }

    // _SET_NPC_FLOOR_ID(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::SetFootSoundID.
    DC_FUNCTION(0x18f020, "_SET_NPC_FLOOR_ID__FP12RS_STACKDATAi", int, _SET_NPC_FLOOR_ID, (int a0, int a1))
    {
        int n = a0 + 8;
        int chara = GetChara(GetStackInt(a0));
        if (!chara)
            return 0;
        CCharacter_SetFootSoundID(chara, GetStackInt(n));
        return 1;
    }

    // _NPC_STEP(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18f0a0, "_NPC_STEP__FP12RS_STACKDATAi", int, _NPC_STEP, (int a0, int a1))
    {
        return 1;
    }

    // _NPC_COL(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18f0b0, "_NPC_COL__FP12RS_STACKDATAi", int, _NPC_COL, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            if (stackInt2 >= 0)
                Element(EdEventInfo, npcCollisionOf, uint32_t((stackInt2 << 2) + 0x1d3d244)) = stackInt;
            if (stackInt2 == -1)
                edEventInfo().npcCollision = stackInt;
            i++;
        }
    }

    // _NPC_STOP(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18f160, "_NPC_STOP__FP12RS_STACKDATAi", int, _NPC_STOP, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            if (stackInt2 >= 0)
                Element(EdEventInfo, npcStopOf, uint32_t((stackInt2 << 2) + 0x1d3d344)) = stackInt;
            if (stackInt2 == -1)
                edEventInfo().npcStop = stackInt;
            i++;
        }
    }

    // _NPC_DRAW_BEFORE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18f210, "_NPC_DRAW_BEFORE__FP12RS_STACKDATAi", int, _NPC_DRAW_BEFORE, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            if (stackInt2 >= 0)
                Element(EdEventInfo, npcDrawBefore, uint32_t((stackInt2 << 2) + 0x1d3d384)) = stackInt;
            i++;
        }
    }

    // _INIT_NPC_CLOTH(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_FUNCTION(0x18f2b0, "_INIT_NPC_CLOTH__FP12RS_STACKDATAi", int, _INIT_NPC_CLOTH, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        Pointer<CNPCharacter> player;
        if (stackInt == -1)
            player = Pointer<CNPCharacter>(edEventInfo().player);
        else
            player = Pointer<CNPCharacter>(GetNPC(stackInt));
        if (!player)
            return 0;
        callAt<void>(Pointer<CCharacterVtbl>(player->vtable)->clothStep, int(player.address), int(-1));
        return 1;
    }

    // _NPC_CLOTH_FLOOR(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18f330, "_NPC_CLOTH_FLOOR__FP12RS_STACKDATAi", int, _NPC_CLOTH_FLOOR, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        int stackInt = GetStackInt(n);
        callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->clothFloor, int(chara.address), stackInt);
        return 1;
    }

    // _NPC_CLOTH_STEP(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18f3b0, "_NPC_CLOTH_STEP__FP12RS_STACKDATAi", int, _NPC_CLOTH_STEP, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        int stackInt = 1;
        if (a1 >= 2)
            stackInt = GetStackInt(n);
        int i = 0;
        for (;;)
        {
            if (i >= stackInt)
                return 1;
            loopTurned();
            callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->clothStep, int(chara.address), 0);
            i++;
        }
    }

    // _SET_NPC_AMBIENT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, sceVu0CopyVector.
    DC_FUNCTION(0x18f480, "_SET_NPC_AMBIENT__FP12RS_STACKDATAi", int, _SET_NPC_AMBIENT, (int a0, int a1))
    {
        Frame<0x50> frame;
        int n = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        int n2 = frame + 0x40;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x269bb0);
        if (a1 == 1)
        {
            sceVu0CopyVector(chara.address + 3296, n2);
            return 1;
        }
        if (uint32_t(a1 - 2) < 2)
        {
            int n3 = n;
            n = n3 + 8;
            Float f = Float(GetStackInt(n3));
            chara->ambientAddR = f.bits;
            chara->ambientAddG = f.bits;
            chara->ambientAddB = f.bits;
        }
        if (a1 >= 4)
        {
            int n4 = n;
            int n5 = n4 + 8;
            chara->ambientAddR = Float(GetStackInt(n4)).bits;
            int n6 = n5 + 8;
            chara->ambientAddG = Float(GetStackInt(n5)).bits;
            n = n6 + 8;
            chara->ambientAddB = Float(GetStackInt(n6)).bits;
        }
        if (a1 >= 5)
            chara->ambientAlpha = Float(GetStackInt(n)).bits;
        return 1;
    }

    // _SET_NPC_BODY_SIZE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat.
    DC_FUNCTION(0x18f5f0, "_SET_NPC_BODY_SIZE__FP12RS_STACKDATAi", int, _SET_NPC_BODY_SIZE, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        if (a1 >= 2)
        {
            int n2 = n;
            n = n2 + 8;
            chara->bodyRadius = GetStackFloat(n2).bits;
        }
        if (a1 >= 3)
        {
            int n3 = n;
            n = n3 + 8;
            chara->shopTalkScale = GetStackFloat(n3).bits;
        }
        if (a1 >= 4)
            chara->bodySizeC = GetStackFloat(n).bits;
        return 1;
    }

    // _GET_NPC_BODY_SIZE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack.
    DC_FUNCTION(0x18f6b0, "_GET_NPC_BODY_SIZE__FP12RS_STACKDATAi", int, _GET_NPC_BODY_SIZE, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        if (a1 >= 2)
        {
            int n2 = n;
            n = n2 + 8;
            SetStack2(n2, asFloat(chara->bodyRadius));
        }
        if (a1 >= 3)
        {
            int n3 = n;
            n = n3 + 8;
            SetStack2(n3, asFloat(*Pointer<uint32_t>(chara.address + 180)));
        }
        if (a1 >= 4)
            SetStack2(n, asFloat(*Pointer<uint32_t>(chara.address + 184)));
        return 1;
    }

    // _NPC_PLIGHT_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::ClearPointLight.
    DC_FUNCTION(0x18f770, "_NPC_PLIGHT_INIT__FP12RS_STACKDATAi", int, _NPC_PLIGHT_INIT, (int a0, int a1))
    {
        int chara = GetChara(GetStackInt(a0));
        if (!chara)
            return 0;
        CCharacter_ClearPointLight(chara);
        return 1;
    }

    // _SET_NPC_PLIGHT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetPosition, GetStackFloat,
    // CCharacter::SetPointLight.
    DC_FUNCTION(0x18f7c0, "_SET_NPC_PLIGHT__FP12RS_STACKDATAi", int, _SET_NPC_PLIGHT, (int a0, int a1))
    {
        Frame<0x60> frame;
        int n = a0 + 8;
        int chara = GetChara(GetStackInt(a0));
        if (!chara)
            return 0;
        GetPosition(n, frame + 0x30);
        int n2 = n + 24;
        int i = 0;
        for (;;)
        {
            if (i >= 5)
                return CCharacter_SetPointLight(chara, frame + 0x30, asFloat(Member(SetNpcPlightFrame, args[0], frame + 0x40)), asFloat(Member(SetNpcPlightFrame, args[1], frame + 0x44)), asFloat(Member(SetNpcPlightFrame, args[2], frame + 0x48)), asFloat(Member(SetNpcPlightFrame, args[3], frame + 0x4c)), asFloat(Member(SetNpcPlightFrame, args[4], frame + 0x50)), 128.0f);
            loopTurned();
            int n3 = n2;
            n2 = n3 + 8;
            Pointer<SetNpcPlightFrame>(frame + 0)->args[i] = GetStackFloat(n3).bits;
            i++;
        }
    }

    // GetMes(int): a leaf (no calls).
    DC_FUNCTION(0x18f990, "GetMes__Fi", int, GetMes, (int a0))
    {
        if (a0 >= 0 && a0 < 8)
            return Element(EdEventInfo, mesWin, uint32_t((a0 << 2) + 0x1d3d3d0));
        return 0;
    }

    // _MES_MAKE(RS_STACKDATA *, int): it calls GetStackInt, GetMes, CCamera::GetCameraMatrix, CCamera::GetPos,
    // MGSetViewMatrix, printf, ClsMes::MakeMesWin.
    DC_FUNCTION(0x18f9d0, "_MES_MAKE__FP12RS_STACKDATAi", int, _MES_MAKE, (int a0, int a1))
    {
        Frame<0xb0> frame;
        int n = a0 + 8;
        Pointer<ClsMes> mes(GetMes(GetStackInt(a0)));
        if (!mes)
            return 0;
        int camera = edEventInfo().camera;
        if (camera)
        {
            CCamera_GetCameraMatrix(camera, frame + 0x60);
            CCamera_GetPos(edEventInfo().camera, frame + 0xa0);
            MGSetViewMatrix2(frame + 0x60, frame + 0xa0);
        }
        int n2 = n + 8;
        int stackInt = GetStackInt(n);
        if (a1 >= 3)
        {
            int n3 = n2;
            n2 = n3 + 8;
            mes->number = GetStackInt(n3);
        }
        if (a1 >= 4)
        {
            for (int i = 0; turn(i < 4); i++)
                mes->textVars[i] = -1;
            for (int i2 = 4; turn(a1 >= i2); i2++)
            {
                int n4 = n2;
                n2 = n4 + 8;
                *Pointer<uint32_t>((i2 << 2) + mes.address + 5840) = GetStackInt(n4);
                at_104698(0x29b0f8);
            }
        }
        ClsMes_MakeMesWin(mes, stackInt);
        return 1;
    }

    // _MES_CLOSE(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x18fb60, "_MES_CLOSE__FP12RS_STACKDATAi", int, _MES_CLOSE, (int a0, int a1))
    {
        Pointer<ClsMes> mes(GetMes(GetStackInt(a0)));
        if (!mes)
            return 0;
        mes->textSpeed = mes->textSpeedNormal;
        mes->mesId = -1;
        mes->fadeIn = 0;
        return 1;
    }

    // _MES_NEXTPAGE(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::GoNextPage.
    DC_FUNCTION(0x18fbc0, "_MES_NEXTPAGE__FP12RS_STACKDATAi", int, _MES_NEXTPAGE, (int a0, int a1))
    {
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        ClsMes_GoNextPage(mes);
        return 1;
    }

    // _SET_MES_AUTOSET(RS_STACKDATA *, int): it calls GetStackInt, GetMes, CCamera::GetCameraMatrix, CCamera::GetPos,
    // MGSetViewMatrix, ClsMes::AutoSet, GetNPC, ClsMes::AutoSetSub.
    DC_FUNCTION(0x18fc10, "_SET_MES_AUTOSET__FP12RS_STACKDATAi", int, _SET_MES_AUTOSET, (int a0, int a1))
    {
        Frame<0xb0> frame;
        int n = a0 + 8;
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        int camera = edEventInfo().camera;
        if (camera)
        {
            CCamera_GetCameraMatrix(camera, frame + 0x40);
            CCamera_GetPos(edEventInfo().camera, frame + 0x80);
            MGSetViewMatrix2(frame + 0x40, frame + 0x80);
        }
        if (a1 == 5)
        {
            int i = 0;
            for (;;)
            {
                if (i >= 4)
                {
                    ClsMes_AutoSet(mes, frame + 0x90);
                    return 1;
                }
                loopTurned();
                int n2 = n;
                n = n2 + 8;
                *Pointer<uint32_t>((i << 2) + (frame + 0) + 144) = GetStackInt(n2);
                i++;
            }
        }
        if (a1 != 3)
            return 0;
        int n3 = n;
        int stackInt = GetStackInt(n3);
        int stackInt2 = GetStackInt(n3 + 8);
        int player;
        if (stackInt == -1)
            player = edEventInfo().player;
        else
            player = GetNPC(stackInt);
        int player2;
        if (stackInt2 == -1)
            player2 = edEventInfo().player;
        else
            player2 = GetNPC(stackInt2);
        ClsMes_AutoSetSub(mes, player, player2, frame + 0xa0);
        ClsMes_AutoSet(mes, frame + 0xa0);
        return 1;
    }

    // _SET_MES_SHIPPO(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x18fdd0, "_SET_MES_SHIPPO__FP12RS_STACKDATAi", int, _SET_MES_SHIPPO, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<ClsMes> mes(GetMes(GetStackInt(a0)));
        if (!mes)
            return 0;
        int n2 = n + 8;
        mes->tailOn = GetStackInt(n);
        if (a1 >= 3)
        {
            int n3 = n2;
            n2 = n3 + 8;
            mes->tailLength = GetStackInt(n3);
        }
        if (a1 >= 4)
            mes->tailHalfWidth = GetStackInt(n2);
        return 1;
    }

    // _SET_MES_POS(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x18fe90, "_SET_MES_POS__FP12RS_STACKDATAi", int, _SET_MES_POS, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<ClsMes> mes(GetMes(GetStackInt(a0)));
        if (!mes)
            return 0;
        mes->anchorMode = GetStackInt(n);
        return 1;
    }

    // _SET_MES_DRAWSPEED(RS_STACKDATA *, int): it calls GetStackInt, GetMes, GetStackFloat.
    DC_FUNCTION(0x18ff00, "_SET_MES_DRAWSPEED__FP12RS_STACKDATAi", int, _SET_MES_DRAWSPEED, (int a0, int a1))
    {
        int n = a0 + 8;
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        *Pointer<uint32_t>(mes + 164) = GetStackFloat(n).bits;
        return 1;
    }

    // _SET_MES_CURSOR(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x18ff70, "_SET_MES_CURSOR__FP12RS_STACKDATAi", int, _SET_MES_CURSOR, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<ClsMes> mes(GetMes(GetStackInt(a0)));
        if (!mes)
            return 0;
        mes->cursorLine = GetStackInt(n);
        return 1;
    }

    // _SET_MES_OKURI(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x18ffe0, "_SET_MES_OKURI__FP12RS_STACKDATAi", int, _SET_MES_OKURI, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<ClsMes> mes(GetMes(GetStackInt(a0)));
        if (!mes)
            return 0;
        mes->endCursor = GetStackInt(n);
        return 1;
    }

    // _SET_MES_WIN_FLAG(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x190050, "_SET_MES_WIN_FLAG__FP12RS_STACKDATAi", int, _SET_MES_WIN_FLAG, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<ClsMes> mes(GetMes(GetStackInt(a0)));
        if (!mes)
            return 0;
        mes->fitToText = GetStackInt(n);
        return 1;
    }

    // _ASQ_MOVE(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, CActionSeq::MoveSeq.
    DC_FUNCTION(0x194250, "_ASQ_MOVE__FP12RS_STACKDATAi", int, _ASQ_MOVE, (int a0, int a1))
    {
        Frame<0x50> frame;
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        if (a1 == 5)
        {
            GetPosition(n, frame + 0x40);
            int n2 = n + 24;
            n = n2 + 8;
            CActionSeq_MoveSeq2(actSeq, frame + 0x40, GetStackInt(n2));
        }
        if (a1 == 2)
            CActionSeq_MoveSeq(actSeq, GetStackInt(n));
        return 1;
    }

    // _ASQ_MOVE_STEP(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, GetStackFloat,
    // CActionSeq::MoveSeq.
    DC_FUNCTION(0x194330, "_ASQ_MOVE_STEP__FP12RS_STACKDATAi", int, _ASQ_MOVE_STEP, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        GetPosition(n, frame + 0x30);
        CActionSeq_MoveSeq3(actSeq, frame + 0x30, GetStackFloat(n + 24));
        return 1;
    }

    // _ASQ_ROT_REF(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, GetStackFloat,
    // CActionSeq::RotRefSeq.
    DC_FUNCTION(0x1943c0, "_ASQ_ROT_REF__FP12RS_STACKDATAi", int, _ASQ_ROT_REF, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        GetPosition(n, frame + 0x30);
        CActionSeq_RotRefSeq(actSeq, frame + 0x30, GetStackFloat(n + 24));
        return 1;
    }

    // _ASQ_ROT_ANGLE(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetStackFloat, GetWorldRot,
    // CActionSeq::RotAngleSeq.
    DC_FUNCTION(0x194450, "_ASQ_ROT_ANGLE__FP12RS_STACKDATAi", int, _ASQ_ROT_ANGLE, (int a0, int a1))
    {
        Frame<0x50> frame;
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        Member(FVector, w, frame + 0x4c) = 0;
        Member(FVector, z, frame + 0x48) = 0;
        Pointer<FVector>(frame + 0x40)->x = 0;
        Float stackFloat = GetStackFloat(n);
        int n2 = frame + 0x44;
        Member(FVector, y, uint32_t(n2)) = stackFloat.bits;
        int n3 = frame + 0x40;
        GetWorldRot(n3, n3);
        Float stackFloat2 = GetStackFloat(n + 8);
        CActionSeq_RotAngleSeq(actSeq, asFloat(Member(FVector, y, uint32_t(n2))), stackFloat2);
        return 1;
    }

    // _ASQ_CLEAR_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::ClearRotSeq.
    DC_FUNCTION(0x194510, "_ASQ_CLEAR_ROT__FP12RS_STACKDATAi", int, _ASQ_CLEAR_ROT, (int a0, int a1))
    {
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        CActionSeq_ClearRotSeq(actSeq);
        return 1;
    }

    // _ASQ_WAIT_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::WaitRotSeq.
    DC_FUNCTION(0x194560, "_ASQ_WAIT_ROT__FP12RS_STACKDATAi", int, _ASQ_WAIT_ROT, (int a0, int a1))
    {
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        CActionSeq_WaitRotSeq(actSeq);
        return 1;
    }

    // _ASQ_ROT_MOVE(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetStackFloat, CActionSeq::RotMoveSeq.
    DC_FUNCTION(0x1945b0, "_ASQ_ROT_MOVE__FP12RS_STACKDATAi", int, _ASQ_ROT_MOVE, (int a0, int a1))
    {
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        CActionSeq_RotMoveSeq(actSeq, GetStackFloat(n));
        return 1;
    }

    // _ASQ_SET_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetRotation, GetStackFloat, GetWorldRot,
    // CActionSeq::SetRot.
    DC_FUNCTION(0x194620, "_ASQ_SET_ROT__FP12RS_STACKDATAi", int, _ASQ_SET_ROT, (int a0, int a1))
    {
        Frame<0x50> frame;
        int i = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        if (a1 == 4)
        {
            GetRotation(i, frame + 0x40);
            i += 24;
        }
        if (a1 == 2)
        {
            Member(FVector, z, frame + 0x48) = 0;
            Pointer<FVector>(frame + 0x40)->x = 0;
            Member(FVector, y, frame + 0x44) = GetStackFloat(i).bits;
            int n = frame + 0x40;
            GetWorldRot(n, n);
        }
        CActionSeq_SetRot(actSeq, frame + 0x40);
        return 1;
    }

    // _ASQ_DELAY_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::SetDelayRot.
    DC_FUNCTION(0x1946f0, "_ASQ_DELAY_ROT__FP12RS_STACKDATAi", int, _ASQ_DELAY_ROT, (int a0, int a1))
    {
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        CActionSeq_SetDelayRot(actSeq, GetStackInt(n));
        return 1;
    }

    // _ASQ_MOTION_TRG(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::MotionTrg.
    DC_FUNCTION(0x194770, "_ASQ_MOTION_TRG__FP12RS_STACKDATAi", int, _ASQ_MOTION_TRG, (int a0, int a1))
    {
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        int stackInt = 0;
        if (a1 == 2)
            stackInt = GetStackInt(n);
        CActionSeq_MotionTrg(actSeq, stackInt);
        return 1;
    }

    // asq_motion_play(int, RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetStackFloat, fptosi,
    // CActionSeq::MotionSeq.
    DC_FUNCTION(0x194810, "asq_motion_play__FiP12RS_STACKDATAi", int, asq_motion_play, (int a0, int a1, int a2))
    {
        int n = a1 + 8;
        int actSeq = GetActSeq(GetStackInt(a1));
        if (!actSeq)
            return 0;
        int n2 = n + 8;
        int stackInt = GetStackInt(n);
        Float stackFloat = -1.0f;
        if (a2 >= 3)
        {
            int n3 = n2;
            n2 = n3 + 8;
            stackFloat = GetStackFloat(n3);
        }
        int fptosi2 = 0;
        if (a2 >= 4)
            fptosi2 = fptosi(GetStackFloat(n2));
        CActionSeq_MotionSeq(actSeq, stackInt, a0, stackFloat, fptosi2 & 4);
        return 1;
    }

    // _ASQ_MOTION_PLAY(RS_STACKDATA *, int): it calls asq_motion_play.
    DC_FUNCTION(0x194920, "_ASQ_MOTION_PLAY__FP12RS_STACKDATAi", int, _ASQ_MOTION_PLAY, (int a0, int a1))
    {
        return asq_motion_play(5, a0, a1);
    }

    // _ASQ_MOTION_STOP(RS_STACKDATA *, int): it calls asq_motion_play.
    DC_FUNCTION(0x194950, "_ASQ_MOTION_STOP__FP12RS_STACKDATAi", int, _ASQ_MOTION_STOP, (int a0, int a1))
    {
        return asq_motion_play(6, a0, a1);
    }

    // _ASQ_MOTION_NEXT(RS_STACKDATA *, int): it calls asq_motion_play.
    DC_FUNCTION(0x194980, "_ASQ_MOTION_NEXT__FP12RS_STACKDATAi", int, _ASQ_MOTION_NEXT, (int a0, int a1))
    {
        return asq_motion_play(7, a0, a1);
    }

    // _ASQ_ANIME_TRG(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::AnimeTrg.
    DC_FUNCTION(0x1949b0, "_ASQ_ANIME_TRG__FP12RS_STACKDATAi", int, _ASQ_ANIME_TRG, (int a0, int a1))
    {
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        int stackInt = 0;
        if (a1 == 2)
            stackInt = GetStackInt(n);
        CActionSeq_AnimeTrg(actSeq, stackInt);
        return 1;
    }

    // _ASQ_ANIME(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::AnimeSeq.
    DC_FUNCTION(0x194a50, "_ASQ_ANIME__FP12RS_STACKDATAi", int, _ASQ_ANIME, (int a0, int a1))
    {
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        int stackInt = 1;
        int stackInt2 = 0;
        int stackInt3 = 0;
        int n2 = n + 8;
        int stackInt4 = GetStackInt(n);
        if (a1 >= 3)
        {
            int n3 = n2;
            n2 = n3 + 8;
            stackInt = GetStackInt(n3);
        }
        if (a1 >= 4)
        {
            int n4 = n2;
            n2 = n4 + 8;
            stackInt2 = GetStackInt(n4);
        }
        if (a1 >= 5)
            stackInt3 = GetStackInt(n2);
        CActionSeq_AnimeSeq(actSeq, stackInt4, stackInt, stackInt2, stackInt3);
        return 1;
    }

    // _ASQ_CHECK(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::CheckEnd, SetStack.
    DC_FUNCTION(0x194b70, "_ASQ_CHECK__FP12RS_STACKDATAi", int, _ASQ_CHECK, (int a0, int a1))
    {
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        SetStack(n, (CActionSeq_CheckEnd(actSeq) ^ 1) & 255);
        return 1;
    }

    // _OBJ_ANIME_INIT(RS_STACKDATA *, int): it calls GetStackInt, ClearObjAnime.
    DC_FUNCTION(0x194bf0, "_OBJ_ANIME_INIT__FP12RS_STACKDATAi", int, _OBJ_ANIME_INIT, (int a0, int a1))
    {
        int n = a0;
        int i = 0;
        for (;;)
        {
            if (i >= a1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            ClearObjAnime(GetStackInt(n2));
            i++;
        }
    }

    // _OBJ_ANIME(RS_STACKDATA *, int): it calls GetStackInt, sceVu0CopyVector, GetStackFloat, init_obj_anime.
    DC_FUNCTION(0x194c70, "_OBJ_ANIME__FP12RS_STACKDATAi", int, _OBJ_ANIME, (int a0, int a1))
    {
        Frame<0xa0> frame;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        int n3 = n2 + 8;
        int stackInt3 = GetStackInt(n2);
        int n4 = n3 + 8;
        int stackInt4 = GetStackInt(n3);
        int n5 = frame + 0x70;
        *Pointer<Quad>(n5) = *Pointer<Quad>(0x269c30);
        sceVu0CopyVector(frame + 0x80, n5);
        sceVu0CopyVector(frame + 0x90, frame + 0x70);
        int n6 = n4 + 8;
        Pointer<FVector>(frame + 0x70)->x = GetStackFloat(n4).bits;
        int n7 = n6 + 8;
        Float stackFloat = GetStackFloat(n6);
        int n8 = frame + 0x74;
        Member(FVector, y, uint32_t(n8)) = stackFloat.bits;
        int n9 = n7 + 8;
        Float stackFloat2 = GetStackFloat(n7);
        int n10 = frame + 0x78;
        Member(FVector, z, uint32_t(n10)) = stackFloat2.bits;
        if (!stackInt3)
        {
            Float f = asFloat(*Pointer<uint32_t>(0x2a1918));
            Pointer<FVector>(frame + 0x70)->x = (180.0f * asFloat(Pointer<FVector>(frame + 0x70)->x) / f).bits;
            Member(FVector, y, uint32_t(n8)) = (180.0f * asFloat(Member(FVector, y, uint32_t(n8))) / f).bits;
            Member(FVector, z, uint32_t(n10)) = (180.0f * asFloat(Member(FVector, z, uint32_t(n10))) / f).bits;
        }
        if (a1 >= 10)
        {
            int n11 = n9;
            int n12 = n11 + 8;
            Pointer<FVector>(frame + 0x80)->x = GetStackFloat(n11).bits;
            int n13 = n12 + 8;
            Float stackFloat3 = GetStackFloat(n12);
            int n14 = frame + 0x84;
            Member(FVector, y, uint32_t(n14)) = stackFloat3.bits;
            n9 = n13 + 8;
            Float stackFloat4 = GetStackFloat(n13);
            int n15 = frame + 0x88;
            Member(FVector, z, uint32_t(n15)) = stackFloat4.bits;
            if (!stackInt3)
            {
                Float f2 = asFloat(*Pointer<uint32_t>(0x2a1918));
                Pointer<FVector>(frame + 0x80)->x = (180.0f * asFloat(Pointer<FVector>(frame + 0x80)->x) / f2).bits;
                Member(FVector, y, uint32_t(n14)) = (180.0f * asFloat(Member(FVector, y, uint32_t(n14))) / f2).bits;
                Member(FVector, z, uint32_t(n15)) = (180.0f * asFloat(Member(FVector, z, uint32_t(n15))) / f2).bits;
            }
        }
        if (a1 >= 13)
        {
            int n16 = n9;
            int n17 = n16 + 8;
            Pointer<FVector>(frame + 0x90)->x = GetStackFloat(n16).bits;
            Float stackFloat5 = GetStackFloat(n17);
            int n18 = frame + 0x94;
            Member(FVector, y, uint32_t(n18)) = stackFloat5.bits;
            Float stackFloat6 = GetStackFloat(n17 + 8);
            int n19 = frame + 0x98;
            Member(FVector, z, uint32_t(n19)) = stackFloat6.bits;
            if (!stackInt3)
            {
                Float f3 = asFloat(*Pointer<uint32_t>(0x2a1918));
                Pointer<FVector>(frame + 0x90)->x = (180.0f * asFloat(Pointer<FVector>(frame + 0x90)->x) / f3).bits;
                Member(FVector, y, uint32_t(n18)) = (180.0f * asFloat(Member(FVector, y, uint32_t(n18))) / f3).bits;
                Member(FVector, z, uint32_t(n19)) = (180.0f * asFloat(Member(FVector, z, uint32_t(n19))) / f3).bits;
            }
        }
        init_obj_anime(stackInt, stackInt2, stackInt3, stackInt4, frame + 0x70, frame + 0x80, frame + 0x90);
        return 1;
    }

    // _SITEM_GET(RS_STACKDATA *, int): it calls GetStackInt, GetAddAttachItem, EdGetItem.
    DC_FUNCTION(0x1950f0, "_SITEM_GET__FP12RS_STACKDATAi", int, _SITEM_GET, (int a0, int a1))
    {
        int n = -1;
        int stackInt = GetStackInt(a0);
        if (GetAddAttachItem(stackInt))
            n = 3;
        EdGetItem(stackInt, 1, n);
        return 1;
    }

    // _SSET_MAP_FLAG(RS_STACKDATA *, int): it calls GetStackInt, EdSetMapFlag.
    DC_FUNCTION(0x195160, "_SSET_MAP_FLAG__FP12RS_STACKDATAi", int, _SSET_MAP_FLAG, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        EdSetMapFlag(stackInt, (GetStackInt(a0 + 8) ^ 1) & 255);
        return 1;
    }

    // _SGET_MAP_FLAG(RS_STACKDATA *, int): it calls GetStackInt, EdGetMapFlag, SetStack.
    DC_FUNCTION(0x1951c0, "_SGET_MAP_FLAG__FP12RS_STACKDATAi", int, _SGET_MAP_FLAG, (int a0, int a1))
    {
        SetStack(a0 + 8, (EdGetMapFlag(GetStackInt(a0)) ^ 1) & 255);
        return 1;
    }

    // _SET_WORK_FLAG(RS_STACKDATA *, int): it calls GetStackInt, SetWorkFlag.
    DC_FUNCTION(0x195220, "_SET_WORK_FLAG__FP12RS_STACKDATAi", int, _SET_WORK_FLAG, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        return SetWorkFlag(stackInt, GetStackInt(a0 + 8));
    }

    // _GET_WORK_FLAG(RS_STACKDATA *, int): it calls GetStackInt, GetWorkFlag, SetStack.
    DC_FUNCTION(0x195280, "_GET_WORK_FLAG__FP12RS_STACKDATAi", int, _GET_WORK_FLAG, (int a0, int a1))
    {
        SetStack(a0 + 8, GetWorkFlag(GetStackInt(a0)));
        return 1;
    }

    // _SITEM_CHECK(RS_STACKDATA *, int): it calls GetStackInt, EdCheckItem, SetStack.
    DC_FUNCTION(0x1952d0, "_SITEM_CHECK__FP12RS_STACKDATAi", int, _SITEM_CHECK, (int a0, int a1))
    {
        SetStack(a0 + 8, EdCheckItem(GetStackInt(a0)));
        return 1;
    }

    // _SITEM_CHECK_ALL(RS_STACKDATA *, int): it calls GetStackInt, PlayerAllItemCheck, SetStack.
    DC_FUNCTION(0x195320, "_SITEM_CHECK_ALL__FP12RS_STACKDATAi", int, _SITEM_CHECK_ALL, (int a0, int a1))
    {
        SetStack(a0 + 8, PlayerAllItemCheck(GetStackInt(a0)));
        return 1;
    }

    // _SADD_MAXITEM(RS_STACKDATA *, int): it calls GetStackInt, EdAddMaxItem.
    DC_FUNCTION(0x195740, "_SADD_MAXITEM__FP12RS_STACKDATAi", int, _SADD_MAXITEM, (int a0, int a1))
    {
        EdAddMaxItem(GetStackInt(a0));
        return 1;
    }

    // _SEQUIP_DEFAULT_WEAPON(RS_STACKDATA *, int): it calls GetStackInt, EquipDefaultWeapon.
    DC_FUNCTION(0x195b60, "_SEQUIP_DEFAULT_WEAPON__FP12RS_STACKDATAi", int, _SEQUIP_DEFAULT_WEAPON, (int a0, int a1))
    {
        EquipDefaultWeapon(GetStackInt(a0));
        return 1;
    }

    // _NO_RESET_CHARA_NO(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bd440, "_NO_RESET_CHARA_NO__FP12RS_STACKDATAi", int, _NO_RESET_CHARA_NO, (int a0, int a1))
    {
        btEventInfo().noResetCharaNo = 1;
        return 1;
    }

    // _CHECK_CHR_HELP(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1bd460, "_CHECK_CHR_HELP__FP12RS_STACKDATAi", int, _CHECK_CHR_HELP, (int a0, int a1))
    {
        SetStack3(a0, btEventInfo().charaHelp);
        return 1;
    }

    // _HOLD_ITEM_EVENT(RS_STACKDATA *, int): it calls GetStackInt, CDungeonEventMan::SearchItemEventHold.
    DC_FUNCTION(0x1bd490, "_HOLD_ITEM_EVENT__FP12RS_STACKDATAi", int, _HOLD_ITEM_EVENT, (int a0, int a1))
    {
        int stackInt2 = GetStackInt2(a0);
        CDungeonEventMan_SearchItemEventHold(0x1df36b0, stackInt2);
        CDungeonEventMan_SearchItemEventHold(0x1df5eb0, stackInt2);
        return 1;
    }

    // _STOP_BATTLE_BGM(RS_STACKDATA *, int): it calls BtBattleMusic_Stop.
    DC_FUNCTION(0x1bd4f0, "_STOP_BATTLE_BGM__FP12RS_STACKDATAi", int, _STOP_BATTLE_BGM, (int a0, int a1))
    {
        BtBattleMusic_Stop();
        return 1;
    }

    // _NO_STATUS_RECOVER(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bd520, "_NO_STATUS_RECOVER__FP12RS_STACKDATAi", int, _NO_STATUS_RECOVER, (int a0, int a1))
    {
        btEventInfo().noStatusRecover = 1;
        return 1;
    }
}
