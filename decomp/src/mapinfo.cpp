// A map's info script (LoadInfo): read by a CScriptInterpreter tag by tag (its 15 tags at 0x26A7F0: AMBIENT, LIGHT_C,
// FOG, BG_COL, PROJECTION, PEOPLE, CD, OBJ_ANIME, FIRE, FLAME, BRIGHT, DEBUG, MOTION_PARTS, WATER_SURFACE, WATER_SHAKE;
// their handlers at 0x26ADD0), each tag's handler called with its arguments. Its counters and the DEBUG flag left guest
// RAM for the native world (world.h: mapInfo...): LoadInfo, DEBUG, MOTION_PARTS and WATER_SURFACE / WATER_SHAKE are
// their only accessors. SetCameraPos puts the camera in the map's camera boxes (its 60-frame counter: cameraPosCount).
// The map's records (world.h: mapRecords, mapRecordCount; LoadData in src/editin.cpp makes them) are searched for a map
// jump near a point (SearchMapJump), the jump a character arrives at (GetMapJumpPos) and a door (GetDoorPos).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <tuple>

namespace dc::game
{
    using namespace decomp;

    // void LoadInfo(char *script, int size): the interpreter at sp + 0x30 made and handed the script and the tags; the
    // parts' name prefix (0x1D54950) emptied, the counters and the DEBUG flag 0. Each tag's handler is called with
    // the arguments at sp + 0x454 until none is left; two counters are then kept (interiorObjAnimes, mapEffectCount).
    DC_FUNCTION(0x19fb70, "LoadInfo__FPci", void, LoadInfo, (int script, int size))
    {
        Frame<0x8c0> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        Pointer<uint8_t> bytes2(frame + 0x454);
        World &w = world();
        CScriptInterpreter_construct(bytes);
        CScriptInterpreter_SetScript(bytes, script, size);
        CScriptInterpreter_SetTAG(bytes, Command_6, 15);
        *g_CurrentDir_4 = 0;
        w.mapInfoA = 0;
        w.mapInfoB = 0;
        w.mapInfoC = 0;
        w.mapInfoMotionParts = 0;
        w.mapInfoWater = 0;
        w.mapInfoLastWater = 0;
        w.mapInfoDebug = 0;
        do
        {
            int nextTAG = CScriptInterpreter_GetNextTAG(bytes);
            if (nextTAG < 0)
            {
                w.interiorObjAnimes = w.mapInfoB;
                w.mapEffectCount = w.mapInfoC;
                return;
            }
            callAt<void>(CommandExe_5[nextTAG], bytes2);
        } while (turn(true));
    }

    // void CommandDEBUG(void **args): the DEBUG flag set.
    DC_FUNCTION(0x1a0130, "CommandDEBUG__FPPv", void, CommandDEBUG, (int args))
    {
        world().mapInfoDebug = 1;
    }

