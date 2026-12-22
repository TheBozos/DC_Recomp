// The town editor's event scripts: EdSetEventScript loads a script (its stack, its calls, its messages and the
// external functions' table) and EdEventInit resets the event message windows, loads the script and runs its first
// step. Whether a script is set, and a word EdEventInit clears (written nowhere else, read nowhere), left guest RAM
// for the native world (world.h: edEventScriptSet, edEventInitWord).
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

    // bool EdEventInit(int event, CDataAlloc2<1> *alloc, char *script): false without a script. Each of the 8 message
    // windows (0x1D3D3D0's pointers) reset: 70 x 10, nothing shown, its table (InitMesWinTbl), its 10 lines and 10
    // pairs -1, its 8 flags clear, alpha 128. The script loaded (CRunScript::reload, 0x1D4A430), the run's words
    // (0x1D3D1D0..0x1D3D61C) reset with the event, the point light and ambient saved (0x1D3D500, 0x1D3D580). With a
    // script (EdSetEventScript's): the event's simple parameters, the alloc kept (gp - 0x6DA8) and the event run; one
    // that is not running ends the event (simpleEvent set, the pad's repeat and menu mode off): false. Else true.
    DC_FUNCTION(0x1973b0, "EdEventInit__FiP14CDataAlloc2<1>Pc", int, EdEventInit, (int event2, int alloc, Pointer<char> script))
    {
        World &w = world();
        if (!script)
            return 0;
        w.edEventInitWord = 0;
        for (int i = 0; turn(i < 8); i++)
        {
            Pointer<ClsMes> mesWin = g_EdEventInfo->mesWin[i];
            if (mesWin)
            {
                mesWin->cols = 70;
                mesWin->rows = 10;
                mesWin->lineCount = 0;
                mesWin->textWidthPx = 0;
                mesWin->textHeightPx = 0;
                mesWin->fade = 0.0f;
                mesWin->fadeIn = 1;
                mesWin->textSpeed = mesWin->textSpeedNormal;
                mesWin->pageEnd = 0;
                mesWin->shownChars = 0.0f;
                mesWin->entriesDone = 0;
                mesWin->pageStart = 0;
                mesWin->pageLast = 0;
                ClsMes_InitMesWinTbl(mesWin);
                mesWin->clutDefault = mesWin->clutNow;
                mesWin->waitFrames = 0;
                mesWin->pageFrames = 0;
                mesWin->pageAutoFrames = 0;
                mesWin->mesId = -1;
                mesWin->alpha = 128;
                for (int i2 = 0; turn(i2 < 10); i2++)
                    mesWin->textVars[i2] = -1;
                for (int number = 0; turn(number < 8); number++)
                    mesWin->numbers[number] = 0;
                mesWin->number = 0;
                mesWin->numberSigned = 0;
                mesWin->numberZero = 1;
                mesWin->numberNarrow = 0;
                mesWin->extraW = -1;
                mesWin->extraH = -1;
                mesWin->cursorLine = -1;
                mesWin->cursorY = 0;
                mesWin->cursorOnly = 0;
                for (int line = 0; turn(line < 10); line++)
                {
                    mesWin->lines[line].x = -1;
                    mesWin->lines[line].y = -1;
                }
            }
        }
        CRunScript_reload(g_EdEventScript, script);
        edEventInfo().result = 0;
        edEventInfo().eventNo = event2;
        g_EdEventInfo->exitCode = 0;
        g_EdEventInfo->exclamationMark = 0;
        g_EdEventInfo->resetCamera = 0;
        edEventInfo().outsideNo = -1;
        g_EdEventInfo->drawBack = 0;
        g_EdEventInfo->screenFilter = 0;
        g_EdEventInfo->lightChanged = 0;
        g_EdEventInfo->drawShadow = 0;
        g_EdEventInfo->result = 0;
        edEventInfo().mapJumpBgmStop = 1;
        edEventInfo().mapJumpBgmPlay = 1;
        MGGetPLight(AddressOf(g_EdEventInfo, gap324[12]), AddressOf(g_EdEventInfo, gap324[76]));
        MGGetAmbient(AddressOf(g_EdEventInfo, ambientR));
        if (!w.edEventScriptSet)
            return 0;
        EdInitEventParamSimple();
        w.edEventStack = Pointer<CDataAlloc2>(alloc);
        if (EdRunEvent(event2, alloc) > 0)
        {
            w.simpleEvent = 0;
            w.edSkip = 0;
            return 1;
        }
        w.simpleEvent = 1;
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
        return 0;
    }
    DC_WAITS(0x1973b0);
    // bool EdSetEventScript(char *script, char *messages, CDataAlloc2<1> *alloc): without a script, none set: false.
    // Else set; its stack (0x40 bytes) and calls (0x180) allocated and the script loaded into the runner (0x1D4A430,
    // 0x80 and 0x200 deep); its messages (the script's own, at its + 0x14, when none are given) given to the first
    // message window (0x1D3D3D4) when there is one. The 1500 external functions (0x1D4A630) cleared and filled from
    // the table at 0x269C50 (function, number pairs, to the first null): a number already used prints 0x29B140 and
    // stops there for good; one out of range prints 0x29B160. The table set (CRunScript::ext_func), the event not
    // ended (simpleEvent): true.
    DC_FUNCTION(0x196cf0, "EdSetEventScript__FPcPcP14CDataAlloc2<1>", void, EdSetEventScript, (Pointer<int> script, Pointer<char> messages, Pointer<CDataAlloc2> alloc))
    {
        World &w = world();
        int n = messages.address;
        if (!script)
        {
            w.edEventScriptSet = 0;
            return;
        }
        w.edEventScriptSet = 1;
        Pointer<ScriptStackData> n1_Alloc(CDataAlloc2_1_Alloc(alloc, 64));
        CRunScript_load(g_EdEventScript, script, n1_Alloc, 128, CDataAlloc2_1_Alloc(alloc, 384), 512);
        if (!n)
            n = script.address + script[5];
        Pointer<ClsMes> mesWin = edEventInfo().mesWin[1];
        if (mesWin)
            ClsMes_SetBuff(mesWin, n);
        for (int i = 0; turn(i < 1500); i++)
            ext_func[i] = 0;
        int i = 0;
        do
        {
            int n2 = ext_func_info[i * 2];
            if (!n2)
            {
                CRunScript_ext_func(g_EdEventScript, ext_func, 1500);
                w.simpleEvent = 0;
                return;
            }
            int i2;
            for (i2 = 0; turn(i2 < i); i2++)
            {
                if (ext_func_info[i * 2 + 1] == ext_func_info[i2 * 2 + 1])
                {
                    printf(0x29b140 /* "same ext_func_no!!!\n" */, i2, i * 8, n2);
                    do
                    {
                    } while (turn(true));
                }
            }
            int n3 = ext_func_info[i * 2 + 1];
            if (n3 >= 0 && n3 < 1500)
                ext_func[n3] = n2;
            else
                printf(0x29b160 /* "ext func over!!" */, i2, i * 8, n2);
            i++;
        } while (turn(true));
    }

    // int _SKIP(RS_STACKDATA *args, int count): the script's skip count (its int) kept; 1.
    DC_FUNCTION(0x18bf40, "_SKIP__FP12RS_STACKDATAi", int, _SKIP, (Pointer<ScriptStackData> args, int count2))
    {
        world().edSkip = GetStackInt(args);
        return 1;
    }

    // int _CLEAR_VILLAGER_BUFF(RS_STACKDATA *args, int count): the villager buffer (0x1D1B360) set back to the
    // event script's stack (its base + 16 x its used count, the free count less it), its fill 0; 1.
    DC_FUNCTION(0x18d4b0, "_CLEAR_VILLAGER_BUFF__FP12RS_STACKDATAi", int, _CLEAR_VILLAGER_BUFF, (Pointer<ScriptStackData> args, int count2))
    {
        Pointer<CDataAlloc2> edEventStack = world().edEventStack;
        int used = edEventStack->used;
        edVillagerBuffer().base = edEventStack->base + (used << 4);
        edVillagerBuffer().size = edEventStack->size - used;
        edVillagerBuffer().used = 0;
        return 1;
    }

    // int EdInitEventParam(): the simple part (EdInitEventParamSimple), the villager buffer set back (as
    // _CLEAR_VILLAGER_BUFF) when there is an event stack, the 320 texture animations cleared and given to the
    // player's character (unless 0x1D3D220) and to each villager (its vtable's + 0xC4 first), each villager's texture
    // block deleted; the player's three animation words reset (0, 0, -1.0f). 1.
    DC_FUNCTION(0x197220, "EdInitEventParam__Fv", void, EdInitEventParam, ())
    {
        EdInitEventParamSimple();
        Pointer<CDataAlloc2> edEventStack = world().edEventStack;
        if (edEventStack)
        {
            int used = edEventStack->used;
            edVillagerBuffer().base = edEventStack->base + (used << 4);
            edVillagerBuffer().size = edEventStack->size - used;
            edVillagerBuffer().used = 0;
        }
        for (int i = 0; turn(i < 320); i++)
            CTexAnimeData_Initialize(anime_data + i * 88);
        if (!edEventInfo().playerTexAnime)
            CCharacter_InitializeTexAnime(edEventInfo().player, anime_data, 320);
        for (int villagerCount = 0; turn(villagerCount < edEventInfo().villagerCount); villagerCount++)
        {
            Pointer<CNPCharacter> villagers = edEventInfo().villagers;
            (villagers + villagerCount).as<CCharacter>()->vtable->initialize(villagers + villagerCount);
            CCharacter_InitializeTexAnime(edEventInfo().villagers + villagerCount, anime_data, 320);
            CTextureManager_DeleteTextureBlock(TexManager, edEventInfo().charaBlockBase + villagerCount);
        }
        Pointer<CCharacter> player = edEventInfo().player;
        if (!player)
            return;
        player->motionNo = 0;
        player->motionFlags = 0;
        player->motionOverride = -1.0f;
    }

    // char *get_pack_file(): the event script's active pack file (the table at 0x1D4A4D0 by the active index).
    DC_FUNCTION(0x18c2a0, "get_pack_file__Fv", int, get_pack_file, ())
    {
        return chr_file[int(world().edActiveFile)];
    }

    // void *get_buffer(): the event script's active buffer record: 0x1D1B380 for kind 1, else 0x1D1B370.
    DC_FUNCTION(0x18c2c0, "get_buffer__Fv", int, get_buffer, ())
    {
        return world().edActiveBuffer == 1 ? EdEventExBuffer.address : EdEventBuffer.address;
    }

    // int _ACTIVE_FILE_BUFFER(RS_STACKDATA *args, int count): the active file (its two ints: the index, kept to
    // 0..15, else 0) and buffer kind; 1.
    DC_FUNCTION(0x18c2f0, "_ACTIVE_FILE_BUFFER__FP12RS_STACKDATAi", int, _ACTIVE_FILE_BUFFER, (Pointer<ScriptStackData> args, int count2))
    {
        World &w = world();
        w.edActiveFile = GetStackInt(args);
        w.edActiveBuffer = GetStackInt(args + 1);
        int edActiveFile = w.edActiveFile;
        if (edActiveFile < 0)
        {
            w.edActiveFile = 0;
            return 1;
        }
        if (edActiveFile < 16)
            return 1;
        w.edActiveFile = 0;
        return 1;
    }

    // int EdInitEventParamSimple(): the event state cleared: the cameras' and the event's words (-1, -1.0f, 0), the
    // active file and buffer, 16 slots' flags (0, 1, 1, 1, 0, 0), 266 action sequences' two words, ten action
    // sequences (CActionSeq::Initialize over the 266), the two sprite tables (32 x 4), texture blocks 45..49
    // deleted, the 32 object handles (0x1D3D620, 0x700 bytes), the character at 0x1D48FB0, the sprites while there
    // are (InitSprite), the object animations (ClearObjAnime(-1)); 1.
    DC_FUNCTION(0x196f00, "EdInitEventParamSimple__Fv", void, EdInitEventParamSimple, ())
    {
        World &w = world();
        edEventInfo().nextEvent = -1;
        edEventInfo().fadeoutEvent = -1;
        edEventInfo().interiorNo = -1;
        edEventInfo().projection = -1.0f;
        edEventInfo().result = 0;
        w.edEventFieldShown = 0;
        w.edScriptMenu = 0;
        currentDir().firstChar = 0;
        w.edActiveFile = 0;
        w.edActiveBuffer = 0;
        w.edFollowChara = nullptr;
        w.edCamRefChara = nullptr;
        w.edCamRefObject = 0;
        w.edCamPosObject = 0;
        syncCameraRefOffset().x = 0.0f;
        syncCameraRefOffset().y = 0.0f;
        syncCameraRefOffset().z = 0.0f;
        edEventInfo().npcCollision = 0;
        edEventInfo().npcDraw = 1;
        edEventInfo().npcDrawShadow = 1;
        edEventInfo().npcFootSound = 1;
        edEventInfo().npcStop = 0;
        for (int i = 0; turn(i < 16); i++)
        {
            g_EdEventInfo->npcCollisionOf[i] = 0;
            g_EdEventInfo->npcDrawOf[i] = 1;
            g_EdEventInfo->npcDrawShadowOf[i] = 1;
            g_EdEventInfo->npcFootSoundOf[i] = 1;
            g_EdEventInfo->npcStopOf[i] = 0;
            g_EdEventInfo->npcDrawBefore[i] = 0;
        }
        for (int i = 0; turn(i < 266); i++)
        {
            asq_table[i * 8] = 0;
            asq_table[i * 8 + 3] = 0;
        }
        for (int i = 0; turn(i < 10); i++)
            CActionSeq_Initialize(g_ActSeq + i * 208, asq_table, 266);
        CSpriteTable_Initialize(SpriteTable, sprite_table, 32, 4);
        CSpriteTable_ClearPointer(SpriteTable);
        CSpriteTable_Initialize(SpriteTableBack, sprite_table, 32, 4);
        CSpriteTable_ClearPointer(SpriteTableBack);
        for (int i = 45; turn(i < 50); i++)
            CTextureManager_DeleteTextureBlock(TexManager, i);
        memset(ObjHandle, 0, 1792);
        w.edEventDebugCamera = 0;
        w.edEventPaused = 0;
        for (int itemFrame = 0; turn(itemFrame <= 0); itemFrame++)
            g_EdEventInfo->itemFrames[itemFrame] = nullptr;
        CCharacter_Initialize(SceneData);
        for (int i = 0; turn(i < 16); i++)
        {
            Pointer<EdSprite> sprite = GetSprite(i);
            if (!sprite)
                break;
            InitSprite(sprite);
        }
        ClearObjAnime(-1);
        edEventInfo().windW = -1.0f;
        edEventInfo().soundOffCount = 0;
    }

    // int _GET_DUNGEON_FLOOR(RS_STACKDATA *ret, int count): the dungeon floor onto the script's stack; 1.
    DC_FUNCTION(0x18c0c0, "_GET_DUNGEON_FLOOR__FP12RS_STACKDATAi", int, _GET_DUNGEON_FLOOR, (Pointer<ScriptStackData> ret, int count2))
    {
        SetStack(ret, world().dungeonFloor);
        return 1;
    }

    // int _GET_OLD_MAPNO(RS_STACKDATA *ret, int count): the map main ran before this one (mainOldMap) plus 1 onto
    // the script's stack (SetStack); 1.
    DC_FUNCTION(0x18c060, "_GET_OLD_MAPNO__FP12RS_STACKDATAi", int, _GET_OLD_MAPNO, (Pointer<ScriptStackData> ret, int count2))
    {
        SetStack(ret, world().mainOldMap + 1);
        return 1;
    }

    // int _WORLD_MAP(RS_STACKDATA *ret, int count): when its argument is a script variable (its first word 3) the
    // world map opened: the variable's address (+ 4) kept for the pick (edWorldMapResult: EdEventMode writes the
    // map's number + 1 there when it closes) and the event menu's kind 7; 1. Otherwise 0.
    DC_FUNCTION(0x18bf00, "_WORLD_MAP__FP12RS_STACKDATAi", int, _WORLD_MAP, (Pointer<ScriptStackData> ret, int count2))
    {
        World &w = world();
        if (ret->type != 3)
            return 0;
        w.edWorldMapResult = Pointer<ScriptStackData>(ret->value);
        w.edScriptMenu = 7;
        return 1;
    }

    // int _DRAW_THUNDER(RS_STACKDATA *args, int count): the town editor's thunder drawn or not by the argument
    // (GetStackInt: edThunder, which MainDraw reads); 1.
    DC_FUNCTION(0x1934d0, "_DRAW_THUNDER__FP12RS_STACKDATAi", int, _DRAW_THUNDER, (Pointer<ScriptStackData> args, int count2))
    {
        world().edThunder = GetStackInt(args);
        return 1;
    }

    // int _SYNC_CAMERA_POS_OBJ(RS_STACKDATA *args, int count): the camera's place follows the object handle of the
    // argument (GetStackInt, GetObjHandle: edCamPosObject, which EdEventMode reads); 1.
    DC_FUNCTION(0x192b20, "_SYNC_CAMERA_POS_OBJ__FP12RS_STACKDATAi", int, _SYNC_CAMERA_POS_OBJ, (Pointer<ScriptStackData> args, int count2))
    {
        world().edCamPosObject = GetObjHandle(GetStackInt(args));
        return 1;
    }

    // int _RELEASE_CAMERA_POS_OBJ(RS_STACKDATA *args, int count): edCamPosObject cleared; 1.
    DC_FUNCTION(0x192b60, "_RELEASE_CAMERA_POS_OBJ__FP12RS_STACKDATAi", int, _RELEASE_CAMERA_POS_OBJ, (Pointer<ScriptStackData> args, int count2))
    {
        world().edCamPosObject = 0;
        return 1;
    }

    // int _SYNC_CAMERA_REF_CHARA(RS_STACKDATA *args, int count): the camera looks at the character of the argument
    // (GetChara: edCamRefChara); with 4 arguments the offset (0x1D3EF80..88) from the next three floats, else 0; 1.
    DC_FUNCTION(0x192980, "_SYNC_CAMERA_REF_CHARA__FP12RS_STACKDATAi", int, _SYNC_CAMERA_REF_CHARA, (Pointer<ScriptStackData> args, int count2))
    {
        world().edCamRefChara = GetChara(GetStackInt(args));
        if (count2 == 4)
        {
            syncCameraRefOffset().x = GetStackFloat(args + 1);
            syncCameraRefOffset().y = GetStackFloat(args + 2);
            syncCameraRefOffset().z = GetStackFloat(args + 3);
            return 1;
        }
        syncCameraRefOffset().x = 0.0f;
        syncCameraRefOffset().y = 0.0f;
        syncCameraRefOffset().z = 0.0f;
        return 1;
    }

    // int _RELEASE_CAMERA_REF_CHARA(RS_STACKDATA *args, int count): edCamRefChara cleared; 1.
    DC_FUNCTION(0x192a40, "_RELEASE_CAMERA_REF_CHARA__FP12RS_STACKDATAi", int, _RELEASE_CAMERA_REF_CHARA, (Pointer<ScriptStackData> args, int count2))
    {
        world().edCamRefChara = nullptr;
        return 1;
    }

    // int _SYNC_CAMERA_REF_OBJ(RS_STACKDATA *args, int count): the camera looks at the object handle of the argument
    // (GetObjHandle: edCamRefObject); with 4 arguments the offset (0x1D3EF80..88) from the next three floats, else 0;
    // 1.
    DC_FUNCTION(0x192a50, "_SYNC_CAMERA_REF_OBJ__FP12RS_STACKDATAi", int, _SYNC_CAMERA_REF_OBJ, (Pointer<ScriptStackData> args, int count2))
    {
        world().edCamRefObject = GetObjHandle(GetStackInt(args));
        if (count2 == 4)
        {
            syncCameraRefOffset().x = GetStackFloat(args + 1);
            syncCameraRefOffset().y = GetStackFloat(args + 2);
            syncCameraRefOffset().z = GetStackFloat(args + 3);
            return 1;
        }
        syncCameraRefOffset().x = 0.0f;
        syncCameraRefOffset().y = 0.0f;
        syncCameraRefOffset().z = 0.0f;
        return 1;
    }

    // int _RELEASE_CAMERA_REF_OBJ(RS_STACKDATA *args, int count): edCamRefObject cleared; 1.
    DC_FUNCTION(0x192b10, "_RELEASE_CAMERA_REF_OBJ__FP12RS_STACKDATAi", int, _RELEASE_CAMERA_REF_OBJ, (Pointer<ScriptStackData> args, int count2))
    {
        world().edCamRefObject = 0;
        return 1;
    }

    // int _GOTO_USE_ITEM(RS_STACKDATA *args, int count): when the first argument is a record (kind 3) it is kept
    // (edUseItemRecord: EdEventMode writes the item there), the other arguments are the items to choose from (-1
    // ended: EdUseItemInit, EdSetUseItem) and the menu asked for is 5 (edScriptMenu); 1, else 0.
    DC_FUNCTION(0x18bdf0, "_GOTO_USE_ITEM__FP12RS_STACKDATAi", int, _GOTO_USE_ITEM, (Pointer<ScriptStackData> args, int count2))
    {
        Frame<0xc0> frame;
        Pointer<GotoUseItemScriptFrame> gotoUseItemScriptFrame(frame + 0x0);
        World &w = world();
        if (args->type != 3)
            return 0;
        w.edUseItemRecord = Pointer<ScriptStackData>(args->value);
        Pointer<ScriptStackData> arg = args + 1;
        int item;
        for (item = 0; turn(item < count2 - 1); item++)
            gotoUseItemScriptFrame->items[item] = GetStackInt(arg++);
        gotoUseItemScriptFrame->items[item] = -1;
        EdUseItemInit();
        EdSetUseItem(AddressOf(gotoUseItemScriptFrame, items[0]));
        w.edScriptMenu = 5;
        return 1;
    }

    // int _GOTO_CHANGE_ESA(RS_STACKDATA *args, int count): as _GOTO_USE_ITEM with the baits' list (0x269AE0, 32
    // words) and menu 9; 1, else 0.
    DC_FUNCTION(0x18c1c0, "_GOTO_CHANGE_ESA__FP12RS_STACKDATAi", int, _GOTO_CHANGE_ESA, (Pointer<ScriptStackData> args, int count2))
    {
        Frame<0x90> frame;
        Pointer<int> value(frame + 0x10);
        World &w = world();
        if (args->type != 3)
            return 0;
        w.edUseItemRecord = Pointer<ScriptStackData>(args->value);
        int i = 0x269ae0;
        int i2 = value.address;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
            if (i3 <= 0)
            {
                EdUseItemInit();
                EdSetUseItem(value);
                w.edScriptMenu = 9;
                return 1;
            }
        } while (turn(true));
    }

    // int _NAME_REGISTRY(RS_STACKDATA *, int): the name entry for the stack's number, the town menu 6.
