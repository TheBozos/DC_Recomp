// An event's world coordinates: a script (`_SET_WORLD_COORD`) places its positions relative to a point and a turn,
// kept at 0x1D3EEE0 (the point, its turn, the matrix to the world and its inverse); GetWorldPos/GetLocalPos map a
// position through them once set. Whether they are set left guest RAM for the native world (world.h:
// worldCoordSet), so every routine that reads or writes it is here, written register by register and resumable at
// each call. The coordinates themselves stay in guest RAM.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    {
        constexpr uint32_t kCopyVector = 0x121830, kUnitMatrix = 0x1218a8, kRotMatrixY = 0x121a98;
        constexpr uint32_t kInversMatrix = 0x1216c8, kApplyMatrix = 0x121588, kGetStackFloat = 0x18a3a0;
        constexpr uint32_t kSetWorldCoord = 0x18b360, kRun = 0x23de70;
        constexpr uint32_t kHi = 0x1d40000; // lui of the coordinates' block
        // The block (0x1D3EEE0): the point (xyz, w 1), the turn (y in its second word), the world matrix and its
        // inverse, and a copy of the point.
        constexpr uint32_t kPoint = 0x1d3eee0, kTurn = 0x1d3eef0, kMatrix = 0x1d3ef00, kPointCopy = 0x1d3ef30;
        constexpr uint32_t kInverse = 0x1d3ef40;
        constexpr uint32_t kOne = 0x3f800000;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
    }

    // void SetWorldCoord(float *point, float *turn): the point and turn kept, the world matrix made (a unit matrix
    // turned by the turn's y), the point copied, the inverse made; the coordinates set.
    DC_FUNCTION(0x18b360, "SetWorldCoord__FPfPf", void, SetWorldCoord, (int point, int turn2))
    {
        sceVu0CopyVector(kPoint, point);
        worldCoordPoint().w = Float(1.0f).bits;
        sceVu0CopyVector(kTurn, turn2);
        worldCoordTurn().w = 0;
        sceVu0UnitMatrix(kMatrix);
        sceVu0RotMatrixY(kMatrix, kMatrix, asFloat(worldCoordTurn().y));
        sceVu0CopyVector(kPointCopy, kPoint);
        sceVu0InversMatrix(kInverse, kMatrix);
        world().worldCoordSet = 1;
    }

    namespace
    {
        // GetWorldPos and GetLocalPos: out = in, or (once the coordinates are set) the matrix applied to in, its w
        // made 1 first. a2 keeps `in`.
        void mapped(const Call &call, uint32_t matrix, uint32_t copied, uint32_t applied)
        {
            auto &r = call.ctx->r;
            static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
            if (call.from == copied || call.from == applied)
            {
                call.close(0x10, saves);
                return;
            }
            call.open(0x10, saves);
            r[6] = r[5];
            r[2].ud[0] = sx(static_cast<uint32_t>(world().worldCoordSet));
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, kCopyVector, copied))
                    return;
            }
            else
            {
                r[2].ud[0] = kOne;
                word(call, r[6].uw[0] + 0xc) = kOne;
                r[2].ud[0] = kHi;
                r[5].ud[0] = sx(matrix);
                if (call.callGuest(8, kApplyMatrix, applied))
                    return;
            }
            call.close(0x10, saves);
        }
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
    DC_FUNCTION(0x18bc30, "_SET_WORLD_COORD__FP12RS_STACKDATAi", int, _SET_WORLD_COORD, (int args, int count))
    {
        static constexpr uint32_t kDest[] = {0x1d3eee0, 0x1d3eee4, 0x1d3eee8, 0x1d3eef0, 0x1d3eef4, 0x1d3eef8};
        int i = 0;
        if (count != 6)
        {
            *Pointer<uint32_t>(0x1d3eee8) = 0;
            *Pointer<uint32_t>(0x1d3eee4) = 0;
            *Pointer<uint32_t>(kPoint) = 0;
            *Pointer<uint32_t>(0x1d3eef8) = 0;
            *Pointer<uint32_t>(0x1d3eef4) = 0;
            *Pointer<uint32_t>(kTurn) = 0;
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
                worldCoordPoint().w = Float(1.0f).bits;
            if (i == 5)
            {
                worldCoordTurn().w = 0;
                SetWorldCoord(kPoint, kTurn);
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
    DC_ROUTINE(0x1976a0, "RunEvent__FP10CRunScriptiP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x197720: goto copied;
        case 0x197730: goto unit;
        case 0x197740: goto inverse;
        case 0x197754: goto ran;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4], r[16] = r[5];
        {
            const uint32_t alloc = r[6].uw[0];
            r[4].ud[0] = sx(word(call, alloc + 8));
            r[3].ud[0] = sx(word(call, alloc) + (r[4].uw[0] << 4));
            r[2].ud[0] = sx(word(call, alloc + 0xc) - r[4].uw[0]);
        }
        r[1].ud[0] = 0x1d20000;
        edEventBuffer(call.ram).base = r[3].uw[0];
        edEventBuffer(call.ram).size = r[2].uw[0];
        edEventBuffer(call.ram).used = 0;
        r[1].ud[0] = kHi;
        for (const uint32_t a : {kTurn + 0xc, kTurn + 8, kTurn + 4, kTurn})
            word(call, a) = 0;
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kPoint);
        r[2].ud[0] = kHi;
        r[5].ud[0] = sx(kTurn);
        if (call.callGuest(8, kCopyVector, 0x197720))
            return;
    copied:
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kMatrix);
        if (call.callGuest(8, kUnitMatrix, 0x197730))
            return;
    unit:
        r[2].ud[0] = kHi;
        r[4].ud[0] = sx(kInverse);
        if (call.callGuest(8, kUnitMatrix, 0x197740))
            return;
    inverse:
        world().worldCoordSet = 0;
        r[4] = r[17], r[5] = r[16];
        if (call.callGuest(8, kRun, 0x197754)) // CRunScript::run
            return;
    ran:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1976a0, 0x197720, 0x197730, 0x197740, 0x197754);
    DC_WAITS_FOR(0x1976a0, kEdEventScript);

    // set_obj_scale(OBJ_HANDLE *, float *): it calls CFrame::SetScale.
    DC_FUNCTION(0x18ac50, "set_obj_scale__FP10OBJ_HANDLEPf", void, set_obj_scale, (Pointer<ObjectHandle> a0, int a1))
    {
        Pointer<CMapParts> mapParts(a0->mapParts);
        if (mapParts)
        {
            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->setScalePtr, int(mapParts.address), a1);
            return;
        }
        Pointer<CCharacter> character(a0->character);
        if (character)
        {
            callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->setScalePtr, int(character.address), a1);
            return;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            int frames = a0->frames[i];
            if (frames)
                CFrame_SetScale(frames, a1);
            i++;
        }
    }

    // get_obj_scale(OBJ_HANDLE *, float *): a leaf (no calls).
    DC_FUNCTION(0x18ad10, "get_obj_scale__FP10OBJ_HANDLEPf", void, get_obj_scale, (Pointer<ObjectHandle> a0, int a1))
    {
        Pointer<CMapParts> mapParts(a0->mapParts);
        if (mapParts)
        {
            callAt<void>(Pointer<CObjectFrameVtbl>(mapParts->vtable)->getScale, int(mapParts.address), a1);
            return;
        }
        Pointer<CCharacter> character(a0->character);
        if (character)
        {
            callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->getScale, int(character.address), a1);
            return;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            Pointer<CFrame> frames(a0->frames[i]);
            if (frames)
            {
                *Pointer<uint32_t>(a1) = frames->scaleX;
                *Pointer<uint32_t>(a1 + 4) = frames->scaleY;
                *Pointer<uint32_t>(a1 + 8) = frames->scaleZ;
                return;
            }
            i++;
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
        sceVu0CopyVector(objAnime.address + 64, a4);
        sceVu0CopyVector(objAnime.address + 32, a5);
        sceVu0CopyVector(objAnime.address + 48, a6);
        InitObjAnime3(objHandle + 8, 12, objAnime);
    }

    // sync_obj_obj(OBJ_HANDLE *, OBJ_HANDLE *): it calls CFrame::SetReference.
    DC_FUNCTION(0x18aea0, "sync_obj_obj__FP10OBJ_HANDLEP10OBJ_HANDLE", void, sync_obj_obj, (Pointer<ObjectHandle> a0, Pointer<ObjectHandle> a1))
    {
        int n, i, frames, i2, frames2;
        n = 0;
        i = 0;
        for (;;)
        {
            if (i >= 12)
                goto L1;
            loopTurned();
            frames = a0->frames[i];
            if (frames)
                break;
            i++;
        }
        n = frames;
    L1:
        if (!n)
            return;
        i2 = 0;
        for (;;)
        {
            if (i2 >= 12)
                return;
            loopTurned();
            frames2 = a1->frames[i2];
            if (frames2)
                CFrame_SetReference(frames2, n);
            i2++;
        }
    }

    // release_obj_obj(OBJ_HANDLE *): it calls CFrame::DeleteReference.
    DC_FUNCTION(0x18af60, "release_obj_obj__FP10OBJ_HANDLE", void, release_obj_obj, (Pointer<ObjectHandle> a0))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            int frames = a0->frames[i];
            if (frames)
                CFrame_DeleteReference(frames);
            i++;
        }
    }

    // set_attr_obj(OBJ_HANDLE *, CFrameAttr &, int, int): it calls CFrame::SetAttr.
    DC_FUNCTION(0x18afd0, "set_attr_obj__FP10OBJ_HANDLER10CFrameAttrii", void, set_attr_obj, (Pointer<ObjectHandle> a0, int a1, int a2, int a3))
    {
        Pointer<CCharacter> character(a0->character);
        if (character)
        {
            int rootFrame = character->rootFrame;
            if (!rootFrame)
                return;
            CFrame_SetAttr(rootFrame, a1, a2, a3);
            return;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            int frames = a0->frames[i];
            if (frames)
                CFrame_SetAttr(frames, a1, a2, a3);
            i++;
        }
    }

    // GetActSeq(int): a leaf (no calls).
    DC_FUNCTION(0x18b090, "GetActSeq__Fi", int, GetActSeq, (int a0))
    {
        if (a0 >= 0 && a0 < 10)
            return a0 * 208 + 0x1d41150;
        return 0;
    }

    // turn_chara(CCharacter *, float *, float): it calls sceVu0SubVector, atan2f, AngleInterpolate.
    DC_FUNCTION(0x18b0e0, "turn_chara__FP10CCharacterPff", void, turn_chara, (Pointer<CCharacter> a0, int a1, Float a2))
    {
        Frame<0x70> frame;
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->getPositionPtr, int(a0.address), int(frame + 0x40), Float(a2));
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->getRotationPtr, int(a0.address), int(frame + 0x50));
        sceVu0SubVector(frame + 0x60, a1, frame + 0x40);
        Float atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0x60)->x), asFloat(Member(FVector, z, frame + 0x68)));
        int n = frame + 0x54;
        Float f = asFloat(*Pointer<uint32_t>(n));
        *Pointer<uint32_t>(n) = AngleInterpolate(f, atan2f2, a2, 0).bits;
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->setRotationPtr, int(a0.address), int(frame + 0x50), Float(f), Float(atan2f2), Float(a2));
    }

    // GetScene(int): a leaf (no calls).
    DC_FUNCTION(0x18b1b0, "GetScene__Fi", int, GetScene, (int a0))
    {
        return 0x1d48fb0;
    }

    // GetNPC(int): a leaf (no calls).
    DC_FUNCTION(0x18b1c0, "GetNPC__Fi", int, GetNPC, (int a0))
    {
        if (a0 < 0 || a0 >= int(edEventInfo().villagerCount))
            return 0;
        int n = a0 * 33;
        return edEventInfo().villagers + n * 160;
    }

    // GetChara(int): a leaf (no calls).
    DC_FUNCTION(0x18b210, "GetChara__Fi", int, GetChara, (int a0))
    {
        if (a0 == -1)
            return edEventInfo().player;
        if (a0 < 0 || a0 >= int(edEventInfo().villagerCount))
            return 0;
        int n = a0 * 33;
        return edEventInfo().villagers + n * 160;
    }

    // GetItemFrame(int): a leaf (no calls).
    DC_FUNCTION(0x18b280, "GetItemFrame__Fi", int, GetItemFrame, (int a0))
    {
        if (a0 >= 0 && a0 <= 0)
            return Element(EdEventInfo, itemFrames, uint32_t((a0 << 2) + 0x1d3d42c));
        return 0;
    }

    // DeleteItemFrame(int): it calls CFrame::DeleteReference.
    DC_FUNCTION(0x18b2c0, "DeleteItemFrame__Fi", void, DeleteItemFrame, (int a0))
    {
        if (a0 < 0)
            return;
        if (a0 > 0)
            return;
        int n = (a0 << 2) + 0x1d3d42c;
        int itemFrames = Element(EdEventInfo, itemFrames, uint32_t(n));
        if (!itemFrames)
            return;
        CFrame_DeleteReference(itemFrames);
        Element(EdEventInfo, itemFrames, uint32_t(n)) = 0;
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
        Float f = a0 + asFloat(worldCoordTurn().y);
        if (f > asFloat(*Pointer<uint32_t>(0x2a1918)))
            f -= asFloat(*Pointer<uint32_t>(0x2a191c));
        if (f < asFloat(*Pointer<uint32_t>(0x2a1920)))
            return f + asFloat(*Pointer<uint32_t>(0x2a1924));
        return f;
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
        Float f = a0 - asFloat(worldCoordTurn().y);
        if (f > asFloat(*Pointer<uint32_t>(0x2a1918)))
            f -= asFloat(*Pointer<uint32_t>(0x2a1924));
        if (f < asFloat(*Pointer<uint32_t>(0x2a1938)))
            return f + asFloat(*Pointer<uint32_t>(0x2a193c));
        return f;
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
        a1->w = Float(1.0f).bits;
        GetLocalPos(a1, a1);
        int n = a0 + 8;
        SetStack2(a0, asFloat(a1->x));
        SetStack2(n, asFloat(a1->y));
        SetStack2(n + 8, asFloat(a1->z));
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
        a1->w = 0;
        GetLocalRot(a1, a1);
        int n = a0 + 8;
        SetStack2(a0, asFloat(a1->x));
        SetStack2(n, asFloat(a1->y));
        SetStack2(n + 8, asFloat(a1->z));
    }

    // GetFileName(char *, char *): it calls strcpy, strcat.
    DC_FUNCTION(0x18b7b0, "GetFileName__FPcPc", void, GetFileName, (int a0, int a1))
    {
        if (int8_t(*Pointer<uint8_t>(a1)) == 47)
        {
            strcpy(a0, a1 + 1);
            return;
        }
        strcpy(a0, 0x1d3eea0);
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
        SetStack(a0, exch_ok_cancel(CGamePad_GetPadOn(0x1cbc540)));
        return 1;
    }

    // _GET_PADDOWN(RS_STACKDATA *, int): it calls CGamePad::GetPadDown, exch_ok_cancel, SetStack.
    DC_FUNCTION(0x18b8f0, "_GET_PADDOWN__FP12RS_STACKDATAi", int, _GET_PADDOWN, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, exch_ok_cancel(CGamePad_GetPadDown(0x1cbc540)));
        return 1;
    }

    // _GET_PADUP(RS_STACKDATA *, int): it calls CGamePad::GetPadUp, exch_ok_cancel, SetStack.
    DC_FUNCTION(0x18b960, "_GET_PADUP__FP12RS_STACKDATAi", int, _GET_PADUP, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, exch_ok_cancel(CGamePad_GetPadUp(0x1cbc540)));
        return 1;
    }

    // _GET_APAD(RS_STACKDATA *, int): it calls CGamePad::GetLXf, SetStack, CGamePad::GetLYf, CGamePad::GetRXf,
    // CGamePad::GetRYf.
    DC_FUNCTION(0x18b9d0, "_GET_APAD__FP12RS_STACKDATAi", int, _GET_APAD, (int a0, int a1))
    {
        int n = a0;
        if (a1 > 0)
        {
            Float lXf = CGamePad_GetLXf(0x1cbc540);
            int n2 = n;
            n = n2 + 8;
            SetStack2(n2, lXf);
        }
        if (a1 >= 2)
        {
            Float lYf = CGamePad_GetLYf(0x1cbc540);
            int n3 = n;
            n = n3 + 8;
            SetStack2(n3, lYf);
        }
        if (a1 >= 3)
        {
            Float rXf = CGamePad_GetRXf(0x1cbc540);
            int n4 = n;
            n = n4 + 8;
            SetStack2(n4, rXf);
        }
        if (a1 < 4)
            return 1;
        SetStack2(n, CGamePad_GetRYf(0x1cbc540));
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
    DC_ROUTINE(0x1977b0, "EdResumeEvent__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1977c8: goto L1977c8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4a430;
        if (call.callGuest(8, 0x23de40, 0x1977c8)) // CRunScript::resume
            return;
    L1977c8:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1977b0, 0x1977c8);
    DC_WAITS(0x1977b0);

    // EdEventSkip(): it calls CRunScript::skip.
    DC_ROUTINE(0x1977e0, "EdEventSkip__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1977f8: goto L1977f8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4a430;
        if (call.callGuest(8, 0x23e050, 0x1977f8)) // CRunScript::skip
            return;
    L1977f8:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1977e0, 0x1977f8);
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
        Pointer<CCharacter> player(edEventInfo().player);
        player->motionNo = 0;
        player->motionFlags = 0;
        player->motionOverride = Float(-1.0f).bits;
        for (int i2 = 0; turn(i2 < int(edEventInfo().villagerCount)); i2++)
        {
            Pointer<CNPCharacter> nPC(GetNPC(i2));
            if (nPC)
            {
                int textureGroup = nPC->textureGroup;
                if (textureGroup >= 54)
                    CTextureManager_DeleteTextureBlock(0x1c75870, textureGroup);
                callAt<void>(Pointer<CCharacterVtbl>(Pointer<CCharacter>(nPC.address)->vtable)->initialize, int(nPC.address), textureGroup);
                CCharacter_InitializeTexAnime(nPC, 0, 0);
            }
        }
        CCharacter_SetMotionCamera(edEventInfo().player, edEventInfo().camera);
        for (int i3 = 0; turn(i3 <= 0); i3++)
            DeleteItemFrame(i3);
        CCharacter_Initialize(0x1d48fb0);
        for (int i4 = 45; turn(i4 < 50); i4++)
            CTextureManager_DeleteTextureBlock(0x1c75870, i4);
        int i5 = 0;
        for (;;)
        {
            if (i5 >= 10)
                return;
            loopTurned();
            CActionSeq_ClearSeq(i5 * 208 + 0x1d41150);
            i5++;
        }
    }

    // EdRunEvent(int, CDataAlloc2<1> *): it calls RunEvent.
    DC_ROUTINE(0x197770, "EdRunEvent__FiP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x197794: goto L197794;
        default: break;
        }
        call.open(0x10, saves);
        r[3] = r[4];
        r[6] = r[5];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4a430;
        r[5] = r[3];
        if (call.callGuest(8, 0x1976a0, 0x197794)) // RunEvent
            return;
    L197794:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x197770, 0x197794);
    DC_WAITS(0x197770);
}
