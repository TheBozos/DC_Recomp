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
    DC_FUNCTION(0x1973b0, "EdEventInit__FiP14CDataAlloc2<1>Pc", int, EdEventInit, (int event2, int alloc, int script))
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
                for (int i2 = 0; turn(i2 < 8); i2++)
                    mesWin->numbers[i2] = 0;
                mesWin->number = 0;
                mesWin->numberSigned = 0;
                mesWin->numberZero = 1;
                mesWin->numberNarrow = 0;
                mesWin->extraW = -1;
                mesWin->extraH = -1;
                mesWin->cursorLine = -1;
                mesWin->cursorY = 0;
                mesWin->cursorOnly = 0;
                for (int i2 = 0; turn(i2 < 10); i2++)
                {
                    mesWin->lines[i2].x = -1;
                    mesWin->lines[i2].y = -1;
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
    DC_FUNCTION(0x196cf0, "EdSetEventScript__FPcPcP14CDataAlloc2<1>", void, EdSetEventScript, (int script, int messages, int alloc))
    {
        World &w = world();
        int n = messages;
        if (!script)
        {
            w.edEventScriptSet = 0;
            return;
        }
        w.edEventScriptSet = 1;
        int n1_Alloc = CDataAlloc2_1_Alloc(alloc, 64);
        CRunScript_load(g_EdEventScript, script, n1_Alloc, 128, CDataAlloc2_1_Alloc(alloc, 384), 512);
        if (!n)
            n = script + *Pointer<uint32_t>(script + 20);
        int mesWin = edEventInfo().mesWin[1].address;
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
    DC_FUNCTION(0x18bf40, "_SKIP__FP12RS_STACKDATAi", int, _SKIP, (int args, int count))
    {
        world().edSkip = GetStackInt(args);
        return 1;
    }

    // int _CLEAR_VILLAGER_BUFF(RS_STACKDATA *args, int count): the villager buffer (0x1D1B360) set back to the
    // event script's stack (its base + 16 x its used count, the free count less it), its fill 0; 1.
    DC_FUNCTION(0x18d4b0, "_CLEAR_VILLAGER_BUFF__FP12RS_STACKDATAi", int, _CLEAR_VILLAGER_BUFF, (int args, int count))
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
        for (int i = 0; turn(i < edEventInfo().villagerCount); i++)
        {
            int n = i * 5280;
            Pointer<CCharacter> character2(edEventInfo().villagers + n);
            callAt<void>(character2->vtable->initialize, character2);
            CCharacter_InitializeTexAnime(edEventInfo().villagers + n, anime_data, 320);
            CTextureManager_DeleteTextureBlock(TexManager, edEventInfo().charaBlockBase + i);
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
    DC_FUNCTION(0x18c2f0, "_ACTIVE_FILE_BUFFER__FP12RS_STACKDATAi", int, _ACTIVE_FILE_BUFFER, (int args, int count))
    {
        World &w = world();
        w.edActiveFile = GetStackInt(args);
        w.edActiveBuffer = GetStackInt(args + 8);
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
        for (int i = 0; turn(i <= 0); i++)
            g_EdEventInfo->itemFrames[i] = nullptr;
        CCharacter_Initialize(SceneData);
        for (int i = 0; turn(i < 16); i++)
        {
            int sprite = GetSprite(i);
            if (!sprite)
                break;
            InitSprite(sprite);
        }
        ClearObjAnime(-1);
        edEventInfo().windW = -1.0f;
        edEventInfo().soundOffCount = 0;
    }

    // int _GET_DUNGEON_FLOOR(RS_STACKDATA *ret, int count): the dungeon floor onto the script's stack; 1.
    DC_FUNCTION(0x18c0c0, "_GET_DUNGEON_FLOOR__FP12RS_STACKDATAi", int, _GET_DUNGEON_FLOOR, (int ret, int count))
    {
        SetStack(ret, world().dungeonFloor);
        return 1;
    }

    // int _GET_OLD_MAPNO(RS_STACKDATA *ret, int count): the map main ran before this one (mainOldMap) plus 1 onto
    // the script's stack (SetStack); 1.
    DC_FUNCTION(0x18c060, "_GET_OLD_MAPNO__FP12RS_STACKDATAi", int, _GET_OLD_MAPNO, (int ret, int count))
    {
        SetStack(ret, world().mainOldMap + 1);
        return 1;
    }

    // int _WORLD_MAP(RS_STACKDATA *ret, int count): when its argument is a script variable (its first word 3) the
    // world map opened: the variable's address (+ 4) kept for the pick (edWorldMapResult: EdEventMode writes the
    // map's number + 1 there when it closes) and the event menu's kind 7; 1. Otherwise 0.
    DC_FUNCTION(0x18bf00, "_WORLD_MAP__FP12RS_STACKDATAi", int, _WORLD_MAP, (Pointer<ScriptStackData> ret, int count))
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
    DC_FUNCTION(0x1934d0, "_DRAW_THUNDER__FP12RS_STACKDATAi", int, _DRAW_THUNDER, (int args, int count))
    {
        world().edThunder = GetStackInt(args);
        return 1;
    }

    // int _SYNC_CAMERA_POS_OBJ(RS_STACKDATA *args, int count): the camera's place follows the object handle of the
    // argument (GetStackInt, GetObjHandle: edCamPosObject, which EdEventMode reads); 1.
    DC_FUNCTION(0x192b20, "_SYNC_CAMERA_POS_OBJ__FP12RS_STACKDATAi", int, _SYNC_CAMERA_POS_OBJ, (int args, int count))
    {
        world().edCamPosObject = GetObjHandle(GetStackInt(args));
        return 1;
    }

    // int _RELEASE_CAMERA_POS_OBJ(RS_STACKDATA *args, int count): edCamPosObject cleared; 1.
    DC_FUNCTION(0x192b60, "_RELEASE_CAMERA_POS_OBJ__FP12RS_STACKDATAi", int, _RELEASE_CAMERA_POS_OBJ, (int args, int count))
    {
        world().edCamPosObject = 0;
        return 1;
    }

    // int _SYNC_CAMERA_REF_CHARA(RS_STACKDATA *args, int count): the camera looks at the character of the argument
    // (GetChara: edCamRefChara); with 4 arguments the offset (0x1D3EF80..88) from the next three floats, else 0; 1.
    DC_FUNCTION(0x192980, "_SYNC_CAMERA_REF_CHARA__FP12RS_STACKDATAi", int, _SYNC_CAMERA_REF_CHARA, (int args, int count2))
    {
        int n = args + 8;
        world().edCamRefChara = Pointer<CCharacter>(GetChara(GetStackInt(args)));
        if (count2 != 4)
        {
            syncCameraRefOffset().x = 0.0f;
            syncCameraRefOffset().y = 0.0f;
            syncCameraRefOffset().z = 0.0f;
            return 1;
        }
        int n2 = n + 8;
        syncCameraRefOffset().x = GetStackFloat(n);
        syncCameraRefOffset().y = GetStackFloat(n2);
        syncCameraRefOffset().z = GetStackFloat(n2 + 8);
        return 1;
    }

    // int _RELEASE_CAMERA_REF_CHARA(RS_STACKDATA *args, int count): edCamRefChara cleared; 1.
    DC_FUNCTION(0x192a40, "_RELEASE_CAMERA_REF_CHARA__FP12RS_STACKDATAi", int, _RELEASE_CAMERA_REF_CHARA, (int args, int count))
    {
        world().edCamRefChara = nullptr;
        return 1;
    }

    // int _SYNC_CAMERA_REF_OBJ(RS_STACKDATA *args, int count): the camera looks at the object handle of the argument
    // (GetObjHandle: edCamRefObject); with 4 arguments the offset (0x1D3EF80..88) from the next three floats, else 0;
    // 1.
    DC_FUNCTION(0x192a50, "_SYNC_CAMERA_REF_OBJ__FP12RS_STACKDATAi", int, _SYNC_CAMERA_REF_OBJ, (int args, int count2))
    {
        int n = args + 8;
        world().edCamRefObject = GetObjHandle(GetStackInt(args));
        if (count2 != 4)
        {
            syncCameraRefOffset().x = 0.0f;
            syncCameraRefOffset().y = 0.0f;
            syncCameraRefOffset().z = 0.0f;
            return 1;
        }
        int n2 = n + 8;
        syncCameraRefOffset().x = GetStackFloat(n);
        syncCameraRefOffset().y = GetStackFloat(n2);
        syncCameraRefOffset().z = GetStackFloat(n2 + 8);
        return 1;
    }

    // int _RELEASE_CAMERA_REF_OBJ(RS_STACKDATA *args, int count): edCamRefObject cleared; 1.
    DC_FUNCTION(0x192b10, "_RELEASE_CAMERA_REF_OBJ__FP12RS_STACKDATAi", int, _RELEASE_CAMERA_REF_OBJ, (int args, int count))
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
        int n = args.address + 8;
        int i;
        for (i = 0; turn(i < count2 - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            gotoUseItemScriptFrame->items[i] = GetStackInt(n2);
        }
        gotoUseItemScriptFrame->items[i] = -1;
        EdUseItemInit();
        EdSetUseItem(AddressOf(gotoUseItemScriptFrame, items[0]));
        w.edScriptMenu = 5;
        return 1;
    }

    // int _GOTO_CHANGE_ESA(RS_STACKDATA *args, int count): as _GOTO_USE_ITEM with the baits' list (0x269AE0, 32
    // words) and menu 9; 1, else 0.
    DC_FUNCTION(0x18c1c0, "_GOTO_CHANGE_ESA__FP12RS_STACKDATAi", int, _GOTO_CHANGE_ESA, (Pointer<ScriptStackData> args, int count))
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
DC_FUNCTION(0x18bec0, "_NAME_REGISTRY__FP12RS_STACKDATAi", int, _NAME_REGISTRY, (int a0, int a1))
    {
        EdSetNameRegChara(GetStackInt(a0));
        world().edScriptMenu = 6;
        return 1;
    }

    // int _GOTO_FP_CHANGE(RS_STACKDATA *, int): the town menu 8 (the FP exchange).
    DC_FUNCTION(0x18c180, "_GOTO_FP_CHANGE__FP12RS_STACKDATAi", int, _GOTO_FP_CHANGE, (int a0, int a1))
    {
        world().edScriptMenu = 8;
        return 1;
    }

    // int _GOTO_FISH_RANKING(RS_STACKDATA *, int): the town menu 10 (the fishing ranking).
    DC_FUNCTION(0x18c1a0, "_GOTO_FISH_RANKING__FP12RS_STACKDATAi", int, _GOTO_FISH_RANKING, (int a0, int a1))
    {
        world().edScriptMenu = 10;
        return 1;
    }

    // int _SET_CAMERA(RS_STACKDATA *, int): the town camera from the stack (its place, target, character).
    DC_FUNCTION(0x191a50, "_SET_CAMERA__FP12RS_STACKDATAi", int, _SET_CAMERA, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        Pointer<decomp::CCamera> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        GetPosition(a0, vector);
        GetPosition(a0 + 24, vector2);
        Float stackFloat = GetStackFloat(a0 + 48);
        world().edFollowChara = nullptr;
        CCameraFollow_FollowOff(camera2);
        CCamera_SetNextPos(camera2, 0, vector->x, vector->y, vector->z);
        CCamera_SetNextRef(camera2, 0, vector2->x, vector2->y, vector2->z);
        CCamera_SetSpeed(camera2, stackFloat);
        if (stackFloat <= 1.0f)
        {
            CCamera_SetPos(camera2, vector);
            CCamera_SetRef(camera2, vector2);
            callAt<void>(camera2->vtable->step, camera2, -1);
        }
        return 1;
    }

    // int _SET_CAMERA_POS(RS_STACKDATA *, int): the town camera's place from the stack.
    DC_FUNCTION(0x191b80, "_SET_CAMERA_POS__FP12RS_STACKDATAi", int, _SET_CAMERA_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int camera2 = edEventInfo().camera.address;
        if (!camera2)
            return 0;
        world().edFollowChara = nullptr;
        CCameraFollow_FollowOff(camera2);
        GetPosition(a0, vector);
        CCamera_SetNextPos(camera2, 0, vector->x, vector->y, vector->z);
        return 1;
    }

    // int _SET_CAMERA_REF(RS_STACKDATA *, int): the town camera's target from the stack.
    DC_FUNCTION(0x191c90, "_SET_CAMERA_REF__FP12RS_STACKDATAi", int, _SET_CAMERA_REF, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int camera2 = edEventInfo().camera.address;
        if (!camera2)
            return 0;
        world().edFollowChara = nullptr;
        CCameraFollow_FollowOff(camera2);
        GetPosition(a0, vector);
        CCamera_SetNextRef(camera2, 0, vector->x, vector->y, vector->z);
        return 1;
    }

    // int _SET_FOLLOW_CAMERA(RS_STACKDATA *, int): the follow camera on a character (edFollowChara), its angle, height
    // and distance from the stack.
    DC_FUNCTION(0x191e00, "_SET_FOLLOW_CAMERA__FP12RS_STACKDATAi", int, _SET_FOLLOW_CAMERA, (Pointer<ScriptStackData> a0, int a1))
    {
        Frame<0x80> frame;
        Pointer<SetFollowCameraFrame> setFollowCameraFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        World &w = world();
        Pointer<decomp::CCamera> camera2 = edEventInfo().camera;
        if (!camera2)
            return 0;
        int n;
        if (a0->type)
        {
            GetPosition(a0, vector);
            n = a0.address + 24;
            w.edFollowChara = nullptr;
        }
        else
        {
            n = a0.address + 8;
            int stackInt = GetStackInt(a0);
            if (stackInt == -1)
                w.edFollowChara = edEventInfo().player;
            else
                w.edFollowChara = Pointer<CCharacter>(GetNPC(stackInt));
            Pointer<CCharacter> edFollowChara = w.edFollowChara;
            if (edFollowChara)
                callAt<void>(edFollowChara->vtable->getPositionPtr, edFollowChara, vector);
        }
        for (int i = 0; turn(i < 4); i++)
        {
            int n2 = n;
            n = n2 + 8;
            setFollowCameraFrame->args[i] = GetStackFloat(n2);
        }
        setFollowCameraFrame->rot.y = setFollowCameraFrame->args[2];
        GetWorldRot(vector2, vector2);
        CCameraFollow_FollowOn(camera2);
        Float y4 = vector->y;
        Float z = vector->z;
        CCameraFollow_SetFollow(camera2, vector->x, y4, z);
        CCameraFollow_SetHeight(camera2, setFollowCameraFrame->args[0]);
        CCameraFollow_SetDistance(camera2, setFollowCameraFrame->args[1]);
        CCameraFollow_SetAngle(camera2, vector2->y);
        CCameraFollow_SetAngleSoon(camera2, vector2->y);
        Float args = setFollowCameraFrame->args[3];
        CCamera_SetSpeed(camera2, args);
        if (args <= 1.0f)
            callAt<void>(camera2->vtable->step, camera2, -1, Float(args), Float(y4), Float(z));
        CCameraFollow_FollowOn(camera2);
        return 1;
    }

    // int _CAMERA_STEP(RS_STACKDATA *, int): the town camera's step speed from the stack.
    DC_FUNCTION(0x192140, "_CAMERA_STEP__FP12RS_STACKDATAi", int, _CAMERA_STEP, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        World &w = world();
        int camera2 = edEventInfo().camera.address;
        if (!camera2)
            return 1;
        Pointer<CCharacter> edFollowChara = w.edFollowChara;
        if (edFollowChara)
        {
            callAt<void>(edFollowChara->vtable->getPositionPtr, edFollowChara, vector);
            CCameraFollow_SetFollow(camera2, vector->x, vector->y + 0.8f * w.edFollowChara->shopTalkScale, vector->z);
        }
        return 1;
    }

    // int _CHECK_PLACE(RS_STACKDATA *, int): the script's CHECK_PLACE: inside a house or not.
    DC_FUNCTION(0x1907d0, "_CHECK_PLACE__FP12RS_STACKDATAi", int, _CHECK_PLACE, (int a0, int a1))
    {
        SetStack(a0, world().edInterior);
        return 1;
    }

    // int _SET_OUT_BGM_NO(RS_STACKDATA *, int): the script's SET_OUT_BGM_NO: the music before going in kept.
    DC_FUNCTION(0x195e30, "_SET_OUT_BGM_NO__FP12RS_STACKDATAi", int, _SET_OUT_BGM_NO, (int a0, int a1))
    {
        world().edBeforeInBgm = GetStackInt(a0);
        return 1;
    }

    // int _GET_OUT_BGM_NO(RS_STACKDATA *, int): the script's GET_OUT_BGM_NO.
    DC_FUNCTION(0x195e60, "_GET_OUT_BGM_NO__FP12RS_STACKDATAi", int, _GET_OUT_BGM_NO, (int a0, int a1))
    {
        SetStack(a0, world().edBeforeInBgm);
        return 1;
    }

    // int _LOAD_BGM(RS_STACKDATA *, int): the script's LOAD_BGM.
    DC_FUNCTION(0x195c70, "_LOAD_BGM__FP12RS_STACKDATAi", int, _LOAD_BGM, (int a0, int a1))
    {
        StartReadBG();
        int stackInt = GetStackInt(a0);
        return SndBgmLoadBG(stackInt, world().readBuffer, 0);
    }

    // int _LOAD_SOUND_SET(RS_STACKDATA *, int): the script's LOAD_SOUND_SET.
    DC_FUNCTION(0x195bd0, "_LOAD_SOUND_SET__FP12RS_STACKDATAi", int, _LOAD_SOUND_SET, (int a0, int a1))
    {
        StartReadBG();
        int stackInt = GetStackInt(a0);
        return SndSoundLoadBG(stackInt, world().readBuffer, 0);
    }

    // int _LOAD_VOICE_SET(RS_STACKDATA *, int): the script's LOAD_VOICE_SET.
    DC_FUNCTION(0x195c20, "_LOAD_VOICE_SET__FP12RS_STACKDATAi", int, _LOAD_VOICE_SET, (int a0, int a1))
    {
        StartReadBG();
        int stackInt = GetStackInt(a0);
        return SndVoiceLoadBG(stackInt, world().readBuffer, 0);
    }

    // int _LOAD_SPECIAL_SE(RS_STACKDATA *, int): the script's LOAD_SPECIAL_SE.
    DC_FUNCTION(0x196230, "_LOAD_SPECIAL_SE__FP12RS_STACKDATAi", int, _LOAD_SPECIAL_SE, (int a0, int a1))
    {
        StartReadBG();
        int stackInt = GetStackInt(a0);
        SndSPSeLoadBG(stackInt, world().readBuffer, 0);
        return 1;
    }

    // int _LOAD_ITEM_FILE(RS_STACKDATA *, int): the script's LOAD_ITEM_FILE.
    DC_FUNCTION(0x18da50, "_LOAD_ITEM_FILE__FP12RS_STACKDATAi", int, _LOAD_ITEM_FILE, (int a0, int a1))
    {
        Frame<0x130> frame;
        Pointer<LoadItemFileScriptFrame> loadItemFileScriptFrame(frame + 0x0);
        Pointer<FileSize> fileSize(frame + 0x12c);
        EdGetItemFile(GetStackInt(a0), AddressOf(loadItemFileScriptFrame, mdsPath[0]), AddressOf(loadItemFileScriptFrame, imgPath[0]));
        if (!loadItemFileScriptFrame->mdsPath[0] || !loadItemFileScriptFrame->imgPath[0])
            return 0;
        StartReadBG();
        int readBuffer = world().readBuffer;
        LoadFileBG(AddressOf(loadItemFileScriptFrame, imgPath[0]), readBuffer, fileSize);
        LoadFileBG(AddressOf(loadItemFileScriptFrame, mdsPath[0]), readBuffer + (((((fileSize->size >> 6) + 1) << 6) >> 4) << 4), fileSize);
        return 1;
    }

    // int _GET_OBJ_POS(RS_STACKDATA *, int): the town script's GET_OBJ_POS: an object's position.
    DC_FUNCTION(0x190f50, "_GET_OBJ_POS__FP12RS_STACKDATAi", int, _GET_OBJ_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        if (a1 < 4)
            return 0;
        get_obj_pos(objHandle, vector);
        int n2 = n + 8;
        SetStack2(n, vector->x);
        SetStack2(n2, vector->y);
        SetStack2(n2 + 8, vector->z);
        return 1;
    }

    // _INITIALIZE(RS_STACKDATA *, int): it calls EdInitEventParam.
    DC_FUNCTION(0x18bd70, "_INITIALIZE__FP12RS_STACKDATAi", int, _INITIALIZE, (int a0, int a1))
    {
        EdInitEventParam();
        return 1;
    }

    // _EXIT_CODE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18bda0, "_EXIT_CODE__FP12RS_STACKDATAi", int, _EXIT_CODE, (int a0, int a1))
    {
        edEventInfo().exitCode = GetStackInt(a0);
        return 1;
    }

    // _DRAW_EXCLAMATION_MARK(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18bdd0, "_DRAW_EXCLAMATION_MARK__FP12RS_STACKDATAi", int, _DRAW_EXCLAMATION_MARK, (int a0, int a1))
    {
        edEventInfo().exclamationMark = 1;
        return 1;
    }

    // _GOTO_OUTSIDE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18bf70, "_GOTO_OUTSIDE__FP12RS_STACKDATAi", int, _GOTO_OUTSIDE, (int a0, int a1))
    {
        edEventInfo().outsideNo = GetStackInt(a0);
        edEventInfo().result = 7;
        return 1;
    }

    // _FINISH(RS_STACKDATA *, int): it calls EdEventAllClear.
    DC_FUNCTION(0x18bfb0, "_FINISH__FP12RS_STACKDATAi", int, _FINISH, (int a0, int a1))
    {
        EdEventAllClear();
        return 1;
    }

    // _MAP_JUMP(RS_STACKDATA *, int): it calls GetStackInt, MapJump.
    DC_FUNCTION(0x18bfe0, "_MAP_JUMP__FP12RS_STACKDATAi", int, _MAP_JUMP, (int a0, int a1))
    {
        int n = a0 + 8;
        int n2 = GetStackInt(a0) - 1;
        int stackInt = -1;
        if (a1 >= 2)
            stackInt = GetStackInt(n);
        MapJump(n2, stackInt);
        edEventInfo().result = 8;
        return 1;
    }

    // _SET_DUNGEON_FLOOR(RS_STACKDATA *, int): it calls GetStackInt, BtSetMapJumpFloor.
    DC_FUNCTION(0x18c090, "_SET_DUNGEON_FLOOR__FP12RS_STACKDATAi", int, _SET_DUNGEON_FLOOR, (int a0, int a1))
    {
        BtSetMapJumpFloor(GetStackInt(a0));
        return 1;
    }

    // _FADEOUT_TO_EVENT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18c0f0, "_FADEOUT_TO_EVENT__FP12RS_STACKDATAi", int, _FADEOUT_TO_EVENT, (int a0, int a1))
    {
        edEventInfo().fadeoutEvent = GetStackInt(a0);
        return 1;
    }

    // _MAP_JUMP_BGM_STOP(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18c120, "_MAP_JUMP_BGM_STOP__FP12RS_STACKDATAi", int, _MAP_JUMP_BGM_STOP, (int a0, int a1))
    {
        edEventInfo().mapJumpBgmStop = GetStackInt(a0);
        return 1;
    }

    // _MAP_JUMP_BGM_PLAY(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18c150, "_MAP_JUMP_BGM_PLAY__FP12RS_STACKDATAi", int, _MAP_JUMP_BGM_PLAY, (int a0, int a1))
    {
        edEventInfo().mapJumpBgmPlay = GetStackInt(a0);
        return 1;
    }

    // _SET_CURRENT_DIR(RS_STACKDATA *, int): it calls GetStackString, strcpy.
    DC_FUNCTION(0x18c250, "_SET_CURRENT_DIR__FP12RS_STACKDATAi", int, _SET_CURRENT_DIR, (int a0, int a1))
    {
        int stackString = GetStackString(a0);
        if (!stackString)
            return 0;
        strcpy(g_CurrentDir_3, stackString);
        return 1;
    }

    // _LOAD_IN_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetVillagerInfo, GetStackString,
    // EdLoadVillager, memcpy, GetPosition, GetStackFloat and others.
    DC_FUNCTION(0x18cd60, "_LOAD_IN_VILLAGER__FP12RS_STACKDATAi", int, _LOAD_IN_VILLAGER, (int a0, int a1))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        Pointer<CNPCharacter> nPC(GetNPC(stackInt));
        if (!nPC)
            return 0;
        int n2 = n + 8;
        int villagerInfo = GetVillagerInfo(GetStackInt(n));
        int n3 = n2 + 8;
        int stackString = GetStackString(n2);
        if (!stackString)
            return 0;
        nPC->textureGroup = stackInt + 54;
        EdLoadVillager(stackString, nPC, EdVillagerBuffer);
        if (!villagerInfo)
        {
            nPC->partsNo = -1;
            nPC->talkInfo = -1;
        }
        else
        {
            memcpy(EdVillagerInfo + stackInt * 144, villagerInfo, 144);
            nPC->partsNo = *Pointer<uint32_t>(villagerInfo + 72);
            nPC->talkInfo = *Pointer<uint32_t>(villagerInfo + 68);
        }
        nPC->shown = 1;
        nPC->on = 1;
        nPC->homeReady = 1;
        nPC->talkVariants = 1;
        nPC->fade = 128.0f;
        copyBytes(vector, 0x269b60, 32);
        if (a1 >= 4)
        {
            GetPosition(n3, vector);
            vector2->y = GetStackFloat(n3 + 24);
            vector2->z = 0.0f;
            vector2->x = 0.0f;
            GetWorldRot(vector2, vector2);
        }
        callAt<void>(nPC->vtable->setPositionPtr, nPC, vector);
        callAt<void>(nPC->vtable->setRotationPtr, nPC, vector2);
        nPC->motionNo = 0;
        nPC->motionFlags = 0;
        nPC->motionOverride = -1.0f;
        return 1;
    }

    // _LOAD_OUT_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetVillagerInfo, GetStackString,
    // EdLoadVillager, GetPosition, GetStackFloat, GetWorldRot.
    DC_FUNCTION(0x18cf60, "_LOAD_OUT_VILLAGER__FP12RS_STACKDATAi", int, _LOAD_OUT_VILLAGER, (int a0, int a1))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        Pointer<CNPCharacter> nPC(GetNPC(stackInt));
        if (!nPC)
            return 0;
        int n2 = n + 8;
        int villagerInfo = GetVillagerInfo(GetStackInt(n));
        int n3 = n2 + 8;
        int stackString = GetStackString(n2);
        if (!stackString)
            return 0;
        nPC->textureGroup = stackInt + 54;
        EdLoadVillager(stackString, nPC, EdVillagerBuffer);
        nPC->partsNo = -1;
        nPC->talkInfo = -1;
        if (villagerInfo)
            *Pointer<uint32_t>(villagerInfo + 68) = -1;
        nPC->shown = 1;
        nPC->on = 1;
        nPC->homeReady = 1;
        nPC->talkVariants = 0;
        nPC->fade = 128.0f;
        copyBytes(vector, 0x269b80, 32);
        if (a1 >= 4)
        {
            GetPosition(n3, vector);
            vector2->y = GetStackFloat(n3 + 24);
            vector2->z = 0.0f;
            vector2->x = 0.0f;
            GetWorldRot(vector2, vector2);
        }
        callAt<void>(nPC->vtable->setPositionPtr, nPC, vector);
        callAt<void>(nPC->vtable->setRotationPtr, nPC, vector2);
        nPC->motionNo = 0;
        nPC->motionFlags = 0;
        nPC->motionOverride = -1.0f;
        return 1;
    }

    // _LOAD_VILLAGER(RS_STACKDATA *, int): it calls EdSelectVillager, EdInitVilager, EdInitVilagerPosition.
    DC_FUNCTION(0x18d120, "_LOAD_VILLAGER__FP12RS_STACKDATAi", int, _LOAD_VILLAGER, (int a0, int a1))
    {
        edVillagerBuffer().used = 0;
        EdSelectVillager(EdVillagerInfo, edEventInfo().nowTime, world().editMapList);
        EdInitVilager(EdVillagerInfo, edEventInfo().ground, 0);
        EdInitVilagerPosition(EdVillager, EdVillagerInfo, edEventInfo().ground, 0);
        return 1;
    }

    // _CHECK_IN_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, EdCheckVillagerIn, SetStack.
    DC_FUNCTION(0x18d1a0, "_CHECK_IN_VILLAGER__FP12RS_STACKDATAi", int, _CHECK_IN_VILLAGER, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        SetStack(a0 + 8, EdCheckVillagerIn(stackInt, edEventInfo().villagerInfo + stackInt * 144));
        return 1;
    }

    // _APPEAR_VILLAGER_ON(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOn.
    DC_FUNCTION(0x18d210, "_APPEAR_VILLAGER_ON__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_ON, (int a0, int a1))
    {
        EdVillagerAppearOn(GetStackInt(a0), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_OFF(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOff.
    DC_FUNCTION(0x18d250, "_APPEAR_VILLAGER_OFF__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_OFF, (int a0, int a1))
    {
        EdVillagerAppearOff(GetStackInt(a0), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_OUT(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOut.
    DC_FUNCTION(0x18d290, "_APPEAR_VILLAGER_OUT__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_OUT, (int a0, int a1))
    {
        EdVillagerAppearOut(GetStackInt(a0), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_IN(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearIn.
    DC_FUNCTION(0x18d2d0, "_APPEAR_VILLAGER_IN__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_IN, (int a0, int a1))
    {
        EdVillagerAppearIn(GetStackInt(a0), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_MOVE(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearMove.
    DC_FUNCTION(0x18d310, "_APPEAR_VILLAGER_MOVE__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_MOVE, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        EdVillagerAppearMove(stackInt, GetStackInt(a0 + 8), 1);
        return 1;
    }

    // _DELETE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, CTextureManager::DeleteTextureBlock.
    DC_FUNCTION(0x18d370, "_DELETE_CHARA__FP12RS_STACKDATAi", int, _DELETE_CHARA, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        Pointer<CNPCharacter> nPC(GetNPC(stackInt));
        if (!nPC)
            return 0;
        int textureGroup = nPC->textureGroup;
        CTextureManager_DeleteTextureBlock(TexManager, textureGroup);
        callAt<void>(nPC->vtable->initialize, nPC, textureGroup);
        g_EdEventInfo->npcDrawOf[stackInt] = 0;
        g_EdEventInfo->npcDrawShadowOf[stackInt] = 0;
        return 1;
    }

    // _INIT_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_FUNCTION(0x18d420, "_INIT_CHARA__FP12RS_STACKDATAi", int, _INIT_CHARA, (int a0, int a1))
    {
        int n = a0;
        for (int i = 0; turn(i < a1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            Pointer<CNPCharacter> nPC(GetNPC(GetStackInt(n2)));
            if (nPC)
                callAt<void>(nPC->vtable->initialize, nPC);
        }
        return 1;
    }

    // _CLEAR_EVENT_BUFF(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18d4f0, "_CLEAR_EVENT_BUFF__FP12RS_STACKDATAi", int, _CLEAR_EVENT_BUFF, (int a0, int a1))
    {
        int used = edVillagerBuffer().used;
        edEventBuffer().base = edVillagerBuffer().base + (used << 4);
        edEventBuffer().size = edVillagerBuffer().size - used;
        edEventBuffer().used = 0;
        return 1;
    }

    // _CLEAR_EVENT_EXBUFF(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18d540, "_CLEAR_EVENT_EXBUFF__FP12RS_STACKDATAi", int, _CLEAR_EVENT_EXBUFF, (int a0, int a1))
    {
        int used = edEventBuffer().used;
        edEventExBuffer().base = edEventBuffer().base + (used << 4);
        edEventExBuffer().size = edEventBuffer().size - used;
        edEventExBuffer().used = 0;
        return 1;
    }

    // _LOAD_SCENE(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetStackString, get_pack_file, get_buffer,
    // GetStackFloat.
    DC_FUNCTION(0x18d590, "_LOAD_SCENE__FP12RS_STACKDATAi", int, _LOAD_SCENE, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        int n2 = n + 8;
        int stackString = GetStackString(n);
        if (!stackString)
            return 0;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int _buffer = get_buffer();
        int _buffer2 = get_buffer();
        callAt<void>(scene->vtable->loadPackData, scene, _pack_file, stackString, _buffer, _buffer2);
        scene->motionCamera = DmmyCamera.as<decomp::CCamera>();
        if (a1 >= 3)
            scene->motionOverride = GetStackFloat(n2);
        return 1;
    }

    // _SYNC_SCENE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetStackString, GetNPC,
    // CFrame::SearchFrame, CFrame::SetReference.
    DC_FUNCTION(0x18d6a0, "_SYNC_SCENE_CHARA__FP12RS_STACKDATAi", int, _SYNC_SCENE_CHARA, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        int stackString = GetStackString(n);
        int stackInt = GetStackInt(n + 8);
        int player = edEventInfo().player.address;
        if (stackInt >= 0)
            player = GetNPC(stackInt);
        if (!player)
            return 0;
        int rootFrame = scene->rootFrame.address;
        if (!rootFrame)
            return 0;
        int frame2 = CFrame_SearchFrame(rootFrame, stackString);
        if (!frame2)
            return 0;
        int n2 = *Pointer<uint32_t>(player + 188);
        if (!n2)
            return 0;
        CFrame_SetReference(n2, frame2);
        int n3 = *Pointer<uint32_t>(player + 192);
        if (n3)
            CFrame_SetReference(n3, frame2);
        return 1;
    }

    // _SYNC_SCENE_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, GetScene, CCameraFollow::FollowOff.
    DC_FUNCTION(0x18d7d0, "_SYNC_SCENE_CAMERA__FP12RS_STACKDATAi", int, _SYNC_SCENE_CAMERA, (int a0, int a1))
    {
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        int camera2 = edEventInfo().camera.address;
        if (camera2)
        {
            CCameraFollow_FollowOff(camera2);
            scene->motionCamera = edEventInfo().camera;
        }
        return 1;
    }

    // _RELEASE_SCENE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, CFrame::DeleteReference.
    DC_FUNCTION(0x18d850, "_RELEASE_SCENE_CHARA__FP12RS_STACKDATAi", int, _RELEASE_SCENE_CHARA, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        int player = edEventInfo().player.address;
        if (stackInt >= 0)
            player = GetNPC(stackInt);
        if (!player)
            return 0;
        int n = *Pointer<uint32_t>(player + 188);
        if (n)
            CFrame_DeleteReference(n);
        int n2 = *Pointer<uint32_t>(player + 192);
        if (n2)
            CFrame_DeleteReference(n2);
        return 1;
    }

    // _RELEASE_SCENE_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, GetScene.
    DC_FUNCTION(0x18d8e0, "_RELEASE_SCENE_CAMERA__FP12RS_STACKDATAi", int, _RELEASE_SCENE_CAMERA, (int a0, int a1))
    {
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        scene->motionCamera = DmmyCamera.as<decomp::CCamera>();
        return 1;
    }

    // _SET_SCENE_POS(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetPosition.
    DC_FUNCTION(0x18d930, "_SET_SCENE_POS__FP12RS_STACKDATAi", int, _SET_SCENE_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        GetPosition(n, vector);
        callAt<void>(scene->vtable->setPositionPtr, scene, vector);
        return 1;
    }

    // _SET_SCENE_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetRotation.
    DC_FUNCTION(0x18d9c0, "_SET_SCENE_ROT__FP12RS_STACKDATAi", int, _SET_SCENE_ROT, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        GetRotation(n, vector);
        callAt<void>(scene->vtable->setRotationPtr, scene, vector);
        return 1;
    }

    // _LOAD_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetReadBGFile, get_buffer, CDataAlloc2_1_::Alloc, memcpy,
    // CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX, LoadMDSFile.
    DC_FUNCTION(0x18db10, "_LOAD_ITEM__FP12RS_STACKDATAi", int, _LOAD_ITEM, (int a0, int a1))
    {
        Frame<0x70> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x50);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x5c);
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt > 0)
            return 0;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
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
        Pointer<ReadBGRequest> readBGFile2(GetReadBGFile(1));
        if (!readBGFile2)
            return 0;
        int _buffer = get_buffer();
        g_EdEventInfo->itemFrames[stackInt] = Pointer<CFrame>(LoadMDSFile2(readBGFile2->data, _buffer, 0, 0, 0));
        if (!g_EdEventInfo->itemFrames[stackInt])
            return 0;
        return 1;
    }

    // _SYNC_CHARA_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, CFrame::SearchFrame,
    // GetItemFrame, CFrame::SetReference.
    DC_FUNCTION(0x18dc80, "_SYNC_CHARA_ITEM__FP12RS_STACKDATAi", int, _SYNC_CHARA_ITEM, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        int n2 = n + 8;
        int stackString = GetStackString(n);
        int frame2 = 0;
        if (stackString && *Pointer<uint8_t>(stackString))
            frame2 = CFrame_SearchFrame(chara2->rootFrame, stackString);
        if (!frame2)
            frame2 = chara2->rootFrame.address;
        int itemFrame = GetItemFrame(GetStackInt(n2));
        if (!itemFrame)
            return 0;
        CFrame_SetReference(itemFrame, frame2);
        return 1;
    }

    // _RELEASE_CHARA_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetItemFrame, CFrame::DeleteReference.
    DC_FUNCTION(0x18dd60, "_RELEASE_CHARA_ITEM__FP12RS_STACKDATAi", int, _RELEASE_CHARA_ITEM, (int a0, int a1))
    {
        int itemFrame = GetItemFrame(GetStackInt(a0));
        if (!itemFrame)
            return 1;
        CFrame_DeleteReference(itemFrame);
        return 1;
    }

    // _DELETE_ITEM(RS_STACKDATA *, int): it calls GetStackInt, DeleteItemFrame, CTextureManager::DeleteTextureBlock.
    DC_FUNCTION(0x18ddb0, "_DELETE_ITEM__FP12RS_STACKDATAi", int, _DELETE_ITEM, (int a0, int a1))
    {
        DeleteItemFrame(GetStackInt(a0));
        CTextureManager_DeleteTextureBlock(TexManager, 40);
        return 1;
    }

    // _SYNC_CHARA_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, CFrame::SearchFrame,
    // CFrame::SetReference.
    DC_FUNCTION(0x18de00, "_SYNC_CHARA_CHARA__FP12RS_STACKDATAi", int, _SYNC_CHARA_CHARA, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        int n2 = n + 8;
        int stackString = GetStackString(n);
        if (!stackString)
            return 0;
        int frame2;
        if (*Pointer<uint8_t>(stackString))
            frame2 = CFrame_SearchFrame(chara2->rootFrame, stackString);
        else
            frame2 = chara2->rootFrame.address;
        int n3 = frame2;
        if (!n3)
            return 0;
        Pointer<CCharacter> chara3(GetChara(GetStackInt(n2)));
        if (!chara3)
            return 0;
        int rootFrame = chara3->rootFrame.address;
        if (!rootFrame)
            return 0;
        CFrame_SetReference(rootFrame, n3);
        int partFrame = chara3->partFrame;
        if (partFrame)
            CFrame_SetReference(partFrame, n3);
        return 1;
    }

    // _RELEASE_CHARA_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CFrame::DeleteReference.
    DC_FUNCTION(0x18df30, "_RELEASE_CHARA_CHARA__FP12RS_STACKDATAi", int, _RELEASE_CHARA_CHARA, (int a0, int a1))
    {
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        int rootFrame = chara2->rootFrame.address;
        if (rootFrame)
            CFrame_DeleteReference(rootFrame);
        int partFrame = chara2->partFrame;
        if (partFrame)
            CFrame_DeleteReference(partFrame);
        return 1;
    }

    // _GET_CHARA_POS(RS_STACKDATA *, int): it calls SetPosition.
    DC_FUNCTION(0x18dfb0, "_GET_CHARA_POS__FP12RS_STACKDATAi", int, _GET_CHARA_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        if (a1 < 3)
            return 0;
        Pointer<CCharacter> player = edEventInfo().player;
        callAt<void>(player->vtable->getPositionPtr, player, vector);
        SetPosition(a0, vector);
        return 1;
    }

    // _GET_CHARA_TALK_POS(RS_STACKDATA *, int): it calls GetScrPosFromChar, SetStack.
    DC_FUNCTION(0x18e020, "_GET_CHARA_TALK_POS__FP12RS_STACKDATAi", int, _GET_CHARA_TALK_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<GetCharaTalkPosScriptFrame> getCharaTalkPosScriptFrame(frame + 0x0);
        if (a1 < 2)
            return 0;
        GetScrPosFromChar(edEventInfo().player, AddressOf(getCharaTalkPosScriptFrame, screenPos));
        SetStack(a0, getCharaTalkPosScriptFrame->screenPos.x);
        SetStack(a0 + 8, getCharaTalkPosScriptFrame->screenPos.y);
        return 1;
    }

    // _SET_CHARA_POS(RS_STACKDATA *, int): it calls GetPosition.
    DC_FUNCTION(0x18e0a0, "_SET_CHARA_POS__FP12RS_STACKDATAi", int, _SET_CHARA_POS, (int a0, int a1))
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        GetPosition(a0, vector);
        Pointer<CCharacter> player = edEventInfo().player;
        callAt<void>(player->vtable->setPositionPtr, player, vector);
        return 1;
    }

    // _SET_CHARA_ROT(RS_STACKDATA *, int): it calls GetRotation, GetStackFloat, GetWorldRot.
    DC_FUNCTION(0x18e0f0, "_SET_CHARA_ROT__FP12RS_STACKDATAi", int, _SET_CHARA_ROT, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int i = a0;
        if (a1 == 3)
        {
            GetRotation(a0, vector);
            i += 24;
        }
        if (a1 == 1)
        {
            vector->z = 0.0f;
            vector->x = 0.0f;
            vector->y = GetStackFloat(i);
            GetWorldRot(vector, vector);
        }
        Pointer<CCharacter> player = edEventInfo().player;
        callAt<void>(player->vtable->setRotationPtr, player, vector);
        return 1;
    }

    // _GET_CHARA_ROT(RS_STACKDATA *, int): it calls SetRotation.
    DC_FUNCTION(0x18e190, "_GET_CHARA_ROT__FP12RS_STACKDATAi", int, _GET_CHARA_ROT, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        if (a1 < 3)
            return 0;
        Pointer<CCharacter> player = edEventInfo().player;
        callAt<void>(player->vtable->getRotationPtr, player, vector);
        SetRotation(a0, vector);
        return 1;
    }

    // _TURN_CHARA(RS_STACKDATA *, int): it calls GetPosition, GetStackFloat, turn_chara.
    DC_FUNCTION(0x18e200, "_TURN_CHARA__FP12RS_STACKDATAi", int, _TURN_CHARA, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        GetPosition(a0, vector);
        Float stackFloat = GetStackFloat(a0 + 24);
        turn_chara(edEventInfo().player, vector, stackFloat);
        return 1;
    }

    // _GET_NPC_TALK_POS(RS_STACKDATA *, int): it calls GetStackInt, _GET_CHARA_TALK_POS, GetScrPosFromChar, SetStack.
    DC_FUNCTION(0x18e260, "_GET_NPC_TALK_POS__FP12RS_STACKDATAi", int, _GET_NPC_TALK_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<GetNpcTalkPosScriptFrame> getNpcTalkPosScriptFrame(frame + 0x0);
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt == -1)
            return _GET_CHARA_TALK_POS(n, a1 - 1);
        if (stackInt < 0 || stackInt >= edEventInfo().villagerCount)
            return 0;
        int n2 = stackInt * 33;
        GetScrPosFromChar(edEventInfo().villagers + n2 * 160, AddressOf(getNpcTalkPosScriptFrame, screenPos));
        SetStack(n, getNpcTalkPosScriptFrame->screenPos.x);
        SetStack(n + 8, getNpcTalkPosScriptFrame->screenPos.y);
        return 1;
    }

    // _GET_NPC_POS(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack, SetPosition.
    DC_FUNCTION(0x18e350, "_GET_NPC_POS__FP12RS_STACKDATAi", int, _GET_NPC_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        if (a1 < 4)
            return 0;
        int n = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        callAt<void>(chara2->vtable->getPositionPtr, chara2, vector);
        Pointer<CFrame> rootFrame = chara2->rootFrame;
        if (!rootFrame || !rootFrame->parent)
        {
            SetPosition(n, vector);
            return 1;
        }
        int n2 = n + 8;
        SetStack2(n, vector->x);
        SetStack2(n2, vector->y);
        SetStack2(n2 + 8, vector->z);
        return 1;
    }

    // _SET_NPC_POS(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat, GetPosition.
    DC_FUNCTION(0x18e450, "_SET_NPC_POS__FP12RS_STACKDATAi", int, _SET_NPC_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        Pointer<CFrame> rootFrame = chara2->rootFrame;
        if (!rootFrame || !rootFrame->parent)
        {
            GetPosition(n, vector);
            callAt<void>(chara2->vtable->setPositionPtr, chara2, vector);
            return 1;
        }
        int n2 = n + 8;
        vector->x = GetStackFloat(n);
        vector->y = GetStackFloat(n2);
        vector->z = GetStackFloat(n2 + 8);
        vector->w = 1.0f;
        callAt<void>(chara2->vtable->setPositionPtr, chara2, vector);
        return 1;
    }

    // _SET_NPC_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat, GetRotation, GetWorldRot.
    DC_FUNCTION(0x18e550, "_SET_NPC_ROT__FP12RS_STACKDATAi", int, _SET_NPC_ROT, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x50);
        int i = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        int parent = 0;
        Pointer<CFrame> rootFrame = chara2->rootFrame;
        if (rootFrame)
            parent = rootFrame->parent.address;
        if (a1 == 4)
        {
            if (parent)
            {
                int n = i;
                int n2 = n + 8;
                vector->x = GetStackFloat(n);
                int n3 = n2 + 8;
                vector->y = GetStackFloat(n2);
                i = n3 + 8;
                vector->z = GetStackFloat(n3);
            }
            else
            {
                GetRotation(i, vector);
                i += 24;
            }
        }
        if (a1 == 2)
        {
            vector->z = 0.0f;
            vector->x = 0.0f;
            vector->y = GetStackFloat(i);
            if (!parent)
                GetWorldRot(vector, vector);
        }
        callAt<void>(chara2->vtable->setRotationPtr, chara2, vector);
        return 1;
    }

    // _GET_NPC_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack, SetRotation.
    DC_FUNCTION(0x18e6a0, "_GET_NPC_ROT__FP12RS_STACKDATAi", int, _GET_NPC_ROT, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        if (a1 < 4)
            return 0;
        int n = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        callAt<void>(chara2->vtable->getRotationPtr, chara2, vector);
        Pointer<CFrame> rootFrame = chara2->rootFrame;
        if (!rootFrame || !rootFrame->parent)
        {
            SetRotation(n, vector);
            return 1;
        }
        int n2 = n + 8;
        SetStack2(n, vector->x);
        SetStack2(n2, vector->y);
        SetStack2(n2 + 8, vector->z);
        return 1;
    }

    // _SET_NPC_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat.
    DC_FUNCTION(0x18e7a0, "_SET_NPC_SCALE__FP12RS_STACKDATAi", int, _SET_NPC_SCALE, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CNPCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        int n2 = n + 8;
        Float stackFloat = GetStackFloat(n);
        if (a1 == 2)
            callAt<void>(chara2->vtable->setScaleXyz, chara2, Float(stackFloat), Float(stackFloat), Float(stackFloat));
        else
        {
            Float stackFloat2 = GetStackFloat(n2);
            Float stackFloat3 = GetStackFloat(n2 + 8);
            callAt<void>(chara2->vtable->setScaleXyz, chara2, Float(stackFloat), Float(stackFloat2), Float(stackFloat3));
        }
        return 1;
    }

    // _GET_NPC_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack.
    DC_FUNCTION(0x18e880, "_GET_NPC_SCALE__FP12RS_STACKDATAi", int, _GET_NPC_SCALE, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        int n = a0 + 8;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(a0)));
        if (!chara2)
            return 0;
        callAt<void>(chara2->vtable->getScale, chara2, vector);
        int n2 = n + 8;
        SetStack2(n, vector->x);
        SetStack2(n2, vector->y);
        SetStack2(n2 + 8, vector->z);
        return 1;
    }

    // _NPC_POS_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18e920, "_NPC_POS_INIT__FP12RS_STACKDATAi", int, _NPC_POS_INIT, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<uint32_t> values(frame + 0x50);
        int n = a0;
        copyBytes(values, 0x269ba0, 16);
        for (int i = 0; turn(i < a1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            Pointer<CCharacter> chara2(GetChara(GetStackInt(n2)));
            if (chara2)
            {
                callAt<void>(chara2->vtable->setPositionPtr, chara2, values);
                callAt<void>(chara2->vtable->setRotationPtr, chara2, values);
            }
        }
        return 1;
    }

    // _CHECK_MES_COMPLETE(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_FUNCTION(0x1900c0, "_CHECK_MES_COMPLETE__FP12RS_STACKDATAi", int, _CHECK_MES_COMPLETE, (int a0, int a1))
    {
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        SetStack(n, ClsMes_State(mes) == 3);
        return 1;
    }

    // _CHECK_MES_WAIT(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_FUNCTION(0x190150, "_CHECK_MES_WAIT__FP12RS_STACKDATAi", int, _CHECK_MES_WAIT, (int a0, int a1))
    {
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        SetStack(n, ClsMes_State(mes) == 5);
        return 1;
    }

    // _CHECK_MES(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_FUNCTION(0x1901e0, "_CHECK_MES__FP12RS_STACKDATAi", int, _CHECK_MES, (int a0, int a1))
    {
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        SetStack(n, !ClsMes_State(mes));
        return 1;
    }

    // _SET_MES_FUKIDASHI(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::SetMesFukidashi.
    DC_FUNCTION(0x190270, "_SET_MES_FUKIDASHI__FP12RS_STACKDATAi", int, _SET_MES_FUKIDASHI, (int a0, int a1))
    {
        int n = a0 + 8;
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        ClsMes_SetMesFukidashi(mes, GetStackInt(n));
        return 1;
    }

    // _ITEM_GET_MES(RS_STACKDATA *, int): it calls GetStackInt, GetAddAttachItem, ItemGetMes.
    DC_FUNCTION(0x1902f0, "_ITEM_GET_MES__FP12RS_STACKDATAi", int, _ITEM_GET_MES, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = -1;
        if (GetAddAttachItem(stackInt))
            stackInt2 = 3;
        if (a1 == 2)
            stackInt2 = GetStackInt(n);
        ItemGetMes(stackInt, stackInt2, 40, 1);
        return 1;
    }

    // _INIT_SYS_MES(RS_STACKDATA *, int): it calls ClearSystemMes.
    DC_FUNCTION(0x190390, "_INIT_SYS_MES__FP12RS_STACKDATAi", int, _INIT_SYS_MES, (int a0, int a1))
    {
        ClearSystemMes();
        return 1;
    }

    // _SKILL_GET_MES(RS_STACKDATA *, int): it calls GetStackInt, TecGetMes.
    DC_FUNCTION(0x1903c0, "_SKILL_GET_MES__FP12RS_STACKDATAi", int, _SKILL_GET_MES, (int a0, int a1))
    {
        TecGetMes(GetStackInt(a0), 40);
        return 1;
    }

    // _ADD_MAXITEM_MES(RS_STACKDATA *, int): it calls GetStackInt, EdAddMaxItem, MaxUpMes.
    DC_FUNCTION(0x190400, "_ADD_MAXITEM_MES__FP12RS_STACKDATAi", int, _ADD_MAXITEM_MES, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        if (stackInt < 0)
            stackInt = EdAddMaxItem(0);
        MaxUpMes(stackInt, 40);
        return 1;
    }

    // _CHECK_COMPLETE_PARTS(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::CheckComplete, SetStack.
    DC_FUNCTION(0x190450, "_CHECK_COMPLETE_PARTS__FP12RS_STACKDATAi", int, _CHECK_COMPLETE_PARTS, (int a0, int a1))
    {
        if (a1 < 2)
            return 0;
        SetStack(a0 + 8, CEditPartsInfo_CheckComplete(g_EditPartsInfo, GetStackInt(a0)));
        return 1;
    }

    // _GET_EDIT_PARTS_POS(RS_STACKDATA *, int): it calls GetStackInt, CEditGround::GetPartsObject,
    // CMapParts::GetPosition, SetStack.
    DC_FUNCTION(0x1904c0, "_GET_EDIT_PARTS_POS__FP12RS_STACKDATAi", int, _GET_EDIT_PARTS_POS, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        Pointer<CMapParts> partsObject(CEditGround_GetPartsObject(edEventInfo().ground, stackInt));
        if (!partsObject)
            return 0;
        if (a1 < 4)
            return 0;
        CMapParts_GetPosition(partsObject, vector);
        callAt<void>(partsObject->vtable->getRotationPtr, partsObject, vector2);
        int n2 = n + 8;
        SetStack2(n, vector->x);
        int n3 = n2 + 8;
        SetStack2(n2, vector->y);
        int n4 = n3 + 8;
        SetStack2(n3, vector->z);
        if (a1 == 7)
        {
            int n5 = n4 + 8;
            SetStack2(n4, vector2->x);
            SetStack2(n5, vector2->y);
            SetStack2(n5 + 8, vector2->z);
        }
        return 1;
    }

    // _GET_NOW_TIME(RS_STACKDATA *, int): it calls EdGetTime, SetStack.
    DC_FUNCTION(0x1905f0, "_GET_NOW_TIME__FP12RS_STACKDATAi", int, _GET_NOW_TIME, (int a0, int a1))
    {
        SetStack(a0, EdGetTime(edEventInfo().nowTime));
        return 1;
    }

    // _SET_CLOCK(RS_STACKDATA *, int): it calls GetStackFloat, EdSetClock.
    DC_FUNCTION(0x190640, "_SET_CLOCK__FP12RS_STACKDATAi", int, _SET_CLOCK, (int a0, int a1))
    {
        EdSetClock(GetStackFloat(a0));
        return 1;
    }

    // _GET_CLOCK(RS_STACKDATA *, int): it calls EdGetClock, SetStack.
    DC_FUNCTION(0x190670, "_GET_CLOCK__FP12RS_STACKDATAi", int, _GET_CLOCK, (int a0, int a1))
    {
        SetStack2(a0, EdGetClock());
        return 1;
    }

    // _SGET_CMP_EVENT(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::GetCompEvent, SetStack.
    DC_FUNCTION(0x1906b0, "_SGET_CMP_EVENT__FP12RS_STACKDATAi", int, _SGET_CMP_EVENT, (int a0, int a1))
    {
        SetStack(a0 + 8, CEditPartsInfo_GetCompEvent(g_EditPartsInfo, GetStackInt(a0)));
        return 1;
    }

    // _SSET_CMP_EVENT(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::SetCompEvent.
    DC_FUNCTION(0x190710, "_SSET_CMP_EVENT__FP12RS_STACKDATAi", int, _SSET_CMP_EVENT, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        CEditPartsInfo_SetCompEvent(g_EditPartsInfo, stackInt, GetStackInt(a0 + 8));
        return 1;
    }

    // _SCHECK_REQUEST(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::GetRequest, SetStack.
    DC_FUNCTION(0x190770, "_SCHECK_REQUEST__FP12RS_STACKDATAi", int, _SCHECK_REQUEST, (int a0, int a1))
    {
        SetStack(a0 + 8, CEditPartsInfo_GetRequest(g_EditPartsInfo, GetStackInt(a0)));
        return 1;
    }

    // _CHECK_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, EdCheckVillager, SetStack.
    DC_FUNCTION(0x190800, "_CHECK_VILLAGER__FP12RS_STACKDATAi", int, _CHECK_VILLAGER, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        SetStack(a0 + 8, EdCheckVillager(stackInt, edEventInfo().villagerInfo + stackInt * 144, edEventInfo().ground));
        return 1;
    }

    // _DELETE_ROBO_PARTS(RS_STACKDATA *, int): it calls EdDeleteE05RoboParts.
    DC_FUNCTION(0x190870, "_DELETE_ROBO_PARTS__FP12RS_STACKDATAi", int, _DELETE_ROBO_PARTS, (int a0, int a1))
    {
        EdDeleteE05RoboParts();
        return 1;
    }

    // _HOBJ_FIXPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_FUNCTION(0x1908a0, "_HOBJ_FIXPARTS__FP12RS_STACKDATAi", int, _HOBJ_FIXPARTS, (int a0, int a1))
    {
        if (!edEventInfo().fixParts)
            return 1;
        if (edEventInfo().fixPartsCount <= 0)
            return 1;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        if (stackInt2 < 0 || stackInt2 >= edEventInfo().fixPartsCount)
            return 0;
        int stackString = GetStackString(n2);
        int n3 = stackInt2 * 7;
        int setObjHandle2 = SetObjHandle2(stackInt, edEventInfo().fixParts + n3 * 96, stackString);
        int n4 = 1;
        if (!setObjHandle2)
            n4 = 0;
        return n4;
    }

    // _HOBJ_EDITPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_FUNCTION(0x1909a0, "_HOBJ_EDITPARTS__FP12RS_STACKDATAi", int, _HOBJ_EDITPARTS, (int a0, int a1))
    {
        if (!edEventInfo().editParts)
            return 1;
        if (edEventInfo().editPartsCount <= 0)
            return 1;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        if (stackInt2 < 0 || stackInt2 >= edEventInfo().editPartsCount)
            return 0;
        int stackString = GetStackString(n2);
        int n3 = stackInt2 * 7;
        int setObjHandle2 = SetObjHandle2(stackInt, edEventInfo().editParts + n3 * 96, stackString);
        int n4 = 1;
        if (!setObjHandle2)
            n4 = 0;
        return n4;
    }

    // _HOBJ_INTERIORPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_FUNCTION(0x190aa0, "_HOBJ_INTERIORPARTS__FP12RS_STACKDATAi", int, _HOBJ_INTERIORPARTS, (int a0, int a1))
    {
        if (!edEventInfo().interiorParts)
            return 1;
        if (edEventInfo().interiorPartsCount <= 0)
            return 1;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        if (stackInt2 < 0 || stackInt2 >= edEventInfo().interiorPartsCount)
            return 0;
        int stackString = GetStackString(n2);
        int n3 = stackInt2 * 7;
        int setObjHandle2 = SetObjHandle2(stackInt, edEventInfo().interiorParts + n3 * 96, stackString);
        int n4 = 1;
        if (!setObjHandle2)
            n4 = 0;
        return n4;
    }

    // _HOBJ_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, SetObjHandle.
    DC_FUNCTION(0x190ba0, "_HOBJ_CHARA__FP12RS_STACKDATAi", int, _HOBJ_CHARA, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int chara2 = GetChara(GetStackInt(n));
        if (!chara2)
            return 0;
        int setObjHandle3 = SetObjHandle3(stackInt, chara2, GetStackString(n2));
        int n3 = 1;
        if (!setObjHandle3)
            n3 = 0;
        return n3;
    }

    // _HOBJ_BT_HOBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, memset, GetObjHDL.
    DC_FUNCTION(0x190c40, "_HOBJ_BT_HOBJ__FP12RS_STACKDATAi", int, _HOBJ_BT_HOBJ, (int a0, int a1))
    {
        int n = a1;
        int n2 = a0 + 8;
        Pointer<ObjectHandle> objHandle(GetObjHandle(GetStackInt(a0)));
        if (!objHandle)
            return 0;
        memset(objHandle, 0, 56);
        if (n >= 13)
            n = 12;
        for (int i = 0; turn(i < n - 1); i++)
        {
            int n3 = n2;
            n2 = n3 + 8;
            Pointer<BtObjHandle> objHDL(GetObjHDL(GetStackInt(n3)));
            if (!objHDL)
                return 0;
            if (objHDL->kind == 1)
            {
                if (n >= 3)
                    return 0;
                objHandle->character = objHDL->npc.as<CCharacter>();
            }
            if (!objHDL->kind)
                objHandle->frames[i] = objHDL->frame;
        }
        return 1;
    }

    // _HOBJ_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetItemFrame, SetObjHandle.
    DC_FUNCTION(0x190d70, "_HOBJ_ITEM__FP12RS_STACKDATAi", int, _HOBJ_ITEM, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        int itemFrame = GetItemFrame(GetStackInt(a0 + 8));
        if (!itemFrame)
            return 0;
        int setObjHandle = SetObjHandle(stackInt, itemFrame);
        int n = 1;
        if (!setObjHandle)
            n = 0;
        return n;
    }

    // _OBJ_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, obj_draw.
    DC_FUNCTION(0x190df0, "_OBJ_DRAW__FP12RS_STACKDATAi", int, _OBJ_DRAW, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        for (int i = 0; turn(i < a1 - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            int objHandle = GetObjHandle(GetStackInt(n2));
            if (objHandle)
                obj_draw(objHandle, stackInt);
        }
        return 1;
    }

    // _SET_OBJ_POS(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, set_obj_pos.
    DC_FUNCTION(0x190ea0, "_SET_OBJ_POS__FP12RS_STACKDATAi", int, _SET_OBJ_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        int n2 = n + 8;
        vector->x = GetStackFloat(n);
        vector->y = GetStackFloat(n2);
        vector->z = GetStackFloat(n2 + 8);
        vector->w = 1.0f;
        set_obj_pos(objHandle, vector);
        return 1;
    }

    // _SET_OBJ_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, AngleLimit, set_obj_rot.
    DC_FUNCTION(0x191010, "_SET_OBJ_ROT__FP12RS_STACKDATAi", int, _SET_OBJ_ROT, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        int n2 = n + 8;
        vector->x = AngleLimit(GetStackFloat(n));
        vector->y = AngleLimit(GetStackFloat(n2));
        vector->z = AngleLimit(GetStackFloat(n2 + 8));
        vector->w = 0.0f;
        set_obj_rot(objHandle, vector);
        return 1;
    }

    // _GET_OBJ_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, get_obj_rot, SetStack.
    DC_FUNCTION(0x1910e0, "_GET_OBJ_ROT__FP12RS_STACKDATAi", int, _GET_OBJ_ROT, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        if (a1 < 4)
            return 0;
        get_obj_rot(objHandle, vector);
        int n2 = n + 8;
        SetStack2(n, vector->x);
        SetStack2(n2, vector->y);
        SetStack2(n2 + 8, vector->z);
        return 1;
    }

    // _SET_OBJ_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, set_obj_scale.
    DC_FUNCTION(0x1911a0, "_SET_OBJ_SCALE__FP12RS_STACKDATAi", int, _SET_OBJ_SCALE, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        int n2 = n + 8;
        vector->x = GetStackFloat(n);
        vector->y = GetStackFloat(n2);
        vector->z = GetStackFloat(n2 + 8);
        vector->w = 0.0f;
        set_obj_scale(objHandle, vector);
        return 1;
    }

    // _GET_OBJ_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, get_obj_scale, SetStack.
    DC_FUNCTION(0x191240, "_GET_OBJ_SCALE__FP12RS_STACKDATAi", int, _GET_OBJ_SCALE, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        if (a1 < 4)
            return 0;
        get_obj_scale(objHandle, vector);
        int n2 = n + 8;
        SetStack2(n, vector->x);
        SetStack2(n2, vector->y);
        SetStack2(n2 + 8, vector->z);
        return 1;
    }

    // _SYNC_OBJ_OBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, sync_obj_obj.
    DC_FUNCTION(0x191300, "_SYNC_OBJ_OBJ__FP12RS_STACKDATAi", int, _SYNC_OBJ_OBJ, (int a0, int a1))
    {
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        int objHandle2 = GetObjHandle(GetStackInt(n));
        if (!objHandle2)
            return 0;
        sync_obj_obj(objHandle, objHandle2);
        return 1;
    }

    // _RELEASE_OBJ_OBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, release_obj_obj.
    DC_FUNCTION(0x1913a0, "_RELEASE_OBJ_OBJ__FP12RS_STACKDATAi", int, _RELEASE_OBJ_OBJ, (int a0, int a1))
    {
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        release_obj_obj(objHandle);
        return 1;
    }

    // _SET_OBJ_FOG(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, CFrameAttr::CFrameAttr, set_attr_obj.
    DC_FUNCTION(0x1913f0, "_SET_OBJ_FOG__FP12RS_STACKDATAi", int, _SET_OBJ_FOG, (int a0, int a1))
    {
        Frame<0x90> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0x30);
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = GetStackInt(n);
        set_attr_obj(objHandle, frameAttributes, GetStackInt(n + 8), 64);
        return 1;
    }

    // _GET_TALKNPC_INFO_ID(RS_STACKDATA *, int): it calls EdNowTalkCharaInfoID, SetStack.
    DC_FUNCTION(0x191490, "_GET_TALKNPC_INFO_ID__FP12RS_STACKDATAi", int, _GET_TALKNPC_INFO_ID, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, EdNowTalkCharaInfoID());
        return 1;
    }

    // _GET_TALKNPC_ID(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1914f0, "_GET_TALKNPC_ID__FP12RS_STACKDATAi", int, _GET_TALKNPC_ID, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, edEventInfo().talkNpc);
        return 1;
    }

    // _GET_TALKNPC_STATUS(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x191530, "_GET_TALKNPC_STATUS__FP12RS_STACKDATAi", int, _GET_TALKNPC_STATUS, (int a0, int a1))
    {
        int talkNpc = edEventInfo().talkNpc;
        int n = 0;
        if (talkNpc >= 0 && talkNpc < edEventInfo().villagerCount)
            n = *Pointer<uint32_t>(edEventInfo().villagers + talkNpc * 5280 + 5244);
        SetStack(a0, n);
        return 1;
    }

    // _SET_TALK_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, sceVu0SubVector, atan2f, sceVu0AddVector,
    // sceVu0ScaleVector, CCameraFollow::FollowOff, CCamera::SetNextRef, CCamera::SetRef and others.
    DC_FUNCTION(0x1915b0, "_SET_TALK_CAMERA__FP12RS_STACKDATAi", int, _SET_TALK_CAMERA, (int a0, int a1))
    {
        Frame<0x130> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        Pointer<FVector> vector3(frame + 0x70);
        Pointer<FVector> vector4(frame + 0x80);
        Pointer<FVector> vector5(frame + 0x90);
        Pointer<FMatrix> matrix(frame + 0xa0);
        Pointer<FMatrix> matrix2(frame + 0xe0);
        Pointer<FVector> vector6(frame + 0x120);
        int stackInt = GetStackInt(a0);
        Pointer<CCharacter> player = edEventInfo().player;
        callAt<void>(player->vtable->getPositionPtr, player, vector);
        int talkNpc = edEventInfo().talkNpc;
        int n = talkNpc * 33;
        Pointer<CNPCharacter> nPCharacter(edEventInfo().villagers + n * 160);
        callAt<void>(nPCharacter->vtable->getPositionPtr, nPCharacter, vector2);
        if (!*Pointer<uint32_t>(edEventInfo().talkNpc * 5280 + edEventInfo().villagers + 5244))
            stackInt = 0;
        sceVu0SubVector(vector3, vector2, vector);
        Float atan2f2 = atan2f(vector3->x, vector3->z);
        sceVu0AddVector(vector4, vector, vector2);
        sceVu0ScaleVector(vector4, vector4, 0.5f);
        vector4->y += 15.0f;
        int camera2 = edEventInfo().camera.address;
        if (camera2)
        {
            CCameraFollow_FollowOff(camera2);
            CCamera_SetNextRef(camera2, 0, vector4->x, vector4->y, vector4->z);
            CCamera_SetRef(camera2, vector4);
        }
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix, matrix, atan2f2);
        sceVu0ApplyMatrix(vector5, matrix, vv + stackInt * 16);
        sceVu0AddVector(vector5, vector4, vector5);
        if (camera2)
            CCamera_SetPos(camera2, vector5);
        if (camera2)
            CCamera_SetNextPos(camera2, 0, vector5->x, vector5->y, vector5->z);
        if (!camera2)
            return 1;
        CCamera_GetCameraMatrix(camera2, matrix2);
        CCamera_GetPos(camera2, vector6);
        MGSetViewMatrix2(matrix2, vector6);
        return 1;
    }

    // _SET_TALK_MES(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x191810, "_SET_TALK_MES__FP12RS_STACKDATAi", int, _SET_TALK_MES, (int a0, int a1))
    {
        int n = a0;
        for (int i = 0; turn(i < 16); i++)
            g_EdEventInfo->talkMes[i] = -1;
        for (int i = 0; turn(i < a1); i++)
        {
            if (i >= 16)
                return 0;
            int n2 = n;
            n = n2 + 8;
            g_EdEventInfo->talkMes[i] = GetStackInt(n2);
        }
        return 1;
    }

    // _SET_TALK_SELECT_MES(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1918e0, "_SET_TALK_SELECT_MES__FP12RS_STACKDATAi", int, _SET_TALK_SELECT_MES, (int a0, int a1))
    {
        edEventInfo().talkSelect = GetStackInt(a0);
        edEventInfo().talkSelectPage = GetStackInt(a0 + 8);
        return 1;
    }

    // _EVERY_TALK_EVENT(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_FUNCTION(0x191930, "_EVERY_TALK_EVENT__FP12RS_STACKDATAi", int, _EVERY_TALK_EVENT, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 16)
            return 0;
        int stackInt2 = stackInt + 260;
        if (a1 >= 2)
            stackInt2 = GetStackInt(n);
        for (int i = 0; turn(i < edEventInfo().villagerCount); i++)
        {
            Pointer<CNPCharacter> nPC(GetNPC(i));
            if (nPC->talkInfo == stackInt)
                nPC->word1490 = stackInt2;
        }
        return 1;
    }

    // GetCamera(): it calls CCameraFollow::FollowOff.
    DC_FUNCTION(0x191a00, "GetCamera__Fv", int, GetCamera, ())
    {
        int camera2 = edEventInfo().camera.address;
        if (!camera2)
            return 0;
        CCameraFollow_FollowOff(camera2);
        return camera2;
    }

    // _GET_CAMERA_POS(RS_STACKDATA *, int): it calls CCamera::GetPos, SetPosition.
    DC_FUNCTION(0x191c10, "_GET_CAMERA_POS__FP12RS_STACKDATAi", int, _GET_CAMERA_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        if (a1 < 3)
            return 0;
        int camera2 = edEventInfo().camera.address;
        if (!camera2)
            return 0;
        CCamera_GetPos(camera2, vector);
        SetPosition(a0, vector);
        return 1;
    }

    // _GET_CAMERA_REF(RS_STACKDATA *, int): it calls CCamera::GetRef, SetPosition.
    DC_FUNCTION(0x191d20, "_GET_CAMERA_REF__FP12RS_STACKDATAi", int, _GET_CAMERA_REF, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        if (a1 < 3)
            return 0;
        int camera2 = edEventInfo().camera.address;
        if (!camera2)
            return 0;
        CCamera_GetRef(camera2, vector);
        SetPosition(a0, vector);
        return 1;
    }

    // _SET_CAMERA_SPEED(RS_STACKDATA *, int): it calls GetStackInt, CCamera::SetSpeed.
    DC_FUNCTION(0x191da0, "_SET_CAMERA_SPEED__FP12RS_STACKDATAi", int, _SET_CAMERA_SPEED, (int a0, int a1))
    {
        int camera2 = edEventInfo().camera.address;
        if (!camera2)
            return 0;
        CCamera_SetSpeed(camera2, Float(GetStackInt(a0)));
        return 1;
    }

    // _ADD_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddAngle, CCameraFollow::FollowOn.
    DC_FUNCTION(0x191ff0, "_ADD_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _ADD_CAMERA_ANGLE, (int a0, int a1))
    {
        int camera2 = edEventInfo().camera.address;
        if (!camera2)
            return 0;
        CCameraFollow_AddAngle(camera2, GetStackFloat(a0));
        CCameraFollow_FollowOn(camera2);
        return 1;
    }

    // _ADD_CAMERA_HEIGHT(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddHeight,
    // CCameraFollow::FollowOn.
    DC_FUNCTION(0x192060, "_ADD_CAMERA_HEIGHT__FP12RS_STACKDATAi", int, _ADD_CAMERA_HEIGHT, (int a0, int a1))
    {
        int camera2 = edEventInfo().camera.address;
        if (!camera2)
            return 0;
        CCameraFollow_AddHeight(camera2, GetStackFloat(a0));
        CCameraFollow_FollowOn(camera2);
        return 1;
    }

    // _ADD_CAMERA_DIST(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddDistance,
    // CCameraFollow::FollowOn.
    DC_FUNCTION(0x1920d0, "_ADD_CAMERA_DIST__FP12RS_STACKDATAi", int, _ADD_CAMERA_DIST, (int a0, int a1))
    {
        int camera2 = edEventInfo().camera.address;
        if (!camera2)
            return 0;
        CCameraFollow_AddDistance(camera2, GetStackFloat(a0));
        CCameraFollow_FollowOn(camera2);
        return 1;
    }

    // _SET_PROJECTION(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_FUNCTION(0x1921d0, "_SET_PROJECTION__FP12RS_STACKDATAi", int, _SET_PROJECTION, (int a0, int a1))
    {
        edEventInfo().projection = GetStackFloat(a0);
        return 1;
    }

    // _ITEM_GET_CAMERA(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::FollowOff, GetChara,
    // sceVu0UnitMatrix, sceVu0RotMatrixY, sceVu0CopyVector, sceVu0ApplyMatrix, CCamera::SetPos and others.
    DC_FUNCTION(0x192200, "_ITEM_GET_CAMERA__FP12RS_STACKDATAi", int, _ITEM_GET_CAMERA, (int a0, int a1))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<uint32_t> values(frame + 0x50);
        Pointer<FMatrix> matrix(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x90);
        Pointer<FVector> vector3(frame + 0xa0);
        Pointer<FVector> vector4(frame + 0xb0);
        int camera2 = edEventInfo().camera.address;
        if (!camera2)
            return 0;
        Float stackFloat = GetStackFloat(a0);
        if (stackFloat < 0.0f)
            return 1;
        if (stackFloat < 10.0f)
            stackFloat = 10.0f;
        CCameraFollow_FollowOff(camera2);
        Pointer<CCharacter> chara2(GetChara(-1));
        callAt<void>(chara2->vtable->getPositionPtr, chara2, vector);
        vector->w = 1.0f;
        callAt<void>(chara2->vtable->getRotationPtr, chara2, values);
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix, matrix, asFloat(values[1]));
        sceVu0CopyVector(vector2, vector);
        copyBytes(vector3, 0x269bf0, 16);
        vector3->z = stackFloat;
        copyBytes(vector4, 0x269c00, 16);
        sceVu0ApplyMatrix(vector3, matrix, vector3);
        sceVu0ApplyMatrix(vector4, matrix, vector4);
        CCamera_SetPos(camera2, vector3);
        CCamera_SetNextPos(camera2, 0, vector3->x, vector3->y, vector3->z);
        CCamera_SetRef(camera2, vector4);
        CCamera_SetNextRef(camera2, 0, vector4->x, vector4->y, vector4->z);
        return 1;
    }

    // _SET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, AngleLimit, GetLocalRotY,
    // CCamera::GetPos, CCamera::GetRef, sceVu0SubVector, DistVector and others.
    DC_FUNCTION(0x1923d0, "_SET_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _SET_CAMERA_ANGLE, (int a0, int a1))
    {
        Frame<0x110> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        Pointer<FVector> vector3(frame + 0x70);
        Pointer<FVector> vector4(frame + 0x80);
        Pointer<FMatrix> matrix(frame + 0x90);
        Pointer<FMatrix> matrix2(frame + 0xd0);
        int camera2 = GetCamera();
        int n;
        if (!camera2)
            n = 0;
        else
        {
            int n2 = a0 + 8;
            Float localRotY = GetLocalRotY(AngleLimit(GetStackFloat(a0)));
            CCamera_GetPos(camera2, vector);
            CCamera_GetRef(camera2, vector2);
            sceVu0SubVector(vector3, vector2, vector);
            if (a1 == 1)
                vector3->y = 0.0f;
            Float distVector = DistVector(vector3);
            Float angleLimit = 0.0f;
            if (a1 == 2)
                angleLimit = AngleLimit(GetStackFloat(n2));
            copyBytes(vector4, 0x269c10, 16);
            vector4->z = distVector;
            sceVu0UnitMatrix(matrix);
            sceVu0RotMatrixX(matrix2, matrix, angleLimit);
            sceVu0RotMatrixY(matrix2, matrix2, localRotY);
            sceVu0ApplyMatrix(vector4, matrix2, vector4);
            sceVu0AddVector(vector4, vector4, vector);
            vector2->x = vector4->x;
            vector2->z = vector4->z;
            if (a1 == 2)
                vector2->y = vector4->y;
            CCamera_SetRef(camera2, vector2);
            n = 1;
        }
        return n;
    }

    // _GET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetPos, CCamera::GetRef, sceVu0SubVector,
    // DistVector, sceVu0Normalize, atan2f, GetLocalRotY and others.
    DC_FUNCTION(0x1925a0, "_GET_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _GET_CAMERA_ANGLE, (int a0, int a1))
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        Pointer<FVector> vector3(frame + 0x70);
        Pointer<FVector> vector4(frame + 0x80);
        int n = a0;
        int camera2 = GetCamera();
        if (!camera2)
            return 0;
        CCamera_GetPos(camera2, vector);
        CCamera_GetRef(camera2, vector2);
        sceVu0SubVector(vector3, vector2, vector);
        *vector4 = {vector3->x, 0.0f, vector3->z, 0.0f};
        Float distVector = DistVector(vector4);
        sceVu0Normalize(vector4, vector4);
        Float atan2f2 = atan2f(vector4->x, vector4->z);
        Float f2 = -atan2f(vector3->y, distVector);
        if (a1 > 0)
        {
            Float localRotY = GetLocalRotY(atan2f2);
            int n2 = n;
            n = n2 + 8;
            SetStack2(n2, localRotY);
        }
        if (a1 >= 2)
            SetStack2(n, f2);
        return 1;
    }

    // _SET_CAMERA_ROTATE(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, AngleLimit, GetWorldRotY,
    // CCamera::GetPos, CCamera::GetRef, sceVu0SubVector, DistVector and others.
    DC_FUNCTION(0x1926f0, "_SET_CAMERA_ROTATE__FP12RS_STACKDATAi", int, _SET_CAMERA_ROTATE, (int a0, int a1))
    {
        Frame<0x100> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        Pointer<FVector> vector3(frame + 0x60);
        Pointer<FVector> vector4(frame + 0x70);
        Pointer<FMatrix> matrix(frame + 0x80);
        Pointer<FMatrix> matrix2(frame + 0xc0);
        int camera2 = GetCamera();
        if (!camera2)
            return 0;
        Float worldRotY = GetWorldRotY(AngleLimit(GetStackFloat(a0)));
        CCamera_GetPos(camera2, vector);
        CCamera_GetRef(camera2, vector2);
        sceVu0SubVector(vector3, vector2, vector);
        vector3->y = 0.0f;
        Float distVector = DistVector(vector3);
        copyBytes(vector4, 0x269c20, 16);
        vector4->z = distVector;
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix2, matrix, worldRotY);
        sceVu0ApplyMatrix(vector4, matrix2, vector4);
        sceVu0AddVector(vector4, vector4, vector2);
        vector->x = vector4->x;
        vector->z = vector4->z;
        CCamera_SetPos(camera2, vector);
        return 1;
    }

    // _GET_CAMERA_ROTATE(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetPos, CCamera::GetRef, sceVu0SubVector,
    // atan2f, GetLocalRotY, SetStack.
    DC_FUNCTION(0x192840, "_GET_CAMERA_ROTATE__FP12RS_STACKDATAi", int, _GET_CAMERA_ROTATE, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> vector2(frame + 0x40);
        Pointer<FVector> vector3(frame + 0x50);
        int camera2 = GetCamera();
        if (!camera2)
            return 0;
        CCamera_GetPos(camera2, vector);
        CCamera_GetRef(camera2, vector2);
        sceVu0SubVector(vector3, vector, vector2);
        SetStack2(a0, GetLocalRotY(atan2f(vector3->x, vector3->z)));
        return 1;
    }

    // _RESET_CAMERA(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1928f0, "_RESET_CAMERA__FP12RS_STACKDATAi", int, _RESET_CAMERA, (int a0, int a1))
    {
        edEventInfo().resetCamera = GetStackInt(a0);
        edEventInfo().resetCameraAngle = 3.141592f;
        return 1;
    }

    // _RESET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetStackFloat, AngleLimit.
    DC_FUNCTION(0x192930, "_RESET_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _RESET_CAMERA_ANGLE, (int a0, int a1))
    {
        edEventInfo().resetCamera = 1;
        edEventInfo().resetCameraAngle = AngleLimit(GetStackFloat(a0));
        return 1;
    }

    // _SET_CAMERA_ROLL(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, CCamera::SetRoll.
    DC_FUNCTION(0x192b70, "_SET_CAMERA_ROLL__FP12RS_STACKDATAi", int, _SET_CAMERA_ROLL, (int a0, int a1))
    {
        int camera2 = GetCamera();
        if (!camera2)
            return 0;
        CCamera_SetRoll(camera2, GetStackFloat(a0));
        return 1;
    }

    // _GET_CAMERA_ROLL(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetRoll, SetStack.
    DC_FUNCTION(0x192be0, "_GET_CAMERA_ROLL__FP12RS_STACKDATAi", int, _GET_CAMERA_ROLL, (int a0, int a1))
    {
        int camera2 = GetCamera();
        if (!camera2)
            return 0;
        SetStack2(a0, CCamera_GetRoll(camera2));
        return 1;
    }

    // _FADE_IN(RS_STACKDATA *, int): it calls GetStackInt, EdFadeIn.
    DC_FUNCTION(0x192c40, "_FADE_IN__FP12RS_STACKDATAi", int, _FADE_IN, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = 0;
        int stackInt3 = 0;
        int stackInt4 = 0;
        if (a1 == 4)
        {
            int n2 = n + 8;
            stackInt4 = GetStackInt(n);
            stackInt3 = GetStackInt(n2);
            stackInt2 = GetStackInt(n2 + 8);
        }
        EdFadeIn(stackInt, Float(stackInt4), Float(stackInt3), Float(stackInt2));
        return 1;
    }

    // _FADE_OUT(RS_STACKDATA *, int): it calls GetStackInt, EdFadeOut.
    DC_FUNCTION(0x192d20, "_FADE_OUT__FP12RS_STACKDATAi", int, _FADE_OUT, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = 0;
        int stackInt3 = 0;
        int stackInt4 = 0;
        if (a1 == 4)
        {
            int n2 = n + 8;
            stackInt4 = GetStackInt(n);
            stackInt3 = GetStackInt(n2);
            stackInt2 = GetStackInt(n2 + 8);
        }
        EdFadeOut(stackInt, Float(stackInt4), Float(stackInt3), Float(stackInt2));
        return 1;
    }

    // _CHECK_FADE(RS_STACKDATA *, int): it calls EdFadeOutCheck, SetStack.
    DC_FUNCTION(0x192e00, "_CHECK_FADE__FP12RS_STACKDATAi", int, _CHECK_FADE, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, EdFadeOutCheck());
        return 1;
    }

    // _INIT_SPRITE(RS_STACKDATA *, int): it calls CSpriteTable::ClearPointer.
    DC_FUNCTION(0x192e60, "_INIT_SPRITE__FP12RS_STACKDATAi", int, _INIT_SPRITE, (int a0, int a1))
    {
        CSpriteTable_ClearPointer(SpriteTable);
        CSpriteTable_ClearPointer(SpriteTableBack);
        return 1;
    }

    // _DRAW_SPRITE(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, CTextureManager::GetTexture,
    // CSpriteTable::AddTable.
    DC_FUNCTION(0x192ea0, "_DRAW_SPRITE__FP12RS_STACKDATAi", int, _DRAW_SPRITE, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<ScreenRect> screenRect(frame + 0x50);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        int n3 = n2 + 8;
        int stackString = GetStackString(n2);
        int n4 = n3 + 8;
        screenRect->x = GetStackInt(n3);
        int n5 = n4 + 8;
        screenRect->y = GetStackInt(n4);
        screenRect->width = GetStackInt(n5);
        screenRect->height = GetStackInt(n5 + 8);
        int texture2 = CTextureManager_GetTexture2(TexManager, stackString, -1);
        if (!texture2)
            return 0;
        CSpriteTable_AddTable2(SpriteTable, stackInt, stackInt2, texture2 + 40, screenRect, 0, 0);
        return 1;
    }

    // _DRAW_BG_SPRITE(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, CTextureManager::GetTexture,
    // CSpriteTable::AddTable.
    DC_FUNCTION(0x192fc0, "_DRAW_BG_SPRITE__FP12RS_STACKDATAi", int, _DRAW_BG_SPRITE, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<ScreenRect> screenRect(frame + 0x50);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        int n3 = n2 + 8;
        int stackString = GetStackString(n2);
        int n4 = n3 + 8;
        screenRect->x = GetStackInt(n3);
        int n5 = n4 + 8;
        screenRect->y = GetStackInt(n4);
        screenRect->width = GetStackInt(n5);
        screenRect->height = GetStackInt(n5 + 8);
        int texture2 = CTextureManager_GetTexture2(TexManager, stackString, -1);
        if (!texture2)
            return 0;
        CSpriteTable_AddTable2(SpriteTableBack, stackInt, stackInt2, texture2 + 40, screenRect, 0, 0);
        return 1;
    }

    // _DRAW_BACK(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat.
    DC_FUNCTION(0x1930e0, "_DRAW_BACK__FP12RS_STACKDATAi", int, _DRAW_BACK, (int a0, int a1))
    {
        int n = a0 + 8;
        edEventInfo().drawBack = !GetStackInt(a0);
        Float stackFloat = -1.0f;
        if (a1 >= 2)
        {
            int n2 = n;
            n = n2 + 8;
            stackFloat = GetStackFloat(n2);
        }
        Float stackFloat2 = stackFloat;
        Float stackFloat3 = stackFloat;
        if (a1 == 4)
        {
            int n2 = n;
            stackFloat3 = GetStackFloat(n2);
            stackFloat2 = GetStackFloat(n2 + 8);
        }
        edEventInfo().backR = stackFloat.bits;
        edEventInfo().backG = stackFloat3.bits;
        edEventInfo().backB = stackFloat2.bits;
        return 1;
    }

    // _DRAW_SHADOW(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1931b0, "_DRAW_SHADOW__FP12RS_STACKDATAi", int, _DRAW_SHADOW, (int a0, int a1))
    {
        edEventInfo().drawShadow = !GetStackInt(a0);
        return 1;
    }

    // _SET_CLIP_POINT(RS_STACKDATA *, int): it calls GetPosition, GetStackFloat, sceVu0CopyVector.
    DC_FUNCTION(0x1931f0, "_SET_CLIP_POINT__FP12RS_STACKDATAi", int, _SET_CLIP_POINT, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        GetPosition(a0, vector);
        int n = a0 + 24;
        if (!edEventInfo().ground)
            return 1;
        Float stackFloat = GetStackFloat(n);
        Pointer<CEditGround> ground = edEventInfo().ground;
        sceVu0CopyVector(AddressOf(ground, clipX), vector);
        ground->clipDist = stackFloat;
        return 1;
    }

    // _DRAW_EDIT_WATER(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x193280, "_DRAW_EDIT_WATER__FP12RS_STACKDATAi", int, _DRAW_EDIT_WATER, (int a0, int a1))
    {
        if (!edEventInfo().ground)
            return 1;
        int n = !GetStackInt(a0);
        edEventInfo().ground->waterOff = n;
        return 1;
    }

    // _DRAW_WATER_SURFACE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1932e0, "_DRAW_WATER_SURFACE__FP12RS_STACKDATAi", int, _DRAW_WATER_SURFACE, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        for (int i = 0; turn(i < a1 - 1); i++)
        {
            if (edEventInfo().ground)
            {
                int n2 = n;
                n = n2 + 8;
                int stackInt2 = GetStackInt(n2);
                if (stackInt2 >= 0 && stackInt2 < 4)
                    edEventInfo().ground->waters[stackInt2].on = stackInt;
            }
        }
        return 1;
    }

    // _SCREEN_FILTER(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1933b0, "_SCREEN_FILTER__FP12RS_STACKDATAi", int, _SCREEN_FILTER, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0)
        {
            edEventInfo().screenFilter = 0;
            return 1;
        }
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        int stackInt3 = GetStackInt(n2);
        int stackInt4 = GetStackInt(n2 + 8);
        if (stackInt4 < 0)
        {
            edEventInfo().screenFilter = 0;
            return 1;
        }
        edEventInfo().screenFilter = 1;
        edEventInfo().filterR = Float(stackInt);
        edEventInfo().filterG = Float(stackInt2);
        edEventInfo().filterB = Float(stackInt3);
        edEventInfo().filterA = Float(stackInt4);
        return 1;
    }

    // _SET_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, sceVu0Normalize.
    DC_FUNCTION(0x193500, "_SET_LIGHT__FP12RS_STACKDATAi", int, _SET_LIGHT, (int a0, int a1))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x60);
        edEventInfo().lightChanged = 1;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 4)
            return 0;
        int n2 = n + 8;
        vector->x = GetStackFloat(n);
        int n3 = n2 + 8;
        vector->y = GetStackFloat(n2);
        int n4 = n3 + 8;
        vector->z = GetStackFloat(n3);
        vector->w = 0.0f;
        sceVu0Normalize(vector, vector);
        Element(EdEventLights, lightXs, uint32_t(AddressOf(g_EdEventInfo, gap324[stackInt * 4 + 12]).address)) = vector->x;
        Element(EdEventLights, lightYs, uint32_t(AddressOf(g_EdEventInfo, gap324[stackInt * 4 + 28]).address)) = vector->y;
        Element(EdEventLights, lightZs, uint32_t(AddressOf(g_EdEventInfo, gap324[stackInt * 4 + 44]).address)) = vector->z;
        if (a1 >= 5)
        {
            int n5 = n4 + 8;
            Pointer<FVector>(AddressOf(g_EdEventInfo, gap324[stackInt * 16 + 76]).address)->x = GetStackFloat(n4);
            Member(FVector, y, uint32_t(AddressOf(g_EdEventInfo, gap324[stackInt * 16 + 80]).address)) = GetStackFloat(n5);
            Member(FVector, z, uint32_t(AddressOf(g_EdEventInfo, gap324[stackInt * 16 + 84]).address)) = GetStackFloat(n5 + 8);
        }
        return 1;
    }

    // _SET_LIGHT_COLOR(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat.
    DC_FUNCTION(0x193690, "_SET_LIGHT_COLOR__FP12RS_STACKDATAi", int, _SET_LIGHT_COLOR, (int a0, int a1))
    {
        edEventInfo().lightChanged = 1;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 4)
            return 0;
        int n2 = n + 8;
        Pointer<FVector>(AddressOf(g_EdEventInfo, gap324[stackInt * 16 + 76]).address)->x = GetStackFloat(n);
        Member(FVector, y, uint32_t(AddressOf(g_EdEventInfo, gap324[stackInt * 16 + 80]).address)) = GetStackFloat(n2);
        Member(FVector, z, uint32_t(AddressOf(g_EdEventInfo, gap324[stackInt * 16 + 84]).address)) = GetStackFloat(n2 + 8);
        return 1;
    }

    // _SET_AMBIENT(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_FUNCTION(0x193750, "_SET_AMBIENT__FP12RS_STACKDATAi", int, _SET_AMBIENT, (int a0, int a1))
    {
        edEventInfo().lightChanged = 1;
        int n = a0 + 8;
        edEventInfo().ambientR = GetStackFloat(a0);
        int n2 = n + 8;
        edEventInfo().ambientG = GetStackFloat(n);
        int n3 = n2 + 8;
        edEventInfo().ambientB = GetStackFloat(n2);
        edEventInfo().ambientA = 128.0f;
        if (a1 < 4)
            return 1;
        edEventInfo().ambientA = GetStackFloat(n3);
        return 1;
    }

    // _SAVE_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, sceVu0CopyMatrix, sceVu0CopyVector.
    DC_FUNCTION(0x1937f0, "_SAVE_LIGHT__FP12RS_STACKDATAi", int, _SAVE_LIGHT, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 2)
            return 0;
        int n = stackInt << 6;
        sceVu0CopyMatrix(save_l + n, AddressOf(g_EdEventInfo, gap324[12]));
        sceVu0CopyMatrix(save_c + n, AddressOf(g_EdEventInfo, gap324[76]));
        sceVu0CopyVector(save_a + stackInt * 16, AddressOf(g_EdEventInfo, ambientR));
        return 1;
    }

    // _LOAD_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, MGGetPLight, MGGetAmbient, sceVu0CopyMatrix,
    // sceVu0CopyVector.
    DC_FUNCTION(0x1938b0, "_LOAD_LIGHT__FP12RS_STACKDATAi", int, _LOAD_LIGHT, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        if (stackInt < 0)
        {
            MGGetPLight(AddressOf(g_EdEventInfo, gap324[12]), AddressOf(g_EdEventInfo, gap324[76]));
            MGGetAmbient(AddressOf(g_EdEventInfo, ambientR));
            return 1;
        }
        if (stackInt >= 2)
            return 0;
        int n = stackInt << 6;
        sceVu0CopyMatrix(AddressOf(g_EdEventInfo, gap324[12]), save_l + n);
        sceVu0CopyMatrix(AddressOf(g_EdEventInfo, gap324[76]), save_c + n);
        sceVu0CopyVector(AddressOf(g_EdEventInfo, ambientR), save_a + stackInt * 16);
        return 1;
    }

    // _SET_DOF_LEVEL(RS_STACKDATA *, int): it calls GetStackInt, EdSetDOFLevel.
    DC_FUNCTION(0x1939a0, "_SET_DOF_LEVEL__FP12RS_STACKDATAi", int, _SET_DOF_LEVEL, (int a0, int a1))
    {
        EdSetDOFLevel(GetStackInt(a0));
        return 1;
    }

    // _SP_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, InitSprite.
    DC_FUNCTION(0x1939d0, "_SP_INIT__FP12RS_STACKDATAi", int, _SP_INIT, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        if (stackInt >= 0)
        {
            int sprite = GetSprite(stackInt);
            if (!sprite)
                return 0;
            InitSprite(sprite);
            return 1;
        }
        int i = 0;
        do
        {
            int sprite = GetSprite(i);
            if (!sprite)
                return 1;
            InitSprite(sprite);
            i++;
        } while (turn(true));
    }

    // _SP_SET_TEX(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackString, CTextureManager::GetTexture.
    DC_FUNCTION(0x193a70, "_SP_SET_TEX__FP12RS_STACKDATAi", int, _SP_SET_TEX, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<EdSprite> sprite(GetSprite(GetStackInt(a0)));
        if (!sprite)
            return 0;
        sprite->textured = 1;
        int n2 = n + 8;
        int stackString = GetStackString(n);
        int n3 = n2 + 8;
        sprite->texU = GetStackInt(n2);
        int n4 = n3 + 8;
        sprite->texV = GetStackInt(n3);
        int n5 = n4 + 8;
        sprite->texWidth = GetStackInt(n4);
        int n6 = n5 + 8;
        sprite->texHeight = GetStackInt(n5);
        if (a1 >= 7)
            sprite->bilinear = GetStackInt(n6);
        int texture2 = CTextureManager_GetTexture2(TexManager, stackString, -1);
        if (!texture2)
            return 0;
        int i = int(AddressOf(sprite, texture).address);
        int i2 = 5;
        do
        {
            uint64_t n7 = *Pointer<uint64_t>(texture2);
            uint64_t n8 = *Pointer<uint64_t>(texture2 + 8);
            texture2 += 16;
            i2--;
            *Pointer<uint64_t>(i) = n7;
            *Pointer<uint64_t>(i + 8) = n8;
            i += 16;
            if (i2 <= 0)
                return 1;
        } while (turn(true));
    }

    // _SP_SET_POS(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_FUNCTION(0x193bc0, "_SP_SET_POS__FP12RS_STACKDATAi", int, _SP_SET_POS, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<EdSprite> sprite(GetSprite(GetStackInt(a0)));
        if (!sprite)
            return 0;
        int n2 = n + 8;
        sprite->x = Float(GetStackInt(n));
        int n3 = n2 + 8;
        sprite->y = Float(GetStackInt(n2));
        sprite->height = -1;
        sprite->width = -1;
        if (a1 >= 4)
        {
            int n4 = n3;
            n3 = n4 + 8;
            sprite->width = GetStackInt(n4);
        }
        if (a1 >= 5)
            sprite->height = GetStackInt(n3);
        return 1;
    }

    // _SP_SET_RGBA(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_FUNCTION(0x193cb0, "_SP_SET_RGBA__FP12RS_STACKDATAi", int, _SP_SET_RGBA, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<EdSprite> sprite(GetSprite(GetStackInt(a0)));
        if (!sprite)
            return 0;
        int n2 = n + 8;
        sprite->red = GetStackInt(n);
        int n3 = n2 + 8;
        sprite->green = GetStackInt(n2);
        int n4 = n3 + 8;
        sprite->blue = GetStackInt(n3);
        sprite->alpha = 128;
        if (a1 >= 5)
            sprite->alpha = GetStackInt(n4);
        return 1;
    }

    // _SP_SET_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackFloat.
    DC_FUNCTION(0x193d80, "_SP_SET_ROT__FP12RS_STACKDATAi", int, _SP_SET_ROT, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<EdSprite> sprite(GetSprite(GetStackInt(a0)));
        if (!sprite)
            return 0;
        sprite->rotated = 1;
        int n2 = n + 8;
        sprite->pivotX = GetStackInt(n);
        sprite->pivotY = GetStackInt(n2);
        sprite->angle = GetStackFloat(n2 + 8);
        return 1;
    }

    // _SP_SET_MOVE(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackFloat.
    DC_FUNCTION(0x193e20, "_SP_SET_MOVE__FP12RS_STACKDATAi", int, _SP_SET_MOVE, (int a0, int a1))
    {
        int n = a0 + 8;
        int sprite = GetSprite(GetStackInt(a0));
        if (!sprite)
            return 0;
        *Pointer<uint32_t>(sprite + 44) = GetStackFloat(n).bits;
        *Pointer<uint32_t>(sprite + 48) = GetStackFloat(n + 8).bits;
        return 1;
    }

    // _SP_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_FUNCTION(0x193ea0, "_SP_DRAW__FP12RS_STACKDATAi", int, _SP_DRAW, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        for (int i = 0; turn(i < a1 - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            Pointer<EdSprite> sprite(GetSprite(GetStackInt(n2)));
            if (sprite)
                sprite->shown = stackInt;
        }
        return 1;
    }

    // _INIT_DRAW_DAY(RS_STACKDATA *, int): it calls EdInitDrawDay.
    DC_FUNCTION(0x193f40, "_INIT_DRAW_DAY__FP12RS_STACKDATAi", int, _INIT_DRAW_DAY, (int a0, int a1))
    {
        EdInitDrawDay();
        return 1;
    }

    // _DRAW_DAY(RS_STACKDATA *, int): it calls EdStartDrawDay.
    DC_FUNCTION(0x193f70, "_DRAW_DAY__FP12RS_STACKDATAi", int, _DRAW_DAY, (int a0, int a1))
    {
        EdStartDrawDay();
        return 1;
    }

    // _MAP_TITLE_OFF(RS_STACKDATA *, int): it calls now_loading_off.
    DC_FUNCTION(0x193fa0, "_MAP_TITLE_OFF__FP12RS_STACKDATAi", int, _MAP_TITLE_OFF, (int a0, int a1))
    {
        now_loading_off();
        return 1;
    }

    // _SET_WIND(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_FUNCTION(0x193fd0, "_SET_WIND__FP12RS_STACKDATAi", int, _SET_WIND, (int a0, int a1))
    {
        int n = a0 + 8;
        edEventInfo().windX = GetStackFloat(a0);
        int n2 = n + 8;
        edEventInfo().windY = GetStackFloat(n);
        edEventInfo().windZ = GetStackFloat(n2);
        edEventInfo().windW = GetStackFloat(n2 + 8);
        return 1;
    }

    // _ASQ_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::ClearSeq.
    DC_FUNCTION(0x194050, "_ASQ_INIT__FP12RS_STACKDATAi", int, _ASQ_INIT, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        if (stackInt >= 0)
        {
            int actSeq = GetActSeq(stackInt);
            if (!actSeq)
                return 0;
            CActionSeq_ClearSeq(actSeq);
            return 1;
        }
        for (int i = 0; turn(i < 10); i++)
        {
            int actSeq = GetActSeq(stackInt);
            if (actSeq)
                CActionSeq_ClearSeq(actSeq);
        }
        return 1;
    }

    // _ASQ_SYNC_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetNPC, CActionSeq::SyncChara.
    DC_FUNCTION(0x194110, "_ASQ_SYNC_CHARA__FP12RS_STACKDATAi", int, _ASQ_SYNC_CHARA, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        int stackInt2 = GetStackInt(a0 + 8);
        int actSeq = GetActSeq(stackInt);
        if (!actSeq)
            return 0;
        int nPC = GetNPC(stackInt2);
        if (stackInt2 == -1)
            nPC = edEventInfo().player.address;
        if (!nPC)
            return 0;
        CActionSeq_SyncChara(actSeq, nPC);
        return 1;
    }

    // _ASQ_SET_POS(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, CActionSeq::SetPos.
    DC_FUNCTION(0x1941d0, "_ASQ_SET_POS__FP12RS_STACKDATAi", int, _ASQ_SET_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        GetPosition(n, vector);
        CActionSeq_SetPos(actSeq, vector);
        return 1;
    }

    // _LOAD_SND_SYNC(RS_STACKDATA *, int): it calls SndSyncBG, SetStack.
    DC_FUNCTION(0x195b90, "_LOAD_SND_SYNC__FP12RS_STACKDATAi", int, _LOAD_SND_SYNC, (int a0, int a1))
    {
        SetStack(a0, SndSyncBG());
        return 1;
    }

    // _DELETE_BGM(RS_STACKDATA *, int): it calls SndBgmStop, SndBgmInit.
    DC_FUNCTION(0x195cc0, "_DELETE_BGM__FP12RS_STACKDATAi", int, _DELETE_BGM, (int a0, int a1))
    {
        SndBgmStop();
        SndBgmInit();
        return 1;
    }

    // _PLAY_BGM(RS_STACKDATA *, int): it calls GetStackInt, SndBgmPlay.
    DC_FUNCTION(0x195cf0, "_PLAY_BGM__FP12RS_STACKDATAi", int, _PLAY_BGM, (int a0, int a1))
    {
        SndBgmPlay(GetStackInt(a0));
        return 1;
    }

    // _STOP_BGM(RS_STACKDATA *, int): it calls SndBgmStop.
    DC_FUNCTION(0x195d20, "_STOP_BGM__FP12RS_STACKDATAi", int, _STOP_BGM, (int a0, int a1))
    {
        SndBgmStop();
        return 1;
    }

    // _SET_BGM_VOL(RS_STACKDATA *, int): it calls GetStackInt, SndSetBgmVol.
    DC_FUNCTION(0x195d50, "_SET_BGM_VOL__FP12RS_STACKDATAi", int, _SET_BGM_VOL, (int a0, int a1))
    {
        SndSetBgmVol(GetStackInt(a0));
        return 1;
    }

    // _SET_BGM_VOLF(RS_STACKDATA *, int): it calls GetStackFloat, SndSetBgmVolf.
    DC_FUNCTION(0x195d80, "_SET_BGM_VOLF__FP12RS_STACKDATAi", int, _SET_BGM_VOLF, (int a0, int a1))
    {
        SndSetBgmVolf(GetStackFloat(a0));
        return 1;
    }

    // _GET_BGM_VOL(RS_STACKDATA *, int): it calls SndGetBgmVol, SetStack.
    DC_FUNCTION(0x195db0, "_GET_BGM_VOL__FP12RS_STACKDATAi", int, _GET_BGM_VOL, (int a0, int a1))
    {
        SetStack(a0, SndGetBgmVol());
        return 1;
    }

    // _GET_BGM_NO(RS_STACKDATA *, int): it calls SndGetBgmNo, SetStack.
    DC_FUNCTION(0x195df0, "_GET_BGM_NO__FP12RS_STACKDATAi", int, _GET_BGM_NO, (int a0, int a1))
    {
        SetStack(a0, SndGetBgmNo());
        return 1;
    }

    // _BGM_FADE_IN(RS_STACKDATA *, int): it calls GetStackInt, SndBgmFadeIn.
    DC_FUNCTION(0x195e90, "_BGM_FADE_IN__FP12RS_STACKDATAi", int, _BGM_FADE_IN, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = -1;
        int stackInt3 = 0;
        if (a1 >= 2)
        {
            int n2 = n;
            n = n2 + 8;
            stackInt2 = GetStackInt(n2);
        }
        if (a1 >= 3)
            stackInt3 = GetStackInt(n);
        SndBgmFadeIn(stackInt, stackInt2, stackInt3);
        return 1;
    }

    // _BGM_FADE_OUT(RS_STACKDATA *, int): it calls GetStackInt, SndBgmFadeOut.
    DC_FUNCTION(0x195f40, "_BGM_FADE_OUT__FP12RS_STACKDATAi", int, _BGM_FADE_OUT, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = 0;
        if (a1 >= 2)
            stackInt2 = GetStackInt(n);
        SndBgmFadeOut(stackInt, stackInt2);
        return 1;
    }

    // _CHECK_BGM_FADE(RS_STACKDATA *, int): it calls SndCheckFade, SetStack.
    DC_FUNCTION(0x195fc0, "_CHECK_BGM_FADE__FP12RS_STACKDATAi", int, _CHECK_BGM_FADE, (int a0, int a1))
    {
        SetStack(a0, SndCheckFade());
        return 1;
    }

    // _PLAY_AMB_BGM(RS_STACKDATA *, int): it calls GetStackInt, SndAmbientPlay.
    DC_FUNCTION(0x196000, "_PLAY_AMB_BGM__FP12RS_STACKDATAi", int, _PLAY_AMB_BGM, (int a0, int a1))
    {
        SndAmbientPlay(GetStackInt(a0));
        return 1;
    }

    // _STOP_AMB_BGM(RS_STACKDATA *, int): it calls SndAmbientStop.
    DC_FUNCTION(0x196030, "_STOP_AMB_BGM__FP12RS_STACKDATAi", int, _STOP_AMB_BGM, (int a0, int a1))
    {
        SndAmbientStop();
        return 1;
    }

    // _SET_AMB_VOLF(RS_STACKDATA *, int): it calls GetStackFloat, SndAmbientSetVolf.
    DC_FUNCTION(0x196060, "_SET_AMB_VOLF__FP12RS_STACKDATAi", int, _SET_AMB_VOLF, (int a0, int a1))
    {
        SndAmbientSetVolf(GetStackFloat(a0));
        return 1;
    }

    // _PLAY_SE(RS_STACKDATA *, int): it calls GetStackInt, GetPosition, GetStackFloat, SndSePlay.
    DC_FUNCTION(0x196090, "_PLAY_SE__FP12RS_STACKDATAi", int, _PLAY_SE, (int a0, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x40);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (a1 < 4)
        {
            int stackInt2 = -1;
            if (a1 == 2)
                stackInt2 = GetStackInt(n);
            SndSePlay(stackInt, stackInt2, 0);
            return 1;
        }
        GetPosition(n, vector);
        int n2 = n + 24;
        Float stackFloat = -1.0f;
        Float stackFloat2 = -1.0f;
        if (a1 >= 5)
        {
            int n3 = n2;
            n2 = n3 + 8;
            stackFloat = GetStackFloat(n3);
        }
        if (a1 >= 6)
            stackFloat2 = GetStackFloat(n2);
        SndSePlay3(stackInt, vector, stackFloat, stackFloat2);
        return 1;
    }

    // _STOP_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSeStop.
    DC_FUNCTION(0x196190, "_STOP_SE__FP12RS_STACKDATAi", int, _STOP_SE, (int a0, int a1))
    {
        SndSeStop(GetStackInt(a0), 0);
        return 1;
    }

    // _SET_SE_VOL(RS_STACKDATA *, int): it calls GetStackInt, SndSetSeVol.
    DC_FUNCTION(0x1961d0, "_SET_SE_VOL__FP12RS_STACKDATAi", int, _SET_SE_VOL, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        SndSetSeVol(stackInt, GetStackInt(a0 + 8), 0);
        return 1;
    }

    // _PLAY_SPECIAL_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSPSePlay.
    DC_FUNCTION(0x196280, "_PLAY_SPECIAL_SE__FP12RS_STACKDATAi", int, _PLAY_SPECIAL_SE, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = -1;
        if (a1 >= 2)
            stackInt2 = GetStackInt(n);
        SndSPSePlay(stackInt, stackInt2);
        return 1;
    }

    // _STOP_SPECIAL_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSPSeStop.
    DC_FUNCTION(0x196300, "_STOP_SPECIAL_SE__FP12RS_STACKDATAi", int, _STOP_SPECIAL_SE, (int a0, int a1))
    {
        SndSPSeStop(GetStackInt(a0));
        return 1;
    }

    // _SET_SPECIAL_SE_VOL(RS_STACKDATA *, int): it calls GetStackInt, GetPosition, GetStackFloat, SndGetVolPan,
    // SndSetSPSeVolf, SndSetSPSePanf.
    DC_FUNCTION(0x196330, "_SET_SPECIAL_SE_VOL__FP12RS_STACKDATAi", int, _SET_SPECIAL_SE_VOL, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<SetSpecialSeVolScriptFrame> setSpecialSeVolScriptFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x40);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        GetPosition(n, vector);
        int n2 = n + 24;
        Float stackFloat = 10.0f;
        Float stackFloat2 = 500.0f;
        if (a1 >= 5)
        {
            int n3 = n2;
            n2 = n3 + 8;
            stackFloat = GetStackFloat(n3);
        }
        if (a1 >= 6)
            stackFloat2 = GetStackFloat(n2);
        SndGetVolPan(AddressOf(setSpecialSeVolScriptFrame, volume), AddressOf(setSpecialSeVolScriptFrame, pan), vector, stackFloat, stackFloat2);
        SndSetSPSeVolf(stackInt, setSpecialSeVolScriptFrame->volume);
        SndSetSPSePanf(stackInt, setSpecialSeVolScriptFrame->pan);
        return 1;
    }

    // _SOUND_OFF_COUNT(RS_STACKDATA *, int): it calls GetStackInt, EdSetSoundOffCount.
    DC_FUNCTION(0x196410, "_SOUND_OFF_COUNT__FP12RS_STACKDATAi", int, _SOUND_OFF_COUNT, (int a0, int a1))
    {
        edEventInfo().soundOffCount = GetStackInt(a0);
        if (edEventInfo().soundOffCount >= 11)
            edEventInfo().soundOffCount = 10;
        EdSetSoundOffCount(edEventInfo().soundOffCount);
        return 1;
    }

    // _GET_V_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x196470, "_GET_V_ARG__FP12RS_STACKDATAi", int, _GET_V_ARG, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 4)
            return 0;
        for (int i = 0; turn(i < a1 - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            SetStack2(n2, asFloat(*Pointer<uint32_t>(AddressOf(g_EdEventInfo, gap3C0[i * 4 + stackInt * 16]).address)));
        }
        return 1;
    }

    // _GET_I_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x196520, "_GET_I_ARG__FP12RS_STACKDATAi", int, _GET_I_ARG, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 8)
            return 0;
        SetStack(n, g_EdEventInfo->iArgs[stackInt]);
        return 1;
    }

    // _GET_F_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x196590, "_GET_F_ARG__FP12RS_STACKDATAi", int, _GET_F_ARG, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 8)
            return 0;
        SetStack(n, g_EdEventInfo->fArgs[stackInt]);
        return 1;
    }

    // _EB_INIT(RS_STACKDATA *, int): it calls GetStackFloat, EBInit.
    DC_FUNCTION(0x196600, "_EB_INIT__FP12RS_STACKDATAi", int, _EB_INIT, (int a0, int a1))
    {
        EBInit(GetStackFloat(a0));
        return 1;
    }

    // _EB_SET_MOTION(RS_STACKDATA *, int): it calls GetStackInt, GetChara, EBSetMotion.
    DC_FUNCTION(0x196630, "_EB_SET_MOTION__FP12RS_STACKDATAi", int, _EB_SET_MOTION, (int a0, int a1))
    {
        Frame<0x250> frame;
        Pointer<EbSetMotionScriptFrame> ebSetMotionScriptFrame(frame + 0x0);
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int chara2 = GetChara(GetStackInt(a0));
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
            {
                ebSetMotionScriptFrame->motions[i] = -1;
                EBSetMotion(chara2, AddressOf(ebSetMotionScriptFrame, motions[0]));
                return 1;
            }
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            ebSetMotionScriptFrame->motions[i] = GetStackInt(n2);
            i++;
        }
    }

    // _EB_SET_KEY(RS_STACKDATA *, int): it calls GetStackFloat, GetStackInt, EBSetKey.
    DC_FUNCTION(0x196700, "_EB_SET_KEY__FP12RS_STACKDATAi", int, _EB_SET_KEY, (int a0, int a1))
    {
        int n = a0 + 8;
        Float stackFloat = GetStackFloat(a0);
        int n2 = n + 8;
        int stackInt = GetStackInt(n);
        int stackInt2 = 0;
        if (a1 >= 3)
            stackInt2 = GetStackInt(n2);
        EBSetKey(stackFloat, stackInt, stackInt2);
        return 1;
    }

    // _EB_LOOP(RS_STACKDATA *, int): it calls EBLoop, SetStack.
    DC_FUNCTION(0x1967a0, "_EB_LOOP__FP12RS_STACKDATAi", int, _EB_LOOP, (int a0, int a1))
    {
        SetStack(a0, EBLoop());
        return 1;
    }

    // _EB_INTRO_START(RS_STACKDATA *, int): it calls EBInitIntro.
    DC_FUNCTION(0x1967e0, "_EB_INTRO_START__FP12RS_STACKDATAi", int, _EB_INTRO_START, (int a0, int a1))
    {
        EBInitIntro();
        return 1;
    }

    // _EB_INTRO_LOOP(RS_STACKDATA *, int): it calls EBIntroLoop, SetStack.
    DC_FUNCTION(0x196810, "_EB_INTRO_LOOP__FP12RS_STACKDATAi", int, _EB_INTRO_LOOP, (int a0, int a1))
    {
        SetStack(a0, EBIntroLoop());
        return 1;
    }

    // _EB_INTRO_END(RS_STACKDATA *, int): it calls EBExit.
    DC_FUNCTION(0x196850, "_EB_INTRO_END__FP12RS_STACKDATAi", int, _EB_INTRO_END, (int a0, int a1))
    {
        EBExit();
        return 1;
    }

    // _EB_DEBUG(RS_STACKDATA *, int): it calls GetStackInt, EBDebug.
    DC_FUNCTION(0x196880, "_EB_DEBUG__FP12RS_STACKDATAi", int, _EB_DEBUG, (int a0, int a1))
    {
        EBDebug(GetStackInt(a0));
        return 1;
    }

    // _EB_FINISH_SOUND(RS_STACKDATA *, int): it calls GetStackInt, EBFinishSound.
    DC_FUNCTION(0x1968b0, "_EB_FINISH_SOUND__FP12RS_STACKDATAi", int, _EB_FINISH_SOUND, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        EBFinishSound(stackInt, GetStackInt(a0 + 8));
        return 1;
    }

    // _LOAD_MAIN_CHARA(RS_STACKDATA *, int): it calls GetStackString, GetStackInt, EdLoadMainChara.
    DC_FUNCTION(0x196910, "_LOAD_MAIN_CHARA__FP12RS_STACKDATAi", int, _LOAD_MAIN_CHARA, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackString = GetStackString(a0);
        int stackString2 = GetStackString(n);
        int stackInt = GetStackInt(n + 8);
        int n2 = 0;
        if (stackInt == 1)
            n2 = EdVillagerBuffer.address;
        EdLoadMainChara(stackString, stackString2, n2);
        return 1;
    }

    // _LOAD_FISHING_DATA(RS_STACKDATA *, int): it calls GetStackInt, FishingInit, FishingLoad, FishingLoadFish,
    // GetStackFloat, FishingSetRect, FishingSetWaterLevel, CEditGround::PickUpPoly and others.
    DC_FUNCTION(0x1969a0, "_LOAD_FISHING_DATA__FP12RS_STACKDATAi", int, _LOAD_FISHING_DATA, (int a0, int a1))
    {
        Frame<0x14050> frame;
        Pointer<BoxCorners> boxCorners(frame + 0x30);
        Pointer<uint8_t> bytes(frame + 0x50);
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        FishingInit();
        FishingLoad(EdVillagerBuffer, 8);
        FishingLoadFish(stackInt, EdVillagerBuffer, 54);
        int n2 = n + 8;
        boxCorners->minX = GetStackFloat(n);
        boxCorners->minY = -1000.0f;
        int n3 = n2 + 8;
        boxCorners->minZ = GetStackFloat(n2);
        int n4 = n3 + 8;
        boxCorners->maxX = GetStackFloat(n3);
        boxCorners->maxY = 1000.0f;
        int n5 = n4 + 8;
        boxCorners->maxZ = GetStackFloat(n4);
        FishingSetRect(boxCorners);
        Float stackFloat = GetStackFloat(n5);
        FishingSetWaterLevel(stackFloat, GetStackFloat(n5 + 8));
        int pickUpPoly = 0;
        int ground = edEventInfo().ground.address;
        if (ground)
        {
            pickUpPoly = CEditGround_PickUpPoly(ground, bytes, boxCorners, 0);
            printf(0x29b100 /* "poly_num = %d\n" */, pickUpPoly);
            if (pickUpPoly >= 1025)
            {
                printf(0x29b110 /* "CPOLY OVER *****************\n" */);
                do
                {
                } while (turn(true));
            }
        }
        FishingSetCPoly(bytes, pickUpPoly);
        return 1;
    }

    // _GOTO_FISHING(RS_STACKDATA *, int): it calls GetChara, CFrame::SearchFrame, CFrame::GetWorldPosition,
    // FishLineInit.
    DC_FUNCTION(0x196b30, "_GOTO_FISHING__FP12RS_STACKDATAi", int, _GOTO_FISHING, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x20);
        Pointer<FVector> vector2(frame + 0x30);
        Pointer<CCharacter> chara2(GetChara(-1));
        if (!chara2)
            return 0;
        callAt<void>(chara2->vtable->getPositionPtr, chara2, vector);
        if (chara2->rootFrame)
        {
            copyBytes(vector2, 0x269c40, 16);
            int frame2 = CFrame_SearchFrame(chara2->rootFrame, 0x29b130 /* "sao" */);
            if (frame2)
                CFrame_GetWorldPosition(frame2, vector, vector2);
            FishLineInit(vector);
        }
        edEventInfo().result = 11;
        return 1;
    }

    // _INIT_FISH(RS_STACKDATA *, int): it calls GetStackFloat, FishingInitFish.
    DC_FUNCTION(0x196c00, "_INIT_FISH__FP12RS_STACKDATAi", int, _INIT_FISH, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<BoxCorners> boxCorners(frame + 0x10);
        int n = a0 + 8;
        boxCorners->minX = GetStackFloat(a0);
        boxCorners->minY = 0.0f;
        int n2 = n + 8;
        boxCorners->minZ = GetStackFloat(n);
        boxCorners->maxX = GetStackFloat(n2);
        boxCorners->minY = 0.0f;
        boxCorners->maxZ = GetStackFloat(n2 + 8);
        FishingInitFish(boxCorners);
        return 1;
    }

    // _EXIT_FISHING(RS_STACKDATA *, int): it calls FishingExit.
    DC_FUNCTION(0x196c80, "_EXIT_FISHING__FP12RS_STACKDATAi", int, _EXIT_FISHING, (int a0, int a1))
    {
        FishingExit();
        return 1;
    }

    // _SET_FISHING_ESA(RS_STACKDATA *, int): it calls GetStackInt, FishingLoadEsa.
    DC_FUNCTION(0x196cb0, "_SET_FISHING_ESA__FP12RS_STACKDATAi", int, _SET_FISHING_ESA, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        FishingLoadEsa(stackInt, edEventInfo().itemFrames[0], 40);
        return 1;
    }
}