DC_FUNCTION(0x18bec0, "_NAME_REGISTRY__FP12RS_STACKDATAi", int, _NAME_REGISTRY, (Pointer<ScriptStackData> args, int argCount))
    {
        EdSetNameRegChara(GetStackInt(args));
        world().edScriptMenu = 6;
        return 1;
    }

    // int _GOTO_FP_CHANGE(RS_STACKDATA *, int): the town menu 8 (the FP exchange).
    DC_FUNCTION(0x18c180, "_GOTO_FP_CHANGE__FP12RS_STACKDATAi", int, _GOTO_FP_CHANGE, (Pointer<ScriptStackData> args, int argCount))
    {
        world().edScriptMenu = 8;
        return 1;
    }

    // int _GOTO_FISH_RANKING(RS_STACKDATA *, int): the town menu 10 (the fishing ranking).
    DC_FUNCTION(0x18c1a0, "_GOTO_FISH_RANKING__FP12RS_STACKDATAi", int, _GOTO_FISH_RANKING, (Pointer<ScriptStackData> args, int argCount))
    {
        world().edScriptMenu = 10;
        return 1;
    }

    // int _SET_CAMERA(RS_STACKDATA *, int): the town camera from the stack (its place, target, character).
    DC_FUNCTION(0x191a50, "_SET_CAMERA__FP12RS_STACKDATAi", int, _SET_CAMERA, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<FVector> in(frame + 0x40);
        Pointer<FVector> in2(frame + 0x50);
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        GetPosition(args, in);
        GetPosition(args + 3, in2);
        Float speed2 = GetStackFloat(args + 6);
        world().edFollowChara = nullptr;
        CCameraFollow_FollowOff(camera2);
        CCamera_SetNextPos(camera2, 0, in->x, in->y, in->z);
        CCamera_SetNextRef(camera2, 0, in2->x, in2->y, in2->z);
        CCamera_SetSpeed(camera2, speed2);
        if (speed2 <= 1.0f)
        {
            CCamera_SetPos(camera2, in);
            CCamera_SetRef(camera2, in2);
            camera2.as<CCamera>()->vtable->step(camera2, -1);
        }
        return 1;
    }

    // int _SET_CAMERA_POS(RS_STACKDATA *, int): the town camera's place from the stack.
    DC_FUNCTION(0x191b80, "_SET_CAMERA_POS__FP12RS_STACKDATAi", int, _SET_CAMERA_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> in(frame + 0x30);
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        world().edFollowChara = nullptr;
        CCameraFollow_FollowOff(camera2);
        GetPosition(args, in);
        CCamera_SetNextPos(camera2, 0, in->x, in->y, in->z);
        return 1;
    }

    // int _SET_CAMERA_REF(RS_STACKDATA *, int): the town camera's target from the stack.
    DC_FUNCTION(0x191c90, "_SET_CAMERA_REF__FP12RS_STACKDATAi", int, _SET_CAMERA_REF, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> in(frame + 0x30);
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        world().edFollowChara = nullptr;
        CCameraFollow_FollowOff(camera2);
        GetPosition(args, in);
        CCamera_SetNextRef(camera2, 0, in->x, in->y, in->z);
        return 1;
    }

    // int _SET_FOLLOW_CAMERA(RS_STACKDATA *, int): the follow camera on a character (edFollowChara), its angle, height
    // and distance from the stack.
    DC_FUNCTION(0x191e00, "_SET_FOLLOW_CAMERA__FP12RS_STACKDATAi", int, _SET_FOLLOW_CAMERA, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x80> frame;
        Pointer<SetFollowCameraFrame> setFollowCameraFrame(frame + 0x0);
        Pointer<FVector> in(frame + 0x60);
        Pointer<FVector> worldRot(frame + 0x70);
        World &w = world();
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        Pointer<ScriptStackData> arg;
        if (args->type)
        {
            GetPosition(args, in);
            arg = args + 3;
            w.edFollowChara = nullptr;
        }
        else
        {
            arg = args + 1;
            int villagerCount = GetStackInt(args);
            if (villagerCount == -1)
                w.edFollowChara = edEventInfo().player;
            else
                w.edFollowChara = Pointer<CCharacter>(GetNPC(villagerCount));
            Pointer<CCharacter> edFollowChara = w.edFollowChara;
            if (edFollowChara)
                edFollowChara->vtable->getPositionPtr(edFollowChara, in);
        }
        for (int arg2 = 0; turn(arg2 < 4); arg2++)
            setFollowCameraFrame->args[arg2] = GetStackFloat(arg++);
        setFollowCameraFrame->rot.y = setFollowCameraFrame->args[2];
        GetWorldRot(worldRot, worldRot);
        CCameraFollow_FollowOn(camera2);
        CCameraFollow_SetFollow(camera2, in->x, in->y, in->z);
        CCameraFollow_SetHeight(camera2, setFollowCameraFrame->args[0]);
        CCameraFollow_SetDistance(camera2, setFollowCameraFrame->args[1]);
        CCameraFollow_SetAngle(camera2, worldRot->y);
        CCameraFollow_SetAngleSoon(camera2, worldRot->y);
        Float args2 = setFollowCameraFrame->args[3];
        CCamera_SetSpeed(camera2, args2);
        if (args2 <= 1.0f)
            camera2.as<CCamera>()->vtable->step(camera2, -1);
        CCameraFollow_FollowOn(camera2);
        return 1;
    }

    // int _CAMERA_STEP(RS_STACKDATA *, int): the town camera's step speed from the stack.
    DC_FUNCTION(0x192140, "_CAMERA_STEP__FP12RS_STACKDATAi", int, _CAMERA_STEP, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<FVector> out(frame + 0x20);
        World &w = world();
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 1;
        Pointer<CCharacter> edFollowChara = w.edFollowChara;
        if (edFollowChara)
        {
            edFollowChara->vtable->getPositionPtr(edFollowChara, out);
            CCameraFollow_SetFollow(camera2, out->x, out->y + 0.8f * w.edFollowChara->shopTalkScale, out->z);
        }
        return 1;
    }

    // int _CHECK_PLACE(RS_STACKDATA *, int): the script's CHECK_PLACE: inside a house or not.
    DC_FUNCTION(0x1907d0, "_CHECK_PLACE__FP12RS_STACKDATAi", int, _CHECK_PLACE, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args, world().edInterior);
        return 1;
    }

    // int _SET_OUT_BGM_NO(RS_STACKDATA *, int): the script's SET_OUT_BGM_NO: the music before going in kept.
    DC_FUNCTION(0x195e30, "_SET_OUT_BGM_NO__FP12RS_STACKDATAi", int, _SET_OUT_BGM_NO, (Pointer<ScriptStackData> args, int argCount))
    {
        world().edBeforeInBgm = GetStackInt(args);
        return 1;
    }

    // int _GET_OUT_BGM_NO(RS_STACKDATA *, int): the script's GET_OUT_BGM_NO.
    DC_FUNCTION(0x195e60, "_GET_OUT_BGM_NO__FP12RS_STACKDATAi", int, _GET_OUT_BGM_NO, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args, world().edBeforeInBgm);
        return 1;
    }

    // int _LOAD_BGM(RS_STACKDATA *, int): the script's LOAD_BGM.
    DC_FUNCTION(0x195c70, "_LOAD_BGM__FP12RS_STACKDATAi", int, _LOAD_BGM, (Pointer<ScriptStackData> args, int argCount))
    {
        StartReadBG();
        int no = GetStackInt(args);
        return SndBgmLoadBG(no, world().readBuffer, 0);
    }

    // int _LOAD_SOUND_SET(RS_STACKDATA *, int): the script's LOAD_SOUND_SET.
    DC_FUNCTION(0x195bd0, "_LOAD_SOUND_SET__FP12RS_STACKDATAi", int, _LOAD_SOUND_SET, (Pointer<ScriptStackData> args, int argCount))
    {
        StartReadBG();
        int sndSetBgNo = GetStackInt(args);
        return SndSoundLoadBG(sndSetBgNo, world().readBuffer, 0);
    }

    // int _LOAD_VOICE_SET(RS_STACKDATA *, int): the script's LOAD_VOICE_SET.
    DC_FUNCTION(0x195c20, "_LOAD_VOICE_SET__FP12RS_STACKDATAi", int, _LOAD_VOICE_SET, (Pointer<ScriptStackData> args, int argCount))
    {
        StartReadBG();
        int sndVoiceBgNo = GetStackInt(args);
        return SndVoiceLoadBG(sndVoiceBgNo, world().readBuffer, 0);
    }

    // int _LOAD_SPECIAL_SE(RS_STACKDATA *, int): the script's LOAD_SPECIAL_SE.
    DC_FUNCTION(0x196230, "_LOAD_SPECIAL_SE__FP12RS_STACKDATAi", int, _LOAD_SPECIAL_SE, (Pointer<ScriptStackData> args, int argCount))
    {
        StartReadBG();
        int sndSPSeBgNo = GetStackInt(args);
        SndSPSeLoadBG(sndSPSeBgNo, world().readBuffer, 0);
        return 1;
    }

    // int _LOAD_ITEM_FILE(RS_STACKDATA *, int): the script's LOAD_ITEM_FILE.
    DC_FUNCTION(0x18da50, "_LOAD_ITEM_FILE__FP12RS_STACKDATAi", int, _LOAD_ITEM_FILE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x130> frame;
        Pointer<LoadItemFileScriptFrame> loadItemFileScriptFrame(frame + 0x0);
        Pointer<FileSize> fileSize(frame + 0x12c);
        EdGetItemFile(GetStackInt(args), AddressOf(loadItemFileScriptFrame, mdsPath[0]), AddressOf(loadItemFileScriptFrame, imgPath[0]));
        if (!loadItemFileScriptFrame->mdsPath[0] || !loadItemFileScriptFrame->imgPath[0])
            return 0;
        StartReadBG();
        int readBuffer = world().readBuffer;
        LoadFileBG(AddressOf(loadItemFileScriptFrame, imgPath[0]), readBuffer, fileSize);
        LoadFileBG(AddressOf(loadItemFileScriptFrame, mdsPath[0]), readBuffer + (((((fileSize->size >> 6) + 1) << 6) >> 4) << 4), fileSize);
        return 1;
    }

    // int _GET_OBJ_POS(RS_STACKDATA *, int): the town script's GET_OBJ_POS: an object's position.
    DC_FUNCTION(0x190f50, "_GET_OBJ_POS__FP12RS_STACKDATAi", int, _GET_OBJ_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> out(frame + 0x30);
        int objHandle = GetObjHandle(GetStackInt(args));
        if (!objHandle)
            return 0;
        if (argCount < 4)
            return 0;
        get_obj_pos(objHandle, out);
        SetStack2(args + 1, out->x);
        SetStack2(args + 2, out->y);
        SetStack2(args + 3, out->z);
        return 1;
    }

    // _INITIALIZE(RS_STACKDATA *, int): it calls EdInitEventParam.
    DC_FUNCTION(0x18bd70, "_INITIALIZE__FP12RS_STACKDATAi", int, _INITIALIZE, (Pointer<ScriptStackData> args, int argCount))
    {
        EdInitEventParam();
        return 1;
    }

    // _EXIT_CODE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18bda0, "_EXIT_CODE__FP12RS_STACKDATAi", int, _EXIT_CODE, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().exitCode = GetStackInt(args);
        return 1;
    }

    // _DRAW_EXCLAMATION_MARK(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18bdd0, "_DRAW_EXCLAMATION_MARK__FP12RS_STACKDATAi", int, _DRAW_EXCLAMATION_MARK, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().exclamationMark = 1;
        return 1;
    }

    // _GOTO_OUTSIDE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18bf70, "_GOTO_OUTSIDE__FP12RS_STACKDATAi", int, _GOTO_OUTSIDE, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().outsideNo = GetStackInt(args);
        edEventInfo().result = 7;
        return 1;
    }

    // _FINISH(RS_STACKDATA *, int): it calls EdEventAllClear.
    DC_FUNCTION(0x18bfb0, "_FINISH__FP12RS_STACKDATAi", int, _FINISH, (Pointer<ScriptStackData> args, int argCount))
    {
        EdEventAllClear();
        return 1;
    }

    // _MAP_JUMP(RS_STACKDATA *, int): it calls GetStackInt, MapJump.
    DC_FUNCTION(0x18bfe0, "_MAP_JUMP__FP12RS_STACKDATAi", int, _MAP_JUMP, (Pointer<ScriptStackData> args, int argCount))
    {
        int nextMapNo = GetStackInt(args) - 1;
        int startEventNo = -1;
        if (argCount >= 2)
            startEventNo = GetStackInt(args + 1);
        MapJump(nextMapNo, startEventNo);
        edEventInfo().result = 8;
        return 1;
    }

    // _SET_DUNGEON_FLOOR(RS_STACKDATA *, int): it calls GetStackInt, BtSetMapJumpFloor.
    DC_FUNCTION(0x18c090, "_SET_DUNGEON_FLOOR__FP12RS_STACKDATAi", int, _SET_DUNGEON_FLOOR, (Pointer<ScriptStackData> args, int argCount))
    {
        BtSetMapJumpFloor(GetStackInt(args));
        return 1;
    }

    // _FADEOUT_TO_EVENT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18c0f0, "_FADEOUT_TO_EVENT__FP12RS_STACKDATAi", int, _FADEOUT_TO_EVENT, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().fadeoutEvent = GetStackInt(args);
        return 1;
    }

    // _MAP_JUMP_BGM_STOP(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18c120, "_MAP_JUMP_BGM_STOP__FP12RS_STACKDATAi", int, _MAP_JUMP_BGM_STOP, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().mapJumpBgmStop = GetStackInt(args);
        return 1;
    }

    // _MAP_JUMP_BGM_PLAY(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18c150, "_MAP_JUMP_BGM_PLAY__FP12RS_STACKDATAi", int, _MAP_JUMP_BGM_PLAY, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().mapJumpBgmPlay = GetStackInt(args);
        return 1;
    }

    // _SET_CURRENT_DIR(RS_STACKDATA *, int): it calls GetStackString, strcpy.
    DC_FUNCTION(0x18c250, "_SET_CURRENT_DIR__FP12RS_STACKDATAi", int, _SET_CURRENT_DIR, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackString(args);
        if (!n)
            return 0;
        strcpy(g_CurrentDir_3, n);
        return 1;
    }

    // _LOAD_IN_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetVillagerInfo, GetStackString,
    // EdLoadVillager, memcpy, GetPosition, GetStackFloat and others.
    DC_FUNCTION(0x18cd60, "_LOAD_IN_VILLAGER__FP12RS_STACKDATAi", int, _LOAD_IN_VILLAGER, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x80> frame;
        Pointer<FVector> in(frame + 0x60);
        Pointer<FVector> worldRot(frame + 0x70);
        int villagerCount = GetStackInt(args);
        Pointer<CNPCharacter> nPC(GetNPC(villagerCount));
        if (!nPC)
            return 0;
        Pointer<int> villagerInfo = GetVillagerInfo(GetStackInt(args + 1));
        int n = GetStackString(args + 2);
        if (!n)
            return 0;
        nPC->textureGroup = villagerCount + 54;
        EdLoadVillager(n, nPC, EdVillagerBuffer);
        if (!villagerInfo)
        {
            nPC->partsNo = -1;
            nPC->talkInfo = -1;
        }
        else
        {
            memcpy(EdVillagerInfo + villagerCount * 144, villagerInfo, 144);
            nPC->partsNo = villagerInfo[18];
            nPC->talkInfo = villagerInfo[17];
        }
        nPC->shown = 1;
        nPC->on = 1;
        nPC->homeReady = 1;
        nPC->talkVariants = 1;
        nPC->fade = 128.0f;
        copyBytes(in, 0x269b60, 32);
        if (argCount >= 4)
        {
            GetPosition(args + 3, in);
            worldRot->y = GetStackFloat(args + 6);
            worldRot->z = 0.0f;
            worldRot->x = 0.0f;
            GetWorldRot(worldRot, worldRot);
        }
        nPC->vtable->setPositionPtr(nPC, in);
        nPC->vtable->setRotationPtr(nPC, worldRot);
        nPC->motionNo = 0;
        nPC->motionFlags = 0;
        nPC->motionOverride = -1.0f;
        return 1;
    }

    // _LOAD_OUT_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetVillagerInfo, GetStackString,
    // EdLoadVillager, GetPosition, GetStackFloat, GetWorldRot.
    DC_FUNCTION(0x18cf60, "_LOAD_OUT_VILLAGER__FP12RS_STACKDATAi", int, _LOAD_OUT_VILLAGER, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x80> frame;
        Pointer<FVector> in(frame + 0x60);
        Pointer<FVector> worldRot(frame + 0x70);
        int villagerCount = GetStackInt(args);
        Pointer<CNPCharacter> nPC(GetNPC(villagerCount));
        if (!nPC)
            return 0;
        Pointer<int> villagerInfo = GetVillagerInfo(GetStackInt(args + 1));
        int n = GetStackString(args + 2);
        if (!n)
            return 0;
        nPC->textureGroup = villagerCount + 54;
        EdLoadVillager(n, nPC, EdVillagerBuffer);
        nPC->partsNo = -1;
        nPC->talkInfo = -1;
        if (villagerInfo)
            villagerInfo[17] = -1;
        nPC->shown = 1;
        nPC->on = 1;
        nPC->homeReady = 1;
        nPC->talkVariants = 0;
        nPC->fade = 128.0f;
        copyBytes(in, 0x269b80, 32);
        if (argCount >= 4)
        {
            GetPosition(args + 3, in);
            worldRot->y = GetStackFloat(args + 6);
            worldRot->z = 0.0f;
            worldRot->x = 0.0f;
            GetWorldRot(worldRot, worldRot);
        }
        nPC->vtable->setPositionPtr(nPC, in);
        nPC->vtable->setRotationPtr(nPC, worldRot);
        nPC->motionNo = 0;
        nPC->motionFlags = 0;
        nPC->motionOverride = -1.0f;
        return 1;
    }

    // _LOAD_VILLAGER(RS_STACKDATA *, int): it calls EdSelectVillager, EdInitVilager, EdInitVilagerPosition.
    DC_FUNCTION(0x18d120, "_LOAD_VILLAGER__FP12RS_STACKDATAi", int, _LOAD_VILLAGER, (Pointer<ScriptStackData> args, int argCount))
    {
        edVillagerBuffer().used = 0;
        EdSelectVillager(EdVillagerInfo, edEventInfo().nowTime, world().editMapList);
        EdInitVilager(EdVillagerInfo, edEventInfo().ground, 0);
        EdInitVilagerPosition(EdVillager, EdVillagerInfo, edEventInfo().ground, 0);
        return 1;
    }

    // _CHECK_IN_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, EdCheckVillagerIn, SetStack.
    DC_FUNCTION(0x18d1a0, "_CHECK_IN_VILLAGER__FP12RS_STACKDATAi", int, _CHECK_IN_VILLAGER, (Pointer<ScriptStackData> args, int argCount))
    {
        int chosen = GetStackInt(args);
        SetStack(args + 1, EdCheckVillagerIn(chosen, edEventInfo().villagerInfo + chosen * 36));
        return 1;
    }

    // _APPEAR_VILLAGER_ON(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOn.
    DC_FUNCTION(0x18d210, "_APPEAR_VILLAGER_ON__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_ON, (Pointer<ScriptStackData> args, int argCount))
    {
        EdVillagerAppearOn(GetStackInt(args), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_OFF(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOff.
    DC_FUNCTION(0x18d250, "_APPEAR_VILLAGER_OFF__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_OFF, (Pointer<ScriptStackData> args, int argCount))
    {
        EdVillagerAppearOff(GetStackInt(args), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_OUT(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOut.
    DC_FUNCTION(0x18d290, "_APPEAR_VILLAGER_OUT__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_OUT, (Pointer<ScriptStackData> args, int argCount))
    {
        EdVillagerAppearOut(GetStackInt(args), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_IN(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearIn.
    DC_FUNCTION(0x18d2d0, "_APPEAR_VILLAGER_IN__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_IN, (Pointer<ScriptStackData> args, int argCount))
    {
        EdVillagerAppearIn(GetStackInt(args), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_MOVE(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearMove.
    DC_FUNCTION(0x18d310, "_APPEAR_VILLAGER_MOVE__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_MOVE, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        EdVillagerAppearMove(n, GetStackInt(args + 1), 1);
        return 1;
    }

    // _DELETE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, CTextureManager::DeleteTextureBlock.
    DC_FUNCTION(0x18d370, "_DELETE_CHARA__FP12RS_STACKDATAi", int, _DELETE_CHARA, (Pointer<ScriptStackData> args, int argCount))
    {
        int villagerCount = GetStackInt(args);
        Pointer<CNPCharacter> nPC(GetNPC(villagerCount));
        if (!nPC)
            return 0;
        CTextureManager_DeleteTextureBlock(TexManager, nPC->textureGroup);
        nPC->vtable->initialize(nPC);
        g_EdEventInfo->npcDrawOf[villagerCount] = 0;
        g_EdEventInfo->npcDrawShadowOf[villagerCount] = 0;
        return 1;
    }

    // _INIT_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_FUNCTION(0x18d420, "_INIT_CHARA__FP12RS_STACKDATAi", int, _INIT_CHARA, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args;
        for (int i = 0; turn(i < argCount); i++)
        {
            Pointer<CNPCharacter> nPC(GetNPC(GetStackInt(arg++)));
            if (nPC)
                nPC->vtable->initialize(nPC);
        }
        return 1;
    }

    // _CLEAR_EVENT_BUFF(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18d4f0, "_CLEAR_EVENT_BUFF__FP12RS_STACKDATAi", int, _CLEAR_EVENT_BUFF, (Pointer<ScriptStackData> args, int argCount))
    {
        int used = edVillagerBuffer().used;
        edEventBuffer().base = edVillagerBuffer().base + (used << 4);
        edEventBuffer().size = edVillagerBuffer().size - used;
        edEventBuffer().used = 0;
        return 1;
    }

    // _CLEAR_EVENT_EXBUFF(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18d540, "_CLEAR_EVENT_EXBUFF__FP12RS_STACKDATAi", int, _CLEAR_EVENT_EXBUFF, (Pointer<ScriptStackData> args, int argCount))
    {
        int used = edEventBuffer().used;
        edEventExBuffer().base = edEventBuffer().base + (used << 4);
        edEventExBuffer().size = edEventBuffer().size - used;
        edEventExBuffer().used = 0;
        return 1;
    }

    // _LOAD_SCENE(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetStackString, get_pack_file, get_buffer,
    // GetStackFloat.
    DC_FUNCTION(0x18d590, "_LOAD_SCENE__FP12RS_STACKDATAi", int, _LOAD_SCENE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCharacter> scene = GetScene(GetStackInt(args));
        if (!scene)
            return 0;
        int n = GetStackString(args + 1);
        if (!n)
            return 0;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int _buffer = get_buffer();
        int _buffer2 = get_buffer();
        scene->vtable->loadPackData(scene, _pack_file, n, _buffer, _buffer2);
        scene->motionCamera = DmmyCamera.as<CCamera>();
        if (argCount >= 3)
            scene->motionOverride = GetStackFloat(args + 2);
        return 1;
    }

    // _SYNC_SCENE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetStackString, GetNPC,
    // CFrame::SearchFrame, CFrame::SetReference.
    DC_FUNCTION(0x18d6a0, "_SYNC_SCENE_CHARA__FP12RS_STACKDATAi", int, _SYNC_SCENE_CHARA, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCharacter> scene = GetScene(GetStackInt(args));
        if (!scene)
            return 0;
        int n = GetStackString(args + 1);
        int villagerCount = GetStackInt(args + 2);
        Pointer<CCharacter> player = edEventInfo().player;
        if (villagerCount >= 0)
            player = Pointer<CCharacter>(GetNPC(villagerCount));
        if (!player)
            return 0;
        Pointer<CFrame> rootFrame = scene->rootFrame;
        if (!rootFrame)
            return 0;
        Pointer<CFrame> frame2 = CFrame_SearchFrame(rootFrame, n);
        if (!frame2)
            return 0;
        Pointer<CFrame> rootFrame2 = player->rootFrame;
        if (!rootFrame2)
            return 0;
        CFrame_SetReference(rootFrame2, frame2);
        Pointer<CFrame> partFrame = player->partFrame;
        if (partFrame)
            CFrame_SetReference(partFrame, frame2);
        return 1;
    }

    // _SYNC_SCENE_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, GetScene, CCameraFollow::FollowOff.
    DC_FUNCTION(0x18d7d0, "_SYNC_SCENE_CAMERA__FP12RS_STACKDATAi", int, _SYNC_SCENE_CAMERA, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCharacter> scene = GetScene(GetStackInt(args));
        if (!scene)
            return 0;
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (camera2)
        {
            CCameraFollow_FollowOff(camera2);
            scene->motionCamera = edEventInfo().camera.as<CCamera>();
        }
        return 1;
    }

    // _RELEASE_SCENE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, CFrame::DeleteReference.
    DC_FUNCTION(0x18d850, "_RELEASE_SCENE_CHARA__FP12RS_STACKDATAi", int, _RELEASE_SCENE_CHARA, (Pointer<ScriptStackData> args, int argCount))
    {
        int villagerCount = GetStackInt(args);
        Pointer<CCharacter> player = edEventInfo().player;
        if (villagerCount >= 0)
            player = Pointer<CCharacter>(GetNPC(villagerCount));
        if (!player)
            return 0;
        Pointer<CFrame> rootFrame = player->rootFrame;
        if (rootFrame)
            CFrame_DeleteReference(rootFrame);
        Pointer<CFrame> partFrame = player->partFrame;
        if (partFrame)
            CFrame_DeleteReference(partFrame);
        return 1;
    }

    // _RELEASE_SCENE_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, GetScene.
    DC_FUNCTION(0x18d8e0, "_RELEASE_SCENE_CAMERA__FP12RS_STACKDATAi", int, _RELEASE_SCENE_CAMERA, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCharacter> scene = GetScene(GetStackInt(args));
        if (!scene)
            return 0;
        scene->motionCamera = DmmyCamera.as<CCamera>();
        return 1;
    }

    // _SET_SCENE_POS(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetPosition.
    DC_FUNCTION(0x18d930, "_SET_SCENE_POS__FP12RS_STACKDATAi", int, _SET_SCENE_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> in(frame + 0x30);
        Pointer<CCharacter> scene = GetScene(GetStackInt(args));
        if (!scene)
            return 0;
        GetPosition(args + 1, in);
        scene->vtable->setPositionPtr(scene, in);
        return 1;
    }

    // _SET_SCENE_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetRotation.
    DC_FUNCTION(0x18d9c0, "_SET_SCENE_ROT__FP12RS_STACKDATAi", int, _SET_SCENE_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> out(frame + 0x30);
        Pointer<CCharacter> scene = GetScene(GetStackInt(args));
        if (!scene)
            return 0;
        GetRotation(args + 1, out);
        scene->vtable->setRotationPtr(scene, out);
        return 1;
    }

    // _LOAD_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetReadBGFile, get_buffer, CDataAlloc2_1_::Alloc, memcpy,
    // CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX, LoadMDSFile.
    DC_FUNCTION(0x18db10, "_LOAD_ITEM__FP12RS_STACKDATAi", int, _LOAD_ITEM, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x70> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x50);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x5c);
        int itemFrame = GetStackInt(args);
        if (itemFrame < 0 || itemFrame > 0)
            return 0;
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        if (!readBGFile)
            return 0;
        int size = readBGFile->size;
        int data = readBGFile->data;
        int n1_Alloc = CDataAlloc2_1_Alloc(get_buffer(), (size >> 4) + 1);
        memcpy(n1_Alloc, data, size);
        textureFileEntry->slot = 40;
        textureFileEntry->value = 0;
        textureFileEntry->name = n1_Alloc;
        textureFileEntry2->name = 0;
        CTextureManager_DeleteTextureBlock(TexManager, 40);
        CTextureManager_LoadTextureBlockEX(TexManager, 40, textureFileEntry);
        Pointer<ReadBGRequest> readBGFile2 = GetReadBGFile(1);
        if (!readBGFile2)
            return 0;
        int _buffer = get_buffer();
        g_EdEventInfo->itemFrames[itemFrame] = LoadMDSFile2(readBGFile2->data, _buffer, 0, 0, 0).as<CFrame>();
        if (!g_EdEventInfo->itemFrames[itemFrame])
            return 0;
        return 1;
    }

    // _SYNC_CHARA_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, CFrame::SearchFrame,
    // GetItemFrame, CFrame::SetReference.
    DC_FUNCTION(0x18dc80, "_SYNC_CHARA_ITEM__FP12RS_STACKDATAi", int, _SYNC_CHARA_ITEM, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCharacter> chara2 = GetChara(GetStackInt(args));
        Pointer<uint8_t> bytes(GetStackString(args + 1));
        Pointer<CFrame> frame2(nullptr);
        if (bytes && *bytes)
            frame2 = CFrame_SearchFrame(chara2->rootFrame, bytes);
        if (!frame2)
            frame2 = chara2->rootFrame;
        Pointer<CFrame> itemFrame = GetItemFrame(GetStackInt(args + 2));
        if (!itemFrame)
            return 0;
        CFrame_SetReference(itemFrame, frame2);
        return 1;
    }

    // _RELEASE_CHARA_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetItemFrame, CFrame::DeleteReference.
    DC_FUNCTION(0x18dd60, "_RELEASE_CHARA_ITEM__FP12RS_STACKDATAi", int, _RELEASE_CHARA_ITEM, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CFrame> itemFrame = GetItemFrame(GetStackInt(args));
        if (!itemFrame)
            return 1;
        CFrame_DeleteReference(itemFrame);
        return 1;
    }

    // _DELETE_ITEM(RS_STACKDATA *, int): it calls GetStackInt, DeleteItemFrame, CTextureManager::DeleteTextureBlock.
    DC_FUNCTION(0x18ddb0, "_DELETE_ITEM__FP12RS_STACKDATAi", int, _DELETE_ITEM, (Pointer<ScriptStackData> args, int argCount))
    {
        DeleteItemFrame(GetStackInt(args));
        CTextureManager_DeleteTextureBlock(TexManager, 40);
        return 1;
    }

    // _SYNC_CHARA_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, CFrame::SearchFrame,
    // CFrame::SetReference.
    DC_FUNCTION(0x18de00, "_SYNC_CHARA_CHARA__FP12RS_STACKDATAi", int, _SYNC_CHARA_CHARA, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCharacter> chara2 = GetChara(GetStackInt(args));
        if (!chara2)
            return 0;
        Pointer<uint8_t> bytes(GetStackString(args + 1));
        if (!bytes)
            return 0;
        Pointer<CFrame> frame2;
        if (*bytes)
            frame2 = CFrame_SearchFrame(chara2->rootFrame, bytes);
        else
            frame2 = chara2->rootFrame;
        if (!frame2)
            return 0;
        Pointer<CCharacter> chara3 = GetChara(GetStackInt(args + 2));
        if (!chara3)
            return 0;
        Pointer<CFrame> rootFrame = chara3->rootFrame;
        if (!rootFrame)
            return 0;
        CFrame_SetReference(rootFrame, frame2);
        Pointer<CFrame> partFrame = chara3->partFrame;
        if (partFrame)
            CFrame_SetReference(partFrame, frame2);
        return 1;
    }

    // _RELEASE_CHARA_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CFrame::DeleteReference.
    DC_FUNCTION(0x18df30, "_RELEASE_CHARA_CHARA__FP12RS_STACKDATAi", int, _RELEASE_CHARA_CHARA, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCharacter> chara2 = GetChara(GetStackInt(args));
        if (!chara2)
            return 0;
        Pointer<CFrame> rootFrame = chara2->rootFrame;
        if (rootFrame)
            CFrame_DeleteReference(rootFrame);
        Pointer<CFrame> partFrame = chara2->partFrame;
        if (partFrame)
            CFrame_DeleteReference(partFrame);
        return 1;
    }

    // _GET_CHARA_POS(RS_STACKDATA *, int): it calls SetPosition.
    DC_FUNCTION(0x18dfb0, "_GET_CHARA_POS__FP12RS_STACKDATAi", int, _GET_CHARA_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<FVector> in(frame + 0x20);
        if (argCount < 3)
            return 0;
        Pointer<CCharacter> player = edEventInfo().player;
        player->vtable->getPositionPtr(player, in);
        SetPosition(args, in);
        return 1;
    }

    // _GET_CHARA_TALK_POS(RS_STACKDATA *, int): it calls GetScrPosFromChar, SetStack.
    DC_FUNCTION(0x18e020, "_GET_CHARA_TALK_POS__FP12RS_STACKDATAi", int, _GET_CHARA_TALK_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<GetCharaTalkPosScriptFrame> getCharaTalkPosScriptFrame(frame + 0x0);
        if (argCount < 2)
            return 0;
        GetScrPosFromChar(edEventInfo().player, AddressOf(getCharaTalkPosScriptFrame, screenPos));
        SetStack(args, getCharaTalkPosScriptFrame->screenPos.x);
        SetStack(args + 1, getCharaTalkPosScriptFrame->screenPos.y);
        return 1;
    }

    // _SET_CHARA_POS(RS_STACKDATA *, int): it calls GetPosition.
    DC_FUNCTION(0x18e0a0, "_SET_CHARA_POS__FP12RS_STACKDATAi", int, _SET_CHARA_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x20> frame;
        Pointer<FVector> in(frame + 0x10);
        GetPosition(args, in);
        Pointer<CCharacter> player = edEventInfo().player;
        player->vtable->setPositionPtr(player, in);
        return 1;
    }

    // _SET_CHARA_ROT(RS_STACKDATA *, int): it calls GetRotation, GetStackFloat, GetWorldRot.
    DC_FUNCTION(0x18e0f0, "_SET_CHARA_ROT__FP12RS_STACKDATAi", int, _SET_CHARA_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> worldRot(frame + 0x30);
        Pointer<ScriptStackData> arg = args;
        if (argCount == 3)
        {
            GetRotation(args, worldRot);
            arg += 3;
        }
        if (argCount == 1)
        {
            worldRot->z = 0.0f;
            worldRot->x = 0.0f;
            worldRot->y = GetStackFloat(arg);
            GetWorldRot(worldRot, worldRot);
        }
        Pointer<CCharacter> player = edEventInfo().player;
        player->vtable->setRotationPtr(player, worldRot);
        return 1;
    }

    // _GET_CHARA_ROT(RS_STACKDATA *, int): it calls SetRotation.
    DC_FUNCTION(0x18e190, "_GET_CHARA_ROT__FP12RS_STACKDATAi", int, _GET_CHARA_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<FVector> rotation(frame + 0x20);
        if (argCount < 3)
            return 0;
        Pointer<CCharacter> player = edEventInfo().player;
        player->vtable->getRotationPtr(player, rotation);
        SetRotation(args, rotation);
        return 1;
    }

    // _TURN_CHARA(RS_STACKDATA *, int): it calls GetPosition, GetStackFloat, turn_chara.
    DC_FUNCTION(0x18e200, "_TURN_CHARA__FP12RS_STACKDATAi", int, _TURN_CHARA, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<FVector> in(frame + 0x20);
        GetPosition(args, in);
        Float f = GetStackFloat(args + 3);
        turn_chara(edEventInfo().player, in, f);
        return 1;
    }

    // _GET_NPC_TALK_POS(RS_STACKDATA *, int): it calls GetStackInt, _GET_CHARA_TALK_POS, GetScrPosFromChar, SetStack.
    DC_FUNCTION(0x18e260, "_GET_NPC_TALK_POS__FP12RS_STACKDATAi", int, _GET_NPC_TALK_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<GetNpcTalkPosScriptFrame> getNpcTalkPosScriptFrame(frame + 0x0);
        if (argCount < 2)
            return 0;
        int villagerCount = GetStackInt(args);
        if (villagerCount == -1)
            return _GET_CHARA_TALK_POS(args + 1, argCount - 1);
        if (villagerCount < 0 || villagerCount >= edEventInfo().villagerCount)
            return 0;
        int n = villagerCount * 33;
        GetScrPosFromChar(edEventInfo().villagers.address + n * 160, AddressOf(getNpcTalkPosScriptFrame, screenPos));
        SetStack(args + 1, getNpcTalkPosScriptFrame->screenPos.x);
        SetStack(args + 2, getNpcTalkPosScriptFrame->screenPos.y);
        return 1;
    }

    // _GET_NPC_POS(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack, SetPosition.
    DC_FUNCTION(0x18e350, "_GET_NPC_POS__FP12RS_STACKDATAi", int, _GET_NPC_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> in(frame + 0x30);
        if (argCount < 4)
            return 0;
        Pointer<CCharacter> chara2 = GetChara(GetStackInt(args));
        if (!chara2)
            return 0;
        chara2->vtable->getPositionPtr(chara2, in);
        Pointer<CFrame> rootFrame = chara2->rootFrame;
        if (!rootFrame || !rootFrame->parent)
        {
            SetPosition(args + 1, in);
            return 1;
        }
        SetStack2(args + 1, in->x);
        SetStack2(args + 2, in->y);
        SetStack2(args + 3, in->z);
        return 1;
    }

    // _SET_NPC_POS(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat, GetPosition.
    DC_FUNCTION(0x18e450, "_SET_NPC_POS__FP12RS_STACKDATAi", int, _SET_NPC_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> in(frame + 0x30);
        Pointer<CCharacter> chara2 = GetChara(GetStackInt(args));
        if (!chara2)
            return 0;
        Pointer<CFrame> rootFrame = chara2->rootFrame;
        if (!rootFrame || !rootFrame->parent)
        {
            GetPosition(args + 1, in);
            chara2->vtable->setPositionPtr(chara2, in);
            return 1;
        }
        in->x = GetStackFloat(args + 1);
        in->y = GetStackFloat(args + 2);
        in->z = GetStackFloat(args + 3);
        in->w = 1.0f;
        chara2->vtable->setPositionPtr(chara2, in);
        return 1;
    }

    // _SET_NPC_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat, GetRotation, GetWorldRot.
    DC_FUNCTION(0x18e550, "_SET_NPC_ROT__FP12RS_STACKDATAi", int, _SET_NPC_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<FVector> worldRot(frame + 0x50);
        Pointer<ScriptStackData> arg = args + 1;
        Pointer<CCharacter> chara2 = GetChara(GetStackInt(args));
        if (!chara2)
            return 0;
        Pointer<CFrame> parent(nullptr);
        Pointer<CFrame> rootFrame = chara2->rootFrame;
        if (rootFrame)
            parent = rootFrame->parent;
        if (argCount == 4)
        {
            if (parent)
            {
                worldRot->x = GetStackFloat(arg++);
                worldRot->y = GetStackFloat(arg++);
                worldRot->z = GetStackFloat(arg++);
            }
            else
            {
                GetRotation(arg, worldRot);
                arg += 3;
            }
        }
        if (argCount == 2)
        {
            worldRot->z = 0.0f;
            worldRot->x = 0.0f;
            worldRot->y = GetStackFloat(arg);
            if (!parent)
                GetWorldRot(worldRot, worldRot);
        }
        chara2->vtable->setRotationPtr(chara2, worldRot);
        return 1;
    }

    // _GET_NPC_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack, SetRotation.
    DC_FUNCTION(0x18e6a0, "_GET_NPC_ROT__FP12RS_STACKDATAi", int, _GET_NPC_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> rotation(frame + 0x30);
        if (argCount < 4)
            return 0;
        Pointer<CCharacter> chara2 = GetChara(GetStackInt(args));
        if (!chara2)
            return 0;
        chara2->vtable->getRotationPtr(chara2, rotation);
        Pointer<CFrame> rootFrame = chara2->rootFrame;
        if (!rootFrame || !rootFrame->parent)
        {
            SetRotation(args + 1, rotation);
            return 1;
        }
        SetStack2(args + 1, rotation->x);
        SetStack2(args + 2, rotation->y);
        SetStack2(args + 3, rotation->z);
        return 1;
    }

    // _SET_NPC_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat.
    DC_FUNCTION(0x18e7a0, "_SET_NPC_SCALE__FP12RS_STACKDATAi", int, _SET_NPC_SCALE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CNPCharacter> chara2 = GetChara(GetStackInt(args)).as<CNPCharacter>();
        if (!chara2)
            return 0;
        Float f = GetStackFloat(args + 1);
        if (argCount == 2)
            chara2->vtable->setScaleXyz(chara2, f, f, f);
        else
        {
            Float f2 = GetStackFloat(args + 2);
            Float f3 = GetStackFloat(args + 3);
            chara2->vtable->setScaleXyz(chara2, f, f2, f3);
        }
        return 1;
    }

    // _GET_NPC_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack.
    DC_FUNCTION(0x18e880, "_GET_NPC_SCALE__FP12RS_STACKDATAi", int, _GET_NPC_SCALE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        Pointer<CCharacter> chara2 = GetChara(GetStackInt(args));
        if (!chara2)
            return 0;
        chara2->vtable->getScale(chara2, vector);
        SetStack2(args + 1, vector->x);
        SetStack2(args + 2, vector->y);
        SetStack2(args + 3, vector->z);
        return 1;
    }

    // _NPC_POS_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18e920, "_NPC_POS_INIT__FP12RS_STACKDATAi", int, _NPC_POS_INIT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<ScriptStackData> arg = args;
        copyBytes(vector, 0x269ba0, 16);
        for (int i = 0; turn(i < argCount); i++)
        {
            Pointer<CCharacter> chara2 = GetChara(GetStackInt(arg++));
            if (chara2)
            {
                chara2->vtable->setPositionPtr(chara2, vector);
                chara2->vtable->setRotationPtr(chara2, vector);
            }
        }
        return 1;
    }

    // _CHECK_MES_COMPLETE(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_FUNCTION(0x1900c0, "_CHECK_MES_COMPLETE__FP12RS_STACKDATAi", int, _CHECK_MES_COMPLETE, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount < 2)
            return 0;
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        SetStack(args + 1, ClsMes_State(mes) == 3);
        return 1;
    }

    // _CHECK_MES_WAIT(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_FUNCTION(0x190150, "_CHECK_MES_WAIT__FP12RS_STACKDATAi", int, _CHECK_MES_WAIT, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount < 2)
            return 0;
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        SetStack(args + 1, ClsMes_State(mes) == 5);
        return 1;
    }

    // _CHECK_MES(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_FUNCTION(0x1901e0, "_CHECK_MES__FP12RS_STACKDATAi", int, _CHECK_MES, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount < 2)
            return 0;
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        SetStack(args + 1, !ClsMes_State(mes));
        return 1;
    }

    // _SET_MES_FUKIDASHI(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::SetMesFukidashi.
    DC_FUNCTION(0x190270, "_SET_MES_FUKIDASHI__FP12RS_STACKDATAi", int, _SET_MES_FUKIDASHI, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ClsMes> mes = GetMes(GetStackInt(args));
        if (!mes)
            return 0;
        ClsMes_SetMesFukidashi(mes, GetStackInt(args + 1));
        return 1;
    }

    // _ITEM_GET_MES(RS_STACKDATA *, int): it calls GetStackInt, GetAddAttachItem, ItemGetMes.
    DC_FUNCTION(0x1902f0, "_ITEM_GET_MES__FP12RS_STACKDATAi", int, _ITEM_GET_MES, (Pointer<ScriptStackData> args, int argCount))
    {
        int item = GetStackInt(args);
        int btItemCount = -1;
        if (GetAddAttachItem(item))
            btItemCount = 3;
        if (argCount == 2)
            btItemCount = GetStackInt(args + 1);
        ItemGetMes(item, btItemCount, 40, 1);
        return 1;
    }

    // _INIT_SYS_MES(RS_STACKDATA *, int): it calls ClearSystemMes.
    DC_FUNCTION(0x190390, "_INIT_SYS_MES__FP12RS_STACKDATAi", int, _INIT_SYS_MES, (Pointer<ScriptStackData> args, int argCount))
    {
        ClearSystemMes();
        return 1;
    }

    // _SKILL_GET_MES(RS_STACKDATA *, int): it calls GetStackInt, TecGetMes.
    DC_FUNCTION(0x1903c0, "_SKILL_GET_MES__FP12RS_STACKDATAi", int, _SKILL_GET_MES, (Pointer<ScriptStackData> args, int argCount))
    {
        TecGetMes(GetStackInt(args), 40);
        return 1;
    }

    // _ADD_MAXITEM_MES(RS_STACKDATA *, int): it calls GetStackInt, EdAddMaxItem, MaxUpMes.
    DC_FUNCTION(0x190400, "_ADD_MAXITEM_MES__FP12RS_STACKDATAi", int, _ADD_MAXITEM_MES, (Pointer<ScriptStackData> args, int argCount))
    {
        int edAddMaxItem = GetStackInt(args);
        if (edAddMaxItem < 0)
            edAddMaxItem = EdAddMaxItem(0);
        MaxUpMes(edAddMaxItem, 40);
        return 1;
    }

    // _CHECK_COMPLETE_PARTS(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::CheckComplete, SetStack.
    DC_FUNCTION(0x190450, "_CHECK_COMPLETE_PARTS__FP12RS_STACKDATAi", int, _CHECK_COMPLETE_PARTS, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount < 2)
            return 0;
        SetStack(args + 1, CEditPartsInfo_CheckComplete(g_EditPartsInfo, GetStackInt(args)));
        return 1;
    }

    // _GET_EDIT_PARTS_POS(RS_STACKDATA *, int): it calls GetStackInt, CEditGround::GetPartsObject,
    // CMapParts::GetPosition, SetStack.
    DC_FUNCTION(0x1904c0, "_GET_EDIT_PARTS_POS__FP12RS_STACKDATAi", int, _GET_EDIT_PARTS_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<FVector> out(frame + 0x40);
        Pointer<FVector> xyz(frame + 0x50);
        int id = GetStackInt(args);
        Pointer<CMapParts> partsObject(CEditGround_GetPartsObject(edEventInfo().ground, id));
        if (!partsObject)
            return 0;
        if (argCount < 4)
            return 0;
        CMapParts_GetPosition(partsObject, out);
        partsObject->vtable->getRotationPtr(partsObject, xyz);
        SetStack2(args + 1, out->x);
        SetStack2(args + 2, out->y);
        SetStack2(args + 3, out->z);
        if (argCount == 7)
        {
            SetStack2(args + 4, xyz->x);
            SetStack2(args + 5, xyz->y);
            SetStack2(args + 6, xyz->z);
        }
        return 1;
    }

    // _GET_NOW_TIME(RS_STACKDATA *, int): it calls EdGetTime, SetStack.
    DC_FUNCTION(0x1905f0, "_GET_NOW_TIME__FP12RS_STACKDATAi", int, _GET_NOW_TIME, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args, EdGetTime(edEventInfo().nowTime));
        return 1;
    }

    // _SET_CLOCK(RS_STACKDATA *, int): it calls GetStackFloat, EdSetClock.
    DC_FUNCTION(0x190640, "_SET_CLOCK__FP12RS_STACKDATAi", int, _SET_CLOCK, (Pointer<ScriptStackData> args, int argCount))
    {
        EdSetClock(GetStackFloat(args));
        return 1;
    }

    // _GET_CLOCK(RS_STACKDATA *, int): it calls EdGetClock, SetStack.
    DC_FUNCTION(0x190670, "_GET_CLOCK__FP12RS_STACKDATAi", int, _GET_CLOCK, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack2(args, EdGetClock());
        return 1;
    }

    // _SGET_CMP_EVENT(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::GetCompEvent, SetStack.
    DC_FUNCTION(0x1906b0, "_SGET_CMP_EVENT__FP12RS_STACKDATAi", int, _SGET_CMP_EVENT, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args + 1, CEditPartsInfo_GetCompEvent(g_EditPartsInfo, GetStackInt(args)));
        return 1;
    }

    // _SSET_CMP_EVENT(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::SetCompEvent.
    DC_FUNCTION(0x190710, "_SSET_CMP_EVENT__FP12RS_STACKDATAi", int, _SSET_CMP_EVENT, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        CEditPartsInfo_SetCompEvent(g_EditPartsInfo, n, GetStackInt(args + 1));
        return 1;
    }

    // _SCHECK_REQUEST(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::GetRequest, SetStack.
    DC_FUNCTION(0x190770, "_SCHECK_REQUEST__FP12RS_STACKDATAi", int, _SCHECK_REQUEST, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args + 1, CEditPartsInfo_GetRequest(g_EditPartsInfo, GetStackInt(args)));
        return 1;
    }

    // _CHECK_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, EdCheckVillager, SetStack.
    DC_FUNCTION(0x190800, "_CHECK_VILLAGER__FP12RS_STACKDATAi", int, _CHECK_VILLAGER, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        SetStack(args + 1, EdCheckVillager(n, edEventInfo().villagerInfo + n * 36, edEventInfo().ground));
        return 1;
    }

    // _DELETE_ROBO_PARTS(RS_STACKDATA *, int): it calls EdDeleteE05RoboParts.
    DC_FUNCTION(0x190870, "_DELETE_ROBO_PARTS__FP12RS_STACKDATAi", int, _DELETE_ROBO_PARTS, (Pointer<ScriptStackData> args, int argCount))
    {
        EdDeleteE05RoboParts();
        return 1;
    }

    // _HOBJ_FIXPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_FUNCTION(0x1908a0, "_HOBJ_FIXPARTS__FP12RS_STACKDATAi", int, _HOBJ_FIXPARTS, (Pointer<ScriptStackData> args, int argCount))
    {
        if (!edEventInfo().fixParts)
            return 1;
        if (edEventInfo().fixPartsCount <= 0)
            return 1;
        int n = GetStackInt(args);
        int fixPartsCount = GetStackInt(args + 1);
        if (fixPartsCount < 0 || fixPartsCount >= edEventInfo().fixPartsCount)
            return 0;
        int n2 = GetStackString(args + 2);
        int n3 = fixPartsCount * 7;
        int setObjHandle = SetObjHandle2(n, edEventInfo().fixParts + n3 * 96, n2);
        int flag = 1;
        if (!setObjHandle)
            flag = 0;
        return flag;
    }

    // _HOBJ_EDITPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_FUNCTION(0x1909a0, "_HOBJ_EDITPARTS__FP12RS_STACKDATAi", int, _HOBJ_EDITPARTS, (Pointer<ScriptStackData> args, int argCount))
    {
        if (!edEventInfo().editParts)
            return 1;
        if (edEventInfo().editPartsCount <= 0)
            return 1;
        int n = GetStackInt(args);
        int editPartsCount = GetStackInt(args + 1);
        if (editPartsCount < 0 || editPartsCount >= edEventInfo().editPartsCount)
            return 0;
        int n2 = GetStackString(args + 2);
        int n3 = editPartsCount * 7;
        int setObjHandle = SetObjHandle2(n, edEventInfo().editParts + n3 * 96, n2);
        int flag = 1;
        if (!setObjHandle)
            flag = 0;
        return flag;
    }

    // _HOBJ_INTERIORPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_FUNCTION(0x190aa0, "_HOBJ_INTERIORPARTS__FP12RS_STACKDATAi", int, _HOBJ_INTERIORPARTS, (Pointer<ScriptStackData> args, int argCount))
    {
        if (!edEventInfo().interiorParts)
            return 1;
        if (edEventInfo().interiorPartsCount <= 0)
            return 1;
        int n = GetStackInt(args);
        int interiorPartsCount = GetStackInt(args + 1);
        if (interiorPartsCount < 0 || interiorPartsCount >= edEventInfo().interiorPartsCount)
            return 0;
        int n2 = GetStackString(args + 2);
        int n3 = interiorPartsCount * 7;
        int setObjHandle = SetObjHandle2(n, edEventInfo().interiorParts + n3 * 96, n2);
        int flag = 1;
        if (!setObjHandle)
            flag = 0;
        return flag;
    }

    // _HOBJ_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, SetObjHandle.
    DC_FUNCTION(0x190ba0, "_HOBJ_CHARA__FP12RS_STACKDATAi", int, _HOBJ_CHARA, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        Pointer<CCharacter> chara2 = GetChara(GetStackInt(args + 1));
        if (!chara2)
            return 0;
        int setObjHandle = SetObjHandle3(n, chara2, GetStackString(args + 2));
        int flag = 1;
        if (!setObjHandle)
            flag = 0;
        return flag;
    }

    // _HOBJ_BT_HOBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, memset, GetObjHDL.
    DC_FUNCTION(0x190c40, "_HOBJ_BT_HOBJ__FP12RS_STACKDATAi", int, _HOBJ_BT_HOBJ, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = argCount;
        Pointer<ScriptStackData> arg = args + 1;
        Pointer<ObjectHandle> objHandle(GetObjHandle(GetStackInt(args)));
        if (!objHandle)
            return 0;
        memset(objHandle, 0, 56);
        if (n >= 13)
            n = 12;
        for (int frame2 = 0; turn(frame2 < n - 1); frame2++)
        {
            Pointer<BtObjHandle> objHDL = GetObjHDL(GetStackInt(arg++));
            if (!objHDL)
                return 0;
            if (objHDL->kind == 1)
            {
                if (n >= 3)
                    return 0;
                objHandle->character = objHDL->npc.as<CCharacter>();
            }
            if (!objHDL->kind)
                objHandle->frames[frame2] = objHDL->frame;
        }
        return 1;
    }

    // _HOBJ_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetItemFrame, SetObjHandle.
    DC_FUNCTION(0x190d70, "_HOBJ_ITEM__FP12RS_STACKDATAi", int, _HOBJ_ITEM, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        Pointer<CFrame> itemFrame = GetItemFrame(GetStackInt(args + 1));
        if (!itemFrame)
            return 0;
        int setObjHandle = SetObjHandle(n, itemFrame);
        int flag = 1;
        if (!setObjHandle)
            flag = 0;
        return flag;
    }

    // _OBJ_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, obj_draw.
    DC_FUNCTION(0x190df0, "_OBJ_DRAW__FP12RS_STACKDATAi", int, _OBJ_DRAW, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int shown = GetStackInt(args);
        for (int i = 0; turn(i < argCount - 1); i++)
        {
            int objHandle = GetObjHandle(GetStackInt(arg++));
            if (objHandle)
                obj_draw(objHandle, shown);
        }
        return 1;
    }

    // _SET_OBJ_POS(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, set_obj_pos.
    DC_FUNCTION(0x190ea0, "_SET_OBJ_POS__FP12RS_STACKDATAi", int, _SET_OBJ_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        int objHandle = GetObjHandle(GetStackInt(args));
        if (!objHandle)
            return 0;
        vector->x = GetStackFloat(args + 1);
        vector->y = GetStackFloat(args + 2);
        vector->z = GetStackFloat(args + 3);
        vector->w = 1.0f;
        set_obj_pos(objHandle, vector);
        return 1;
    }

    // _SET_OBJ_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, AngleLimit, set_obj_rot.
    DC_FUNCTION(0x191010, "_SET_OBJ_ROT__FP12RS_STACKDATAi", int, _SET_OBJ_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int objHandle = GetObjHandle(GetStackInt(args));
        if (!objHandle)
            return 0;
        vector->x = AngleLimit(GetStackFloat(args + 1));
        vector->y = AngleLimit(GetStackFloat(args + 2));
        vector->z = AngleLimit(GetStackFloat(args + 3));
        vector->w = 0.0f;
        set_obj_rot(objHandle, vector);
        return 1;
    }

    // _GET_OBJ_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, get_obj_rot, SetStack.
    DC_FUNCTION(0x1910e0, "_GET_OBJ_ROT__FP12RS_STACKDATAi", int, _GET_OBJ_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> xyz(frame + 0x30);
        int objHandle = GetObjHandle(GetStackInt(args));
        if (!objHandle)
            return 0;
        if (argCount < 4)
            return 0;
        get_obj_rot(objHandle, xyz);
        SetStack2(args + 1, xyz->x);
        SetStack2(args + 2, xyz->y);
        SetStack2(args + 3, xyz->z);
        return 1;
    }

    // _SET_OBJ_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, set_obj_scale.
    DC_FUNCTION(0x1911a0, "_SET_OBJ_SCALE__FP12RS_STACKDATAi", int, _SET_OBJ_SCALE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        int objHandle = GetObjHandle(GetStackInt(args));
        if (!objHandle)
            return 0;
        vector->x = GetStackFloat(args + 1);
        vector->y = GetStackFloat(args + 2);
        vector->z = GetStackFloat(args + 3);
        vector->w = 0.0f;
        set_obj_scale(objHandle, vector);
        return 1;
    }

    // _GET_OBJ_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, get_obj_scale, SetStack.
    DC_FUNCTION(0x191240, "_GET_OBJ_SCALE__FP12RS_STACKDATAi", int, _GET_OBJ_SCALE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> out(frame + 0x30);
        int objHandle = GetObjHandle(GetStackInt(args));
        if (!objHandle)
            return 0;
        if (argCount < 4)
            return 0;
        get_obj_scale(objHandle, out);
        SetStack2(args + 1, out->x);
        SetStack2(args + 2, out->y);
        SetStack2(args + 3, out->z);
        return 1;
    }

    // _SYNC_OBJ_OBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, sync_obj_obj.
    DC_FUNCTION(0x191300, "_SYNC_OBJ_OBJ__FP12RS_STACKDATAi", int, _SYNC_OBJ_OBJ, (Pointer<ScriptStackData> args, int argCount))
    {
        int objHandle = GetObjHandle(GetStackInt(args));
        if (!objHandle)
            return 0;
        int objHandle2 = GetObjHandle(GetStackInt(args + 1));
        if (!objHandle2)
            return 0;
        sync_obj_obj(objHandle, objHandle2);
        return 1;
    }

    // _RELEASE_OBJ_OBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, release_obj_obj.
    DC_FUNCTION(0x1913a0, "_RELEASE_OBJ_OBJ__FP12RS_STACKDATAi", int, _RELEASE_OBJ_OBJ, (Pointer<ScriptStackData> args, int argCount))
    {
        int objHandle = GetObjHandle(GetStackInt(args));
        if (!objHandle)
            return 0;
        release_obj_obj(objHandle);
        return 1;
    }

    // _SET_OBJ_FOG(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, CFrameAttr::CFrameAttr, set_attr_obj.
    DC_FUNCTION(0x1913f0, "_SET_OBJ_FOG__FP12RS_STACKDATAi", int, _SET_OBJ_FOG, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x90> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x30);
        int objHandle = GetObjHandle(GetStackInt(args));
        if (!objHandle)
            return 0;
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = GetStackInt(args + 1);
        set_attr_obj(objHandle, frameAttributes, GetStackInt(args + 2), 64);
        return 1;
    }

    // _GET_TALKNPC_INFO_ID(RS_STACKDATA *, int): it calls EdNowTalkCharaInfoID, SetStack.
    DC_FUNCTION(0x191490, "_GET_TALKNPC_INFO_ID__FP12RS_STACKDATAi", int, _GET_TALKNPC_INFO_ID, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount <= 0)
            return 0;
        SetStack(args, EdNowTalkCharaInfoID());
        return 1;
    }

    // _GET_TALKNPC_ID(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1914f0, "_GET_TALKNPC_ID__FP12RS_STACKDATAi", int, _GET_TALKNPC_ID, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount <= 0)
            return 0;
        SetStack(args, edEventInfo().talkNpc);
        return 1;
    }

    // _GET_TALKNPC_STATUS(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x191530, "_GET_TALKNPC_STATUS__FP12RS_STACKDATAi", int, _GET_TALKNPC_STATUS, (Pointer<ScriptStackData> args, int argCount))
    {
        int talkNpc = edEventInfo().talkNpc;
        int talkVariants = 0;
        if (talkNpc >= 0 && talkNpc < edEventInfo().villagerCount)
            talkVariants = edEventInfo().villagers[talkNpc].talkVariants;
        SetStack(args, talkVariants);
        return 1;
    }

    // _SET_TALK_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, sceVu0SubVector, atan2f, sceVu0AddVector,
    // sceVu0ScaleVector, CCameraFollow::FollowOff, CCamera::SetNextRef, CCamera::SetRef and others.
    DC_FUNCTION(0x1915b0, "_SET_TALK_CAMERA__FP12RS_STACKDATAi", int, _SET_TALK_CAMERA, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x130> frame;
        Pointer<FVector> out(frame + 0x50);
        Pointer<FVector> out2(frame + 0x60);
        Pointer<FVector> delta(frame + 0x70);
        Pointer<FVector> ref(frame + 0x80);
        Pointer<FVector> pos(frame + 0x90);
        Pointer<FMatrix> matrix(frame + 0xa0);
        Pointer<FMatrix> matrix2(frame + 0xe0);
        Pointer<FVector> pos2(frame + 0x120);
        int n = GetStackInt(args);
        Pointer<CCharacter> player = edEventInfo().player;
        player->vtable->getPositionPtr(player, out);
        int talkNpc = edEventInfo().talkNpc;
        Pointer<CNPCharacter> villagers = edEventInfo().villagers;
        villagers[talkNpc].vtable->getPositionPtr(villagers + talkNpc, out2);
        if (!edEventInfo().villagers[edEventInfo().talkNpc].talkVariants)
            n = 0;
        sceVu0SubVector(delta, out2, out);
        Float atan2f2 = atan2f(delta->x, delta->z);
        sceVu0AddVector(ref, out, out2);
        sceVu0ScaleVector(ref, ref, 0.5f);
        ref->y += 15.0f;
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (camera2)
        {
            CCameraFollow_FollowOff(camera2);
            CCamera_SetNextRef(camera2, 0, ref->x, ref->y, ref->z);
            CCamera_SetRef(camera2, ref);
        }
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix, matrix, atan2f2);
        sceVu0ApplyMatrix(pos, matrix, vv + n * 16);
        sceVu0AddVector(pos, ref, pos);
        if (camera2)
            CCamera_SetPos(camera2, pos);
        if (camera2)
            CCamera_SetNextPos(camera2, 0, pos->x, pos->y, pos->z);
        if (!camera2)
            return 1;
        CCamera_GetCameraMatrix(camera2, matrix2);
        CCamera_GetPos(camera2, pos2);
        MGSetViewMatrix2(matrix2, pos2);
        return 1;
    }

    // _SET_TALK_MES(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x191810, "_SET_TALK_MES__FP12RS_STACKDATAi", int, _SET_TALK_MES, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args;
        for (int i = 0; turn(i < 16); i++)
            g_EdEventInfo->talkMes[i] = -1;
        for (int i = 0; turn(i < argCount); i++)
        {
            if (i >= 16)
                return 0;
            g_EdEventInfo->talkMes[i] = GetStackInt(arg++);
        }
        return 1;
    }

    // _SET_TALK_SELECT_MES(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1918e0, "_SET_TALK_SELECT_MES__FP12RS_STACKDATAi", int, _SET_TALK_SELECT_MES, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().talkSelect = GetStackInt(args);
        edEventInfo().talkSelectPage = GetStackInt(args + 1);
        return 1;
    }

    // _EVERY_TALK_EVENT(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_FUNCTION(0x191930, "_EVERY_TALK_EVENT__FP12RS_STACKDATAi", int, _EVERY_TALK_EVENT, (Pointer<ScriptStackData> args, int argCount))
    {
        int talkInfo = GetStackInt(args);
        if (talkInfo < 0 || talkInfo >= 16)
            return 0;
        int n = talkInfo + 260;
        if (argCount >= 2)
            n = GetStackInt(args + 1);
        for (int villagerCount = 0; turn(villagerCount < edEventInfo().villagerCount); villagerCount++)
        {
            Pointer<CNPCharacter> nPC(GetNPC(villagerCount));
            if (nPC->talkInfo == talkInfo)
                nPC->word1490 = n;
        }
        return 1;
    }

    // GetCamera(): it calls CCameraFollow::FollowOff.
    DC_FUNCTION(0x191a00, "GetCamera__Fv", Pointer<CCamera>, GetCamera, ())
    {
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return nullptr;
        CCameraFollow_FollowOff(camera2);
        return camera2.as<CCamera>();
    }

    // _GET_CAMERA_POS(RS_STACKDATA *, int): it calls CCamera::GetPos, SetPosition.
    DC_FUNCTION(0x191c10, "_GET_CAMERA_POS__FP12RS_STACKDATAi", int, _GET_CAMERA_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<FVector> in(frame + 0x20);
        if (argCount < 3)
            return 0;
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        CCamera_GetPos(camera2, in);
        SetPosition(args, in);
        return 1;
    }

    // _GET_CAMERA_REF(RS_STACKDATA *, int): it calls CCamera::GetRef, SetPosition.
    DC_FUNCTION(0x191d20, "_GET_CAMERA_REF__FP12RS_STACKDATAi", int, _GET_CAMERA_REF, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<FVector> in(frame + 0x20);
        if (argCount < 3)
            return 0;
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        CCamera_GetRef(camera2, in);
        SetPosition(args, in);
        return 1;
    }

    // _SET_CAMERA_SPEED(RS_STACKDATA *, int): it calls GetStackInt, CCamera::SetSpeed.
    DC_FUNCTION(0x191da0, "_SET_CAMERA_SPEED__FP12RS_STACKDATAi", int, _SET_CAMERA_SPEED, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        CCamera_SetSpeed(camera2, Float(GetStackInt(args)));
        return 1;
    }

    // _ADD_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddAngle, CCameraFollow::FollowOn.
    DC_FUNCTION(0x191ff0, "_ADD_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _ADD_CAMERA_ANGLE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        CCameraFollow_AddAngle(camera2, GetStackFloat(args));
        CCameraFollow_FollowOn(camera2);
        return 1;
    }

    // _ADD_CAMERA_HEIGHT(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddHeight,
    // CCameraFollow::FollowOn.
    DC_FUNCTION(0x192060, "_ADD_CAMERA_HEIGHT__FP12RS_STACKDATAi", int, _ADD_CAMERA_HEIGHT, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        CCameraFollow_AddHeight(camera2, GetStackFloat(args));
        CCameraFollow_FollowOn(camera2);
        return 1;
    }

    // _ADD_CAMERA_DIST(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddDistance,
    // CCameraFollow::FollowOn.
    DC_FUNCTION(0x1920d0, "_ADD_CAMERA_DIST__FP12RS_STACKDATAi", int, _ADD_CAMERA_DIST, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        CCameraFollow_AddDistance(camera2, GetStackFloat(args));
        CCameraFollow_FollowOn(camera2);
        return 1;
    }

    // _SET_PROJECTION(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_FUNCTION(0x1921d0, "_SET_PROJECTION__FP12RS_STACKDATAi", int, _SET_PROJECTION, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().projection = GetStackFloat(args);
        return 1;
    }

    // _ITEM_GET_CAMERA(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::FollowOff, GetChara,
    // sceVu0UnitMatrix, sceVu0RotMatrixY, sceVu0CopyVector, sceVu0ApplyMatrix, CCamera::SetPos and others.
    DC_FUNCTION(0x192200, "_ITEM_GET_CAMERA__FP12RS_STACKDATAi", int, _ITEM_GET_CAMERA, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0xc0> frame;
        Pointer<FVector> out(frame + 0x40);
        Pointer<FVector> xyz(frame + 0x50);
        Pointer<FMatrix> matrix(frame + 0x60);
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FVector> pos(frame + 0xa0);
        Pointer<FVector> ref(frame + 0xb0);
        Pointer<CCameraFollow> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        Float z = GetStackFloat(args);
        if (z < 0.0f)
            return 1;
        if (z < 10.0f)
            z = 10.0f;
        CCameraFollow_FollowOff(camera2);
        Pointer<CCharacter> chara2 = GetChara(-1);
        chara2->vtable->getPositionPtr(chara2, out);
        out->w = 1.0f;
        chara2->vtable->getRotationPtr(chara2, xyz);
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix, matrix, xyz->y);
        sceVu0CopyVector(vector, out);
        copyBytes(pos, 0x269bf0, 16);
        pos->z = z;
        copyBytes(ref, 0x269c00, 16);
        sceVu0ApplyMatrix(pos, matrix, pos);
        sceVu0ApplyMatrix(ref, matrix, ref);
        CCamera_SetPos(camera2, pos);
        CCamera_SetNextPos(camera2, 0, pos->x, pos->y, pos->z);
        CCamera_SetRef(camera2, ref);
        CCamera_SetNextRef(camera2, 0, ref->x, ref->y, ref->z);
        return 1;
    }

    // _SET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, AngleLimit, GetLocalRotY,
    // CCamera::GetPos, CCamera::GetRef, sceVu0SubVector, DistVector and others.
    DC_FUNCTION(0x1923d0, "_SET_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _SET_CAMERA_ANGLE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x110> frame;
        Pointer<FVector> pos(frame + 0x50);
        Pointer<FVector> ref(frame + 0x60);
        Pointer<FVector> delta(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FMatrix> matrix(frame + 0x90);
        Pointer<FMatrix> matrix2(frame + 0xd0);
        Pointer<CCamera> camera2 = GetCamera();
        int flag;
        if (!camera2)
            flag = 0;
        else
        {
            Float localRotY = GetLocalRotY(AngleLimit(GetStackFloat(args)));
            CCamera_GetPos(camera2, pos);
            CCamera_GetRef(camera2, ref);
            sceVu0SubVector(delta, ref, pos);
            if (argCount == 1)
                delta->y = 0.0f;
            Float distVector = DistVector(delta);
            Float angleLimit = 0.0f;
            if (argCount == 2)
                angleLimit = AngleLimit(GetStackFloat(args + 1));
            copyBytes(vector, 0x269c10, 16);
            vector->z = distVector;
            sceVu0UnitMatrix(matrix);
            sceVu0RotMatrixX(matrix2, matrix, angleLimit);
            sceVu0RotMatrixY(matrix2, matrix2, localRotY);
            sceVu0ApplyMatrix(vector, matrix2, vector);
            sceVu0AddVector(vector, vector, pos);
            ref->x = vector->x;
            ref->z = vector->z;
            if (argCount == 2)
                ref->y = vector->y;
            CCamera_SetRef(camera2, ref);
            flag = 1;
        }
        return flag;
    }

    // _GET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetPos, CCamera::GetRef, sceVu0SubVector,
    // DistVector, sceVu0Normalize, atan2f, GetLocalRotY and others.
    DC_FUNCTION(0x1925a0, "_GET_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _GET_CAMERA_ANGLE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x90> frame;
        Pointer<FVector> pos(frame + 0x50);
        Pointer<FVector> ref(frame + 0x60);
        Pointer<FVector> delta(frame + 0x70);
        Pointer<FVector> direction(frame + 0x80);
        Pointer<ScriptStackData> arg = args;
        Pointer<CCamera> camera2 = GetCamera();
        if (!camera2)
            return 0;
        CCamera_GetPos(camera2, pos);
        CCamera_GetRef(camera2, ref);
        sceVu0SubVector(delta, ref, pos);
        *direction = {delta->x, 0.0f, delta->z, 0.0f};
        Float distVector = DistVector(direction);
        sceVu0Normalize(direction, direction);
        Float atan2f2 = atan2f(direction->x, direction->z);
        Float f = -atan2f(delta->y, distVector);
        if (argCount > 0)
        {
            Float localRotY = GetLocalRotY(atan2f2);
            SetStack2(arg++, localRotY);
        }
        if (argCount >= 2)
            SetStack2(arg, f);
        return 1;
    }

    // _SET_CAMERA_ROTATE(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, AngleLimit, GetWorldRotY,
    // CCamera::GetPos, CCamera::GetRef, sceVu0SubVector, DistVector and others.
    DC_FUNCTION(0x1926f0, "_SET_CAMERA_ROTATE__FP12RS_STACKDATAi", int, _SET_CAMERA_ROTATE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x100> frame;
        Pointer<FVector> pos(frame + 0x40);
        Pointer<FVector> ref(frame + 0x50);
        Pointer<FVector> delta(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FMatrix> matrix(frame + 0x80);
        Pointer<FMatrix> matrix2(frame + 0xc0);
        Pointer<CCamera> camera2 = GetCamera();
        if (!camera2)
            return 0;
        Float worldRotY = GetWorldRotY(AngleLimit(GetStackFloat(args)));
        CCamera_GetPos(camera2, pos);
        CCamera_GetRef(camera2, ref);
        sceVu0SubVector(delta, ref, pos);
        delta->y = 0.0f;
        Float distVector = DistVector(delta);
        copyBytes(vector, 0x269c20, 16);
        vector->z = distVector;
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix2, matrix, worldRotY);
        sceVu0ApplyMatrix(vector, matrix2, vector);
        sceVu0AddVector(vector, vector, ref);
        pos->x = vector->x;
        pos->z = vector->z;
        CCamera_SetPos(camera2, pos);
        return 1;
    }

    // _GET_CAMERA_ROTATE(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetPos, CCamera::GetRef, sceVu0SubVector,
    // atan2f, GetLocalRotY, SetStack.
    DC_FUNCTION(0x192840, "_GET_CAMERA_ROTATE__FP12RS_STACKDATAi", int, _GET_CAMERA_ROTATE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<FVector> pos(frame + 0x30);
        Pointer<FVector> ref(frame + 0x40);
        Pointer<FVector> delta(frame + 0x50);
        Pointer<CCamera> camera2 = GetCamera();
        if (!camera2)
            return 0;
        CCamera_GetPos(camera2, pos);
        CCamera_GetRef(camera2, ref);
        sceVu0SubVector(delta, pos, ref);
        SetStack2(args, GetLocalRotY(atan2f(delta->x, delta->z)));
        return 1;
    }

    // _RESET_CAMERA(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1928f0, "_RESET_CAMERA__FP12RS_STACKDATAi", int, _RESET_CAMERA, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().resetCamera = GetStackInt(args);
        edEventInfo().resetCameraAngle = 3.141592f;
        return 1;
    }

    // _RESET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetStackFloat, AngleLimit.
    DC_FUNCTION(0x192930, "_RESET_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _RESET_CAMERA_ANGLE, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().resetCamera = 1;
        edEventInfo().resetCameraAngle = AngleLimit(GetStackFloat(args));
        return 1;
    }

    // _SET_CAMERA_ROLL(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, CCamera::SetRoll.
    DC_FUNCTION(0x192b70, "_SET_CAMERA_ROLL__FP12RS_STACKDATAi", int, _SET_CAMERA_ROLL, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCamera> camera2 = GetCamera();
        if (!camera2)
            return 0;
        CCamera_SetRoll(camera2, GetStackFloat(args));
        return 1;
    }

    // _GET_CAMERA_ROLL(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetRoll, SetStack.
    DC_FUNCTION(0x192be0, "_GET_CAMERA_ROLL__FP12RS_STACKDATAi", int, _GET_CAMERA_ROLL, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<CCamera> camera2 = GetCamera();
        if (!camera2)
            return 0;
        SetStack2(args, CCamera_GetRoll(camera2));
        return 1;
    }

    // _FADE_IN(RS_STACKDATA *, int): it calls GetStackInt, EdFadeIn.
    DC_FUNCTION(0x192c40, "_FADE_IN__FP12RS_STACKDATAi", int, _FADE_IN, (Pointer<ScriptStackData> args, int argCount))
    {
        int frames = GetStackInt(args);
        int n = 0;
        int n2 = 0;
        int n3 = 0;
        if (argCount == 4)
        {
            n3 = GetStackInt(args + 1);
            n2 = GetStackInt(args + 2);
            n = GetStackInt(args + 3);
        }
        EdFadeIn(frames, Float(n3), Float(n2), Float(n));
        return 1;
    }

    // _FADE_OUT(RS_STACKDATA *, int): it calls GetStackInt, EdFadeOut.
    DC_FUNCTION(0x192d20, "_FADE_OUT__FP12RS_STACKDATAi", int, _FADE_OUT, (Pointer<ScriptStackData> args, int argCount))
    {
        int frames = GetStackInt(args);
        int n = 0;
        int n2 = 0;
        int n3 = 0;
        if (argCount == 4)
        {
            n3 = GetStackInt(args + 1);
            n2 = GetStackInt(args + 2);
            n = GetStackInt(args + 3);
        }
        EdFadeOut(frames, Float(n3), Float(n2), Float(n));
        return 1;
    }

    // _CHECK_FADE(RS_STACKDATA *, int): it calls EdFadeOutCheck, SetStack.
    DC_FUNCTION(0x192e00, "_CHECK_FADE__FP12RS_STACKDATAi", int, _CHECK_FADE, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount <= 0)
            return 0;
        SetStack(args, EdFadeOutCheck());
        return 1;
    }

    // _INIT_SPRITE(RS_STACKDATA *, int): it calls CSpriteTable::ClearPointer.
    DC_FUNCTION(0x192e60, "_INIT_SPRITE__FP12RS_STACKDATAi", int, _INIT_SPRITE, (Pointer<ScriptStackData> args, int argCount))
    {
        CSpriteTable_ClearPointer(SpriteTable);
        CSpriteTable_ClearPointer(SpriteTableBack);
        return 1;
    }

    // _DRAW_SPRITE(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, CTextureManager::GetTexture,
    // CSpriteTable::AddTable.
    DC_FUNCTION(0x192ea0, "_DRAW_SPRITE__FP12RS_STACKDATAi", int, _DRAW_SPRITE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<ScreenRect> screenRect(frame + 0x50);
        int x = GetStackInt(args);
        int y = GetStackInt(args + 1);
        int name = GetStackString(args + 2);
        screenRect->x = GetStackInt(args + 3);
        screenRect->y = GetStackInt(args + 4);
        screenRect->width = GetStackInt(args + 5);
        screenRect->height = GetStackInt(args + 6);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, name, -1);
        if (!texture)
            return 0;
        CSpriteTable_AddTable2(SpriteTable, x, y, AddressOf(texture, tex0), screenRect, 0, 0);
        return 1;
    }

    // _DRAW_BG_SPRITE(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, CTextureManager::GetTexture,
    // CSpriteTable::AddTable.
    DC_FUNCTION(0x192fc0, "_DRAW_BG_SPRITE__FP12RS_STACKDATAi", int, _DRAW_BG_SPRITE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<ScreenRect> screenRect(frame + 0x50);
        int x = GetStackInt(args);
        int y = GetStackInt(args + 1);
        int name = GetStackString(args + 2);
        screenRect->x = GetStackInt(args + 3);
        screenRect->y = GetStackInt(args + 4);
        screenRect->width = GetStackInt(args + 5);
        screenRect->height = GetStackInt(args + 6);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, name, -1);
        if (!texture)
            return 0;
        CSpriteTable_AddTable2(SpriteTableBack, x, y, AddressOf(texture, tex0), screenRect, 0, 0);
        return 1;
    }

    // _DRAW_BACK(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat.
    DC_FUNCTION(0x1930e0, "_DRAW_BACK__FP12RS_STACKDATAi", int, _DRAW_BACK, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        edEventInfo().drawBack = !GetStackInt(args);
        Float backR = -1.0f;
        if (argCount >= 2)
            backR = GetStackFloat(arg++);
        Float backB = backR;
        Float backG = backR;
        if (argCount == 4)
        {
            backG = GetStackFloat(arg);
            backB = GetStackFloat(arg + 1);
        }
        edEventInfo().backR = backR.bits;
        edEventInfo().backG = backG.bits;
        edEventInfo().backB = backB.bits;
        return 1;
    }

    // _DRAW_SHADOW(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1931b0, "_DRAW_SHADOW__FP12RS_STACKDATAi", int, _DRAW_SHADOW, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().drawShadow = !GetStackInt(args);
        return 1;
    }

    // _SET_CLIP_POINT(RS_STACKDATA *, int): it calls GetPosition, GetStackFloat, sceVu0CopyVector.
    DC_FUNCTION(0x1931f0, "_SET_CLIP_POINT__FP12RS_STACKDATAi", int, _SET_CLIP_POINT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> in(frame + 0x30);
        GetPosition(args, in);
        if (!edEventInfo().ground)
            return 1;
        Float clipDist = GetStackFloat(args + 3);
        Pointer<CEditGround> ground = edEventInfo().ground;
        sceVu0CopyVector(AddressOf(ground, clipX), in);
        ground->clipDist = clipDist;
        return 1;
    }

    // _DRAW_EDIT_WATER(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x193280, "_DRAW_EDIT_WATER__FP12RS_STACKDATAi", int, _DRAW_EDIT_WATER, (Pointer<ScriptStackData> args, int argCount))
    {
        if (!edEventInfo().ground)
            return 1;
        int waterOff = !GetStackInt(args);
        edEventInfo().ground->waterOff = waterOff;
        return 1;
    }

    // _DRAW_WATER_SURFACE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1932e0, "_DRAW_WATER_SURFACE__FP12RS_STACKDATAi", int, _DRAW_WATER_SURFACE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int on = GetStackInt(args);
        for (int i = 0; turn(i < argCount - 1); i++)
        {
            if (edEventInfo().ground)
            {
                int water = GetStackInt(arg++);
                if (water >= 0 && water < 4)
                    edEventInfo().ground->waters[water].on = on;
            }
        }
        return 1;
    }

    // _SCREEN_FILTER(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1933b0, "_SCREEN_FILTER__FP12RS_STACKDATAi", int, _SCREEN_FILTER, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        if (n < 0)
        {
            edEventInfo().screenFilter = 0;
            return 1;
        }
        int n2 = GetStackInt(args + 1);
        int n3 = GetStackInt(args + 2);
        int n4 = GetStackInt(args + 3);
        if (n4 < 0)
        {
            edEventInfo().screenFilter = 0;
            return 1;
        }
        edEventInfo().screenFilter = 1;
        edEventInfo().filterR = Float(n);
        edEventInfo().filterG = Float(n2);
        edEventInfo().filterB = Float(n3);
        edEventInfo().filterA = Float(n4);
        return 1;
    }

    // _SET_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, sceVu0Normalize.
    DC_FUNCTION(0x193500, "_SET_LIGHT__FP12RS_STACKDATAi", int, _SET_LIGHT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x70> frame;
        Pointer<FVector> direction(frame + 0x60);
        edEventInfo().lightChanged = 1;
        int n = GetStackInt(args);
        if (n < 0 || n >= 4)
            return 0;
        direction->x = GetStackFloat(args + 1);
        direction->y = GetStackFloat(args + 2);
        direction->z = GetStackFloat(args + 3);
        direction->w = 0.0f;
        sceVu0Normalize(direction, direction);
        Element(EdEventLights, lightXs, uint32_t(AddressOf(g_EdEventInfo, gap324[n * 4 + 12]).address)) = direction->x;
        Element(EdEventLights, lightYs, uint32_t(AddressOf(g_EdEventInfo, gap324[n * 4 + 28]).address)) = direction->y;
        Element(EdEventLights, lightZs, uint32_t(AddressOf(g_EdEventInfo, gap324[n * 4 + 44]).address)) = direction->z;
        if (argCount >= 5)
        {
            AddressOf(g_EdEventInfo, gap324[n * 16 + 76]).as<FVector>()->x = GetStackFloat(args + 4);
            Member(FVector, y, uint32_t(AddressOf(g_EdEventInfo, gap324[n * 16 + 80]).address)) = GetStackFloat(args + 5);
            Member(FVector, z, uint32_t(AddressOf(g_EdEventInfo, gap324[n * 16 + 84]).address)) = GetStackFloat(args + 6);
        }
        return 1;
    }

    // _SET_LIGHT_COLOR(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat.
    DC_FUNCTION(0x193690, "_SET_LIGHT_COLOR__FP12RS_STACKDATAi", int, _SET_LIGHT_COLOR, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().lightChanged = 1;
        int n = GetStackInt(args);
        if (n < 0 || n >= 4)
            return 0;
        AddressOf(g_EdEventInfo, gap324[n * 16 + 76]).as<FVector>()->x = GetStackFloat(args + 1);
        Member(FVector, y, uint32_t(AddressOf(g_EdEventInfo, gap324[n * 16 + 80]).address)) = GetStackFloat(args + 2);
        Member(FVector, z, uint32_t(AddressOf(g_EdEventInfo, gap324[n * 16 + 84]).address)) = GetStackFloat(args + 3);
        return 1;
    }

    // _SET_AMBIENT(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_FUNCTION(0x193750, "_SET_AMBIENT__FP12RS_STACKDATAi", int, _SET_AMBIENT, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().lightChanged = 1;
        edEventInfo().ambientR = GetStackFloat(args);
        edEventInfo().ambientG = GetStackFloat(args + 1);
        edEventInfo().ambientB = GetStackFloat(args + 2);
        edEventInfo().ambientA = 128.0f;
        if (argCount < 4)
            return 1;
        edEventInfo().ambientA = GetStackFloat(args + 3);
        return 1;
    }

    // _SAVE_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, sceVu0CopyMatrix, sceVu0CopyVector.
    DC_FUNCTION(0x1937f0, "_SAVE_LIGHT__FP12RS_STACKDATAi", int, _SAVE_LIGHT, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        if (n < 0 || n >= 2)
            return 0;
        int n2 = n << 6;
        sceVu0CopyMatrix(save_l + n2, AddressOf(g_EdEventInfo, gap324[12]));
        sceVu0CopyMatrix(save_c + n2, AddressOf(g_EdEventInfo, gap324[76]));
        sceVu0CopyVector(save_a + n * 16, AddressOf(g_EdEventInfo, ambientR));
        return 1;
    }

    // _LOAD_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, MGGetPLight, MGGetAmbient, sceVu0CopyMatrix,
    // sceVu0CopyVector.
    DC_FUNCTION(0x1938b0, "_LOAD_LIGHT__FP12RS_STACKDATAi", int, _LOAD_LIGHT, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        if (n < 0)
        {
            MGGetPLight(AddressOf(g_EdEventInfo, gap324[12]), AddressOf(g_EdEventInfo, gap324[76]));
            MGGetAmbient(AddressOf(g_EdEventInfo, ambientR));
            return 1;
        }
        if (n >= 2)
            return 0;
        int n2 = n << 6;
        sceVu0CopyMatrix(AddressOf(g_EdEventInfo, gap324[12]), save_l + n2);
        sceVu0CopyMatrix(AddressOf(g_EdEventInfo, gap324[76]), save_c + n2);
        sceVu0CopyVector(AddressOf(g_EdEventInfo, ambientR), save_a + n * 16);
        return 1;
    }

    // _SET_DOF_LEVEL(RS_STACKDATA *, int): it calls GetStackInt, EdSetDOFLevel.
    DC_FUNCTION(0x1939a0, "_SET_DOF_LEVEL__FP12RS_STACKDATAi", int, _SET_DOF_LEVEL, (Pointer<ScriptStackData> args, int argCount))
    {
        EdSetDOFLevel(GetStackInt(args));
        return 1;
    }

    // _SP_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, InitSprite.
    DC_FUNCTION(0x1939d0, "_SP_INIT__FP12RS_STACKDATAi", int, _SP_INIT, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        if (n >= 0)
        {
            Pointer<EdSprite> sprite = GetSprite(n);
            if (!sprite)
                return 0;
            InitSprite(sprite);
            return 1;
        }
        int i = 0;
        do
        {
            Pointer<EdSprite> sprite = GetSprite(i);
            if (!sprite)
                return 1;
            InitSprite(sprite);
            i++;
        } while (turn(true));
    }

    // _SP_SET_TEX(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackString, CTextureManager::GetTexture.
    DC_FUNCTION(0x193a70, "_SP_SET_TEX__FP12RS_STACKDATAi", int, _SP_SET_TEX, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<EdSprite> sprite = GetSprite(GetStackInt(args));
        if (!sprite)
            return 0;
        sprite->textured = 1;
        int name = GetStackString(args + 1);
        sprite->texU = GetStackInt(args + 2);
        sprite->texV = GetStackInt(args + 3);
        sprite->texWidth = GetStackInt(args + 4);
        sprite->texHeight = GetStackInt(args + 5);
        if (argCount >= 7)
            sprite->bilinear = GetStackInt(args + 6);
        Pointer<uint64_t> texture = CTextureManager_GetTexture2(TexManager, name, -1).as<uint64_t>();
        if (!texture)
            return 0;
        Pointer<CTexture> texture2 = AddressOf(sprite, texture);
        int i = 5;
        do
        {
            uint64_t n = *texture;
            uint64_t n2 = texture[1];
            texture += 2;
            i--;
            *texture2.as<uint64_t>() = n;
            *AddressOf(texture2, name).as<uint64_t>() = n2;
            texture2 = AddressOf(texture2, gap009[7]).as<CTexture>();
            if (i <= 0)
                return 1;
        } while (turn(true));
    }

    // _SP_SET_POS(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_FUNCTION(0x193bc0, "_SP_SET_POS__FP12RS_STACKDATAi", int, _SP_SET_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<EdSprite> sprite = GetSprite(GetStackInt(args));
        if (!sprite)
            return 0;
        sprite->x = Float(GetStackInt(args + 1));
        Pointer<ScriptStackData> arg = args + 3;
        sprite->y = Float(GetStackInt(args + 2));
        sprite->height = -1;
        sprite->width = -1;
        if (argCount >= 4)
            sprite->width = GetStackInt(arg++);
        if (argCount >= 5)
            sprite->height = GetStackInt(arg);
        return 1;
    }

    // _SP_SET_RGBA(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_FUNCTION(0x193cb0, "_SP_SET_RGBA__FP12RS_STACKDATAi", int, _SP_SET_RGBA, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<EdSprite> sprite = GetSprite(GetStackInt(args));
        if (!sprite)
            return 0;
        sprite->red = GetStackInt(args + 1);
        sprite->green = GetStackInt(args + 2);
        sprite->blue = GetStackInt(args + 3);
        sprite->alpha = 128;
        if (argCount >= 5)
            sprite->alpha = GetStackInt(args + 4);
        return 1;
    }

    // _SP_SET_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackFloat.
    DC_FUNCTION(0x193d80, "_SP_SET_ROT__FP12RS_STACKDATAi", int, _SP_SET_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<EdSprite> sprite = GetSprite(GetStackInt(args));
        if (!sprite)
            return 0;
        sprite->rotated = 1;
        sprite->pivotX = GetStackInt(args + 1);
        sprite->pivotY = GetStackInt(args + 2);
        sprite->angle = GetStackFloat(args + 3);
        return 1;
    }

    // _SP_SET_MOVE(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackFloat.
    DC_FUNCTION(0x193e20, "_SP_SET_MOVE__FP12RS_STACKDATAi", int, _SP_SET_MOVE, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<EdSprite> sprite = GetSprite(GetStackInt(args));
        if (!sprite)
            return 0;
        sprite->stepX = GetStackFloat(args + 1);
        sprite->stepY = GetStackFloat(args + 2);
        return 1;
    }

    // _SP_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_FUNCTION(0x193ea0, "_SP_DRAW__FP12RS_STACKDATAi", int, _SP_DRAW, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int shown = GetStackInt(args);
        for (int i = 0; turn(i < argCount - 1); i++)
        {
            Pointer<EdSprite> sprite = GetSprite(GetStackInt(arg++));
            if (sprite)
                sprite->shown = shown;
        }
        return 1;
    }

    // _INIT_DRAW_DAY(RS_STACKDATA *, int): it calls EdInitDrawDay.
    DC_FUNCTION(0x193f40, "_INIT_DRAW_DAY__FP12RS_STACKDATAi", int, _INIT_DRAW_DAY, (Pointer<ScriptStackData> args, int argCount))
    {
        EdInitDrawDay();
        return 1;
    }

    // _DRAW_DAY(RS_STACKDATA *, int): it calls EdStartDrawDay.
    DC_FUNCTION(0x193f70, "_DRAW_DAY__FP12RS_STACKDATAi", int, _DRAW_DAY, (Pointer<ScriptStackData> args, int argCount))
    {
        EdStartDrawDay();
        return 1;
    }

    // _MAP_TITLE_OFF(RS_STACKDATA *, int): it calls now_loading_off.
    DC_FUNCTION(0x193fa0, "_MAP_TITLE_OFF__FP12RS_STACKDATAi", int, _MAP_TITLE_OFF, (Pointer<ScriptStackData> args, int argCount))
    {
        now_loading_off();
        return 1;
    }

    // _SET_WIND(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_FUNCTION(0x193fd0, "_SET_WIND__FP12RS_STACKDATAi", int, _SET_WIND, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().windX = GetStackFloat(args);
        edEventInfo().windY = GetStackFloat(args + 1);
        edEventInfo().windZ = GetStackFloat(args + 2);
        edEventInfo().windW = GetStackFloat(args + 3);
        return 1;
    }

    // _ASQ_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::ClearSeq.
    DC_FUNCTION(0x194050, "_ASQ_INIT__FP12RS_STACKDATAi", int, _ASQ_INIT, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        if (n >= 0)
        {
            Pointer<CActionSeq> actSeq = GetActSeq(n);
            if (!actSeq)
                return 0;
            CActionSeq_ClearSeq(actSeq);
            return 1;
        }
        for (int i = 0; turn(i < 10); i++)
        {
            Pointer<CActionSeq> actSeq = GetActSeq(n);
            if (actSeq)
                CActionSeq_ClearSeq(actSeq);
        }
        return 1;
    }

    // _ASQ_SYNC_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetNPC, CActionSeq::SyncChara.
    DC_FUNCTION(0x194110, "_ASQ_SYNC_CHARA__FP12RS_STACKDATAi", int, _ASQ_SYNC_CHARA, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        int villagerCount = GetStackInt(args + 1);
        Pointer<CActionSeq> actSeq = GetActSeq(n);
        if (!actSeq)
            return 0;
        Pointer<CCharacter> nPC(GetNPC(villagerCount));
        if (villagerCount == -1)
            nPC = edEventInfo().player;
        if (!nPC)
            return 0;
        CActionSeq_SyncChara(actSeq, nPC);
        return 1;
    }

    // _ASQ_SET_POS(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, CActionSeq::SetPos.
    DC_FUNCTION(0x1941d0, "_ASQ_SET_POS__FP12RS_STACKDATAi", int, _ASQ_SET_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> in(frame + 0x30);
        Pointer<CActionSeq> actSeq = GetActSeq(GetStackInt(args));
        if (!actSeq)
            return 0;
        GetPosition(args + 1, in);
        CActionSeq_SetPos(actSeq, in);
        return 1;
    }

    // _LOAD_SND_SYNC(RS_STACKDATA *, int): it calls SndSyncBG, SetStack.
    DC_FUNCTION(0x195b90, "_LOAD_SND_SYNC__FP12RS_STACKDATAi", int, _LOAD_SND_SYNC, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args, SndSyncBG());
        return 1;
    }

    // _DELETE_BGM(RS_STACKDATA *, int): it calls SndBgmStop, SndBgmInit.
    DC_FUNCTION(0x195cc0, "_DELETE_BGM__FP12RS_STACKDATAi", int, _DELETE_BGM, (Pointer<ScriptStackData> args, int argCount))
    {
        SndBgmStop();
        SndBgmInit();
        return 1;
    }

    // _PLAY_BGM(RS_STACKDATA *, int): it calls GetStackInt, SndBgmPlay.
    DC_FUNCTION(0x195cf0, "_PLAY_BGM__FP12RS_STACKDATAi", int, _PLAY_BGM, (Pointer<ScriptStackData> args, int argCount))
    {
        SndBgmPlay(GetStackInt(args));
        return 1;
    }

    // _STOP_BGM(RS_STACKDATA *, int): it calls SndBgmStop.
    DC_FUNCTION(0x195d20, "_STOP_BGM__FP12RS_STACKDATAi", int, _STOP_BGM, (Pointer<ScriptStackData> args, int argCount))
    {
        SndBgmStop();
        return 1;
    }

    // _SET_BGM_VOL(RS_STACKDATA *, int): it calls GetStackInt, SndSetBgmVol.
    DC_FUNCTION(0x195d50, "_SET_BGM_VOL__FP12RS_STACKDATAi", int, _SET_BGM_VOL, (Pointer<ScriptStackData> args, int argCount))
    {
        SndSetBgmVol(GetStackInt(args));
        return 1;
    }

    // _SET_BGM_VOLF(RS_STACKDATA *, int): it calls GetStackFloat, SndSetBgmVolf.
    DC_FUNCTION(0x195d80, "_SET_BGM_VOLF__FP12RS_STACKDATAi", int, _SET_BGM_VOLF, (Pointer<ScriptStackData> args, int argCount))
    {
        SndSetBgmVolf(GetStackFloat(args));
        return 1;
    }

    // _GET_BGM_VOL(RS_STACKDATA *, int): it calls SndGetBgmVol, SetStack.
    DC_FUNCTION(0x195db0, "_GET_BGM_VOL__FP12RS_STACKDATAi", int, _GET_BGM_VOL, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args, SndGetBgmVol());
        return 1;
    }

    // _GET_BGM_NO(RS_STACKDATA *, int): it calls SndGetBgmNo, SetStack.
    DC_FUNCTION(0x195df0, "_GET_BGM_NO__FP12RS_STACKDATAi", int, _GET_BGM_NO, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args, SndGetBgmNo());
        return 1;
    }

    // _BGM_FADE_IN(RS_STACKDATA *, int): it calls GetStackInt, SndBgmFadeIn.
    DC_FUNCTION(0x195e90, "_BGM_FADE_IN__FP12RS_STACKDATAi", int, _BGM_FADE_IN, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int frames = GetStackInt(args);
        int to = -1;
        int from = 0;
        if (argCount >= 2)
            to = GetStackInt(arg++);
        if (argCount >= 3)
            from = GetStackInt(arg);
        SndBgmFadeIn(frames, to, from);
        return 1;
    }

    // _BGM_FADE_OUT(RS_STACKDATA *, int): it calls GetStackInt, SndBgmFadeOut.
    DC_FUNCTION(0x195f40, "_BGM_FADE_OUT__FP12RS_STACKDATAi", int, _BGM_FADE_OUT, (Pointer<ScriptStackData> args, int argCount))
    {
        int frames = GetStackInt(args);
        int to = 0;
        if (argCount >= 2)
            to = GetStackInt(args + 1);
        SndBgmFadeOut(frames, to);
        return 1;
    }

    // _CHECK_BGM_FADE(RS_STACKDATA *, int): it calls SndCheckFade, SetStack.
    DC_FUNCTION(0x195fc0, "_CHECK_BGM_FADE__FP12RS_STACKDATAi", int, _CHECK_BGM_FADE, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args, SndCheckFade());
        return 1;
    }

    // _PLAY_AMB_BGM(RS_STACKDATA *, int): it calls GetStackInt, SndAmbientPlay.
    DC_FUNCTION(0x196000, "_PLAY_AMB_BGM__FP12RS_STACKDATAi", int, _PLAY_AMB_BGM, (Pointer<ScriptStackData> args, int argCount))
    {
        SndAmbientPlay(GetStackInt(args));
        return 1;
    }

    // _STOP_AMB_BGM(RS_STACKDATA *, int): it calls SndAmbientStop.
    DC_FUNCTION(0x196030, "_STOP_AMB_BGM__FP12RS_STACKDATAi", int, _STOP_AMB_BGM, (Pointer<ScriptStackData> args, int argCount))
    {
        SndAmbientStop();
        return 1;
    }

    // _SET_AMB_VOLF(RS_STACKDATA *, int): it calls GetStackFloat, SndAmbientSetVolf.
    DC_FUNCTION(0x196060, "_SET_AMB_VOLF__FP12RS_STACKDATAi", int, _SET_AMB_VOLF, (Pointer<ScriptStackData> args, int argCount))
    {
        SndAmbientSetVolf(GetStackFloat(args));
        return 1;
    }

    // _PLAY_SE(RS_STACKDATA *, int): it calls GetStackInt, GetPosition, GetStackFloat, SndSePlay.
    DC_FUNCTION(0x196090, "_PLAY_SE__FP12RS_STACKDATAi", int, _PLAY_SE, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x50> frame;
        Pointer<FVector> in(frame + 0x40);
        int se = GetStackInt(args);
        if (argCount < 4)
        {
            int vol = -1;
            if (argCount == 2)
                vol = GetStackInt(args + 1);
            SndSePlay(se, vol, 0);
            return 1;
        }
        GetPosition(args + 1, in);
        Pointer<ScriptStackData> arg = args + 4;
        Float f = -1.0f;
        Float f2 = -1.0f;
        if (argCount >= 5)
            f = GetStackFloat(arg++);
        if (argCount >= 6)
            f2 = GetStackFloat(arg);
        SndSePlay3(se, in, f, f2);
        return 1;
    }

    // _STOP_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSeStop.
    DC_FUNCTION(0x196190, "_STOP_SE__FP12RS_STACKDATAi", int, _STOP_SE, (Pointer<ScriptStackData> args, int argCount))
    {
        SndSeStop(GetStackInt(args), 0);
        return 1;
    }

    // _SET_SE_VOL(RS_STACKDATA *, int): it calls GetStackInt, SndSetSeVol.
    DC_FUNCTION(0x1961d0, "_SET_SE_VOL__FP12RS_STACKDATAi", int, _SET_SE_VOL, (Pointer<ScriptStackData> args, int argCount))
    {
        int se = GetStackInt(args);
        SndSetSeVol(se, GetStackInt(args + 1), 0);
        return 1;
    }

    // _PLAY_SPECIAL_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSPSePlay.
    DC_FUNCTION(0x196280, "_PLAY_SPECIAL_SE__FP12RS_STACKDATAi", int, _PLAY_SPECIAL_SE, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        int n2 = -1;
        if (argCount >= 2)
            n2 = GetStackInt(args + 1);
        SndSPSePlay(n, n2);
        return 1;
    }

    // _STOP_SPECIAL_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSPSeStop.
    DC_FUNCTION(0x196300, "_STOP_SPECIAL_SE__FP12RS_STACKDATAi", int, _STOP_SPECIAL_SE, (Pointer<ScriptStackData> args, int argCount))
    {
        SndSPSeStop(GetStackInt(args));
        return 1;
    }

    // _SET_SPECIAL_SE_VOL(RS_STACKDATA *, int): it calls GetStackInt, GetPosition, GetStackFloat, SndGetVolPan,
    // SndSetSPSeVolf, SndSetSPSePanf.
    DC_FUNCTION(0x196330, "_SET_SPECIAL_SE_VOL__FP12RS_STACKDATAi", int, _SET_SPECIAL_SE_VOL, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<SetSpecialSeVolScriptFrame> setSpecialSeVolScriptFrame(frame + 0x0);
        Pointer<FVector> in(frame + 0x40);
        int n = GetStackInt(args);
        GetPosition(args + 1, in);
        Pointer<ScriptStackData> arg = args + 4;
        Float x = 10.0f;
        Float soundFar = 500.0f;
        if (argCount >= 5)
            x = GetStackFloat(arg++);
        if (argCount >= 6)
            soundFar = GetStackFloat(arg);
        SndGetVolPan(AddressOf(setSpecialSeVolScriptFrame, volume), AddressOf(setSpecialSeVolScriptFrame, pan), in, x, soundFar);
        SndSetSPSeVolf(n, setSpecialSeVolScriptFrame->volume);
        SndSetSPSePanf(n, setSpecialSeVolScriptFrame->pan);
        return 1;
    }

    // _SOUND_OFF_COUNT(RS_STACKDATA *, int): it calls GetStackInt, EdSetSoundOffCount.
    DC_FUNCTION(0x196410, "_SOUND_OFF_COUNT__FP12RS_STACKDATAi", int, _SOUND_OFF_COUNT, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().soundOffCount = GetStackInt(args);
        if (edEventInfo().soundOffCount >= 11)
            edEventInfo().soundOffCount = 10;
        EdSetSoundOffCount(edEventInfo().soundOffCount);
        return 1;
    }

    // _GET_V_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x196470, "_GET_V_ARG__FP12RS_STACKDATAi", int, _GET_V_ARG, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int n = GetStackInt(args);
        if (n < 0 || n >= 4)
            return 0;
        for (int i = 0; turn(i < argCount - 1); i++)
            SetStack2(arg++, asFloat(*AddressOf(g_EdEventInfo, gap3C0[i * 4 + n * 16]).as<uint32_t>()));
        return 1;
    }

    // _GET_I_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x196520, "_GET_I_ARG__FP12RS_STACKDATAi", int, _GET_I_ARG, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        if (n < 0 || n >= 8)
            return 0;
        SetStack(args + 1, g_EdEventInfo->iArgs[n]);
        return 1;
    }

    // _GET_F_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x196590, "_GET_F_ARG__FP12RS_STACKDATAi", int, _GET_F_ARG, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackInt(args);
        if (n < 0 || n >= 8)
            return 0;
        SetStack(args + 1, g_EdEventInfo->fArgs[n]);
        return 1;
    }

    // _EB_INIT(RS_STACKDATA *, int): it calls GetStackFloat, EBInit.
    DC_FUNCTION(0x196600, "_EB_INIT__FP12RS_STACKDATAi", int, _EB_INIT, (Pointer<ScriptStackData> args, int argCount))
    {
        EBInit(GetStackFloat(args));
        return 1;
    }

    // _EB_SET_MOTION(RS_STACKDATA *, int): it calls GetStackInt, GetChara, EBSetMotion.
    DC_FUNCTION(0x196630, "_EB_SET_MOTION__FP12RS_STACKDATAi", int, _EB_SET_MOTION, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x250> frame;
        Pointer<EbSetMotionScriptFrame> ebSetMotionScriptFrame(frame + 0x0);
        if (argCount < 2)
            return 0;
        Pointer<ScriptStackData> arg = args + 1;
        Pointer<CCharacter> chara2 = GetChara(GetStackInt(args));
        int motion2 = 0;
        for (;;)
        {
            if (motion2 >= argCount - 1)
            {
                ebSetMotionScriptFrame->motions[motion2] = -1;
                EBSetMotion(chara2, AddressOf(ebSetMotionScriptFrame, motions[0]));
                return 1;
            }
            loopTurned();
            ebSetMotionScriptFrame->motions[motion2] = GetStackInt(arg++);
            motion2++;
        }
    }

    // _EB_SET_KEY(RS_STACKDATA *, int): it calls GetStackFloat, GetStackInt, EBSetKey.
    DC_FUNCTION(0x196700, "_EB_SET_KEY__FP12RS_STACKDATAi", int, _EB_SET_KEY, (Pointer<ScriptStackData> args, int argCount))
    {
        Float time = GetStackFloat(args);
        int button = GetStackInt(args + 1);
        int kind = 0;
        if (argCount >= 3)
            kind = GetStackInt(args + 2);
        EBSetKey(time, button, kind);
        return 1;
    }

    // _EB_LOOP(RS_STACKDATA *, int): it calls EBLoop, SetStack.
    DC_FUNCTION(0x1967a0, "_EB_LOOP__FP12RS_STACKDATAi", int, _EB_LOOP, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args, EBLoop());
        return 1;
    }

    // _EB_INTRO_START(RS_STACKDATA *, int): it calls EBInitIntro.
    DC_FUNCTION(0x1967e0, "_EB_INTRO_START__FP12RS_STACKDATAi", int, _EB_INTRO_START, (Pointer<ScriptStackData> args, int argCount))
    {
        EBInitIntro();
        return 1;
    }

    // _EB_INTRO_LOOP(RS_STACKDATA *, int): it calls EBIntroLoop, SetStack.
    DC_FUNCTION(0x196810, "_EB_INTRO_LOOP__FP12RS_STACKDATAi", int, _EB_INTRO_LOOP, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack(args, EBIntroLoop());
        return 1;
    }

    // _EB_INTRO_END(RS_STACKDATA *, int): it calls EBExit.
    DC_FUNCTION(0x196850, "_EB_INTRO_END__FP12RS_STACKDATAi", int, _EB_INTRO_END, (Pointer<ScriptStackData> args, int argCount))
    {
        EBExit();
        return 1;
    }

    // _EB_DEBUG(RS_STACKDATA *, int): it calls GetStackInt, EBDebug.
    DC_FUNCTION(0x196880, "_EB_DEBUG__FP12RS_STACKDATAi", int, _EB_DEBUG, (Pointer<ScriptStackData> args, int argCount))
    {
        EBDebug(GetStackInt(args));
        return 1;
    }

    // _EB_FINISH_SOUND(RS_STACKDATA *, int): it calls GetStackInt, EBFinishSound.
    DC_FUNCTION(0x1968b0, "_EB_FINISH_SOUND__FP12RS_STACKDATAi", int, _EB_FINISH_SOUND, (Pointer<ScriptStackData> args, int argCount))
    {
        int fade = GetStackInt(args);
        EBFinishSound(fade, GetStackInt(args + 1));
        return 1;
    }

    // _LOAD_MAIN_CHARA(RS_STACKDATA *, int): it calls GetStackString, GetStackInt, EdLoadMainChara.
    DC_FUNCTION(0x196910, "_LOAD_MAIN_CHARA__FP12RS_STACKDATAi", int, _LOAD_MAIN_CHARA, (Pointer<ScriptStackData> args, int argCount))
    {
        int n = GetStackString(args);
        int n2 = GetStackString(args + 1);
        int n3 = GetStackInt(args + 2);
        int n4 = 0;
        if (n3 == 1)
            n4 = EdVillagerBuffer.address;
        EdLoadMainChara(n, n2, n4);
        return 1;
    }

    // _LOAD_FISHING_DATA(RS_STACKDATA *, int): it calls GetStackInt, FishingInit, FishingLoad, FishingLoadFish,
    // GetStackFloat, FishingSetRect, FishingSetWaterLevel, CEditGround::PickUpPoly and others.
    DC_FUNCTION(0x1969a0, "_LOAD_FISHING_DATA__FP12RS_STACKDATAi", int, _LOAD_FISHING_DATA, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x14050> frame;
        Pointer<BoxCorners> boxCorners(frame + 0x30);
        Pointer<uint8_t> n1_Alloc(frame + 0x50);
        int pond = GetStackInt(args);
        FishingInit();
        FishingLoad(EdVillagerBuffer, 8);
        FishingLoadFish(pond, EdVillagerBuffer, 54);
        boxCorners->minX = GetStackFloat(args + 1);
        boxCorners->minY = -1000.0f;
        boxCorners->minZ = GetStackFloat(args + 2);
        boxCorners->maxX = GetStackFloat(args + 3);
        boxCorners->maxY = 1000.0f;
        boxCorners->maxZ = GetStackFloat(args + 4);
        FishingSetRect(boxCorners);
        Float f = GetStackFloat(args + 5);
        FishingSetWaterLevel(f, GetStackFloat(args + 6));
        int pickUpPoly = 0;
        Pointer<CEditGround> ground = edEventInfo().ground;
        if (ground)
        {
            pickUpPoly = CEditGround_PickUpPoly(ground, n1_Alloc, boxCorners, 0);
            printf(0x29b100 /* "poly_num = %d\n" */, pickUpPoly);
            if (pickUpPoly >= 1025)
            {
                printf(0x29b110 /* "CPOLY OVER *****************\n" */);
                do
                {
                } while (turn(true));
            }
        }
        FishingSetCPoly(n1_Alloc, pickUpPoly);
        return 1;
    }

    // _GOTO_FISHING(RS_STACKDATA *, int): it calls GetChara, CFrame::SearchFrame, CFrame::GetWorldPosition,
    // FishLineInit.
    DC_FUNCTION(0x196b30, "_GOTO_FISHING__FP12RS_STACKDATAi", int, _GOTO_FISHING, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x40> frame;
        Pointer<FVector> out(frame + 0x20);
        Pointer<FVector> local(frame + 0x30);
        Pointer<CCharacter> chara2 = GetChara(-1);
        if (!chara2)
            return 0;
        chara2->vtable->getPositionPtr(chara2, out);
        if (chara2->rootFrame)
        {
            copyBytes(local, 0x269c40, 16);
            Pointer<CFrame> frame2 = CFrame_SearchFrame(chara2->rootFrame, 0x29b130 /* "sao" */);
            if (frame2)
                CFrame_GetWorldPosition(frame2, out, local);
            FishLineInit(out);
        }
        edEventInfo().result = 11;
        return 1;
    }

    // _INIT_FISH(RS_STACKDATA *, int): it calls GetStackFloat, FishingInitFish.
    DC_FUNCTION(0x196c00, "_INIT_FISH__FP12RS_STACKDATAi", int, _INIT_FISH, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<BoxCorners> boxCorners(frame + 0x10);
        boxCorners->minX = GetStackFloat(args);
        boxCorners->minY = 0.0f;
        boxCorners->minZ = GetStackFloat(args + 1);
        boxCorners->maxX = GetStackFloat(args + 2);
        boxCorners->minY = 0.0f;
        boxCorners->maxZ = GetStackFloat(args + 3);
        FishingInitFish(boxCorners);
        return 1;
    }

    // _EXIT_FISHING(RS_STACKDATA *, int): it calls FishingExit.
    DC_FUNCTION(0x196c80, "_EXIT_FISHING__FP12RS_STACKDATAi", int, _EXIT_FISHING, (Pointer<ScriptStackData> args, int argCount))
    {
        FishingExit();
        return 1;
    }

    // _SET_FISHING_ESA(RS_STACKDATA *, int): it calls GetStackInt, FishingLoadEsa.
    DC_FUNCTION(0x196cb0, "_SET_FISHING_ESA__FP12RS_STACKDATAi", int, _SET_FISHING_ESA, (Pointer<ScriptStackData> args, int argCount))
    {
        int item = GetStackInt(args);
        FishingLoadEsa(item, edEventInfo().itemFrames[0], 40);
        return 1;
    }
}