    // void CommandMOTION_PARTS(void **args): the next of four motion parts (100 bytes each from interiorInfo's +
    // 0x3D30): its name the prefix (0x1D54950) and args[0], its nine floats args[1..9] at + 0x40.
    DC_FUNCTION(0x1a0140, "CommandMOTION_PARTS__FPPv", void, CommandMOTION_PARTS2, (Pointer<InfoArgs> args))
    {
        World &w = world();
        int mapInfoMotionParts = w.mapInfoMotionParts;
        if (mapInfoMotionParts >= 4)
            return;
        int n = mapInfoMotionParts * 5;
        int n2 = int(AddressOf(w.interiorInfo, gap1D30[n * 20 + 8192]).address);
        w.mapInfoMotionParts = mapInfoMotionParts + 1;
        strcpy(n2, g_CurrentDir_4);
        strcat(n2, args->args[0]);
        uint32_t n3 = 0;
        for (;;)
        {
            if (n3 >= 9)
                return;
            *Pointer<uint32_t>(n2 + 64 + 4 * n3) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4 + 4 * n3));
            n3++;
        }
    }
    // void CommandWATER_SURFACE(void **args): the next of eight water surfaces (0xC0 bytes each from interiorInfo's +
    // 0x3EC0): its name args[0], two ints, three vectors of three floats (w 1), four floats, six ints; - 1 at + 0x18;
    // it becomes the last surface.
    DC_FUNCTION(0x1a0240, "CommandWATER_SURFACE__FPPv", void, CommandWATER_SURFACE2, (Pointer<InfoArgs> args))
    {
        World &w = world();
        int mapInfoWater = w.mapInfoWater;
        if (mapInfoWater >= 8)
            return;
        int n = w.interiorInfo.address + mapInfoWater * 192 + 16064;
        w.mapInfoWater = mapInfoWater + 1;
        strcpy(n, args->args[0]);
        *Pointer<uint32_t>(n + 16) = *Pointer<uint32_t>(args->args[1]);
        *Pointer<uint32_t>(n + 20) = *Pointer<uint32_t>(args->args[2]);
        *Pointer<uint32_t>(n + 32) = *Pointer<uint32_t>(args->args[3]);
        *Pointer<uint32_t>(n + 36) = *Pointer<uint32_t>(args->args[4]);
        *Pointer<uint32_t>(n + 40) = *Pointer<uint32_t>(args->args[5]);
        *Pointer<uint32_t>(n + 44) = 0x3f800000;
        *Pointer<uint32_t>(n + 48) = *Pointer<uint32_t>(args->args[6]);
        *Pointer<uint32_t>(n + 52) = *Pointer<uint32_t>(args->args[7]);
        *Pointer<uint32_t>(n + 56) = *Pointer<uint32_t>(args->args[8]);
        *Pointer<uint32_t>(n + 60) = 0x3f800000;
        *Pointer<uint32_t>(n + 64) = *Pointer<uint32_t>(args->args[9]);
        *Pointer<uint32_t>(n + 68) = *Pointer<uint32_t>(args->args[10]);
        *Pointer<uint32_t>(n + 72) = *Pointer<uint32_t>(args->args[11]);
        *Pointer<uint32_t>(n + 76) = 0x3f800000;
        *Pointer<uint32_t>(n + 96) = *Pointer<uint32_t>(args->args[12]);
        *Pointer<uint32_t>(n + 100) = *Pointer<uint32_t>(args->args[13]);
        *Pointer<uint32_t>(n + 104) = *Pointer<uint32_t>(args->args[14]);
        *Pointer<uint32_t>(n + 108) = *Pointer<uint32_t>(args->args[15]);
        *Pointer<uint32_t>(n + 80) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 64));
        *Pointer<uint32_t>(n + 84) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 68));
        *Pointer<uint32_t>(n + 88) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 72));
        *Pointer<uint32_t>(n + 112) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 76));
        *Pointer<uint32_t>(n + 116) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 80));
        *Pointer<uint32_t>(n + 120) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 84));
        *Pointer<uint32_t>(n + 24) = -1;
        w.mapInfoLastWater = n;
    }
    // void CommandWATER_SHAKE(void **args): on the last water surface, the first of its shakes (16 bytes each from
    // + 0x80) whose two floats (+ 0x88, + 0x8C) are both 0 takes args[0..1] (ints, as floats) and args[3], args[2].
    // The search is unbounded, as in the original.
    DC_FUNCTION(0x1a03d0, "CommandWATER_SHAKE__FPPv", void, CommandWATER_SHAKE2, (int args))
    {
        int mapInfoLastWater = world().mapInfoLastWater;
        if (!mapInfoLastWater)
            return;
        int i = 0;
        while (0.0f != asFloat(*Pointer<uint32_t>(i * 16 + mapInfoLastWater + 140)) || 0.0f != asFloat(*Pointer<uint32_t>(i * 16 + mapInfoLastWater + 136)))
        {
            i++;
            loopTurned();
        }
        *Pointer<uint32_t>(i * 16 + mapInfoLastWater + 128) = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(args)))).bits;
        *Pointer<uint32_t>(i * 16 + mapInfoLastWater + 132) = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(args + 4)))).bits;
        *Pointer<uint32_t>(i * 16 + mapInfoLastWater + 136) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(i * 16 + mapInfoLastWater + 140) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
    }

    // void SetCameraPos(CFrame *frame, CCamera *camera, CCharacter *who): the map's camera boxes: the first 8 records
    // of kind 7 among the map's info (gp - 0x6D40, its count gp - 0x6D3C) copied into 8 stack frames (the flag at
    // +0x20, the box's corners at +0x60 and +0x70, the frame's matrix: the named frame's (+0x14, +0x30) world matrix x
    // the record's +0x80); the first flagged box holding who's position (in its frame's inverse space; else the last
    // flagless box) becomes the camera's frame (world.h: interiorCameraFrame, which EditInInit clears), kept 20
    // frames past leaving it (interiorMapWord, which EditInLoop clears too); the camera then sits at that frame's world
    // position 17 up from the default (0x26A6A0) and looks at who. Its 60-frame counter (a function static with its
    // started byte) left guest RAM for the native world (world.h: cameraPosCount).
    DC_FUNCTION(0x19e520, "SetCameraPos__FP6CFrameP7CCameraP10CCharacter", void, SetCameraPos, (int cframe, int camera2, Pointer<CCharacter> who))
    {
        Frame<0x1860> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<FMatrix> matrix(frame + 0x1810);
        Pointer<FVector> vector3(frame + 0x1850);
        World &w = world();
        static constexpr uint32_t kFrames[] = {240, 0x3e0, 0x6d0, 0x9c0, 0xcb0, 0xfa0, 0x1290, 0x1580};
        uint32_t n = 0;
        Pointer<EditPartFunction> mapRecords = w.mapRecords;
        callAt<void>(who->vtable->getPositionPtr, who, vector, who);
        while (n < 8)
        {
            CFrame_construct(bytes.address + kFrames[int(n)]);
            n++;
        }
        int i = 0;
        int i2 = 0;
        while (turn(i2 < w.mapRecordCount))
        {
            if (mapRecords->kind == 7)
            {
                Pointer<CameraBox>(i * 752 + bytes.address + 144)->id = mapRecords->id;
                int frame2 = mapRecords->frame;
                sceVu0CopyVector(i * 752 + bytes.address + 864, AddressOf(mapRecords, low));
                sceVu0CopyVector(i * 752 + bytes.address + 848, AddressOf(mapRecords, params));
                sceVu0UnitMatrix(matrix);
                if (frame2)
                {
                    int frame3 = CFrame_SearchFrame(frame2, AddressOf(mapRecords, frameName));
                    if (frame3)
                        CFrame_GetLWMatrix(frame3, matrix);
                }
                sceVu0MulMatrix(matrix, matrix, AddressOf(mapRecords, matrix[0]));
                CFrame_SetTransMatrix(i * 752 + bytes.address + 240, matrix);
                i++;
                if (i >= 8)
                    break;
            }
            i2++;
            mapRecords = Pointer<EditPartFunction>(mapRecords.address + 192);
        }
        if (i <= 0)
            return;
        int n2 = 0;
        if (!w.cameraPosCountStarted)
        {
            w.cameraPosCount = 0;
            w.cameraPosCountStarted = 1;
        }
        for (int i3 = 0; turn(i3 < i); i3++)
        {
            if (!Pointer<CameraBox>(i3 * 752 + bytes.address + 144)->id)
                n2 = i3 * 752 + bytes.address + 144;
            else
            {
                int inverseMatrix = CFrame_GetInverseMatrix(i3 * 752 + bytes.address + 240);
                vector->w = 1.0f;
                sceVu0ApplyMatrix(vector2, inverseMatrix, vector);
                Float x4 = vector2->x;
                if (x4 >= Pointer<CameraBox>(i3 * 752 + bytes.address + 144)->boxMin.x)
                {
                    Float y4 = vector2->y;
                    if (y4 >= Pointer<CameraBox>(i3 * 752 + bytes.address + 144)->boxMin.y)
                    {
                        Float z = vector2->z;
                        if (z >= Pointer<CameraBox>(i3 * 752 + bytes.address + 144)->boxMin.z && x4 <= Pointer<CameraBox>(i3 * 752 + bytes.address + 144)->boxMax.x && y4 <= Pointer<CameraBox>(i3 * 752 + bytes.address + 144)->boxMax.y && z <= Pointer<CameraBox>(i3 * 752 + bytes.address + 144)->boxMax.z)
                        {
                            n2 = i3 * 752 + bytes.address + 144;
                            break;
                        }
                    }
                }
            }
        }
        w.cameraPosCount++;
        if (w.cameraPosCount >= 61)
            w.cameraPosCount = 0;
        if (!w.interiorCameraFrame)
            w.interiorCameraFrame = n2;
        if (!n2)
            return;
        if (w.interiorMapWord <= 0)
        {
            w.interiorCameraFrame = n2;
            w.interiorMapWord = 0;
        }
        int interiorCameraFrame = w.interiorCameraFrame;
        if (n2 == interiorCameraFrame)
            w.interiorMapWord = 20;
        else
            w.interiorMapWord--;
        if (!interiorCameraFrame)
            return;
        copyBytes(vector3, 0x26a6a0, 16);
        CFrame_GetWorldPosition(interiorCameraFrame + 96, vector3, vector3);
        vector->y += 17.0f;
        CCamera_SetPos(camera2, vector3);
        CCamera_SetRef(camera2, vector);
        CCamera_SetNextPos(camera2, 0, vector3->x, vector3->y, vector3->z);
        CCamera_SetNextRef(camera2, 0, vector->x, vector->y, vector->z);
    }

    // CMapPartsInfo *SearchMapJump(float *pos, float *dir): the map's first jump record (kind 2; world.h:
    // mapRecords, mapRecordCount) whose point (its frame's world position of + 0x40, w 1) is under 10 from pos and
    // whose angle (+ 0x54) matches dir's y (AngleCmp, within gp - 0x7D60's); each one tried leaves its jump number
    // (+ 0x20) at edDoorObjects. 0 when none.
    DC_FUNCTION(0x19e1f0, "SearchMapJump__FPfPf", int, SearchMapJump, (int pos3, int dir2))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x50);
        World &w = world();
        Pointer<EditPartFunction> mapRecords = w.mapRecords;
        int i = 0;
        while (turn(i < w.mapRecordCount))
        {
            if (mapRecords->kind == 2)
            {
                mapRecords->point.w = 1.0f;
                CFrame_GetWorldPosition(mapRecords->frame, vector, AddressOf(mapRecords, point));
                w.edDoorObjects = mapRecords->id;
                if (DistVector2(pos3, vector) < 10.0f && !AngleCmp(asFloat(*Pointer<uint32_t>(dir2 + 4)), mapRecords->dir.y, 0.87f))
                    return mapRecords.address;
            }
            i++;
            mapRecords = Pointer<EditPartFunction>(mapRecords.address + 192);
        }
        return 0;
    }

    // void GetMapJumpPos(CCharacter *chara): the character put at the map's jump record (kind 2) numbered gp -
    // 0x6FCC: placed at its point (+ 0x40, virtual + 0x18), the point printed ("%f %f %f"-style, 0x29B320) and
    // turned to its angle (+ 0x54) plus gp - 0x7ED8's (AngleLimit; virtual + 0x30, x and z 0).
    DC_FUNCTION(0x19e2f0, "GetMapJumpPos__FP10CCharacter", void, GetMapJumpPos, (Pointer<CCharacter> chara2))
    {
        World &w = world();
        Pointer<EditPartFunction> mapRecords = w.mapRecords;
        int i = 0;
        for (;;)
        {
            if (i >= w.mapRecordCount)
                return;
            loopTurned();
            if (mapRecords->kind == 2 && mapRecords->id == w.edDoorObjects)
                break;
            i++;
            mapRecords = Pointer<EditPartFunction>(mapRecords.address + 192);
        }
        callAt<void>(chara2->vtable->setPositionXyz, chara2, i, Float(mapRecords->point.x), Float(mapRecords->point.y), Float(mapRecords->point.z));
        int fptodp2 = fptodp(mapRecords->point.x);
        int fptodp3 = fptodp(mapRecords->point.y);
        printf(0x29b320 /* "%f %f %f\n" */, fptodp2, fptodp3, fptodp(mapRecords->point.z));
        Float angleLimit = AngleLimit(3.141592f + mapRecords->dir.y);
        callAt<void>(chara2->vtable->setRotationXyz, chara2, Float(0.0f), Float(angleLimit), Float(0.0f));
    }

    // int GetDoorPos(int door, float *pos, float *dir, int *motion, int *kind): the map's door record (kind 10, or 11)
    // numbered door: its point (+ 0x40) and direction (+ 0x50) copied, its motion (+ 0x70, a float) as an int and the
    // door's motion for it (EdGetDoorMotion, kind 10 or not) stored; 1 for kind 11, else 0. -1 when none.
    DC_FUNCTION(0x19e420, "GetDoorPos__FiPfPfPiPi", void, GetDoorPos, (int door, int pos3, int dir2, int motion2, int kind))
    {
        World &w = world();
        Pointer<EditPartFunction> mapRecords = w.mapRecords;
        int i = 0;
        for (;;)
        {
            if (i >= w.mapRecordCount)
                return;
            loopTurned();
            int kind2 = mapRecords->kind;
            if ((kind2 == 10 || kind2 == 11) && mapRecords->id == door)
                break;
            i++;
            mapRecords = Pointer<EditPartFunction>(mapRecords.address + 192);
        }
        sceVu0CopyVector(pos3, AddressOf(mapRecords, point));
        sceVu0CopyVector(dir2, AddressOf(mapRecords, dir));
        *Pointer<uint32_t>(motion2) = fptosi(mapRecords->params.x);
        *Pointer<uint32_t>(kind) = EdGetDoorMotion(*Pointer<uint32_t>(motion2), mapRecords->kind == 10);
    }

    // void CommandAMBIENT(void **): the inside view's own AMBIENT tag: the ambient light.
    DC_FUNCTION(0x19fc50, "CommandAMBIENT__FPPv", void, CommandAMBIENT2, (Pointer<InfoArgs> a0))
    {
        World &w = world();
        w.interiorInfo->ambientR.bits = *Pointer<uint32_t>(a0->args[0]);
        w.interiorInfo->ambientG.bits = *Pointer<uint32_t>(a0->args[1]);
        w.interiorInfo->ambientB.bits = *Pointer<uint32_t>(a0->args[2]);
        w.interiorInfo->ambientW = 0x43000000;
    }

    // void CommandLIGHT_C(void **): the inside view's own LIGHT_C tag: a light's colour and direction.
    DC_FUNCTION(0x19fca0, "CommandLIGHT_C__FPPv", void, CommandLIGHT_C2, (Pointer<InfoArgs> a0))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x60);
        World &w = world();
        int n = *Pointer<uint32_t>(a0->args[6]);
        vector->x.bits = *Pointer<uint32_t>(a0->args[0]);
        vector->y.bits = *Pointer<uint32_t>(a0->args[1]);
        vector->z.bits = *Pointer<uint32_t>(a0->args[2]);
        vector->w = 0.0f;
        sceVu0Normalize(vector, vector);
        w.interiorInfo->lights.dirX[n - 1] = vector->x;
        w.interiorInfo->lights.dirY[n - 1] = vector->y;
        w.interiorInfo->lights.dirZ[n - 1] = vector->z;
        w.interiorInfo->lights.dirW[n - 1] = vector->w;
        w.interiorInfo->lights.colours[n - 1].x.bits = *Pointer<uint32_t>(a0->args[3]);
        w.interiorInfo->lights.colours[n - 1].y.bits = *Pointer<uint32_t>(a0->args[4]);
        w.interiorInfo->lights.colours[n - 1].z.bits = *Pointer<uint32_t>(a0->args[5]);
        w.interiorInfo->lights.colours[n - 1].w = 128.0f;
    }

    // void CommandFOG(void **): the inside view's own FOG tag.
    DC_FUNCTION(0x19fdd0, "CommandFOG__FPPv", void, CommandFOG2, (Pointer<InfoArgs> a0))
    {
        World &w = world();
        w.interiorInfo->fogNear.bits = *Pointer<uint32_t>(a0->args[0]);
        w.interiorInfo->fogFar.bits = *Pointer<uint32_t>(a0->args[1]);
        w.interiorInfo->fogR = *Pointer<uint8_t>(a0->args[2]);
        w.interiorInfo->fogG = *Pointer<uint8_t>(a0->args[3]);
        w.interiorInfo->fogB = *Pointer<uint8_t>(a0->args[4]);
        w.interiorInfo->fog5.bits = *Pointer<uint32_t>(a0->args[5]);
        w.interiorInfo->fog6.bits = *Pointer<uint32_t>(a0->args[6]);
    }

    // void CommandBG_COL(void **): the inside view's own BG_COL tag: the background colour.
    DC_FUNCTION(0x19fe50, "CommandBG_COL__FPPv", void, CommandBG_COL2, (Pointer<InfoArgs> a0))
    {
        World &w = world();
        w.interiorInfo->bgColorR.bits = *Pointer<uint32_t>(a0->args[0]);
        w.interiorInfo->bgColorG.bits = *Pointer<uint32_t>(a0->args[1]);
        w.interiorInfo->bgColorB.bits = *Pointer<uint32_t>(a0->args[2]);
        w.interiorInfo->bgColorW = 0x43000000;
    }

    // void CommandPROJECTION(void **): the inside view's PROJECTION tag: the projection's distance.
    DC_FUNCTION(0x19fea0, "CommandPROJECTION__FPPv", void, CommandPROJECTION, (Pointer<InfoArgs> a0))
    {
        world().interiorInfo->projection.bits = *Pointer<uint32_t>(a0->args[0]);
    }

    // LoadPTS(CMapParts *, unsigned int *): it calls LoadMDSFile, CObjectFrame::SetFrame, LoadCollisionFile.
    DC_FUNCTION(0x19f6f0, "LoadPTS__FP9CMapPartsPUi", void, LoadPTS, (Pointer<CMapParts> a0, Pointer<PtsPart> a1))
    {
        Frame<0x70> frame;
        Pointer<LoadPTSFrame> loadPTSFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<PtsInfo> ptsInfo(a1.address + a1->infoOffset);
        copyBlock(AddressOf(loadPTSFrame, lods[0]), 0x26a7b0, 40, 16);
        if (a1->lodSizes[0] <= 0)
            return;
        loadPTSFrame->lods[0] = a1.address + a1->lodOffsets[0];
        if (a1->lodSizes[1] > 0)
            loadPTSFrame->lods[1] = a1.address + a1->lodOffsets[1];
        if (a1->lodSizes[2] > 0)
            loadPTSFrame->lods[2] = a1.address + a1->lodOffsets[2];
        if (a1->lodSizes[3] > 0)
            loadPTSFrame->lods[3] = a1.address + a1->lodOffsets[3];
        if (a1->extraASize > 0)
            loadPTSFrame->extraA = a1.address + a1->extraAOffset;
        if (a1->collisionSize > 0)
            loadPTSFrame->collision = a1.address + a1->collisionOffset;
        if (a1->extraBSize > 0)
            loadPTSFrame->extraB = a1.address + a1->extraBOffset;
        if (a1->subSize > 0)
            loadPTSFrame->sub = a1.address + a1->subOffset;
        if (a1->collision2Size > 0)
            loadPTSFrame->collision2 = a1.address + a1->collision2Offset;
        CObjectFrame_SetFrame(a0, LoadMDSFile2(loadPTSFrame->lods[0], EdNPCBuffer, 0, 0, 0), 0);
        int collision = loadPTSFrame->collision;
        if (collision)
            a0->collisionFrame = Pointer<CFrame>(LoadCollisionFile2(collision, EdNPCBuffer));
        int collision2 = loadPTSFrame->collision2;
        if (collision2)
            a0->collisionFrame2 = Pointer<CFrame>(LoadCollisionFile2(collision2, EdNPCBuffer));
        else
            a0->collisionFrame2 = nullptr;
        copyBytes(vector, 0x26a7e0, 16);
        vector->x = ptsInfo->positionX;
        vector->y.bits = ptsInfo->positionY;
        vector->z.bits = ptsInfo->positionZ;
        callAt<void>(a0->vtable->setPositionPtr, a0, vector);
        callAt<void>(a0->vtable->setRotationXyz, a0, Float(ptsInfo->rotationX), Float(ptsInfo->rotationY), Float(ptsInfo->rotationZ));
    }

    // GetFuncPoint(int, unsigned int *, EPARTS_FUNC_DATA *): a leaf (no calls).
    DC_FUNCTION(0x19f930, "GetFuncPoint__FiPUiP16EPARTS_FUNC_DATA", int, GetFuncPoint, (int a0, Pointer<PtsPart> a1, Pointer<EditPartFunction> a2))
    {
        Pointer<PtsInfo> ptsInfo(a1.address + a1->infoOffset);
        int i = ptsInfo.address + ptsInfo->functions.address;
        int i2 = 0;
        for (;;)
        {
            int functionCount = ptsInfo->functionCount;
            if (i2 >= functionCount)
                return functionCount;
            loopTurned();
            copyBlock(a2, i, 192, 8);
            i += 192;
            a2->frame = a0;
            i2++;
            a2 = Pointer<EditPartFunction>(a2.address + 192);
        }
    }

    // setTexAnim(): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, fptosi, CTextureManager::GetTexture and others.
    DC_FUNCTION(0x19f9b0, "setTexAnim__Fv", void, setTexAnim, ())
    {
        World &w = world();
        Float setTexAnimTime = w.setTexAnimTime;
        if (setTexAnimTime < 7.0f)
            w.setTexAnimTime = setTexAnimTime + 0.2f;
        else
            w.setTexAnimTime = 0.0f;
        w.setTexAnimCount = fptosi(w.setTexAnimTime);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b368 /* "i01e01_a" */, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x29b378 /* "i01e01" */, -1);
        if (!texture2)
            return;
        if (!texture22)
            return;
        MGMoveImage(texture2 + 40, Rect(0, w.setTexAnimCount << 6, 64, 64), texture22 + 40, 0, 0, 0);
    }

    // CommandPEOPLE(void **): a leaf (no calls).
    DC_FUNCTION(0x19fec0, "CommandPEOPLE__FPPv", void, CommandPEOPLE2, (int a0))
    {
    }

    // CommandCD(void **): it calls GetEditDataDir, strcat.
    DC_FUNCTION(0x19fed0, "CommandCD__FPPv", int, CommandCD2, (Pointer<InfoArgs> a0))
    {
        GetEditDataDir(g_CurrentDir_4);
        strcat(g_CurrentDir_4, 0x29b420 /* "in/" */);
        return strcat(g_CurrentDir_4, a0->args[0]);
    }

    // CommandOBJ_ANIME(void **): a leaf (no calls).
    DC_FUNCTION(0x19ff30, "CommandOBJ_ANIME__FPPv", void, CommandOBJ_ANIME2, (int a0))
    {
    }

    // SetEffect(EFFECT_TYPE, char *, float *, float *, float *): a leaf (no calls).
    DC_FUNCTION(0x19ff40, "SetEffect__F11EFFECT_TYPEPcPfPfPf", void, SetEffect, (int a0, int a1, int a2, int a3, int a4))
    {
    }

    // CommandFIRE(void **): it calls SetEffect.
    DC_FUNCTION(0x19ff50, "CommandFIRE__FPPv", void, CommandFIRE2, (Pointer<InfoArgs> a0))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        Pointer<FVector> vector3(frame + 0x30);
        copyBytes(vector3, 0x26ae10, 16);
        vector->x.bits = *Pointer<uint32_t>(a0->args[1]);
        vector->y.bits = *Pointer<uint32_t>(a0->args[2]);
        vector->z.bits = *Pointer<uint32_t>(a0->args[3]);
        vector->w = 1.0f;
        vector2->x.bits = *Pointer<uint32_t>(a0->args[4]);
        vector2->y.bits = *Pointer<uint32_t>(a0->args[4]);
        vector2->z.bits = *Pointer<uint32_t>(a0->args[4]);
        SetEffect(1, a0->args[0], vector, vector2, vector3);
    }

    // CommandFLAME(void **): it calls SetEffect.
    DC_FUNCTION(0x19fff0, "CommandFLAME__FPPv", void, CommandFLAME2, (Pointer<InfoArgs> a0))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        Pointer<FVector> vector3(frame + 0x30);
        copyBytes(vector3, 0x26ae20, 16);
        vector->x.bits = *Pointer<uint32_t>(a0->args[1]);
        vector->y.bits = *Pointer<uint32_t>(a0->args[2]);
        vector->z.bits = *Pointer<uint32_t>(a0->args[3]);
        vector->w = 1.0f;
        vector2->x.bits = *Pointer<uint32_t>(a0->args[4]);
        vector2->y.bits = *Pointer<uint32_t>(a0->args[4]);
        vector2->z.bits = *Pointer<uint32_t>(a0->args[4]);
        SetEffect(2, a0->args[0], vector, vector2, vector3);
    }

    // CommandBRIGHT(void **): it calls SetEffect.
    DC_FUNCTION(0x1a0090, "CommandBRIGHT__FPPv", void, CommandBRIGHT2, (Pointer<InfoArgs> a0))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        Pointer<FVector> vector3(frame + 0x30);
        copyBytes(vector3, 0x26ae30, 16);
        vector->x.bits = *Pointer<uint32_t>(a0->args[1]);
        vector->y.bits = *Pointer<uint32_t>(a0->args[2]);
        vector->z.bits = *Pointer<uint32_t>(a0->args[3]);
        vector->w = 1.0f;
        vector2->x.bits = *Pointer<uint32_t>(a0->args[4]);
        vector2->y.bits = *Pointer<uint32_t>(a0->args[4]);
        vector2->z.bits = *Pointer<uint32_t>(a0->args[4]);
        SetEffect(3, a0->args[0], vector, vector2, vector3);
    }

    // CEditGround::SetMapParts(int, float, float, float, int): it calls CEditGround::CheckEffect,
    // CEditGround::GetAreaCode, CEditArea::CheckParts, CEditArea::SearchPartsID, CheckDelete, CMapParts::GetRotY,
    // CEditPartsInfo::GetPartsInfo, CMapParts::GetWidth and others.
    DC_FUNCTION(0x1a0470, "SetMapParts__11CEditGroundFifffi", int, CEditGround_SetMapParts, (Pointer<CEditGround> self, int a1, Float a2, Float a3, Float a4, int a5))
    {
        Frame<0x100> frame;
        Pointer<SetMapPartsFrame> setMapPartsFrame(frame + 0x0);
        Pointer<FVector3> vector3(frame + 0xd0);
        int partsNo = a1;
        int rotY = a5;
        int n;
        if (CEditGround_CheckEffect(self))
            n = -1;
        else if (partsNo >= 0 && partsNo < 24)
        {
            int partsTable = self->partsTable.address;
            if (!partsTable)
                n = -1;
            else
            {
                int n2 = partsNo * 7;
                Pointer<CMapParts> mapParts(partsTable + n2 * 96);
                if (mapParts->index < 0)
                    n = -1;
                else
                {
                    uint32_t areaCode = CEditGround_GetAreaCode(self, a2, a3, a4);
                    if (int(areaCode) < 0)
                        n = -1;
                    else
                    {
                        int areas = self->areas[int(areaCode)].address;
                        if (!mapParts->partsInfo)
                            n = -1;
                        else
                        {
                            int parts2 = CEditArea_CheckParts(areas, mapParts, a2, a3, a4, rotY);
                            Pointer<CMapParts> mapParts2 = AddressOf(self, parts[0]);
                            int partsID = -1;
                            int partsKind = mapParts->partsKind;
                            if (partsKind != 5 && partsKind != 3)
                            {
                                if (!parts2)
                                    return -1;
                            }
                            else
                            {
                                partsID = CEditArea_SearchPartsID(self->areas[int(areaCode)], a2, a3, a4);
                                if (partsID >= 0 && !CheckDelete(areas, mapParts, a2, a3, a4))
                                {
                                    if (self->parts[partsID].partsKind != 2 || self->parts[partsID].index != 1)
                                        return -1;
                                    mapParts2 = AddressOf(self, parts[partsID]);
                                    rotY = CMapParts_GetRotY(mapParts2);
                                    if (mapParts->partsKind != 5)
                                        mapParts = Pointer<CMapParts>(self->riverParts + 4032);
                                    partsNo = mapParts->partsNo;
                                }
                                else if (mapParts->partsKind != 1)
                                    return -1;
                            }
                            int partsInfo = self->partsInfo.address;
                            if (partsInfo)
                            {
                                Pointer<EditPartRecord> partsInfo2(CEditPartsInfo_GetPartsInfo(partsInfo, partsNo));
                                if (partsInfo2)
                                {
                                    int placedCount = partsInfo2->placedCount;
                                    if (placedCount == partsInfo2->totalCount)
                                        return -1;
                                    partsInfo2->placedCount = placedCount + 1;
                                }
                            }
                            if (partsID < 0)
                            {
                                for (partsID = 0; turn(partsID < 128); partsID++)
                                {
                                    if (mapParts2->index < 0)
                                        break;
                                    mapParts2 = Pointer<CMapParts>(mapParts2.address + 672);
                                }
                                if (partsID == 128)
                                    return -1;
                            }
                            if (parts2 && mapParts->partsKind != 1)
                            {
                                uint32_t width = CMapParts_GetWidth(mapParts);
                                uint32_t height = CMapParts_GetHeight(mapParts);
                                for (int i = 0; turn(i < int(width)); i++)
                                {
                                    for (int i2 = 0; turn(i2 < int(height)); i2++)
                                    {
                                        Float f2 = a2 - Float((int(width) >> 1) - i) * CEditArea_GetUnitSize(areas);
                                        Float f3 = a4 - Float((int(height) >> 1) - i2) * CEditArea_GetUnitSize(areas);
                                        if (CEditArea_SearchPartsExtra(areas, f2, a3, f3) == 1)
                                            CEditGround_DeleteMapParts(self, AddressOf(setMapPartsFrame, deletedA), AddressOf(setMapPartsFrame, deletedB), f2, a3, f3);
                                    }
                                }
                            }
                            memcpy(mapParts2, mapParts, 672);
                            CMapParts_SetRotY(mapParts2, rotY);
                            CEditArea_GetGrid(self->areas[int(areaCode)], vector3, a2, a3, a4);
                            int width = CMapParts_GetWidth(mapParts);
                            int height = CMapParts_GetHeight(mapParts);
                            int i = width & 1;
                            if (width < 0 && i)
                                i -= 2;
                            if (i == 1)
                            {
                                Float f2 = 0.5f * CEditArea_GetUnitSize(self->areas[int(areaCode)]);
                                vector3->x += f2;
                            }
                            int i2 = height & 1;
                            if (height < 0 && i2)
                                i2 -= 2;
                            if (i2 == 1)
                            {
                                Float f2 = 0.5f * CEditArea_GetUnitSize(self->areas[int(areaCode)]);
                                vector3->z += f2;
                            }
                            vector3->y = CEditArea_GetAlt2(self->areas[int(areaCode)], vector3->x, vector3->y, vector3->z);
                            mapParts2->unitSize = CEditArea_GetUnitSize(self->areas[int(areaCode)]);
                            copyBytes(AddressOf(setMapPartsFrame, position), 0x26ae40, 16);
                            setMapPartsFrame->position.x = vector3->x;
                            setMapPartsFrame->position.y = vector3->y;
                            setMapPartsFrame->position.z = vector3->z;
                            callAt<void>(mapParts2->vtable->setPositionPtr, mapParts2, frame + 0xe0);
                            CMapParts_SetRotY(mapParts2, rotY);
                            mapParts2->areaNo = areaCode;
                            CEditArea_SetMapParts(self->areas[int(areaCode)], partsID, AddressOf(self, parts[0]), a2, a3, a4, rotY);
                            if (mapParts2->partsKind == 2 && mapParts2->index != 6)
                            {
                                CEditGround_SetRiverParts(self, a2, a3, a4, 0, 0);
                                CEditGround_SetRiverParts(self, a2, a3, a4, 1, 0);
                                CEditGround_SetRiverParts(self, a2, a3, a4, 0, 1);
                                CEditGround_SetRiverParts(self, a2, a3, a4, -1, 0);
                                CEditGround_SetRiverParts(self, a2, a3, a4, 0, -1);
                            }
                            if (mapParts2->partsKind == 1)
                            {
                                CEditGround_SetRoadParts(self, a2, a3, a4, 0, 0);
                                CEditGround_SetRoadParts(self, a2, a3, a4, 1, 0);
                                CEditGround_SetRoadParts(self, a2, a3, a4, 0, 1);
                                CEditGround_SetRoadParts(self, a2, a3, a4, -1, 0);
                                CEditGround_SetRoadParts(self, a2, a3, a4, 0, -1);
                            }
                            n = partsID;
                        }
                    }
                }
            }
        }
        else
            n = -1;
        return n;
    }

    // CEditGround::SetRiverParts(float, float, float, int, int): it calls CEditGround::GetAreaCode, CEditArea::GetPos,
    // CEditArea::GetPartsID, CEditGround::DeleteMapParts, CEditArea::SetRiverParts, CObjectFrame::SetFrame,
    // CMapObject::GetCollisionFrame, CFrame::SetPosition and others.
    DC_FUNCTION(0x1a0c10, "SetRiverParts__11CEditGroundFfffii", void, CEditGround_SetRiverParts, (Pointer<CEditGround> self, Float a1, Float a2, Float a3, int a4, int a5))
    {
        Frame<0xa0> frame;
        Pointer<IntVector> intVector(frame + 0x70);
        Pointer<FVector3> vector3(frame + 0x80);
        Pointer<int> value(frame + 0x98);
        Pointer<int> value2(frame + 0x9c);
        int areaCode = CEditGround_GetAreaCode(self, a1, a2, a3);
        if (areaCode >= 0)
        {
            int areas = self->areas[areaCode].address;
            CEditArea_GetPos(areas, intVector, a1, a2, a3);
            intVector->x += a4;
            intVector->z += a5;
            int partsID = CEditArea_GetPartsID(areas, intVector->x, intVector->z);
            if (partsID >= 0)
            {
                int partsKind = self->parts[partsID].partsKind;
                if ((partsKind == 2 || partsKind == 3 || partsKind == 5) && self->riverParts)
                {
                    if (partsKind == 3 || partsKind == 5)
                    {
                        CEditArea_GetPos2(areas, vector3, intVector->x, intVector->y, intVector->z);
                        CEditGround_DeleteMapParts(self, value, value2, 1.0f + vector3->x, vector3->y, 1.0f + vector3->z);
                    }
                    int setRiverParts = CEditArea_SetRiverParts(areas, intVector->x, intVector->z);
                    if (setRiverParts >= 0)
                    {
                        int n = (setRiverParts & 4080) >> 4;
                        int n2 = setRiverParts & 15;
                        int n3 = n - 1;
                        if (n3 >= 0 && n3 < 16)
                        {
                            if (n2 >= 3)
                                n2 = -1;
                            for (int i = 0; turn(i < 4); i++)
                                CObjectFrame_SetFrame(AddressOf(self, parts[partsID]), *Pointer<uint32_t>(i * 4 + (self->riverParts + (n - 1) * 672) + 176), i);
                            int n4 = (n - 1) * 672;
                            self->parts[partsID].collisionFrame = Pointer<CFrame>(CMapObject_GetCollisionFrame(self->riverParts + n4));
                            self->parts[partsID].extraModelA = Pointer<CFrameVu1>(*Pointer<uint32_t>(self->riverParts + n4 + 212));
                            self->parts[partsID].extraModelB = Pointer<CFrameVu1>(*Pointer<uint32_t>(self->riverParts + n4 + 216));
                            Pointer<CMapParts> mapParts(self->riverParts + n4);
                            int collisionFrame2 = mapParts->collisionFrame2.address;
                            int collisionFrame22;
                            if (!collisionFrame2)
                                collisionFrame22 = 0;
                            else
                            {
                                CFrame_SetPosition2(collisionFrame2, mapParts->positionX, mapParts->positionY, mapParts->positionZ);
                                CFrame_SetRotation(mapParts->collisionFrame2, mapParts->rotationX, mapParts->rotationY, mapParts->rotationZ);
                                collisionFrame22 = mapParts->collisionFrame2.address;
                            }
                            self->parts[partsID].collisionFrame2 = Pointer<CFrame>(collisionFrame22);
                            self->parts[partsID].subFrame = Pointer<CFrameVu1>(*Pointer<uint32_t>(self->riverParts + n4 + 260));
                            self->parts[partsID].index = *Pointer<uint32_t>(n4 + self->riverParts + 232);
                            self->parts[partsID].partsKind = *Pointer<uint32_t>(n4 + self->riverParts + 280);
                            int n5 = n4 + self->riverParts;
                            Quad quad = *Pointer<Quad>(n5 + 320);
                            *Pointer<Quad>(int(AddressOf(self, parts[partsID].bboxMaxX).address)) = *Pointer<Quad>(n5 + 304);
                            *Pointer<Quad>(int(AddressOf(self, parts[partsID].bboxMinX).address)) = quad;
                            CMapParts_SetRotY(AddressOf(self, parts[partsID]), n2);
                        }
                    }
                }
            }
        }
    }
}
