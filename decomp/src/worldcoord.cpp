// An event's world coordinates: a script (`_SET_WORLD_COORD`) places its positions relative to a point and a turn,
// kept at 0x1D3EEE0 (the point, its turn, the matrix to the world and its inverse); GetWorldPos/GetLocalPos map a
// position through them once set. Whether they are set left guest RAM for the native world (world.h:
// worldCoordSet), so every routine that reads or writes it is here, written register by register and resumable at
// each call. The coordinates themselves stay in guest RAM.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void SetWorldCoord(float *point, float *turn): the point and turn kept, the world matrix made (a unit matrix
    // turned by the turn's y), the point copied, the inverse made; the coordinates set.
    DC_FUNCTION(0x18b360, "SetWorldCoord__FPfPf", void, SetWorldCoord, (Pointer<Float> point2, Pointer<Float> turn2))
    {
        sceVu0CopyVector(world_pos, point2);
        worldCoordPoint().w = 1.0f;
        sceVu0CopyVector(world_rot, turn2);
        worldCoordTurn().w = 0.0f;
        sceVu0UnitMatrix(world_local);
        sceVu0RotMatrixY(world_local, world_local, worldCoordTurn().y);
        sceVu0CopyVector(world_local + 48, world_pos);
        sceVu0InversMatrix(local_world, world_local);
        world().worldCoordSet = 1;
    }

    // void GetWorldPos(float *out, float *in): a position in the coordinates, in the world.
    DC_FUNCTION(0x18b430, "GetWorldPos__FPfPf", void, GetWorldPos, (Pointer<Float> out, Pointer<Float> in))
    {
        if (!world().worldCoordSet)
        {
            sceVu0CopyVector(out, in);
            return;
        }
        in[3] = 1.0f;
        sceVu0ApplyMatrix(out, world_local, in);
    }

    // void GetLocalPos(float *out, float *in): a world position, in the coordinates.
    DC_FUNCTION(0x18b510, "GetLocalPos__FPfPf", void, GetLocalPos, (Pointer<Float> out, Pointer<Float> in))
    {
        if (!world().worldCoordSet)
        {
            sceVu0CopyVector(out, in);
            return;
        }
        in[3] = 1.0f;
        sceVu0ApplyMatrix(out, local_world, in);
    }

    // int _SET_WORLD_COORD(RS_STACKDATA *args, int count): the script's command. Six floats (the point's xyz, the
    // turn's xyz) set the coordinates (SetWorldCoord); any other count clears them (the point and turn zero, both
    // matrices unit). 1. The args pointer moves on in v1, which GetStackFloat leaves alone.
    DC_FUNCTION(0x18bc30, "_SET_WORLD_COORD__FP12RS_STACKDATAi", int, _SET_WORLD_COORD, (Pointer<ScriptStackData> args, int count2))
    {
        static constexpr uint32_t kDest[] = {0x1d3eee0, 0x1d3eee4, 0x1d3eee8, 0x1d3eef0, 0x1d3eef4, 0x1d3eef8};
        int i = 0;
        if (count2 != 6)
        {
            world_pos->z = 0.0f;
            world_pos->y = 0.0f;
            world_pos->x = 0.0f;
            world_rot->z = 0.0f;
            world_rot->y = 0.0f;
            world_rot->x = 0.0f;
            sceVu0UnitMatrix(world_local);
            sceVu0UnitMatrix(local_world);
            world().worldCoordSet = 0;
            return 1;
        }
        Pointer<ScriptStackData> arg = args + 1;
        Float coordinate = GetStackFloat(args);
        for (;;)
        {
            *Pointer<uint32_t>(kDest[i]) = coordinate.bits;
            if (i == 2)
                worldCoordPoint().w = 1.0f;
            if (i == 5)
            {
                worldCoordTurn().w = 0.0f;
                SetWorldCoord(world_pos, world_rot);
                return 1;
            }
            Pointer<ScriptStackData> arg2 = arg;
            if (i < 4)
                arg = arg2 + 1;
            i++;
            coordinate = GetStackFloat(arg2);
        }
    }

    // int RunEvent(CRunScript *script, int entry, CDataAlloc2<1> *alloc): the script's work memory (0x1D1B370: the
    // allocator's free space, from its next block, and its size) given, the coordinates cleared, the script run;
    // what CRunScript::run answers.
    DC_FUNCTION(0x1976a0, "RunEvent__FP10CRunScriptiP14CDataAlloc2<1>", int, RunEvent3, (Pointer<CRunScript> script, int entry, Pointer<int> alloc))
    {
        int size = alloc[3] - alloc[2];
        edEventBuffer().base = *alloc + (alloc[2] << 4);
        edEventBuffer().size = size;
        edEventBuffer().used = 0;
        world_rot->w = 0.0f;
        world_rot->z = 0.0f;
        world_rot->y = 0.0f;
        world_rot->x = 0.0f;
        sceVu0CopyVector(world_pos, world_rot);
        sceVu0UnitMatrix(world_local);
        sceVu0UnitMatrix(local_world);
        world().worldCoordSet = 0;
        return CRunScript_run(script, entry);
    }
    DC_WAITS_FOR(0x1976a0, kEdEventScript);

    // set_obj_scale(OBJ_HANDLE *, float *): it calls CFrame::SetScale.
    DC_FUNCTION(0x18ac50, "set_obj_scale__FP10OBJ_HANDLEPf", void, set_obj_scale, (Pointer<ObjectHandle> objectHandle, Pointer<Float> scale))
    {
        Pointer<CMapParts> mapParts = objectHandle->mapParts;
        if (mapParts)
        {
            mapParts->vtable->setScalePtr(mapParts, scale);
            return;
        }
        Pointer<CCharacter> character = objectHandle->character;
        if (character)
        {
            character->vtable->setScalePtr(character, scale);
            return;
        }
        for (int frame = 0; turn(frame < 12); frame++)
        {
            if (objectHandle->frames[frame])
                CFrame_SetScale(objectHandle->frames[frame], scale);
        }
    }

    // get_obj_scale(OBJ_HANDLE *, float *): a leaf (no calls).
    DC_FUNCTION(0x18ad10, "get_obj_scale__FP10OBJ_HANDLEPf", void, get_obj_scale, (Pointer<ObjectHandle> objectHandle, Pointer<Float> out))
    {
        Pointer<CMapParts> mapParts = objectHandle->mapParts;
        if (mapParts)
        {
            mapParts->vtable->getScale(mapParts, out);
            return;
        }
        Pointer<CCharacter> character = objectHandle->character;
        if (character)
        {
            character->vtable->getScale(character, out);
            return;
        }
        for (int frame = 0; turn(frame < 12); frame++)
        {
            Pointer<CFrame> frames = objectHandle->frames[frame];
            if (frames)
            {
                *out = frames->scale.x;
                out[1] = frames->scale.y;
                out[2] = frames->scale.z;
                return;
            }
        }
    }

    // init_obj_anime(int, int, int, int, float *, float *, float *): it calls GetObjAnime, GetObjHandle,
    // sceVu0CopyVector, InitObjAnime.
    DC_FUNCTION(0x18add0, "init_obj_anime__FiiiiPfPfPf", void, init_obj_anime, (int animeNo, int handleNo, int type, int mode, Pointer<Float> speeds, Pointer<Float> from, Pointer<Float> goal))
    {
        Pointer<ObjAnimeSeq> objAnime = GetObjAnime(animeNo);
        int objHandle = GetObjHandle(handleNo);
        if (!objAnime || !objHandle)
            return;
        objAnime->type = type;
        objAnime->mode = mode;
        objAnime->frameName[0] = 0;
        sceVu0CopyVector(AddressOf(objAnime, speed[0]), speeds);
        sceVu0CopyVector(AddressOf(objAnime, start[0]), from);
        sceVu0CopyVector(AddressOf(objAnime, end[0]), goal);
        InitObjAnime3(objHandle + 8, 12, objAnime);
    }

    // sync_obj_obj(OBJ_HANDLE *, OBJ_HANDLE *): it calls CFrame::SetReference.
    DC_FUNCTION(0x18aea0, "sync_obj_obj__FP10OBJ_HANDLEP10OBJ_HANDLE", void, sync_obj_obj, (Pointer<ObjectHandle> objectHandle, Pointer<ObjectHandle> objectHandle2))
    {
        Pointer<CFrame> parent(nullptr);
        for (int frame = 0; turn(frame < 12); frame++)
        {
            Pointer<CFrame> frames = objectHandle->frames[frame];
            if (frames)
            {
                parent = frames;
                break;
            }
        }
        if (!parent)
            return;
        for (int frame = 0; turn(frame < 12); frame++)
        {
            Pointer<CFrame> frames = objectHandle2->frames[frame];
            if (frames)
                CFrame_SetReference(frames, parent);
        }
    }

    // release_obj_obj(OBJ_HANDLE *): it calls CFrame::DeleteReference.
    DC_FUNCTION(0x18af60, "release_obj_obj__FP10OBJ_HANDLE", void, release_obj_obj, (Pointer<ObjectHandle> objectHandle))
    {
        for (int frame = 0; turn(frame < 12); frame++)
        {
            if (objectHandle->frames[frame])
                CFrame_DeleteReference(objectHandle->frames[frame]);
        }
    }

    // set_attr_obj(OBJ_HANDLE *, CFrameAttr &, int, int): it calls CFrame::SetAttr.
    DC_FUNCTION(0x18afd0, "set_attr_obj__FP10OBJ_HANDLER10CFrameAttrii", void, set_attr_obj, (Pointer<ObjectHandle> objectHandle, Pointer<FrameAttributes> frameAttributes, int attr, int on))
    {
        if (objectHandle->character)
        {
            if (!objectHandle->character->rootFrame)
                return;
            CFrame_SetAttr(objectHandle->character->rootFrame, frameAttributes, attr, on);
            return;
        }
        for (int frame = 0; turn(frame < 12); frame++)
        {
            if (objectHandle->frames[frame])
                CFrame_SetAttr(objectHandle->frames[frame], frameAttributes, attr, on);
        }
    }

    // GetActSeq(int): a leaf (no calls).
    DC_FUNCTION(0x18b090, "GetActSeq__Fi", Pointer<CActionSeq>, GetActSeq, (int seqNo))
    {
        if (seqNo >= 0 && seqNo < 10)
            return (g_ActSeq + seqNo * 208).as<CActionSeq>();
        return nullptr;
    }

    // turn_chara(CCharacter *, float *, float): it calls sceVu0SubVector, atan2f, AngleInterpolate.
    DC_FUNCTION(0x18b0e0, "turn_chara__FP10CCharacterPff", void, turn_chara, (Pointer<CCharacter> character2, Pointer<Float> target, Float rate))
    {
        Frame<0x70> frame;
        Pointer<FVector> position(frame + 0x40);
        Pointer<FVector> xyz(frame + 0x50);
        Pointer<FVector> delta(frame + 0x60);
        character2->vtable->getPositionPtr(character2, position);
        character2->vtable->getRotationPtr(character2, xyz);
        sceVu0SubVector(delta, target, position);
        Float angle = atan2f(delta->x, delta->z);
        xyz->y = AngleInterpolate(xyz->y, angle, rate, 0);
        character2->vtable->setRotationPtr(character2, xyz);
    }

    // GetScene(int): a leaf (no calls).
    DC_FUNCTION(0x18b1b0, "GetScene__Fi", Pointer<CCharacter>, GetScene, (int unused))
    {
        return SceneData;
    }

    // GetNPC(int): a leaf (no calls).
    DC_FUNCTION(0x18b1c0, "GetNPC__Fi", int, GetNPC, (int villagerCount))
    {
        if (villagerCount < 0 || villagerCount >= edEventInfo().villagerCount)
            return 0;
        return edEventInfo().villagers.address + (villagerCount * 33) * 160;
    }

    // GetChara(int): a leaf (no calls).
    DC_FUNCTION(0x18b210, "GetChara__Fi", Pointer<CCharacter>, GetChara, (int villagerCount))
    {
        if (villagerCount == -1)
            return edEventInfo().player;
        if (villagerCount < 0 || villagerCount >= edEventInfo().villagerCount)
            return nullptr;
        return Pointer<CCharacter>(edEventInfo().villagers.address + (villagerCount * 33) * 160);
    }

    // GetItemFrame(int): a leaf (no calls).
    DC_FUNCTION(0x18b280, "GetItemFrame__Fi", Pointer<CFrame>, GetItemFrame, (int itemFrame))
    {
        if (itemFrame >= 0 && itemFrame <= 0)
            return g_EdEventInfo->itemFrames[itemFrame];
        return nullptr;
    }

    // DeleteItemFrame(int): it calls CFrame::DeleteReference.
    DC_FUNCTION(0x18b2c0, "DeleteItemFrame__Fi", void, DeleteItemFrame, (int itemFrame))
    {
        if (itemFrame < 0)
            return;
        if (itemFrame > 0)
            return;
        if (!g_EdEventInfo->itemFrames[itemFrame])
            return;
        CFrame_DeleteReference(g_EdEventInfo->itemFrames[itemFrame]);
        g_EdEventInfo->itemFrames[itemFrame] = nullptr;
    }

    // GetVillagerInfo(int): a leaf (no calls).
    DC_FUNCTION(0x18b320, "GetVillagerInfo__Fi", Pointer<int>, GetVillagerInfo, (int villagerNo))
    {
        if (villagerNo >= 0 && villagerNo < 16)
            return edEventInfo().villagerInfo + villagerNo * 36;
        return nullptr;
    }

    // GetWorldRotY(float): a leaf (no calls).
    DC_FUNCTION(0x18b480, "GetWorldRotY__Ff", Float, GetWorldRotY, (Float angle))
    {
        Float y = angle + worldCoordTurn().y;
        if (y > 3.141592f)
            y -= 6.283184f;
        if (y < -3.141592f)
            return y + 6.283184f;
        return y;
    }

    // GetWorldRot(float *, float *): it calls sceVu0CopyVector, GetWorldRotY.
    DC_FUNCTION(0x18b4d0, "GetWorldRot__FPfPf", void, GetWorldRot, (Pointer<Float> worldRot, Pointer<Float> angles))
    {
        sceVu0CopyVector(worldRot, angles);
        worldRot[1] = GetWorldRotY(worldRot[1]);
    }

    // GetLocalRotY(float): a leaf (no calls).
    DC_FUNCTION(0x18b560, "GetLocalRotY__Ff", Float, GetLocalRotY, (Float atan2f2))
    {
        Float y = atan2f2 - worldCoordTurn().y;
        if (y > 3.141592f)
            y -= 6.283184f;
        if (y < -3.141592f)
            return y + 6.283184f;
        return y;
    }

    // GetLocalRot(float *, float *): it calls sceVu0CopyVector, GetLocalRotY.
    DC_FUNCTION(0x18b5b0, "GetLocalRot__FPfPf", void, GetLocalRot, (Pointer<Float> localRot, Pointer<Float> angles))
    {
        sceVu0CopyVector(localRot, angles);
        localRot[1] = GetLocalRotY(localRot[1]);
    }

    // GetPosition(RS_STACKDATA *, float *): it calls GetStackFloat, GetWorldPos.
    DC_FUNCTION(0x18b5f0, "GetPosition__FP12RS_STACKDATAPf", void, GetPosition, (Pointer<ScriptStackData> scriptStackData, Pointer<Float> in))
    {
        *in = GetStackFloat(scriptStackData);
        in[1] = GetStackFloat(scriptStackData + 1);
        in[2] = GetStackFloat(scriptStackData + 2);
        in[3] = 1.0f;
        GetWorldPos(in, in);
    }

    // SetPosition(RS_STACKDATA *, float *): it calls GetLocalPos, SetStack.
    DC_FUNCTION(0x18b650, "SetPosition__FP12RS_STACKDATAPf", void, SetPosition, (Pointer<ScriptStackData> scriptStackData, Pointer<FVector> in))
    {
        in->w = 1.0f;
        GetLocalPos(in, in);
        SetStack2(scriptStackData, in->x);
        SetStack2(scriptStackData + 1, in->y);
        SetStack2(scriptStackData + 2, in->z);
    }

    // GetRotation(RS_STACKDATA *, float *): it calls GetStackFloat, GetWorldRot.
    DC_FUNCTION(0x18b6d0, "GetRotation__FP12RS_STACKDATAPf", void, GetRotation, (Pointer<ScriptStackData> scriptStackData, Pointer<Float> out))
    {
        *out = GetStackFloat(scriptStackData);
        out[1] = GetStackFloat(scriptStackData + 1);
        out[2] = GetStackFloat(scriptStackData + 2);
        out[3] = 0.0f;
        GetWorldRot(out, out);
    }

    // SetRotation(RS_STACKDATA *, float *): it calls GetLocalRot, SetStack.
    DC_FUNCTION(0x18b730, "SetRotation__FP12RS_STACKDATAPf", void, SetRotation, (Pointer<ScriptStackData> scriptStackData, Pointer<FVector> vector))
    {
        vector->w = 0.0f;
        GetLocalRot(vector, vector);
        SetStack2(scriptStackData, vector->x);
        SetStack2(scriptStackData + 1, vector->y);
        SetStack2(scriptStackData + 2, vector->z);
    }

    // GetFileName(char *, char *): it calls strcpy, strcat.
    DC_FUNCTION(0x18b7b0, "GetFileName__FPcPc", void, GetFileName, (Pointer<char> fileName, Pointer<char> path))
    {
        if (*path == 47)
        {
            strcpy(fileName, path + 1);
            return;
        }
        strcpy(fileName, g_CurrentDir_3);
        strcat(fileName, path);
    }

    // _TEST(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18b830, "_TEST__FP12RS_STACKDATAi", int, _TEST, (Pointer<ScriptStackData> args, int argCount))
    {
        return 1;
    }

    // exch_ok_cancel(int): a leaf (no calls).
    DC_FUNCTION(0x18b840, "exch_ok_cancel__Fi", int, exch_ok_cancel, (int a0))
    {
        int otherButtons = a0 & -97;
        if (a0 & 32)
            otherButtons |= 64;
        if (a0 & 64)
            return otherButtons | 32;
        return otherButtons;
    }

    // _GET_PADON(RS_STACKDATA *, int): it calls CGamePad::GetPadOn, exch_ok_cancel, SetStack.
    DC_FUNCTION(0x18b880, "_GET_PADON__FP12RS_STACKDATAi", int, _GET_PADON, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount <= 0)
            return 0;
        SetStack(args, exch_ok_cancel(CGamePad_GetPadOn(GamePad)));
        return 1;
    }

    // _GET_PADDOWN(RS_STACKDATA *, int): it calls CGamePad::GetPadDown, exch_ok_cancel, SetStack.
    DC_FUNCTION(0x18b8f0, "_GET_PADDOWN__FP12RS_STACKDATAi", int, _GET_PADDOWN, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount <= 0)
            return 0;
        SetStack(args, exch_ok_cancel(CGamePad_GetPadDown(GamePad)));
        return 1;
    }

    // _GET_PADUP(RS_STACKDATA *, int): it calls CGamePad::GetPadUp, exch_ok_cancel, SetStack.
    DC_FUNCTION(0x18b960, "_GET_PADUP__FP12RS_STACKDATAi", int, _GET_PADUP, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount <= 0)
            return 0;
        SetStack(args, exch_ok_cancel(CGamePad_GetPadUp(GamePad)));
        return 1;
    }

    // _GET_APAD(RS_STACKDATA *, int): it calls CGamePad::GetLXf, SetStack, CGamePad::GetLYf, CGamePad::GetRXf,
    // CGamePad::GetRYf.
    DC_FUNCTION(0x18b9d0, "_GET_APAD__FP12RS_STACKDATAi", int, _GET_APAD, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args;
        if (argCount > 0)
        {
            Float lXf = CGamePad_GetLXf(GamePad);
            SetStack2(arg++, lXf);
        }
        if (argCount >= 2)
        {
            Float lYf = CGamePad_GetLYf(GamePad);
            SetStack2(arg++, lYf);
        }
        if (argCount >= 3)
        {
            Float rXf = CGamePad_GetRXf(GamePad);
            SetStack2(arg++, rXf);
        }
        if (argCount < 4)
            return 1;
        SetStack2(arg, CGamePad_GetRYf(GamePad));
        return 1;
    }

    // _GET_RANDOM(RS_STACKDATA *, int): it calls rand, SetStack.
    DC_FUNCTION(0x18bac0, "_GET_RANDOM__FP12RS_STACKDATAi", int, _GET_RANDOM, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount <= 0)
            return 0;
        SetStack(args, rand());
        return 1;
    }

    // _SET_RETURN_CODE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18bb20, "_SET_RETURN_CODE__FP12RS_STACKDATAi", int, _SET_RETURN_CODE, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().result = GetStackInt(args);
        return 1;
    }

    // _NEXT_EVENT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18bb50, "_NEXT_EVENT__FP12RS_STACKDATAi", int, _NEXT_EVENT, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().nextEvent = GetStackInt(args);
        return 1;
    }

    // _GOTO_INTERIOR(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, strcpy.
    DC_FUNCTION(0x18bb80, "_GOTO_INTERIOR__FP12RS_STACKDATAi", int, _GOTO_INTERIOR, (Pointer<ScriptStackData> args, int argCount))
    {
        edEventInfo().interiorNo = GetStackInt(args);
        strcpy(AddressOf(g_EdEventInfo, interiorName), GetStackString(args + 1));
        if (argCount >= 3)
            edEventInfo().interiorArg = GetStackInt(args + 2);
        else
            edEventInfo().interiorArg = -1;
        edEventInfo().result = 4;
        return 4;
    }

    // EdResumeEvent(): it calls CRunScript::resume.
    DC_FUNCTION(0x1977b0, "EdResumeEvent__Fv", void, EdResumeEvent, ())
    {
        CRunScript_resume(g_EdEventScript);
    }
    DC_WAITS(0x1977b0);

    // EdEventSkip(): it calls CRunScript::skip.
    DC_FUNCTION(0x1977e0, "EdEventSkip__Fv", void, EdEventSkip, ())
    {
        CRunScript_skip(g_EdEventScript);
    }
    DC_WAITS(0x1977e0);

    // EdEventAllClear(): it calls CCharacter::ClearTexAnime, CTexAnimeData::Initialize, CCharacter::InitializeTexAnime,
    // CCharacter::DeleteExtendTexture, CCharacter::DeleteExtendMotion, GetNPC, CTextureManager::DeleteTextureBlock,
    // CCharacter::SetMotionCamera and others.
    DC_FUNCTION(0x197810, "EdEventAllClear__Fv", void, EdEventAllClear, ())
    {
        CCharacter_ClearTexAnime(edEventInfo().player);
        if (edEventInfo().playerTexAnime)
        {
            int count = 0;
            int playerTexAnimeCount;
            for (;;)
            {
                playerTexAnimeCount = edEventInfo().playerTexAnimeCount;
                if (count >= playerTexAnimeCount)
                    break;
                loopTurned();
                CTexAnimeData_Initialize(edEventInfo().playerTexAnime + count * 88);
                count++;
            }
            CCharacter_InitializeTexAnime(edEventInfo().player, edEventInfo().playerTexAnime, playerTexAnimeCount);
        }
        CCharacter_DeleteExtendTexture(edEventInfo().player, edEventInfo().playerExtTex);
        CCharacter_DeleteExtendMotion(edEventInfo().player);
        Pointer<CCharacter> player = edEventInfo().player;
        player->motionNo = 0;
        player->motionFlags = 0;
        player->motionOverride = -1.0f;
        for (int villagerCount = 0; turn(villagerCount < edEventInfo().villagerCount); villagerCount++)
        {
            Pointer<CNPCharacter> nPC(GetNPC(villagerCount));
            if (nPC)
            {
                int textureGroup = nPC->textureGroup;
                if (textureGroup >= 54)
                    CTextureManager_DeleteTextureBlock(TexManager, textureGroup);
                nPC.as<CCharacter>()->vtable->initialize(nPC);
                CCharacter_InitializeTexAnime(nPC, 0, 0);
            }
        }
        CCharacter_SetMotionCamera(edEventInfo().player, edEventInfo().camera);
        for (int i = 0; turn(i <= 0); i++)
            DeleteItemFrame(i);
        CCharacter_Initialize(SceneData);
        for (int i = 45; turn(i < 50); i++)
            CTextureManager_DeleteTextureBlock(TexManager, i);
        for (int i = 0; turn(i < 10); i++)
            CActionSeq_ClearSeq(g_ActSeq + i * 208);
    }

    // EdRunEvent(int, CDataAlloc2<1> *): it calls RunEvent.
    DC_FUNCTION(0x197770, "EdRunEvent__FiP14CDataAlloc2<1>", int, EdRunEvent, (int entry, int alloc))
    {
        return RunEvent3(g_EdEventScript, entry, alloc);
    }
    DC_WAITS(0x197770);
}
