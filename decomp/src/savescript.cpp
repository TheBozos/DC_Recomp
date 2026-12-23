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
    DC_FUNCTION(0x195ad0, "_SGET_TIME__FP12RS_STACKDATAi", int, _SGET_TIME, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack2(args, CSaveData_GetNowTime(world().saveDataPtr));
        return 1;
    }

    // int _SSET_TIME(RS_STACKDATA *, int): the script command that sets the play time (SetNowTime).
    DC_FUNCTION(0x195a90, "_SSET_TIME__FP12RS_STACKDATAi", int, _SSET_TIME, (Pointer<ScriptStackData> args, int argCount))
    {
        Float nowTime = GetStackFloat(args);
        CSaveData_SetNowTime(world().saveDataPtr, nowTime);
        return 1;
    }

    // int _SADD_TIME(RS_STACKDATA *, int): the script command that adds to the play time (AddNowTime).
    DC_FUNCTION(0x195b20, "_SADD_TIME__FP12RS_STACKDATAi", int, _SADD_TIME, (Pointer<ScriptStackData> args, int argCount))
    {
        Float hours = GetStackFloat(args);
        CSaveData_AddNowTime(world().saveDataPtr, hours);
        return 1;
    }

    // int _SGET_DAY(RS_STACKDATA *, int): the script command that pushes the day (GetDay).
    DC_FUNCTION(0x195a40, "_SGET_DAY__FP12RS_STACKDATAi", int, _SGET_DAY, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args, CSaveData_GetDay(world().saveDataPtr));
        return 1;
    }

    // int _SGET_GAME_FLAG(RS_STACKDATA *, int): the script command that pushes a game flag (GetGameFlag).
    DC_FUNCTION(0x194f90, "_SGET_GAME_FLAG__FP12RS_STACKDATAi", int, _SGET_GAME_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount != 2)
            return 0;
        int gameFlag = GetStackInt(args);
        SetStack(args + 1, CSaveData_GetGameFlag(world().saveDataPtr, gameFlag));
        return 1;
    }

    // int _SSET_GAME_FLAG(RS_STACKDATA *, int): the script command that sets a game flag (SetGameFlag).
    DC_FUNCTION(0x194f10, "_SSET_GAME_FLAG__FP12RS_STACKDATAi", int, _SSET_GAME_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount != 2)
            return 0;
        int gameFlag = GetStackInt(args);
        int on = GetStackInt(args + 1);
        CSaveData_SetGameFlag(world().saveDataPtr, gameFlag, on);
        return 1;
    }

    // int _SGET_GAME_INT_FLAG(RS_STACKDATA *, int): the script command that pushes an int flag (GetGameIntFlag).
    DC_FUNCTION(0x195080, "_SGET_GAME_INT_FLAG__FP12RS_STACKDATAi", int, _SGET_GAME_INT_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount != 2)
            return 0;
        int flagNo = GetStackInt(args);
        SetStack(args + 1, CSaveData_GetGameIntFlag(world().saveDataPtr, flagNo));
        return 1;
    }

    // int _SSET_GAME_INT_FLAG(RS_STACKDATA *, int): the script command that sets an int flag (SetGameIntFlag).
    DC_FUNCTION(0x195000, "_SSET_GAME_INT_FLAG__FP12RS_STACKDATAi", int, _SSET_GAME_INT_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount != 2)
            return 0;
        int flagNo = GetStackInt(args);
        int flags = GetStackInt(args + 1);
        CSaveData_SetGameIntFlag(world().saveDataPtr, flagNo, flags);
        return 1;
    }

    // int _SGET_PARTY_NUM(RS_STACKDATA *, int): the script command that pushes the party's size (the dungeon status's).
    DC_FUNCTION(0x195430, "_SGET_PARTY_NUM__FP12RS_STACKDATAi", int, _SGET_PARTY_NUM, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        SetStack(args, dngStatus->partySize);
        return 1;
    }

    // int _SSET_PARTY_NUM(RS_STACKDATA *, int): the script command that sets the party's size in the dungeon status.
    DC_FUNCTION(0x195480, "_SSET_PARTY_NUM__FP12RS_STACKDATAi", int, _SSET_PARTY_NUM, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        dngStatus->partySize = GetStackInt(args);
        return 1;
    }

    // int _SADD_VISIT_MAP(RS_STACKDATA *, int): the script command that marks a map visited (VisitMap) and pushes its
    // quest dungeon (QuestDungeon).
    DC_FUNCTION(0x195540, "_SADD_VISIT_MAP__FP12RS_STACKDATAi", int, _SADD_VISIT_MAP, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        Pointer<ScriptStackData> arg = args + 1;
        int mapNo = GetStackInt(args) - 1;
        int stackInt = 1;
        if (argCount >= 2)
            stackInt = GetStackInt(arg++);
        int visitMap;
        if (mapNo < 200)
            visitMap = CSaveData_VisitMap(w.saveDataPtr, mapNo, stackInt);
        else
            visitMap = CSaveData_QuestDungeon(w.saveDataPtr, mapNo, stackInt);
        if (argCount < 3)
            return 1;
        SetStack(arg, visitMap);
        return 1;
    }

    // int _SET_QUEST_DUNGEON(RS_STACKDATA *, int): the script command that sets a quest dungeon (QuestDungeon).
    DC_FUNCTION(0x1bd540, "_SET_QUEST_DUNGEON__FP12RS_STACKDATAi", int, _SET_QUEST_DUNGEON, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        int stackInt2 = GetStackInt2(args + 1);
        CSaveData_QuestDungeon(world().saveDataPtr, stackInt, stackInt2);
        return 1;
    }

    // int _SGET_DUNGEON_STATUS(RS_STACKDATA *, int): the script command that pushes a dungeon's status (QuestDungeon)
    // and the dungeon status's.
    DC_FUNCTION(0x195370, "_SGET_DUNGEON_STATUS__FP12RS_STACKDATAi", int, _SGET_DUNGEON_STATUS, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
        int deepestFloor = GetStackInt(args);
        if (deepestFloor < 0 || deepestFloor >= 6)
            return 0;
        SetStack(args + 1, CSaveData_QuestDungeon(w.saveDataPtr, deepestFloor, 0));
        SetStack(args + 2, dngStatus->deepestFloors[deepestFloor]);
        return 1;
    }

    // int _SATRA_PARTS_GET(RS_STACKDATA *, int): the script command that gives an Atla part (AtraPartsGet).
    DC_FUNCTION(0x1957d0, "_SATRA_PARTS_GET__FP12RS_STACKDATAi", int, _SATRA_PARTS_GET, (Pointer<ScriptStackData> args, int argCount))
    {
        int village = GetStackInt(args) - 1;
        int partNo = GetStackInt(args + 1);
        return CSaveData_AtraPartsGet(world().saveDataPtr, village, partNo);
    }

    // int _SATRA_CHIP_GET(RS_STACKDATA *, int): the script command that gives an Atla chip (AtraChipGet).
    DC_FUNCTION(0x195830, "_SATRA_CHIP_GET__FP12RS_STACKDATAi", int, _SATRA_CHIP_GET, (Pointer<ScriptStackData> args, int argCount))
    {
        int chara2 = GetStackInt(args) - 1;
        int chips = GetStackInt(args + 1);
        return CSaveData_AtraChipGet(world().saveDataPtr, chara2, chips);
    }

    // int _SGET_ATRA_PARTS_NUM(RS_STACKDATA *, int): the script command that pushes a village's Atla parts count (the
    // edit parts info's).
    DC_FUNCTION(0x195990, "_SGET_ATRA_PARTS_NUM__FP12RS_STACKDATAi", int, _SGET_ATRA_PARTS_NUM, (Pointer<ScriptStackData> args, int argCount))
    {
        int argCount2 = 0;
        int dungeon = GetStackInt(args) - 1;
        for (int i = 0; turn(i < 24); i++)
        {
            Pointer<SavePartInfo> editPartsInfo = CSaveData_GetEditPartsInfo(world().saveDataPtr, dungeon, i);
            if (editPartsInfo && editPartsInfo->inUse)
                argCount2++;
        }
        SetStack(args + 1, argCount2);
        return 1;
    }

    // int _SGET_EQUIP_WEAPON(RS_STACKDATA *, int): the script command that pushes a character's equipped weapon (in the
    // old numbering: TransWepNoNewToOld).
    DC_FUNCTION(0x195690, "_SGET_EQUIP_WEAPON__FP12RS_STACKDATAi", int, _SGET_EQUIP_WEAPON, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int weaponSlot = GetStackInt(args);
        if (weaponSlot < 0 || weaponSlot >= 6)
            return 0;
        SetStack(args + 1, TransWepNoNewToOld(dngStatus->charaWeapons[weaponSlot].weapons[dngStatus->weaponSlots[weaponSlot]].weaponId));
        return 1;
    }

    // int _SGET_NPC_TALK_MES(RS_STACKDATA *, int): the script command that pushes an NPC's talk message
    // (GetGrdNPCData).
    DC_FUNCTION(0x18f890, "_SGET_NPC_TALK_MES__FP12RS_STACKDATAi", int, _SGET_NPC_TALK_MES, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        if (argCount < 2)
            return 0;
        int charaInfo = GetStackInt(args);
        Pointer<SaveGrdNpc> grdNPCData = CSaveData_GetGrdNPCData(w.saveDataPtr, w.edNowMap, charaInfo);
        if (!grdNPCData)
            return 0;
        SetStack(args + 1, grdNPCData->talkMes);
        return 1;
    }

    // int _SSET_NPC_TALK_MES(RS_STACKDATA *, int): the script command that sets an NPC's talk message (GetGrdNPCData).
    DC_FUNCTION(0x18f910, "_SSET_NPC_TALK_MES__FP12RS_STACKDATAi", int, _SSET_NPC_TALK_MES, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int charaInfo = GetStackInt(args);
        Pointer<SaveGrdNpc> grdNPCData = CSaveData_GetGrdNPCData(w.saveDataPtr, w.edNowMap, charaInfo);
        if (!grdNPCData)
            return 0;
        grdNPCData->talkMes = GetStackInt(args + 1);
        return 1;
    }

    // int _SSET_REQUEST_EVENT_FLAG(RS_STACKDATA *, int): the script command that sets a request event flag
    // (GetGrdData).
    DC_FUNCTION(0x1954d0, "_SSET_REQUEST_EVENT_FLAG__FP12RS_STACKDATAi", int, _SSET_REQUEST_EVENT_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        int groundNo = GetStackInt(args) - 1;
        Pointer<SaveGround> grdData = CSaveData_GetGrdData(world().saveDataPtr, groundNo);
        if (!grdData)
            return 0;
        grdData->requestEvent = GetStackInt(args + 1);
        return 1;
    }

    // int _SSKILL_GET(RS_STACKDATA *, int): the script command that gives a character a skill (the dungeon status's).
    DC_FUNCTION(0x195610, "_SSKILL_GET__FP12RS_STACKDATAi", int, _SSKILL_GET, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int specialSkill = GetStackInt(args);
        if (specialSkill < 0 || specialSkill >= 6)
            return 0;
        dngStatus->specialSkills[specialSkill] = 1;
        return 1;
    }

    // int _SITEM_LOST(RS_STACKDATA *, int): the script command that takes an item away (CDngStatusData::LostItem).
    DC_FUNCTION(0x195770, "_SITEM_LOST__FP12RS_STACKDATAi", int, _SITEM_LOST, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        CDngStatusData_LostItem(dngStatus, GetStackInt(args));
        return 1;
    }

    // int _CHECK_MARDAN(RS_STACKDATA *, int): the script command that pushes whether the Mardan sword was given (the
    // save data's flag).
    DC_FUNCTION(0x1bd400, "_CHECK_MARDAN__FP12RS_STACKDATAi", int, _CHECK_MARDAN, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        SetStack3(args, Field(CSaveData, mardanCatches, w.saveDataPtr.address));
        return 1;
    }

    // int _SGET_REQUEST(RS_STACKDATA *, int): the script command that pushes a request's state (GetGrdData).
    DC_FUNCTION(0x195890, "_SGET_REQUEST__FP12RS_STACKDATAi", int, _SGET_REQUEST, (Pointer<ScriptStackData> args, int argCount))
    {
        int groundNo = GetStackInt(args) - 1;
        Pointer<SaveGround> grdData = CSaveData_GetGrdData(world().saveDataPtr, groundNo);
        if (!grdData)
        {
            SetStack(args + 1, 0);
            return 0;
        }
        int i = 0;
        for (int request = 0; turn(request < 24); request++)
        {
            if (grdData->requests[request])
                i++;
        }
        int goalCount = grdData->goalCount;
        if (i == goalCount)
            SetStack(args + 1, 100);
        else
        {
            SetStack(args + 1, i * 100 / goalCount);
        }
        return 1;
    }

    // _GET_NPC_PARTS_NO(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x18e9f0, "_GET_NPC_PARTS_NO__FP12RS_STACKDATAi", int, _GET_NPC_PARTS_NO, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount < 2)
            return 0;
        int villagerNo = GetStackInt(args);
        if (villagerNo < 0 || villagerNo >= 16)
            return 0;
        SetStack(args + 1, edEventInfo().villagerInfo[villagerNo * 36 + 18]);
        return 1;
    }

    // _SET_NPC_MOTION(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetStackFloat.
    DC_FUNCTION(0x18ea80, "_SET_NPC_MOTION__FP12RS_STACKDATAi", int, _SET_NPC_MOTION, (Pointer<ScriptStackData> args, int argCount))
    {
        int villagerCount = GetStackInt(args);
        Pointer<CCharacter> player;
        if (villagerCount == -1)
            player = edEventInfo().player;
        else
            player = Pointer<CCharacter>(GetNPC(villagerCount));
        if (!player)
            return 0;
        Pointer<ScriptStackData> arg = args + 2;
        int motionNo = GetStackInt(args + 1);
        Float motionOverride = -1.0f;
        if (argCount >= 3)
            motionOverride = GetStackFloat(arg++);
        if (argCount == 4)
        {
            int motionFlags = GetStackInt(arg);
            player->motionNo = motionNo;
            player->motionFlags = motionFlags;
            player->motionOverride = -1.0f;
        }
        else
        {
            player->motionNo = motionNo;
            player->motionFlags = 0;
            player->motionOverride = -1.0f;
        }
        if (motionOverride > 0.0f)
            player->motionOverride = motionOverride;
        return 1;
    }

    // _SET_NPC_ANIME(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, CCharacter::ClearTexAnime,
    // CCharacter::TexAnimeOn, CCharacter::TexAnimeOff.
    DC_FUNCTION(0x18ebb0, "_SET_NPC_ANIME__FP12RS_STACKDATAi", int, _SET_NPC_ANIME, (Pointer<ScriptStackData> args, int argCount))
    {
        int villagerCount = GetStackInt(args);
        Pointer<CCharacter> player;
        if (villagerCount == -1)
            player = edEventInfo().player;
        else
            player = Pointer<CCharacter>(GetNPC(villagerCount));
        if (!player)
            return 0;
        int animeNo = GetStackInt(args + 1);
        int on = 1;
        if (argCount == 3)
            on = GetStackInt(args + 2);
        if (animeNo == -1 && !on)
            CCharacter_ClearTexAnime(player);
        if (on)
            CCharacter_TexAnimeOn(player, animeNo);
        else
            CCharacter_TexAnimeOff(player, animeNo);
        return 1;
    }

    // _TURN_NPC(RS_STACKDATA *, int): it calls GetStackInt, _TURN_CHARA, GetNPC, GetPosition, GetStackFloat,
    // turn_chara.
    DC_FUNCTION(0x18ecd0, "_TURN_NPC__FP12RS_STACKDATAi", int, _TURN_NPC, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> in(frame + 0x30);
        int villagerCount = GetStackInt(args);
        if (villagerCount == -1)
            return _TURN_CHARA(args + 1, argCount - 1);
        Pointer<CCharacter> nPC(GetNPC(villagerCount));
        if (!nPC)
            return 0;
        GetPosition(args + 1, in);
        turn_chara(nPC, in, GetStackFloat(args + 4));
        return 1;
    }

    // _NPC_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18ed90, "_NPC_DRAW__FP12RS_STACKDATAi", int, _NPC_DRAW, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int npcDraw = GetStackInt(args);
        for (int i = 0; turn(i < argCount - 1); i++)
        {
            int villagerCount = GetStackInt(arg++);
            if (GetChara(villagerCount).address)
            {
                if (villagerCount < 0)
                    edEventInfo().npcDraw = npcDraw;
                if (villagerCount >= 0 && villagerCount < 16)
                    g_EdEventInfo->npcDrawOf[villagerCount] = npcDraw;
            }
        }
        return 1;
    }

    // _NPC_DRAW_SHADOW(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18ee60, "_NPC_DRAW_SHADOW__FP12RS_STACKDATAi", int, _NPC_DRAW_SHADOW, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int npcDrawShadow = GetStackInt(args);
        for (int i = 0; turn(i < argCount - 1); i++)
        {
            int villagerCount = GetStackInt(arg++);
            if (GetChara(villagerCount).address)
            {
                if (villagerCount < 0)
                    edEventInfo().npcDrawShadow = npcDrawShadow;
                if (villagerCount >= 0 && villagerCount < 16)
                    g_EdEventInfo->npcDrawShadowOf[villagerCount] = npcDrawShadow;
            }
        }
        return 1;
    }

    // _SET_NPC_FOOT_SOUND(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::FootSoundEnable.
    DC_FUNCTION(0x18ef30, "_SET_NPC_FOOT_SOUND__FP12RS_STACKDATAi", int, _SET_NPC_FOOT_SOUND, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int npcFootSound = GetStackInt(args);
        for (int i = 0; turn(i < argCount - 1); i++)
        {
            int villagerCount = GetStackInt(arg++);
            Pointer<CCharacter> chara = GetChara(villagerCount);
            if (chara)
            {
                if (villagerCount < 0)
                    edEventInfo().npcFootSound = npcFootSound;
                if (villagerCount >= 0 && villagerCount < 16)
                    g_EdEventInfo->npcFootSoundOf[villagerCount] = npcFootSound;
                if (npcFootSound == 2)
                    CCharacter_FootSoundEnable(chara, 1);
            }
        }
        return 1;
    }

    // _SET_NPC_FLOOR_ID(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::SetFootSoundID.
    DC_FUNCTION(0x18f020, "_SET_NPC_FLOOR_ID__FP12RS_STACKDATAi", int, _SET_NPC_FLOOR_ID, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCharacter> chara = GetChara(GetStackInt(args));
        if (!chara)
            return 0;
        CCharacter_SetFootSoundID(chara, GetStackInt(args + 1));
        return 1;
    }

    // _NPC_STEP(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18f0a0, "_NPC_STEP__FP12RS_STACKDATAi", int, _NPC_STEP, (Pointer<ScriptStackData> args, int argCount))
    {
        return 1;
    }

    // _NPC_COL(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18f0b0, "_NPC_COL__FP12RS_STACKDATAi", int, _NPC_COL, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int npcCollision = GetStackInt(args);
        for (int i = 0; turn(i < argCount - 1); i++)
        {
            int npcNo = GetStackInt(arg++);
            if (npcNo >= 0)
                g_EdEventInfo->npcCollisionOf[npcNo] = npcCollision;
            if (npcNo == -1)
                edEventInfo().npcCollision = npcCollision;
        }
        return 1;
    }

    // _NPC_STOP(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18f160, "_NPC_STOP__FP12RS_STACKDATAi", int, _NPC_STOP, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int npcStop = GetStackInt(args);
        for (int i = 0; turn(i < argCount - 1); i++)
        {
            int npcNo = GetStackInt(arg++);
            if (npcNo >= 0)
                g_EdEventInfo->npcStopOf[npcNo] = npcStop;
            if (npcNo == -1)
                edEventInfo().npcStop = npcStop;
        }
        return 1;
    }

    // _NPC_DRAW_BEFORE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18f210, "_NPC_DRAW_BEFORE__FP12RS_STACKDATAi", int, _NPC_DRAW_BEFORE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int npcDrawBefore = GetStackInt(args);
        for (int i = 0; turn(i < argCount - 1); i++)
        {
            int npcNo = GetStackInt(arg++);
            if (npcNo >= 0)
                g_EdEventInfo->npcDrawBefore[npcNo] = npcDrawBefore;
        }
        return 1;
    }

    // _INIT_NPC_CLOTH(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_FUNCTION(0x18f2b0, "_INIT_NPC_CLOTH__FP12RS_STACKDATAi", int, _INIT_NPC_CLOTH, (Pointer<ScriptStackData> args, int argCount))
    {
        int villagerCount = GetStackInt(args);
        Pointer<CNPCharacter> player;
        if (villagerCount == -1)
            player = edEventInfo().player.as<CNPCharacter>();
        else
            player = Pointer<CNPCharacter>(GetNPC(villagerCount));
        if (!player)
            return 0;
        player->vtable->clothStep(player, -1);
        return 1;
    }

    // _NPC_CLOTH_FLOOR(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18f330, "_NPC_CLOTH_FLOOR__FP12RS_STACKDATAi", int, _NPC_CLOTH_FLOOR, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCharacter> chara = GetChara(GetStackInt(args));
        if (!chara)
            return 0;
        int floorOn = GetStackInt(args + 1);
        chara->vtable->clothFloor(chara, floorOn);
        return 1;
    }

    // _NPC_CLOTH_STEP(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18f3b0, "_NPC_CLOTH_STEP__FP12RS_STACKDATAi", int, _NPC_CLOTH_STEP, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCharacter> chara = GetChara(GetStackInt(args));
        if (!chara)
            return 0;
        int steps = 1;
        if (argCount >= 2)
            steps = GetStackInt(args + 1);
        for (int i = 0; turn(i < steps); i++)
            chara->vtable->clothStep(chara, 0);
        return 1;
    }

    // _SET_NPC_AMBIENT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, sceVu0CopyVector.
    DC_FUNCTION(0x18f480, "_SET_NPC_AMBIENT__FP12RS_STACKDATAi", int, _SET_NPC_AMBIENT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x50> frame;
        Pointer<FVector> ambientAddR(frame + 0x40);
        Pointer<ScriptStackData> arg = args + 1;
        Pointer<CCharacter> chara = GetChara(GetStackInt(args));
        if (!chara)
            return 0;
        *ambientAddR = {0.0f, 0.0f, 0.0f, 128.0f};
        if (argCount == 1)
        {
            sceVu0CopyVector(AddressOf(chara, ambientAddR), ambientAddR);
            return 1;
        }
        if (uint32_t(argCount - 2) < 2)
        {
            Float ambientAddB = Float(GetStackInt(arg++));
            chara->ambientAddR = ambientAddB;
            chara->ambientAddG = ambientAddB;
            chara->ambientAddB = ambientAddB;
        }
        if (argCount >= 4)
        {
            chara->ambientAddR = Float(GetStackInt(arg++));
            chara->ambientAddG = Float(GetStackInt(arg++));
            chara->ambientAddB = Float(GetStackInt(arg++));
        }
        if (argCount >= 5)
            chara->ambientAlpha = Float(GetStackInt(arg));
        return 1;
    }

    // _SET_NPC_BODY_SIZE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat.
    DC_FUNCTION(0x18f5f0, "_SET_NPC_BODY_SIZE__FP12RS_STACKDATAi", int, _SET_NPC_BODY_SIZE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        Pointer<CCharacter> chara = GetChara(GetStackInt(args));
        if (!chara)
            return 0;
        if (argCount >= 2)
            chara->bodyRadius = GetStackFloat(arg++);
        if (argCount >= 3)
            chara->shopTalkScale = GetStackFloat(arg++);
        if (argCount >= 4)
            chara->bodySizeC = GetStackFloat(arg);
        return 1;
    }

    // _GET_NPC_BODY_SIZE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack.
    DC_FUNCTION(0x18f6b0, "_GET_NPC_BODY_SIZE__FP12RS_STACKDATAi", int, _GET_NPC_BODY_SIZE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        Pointer<CCharacter> chara = GetChara(GetStackInt(args));
        if (!chara)
            return 0;
        if (argCount >= 2)
            SetStack2(arg++, chara->bodyRadius);
        if (argCount >= 3)
            SetStack2(arg++, chara->shopTalkScale);
        if (argCount >= 4)
            SetStack2(arg, chara->bodySizeC);
        return 1;
    }

    // _NPC_PLIGHT_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::ClearPointLight.
    DC_FUNCTION(0x18f770, "_NPC_PLIGHT_INIT__FP12RS_STACKDATAi", int, _NPC_PLIGHT_INIT, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCharacter> chara = GetChara(GetStackInt(args));
        if (!chara)
            return 0;
        CCharacter_ClearPointLight(chara);
        return 1;
    }

    // _SET_NPC_PLIGHT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetPosition, GetStackFloat,
    // CCharacter::SetPointLight.
    DC_FUNCTION(0x18f7c0, "_SET_NPC_PLIGHT__FP12RS_STACKDATAi", int, _SET_NPC_PLIGHT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<SetNpcPlightFrame> setNpcPlightFrame(frame + 0x0);
        Pointer<FVector> in(frame + 0x30);
        Pointer<CCharacter> chara = GetChara(GetStackInt(args));
        if (!chara)
            return 0;
        GetPosition(args + 1, in);
        Pointer<ScriptStackData> arg = args + 4;
        for (int arg2 = 0; turn(arg2 < 5); arg2++)
            setNpcPlightFrame->args[arg2] = GetStackFloat(arg++);
        return CCharacter_SetPointLight(chara, in, setNpcPlightFrame->args[0], setNpcPlightFrame->args[1], setNpcPlightFrame->args[2], setNpcPlightFrame->args[3], setNpcPlightFrame->args[4], 128.0f);
    }

    // GetMes(int): a leaf (no calls).
    DC_FUNCTION(0x18f990, "GetMes__Fi", Pointer<ClsMes>, GetMes, (int windowNo))
    {
        if (windowNo >= 0 && windowNo < 8)
            return g_EdEventInfo->mesWin[windowNo];
        return nullptr;
    }

    // _MES_MAKE(RS_STACKDATA *, int): it calls GetStackInt, GetMes, CCamera::GetCameraMatrix, CCamera::GetPos,
    // MGSetViewMatrix, printf, ClsMes::MakeMesWin.
    DC_FUNCTION(0x18f9d0, "_MES_MAKE__FP12RS_STACKDATAi", int, _MES_MAKE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0xb0> frame;
        Pointer<FMatrix> matrix(frame + 0x60);
        Pointer<FVector> pos(frame + 0xa0);
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        Pointer<CCameraFollow> camera = edEventInfo().camera;
        if (camera)
        {
            CCamera_GetCameraMatrix(camera, matrix);
            CCamera_GetPos(edEventInfo().camera, pos);
            MGSetViewMatrix2(matrix, pos);
        }
        Pointer<ScriptStackData> arg = args + 2;
        int mesId = GetStackInt(args + 1);
        if (argCount >= 3)
            mes->number = GetStackInt(arg++);
        if (argCount >= 4)
        {
            for (int i = 0; turn(i < 4); i++)
                mes->textVars[i] = -1;
            for (int i = 4; turn(argCount >= i); i++)
            {
                int number = GetStackInt(arg++);
                AddressOf(mes, word16D0)[i] = number;
                printf("%d %d\n", i - 4, number);
            }
        }
        ClsMes_MakeMesWin(mes, mesId);
        return 1;
    }

    // _MES_CLOSE(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x18fb60, "_MES_CLOSE__FP12RS_STACKDATAi", int, _MES_CLOSE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        mes->textSpeed = mes->textSpeedNormal;
        mes->mesId = -1;
        mes->fadeIn = 0;
        return 1;
    }

    // _MES_NEXTPAGE(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::GoNextPage.
    DC_FUNCTION(0x18fbc0, "_MES_NEXTPAGE__FP12RS_STACKDATAi", int, _MES_NEXTPAGE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        ClsMes_GoNextPage(mes);
        return 1;
    }

    // _SET_MES_AUTOSET(RS_STACKDATA *, int): it calls GetStackInt, GetMes, CCamera::GetCameraMatrix, CCamera::GetPos,
    // MGSetViewMatrix, ClsMes::AutoSet, GetNPC, ClsMes::AutoSetSub.
    DC_FUNCTION(0x18fc10, "_SET_MES_AUTOSET__FP12RS_STACKDATAi", int, _SET_MES_AUTOSET, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0xb0> frame;
        Pointer<FMatrix> matrix(frame + 0x40);
        Pointer<FVector> pos(frame + 0x80);
        Pointer<int> values(frame + 0x90);
        Pointer<int> intVector(frame + 0xa0);
        Pointer<ScriptStackData> arg = args + 1;
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        Pointer<CCameraFollow> camera = edEventInfo().camera;
        if (camera)
        {
            CCamera_GetCameraMatrix(camera, matrix);
            CCamera_GetPos(edEventInfo().camera, pos);
            MGSetViewMatrix2(matrix, pos);
        }
        if (argCount == 5)
        {
            for (int i = 0; turn(i < 4); i++)
                values[i] = GetStackInt(arg++);
            ClsMes_AutoSet(mes, values);
            return 1;
        }
        if (argCount != 3)
            return 0;
        int villagerCount = GetStackInt(arg);
        int villagerCount2 = GetStackInt(arg + 1);
        Pointer<CCharacter> player;
        if (villagerCount == -1)
            player = edEventInfo().player;
        else
            player = Pointer<CCharacter>(GetNPC(villagerCount));
        Pointer<CCharacter> player2;
        if (villagerCount2 == -1)
            player2 = edEventInfo().player;
        else
            player2 = Pointer<CCharacter>(GetNPC(villagerCount2));
        ClsMes_AutoSetSub(mes, player, player2, intVector);
        ClsMes_AutoSet(mes, intVector);
        return 1;
    }

    // _SET_MES_SHIPPO(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x18fdd0, "_SET_MES_SHIPPO__FP12RS_STACKDATAi", int, _SET_MES_SHIPPO, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        Pointer<ScriptStackData> arg = args + 2;
        mes->tailOn = GetStackInt(args + 1);
        if (argCount >= 3)
            mes->tailLength = GetStackInt(arg++);
        if (argCount >= 4)
            mes->tailHalfWidth = GetStackInt(arg);
        return 1;
    }

    // _SET_MES_POS(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x18fe90, "_SET_MES_POS__FP12RS_STACKDATAi", int, _SET_MES_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        mes->anchorMode = GetStackInt(args + 1);
        return 1;
    }

    // _SET_MES_DRAWSPEED(RS_STACKDATA *, int): it calls GetStackInt, GetMes, GetStackFloat.
    DC_FUNCTION(0x18ff00, "_SET_MES_DRAWSPEED__FP12RS_STACKDATAi", int, _SET_MES_DRAWSPEED, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        mes->textSpeed = GetStackFloat(args + 1);
        return 1;
    }

    // _SET_MES_CURSOR(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x18ff70, "_SET_MES_CURSOR__FP12RS_STACKDATAi", int, _SET_MES_CURSOR, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        mes->cursorLine = GetStackInt(args + 1);
        return 1;
    }

    // _SET_MES_OKURI(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x18ffe0, "_SET_MES_OKURI__FP12RS_STACKDATAi", int, _SET_MES_OKURI, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        mes->endCursor = GetStackInt(args + 1);
        return 1;
    }

    // _SET_MES_WIN_FLAG(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_FUNCTION(0x190050, "_SET_MES_WIN_FLAG__FP12RS_STACKDATAi", int, _SET_MES_WIN_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        mes->fitToText = GetStackInt(args + 1);
        return 1;
    }

    // _ASQ_MOVE(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, CActionSeq::MoveSeq.
    DC_FUNCTION(0x194250, "_ASQ_MOVE__FP12RS_STACKDATAi", int, _ASQ_MOVE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x50> frame;
        Pointer<FVector> in(frame + 0x40);
        Pointer<ScriptStackData> arg = args + 1;
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        if (argCount == 5)
        {
            GetPosition(arg, in);
            Pointer<ScriptStackData> arg2 = arg + 3;
            arg = arg2 + 1;
            CActionSeq_MoveSeq2(actSeq, in, GetStackInt(arg2));
        }
        if (argCount == 2)
            CActionSeq_MoveSeq(actSeq, GetStackInt(arg));
        return 1;
    }

    // _ASQ_MOVE_STEP(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, GetStackFloat,
    // CActionSeq::MoveSeq.
    DC_FUNCTION(0x194330, "_ASQ_MOVE_STEP__FP12RS_STACKDATAi", int, _ASQ_MOVE_STEP, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> in(frame + 0x30);
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        GetPosition(args + 1, in);
        CActionSeq_MoveSeq3(actSeq, in, GetStackFloat(args + 4));
        return 1;
    }

    // _ASQ_ROT_REF(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, GetStackFloat,
    // CActionSeq::RotRefSeq.
    DC_FUNCTION(0x1943c0, "_ASQ_ROT_REF__FP12RS_STACKDATAi", int, _ASQ_ROT_REF, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> in(frame + 0x30);
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        GetPosition(args + 1, in);
        CActionSeq_RotRefSeq(actSeq, in, GetStackFloat(args + 4));
        return 1;
    }

    // _ASQ_ROT_ANGLE(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetStackFloat, GetWorldRot,
    // CActionSeq::RotAngleSeq.
    DC_FUNCTION(0x194450, "_ASQ_ROT_ANGLE__FP12RS_STACKDATAi", int, _ASQ_ROT_ANGLE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x50> frame;
        Pointer<FVector> worldRot(frame + 0x40);
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        worldRot->w = 0.0f;
        worldRot->z = 0.0f;
        worldRot->x = 0.0f;
        worldRot->y = GetStackFloat(args + 1);
        GetWorldRot(worldRot, worldRot);
        Float params = GetStackFloat(args + 2);
        CActionSeq_RotAngleSeq(actSeq, worldRot->y, params);
        return 1;
    }

    // _ASQ_CLEAR_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::ClearRotSeq.
    DC_FUNCTION(0x194510, "_ASQ_CLEAR_ROT__FP12RS_STACKDATAi", int, _ASQ_CLEAR_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        CActionSeq_ClearRotSeq(actSeq);
        return 1;
    }

    // _ASQ_WAIT_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::WaitRotSeq.
    DC_FUNCTION(0x194560, "_ASQ_WAIT_ROT__FP12RS_STACKDATAi", int, _ASQ_WAIT_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        CActionSeq_WaitRotSeq(actSeq);
        return 1;
    }

    // _ASQ_ROT_MOVE(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetStackFloat, CActionSeq::RotMoveSeq.
    DC_FUNCTION(0x1945b0, "_ASQ_ROT_MOVE__FP12RS_STACKDATAi", int, _ASQ_ROT_MOVE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        CActionSeq_RotMoveSeq(actSeq, GetStackFloat(args + 1));
        return 1;
    }

    // _ASQ_SET_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetRotation, GetStackFloat, GetWorldRot,
    // CActionSeq::SetRot.
    DC_FUNCTION(0x194620, "_ASQ_SET_ROT__FP12RS_STACKDATAi", int, _ASQ_SET_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x50> frame;
        Pointer<FVector> worldRot(frame + 0x40);
        Pointer<ScriptStackData> arg = args + 1;
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        if (argCount == 4)
        {
            GetRotation(arg, worldRot);
            arg += 3;
        }
        if (argCount == 2)
        {
            worldRot->z = 0.0f;
            worldRot->x = 0.0f;
            worldRot->y = GetStackFloat(arg);
            GetWorldRot(worldRot, worldRot);
        }
        CActionSeq_SetRot(actSeq, worldRot);
        return 1;
    }

    // _ASQ_DELAY_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::SetDelayRot.
    DC_FUNCTION(0x1946f0, "_ASQ_DELAY_ROT__FP12RS_STACKDATAi", int, _ASQ_DELAY_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        CActionSeq_SetDelayRot(actSeq, GetStackInt(args + 1));
        return 1;
    }

    // _ASQ_MOTION_TRG(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::MotionTrg.
    DC_FUNCTION(0x194770, "_ASQ_MOTION_TRG__FP12RS_STACKDATAi", int, _ASQ_MOTION_TRG, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        int frames = 0;
        if (argCount == 2)
            frames = GetStackInt(args + 1);
        CActionSeq_MotionTrg(actSeq, frames);
        return 1;
    }

    // asq_motion_play(int, RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetStackFloat, fptosi,
    // CActionSeq::MotionSeq.
    DC_FUNCTION(0x194810, "asq_motion_play__FiP12RS_STACKDATAi", int, asq_motion_play, (int params, Pointer<ScriptStackData> scriptStackData, int argCount))
    {
        Pointer<ScriptStackData> arg = scriptStackData + 1;
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(scriptStackData));
        if (!actSeq)
            return 0;
        Pointer<ScriptStackData> arg2 = arg + 1;
        int params2 = GetStackInt(arg);
        Float params3 = -1.0f;
        if (argCount >= 3)
            params3 = GetStackFloat(arg2++);
        int motionFlags = 0;
        if (argCount >= 4)
            motionFlags = fptosi(GetStackFloat(arg2));
        CActionSeq_MotionSeq(actSeq, params2, params, params3, motionFlags & 4);
        return 1;
    }

    // _ASQ_MOTION_PLAY(RS_STACKDATA *, int): it calls asq_motion_play.
    DC_FUNCTION(0x194920, "_ASQ_MOTION_PLAY__FP12RS_STACKDATAi", int, _ASQ_MOTION_PLAY, (Pointer<ScriptStackData> args, int argCount))
    {
        return asq_motion_play(5, args, argCount);
    }

    // _ASQ_MOTION_STOP(RS_STACKDATA *, int): it calls asq_motion_play.
    DC_FUNCTION(0x194950, "_ASQ_MOTION_STOP__FP12RS_STACKDATAi", int, _ASQ_MOTION_STOP, (Pointer<ScriptStackData> args, int argCount))
    {
        return asq_motion_play(6, args, argCount);
    }

    // _ASQ_MOTION_NEXT(RS_STACKDATA *, int): it calls asq_motion_play.
    DC_FUNCTION(0x194980, "_ASQ_MOTION_NEXT__FP12RS_STACKDATAi", int, _ASQ_MOTION_NEXT, (Pointer<ScriptStackData> args, int argCount))
    {
        return asq_motion_play(7, args, argCount);
    }

    // _ASQ_ANIME_TRG(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::AnimeTrg.
    DC_FUNCTION(0x1949b0, "_ASQ_ANIME_TRG__FP12RS_STACKDATAi", int, _ASQ_ANIME_TRG, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        int frames = 0;
        if (argCount == 2)
            frames = GetStackInt(args + 1);
        CActionSeq_AnimeTrg(actSeq, frames);
        return 1;
    }

    // _ASQ_ANIME(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::AnimeSeq.
    DC_FUNCTION(0x194a50, "_ASQ_ANIME__FP12RS_STACKDATAi", int, _ASQ_ANIME, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        int params = 1;
        int frames = 0;
        int params2 = 0;
        Pointer<ScriptStackData> arg = args + 2;
        int params3 = GetStackInt(args + 1);
        if (argCount >= 3)
            params = GetStackInt(arg++);
        if (argCount >= 4)
            frames = GetStackInt(arg++);
        if (argCount >= 5)
            params2 = GetStackInt(arg);
        CActionSeq_AnimeSeq(actSeq, params3, params, frames, params2);
        return 1;
    }

    // _ASQ_CHECK(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::CheckEnd, SetStack.
    DC_FUNCTION(0x194b70, "_ASQ_CHECK__FP12RS_STACKDATAi", int, _ASQ_CHECK, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        SetStack(args + 1, !CActionSeq_CheckEnd(actSeq));
        return 1;
    }

    // _OBJ_ANIME_INIT(RS_STACKDATA *, int): it calls GetStackInt, ClearObjAnime.
    DC_FUNCTION(0x194bf0, "_OBJ_ANIME_INIT__FP12RS_STACKDATAi", int, _OBJ_ANIME_INIT, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args;
        for (int i = 0; turn(i < argCount); i++)
            ClearObjAnime(GetStackInt(arg++));
        return 1;
    }

    // _OBJ_ANIME(RS_STACKDATA *, int): it calls GetStackInt, sceVu0CopyVector, GetStackFloat, init_obj_anime.
    DC_FUNCTION(0x194c70, "_OBJ_ANIME__FP12RS_STACKDATAi", int, _OBJ_ANIME, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<FVector> vector3(frame + 0x90);
        int animeNo = GetStackInt(args);
        int handleNo = GetStackInt(args + 1);
        int type = GetStackInt(args + 2);
        int mode = GetStackInt(args + 3);
        *vector = {0.0f, 0.0f, 0.0f, 0.0f};
        sceVu0CopyVector(vector2, vector);
        sceVu0CopyVector(vector3, vector);
        vector->x = GetStackFloat(args + 4);
        vector->y = GetStackFloat(args + 5);
        Pointer<ScriptStackData> arg = args + 7;
        vector->z = GetStackFloat(args + 6);
        if (!type)
        {
            vector->x = 180.0f * vector->x / 3.141592f;
            vector->y = 180.0f * vector->y / 3.141592f;
            vector->z = 180.0f * vector->z / 3.141592f;
        }
        if (argCount >= 10)
        {
            vector2->x = GetStackFloat(arg++);
            vector2->y = GetStackFloat(arg++);
            vector2->z = GetStackFloat(arg++);
            if (!type)
            {
                vector2->x = 180.0f * vector2->x / 3.141592f;
                vector2->y = 180.0f * vector2->y / 3.141592f;
                vector2->z = 180.0f * vector2->z / 3.141592f;
            }
        }
        if (argCount >= 13)
        {
            Pointer<ScriptStackData> arg2 = arg + 1;
            vector3->x = GetStackFloat(arg);
            vector3->y = GetStackFloat(arg2);
            vector3->z = GetStackFloat(arg2 + 1);
            if (!type)
            {
                vector3->x = 180.0f * vector3->x / 3.141592f;
                vector3->y = 180.0f * vector3->y / 3.141592f;
                vector3->z = 180.0f * vector3->z / 3.141592f;
            }
        }
        init_obj_anime(animeNo, handleNo, type, mode, vector, vector2, vector3);
        return 1;
    }

    // _SITEM_GET(RS_STACKDATA *, int): it calls GetStackInt, GetAddAttachItem, EdGetItem.
    DC_FUNCTION(0x1950f0, "_SITEM_GET__FP12RS_STACKDATAi", int, _SITEM_GET, (Pointer<ScriptStackData> args, int argCount))
    {
        int itemCount = -1;
        int side = GetStackInt(args);
        if (GetAddAttachItem(side))
            itemCount = 3;
        EdGetItem(side, 1, itemCount);
        return 1;
    }

    // _SSET_MAP_FLAG(RS_STACKDATA *, int): it calls GetStackInt, EdSetMapFlag.
    DC_FUNCTION(0x195160, "_SSET_MAP_FLAG__FP12RS_STACKDATAi", int, _SSET_MAP_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        int mapFlag = GetStackInt(args);
        EdSetMapFlag(mapFlag, !GetStackInt(args + 1));
        return 1;
    }

    // _SGET_MAP_FLAG(RS_STACKDATA *, int): it calls GetStackInt, EdGetMapFlag, SetStack.
    DC_FUNCTION(0x1951c0, "_SGET_MAP_FLAG__FP12RS_STACKDATAi", int, _SGET_MAP_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args + 1, !EdGetMapFlag(GetStackInt(args)));
        return 1;
    }

    // _SET_WORK_FLAG(RS_STACKDATA *, int): it calls GetStackInt, SetWorkFlag.
    DC_FUNCTION(0x195220, "_SET_WORK_FLAG__FP12RS_STACKDATAi", int, _SET_WORK_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        int flagNo = GetStackInt(args);
        return SetWorkFlag(flagNo, GetStackInt(args + 1));
    }

    // _GET_WORK_FLAG(RS_STACKDATA *, int): it calls GetStackInt, GetWorkFlag, SetStack.
    DC_FUNCTION(0x195280, "_GET_WORK_FLAG__FP12RS_STACKDATAi", int, _GET_WORK_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args + 1, GetWorkFlag(GetStackInt(args)));
        return 1;
    }

    // _SITEM_CHECK(RS_STACKDATA *, int): it calls GetStackInt, EdCheckItem, SetStack.
    DC_FUNCTION(0x1952d0, "_SITEM_CHECK__FP12RS_STACKDATAi", int, _SITEM_CHECK, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args + 1, EdCheckItem(GetStackInt(args)));
        return 1;
    }

    // _SITEM_CHECK_ALL(RS_STACKDATA *, int): it calls GetStackInt, PlayerAllItemCheck, SetStack.
    DC_FUNCTION(0x195320, "_SITEM_CHECK_ALL__FP12RS_STACKDATAi", int, _SITEM_CHECK_ALL, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args + 1, PlayerAllItemCheck(GetStackInt(args)));
        return 1;
    }

    // _SADD_MAXITEM(RS_STACKDATA *, int): it calls GetStackInt, EdAddMaxItem.
    DC_FUNCTION(0x195740, "_SADD_MAXITEM__FP12RS_STACKDATAi", int, _SADD_MAXITEM, (Pointer<ScriptStackData> args, int argCount))
    {
        EdAddMaxItem(GetStackInt(args));
        return 1;
    }

    // _SEQUIP_DEFAULT_WEAPON(RS_STACKDATA *, int): it calls GetStackInt, EquipDefaultWeapon.
    DC_FUNCTION(0x195b60, "_SEQUIP_DEFAULT_WEAPON__FP12RS_STACKDATAi", int, _SEQUIP_DEFAULT_WEAPON, (Pointer<ScriptStackData> args, int argCount))
    {
        EquipDefaultWeapon(GetStackInt(args));
        return 1;
    }

    // _NO_RESET_CHARA_NO(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bd440, "_NO_RESET_CHARA_NO__FP12RS_STACKDATAi", int, _NO_RESET_CHARA_NO, (Pointer<ScriptStackData> args, int argCount))
    {
        btEventInfo().noResetCharaNo = 1;
        return 1;
    }

    // _CHECK_CHR_HELP(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1bd460, "_CHECK_CHR_HELP__FP12RS_STACKDATAi", int, _CHECK_CHR_HELP, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack3(args, btEventInfo().charaHelp);
        return 1;
    }

    // _HOLD_ITEM_EVENT(RS_STACKDATA *, int): it calls GetStackInt, CDungeonEventMan::SearchItemEventHold.
    DC_FUNCTION(0x1bd490, "_HOLD_ITEM_EVENT__FP12RS_STACKDATAi", int, _HOLD_ITEM_EVENT, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        CDungeonEventMan_SearchItemEventHold(DngEventMan, stackInt);
        CDungeonEventMan_SearchItemEventHold(UraEventMan, stackInt);
        return 1;
    }

    // _STOP_BATTLE_BGM(RS_STACKDATA *, int): it calls BtBattleMusic_Stop.
    DC_FUNCTION(0x1bd4f0, "_STOP_BATTLE_BGM__FP12RS_STACKDATAi", int, _STOP_BATTLE_BGM, (Pointer<ScriptStackData> args, int argCount))
    {
        BtBattleMusic_Stop();
        return 1;
    }

    // _NO_STATUS_RECOVER(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bd520, "_NO_STATUS_RECOVER__FP12RS_STACKDATAi", int, _NO_STATUS_RECOVER, (Pointer<ScriptStackData> args, int argCount))
    {
        btEventInfo().noStatusRecover = 1;
        return 1;
    }
}
