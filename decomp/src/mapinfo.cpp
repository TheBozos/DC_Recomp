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
    DC_FUNCTION(0x19fb70, "LoadInfo__FPci", void, LoadInfo, (Pointer<char> script, int size))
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
        w.mapInfoLastWater = nullptr;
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
    DC_FUNCTION(0x1a0130, "CommandDEBUG__FPPv", void, CommandDEBUG, (Pointer<Pointer<int>> args))
    {
        world().mapInfoDebug = 1;
    }

    // void CommandMOTION_PARTS(void **args): the next of four motion parts (100 bytes each from interiorInfo's +
    // 0x3D30): its name the prefix (0x1D54950) and args[0], its nine floats args[1..9] at + 0x40.
    DC_FUNCTION(0x1a0140, "CommandMOTION_PARTS__FPPv", void, CommandMOTION_PARTS2, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int mapInfoMotionParts = w.mapInfoMotionParts;
        if (mapInfoMotionParts >= 4)
            return;
        Pointer<InteriorInfo> interiorInfo = w.interiorInfo;
        w.mapInfoMotionParts = mapInfoMotionParts + 1;
        strcpy(AddressOf(interiorInfo, gap1D30[mapInfoMotionParts * 100 + 8192]), g_CurrentDir_4);
        strcat(AddressOf(interiorInfo, gap1D30[mapInfoMotionParts * 100 + 8192]), *args);
        uint32_t n = 0;
        for (;;)
        {
            if (n >= 9)
                return;
            *AddressOf(interiorInfo, gap1D30[mapInfoMotionParts * 100 + n * 4 + 8256]).as<uint32_t>() = *args[int(n) + 1];
            n++;
        }
    }
    // void CommandWATER_SURFACE(void **args): the next of eight water surfaces (0xC0 bytes each from interiorInfo's +
    // 0x3EC0): its name args[0], two ints, three vectors of three floats (w 1), four floats, six ints; - 1 at + 0x18;
    // it becomes the last surface.
    DC_FUNCTION(0x1a0240, "CommandWATER_SURFACE__FPPv", void, CommandWATER_SURFACE2, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int mapInfoWater = w.mapInfoWater;
        if (mapInfoWater >= 8)
            return;
        Pointer<InteriorInfo> interiorInfo = w.interiorInfo;
        w.mapInfoWater = mapInfoWater + 1;
        strcpy(interiorInfo.address + mapInfoWater * 192 + 16064, *args);
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16080) = *args[1];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16084) = *args[2];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16096) = *args[3];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16100) = *args[4];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16104) = *args[5];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16108) = 0x3f800000;
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16112) = *args[6];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16116) = *args[7];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16120) = *args[8];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16124) = 0x3f800000;
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16128) = *args[9];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16132) = *args[10];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16136) = *args[11];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16140) = 0x3f800000;
        interiorInfo->waterSurface.params[mapInfoWater * 48].bits = *args[12];
        interiorInfo->waterSurface.params[mapInfoWater * 48 + 1].bits = *args[13];
        interiorInfo->waterSurface.params[mapInfoWater * 48 + 2].bits = *args[14];
        interiorInfo->waterSurface.params[mapInfoWater * 48 + 3].bits = *args[15];
        interiorInfo->waterSurface.color[mapInfoWater * 48] = *args[16];
        interiorInfo->waterSurface.color[mapInfoWater * 48 + 1] = *args[17];
        interiorInfo->waterSurface.color[mapInfoWater * 48 + 2] = *args[18];
        interiorInfo->waterSurface.groundWater[mapInfoWater * 48] = *args[19];
        interiorInfo->waterSurface.groundWater[mapInfoWater * 48 + 1] = *args[20];
        interiorInfo->waterSurface.groundWater[mapInfoWater * 48 + 2] = *args[21];
        *Pointer<uint32_t>(interiorInfo.address + mapInfoWater * 192 + 16088) = -1;
        w.mapInfoLastWater = Pointer<Float>(interiorInfo.address + mapInfoWater * 192 + 16064);
    }
    // void CommandWATER_SHAKE(void **args): on the last water surface, the first of its shakes (16 bytes each from
    // + 0x80) whose two floats (+ 0x88, + 0x8C) are both 0 takes args[0..1] (ints, as floats) and args[3], args[2].
    // The search is unbounded, as in the original.
    DC_FUNCTION(0x1a03d0, "CommandWATER_SHAKE__FPPv", void, CommandWATER_SHAKE2, (Pointer<Pointer<int>> args))
    {
        Pointer<Float> mapInfoLastWater = world().mapInfoLastWater;
        if (!mapInfoLastWater)
            return;
        int i = 0;
        while (0.0f != mapInfoLastWater[i * 4 + 35] || 0.0f != mapInfoLastWater[i * 4 + 34])
        {
            i++;
            loopTurned();
        }
        mapInfoLastWater[i * 4 + 32] = Float(**args);
        mapInfoLastWater[i * 4 + 33] = Float(*args[1]);
        mapInfoLastWater[i * 4 + 34].bits = *args[3];
        mapInfoLastWater[i * 4 + 35].bits = *args[2];
    }

    // void SetCameraPos(CFrame *frame, CCamera *camera, CCharacter *who): the map's camera boxes: the first 8 records
    // of kind 7 among the map's info (gp - 0x6D40, its count gp - 0x6D3C) copied into 8 stack frames (the flag at
    // +0x20, the box's corners at +0x60 and +0x70, the frame's matrix: the named frame's (+0x14, +0x30) world matrix x
    // the record's +0x80); the first flagged box holding who's position (in its frame's inverse space; else the last
    // flagless box) becomes the camera's frame (world.h: interiorCameraFrame, which EditInInit clears), kept 20
    // frames past leaving it (interiorMapWord, which EditInLoop clears too); the camera then sits at that frame's world
    // position 17 up from the default (0x26A6A0) and looks at who. Its 60-frame counter (a function static with its
    // started byte) left guest RAM for the native world (world.h: cameraPosCount).
    DC_FUNCTION(0x19e520, "SetCameraPos__FP6CFrameP7CCameraP10CCharacter", void, SetCameraPos, (Pointer<CFrame> cframe, Pointer<CCamera> camera2, Pointer<CCharacter> who))
    {
        Frame<0x1860> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FVector> out(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        Pointer<CameraBox> cameraBox(frame + 0x90);
        Pointer<FMatrix> matrix(frame + 0x1810);
        Pointer<FVector> worldPosition(frame + 0x1850);
        World &w = world();
        static constexpr uint32_t kFrames[] = {240, 0x3e0, 0x6d0, 0x9c0, 0xcb0, 0xfa0, 0x1290, 0x1580};
        uint32_t n = 0;
        Pointer<EditPartFunction> mapRecords = w.mapRecords;
        who->vtable->getPositionPtr(who, out);
        while (n < 8)
        {
            CFrame_construct(bytes.address + kFrames[int(n)]);
            n++;
        }
        int i = 0;
        int mapRecordCount = 0;
        while (turn(mapRecordCount < w.mapRecordCount))
        {
            if (mapRecords->kind == 7)
            {
                cameraBox[i].id = mapRecords->id;
                Pointer<CFrame> frame2(mapRecords->frame);
                sceVu0CopyVector(i * 752 + bytes.address + 864, AddressOf(mapRecords, low));
                sceVu0CopyVector(i * 752 + bytes.address + 848, AddressOf(mapRecords, params));
                sceVu0UnitMatrix(matrix);
                if (frame2)
                {
                    Pointer<CFrame> frame3 = CFrame_SearchFrame(frame2, AddressOf(mapRecords, frameName));
                    if (frame3)
                        CFrame_GetLWMatrix(frame3, matrix);
                }
                sceVu0MulMatrix(matrix, matrix, AddressOf(mapRecords, matrix[0]));
                CFrame_SetTransMatrix(i * 752 + bytes.address + 240, matrix);
                i++;
                if (i >= 8)
                    break;
            }
            mapRecordCount++;
            mapRecords++;
        }
        if (i <= 0)
            return;
        int interiorCameraFrame = 0;
        if (!w.cameraPosCountStarted)
        {
            w.cameraPosCount = 0;
            w.cameraPosCountStarted = 1;
        }
        for (int i2 = 0; turn(i2 < i); i2++)
        {
            if (!cameraBox[i2].id)
                interiorCameraFrame = int((cameraBox + i2).address);
            else
            {
                int inverseMatrix = CFrame_GetInverseMatrix(i2 * 752 + bytes.address + 240);
                out->w = 1.0f;
                sceVu0ApplyMatrix(vector, inverseMatrix, out);
                Float x = vector->x;
                if (x >= cameraBox[i2].boxMin.x && vector->y >= cameraBox[i2].boxMin.y && vector->z >= cameraBox[i2].boxMin.z && x <= cameraBox[i2].boxMax.x && vector->y <= cameraBox[i2].boxMax.y && vector->z <= cameraBox[i2].boxMax.z)
                {
                    interiorCameraFrame = int((cameraBox + i2).address);
                    break;
                }
            }
        }
        w.cameraPosCount++;
        if (w.cameraPosCount >= 61)
            w.cameraPosCount = 0;
        if (!w.interiorCameraFrame)
            w.interiorCameraFrame = interiorCameraFrame;
        if (!interiorCameraFrame)
            return;
        if (w.interiorMapWord <= 0)
        {
            w.interiorCameraFrame = interiorCameraFrame;
            w.interiorMapWord = 0;
        }
        int interiorCameraFrame2 = w.interiorCameraFrame;
        if (interiorCameraFrame == interiorCameraFrame2)
            w.interiorMapWord = 20;
        else
            w.interiorMapWord--;
        if (!interiorCameraFrame2)
            return;
        copyBytes(worldPosition, 0x26a6a0, 16);
        CFrame_GetWorldPosition(interiorCameraFrame2 + 96, worldPosition, worldPosition);
        out->y += 17.0f;
        CCamera_SetPos(camera2, worldPosition);
        CCamera_SetRef(camera2, out);
        CCamera_SetNextPos(camera2, 0, worldPosition->x, worldPosition->y, worldPosition->z);
        CCamera_SetNextRef(camera2, 0, out->x, out->y, out->z);
    }

    // CMapPartsInfo *SearchMapJump(float *pos, float *dir): the map's first jump record (kind 2; world.h:
    // mapRecords, mapRecordCount) whose point (its frame's world position of + 0x40, w 1) is under 10 from pos and
    // whose angle (+ 0x54) matches dir's y (AngleCmp, within gp - 0x7D60's); each one tried leaves its jump number
    // (+ 0x20) at edDoorObjects. 0 when none.
    DC_FUNCTION(0x19e1f0, "SearchMapJump__FPfPf", Pointer<EditPartFunction>, SearchMapJump, (Pointer<Float> pos, Pointer<Float> dir))
    {
        Frame<0x60> frame;
        Pointer<FVector> out(frame + 0x50);
        World &w = world();
        Pointer<EditPartFunction> mapRecords = w.mapRecords;
        int mapRecordCount = 0;
        while (turn(mapRecordCount < w.mapRecordCount))
        {
            if (mapRecords->kind == 2)
            {
                mapRecords->point.w = 1.0f;
                CFrame_GetWorldPosition(mapRecords->frame, out, AddressOf(mapRecords, point));
                w.edDoorObjects = mapRecords->id;
                if (DistVector2(pos, out) < 10.0f && !AngleCmp(dir[1], mapRecords->dir.y, 0.87f))
                    return mapRecords;
            }
            mapRecordCount++;
            mapRecords++;
        }
        return nullptr;
    }

    // void GetMapJumpPos(CCharacter *chara): the character put at the map's jump record (kind 2) numbered gp -
    // 0x6FCC: placed at its point (+ 0x40, virtual + 0x18), the point printed ("%f %f %f"-style, 0x29B320) and
    // turned to its angle (+ 0x54) plus gp - 0x7ED8's (AngleLimit; virtual + 0x30, x and z 0).
    DC_FUNCTION(0x19e2f0, "GetMapJumpPos__FP10CCharacter", void, GetMapJumpPos, (Pointer<CCharacter> chara2))
    {
        World &w = world();
        Pointer<EditPartFunction> mapRecords = w.mapRecords;
        int mapRecordCount = 0;
        for (;;)
        {
            if (mapRecordCount >= w.mapRecordCount)
                return;
            loopTurned();
            if (mapRecords->kind == 2 && mapRecords->id == w.edDoorObjects)
                break;
            mapRecordCount++;
            mapRecords++;
        }
        callAt<void>(chara2->vtable->setPositionXyz, chara2, mapRecordCount, Float(mapRecords->point.x), Float(mapRecords->point.y), Float(mapRecords->point.z));
        int fptodp2 = fptodp(mapRecords->point.x);
        int fptodp3 = fptodp(mapRecords->point.y);
        printf(0x29b320 /* "%f %f %f\n" */, fptodp2, fptodp3, fptodp(mapRecords->point.z));
        Float angleLimit = AngleLimit(3.141592f + mapRecords->dir.y);
        chara2->vtable->setRotationXyz(chara2, Float(0.0f), Float(angleLimit), Float(0.0f));
    }

    // int GetDoorPos(int door, float *pos, float *dir, int *motion, int *kind): the map's door record (kind 10, or 11)
    // numbered door: its point (+ 0x40) and direction (+ 0x50) copied, its motion (+ 0x70, a float) as an int and the
    // door's motion for it (EdGetDoorMotion, kind 10 or not) stored; 1 for kind 11, else 0. -1 when none.
    DC_FUNCTION(0x19e420, "GetDoorPos__FiPfPfPiPi", void, GetDoorPos, (int door, Pointer<Float> pos, Pointer<Float> dir, Pointer<int> motion2, Pointer<int> kind))
    {
        World &w = world();
        Pointer<EditPartFunction> mapRecords = w.mapRecords;
        int mapRecordCount = 0;
        for (;;)
        {
            if (mapRecordCount >= w.mapRecordCount)
                return;
            loopTurned();
            int kind2 = mapRecords->kind;
            if ((kind2 == 10 || kind2 == 11) && mapRecords->id == door)
                break;
            mapRecordCount++;
            mapRecords++;
        }
        sceVu0CopyVector(pos, AddressOf(mapRecords, point));
        sceVu0CopyVector(dir, AddressOf(mapRecords, dir));
        *motion2 = fptosi(mapRecords->params.x);
        *kind = EdGetDoorMotion(*motion2, mapRecords->kind == 10);
    }

    // void CommandAMBIENT(void **): the inside view's own AMBIENT tag: the ambient light.
    DC_FUNCTION(0x19fc50, "CommandAMBIENT__FPPv", void, CommandAMBIENT2, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.interiorInfo->ambientR.bits = **args;
        w.interiorInfo->ambientG.bits = *args[1];
        w.interiorInfo->ambientB.bits = *args[2];
        w.interiorInfo->ambientW = 0x43000000;
    }

    // void CommandLIGHT_C(void **): the inside view's own LIGHT_C tag: a light's colour and direction.
    DC_FUNCTION(0x19fca0, "CommandLIGHT_C__FPPv", void, CommandLIGHT_C2, (Pointer<Pointer<int>> args))
    {
        Frame<0x70> frame;
        Pointer<FVector> direction(frame + 0x60);
        World &w = world();
        int n = *args[6];
        direction->x.bits = **args;
        direction->y.bits = *args[1];
        direction->z.bits = *args[2];
        direction->w = 0.0f;
        sceVu0Normalize(direction, direction);
        w.interiorInfo->lights.dirX[n - 1] = direction->x;
        w.interiorInfo->lights.dirY[n - 1] = direction->y;
        w.interiorInfo->lights.dirZ[n - 1] = direction->z;
        w.interiorInfo->lights.dirW[n - 1] = direction->w;
        w.interiorInfo->lights.colours[n - 1].x.bits = *args[3];
        w.interiorInfo->lights.colours[n - 1].y.bits = *args[4];
        w.interiorInfo->lights.colours[n - 1].z.bits = *args[5];
        w.interiorInfo->lights.colours[n - 1].w = 128.0f;
    }

    // void CommandFOG(void **): the inside view's own FOG tag.
    DC_FUNCTION(0x19fdd0, "CommandFOG__FPPv", void, CommandFOG2, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.interiorInfo->fogNear.bits = **args;
        w.interiorInfo->fogFar.bits = *args[1];
        w.interiorInfo->fogR = *args[2].as<uint8_t>();
        w.interiorInfo->fogG = *args[3].as<uint8_t>();
        w.interiorInfo->fogB = *args[4].as<uint8_t>();
        w.interiorInfo->fog5.bits = *args[5];
        w.interiorInfo->fog6.bits = *args[6];
    }

    // void CommandBG_COL(void **): the inside view's own BG_COL tag: the background colour.
    DC_FUNCTION(0x19fe50, "CommandBG_COL__FPPv", void, CommandBG_COL2, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.interiorInfo->bgColorR.bits = **args;
        w.interiorInfo->bgColorG.bits = *args[1];
        w.interiorInfo->bgColorB.bits = *args[2];
        w.interiorInfo->bgColorW = 0x43000000;
    }

    // void CommandPROJECTION(void **): the inside view's PROJECTION tag: the projection's distance.
    DC_FUNCTION(0x19fea0, "CommandPROJECTION__FPPv", void, CommandPROJECTION, (Pointer<Pointer<int>> args))
    {
        world().interiorInfo->projection.bits = **args;
    }

    // LoadPTS(CMapParts *, unsigned int *): it calls LoadMDSFile, CObjectFrame::SetFrame, LoadCollisionFile.
    DC_FUNCTION(0x19f6f0, "LoadPTS__FP9CMapPartsPUi", void, LoadPTS, (Pointer<CMapParts> mapParts, Pointer<PtsPart> ptsPart))
    {
        Frame<0x70> frame;
        Pointer<LoadPTSFrame> loadPTSFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x60);
        int infoOffset = ptsPart->infoOffset;
        copyBlock(AddressOf(loadPTSFrame, lods[0]), 0x26a7b0, 40, 16);
        if (ptsPart->lodSizes[0] <= 0)
            return;
        loadPTSFrame->lods[0] = ptsPart.address + ptsPart->lodOffsets[0];
        if (ptsPart->lodSizes[1] > 0)
            loadPTSFrame->lods[1] = ptsPart.address + ptsPart->lodOffsets[1];
        if (ptsPart->lodSizes[2] > 0)
            loadPTSFrame->lods[2] = ptsPart.address + ptsPart->lodOffsets[2];
        if (ptsPart->lodSizes[3] > 0)
            loadPTSFrame->lods[3] = ptsPart.address + ptsPart->lodOffsets[3];
        if (ptsPart->extraASize > 0)
            loadPTSFrame->extraA = ptsPart.address + ptsPart->extraAOffset;
        if (ptsPart->collisionSize > 0)
            loadPTSFrame->collision = ptsPart.address + ptsPart->collisionOffset;
        if (ptsPart->extraBSize > 0)
            loadPTSFrame->extraB = ptsPart.address + ptsPart->extraBOffset;
        if (ptsPart->subSize > 0)
            loadPTSFrame->sub = ptsPart.address + ptsPart->subOffset;
        if (ptsPart->collision2Size > 0)
            loadPTSFrame->collision2 = ptsPart.address + ptsPart->collision2Offset;
        CObjectFrame_SetFrame(mapParts, LoadMDSFile2(loadPTSFrame->lods[0], EdNPCBuffer, 0, 0, 0), 0);
        int collision = loadPTSFrame->collision;
        if (collision)
            mapParts->collisionFrame = Pointer<CFrame>(LoadCollisionFile2(collision, EdNPCBuffer));
        int collision2 = loadPTSFrame->collision2;
        if (collision2)
            mapParts->collisionFrame2 = Pointer<CFrame>(LoadCollisionFile2(collision2, EdNPCBuffer));
        else
            mapParts->collisionFrame2 = nullptr;
        copyBytes(vector, 0x26a7e0, 16);
        vector->x = Pointer<PtsInfo>(ptsPart.address + infoOffset)->positionX;
        vector->y.bits = Pointer<PtsInfo>(ptsPart.address + infoOffset)->positionY;
        vector->z.bits = Pointer<PtsInfo>(ptsPart.address + infoOffset)->positionZ;
        mapParts->vtable->setPositionPtr(mapParts, vector);
        mapParts->vtable->setRotationXyz(mapParts, Pointer<PtsInfo>(ptsPart.address + infoOffset)->rotationX, Pointer<PtsInfo>(ptsPart.address + infoOffset)->rotationY, Pointer<PtsInfo>(ptsPart.address + infoOffset)->rotationZ);
    }

    // GetFuncPoint(int, unsigned int *, EPARTS_FUNC_DATA *): a leaf (no calls).
    DC_FUNCTION(0x19f930, "GetFuncPoint__FiPUiP16EPARTS_FUNC_DATA", int, GetFuncPoint, (int frame2, Pointer<PtsPart> ptsPart, Pointer<EditPartFunction> editPartFunction))
    {
        int infoOffset = ptsPart->infoOffset;
        int i = ptsPart.address + infoOffset + Pointer<PtsInfo>(ptsPart.address + infoOffset)->functions.address;
        int i2 = 0;
        for (;;)
        {
            int functionCount = Pointer<PtsInfo>(ptsPart.address + infoOffset)->functionCount;
            if (i2 >= functionCount)
                return functionCount;
            loopTurned();
            copyBlock(editPartFunction, i, 192, 8);
            i += 192;
            editPartFunction->frame = frame2;
            i2++;
            editPartFunction++;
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
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29b368 /* "i01e01_a" */, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x29b378 /* "i01e01" */, -1);
        if (!texture)
            return;
        if (!texture2)
            return;
        MGMoveImage(AddressOf(texture, tex0), Rect(0, w.setTexAnimCount << 6, 64, 64), AddressOf(texture2, tex0), 0, 0, 0);
    }

    // CommandPEOPLE(void **): a leaf (no calls).
    DC_FUNCTION(0x19fec0, "CommandPEOPLE__FPPv", void, CommandPEOPLE2, (Pointer<Pointer<int>> a0))
    {
    }

    // CommandCD(void **): it calls GetEditDataDir, strcat.
    DC_FUNCTION(0x19fed0, "CommandCD__FPPv", int, CommandCD2, (Pointer<Pointer<int>> args))
    {
        GetEditDataDir(g_CurrentDir_4);
        strcat(g_CurrentDir_4, 0x29b420 /* "in/" */);
        return strcat(g_CurrentDir_4, *args);
    }

    // CommandOBJ_ANIME(void **): a leaf (no calls).
    DC_FUNCTION(0x19ff30, "CommandOBJ_ANIME__FPPv", void, CommandOBJ_ANIME2, (Pointer<Pointer<int>> a0))
    {
    }

    // SetEffect(EFFECT_TYPE, char *, float *, float *, float *): a leaf (no calls).
    DC_FUNCTION(0x19ff40, "SetEffect__F11EFFECT_TYPEPcPfPfPf", void, SetEffect, (int a0, Pointer<char> a1, Pointer<Float> a2, Pointer<Float> a3, Pointer<Float> a4))
    {
    }

    // CommandFIRE(void **): it calls SetEffect.
    DC_FUNCTION(0x19ff50, "CommandFIRE__FPPv", void, CommandFIRE2, (Pointer<Pointer<int>> args))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        Pointer<FVector> vector3(frame + 0x30);
        copyBytes(vector3, 0x26ae10, 16);
        vector->x.bits = *args[1];
        vector->y.bits = *args[2];
        vector->z.bits = *args[3];
        vector->w = 1.0f;
        vector2->x.bits = *args[4];
        vector2->y.bits = *args[4];
        vector2->z.bits = *args[4];
        SetEffect(1, *args, vector, vector2, vector3);
    }

    // CommandFLAME(void **): it calls SetEffect.
    DC_FUNCTION(0x19fff0, "CommandFLAME__FPPv", void, CommandFLAME2, (Pointer<Pointer<int>> args))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        Pointer<FVector> vector3(frame + 0x30);
        copyBytes(vector3, 0x26ae20, 16);
        vector->x.bits = *args[1];
        vector->y.bits = *args[2];
        vector->z.bits = *args[3];
        vector->w = 1.0f;
        vector2->x.bits = *args[4];
        vector2->y.bits = *args[4];
        vector2->z.bits = *args[4];
        SetEffect(2, *args, vector, vector2, vector3);
    }

    // CommandBRIGHT(void **): it calls SetEffect.
    DC_FUNCTION(0x1a0090, "CommandBRIGHT__FPPv", void, CommandBRIGHT2, (Pointer<Pointer<int>> args))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        Pointer<FVector> vector3(frame + 0x30);
        copyBytes(vector3, 0x26ae30, 16);
        vector->x.bits = *args[1];
        vector->y.bits = *args[2];
        vector->z.bits = *args[3];
        vector->w = 1.0f;
        vector2->x.bits = *args[4];
        vector2->y.bits = *args[4];
        vector2->z.bits = *args[4];
        SetEffect(3, *args, vector, vector2, vector3);
    }

    // CEditGround::SetMapParts(int, float, float, float, int): it calls CEditGround::CheckEffect,
    // CEditGround::GetAreaCode, CEditArea::CheckParts, CEditArea::SearchPartsID, CheckDelete, CMapParts::GetRotY,
    // CEditPartsInfo::GetPartsInfo, CMapParts::GetWidth and others.
    DC_FUNCTION(0x1a0470, "SetMapParts__11CEditGroundFifffi", int, CEditGround_SetMapParts, (Pointer<CEditGround> self, int partsNo, Float x, Float y, Float z, int turns))
    {
        Frame<0x100> frame;
        Pointer<SetMapPartsFrame> setMapPartsFrame(frame + 0x0);
        Pointer<FVector3> vector3(frame + 0xd0);
        Pointer<FVector> vector(frame + 0xe0);
        int partsNo2 = partsNo;
        int rotY = turns;
        int n;
        if (CEditGround_CheckEffect(self))
            n = -1;
        else if (partsNo2 >= 0 && partsNo2 < 24)
        {
            Pointer<CMapParts> partsTable = self->partsTable;
            if (!partsTable)
                n = -1;
            else
            {
                int n2 = partsNo2 * 7;
                Pointer<CMapParts> mapParts(partsTable.address + n2 * 96);
                if (mapParts->index < 0)
                    n = -1;
                else
                {
                    uint32_t areaCode = CEditGround_GetAreaCode(self, x, y, z);
                    if (int(areaCode) < 0)
                        n = -1;
                    else
                    {
                        Pointer<CEditArea> areas = self->areas[int(areaCode)];
                        if (!mapParts->partsInfo)
                            n = -1;
                        else
                        {
                            int parts2 = CEditArea_CheckParts(areas, mapParts, x, y, z, rotY);
                            Pointer<CMapParts> mapParts2 = AddressOf(self, parts[0]);
                            int part = -1;
                            int partsKind = mapParts->partsKind;
                            if (partsKind != 5 && partsKind != 3)
                            {
                                if (!parts2)
                                    return -1;
                            }
                            else
                            {
                                part = CEditArea_SearchPartsID(self->areas[int(areaCode)], x, y, z);
                                if (part >= 0 && !CheckDelete(areas, mapParts, x, y, z))
                                {
                                    if (self->parts[part].partsKind != 2 || self->parts[part].index != 1)
                                        return -1;
                                    mapParts2 = AddressOf(self, parts[part]);
                                    rotY = CMapParts_GetRotY(mapParts2);
                                    if (mapParts->partsKind != 5)
                                        mapParts = self->riverParts + 6;
                                    partsNo2 = mapParts->partsNo;
                                }
                                else if (mapParts->partsKind != 1)
                                    return -1;
                            }
                            Pointer<EditPartsInfo> partsInfo = self->partsInfo;
                            if (partsInfo)
                            {
                                Pointer<EditPartRecord> partsInfo2(CEditPartsInfo_GetPartsInfo(partsInfo, partsNo2));
                                if (partsInfo2)
                                {
                                    int placedCount = partsInfo2->placedCount;
                                    if (placedCount == partsInfo2->totalCount)
                                        return -1;
                                    partsInfo2->placedCount = placedCount + 1;
                                }
                            }
                            if (part < 0)
                            {
                                for (part = 0; turn(part < 128); part++)
                                {
                                    if (mapParts2->index < 0)
                                        break;
                                    mapParts2++;
                                }
                                if (part == 128)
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
                                        Float x2 = x - Float((int(width) >> 1) - i) * CEditArea_GetUnitSize(areas);
                                        Float z2 = z - Float((int(height) >> 1) - i2) * CEditArea_GetUnitSize(areas);
                                        if (CEditArea_SearchPartsExtra(areas, x2, y, z2) == 1)
                                            CEditGround_DeleteMapParts(self, AddressOf(setMapPartsFrame, deletedA), AddressOf(setMapPartsFrame, deletedB), x2, y, z2);
                                    }
                                }
                            }
                            memcpy(mapParts2, mapParts, 672);
                            CMapParts_SetRotY(mapParts2, rotY);
                            CEditArea_GetGrid(self->areas[int(areaCode)], vector3, x, y, z);
                            int width = CMapParts_GetWidth(mapParts);
                            int height = CMapParts_GetHeight(mapParts);
                            int i = width & 1;
                            if (width < 0 && i)
                                i -= 2;
                            if (i == 1)
                            {
                                Float f = 0.5f * CEditArea_GetUnitSize(self->areas[int(areaCode)]);
                                vector3->x += f;
                            }
                            int i2 = height & 1;
                            if (height < 0 && i2)
                                i2 -= 2;
                            if (i2 == 1)
                            {
                                Float f = 0.5f * CEditArea_GetUnitSize(self->areas[int(areaCode)]);
                                vector3->z += f;
                            }
                            vector3->y = CEditArea_GetAlt2(self->areas[int(areaCode)], vector3->x, vector3->y, vector3->z);
                            mapParts2->unitSize = CEditArea_GetUnitSize(self->areas[int(areaCode)]);
                            copyBytes(vector, 0x26ae40, 16);
                            setMapPartsFrame->position.x = vector3->x;
                            setMapPartsFrame->position.y = vector3->y;
                            setMapPartsFrame->position.z = vector3->z;
                            mapParts2->vtable->setPositionPtr(mapParts2, vector);
                            CMapParts_SetRotY(mapParts2, rotY);
                            mapParts2->areaNo = areaCode;
                            CEditArea_SetMapParts(self->areas[int(areaCode)], part, AddressOf(self, parts[0]), x, y, z, rotY);
                            if (mapParts2->partsKind == 2 && mapParts2->index != 6)
                            {
                                CEditGround_SetRiverParts(self, x, y, z, 0, 0);
                                CEditGround_SetRiverParts(self, x, y, z, 1, 0);
                                CEditGround_SetRiverParts(self, x, y, z, 0, 1);
                                CEditGround_SetRiverParts(self, x, y, z, -1, 0);
                                CEditGround_SetRiverParts(self, x, y, z, 0, -1);
                            }
                            if (mapParts2->partsKind == 1)
                            {
                                CEditGround_SetRoadParts(self, x, y, z, 0, 0);
                                CEditGround_SetRoadParts(self, x, y, z, 1, 0);
                                CEditGround_SetRoadParts(self, x, y, z, 0, 1);
                                CEditGround_SetRoadParts(self, x, y, z, -1, 0);
                                CEditGround_SetRoadParts(self, x, y, z, 0, -1);
                            }
                            n = part;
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
    DC_FUNCTION(0x1a0c10, "SetRiverParts__11CEditGroundFfffii", void, CEditGround_SetRiverParts, (Pointer<CEditGround> self, Float x, Float y, Float z, int a4, int a5))
    {
        Frame<0xa0> frame;
        Pointer<IntVector> cell(frame + 0x70);
        Pointer<FVector3> vector3(frame + 0x80);
        Pointer<int> out(frame + 0x98);
        Pointer<int> out2(frame + 0x9c);
        int areaCode = CEditGround_GetAreaCode(self, x, y, z);
        if (areaCode >= 0)
        {
            Pointer<CEditArea> areas = self->areas[areaCode];
            CEditArea_GetPos(areas, cell, x, y, z);
            cell->x += a4;
            cell->z += a5;
            int partsID = CEditArea_GetPartsID(areas, cell->x, cell->z);
            if (partsID >= 0)
            {
                int partsKind = self->parts[partsID].partsKind;
                if ((partsKind == 2 || partsKind == 3 || partsKind == 5) && self->riverParts)
                {
                    if (partsKind == 3 || partsKind == 5)
                    {
                        CEditArea_GetPos2(areas, vector3, cell->x, cell->y, cell->z);
                        CEditGround_DeleteMapParts(self, out, out2, 1.0f + vector3->x, vector3->y, 1.0f + vector3->z);
                    }
                    int setRiverParts = CEditArea_SetRiverParts(areas, cell->x, cell->z);
                    if (setRiverParts >= 0)
                    {
                        int n = (setRiverParts & 4080) >> 4;
                        int turns = setRiverParts & 15;
                        int n2 = n - 1;
                        if (n2 >= 0 && n2 < 16)
                        {
                            if (turns >= 3)
                                turns = -1;
                            for (int frame2 = 0; turn(frame2 < 4); frame2++)
                                CObjectFrame_SetFrame(AddressOf(self, parts[partsID]), self->riverParts->frames[frame2 + (n - 1) * 168], frame2);
                            self->parts[partsID].collisionFrame = CMapObject_GetCollisionFrame(self->riverParts + (n - 1));
                            self->parts[partsID].extraModelA = self->riverParts[n - 1].extraModelA;
                            self->parts[partsID].extraModelB = self->riverParts[n - 1].extraModelB;
                            Pointer<CMapParts> riverParts = self->riverParts;
                            Pointer<CFrame> collisionFrame2 = riverParts[n - 1].collisionFrame2;
                            Pointer<CFrame> collisionFrame22;
                            if (!collisionFrame2)
                                collisionFrame22 = nullptr;
                            else
                            {
                                CFrame_SetPosition2(collisionFrame2, riverParts[n - 1].positionX, riverParts[n - 1].positionY, riverParts[n - 1].positionZ);
                                CFrame_SetRotation(riverParts[n - 1].collisionFrame2, riverParts[n - 1].rotationX, riverParts[n - 1].rotationY, riverParts[n - 1].rotationZ);
                                collisionFrame22 = riverParts[n - 1].collisionFrame2;
                            }
                            self->parts[partsID].collisionFrame2 = collisionFrame22;
                            self->parts[partsID].subFrame = self->riverParts[n - 1].subFrame;
                            self->parts[partsID].index = self->riverParts[n - 1].index;
                            self->parts[partsID].partsKind = self->riverParts[n - 1].partsKind;
                            Pointer<CMapParts> riverParts2 = self->riverParts;
                            Quad quad = *Pointer<Quad>(int(AddressOf(riverParts2 + (n - 1), bboxMinX).address));
                            *AddressOf(self, parts[partsID].bboxMaxX).as<Quad>() = *Pointer<Quad>(int(AddressOf(riverParts2 + (n - 1), bboxMaxX).address));
                            *AddressOf(self, parts[partsID].bboxMinX).as<Quad>() = quad;
                            CMapParts_SetRotY(AddressOf(self, parts[partsID]), turns);
                        }
                    }
                }
            }
        }
    }
}
