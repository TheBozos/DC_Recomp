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

    namespace
    { // lui of the coordinates' block
        // The block (0x1D3EEE0): the point (xyz, w 1), the turn (y in its second word), the world matrix and its
        // inverse, and a copy of the point.
        constexpr uint32_t kPoint = 0x1d3eee0, kTurn = 0x1d3eef0, kMatrix = 0x1d3ef00, kPointCopy = 0x1d3ef30;
        constexpr uint32_t kInverse = 0x1d3ef40;
        constexpr uint32_t kOne = 0x3f800000;

    }

    // void SetWorldCoord(float *point, float *turn): the point and turn kept, the world matrix made (a unit matrix
    // turned by the turn's y), the point copied, the inverse made; the coordinates set.
    DC_FUNCTION(0x18b360, "SetWorldCoord__FPfPf", void, SetWorldCoord, (int point2, int turn2))
    {
        sceVu0CopyVector(kPoint, point2);
        worldCoordPoint().w = 1.0f;
        sceVu0CopyVector(kTurn, turn2);
        worldCoordTurn().w = 0.0f;
        sceVu0UnitMatrix(kMatrix);
        sceVu0RotMatrixY(kMatrix, kMatrix, worldCoordTurn().y);
        sceVu0CopyVector(kPointCopy, kPoint);
        sceVu0InversMatrix(kInverse, kMatrix);
        world().worldCoordSet = 1;
    }

    // void GetWorldPos(float *out, float *in): a position in the coordinates, in the world.
    DC_FUNCTION(0x18b430, "GetWorldPos__FPfPf", void, GetWorldPos, (int out, int in))
    {
        if (!world().worldCoordSet)
        {
            sceVu0CopyVector(out, in);
            return;
        }
        *Pointer<uint32_t>(in + 12) = kOne;
        sceVu0ApplyMatrix(out, kMatrix, in);
    }

    // void GetLocalPos(float *out, float *in): a world position, in the coordinates.
    DC_FUNCTION(0x18b510, "GetLocalPos__FPfPf", void, GetLocalPos, (int out, int in))
    {
        if (!world().worldCoordSet)
        {
            sceVu0CopyVector(out, in);
            return;
        }
        *Pointer<uint32_t>(in + 12) = kOne;
        sceVu0ApplyMatrix(out, kInverse, in);
    }

    // int _SET_WORLD_COORD(RS_STACKDATA *args, int count): the script's command. Six floats (the point's xyz, the
    // turn's xyz) set the coordinates (SetWorldCoord); any other count clears them (the point and turn zero, both
    // matrices unit). 1. The args pointer moves on in v1, which GetStackFloat leaves alone.
    DC_FUNCTION(0x18bc30, "_SET_WORLD_COORD__FP12RS_STACKDATAi", int, _SET_WORLD_COORD, (int args, int count2))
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
            sceVu0UnitMatrix(kMatrix);
            sceVu0UnitMatrix(kInverse);
            world().worldCoordSet = 0;
            return 1;
        }
        int n = args + 8;
        Float stackFloat = GetStackFloat(args);
        for (;;)
        {
            *Pointer<uint32_t>(kDest[i]) = stackFloat.bits;
            if (i == 2)
                worldCoordPoint().w = 1.0f;
            if (i == 5)
            {
                worldCoordTurn().w = 0.0f;
                SetWorldCoord(world_pos, world_rot);
                return 1;
            }
            int n2 = n;
            if (i < 4)
                n = n2 + 8;
            i++;
            stackFloat = GetStackFloat(n2);
        }
    }

    // int RunEvent(CRunScript *script, int entry, CDataAlloc2<1> *alloc): the script's work memory (0x1D1B370: the
    // allocator's free space, from its next block, and its size) given, the coordinates cleared, the script run;
    // what CRunScript::run answers.
    DC_FUNCTION(0x1976a0, "RunEvent__FP10CRunScriptiP14CDataAlloc2<1>", int, RunEvent3, (int script, int entry, int alloc))
    {
        int n = *Pointer<uint32_t>(alloc + 8);
        int n2 = *Pointer<uint32_t>(alloc + 12) - n;
        edEventBuffer().base = *Pointer<uint32_t>(alloc) + (n << 4);
        edEventBuffer().size = n2;
        edEventBuffer().used = 0;
        world_rot->w = 0.0f;
        world_rot->z = 0.0f;
        world_rot->y = 0.0f;
        world_rot->x = 0.0f;
        sceVu0CopyVector(kPoint, kTurn);
        sceVu0UnitMatrix(kMatrix);
        sceVu0UnitMatrix(kInverse);
        world().worldCoordSet = 0;
        return CRunScript_run(script, entry);
    }
    DC_WAITS_FOR(0x1976a0, kEdEventScript);

    // set_obj_scale(OBJ_HANDLE *, float *): it calls CFrame::SetScale.
    DC_FUNCTION(0x18ac50, "set_obj_scale__FP10OBJ_HANDLEPf", void, set_obj_scale, (Pointer<ObjectHandle> a0, int a1))
    {
        Pointer<CMapParts> mapParts = a0->mapParts;
        if (mapParts)
        {
            callAt<void>(mapParts->vtable->setScalePtr, int(mapParts.address), a1);
            return;
        }
        Pointer<CCharacter> character2 = a0->character;
        if (character2)
        {
            callAt<void>(character2->vtable->setScalePtr, int(character2.address), a1);
            return;
        }
        for (int i = 0; turn(i < 12); i++)
        {
            int frames = a0->frames[i].address;
            if (frames)
                CFrame_SetScale(frames, a1);
        }
    }

    // get_obj_scale(OBJ_HANDLE *, float *): a leaf (no calls).
    DC_FUNCTION(0x18ad10, "get_obj_scale__FP10OBJ_HANDLEPf", void, get_obj_scale, (Pointer<ObjectHandle> a0, int a1))
    {
        Pointer<CMapParts> mapParts = a0->mapParts;
        if (mapParts)
        {
            callAt<void>(mapParts->vtable->getScale, int(mapParts.address), a1);
            return;
        }
        Pointer<CCharacter> character2 = a0->character;
        if (character2)
        {
            callAt<void>(character2->vtable->getScale, int(character2.address), a1);
            return;
        }
        for (int i = 0; turn(i < 12); i++)
        {
            Pointer<CFrame> frames = a0->frames[i];
            if (frames)
            {
                *Pointer<uint32_t>(a1) = frames->scaleX.bits;
                *Pointer<uint32_t>(a1 + 4) = frames->scaleY.bits;
                *Pointer<uint32_t>(a1 + 8) = frames->scaleZ.bits;
                return;
            }
        }
    }

    // init_obj_anime(int, int, int, int, float *, float *, float *): it calls GetObjAnime, GetObjHandle,
    // sceVu0CopyVector, InitObjAnime.
    DC_FUNCTION(0x18add0, "init_obj_anime__FiiiiPfPfPf", void, init_obj_anime, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Pointer<ObjAnimeSeq> objAnime(GetObjAnime(a0));
        int objHandle = GetObjHandle(a1);
        if (!objAnime || !objHandle)
            return;
        objAnime->type = a2;
        objAnime->mode = a3;
        objAnime->frameName = 0;
        sceVu0CopyVector(int(AddressOf(objAnime, speed[0]).address), a4);
        sceVu0CopyVector(int(AddressOf(objAnime, start[0]).address), a5);
        sceVu0CopyVector(int(AddressOf(objAnime, end[0]).address), a6);
        InitObjAnime3(objHandle + 8, 12, objAnime);
    }

    // sync_obj_obj(OBJ_HANDLE *, OBJ_HANDLE *): it calls CFrame::SetReference.
    DC_FUNCTION(0x18aea0, "sync_obj_obj__FP10OBJ_HANDLEP10OBJ_HANDLE", void, sync_obj_obj, (Pointer<ObjectHandle> a0, Pointer<ObjectHandle> a1))
    {
        int n = 0;
        for (int i = 0; turn(i < 12); i++)
        {
            int frames = a0->frames[i].address;
            if (frames)
            {
                n = frames;
                break;
            }
        }
        if (!n)
            return;
        for (int i = 0; turn(i < 12); i++)
        {
            int frames = a1->frames[i].address;
            if (frames)
                CFrame_SetReference(frames, n);
        }
    }

    // release_obj_obj(OBJ_HANDLE *): it calls CFrame::DeleteReference.
    DC_FUNCTION(0x18af60, "release_obj_obj__FP10OBJ_HANDLE", void, release_obj_obj, (Pointer<ObjectHandle> a0))
    {
        for (int i = 0; turn(i < 12); i++)
        {
            int frames = a0->frames[i].address;
            if (frames)
                CFrame_DeleteReference(frames);
        }
    }

    // set_attr_obj(OBJ_HANDLE *, CFrameAttr &, int, int): it calls CFrame::SetAttr.
    DC_FUNCTION(0x18afd0, "set_attr_obj__FP10OBJ_HANDLER10CFrameAttrii", void, set_attr_obj, (Pointer<ObjectHandle> a0, int a1, int a2, int a3))
    {
        Pointer<CCharacter> character2 = a0->character;
        if (character2)
        {
            int rootFrame = character2->rootFrame.address;
            if (!rootFrame)
                return;
            CFrame_SetAttr(rootFrame, a1, a2, a3);
            return;
        }
        for (int i = 0; turn(i < 12); i++)
        {
            int frames = a0->frames[i].address;
            if (frames)
                CFrame_SetAttr(frames, a1, a2, a3);
        }
    }

    // GetActSeq(int): a leaf (no calls).
    DC_FUNCTION(0x18b090, "GetActSeq__Fi", int, GetActSeq, (int a0))
    {
        if (a0 >= 0 && a0 < 10)
            return (g_ActSeq + a0 * 208).address;
        return 0;
    }

    // turn_chara(CCharacter *, float *, float): it calls sceVu0SubVector, atan2f, AngleInterpolate.
    DC_FUNCTION(0x18b0e0, "turn_chara__FP10CCharacterPff", void, turn_chara, (Pointer<CCharacter> a0, int a1, Float a2))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x60);
        callAt<void>(a0->vtable->getPositionPtr, int(a0.address), int(frame + 0x40), Float(a2));
        callAt<void>(a0->vtable->getRotationPtr, int(a0.address), int(frame + 0x50));
        sceVu0SubVector(vector.address, a1, frame + 0x40);
        Float atan2f2 = atan2f(vector->x, vector->z);
        Float f2 = asFloat(*Pointer<uint32_t>(frame + 0x54));
        *Pointer<uint32_t>(frame + 0x54) = AngleInterpolate(f2, atan2f2, a2, 0).bits;
        callAt<void>(a0->vtable->setRotationPtr, int(a0.address), int(frame + 0x50), Float(f2), Float(atan2f2), Float(a2));
    }

    // GetScene(int): a leaf (no calls).
    DC_FUNCTION(0x18b1b0, "GetScene__Fi", int, GetScene, (int a0))
    {
        return SceneData.address;
    }

    // GetNPC(int): a leaf (no calls).
    DC_FUNCTION(0x18b1c0, "GetNPC__Fi", int, GetNPC, (int a0))
    {
        if (a0 < 0 || a0 >= edEventInfo().villagerCount)
            return 0;
        int n = a0 * 33;
        return edEventInfo().villagers + n * 160;
    }

    // GetChara(int): a leaf (no calls).
    DC_FUNCTION(0x18b210, "GetChara__Fi", int, GetChara, (int a0))
    {
        if (a0 == -1)
            return edEventInfo().player.address;
        if (a0 < 0 || a0 >= edEventInfo().villagerCount)
            return 0;
        int n = a0 * 33;
        return edEventInfo().villagers + n * 160;
    }

    // GetItemFrame(int): a leaf (no calls).
    DC_FUNCTION(0x18b280, "GetItemFrame__Fi", int, GetItemFrame, (int a0))
    {
        if (a0 >= 0 && a0 <= 0)
            return g_EdEventInfo->itemFrames[a0].address;
        return 0;
    }

    // DeleteItemFrame(int): it calls CFrame::DeleteReference.
    DC_FUNCTION(0x18b2c0, "DeleteItemFrame__Fi", void, DeleteItemFrame, (int a0))
    {
        if (a0 < 0)
            return;
        if (a0 > 0)
            return;
        int itemFrames = g_EdEventInfo->itemFrames[a0].address;
        if (!itemFrames)
            return;
        CFrame_DeleteReference(itemFrames);
        g_EdEventInfo->itemFrames[a0] = nullptr;
    }

    // GetVillagerInfo(int): a leaf (no calls).
    DC_FUNCTION(0x18b320, "GetVillagerInfo__Fi", int, GetVillagerInfo, (int a0))
    {
        if (a0 >= 0 && a0 < 16)
            return edEventInfo().villagerInfo + a0 * 144;
        return 0;
    }

    // GetWorldRotY(float): a leaf (no calls).
    DC_FUNCTION(0x18b480, "GetWorldRotY__Ff", Float, GetWorldRotY, (Float a0))
    {
        Float f2 = a0 + worldCoordTurn().y;
        if (f2 > 3.141592f)
            f2 -= 6.283184f;
        if (f2 < -3.141592f)
            return f2 + 6.283184f;
        return f2;
    }

    // GetWorldRot(float *, float *): it calls sceVu0CopyVector, GetWorldRotY.
    DC_FUNCTION(0x18b4d0, "GetWorldRot__FPfPf", void, GetWorldRot, (int a0, int a1))
    {
        sceVu0CopyVector(a0, a1);
        *Pointer<uint32_t>(a0 + 4) = GetWorldRotY(asFloat(*Pointer<uint32_t>(a0 + 4))).bits;
    }

    // GetLocalRotY(float): a leaf (no calls).
    DC_FUNCTION(0x18b560, "GetLocalRotY__Ff", Float, GetLocalRotY, (Float a0))
    {
        Float f2 = a0 - worldCoordTurn().y;
        if (f2 > 3.141592f)
            f2 -= 6.283184f;
        if (f2 < -3.141592f)
            return f2 + 6.283184f;
        return f2;
    }

    // GetLocalRot(float *, float *): it calls sceVu0CopyVector, GetLocalRotY.
    DC_FUNCTION(0x18b5b0, "GetLocalRot__FPfPf", void, GetLocalRot, (int a0, int a1))
    {
        sceVu0CopyVector(a0, a1);
        *Pointer<uint32_t>(a0 + 4) = GetLocalRotY(asFloat(*Pointer<uint32_t>(a0 + 4))).bits;
    }

    // GetPosition(RS_STACKDATA *, float *): it calls GetStackFloat, GetWorldPos.
    DC_FUNCTION(0x18b5f0, "GetPosition__FP12RS_STACKDATAPf", void, GetPosition, (int a0, int a1))
    {
        int n = a0 + 8;
        *Pointer<uint32_t>(a1) = GetStackFloat(a0).bits;
        *Pointer<uint32_t>(a1 + 4) = GetStackFloat(n).bits;
        *Pointer<uint32_t>(a1 + 8) = GetStackFloat(n + 8).bits;
        *Pointer<uint32_t>(a1 + 12) = 0x3f800000;
        GetWorldPos(a1, a1);
    }

    // SetPosition(RS_STACKDATA *, float *): it calls GetLocalPos, SetStack.
    DC_FUNCTION(0x18b650, "SetPosition__FP12RS_STACKDATAPf", void, SetPosition, (int a0, Pointer<FVector> a1))
    {
        a1->w = 1.0f;
        GetLocalPos(a1, a1);
        int n = a0 + 8;
        SetStack2(a0, a1->x);
        SetStack2(n, a1->y);
        SetStack2(n + 8, a1->z);
    }

    // GetRotation(RS_STACKDATA *, float *): it calls GetStackFloat, GetWorldRot.
    DC_FUNCTION(0x18b6d0, "GetRotation__FP12RS_STACKDATAPf", void, GetRotation, (int a0, int a1))
    {
        int n = a0 + 8;
        *Pointer<uint32_t>(a1) = GetStackFloat(a0).bits;
        *Pointer<uint32_t>(a1 + 4) = GetStackFloat(n).bits;
        *Pointer<uint32_t>(a1 + 8) = GetStackFloat(n + 8).bits;
        *Pointer<uint32_t>(a1 + 12) = 0;
        GetWorldRot(a1, a1);
    }

    // SetRotation(RS_STACKDATA *, float *): it calls GetLocalRot, SetStack.
    DC_FUNCTION(0x18b730, "SetRotation__FP12RS_STACKDATAPf", void, SetRotation, (int a0, Pointer<FVector> a1))
    {
        a1->w = 0.0f;
        GetLocalRot(a1, a1);
        int n = a0 + 8;
        SetStack2(a0, a1->x);
        SetStack2(n, a1->y);
        SetStack2(n + 8, a1->z);
    }

    // GetFileName(char *, char *): it calls strcpy, strcat.
    DC_FUNCTION(0x18b7b0, "GetFileName__FPcPc", void, GetFileName, (int a0, int a1))
    {
        if (int8_t(*Pointer<uint8_t>(a1)) == 47)
        {
            strcpy(a0, a1 + 1);
            return;
        }
        strcpy(a0, g_CurrentDir_3.address);
        strcat(a0, a1);
    }

    // _TEST(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18b830, "_TEST__FP12RS_STACKDATAi", int, _TEST, (int a0, int a1))
    {
        return 1;
    }

    // exch_ok_cancel(int): a leaf (no calls).
    DC_FUNCTION(0x18b840, "exch_ok_cancel__Fi", int, exch_ok_cancel, (int a0))
    {
        int n = a0 & 64;
        int n2 = a0 & -97;
        if (a0 & 32)
            n2 = n2 | 64;
        if (n)
            return n2 | 32;
        return n2;
    }

    // _GET_PADON(RS_STACKDATA *, int): it calls CGamePad::GetPadOn, exch_ok_cancel, SetStack.
    DC_FUNCTION(0x18b880, "_GET_PADON__FP12RS_STACKDATAi", int, _GET_PADON, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, exch_ok_cancel(CGamePad_GetPadOn(GamePad)));
        return 1;
    }

    // _GET_PADDOWN(RS_STACKDATA *, int): it calls CGamePad::GetPadDown, exch_ok_cancel, SetStack.
    DC_FUNCTION(0x18b8f0, "_GET_PADDOWN__FP12RS_STACKDATAi", int, _GET_PADDOWN, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, exch_ok_cancel(CGamePad_GetPadDown(GamePad)));
        return 1;
    }

    // _GET_PADUP(RS_STACKDATA *, int): it calls CGamePad::GetPadUp, exch_ok_cancel, SetStack.
    DC_FUNCTION(0x18b960, "_GET_PADUP__FP12RS_STACKDATAi", int, _GET_PADUP, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, exch_ok_cancel(CGamePad_GetPadUp(GamePad)));
        return 1;
    }

    // _GET_APAD(RS_STACKDATA *, int): it calls CGamePad::GetLXf, SetStack, CGamePad::GetLYf, CGamePad::GetRXf,
    // CGamePad::GetRYf.
    DC_FUNCTION(0x18b9d0, "_GET_APAD__FP12RS_STACKDATAi", int, _GET_APAD, (int a0, int a1))
    {
        int n = a0;
        if (a1 > 0)
        {
            Float lXf = CGamePad_GetLXf(GamePad);
            int n2 = n;
            n = n2 + 8;
            SetStack2(n2, lXf);
        }
        if (a1 >= 2)
        {
            Float lYf = CGamePad_GetLYf(GamePad);
            int n2 = n;
            n = n2 + 8;
            SetStack2(n2, lYf);
        }
        if (a1 >= 3)
        {
            Float rXf = CGamePad_GetRXf(GamePad);
            int n2 = n;
            n = n2 + 8;
            SetStack2(n2, rXf);
        }
        if (a1 < 4)
            return 1;
        SetStack2(n, CGamePad_GetRYf(GamePad));
        return 1;
    }

    // _GET_RANDOM(RS_STACKDATA *, int): it calls rand, SetStack.
    DC_FUNCTION(0x18bac0, "_GET_RANDOM__FP12RS_STACKDATAi", int, _GET_RANDOM, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, rand());
        return 1;
    }

    // _SET_RETURN_CODE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18bb20, "_SET_RETURN_CODE__FP12RS_STACKDATAi", int, _SET_RETURN_CODE, (int a0, int a1))
    {
        edEventInfo().result = GetStackInt(a0);
        return 1;
    }

    // _NEXT_EVENT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18bb50, "_NEXT_EVENT__FP12RS_STACKDATAi", int, _NEXT_EVENT, (int a0, int a1))
    {
        edEventInfo().nextEvent = GetStackInt(a0);
        return 1;
    }

    // _GOTO_INTERIOR(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, strcpy.
    DC_FUNCTION(0x18bb80, "_GOTO_INTERIOR__FP12RS_STACKDATAi", int, _GOTO_INTERIOR, (int a0, int a1))
    {
        int n = a0 + 8;
        edEventInfo().interiorNo = GetStackInt(a0);
        int n2 = n + 8;
        strcpy(0x1d3d480, GetStackString(n));
        if (a1 >= 3)
            edEventInfo().interiorArg = GetStackInt(n2);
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
            int i = 0;
            int playerTexAnimeCount;
            for (;;)
            {
                playerTexAnimeCount = edEventInfo().playerTexAnimeCount;
                if (i >= playerTexAnimeCount)
                    break;
                loopTurned();
                CTexAnimeData_Initialize(edEventInfo().playerTexAnime + i * 88);
                i++;
            }
            CCharacter_InitializeTexAnime(edEventInfo().player, edEventInfo().playerTexAnime, playerTexAnimeCount);
        }
        CCharacter_DeleteExtendTexture(edEventInfo().player, edEventInfo().playerExtTex);
        CCharacter_DeleteExtendMotion(edEventInfo().player);
        Pointer<CCharacter> player = edEventInfo().player;
        player->motionNo = 0;
        player->motionFlags = 0;
        player->motionOverride = -1.0f;
        for (int i = 0; turn(i < edEventInfo().villagerCount); i++)
        {
            Pointer<CNPCharacter> nPC(GetNPC(i));
            if (nPC)
            {
                int textureGroup = nPC->textureGroup;
                if (textureGroup >= 54)
                    CTextureManager_DeleteTextureBlock(TexManager, textureGroup);
                callAt<void>(Pointer<CCharacter>(nPC.address)->vtable->initialize, int(nPC.address), textureGroup);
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
    DC_FUNCTION(0x197770, "EdRunEvent__FiP14CDataAlloc2<1>", int, EdRunEvent, (int a0, int a1))
    {
        return RunEvent3(g_EdEventScript, a0, a1);
    }
    DC_WAITS(0x197770);
}
