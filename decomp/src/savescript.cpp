// The town and event scripts' commands over the save data (CSaveData through its pointer, world.h: saveDataPtr): the
// time and the day, the game flags and int flags, the party, the visited maps and quest dungeons, the Atla parts and
// chips, the dungeon status, the equipped weapon, the NPCs' talk messages and request events, the skills, lost items.
// Each reads its arguments from the script's stack (GetStackInt, GetStackFloat) and returns 1.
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
        SetStack(a0, dngStatus->partySize);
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
        SetStack(n + 8, Pointer<CDngStatusData>(stackInt + dngStatus)->deepestFloors[0]);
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
        SetStack(n, TransWepNoNewToOld(Pointer<WeaponHave>(Pointer<CDngStatusData>(stackInt + dngStatus)->weaponSlots[0] * 248 + (stackInt * 2728 + dngStatus) + 17676)->weaponId));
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
        World &w = world();
        SetStack3(a0, Field(CSaveData, mardanCatches, w.saveDataPtr.address));
        return 1;
    }

    // int _SGET_REQUEST(RS_STACKDATA *, int): the script command that pushes a request's state (GetGrdData).
    DC_FUNCTION(0x195890, "_SGET_REQUEST__FP12RS_STACKDATAi", int, _SGET_REQUEST, (int a0, int a1))
    {
        World &w = world();
        int n = a0 + 8;
        int n2 = GetStackInt(a0) - 1;
        Pointer<SaveGround> grdData(CSaveData_GetGrdData(w.saveDataPtr, n2));
        if (!grdData)
        {
            SetStack(n, 0);
            return 0;
        }
        int i = 0;
        for (int i2 = 0; turn(i2 < 24); i2++)
        {
            if (grdData->requests[i2])
                i++;
        }
        int goalCount = grdData->goalCount;
        if (i == goalCount)
            SetStack(n, 100);
        else
        {
            int n3 = i * 5;
            SetStack(n, n3 * 20 / goalCount);
        }
        return 1;
    }

    // _GET_NPC_PARTS_NO(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x18e9f0, "_GET_NPC_PARTS_NO__FP12RS_STACKDATAi", int, _GET_NPC_PARTS_NO, (int a0, int a1))
    {
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 16)
            return 0;
        SetStack(n, *Pointer<uint32_t>(stackInt * 144 + edEventInfo().villagerInfo + 72));
        return 1;
    }

    // _SET_NPC_MOTION(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetStackFloat.
    DC_FUNCTION(0x18ea80, "_SET_NPC_MOTION__FP12RS_STACKDATAi", int, _SET_NPC_MOTION, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        Pointer<CCharacter> player;
        if (stackInt == -1)
            player = edEventInfo().player;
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
            player->motionOverride = -1.0f;
        }
        else
        {
            player->motionNo = stackInt2;
            player->motionFlags = 0;
            player->motionOverride = -1.0f;
        }
        if (stackFloat > 0.0f)
            player->motionOverride = stackFloat;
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
            player = edEventInfo().player.address;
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
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt == -1)
            return _TURN_CHARA(n, a1 - 1);
        int nPC = GetNPC(stackInt);
        if (!nPC)
            return 0;
        GetPosition(n, vector);
        turn_chara(nPC, vector, GetStackFloat(n + 24));
        return 1;
    }

    // _NPC_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18ed90, "_NPC_DRAW__FP12RS_STACKDATAi", int, _NPC_DRAW, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        for (int i = 0; turn(i < a1 - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            if (GetChara(stackInt2))
            {
                if (stackInt2 < 0)
                    edEventInfo().npcDraw = stackInt;
                if (stackInt2 >= 0 && stackInt2 < 16)
                    g_EdEventInfo->npcDrawOf[stackInt2] = stackInt;
            }
        }
        return 1;
    }

    // _NPC_DRAW_SHADOW(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18ee60, "_NPC_DRAW_SHADOW__FP12RS_STACKDATAi", int, _NPC_DRAW_SHADOW, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        for (int i = 0; turn(i < a1 - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            if (GetChara(stackInt2))
            {
                if (stackInt2 < 0)
                    edEventInfo().npcDrawShadow = stackInt;
                if (stackInt2 >= 0 && stackInt2 < 16)
                    g_EdEventInfo->npcDrawShadowOf[stackInt2] = stackInt;
            }
        }
        return 1;
    }

    // _SET_NPC_FOOT_SOUND(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::FootSoundEnable.
    DC_FUNCTION(0x18ef30, "_SET_NPC_FOOT_SOUND__FP12RS_STACKDATAi", int, _SET_NPC_FOOT_SOUND, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        for (int i = 0; turn(i < a1 - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            int chara2 = GetChara(stackInt2);
            if (chara2)
            {
                if (stackInt2 < 0)
                    edEventInfo().npcFootSound = stackInt;
                if (stackInt2 >= 0 && stackInt2 < 16)
                    g_EdEventInfo->npcFootSoundOf[stackInt2] = stackInt;
                if (stackInt == 2)
                    CCharacter_FootSoundEnable(chara2, 1);
            }
        }
        return 1;
    }

    // _SET_NPC_FLOOR_ID(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::SetFootSoundID.
    DC_FUNCTION(0x18f020, "_SET_NPC_FLOOR_ID__FP12RS_STACKDATAi", int, _SET_NPC_FLOOR_ID, (int a0, int a1))
    {
        int n = a0 + 8;
        int chara2 = GetChara(GetStackInt(a0));
        if (!chara2)
            return 0;
        CCharacter_SetFootSoundID(chara2, GetStackInt(n));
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
        for (int i = 0; turn(i < a1 - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            if (stackInt2 >= 0)
                g_EdEventInfo->npcCollisionOf[stackInt2] = stackInt;
            if (stackInt2 == -1)
                edEventInfo().npcCollision = stackInt;
        }
        return 1;
    }

    // _NPC_STOP(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18f160, "_NPC_STOP__FP12RS_STACKDATAi", int, _NPC_STOP, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        for (int i = 0; turn(i < a1 - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            if (stackInt2 >= 0)
                g_EdEventInfo->npcStopOf[stackInt2] = stackInt;
            if (stackInt2 == -1)
                edEventInfo().npcStop = stackInt;
        }
        return 1;
    }

    // _NPC_DRAW_BEFORE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18f210, "_NPC_DRAW_BEFORE__FP12RS_STACKDATAi", int, _NPC_DRAW_BEFORE, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        for (int i = 0; turn(i < a1 - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            int stackInt2 = GetStackInt(n2);
            if (stackInt2 >= 0)
                g_EdEventInfo->npcDrawBefore[stackInt2] = stackInt;
        }
        return 1;
    }

    // _INIT_NPC_CLOTH(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_FUNCTION(0x18f2b0, "_INIT_NPC_CLOTH__FP12RS_STACKDATAi", int, _INIT_NPC_CLOTH, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        Pointer<CNPCharacter> player;
        if (stackInt == -1)
            player = edEventInfo().player.as<CNPCharacter>();
        else
            player = Pointer<CNPCharacter>(GetNPC(stackInt));
        if (!player)
            return 0;
        callAt<void>(player->vtable->clothStep, player, -1);
        return 1;
    }

    // _NPC_CLOTH_FLOOR(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18f330, "_NPC_CLOTH_FLOOR__FP12RS_STACKDATAi", int, _NPC_CLOTH_FLOOR, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        int stackInt = GetStackInt(n);
        callAt<void>(chara2->vtable->clothFloor, chara2, stackInt);
        return 1;
    }

    // _NPC_CLOTH_STEP(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18f3b0, "_NPC_CLOTH_STEP__FP12RS_STACKDATAi", int, _NPC_CLOTH_STEP, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        int stackInt = 1;
        if (a1 >= 2)
            stackInt = GetStackInt(n);
        for (int i = 0; turn(i < stackInt); i++)
            callAt<void>(chara2->vtable->clothStep, chara2, 0);
        return 1;
    }

    // _SET_NPC_AMBIENT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, sceVu0CopyVector.
    DC_FUNCTION(0x18f480, "_SET_NPC_AMBIENT__FP12RS_STACKDATAi", int, _SET_NPC_AMBIENT, (int a0, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x40);
        int n = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        copyBytes(vector, 0x269bb0, 16);
        if (a1 == 1)
        {
            sceVu0CopyVector(AddressOf(chara2, ambientAddR), vector);
            return 1;
        }
        if (uint32_t(a1 - 2) < 2)
        {
            int n2 = n;
            n = n2 + 8;
            Float f2 = Float(GetStackInt(n2));
            chara2->ambientAddR = f2;
            chara2->ambientAddG = f2;
            chara2->ambientAddB = f2;
        }
        if (a1 >= 4)
        {
            int n2 = n;
            int n3 = n2 + 8;
            chara2->ambientAddR = Float(GetStackInt(n2));
            int n4 = n3 + 8;
            chara2->ambientAddG = Float(GetStackInt(n3));
            n = n4 + 8;
            chara2->ambientAddB = Float(GetStackInt(n4));
        }
        if (a1 >= 5)
            chara2->ambientAlpha = Float(GetStackInt(n));
        return 1;
    }

    // _SET_NPC_BODY_SIZE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat.
    DC_FUNCTION(0x18f5f0, "_SET_NPC_BODY_SIZE__FP12RS_STACKDATAi", int, _SET_NPC_BODY_SIZE, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        if (a1 >= 2)
        {
            int n2 = n;
            n = n2 + 8;
            chara2->bodyRadius = GetStackFloat(n2);
        }
        if (a1 >= 3)
        {
            int n2 = n;
            n = n2 + 8;
            chara2->shopTalkScale = GetStackFloat(n2);
        }
        if (a1 >= 4)
            chara2->bodySizeC = GetStackFloat(n);
        return 1;
    }

    // _GET_NPC_BODY_SIZE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack.
    DC_FUNCTION(0x18f6b0, "_GET_NPC_BODY_SIZE__FP12RS_STACKDATAi", int, _GET_NPC_BODY_SIZE, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        if (a1 >= 2)
        {
            int n2 = n;
            n = n2 + 8;
            SetStack2(n2, chara2->bodyRadius);
        }
        if (a1 >= 3)
        {
            int n2 = n;
            n = n2 + 8;
            SetStack2(n2, chara2->shopTalkScale);
        }
        if (a1 >= 4)
            SetStack2(n, chara2->bodySizeC);
        return 1;
    }

    // _NPC_PLIGHT_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::ClearPointLight.
    DC_FUNCTION(0x18f770, "_NPC_PLIGHT_INIT__FP12RS_STACKDATAi", int, _NPC_PLIGHT_INIT, (int a0, int a1))
    {
        int chara2 = GetChara(GetStackInt(a0));
        if (!chara2)
            return 0;
        CCharacter_ClearPointLight(chara2);
        return 1;
    }

    // _SET_NPC_PLIGHT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetPosition, GetStackFloat,
    // CCharacter::SetPointLight.
    DC_FUNCTION(0x18f7c0, "_SET_NPC_PLIGHT__FP12RS_STACKDATAi", int, _SET_NPC_PLIGHT, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<SetNpcPlightFrame> setNpcPlightFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        int chara2 = GetChara(GetStackInt(a0));
        if (!chara2)
            return 0;
        GetPosition(n, vector);
        int n2 = n + 24;
        for (int i = 0; turn(i < 5); i++)
        {
            int n3 = n2;
            n2 = n3 + 8;
            setNpcPlightFrame->args[i] = GetStackFloat(n3);
        }
        return CCharacter_SetPointLight(chara2, vector, setNpcPlightFrame->args[0], setNpcPlightFrame->args[1], setNpcPlightFrame->args[2], setNpcPlightFrame->args[3], setNpcPlightFrame->args[4], 128.0f);
    }

    // GetMes(int): a leaf (no calls).
    DC_FUNCTION(0x18f990, "GetMes__Fi", int, GetMes, (int a0))
    {
        if (a0 >= 0 && a0 < 8)
            return g_EdEventInfo->mesWin[a0].address;
        return 0;
    }

    // _MES_MAKE(RS_STACKDATA *, int): it calls GetStackInt, GetMes, CCamera::GetCameraMatrix, CCamera::GetPos,
    // MGSetViewMatrix, printf, ClsMes::MakeMesWin.
    DC_FUNCTION(0x18f9d0, "_MES_MAKE__FP12RS_STACKDATAi", int, _MES_MAKE, (int a0, int a1))
    {
        Frame<0xb0> frame;
        Pointer<FMatrix> matrix(frame + 0x60);
        Pointer<FVector> vector(frame + 0xa0);
        int n = a0 + 8;
        Pointer<ClsMes> mes(GetMes(GetStackInt(a0)));
        if (!mes)
            return 0;
        int camera2 = edEventInfo().camera.address;
        if (camera2)
        {
            CCamera_GetCameraMatrix(camera2, matrix);
            CCamera_GetPos(edEventInfo().camera, vector);
            MGSetViewMatrix2(matrix, vector);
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
            for (int i = 4; turn(a1 >= i); i++)
            {
                int n3 = n2;
                n2 = n3 + 8;
                int stackInt2 = GetStackInt(n3);
                *Pointer<uint32_t>(i * 4 + mes.address + 5840) = stackInt2;
                printf(0x29b0f8 /* "%d %d\n" */, i - 4, stackInt2);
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
        Pointer<FMatrix> matrix(frame + 0x40);
        Pointer<FVector> vector(frame + 0x80);
        Pointer<int> values(frame + 0x90);
        Pointer<int> value(frame + 0xa0);
        int n = a0 + 8;
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        int camera2 = edEventInfo().camera.address;
        if (camera2)
        {
            CCamera_GetCameraMatrix(camera2, matrix);
            CCamera_GetPos(edEventInfo().camera, vector);
            MGSetViewMatrix2(matrix, vector);
        }
        if (a1 == 5)
        {
            int i = 0;
            for (;;)
            {
                if (i >= 4)
                {
                    ClsMes_AutoSet(mes, values);
                    return 1;
                }
                loopTurned();
                int n2 = n;
                n = n2 + 8;
                values[i] = GetStackInt(n2);
                i++;
            }
        }
        if (a1 != 3)
            return 0;
        int n2 = n;
        int stackInt = GetStackInt(n2);
        int stackInt2 = GetStackInt(n2 + 8);
        int player;
        if (stackInt == -1)
            player = edEventInfo().player.address;
        else
            player = GetNPC(stackInt);
        int player2;
        if (stackInt2 == -1)
            player2 = edEventInfo().player.address;
        else
            player2 = GetNPC(stackInt2);
        ClsMes_AutoSetSub(mes, player, player2, value);
        ClsMes_AutoSet(mes, value);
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
        Pointer<FVector> vector(frame + 0x40);
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        if (a1 == 5)
        {
            GetPosition(n, vector);
            int n2 = n + 24;
            n = n2 + 8;
            CActionSeq_MoveSeq2(actSeq, vector, GetStackInt(n2));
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
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        GetPosition(n, vector);
        CActionSeq_MoveSeq3(actSeq, vector, GetStackFloat(n + 24));
        return 1;
    }

    // _ASQ_ROT_REF(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, GetStackFloat,
    // CActionSeq::RotRefSeq.
    DC_FUNCTION(0x1943c0, "_ASQ_ROT_REF__FP12RS_STACKDATAi", int, _ASQ_ROT_REF, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        GetPosition(n, vector);
        CActionSeq_RotRefSeq(actSeq, vector, GetStackFloat(n + 24));
        return 1;
    }

    // _ASQ_ROT_ANGLE(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetStackFloat, GetWorldRot,
    // CActionSeq::RotAngleSeq.
    DC_FUNCTION(0x194450, "_ASQ_ROT_ANGLE__FP12RS_STACKDATAi", int, _ASQ_ROT_ANGLE, (int a0, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x40);
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        vector->w = 0.0f;
        vector->z = 0.0f;
        vector->x = 0.0f;
        vector->y = GetStackFloat(n);
        GetWorldRot(vector, vector);
        Float stackFloat = GetStackFloat(n + 8);
        CActionSeq_RotAngleSeq(actSeq, vector->y, stackFloat);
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
        Pointer<FVector> vector(frame + 0x40);
        int i = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        if (a1 == 4)
        {
            GetRotation(i, vector);
            i += 24;
        }
        if (a1 == 2)
        {
            vector->z = 0.0f;
            vector->x = 0.0f;
            vector->y = GetStackFloat(i);
            GetWorldRot(vector, vector);
        }
        CActionSeq_SetRot(actSeq, vector);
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
            int n3 = n2;
            n2 = n3 + 8;
            stackInt2 = GetStackInt(n3);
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
        SetStack(n, !CActionSeq_CheckEnd(actSeq));
        return 1;
    }

    // _OBJ_ANIME_INIT(RS_STACKDATA *, int): it calls GetStackInt, ClearObjAnime.
    DC_FUNCTION(0x194bf0, "_OBJ_ANIME_INIT__FP12RS_STACKDATAi", int, _OBJ_ANIME_INIT, (int a0, int a1))
    {
        int n = a0;
        for (int i = 0; turn(i < a1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            ClearObjAnime(GetStackInt(n2));
        }
        return 1;
    }

    // _OBJ_ANIME(RS_STACKDATA *, int): it calls GetStackInt, sceVu0CopyVector, GetStackFloat, init_obj_anime.
    DC_FUNCTION(0x194c70, "_OBJ_ANIME__FP12RS_STACKDATAi", int, _OBJ_ANIME, (int a0, int a1))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<FVector> vector3(frame + 0x90);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        int n3 = n2 + 8;
        int stackInt3 = GetStackInt(n2);
        int n4 = n3 + 8;
        int stackInt4 = GetStackInt(n3);
        copyBytes(vector, 0x269c30, 16);
        sceVu0CopyVector(vector2, vector);
        sceVu0CopyVector(vector3, vector);
        int n5 = n4 + 8;
        vector->x = GetStackFloat(n4);
        int n6 = n5 + 8;
        vector->y = GetStackFloat(n5);
        int n7 = n6 + 8;
        vector->z = GetStackFloat(n6);
        if (!stackInt3)
        {
            vector->x = 180.0f * vector->x / 3.141592f;
            vector->y = 180.0f * vector->y / 3.141592f;
            vector->z = 180.0f * vector->z / 3.141592f;
        }
        if (a1 >= 10)
        {
            int n8 = n7;
            int n9 = n8 + 8;
            vector2->x = GetStackFloat(n8);
            int n10 = n9 + 8;
            vector2->y = GetStackFloat(n9);
            n7 = n10 + 8;
            vector2->z = GetStackFloat(n10);
            if (!stackInt3)
            {
                vector2->x = 180.0f * vector2->x / 3.141592f;
                vector2->y = 180.0f * vector2->y / 3.141592f;
                vector2->z = 180.0f * vector2->z / 3.141592f;
            }
        }
        if (a1 >= 13)
        {
            int n8 = n7;
            int n9 = n8 + 8;
            vector3->x = GetStackFloat(n8);
            vector3->y = GetStackFloat(n9);
            vector3->z = GetStackFloat(n9 + 8);
            if (!stackInt3)
            {
                vector3->x = 180.0f * vector3->x / 3.141592f;
                vector3->y = 180.0f * vector3->y / 3.141592f;
                vector3->z = 180.0f * vector3->z / 3.141592f;
            }
        }
        init_obj_anime(stackInt, stackInt2, stackInt3, stackInt4, vector, vector2, vector3);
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
        EdSetMapFlag(stackInt, !GetStackInt(a0 + 8));
        return 1;
    }

    // _SGET_MAP_FLAG(RS_STACKDATA *, int): it calls GetStackInt, EdGetMapFlag, SetStack.
    DC_FUNCTION(0x1951c0, "_SGET_MAP_FLAG__FP12RS_STACKDATAi", int, _SGET_MAP_FLAG, (int a0, int a1))
    {
        SetStack(a0 + 8, !EdGetMapFlag(GetStackInt(a0)));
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
        CDungeonEventMan_SearchItemEventHold(DngEventMan, stackInt2);
        CDungeonEventMan_SearchItemEventHold(UraEventMan, stackInt2);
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
