// The town's map data (LoadEditMapData): an EDIT_MAP_INFO (0x2C260 bytes: InitInfo empties it) filled from the map's
// scene file, either its compiled form (".cfb": a list of tag numbers, each with its arguments, run through the
// handlers at 0x2691B0) or its text (a CScriptInterpreter with the 61 tags at 0x2679D0, each tag's arguments packed
// into the same compiled list after its handler ran). The handlers (Command...) fill the info: the scene, the
// lights, fog, background, the sky and sun, the ground, buildings and water models, the parts, roads, rivers, the
// object animations, entrances and map jumps, the people and their timetables, the edit areas, music and sounds.
// The info's address and the loader's counters and last names left guest RAM for the native world (world.h:
// editMap...): these routines are their only readers and writers.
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

    namespace
    {
        constexpr uint32_t kPathFormat = 0x29a7e0, kMapDir = 0x1d19af0, kJumpName = 0x1d19b30, kReverbs = 0x269320;

    }

    // void InitInfo(): the info emptied (0x2C260 bytes), then a word of each of its five tables' entries: the 128
    // object animations' types (+0x1A270, -1), the 64 parts' and models' effects' kinds (+0x20670, +0x1EA70, 0), the
    // 128 object timers' names' first bytes (+0x22260) and the 256 event points' kinds (+0x23270).
    DC_FUNCTION(0x1741e0, "InitInfo__Fv", void, InitInfo, ())
    {
        World &w = world();
        memset(w.editMapInfo, 0, 0x2c260);
        // Each table: its first word set before the loop (as the original), then each entry's.
        w.editMapInfo->objAnimes[0].type = -1;
        for (int objAnime = 0; turn(objAnime < 128); objAnime++)
            w.editMapInfo->objAnimes[objAnime].type = -1;
        w.editMapInfo->partsEffects[0].kind = 0;
        for (int partsEffect = 0; turn(partsEffect < 64); partsEffect++)
            w.editMapInfo->partsEffects[partsEffect].kind = 0;
        w.editMapInfo->modelEffects[0].kind = 0;
        for (int modelEffect = 0; turn(modelEffect < 64); modelEffect++)
            w.editMapInfo->modelEffects[modelEffect].kind = 0;
        w.editMapInfo->objTimers[0].name[0] = 0;
        for (int objTimer = 0; turn(objTimer < 128); objTimer++)
            w.editMapInfo->objTimers[objTimer].name[0] = 0;
        w.editMapInfo->eventPoints[0].kind = 0;
        for (int eventPoint = 0; turn(eventPoint < 256); eventPoint++)
            w.editMapInfo->eventPoints[eventPoint].kind = 0;
    }

    // int LoadEditMapData(EDIT_MAP_INFO *info, char *file, int map): the scene file loaded into the load buffer
    // (readBuffer; LoadFile2, else the "g" form of its extension's third letter with LoadFile), the info emptied and
    // its defaults set (the scene name "scene.scn", the screen's 320 x 740, 2, 52, 32, the fog and the light's
    // defaults, 16 slots -1), the counters reset; then a ".cfb" file's list run (each tag's handler with its
    // arguments' addresses at sp + 0xFA90), or the text parsed, each tag's handler called and the tag's number and
    // arguments (ints as they are, strings packed in words) written into sp + 0x90 after it; then the ends marked, the
    // counters kept in the info, for maps 0..4 the 16 entrances' names and places from 0x267070, and with no lights
    // of its own the 12 default ones from 0x266FB0. 1.
    DC_FUNCTION(0x174390, "LoadEditMapData__FP13EDIT_MAP_INFOPci", void, LoadEditMapData, (Pointer<EditMapInfo> info, Pointer<char> file, int map))
    {
        Frame<0x103a0> frame;
        Pointer<FileSize> fileSize(frame + 0x8c);
        Pointer<uint8_t> bytes(frame + 0x90);
        Pointer<uint32_t> values(frame + 0xfa90);
        Pointer<uint8_t> bytes2(frame + 0xfb10);
        Pointer<uint32_t> values2(frame + 0xff34);
        World &w = world();
        static constexpr uint32_t kNames[] = {0x25a0, 0x25e0, 0x2620, 0x2660};
        w.editMapInfo = info;
        Pointer<char> text = file;
        for (;;)
        {
            int letter = *text;
            if (!letter)
                break;
            loopTurned();
            if (int8_t(letter) == 46)
            {
                text++;
                break;
            }
            text++;
        }
        if (!LoadFile2(file, w.readBuffer, fileSize, 0))
        {
            text[2] = 103;
            LoadFile(file, w.readBuffer, fileSize);
        }
        int readBuffer = w.readBuffer;
        Pointer<int> words = bytes.as<int>();
        w.editMapLight = 0;
        editMapDir().path[0] = 0;
        w.editMapCompiled = 0;
        InitInfo();
        w.editMapImages = 0;
        w.editMapCleared = 0;
        w.editMapModels = 0;
        w.editMapObjAnimes = 1;
        w.editMapCountB = 1;
        w.editMapCountC = 1;
        w.editMapCountD = 1;
        w.editMapEntrances = 1;
        w.editMapWaterSurfaces = 0;
        w.editMapPeople = 0;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapTalker = nullptr;
        w.editMapPartsNo = -1;
        w.editMapJumpTarget = 0;
        mapJumpName().name[0] = 0;
        w.editMapTimeTable = 0;
        w.editMapWaterSurface = nullptr;
        w.editMapAreaRects = 0;
        w.editMapMotionParts = 0;
        strcpy(w.editMapInfo, "scene.scn");
        w.editMapInfo->skyFollow[0] = 1;
        w.editMapInfo->skyFollow[1] = 0;
        w.editMapInfo->skyFollow[2] = 1;
        w.editMapInfo->shadowNear = 320.0f;
        w.editMapInfo->shadowFar = 740.0f;
        w.editMapInfo->shadowLevel = 2;
        w.editMapInfo->shadowAlphaNear = 52;
        w.editMapInfo->shadowAlphaFar = 32;
        w.editMapInfo->bgmNo = -1;
        w.editMapInfo->soundSet = -1;
        w.editMapInfo->reverbIndex[0] = 2;
        w.editMapInfo->reverbIndex[1] = 4;
        w.editMapInfo->reverbDepth[0] = 5;
        w.editMapInfo->reverbDepth[1] = 30;
        w.editMapInfo->ambientOff = 0;
        w.editMapInfo->wind.x = 0.3f;
        w.editMapInfo->wind.y = 0.0f;
        w.editMapInfo->wind.z = 0.1f;
        w.editMapInfo->wind.w = 0.4f;
        for (int i = 0; turn(i < 16); i++)
            w.editMapInfo->peopleList[i] = -1;
        if (!strcmp(text, "cfb"))
        {
            w.editMapCompiled = 1;
            Pointer<int> words2(readBuffer);
            while (turn(int(words2.address - readBuffer) < fileSize->size))
            {
                int command = *words2;
                Pointer<int> words3 = words2 + 1;
                if (command < 0)
                    break;
                int i = 0;
                for (;;)
                {
                    int tag = *words3;
                    words2 = words3 + 1;
                    if (tag < 0)
                        break;
                    values[i] = words2.address;
                    i++;
                    if (tag)
                    {
                        words3 = words2 + 1;
                        loopTurned();
                    }
                    else
                    {
                        words3 = words2 + int(uint32_t(strlen(words2) + 4) >> 2);
                        loopTurned();
                    }
                }
                callAt<void>(CommandExe_4[command], values);
            }
        }
        else
        {
            CScriptInterpreter_construct(bytes2);
            CScriptInterpreter_SetScript(bytes2, readBuffer, fileSize->size);
            CScriptInterpreter_SetTAG(bytes2, Command_5, 61);
            CScriptInterpreter_SetFunction(bytes2, func_table, 1);
            for (;; loopTurned())
            {
                int nextTAG = CScriptInterpreter_GetNextTAG(bytes2);
                if (nextTAG < 0)
                    break;
                callAt<void>(CommandExe_4[nextTAG], values2);
                *words = nextTAG;
                Pointer<int> words2 = words + 1;
                int tag = nextTAG * 5;
                Pointer<int> words3 = (Command_5 + (tag * 20 + 4)).as<int>();
                int i = 0;
                for (;; loopTurned())
                {
                    tag = *words3;
                    words3++;
                    if (tag < 0)
                        break;
                    *words2 = tag;
                    Pointer<int> words4 = words2 + 1;
                    if (!tag)
                    {
                        int strlen2 = ((strlen(values2[i]) + 4) >> 2) << 2;
                        memset(words4, 0, strlen2);
                        strcpy(words4, values2[i]);
                        words2 = Pointer<int>(words4.address + strlen2);
                    }
                    else
                    {
                        *words4 = *Pointer<uint32_t>(values2[i]);
                        words2 = words4 + 1;
                    }
                    i++;
                }
                *words2 = -1;
                words = words2 + 1;
            }
            *words = -1;
        }
        w.editMapInfo->images[w.editMapImages].name[0] = 0;
        w.editMapInfo->images[w.editMapImages].slot = -1;
        // The last model's four name bytes, its index x 0x2D8 (mult, mult1, mult, mult).
        for (int i = 0; i < 4; i++)
        {
            uint64_t models = uint64_t(w.editMapModels * 728);
            w.editMapInfo->sceneName[int(models) + kNames[i]] = 0;
        }
        w.editMapInfo->objAnimeCount = w.editMapObjAnimes;
        w.editMapInfo->countB = w.editMapCountB;
        w.editMapInfo->countC = w.editMapCountC;
        w.editMapInfo->objTimerCount = w.editMapCountD;
        w.editMapInfo->eventPointCount = w.editMapEntrances;
        if (map >= 0 && map < 5)
        {
            for (int villager = 0; turn(villager < 16); villager++)
            {
                Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
                strcpy(AddressOf(editMapInfo, villagers[villager]), EditCharaData[villager + map * 20].name);
                editMapInfo->villagers[villager].number = villager;
                editMapInfo->villagers[villager].partsNo = EditCharaData[villager + map * 20].partsNo;
                editMapInfo->villagers[villager].partsEntry = EditCharaData[villager + map * 20].partsEntry;
                editMapInfo->villagers[villager].waitCompEvent = EditCharaData[villager + map * 20].waitCompEvent;
            }
        }
        if (!w.editMapInfo->timeStop)
        {
            for (int i = 0; turn(i < 12); i++)
            {
                for (uint32_t axis = 0; axis < 3; axis++)
                    w.editMapInfo->lampDirs[i * 16 + axis * 4] = def_light[axis + i * 4];
            }
        }
        if (w.editMapInfo->soundSet >= 0)
            return;
        w.editMapInfo->ambientOff = 1;
    }

    // The handlers. Each gets the list of its arguments' addresses (a0): an int or float argument is the word at its
    // address, a string argument the address itself. The "current owner" (editMapSky / editMapModel / editMapPart) is
    // the last sky or sun, model or part a command made: OBJ_ANIME, ENTRANCE and MAPJUMP note their number in its
    // eight slots.

    // void CommandSCN(void **args): the scene's name, copied to the info's head.
    DC_FUNCTION(0x174ae0, "CommandSCN__FPPv", void, CommandSCN, (Pointer<Pointer<int>> args))
    {
        strcpy(world().editMapInfo, *args);
    }

    // void CommandLIGHT_NO(void **args): the light the next commands set, 1..12 (kept 0..11).
    DC_FUNCTION(0x174b10, "CommandLIGHT_NO__FPPv", void, CommandLIGHT_NO, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.editMapLight = **args - 1;
        if (w.editMapLight < 0)
            w.editMapLight = 0;
        if (w.editMapLight < 12)
            return;
        w.editMapLight = 11;
    }

    // void CommandAMBIENT(void **args): the light's ambient colour (+0x70).
    DC_FUNCTION(0x174b60, "CommandAMBIENT__FPPv", void, CommandAMBIENT, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int editMapLight = w.editMapLight;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        editMapInfo->ambient[editMapLight].x.bits = **args;
        editMapInfo->ambient[editMapLight].y.bits = *args[1];
        editMapInfo->ambient[editMapLight].z.bits = *args[2];
        editMapInfo->ambient[editMapLight].w = 128.0f;
    }

    // void CommandLIGHT_C(void **args): the light's direction (x, y, z normalized; args 0..2) and colour (args 3..5)
    // for its lamp args[6] (1..4): the direction's parts at +0x130 + 0x10 each, the colour at +0x430, 128 its alpha.
    DC_FUNCTION(0x174be0, "CommandLIGHT_C__FPPv", void, CommandLIGHT_C, (Pointer<Pointer<int>> args))
    {
        Frame<0x70> frame;
        Pointer<FVector> direction(frame + 0x60);
        World &w = world();
        int lightNo = *args[6];
        direction->x.bits = **args;
        direction->y.bits = *args[1];
        direction->z.bits = *args[2];
        direction->w = 0.0f;
        sceVu0Normalize(direction, direction);
        int editMapLight = w.editMapLight;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        editMapInfo->lampDirs[lightNo - 1 + editMapLight * 16] = direction->x.bits;
        editMapInfo->lampDirs[lightNo - 1 + editMapLight * 16 + 4] = direction->y.bits;
        editMapInfo->lampDirs[lightNo - 1 + editMapLight * 16 + 8] = direction->z.bits;
        editMapInfo->lampDirs[lightNo - 1 + editMapLight * 16 + 12] = direction->w.bits;
        uint32_t channel = 0;
        for (;;)
        {
            if (channel >= 3)
            {
                editMapInfo->lampColors[(lightNo - 1) * 4 + editMapLight * 16 + 3] = Float(128.0f).bits;
                return;
            }
            editMapInfo->lampColors[(lightNo - 1) * 4 + editMapLight * 16 + channel] = *args[int(channel) + 3];
            channel++;
        }
    }

    // void CommandFOG(void **args): the light's fog (20 bytes at +0x8B0): near, far, its colour's three bytes, and
    // two floats.
    DC_FUNCTION(0x174d70, "CommandFOG__FPPv", void, CommandFOG, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.editMapInfo->fogs[w.editMapLight].nearZ.bits = **args;
        w.editMapInfo->fogs[w.editMapLight].farZ.bits = *args[1];
        w.editMapInfo->fogs[w.editMapLight].rgb[0] = *args[2].as<uint8_t>();
        w.editMapInfo->fogs[w.editMapLight].rgb[1] = *args[3].as<uint8_t>();
        w.editMapInfo->fogs[w.editMapLight].rgb[2] = *args[4].as<uint8_t>();
        w.editMapInfo->fogs[w.editMapLight].fogMin.bits = *args[5];
        w.editMapInfo->fogs[w.editMapLight].fogMax.bits = *args[6];
    }

    // void CommandBG_COL(void **args): the light's background colour (+0x730).
    DC_FUNCTION(0x174e80, "CommandBG_COL__FPPv", void, CommandBG_COL, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int editMapLight = w.editMapLight;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        editMapInfo->bgColors[editMapLight].x.bits = **args;
        editMapInfo->bgColors[editMapLight].y.bits = *args[1];
        editMapInfo->bgColors[editMapLight].z.bits = *args[2];
        editMapInfo->bgColors[editMapLight].w = 128.0f;
    }

    // void CommandBG_COL2(void **args): the light's second background colour (+0x7F0).
    DC_FUNCTION(0x174f00, "CommandBG_COL2__FPPv", void, CommandBG_COL23, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int editMapLight = w.editMapLight;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        editMapInfo->bgColors2[editMapLight].x.bits = **args;
        editMapInfo->bgColors2[editMapLight].y.bits = *args[1];
        editMapInfo->bgColors2[editMapLight].z.bits = *args[2];
        editMapInfo->bgColors2[editMapLight].w = 128.0f;
    }

    // void CommandDOF(void **args): the depth of field (+0x183D0): two times (ConvertTime of args 0 and 1), then an
    // int, two floats and two ints.
    DC_FUNCTION(0x174f80, "CommandDOF__FPPv", void, CommandDOF, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        Float convertTime = ConvertTime(asFloat(**args));
        w.editMapInfo->dof.word00 = convertTime;
        convertTime = ConvertTime(asFloat(*args[1]));
        w.editMapInfo->dof.word04 = convertTime;
        w.editMapInfo->dof.level = *args[2];
        w.editMapInfo->dof.rangeNear.bits = *args[3];
        w.editMapInfo->dof.rangeFar.bits = *args[4];
        w.editMapInfo->dof.alpha = *args[5];
        w.editMapInfo->dof.lastArg = *args[6];
    }

    // void CommandIMGSub(int a, int b, char *name): the next image (72 bytes at +0x9E0): a and b at +0x40 / +0x44,
    // its file the map's folder + name.
    DC_FUNCTION(0x175060, "CommandIMGSub__FiiPc", void, CommandIMGSub, (int a, int b, Pointer<char> name))
    {
        World &w = world();
        int editMapImages = w.editMapImages;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        editMapInfo->images[editMapImages].slot = a;
        editMapInfo->images[editMapImages].value44 = b;
        sprintf(AddressOf(w.editMapInfo, images[w.editMapImages]), kPathFormat, g_CurrentDir_2, name);
        w.editMapImages++;
    }

    // void CommandSKY(void **args): sky 1..5 (248 bytes each at +0x1BF0) named, made the current owner.
    DC_FUNCTION(0x1752b0, "CommandSKY__FPPv", void, CommandSKY, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int skyNo = **args - 1;
        if (skyNo < 0)
            return;
        if (skyNo >= 5)
            return;
        skyNo *= 248;
        sprintf(w.editMapInfo.address + skyNo + 7152, kPathFormat, g_CurrentDir_2, args[1]);
        w.editMapSky = w.editMapInfo.address + skyNo + 7152;
        w.editMapModel = 0;
        w.editMapPart = 0;
    }

    // void CommandSUN(void **args): sun 1..4 (248 bytes each at +0x20C8) named, made the current owner.
    DC_FUNCTION(0x175350, "CommandSUN__FPPv", void, CommandSUN, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int sunNo = **args - 1;
        if (sunNo < 0)
            return;
        if (sunNo >= 4)
            return;
        sunNo *= 248;
        sprintf(w.editMapInfo.address + sunNo + 8392, kPathFormat, g_CurrentDir_2, args[1]);
        w.editMapSky = w.editMapInfo.address + sunNo + 8392;
        w.editMapModel = 0;
        w.editMapPart = 0;
    }

    // void CommandGROUND(void **args): the next model (0x2D8 bytes at +0x25A0), kind 1.
    DC_FUNCTION(0x1753f0, "CommandGROUND__FPPv", void, CommandGROUND, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        int editMapModels = w.editMapModels;
        editMapInfo->models[editMapModels].kind = 1;
        for (int name = 0; turn(name < 9); name++)
        {
            Pointer<uint8_t> bytes = args[name].as<uint8_t>();
            if (!*bytes)
                editMapInfo->models[editMapModels].names[name].first = 0;
            else
                sprintf(AddressOf(editMapInfo, models[editMapModels].names[name]), kPathFormat, g_CurrentDir_2, bytes);
        }
        for (uint32_t axis = 0; axis < 3; axis++)
            editMapInfo->models[editMapModels].pos[int(axis)].bits = *args[int(axis) + 8];
        for (uint32_t axis = 0; axis < 3; axis++)
            editMapInfo->models[editMapModels].rot[int(axis)] = 3.1415927f * asFloat(*args[int(axis) + 11]) / 180.0f;
        w.editMapSky = 0;
        w.editMapModel = int(AddressOf(editMapInfo, models[editMapModels]).address);
        w.editMapPart = 0;
        w.editMapModels++;
    }

    // void CommandBUILD(void **args): the next model, kind 2.
    DC_FUNCTION(0x175540, "CommandBUILD__FPPv", void, CommandBUILD, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        int editMapModels = w.editMapModels;
        editMapInfo->models[editMapModels].kind = 2;
        for (int name = 0; turn(name < 9); name++)
        {
            Pointer<uint8_t> bytes = args[name].as<uint8_t>();
            if (!*bytes)
                editMapInfo->models[editMapModels].names[name].first = 0;
            else
                sprintf(AddressOf(editMapInfo, models[editMapModels].names[name]), kPathFormat, g_CurrentDir_2, bytes);
        }
        for (uint32_t axis = 0; axis < 3; axis++)
            editMapInfo->models[editMapModels].pos[int(axis)].bits = *args[int(axis) + 8];
        for (uint32_t axis = 0; axis < 3; axis++)
            editMapInfo->models[editMapModels].rot[int(axis)] = 3.1415927f * asFloat(*args[int(axis) + 11]) / 180.0f;
        w.editMapSky = 0;
        w.editMapModel = int(AddressOf(editMapInfo, models[editMapModels]).address);
        w.editMapPart = 0;
        w.editMapModels++;
    }

    // void CommandWATER(void **args): the next model, kind 0x15.
    DC_FUNCTION(0x175690, "CommandWATER__FPPv", void, CommandWATER, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        int editMapModels = w.editMapModels;
        editMapInfo->models[editMapModels].kind = 21;
        for (int name = 0; turn(name < 9); name++)
        {
            Pointer<uint8_t> bytes = args[name].as<uint8_t>();
            if (!*bytes)
                editMapInfo->models[editMapModels].names[name].first = 0;
            else
                sprintf(AddressOf(editMapInfo, models[editMapModels].names[name]), kPathFormat, g_CurrentDir_2, bytes);
        }
        for (uint32_t axis = 0; axis < 3; axis++)
            editMapInfo->models[editMapModels].pos[int(axis)].bits = *args[int(axis) + 8];
        for (uint32_t axis = 0; axis < 3; axis++)
            editMapInfo->models[editMapModels].rot[int(axis)] = 3.1415927f * asFloat(*args[int(axis) + 11]) / 180.0f;
        w.editMapSky = 0;
        w.editMapModel = int(AddressOf(editMapInfo, models[editMapModels]).address);
        w.editMapPart = 0;
        w.editMapModels++;
    }

    // void CommandWATER_SURFACE(void **args): the next of 8 water surfaces (192 bytes at +0x17CD0): its name, two
    // ints, three vectors (w 1.0), a fourth, six ints; the current parts number noted (+0x18); the last surface kept.
    DC_FUNCTION(0x1757e0, "CommandWATER_SURFACE__FPPv", void, CommandWATER_SURFACE, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int editMapWaterSurfaces = w.editMapWaterSurfaces;
        if (w.editMapWaterSurfaces >= 8)
            return;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        w.editMapWaterSurfaces = editMapWaterSurfaces + 1;
        strcpy(AddressOf(editMapInfo, waters[editMapWaterSurfaces]), *args);
        editMapInfo->waters[editMapWaterSurfaces].sizeX = *args[1];
        editMapInfo->waters[editMapWaterSurfaces].sizeZ = *args[2];
        editMapInfo->waters[editMapWaterSurfaces].corner0.x.bits = *args[3];
        editMapInfo->waters[editMapWaterSurfaces].corner0.y.bits = *args[4];
        editMapInfo->waters[editMapWaterSurfaces].corner0.z.bits = *args[5];
        editMapInfo->waters[editMapWaterSurfaces].corner0.w = 1.0f;
        editMapInfo->waters[editMapWaterSurfaces].corner1.x.bits = *args[6];
        editMapInfo->waters[editMapWaterSurfaces].corner1.y.bits = *args[7];
        editMapInfo->waters[editMapWaterSurfaces].corner1.z.bits = *args[8];
        editMapInfo->waters[editMapWaterSurfaces].corner1.w = 1.0f;
        editMapInfo->waters[editMapWaterSurfaces].pos.x.bits = *args[9];
        editMapInfo->waters[editMapWaterSurfaces].pos.y.bits = *args[10];
        editMapInfo->waters[editMapWaterSurfaces].pos.z.bits = *args[11];
        editMapInfo->waters[editMapWaterSurfaces].pos.w = 1.0f;
        editMapInfo->waters[editMapWaterSurfaces].params[0].bits = *args[12];
        editMapInfo->waters[editMapWaterSurfaces].params[1].bits = *args[13];
        editMapInfo->waters[editMapWaterSurfaces].params[2].bits = *args[14];
        editMapInfo->waters[editMapWaterSurfaces].params[3].bits = *args[15];
        editMapInfo->waters[editMapWaterSurfaces].color[0] = *args[16];
        editMapInfo->waters[editMapWaterSurfaces].color[1] = *args[17];
        editMapInfo->waters[editMapWaterSurfaces].color[2] = *args[18];
        editMapInfo->waters[editMapWaterSurfaces].groundWater[0] = *args[19];
        editMapInfo->waters[editMapWaterSurfaces].groundWater[1] = *args[20];
        editMapInfo->waters[editMapWaterSurfaces].groundWater[2] = *args[21];
        editMapInfo->waters[editMapWaterSurfaces].partsNo = w.editMapPartsNo;
        w.editMapWaterSurface = AddressOf(editMapInfo, waters[editMapWaterSurfaces]).as<Float>();
    }

    // void CommandWATER_SHAKE(void **args): the last surface's first free shake (16 bytes from +0x80; free when its
    // two floats are 0): two ints as floats, then args 3 and 2.
    DC_FUNCTION(0x175970, "CommandWATER_SHAKE__FPPv", void, CommandWATER_SHAKE, (Pointer<Pointer<int>> args))
    {
        static constexpr uint32_t kFrom[] = {0, 4, 12, 8};
        Pointer<Float> editMapWaterSurface = world().editMapWaterSurface;
        if (!editMapWaterSurface)
            return;
        int i = 0;
        for (;; loopTurned())
        {
            bool c = bool(0.0f == editMapWaterSurface[i * 4 + 35] && 0.0f == editMapWaterSurface[i * 4 + 34]);
            if (c)
                break;
            i++;
        }
        uint32_t field = 0;
        for (;;)
        {
            if (field >= 4)
                return;
            Float setting = asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(args.address + kFrom[int(field)])));
            if (field < 2)
                setting = Float(int(setting.bits));
            editMapWaterSurface[i * 4 + field + 32] = setting;
            field++;
        }
    }

    // void CommandEDITAREA(void **args): edit area args[0] (92 bytes at +0xDBA0): its file, two ints and five
    // floats.
    DC_FUNCTION(0x175a10, "CommandEDITAREA__FPPv", void, CommandEDITAREA, (Pointer<Pointer<int>> args))
    {
        Pointer<EditMapInfo> editMapInfo = world().editMapInfo;
        int area = **args;
        Pointer<uint8_t> bytes = args[1].as<uint8_t>();
        if (!*bytes)
            editMapInfo->areas[area].gridName[0] = 0;
        else
            sprintf(AddressOf(editMapInfo, areas[area]), kPathFormat, g_CurrentDir_2, bytes);
        uint32_t field = 0;
        for (;;)
        {
            if (field >= 7)
                return;
            Pointer<int> words = args[int(field) + 2];
            AddressOf(editMapInfo, areas[area].width)[field] = *words;
            field++;
        }
    }

    // void CommandBLD_PARTS(void **args): building part args[0] (0..23; 0x2D8 bytes at +0xDD10), kinds 2, 0.
    DC_FUNCTION(0x175c90, "CommandBLD_PARTS__FPPv", void, CommandBLD_PARTS, (Pointer<Pointer<int>> args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int part = **args;
        if (part < 0)
            return;
        if (part >= 24)
            return;
        w.editMapPartsNo = part;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        Pointer<uint8_t> bytes = args[1].as<uint8_t>();
        if (!*bytes)
            editMapInfo->parts[part].names[0].first = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, bytes);
            GenMdsName(AddressOf(editMapInfo, parts[part]), text);
        }
        editMapInfo->parts[part].arg240 = *args[2];
        editMapInfo->parts[part].liftY.bits = *args[3];
        editMapInfo->parts[part].kind = 2;
        editMapInfo->parts[part].subKind = 0;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = int(AddressOf(editMapInfo, parts[part]).address);
    }

    // void CommandGRD_PARTS(void **args): ground part args[0], kinds 1, 0.
    DC_FUNCTION(0x175d80, "CommandGRD_PARTS__FPPv", void, CommandGRD_PARTS, (Pointer<Pointer<int>> args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int part = **args;
        if (part < 0)
            return;
        if (part >= 24)
            return;
        w.editMapPartsNo = part;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        Pointer<uint8_t> bytes = args[1].as<uint8_t>();
        if (!*bytes)
            editMapInfo->parts[part].names[0].first = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, bytes);
            GenMdsName(AddressOf(editMapInfo, parts[part]), text);
        }
        editMapInfo->parts[part].arg240 = *args[2];
        editMapInfo->parts[part].liftY.bits = *args[3];
        editMapInfo->parts[part].kind = 1;
        editMapInfo->parts[part].subKind = 0;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = int(AddressOf(editMapInfo, parts[part]).address);
    }

    // void CommandPARTS_INFO(void **args): the current parts number's info (292 bytes at +0x12150): its width and
    // depth, its layout (32 halves: '0'..'9' as 0..9, 'x' 0x80, 'd' 0x81, up to width x depth of them), an int and six
    // (int, name) pairs.
    DC_FUNCTION(0x175e70, "CommandPARTS_INFO__FPPv", void, CommandPARTS_INFO, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int editMapPartsNo = w.editMapPartsNo;
        if (editMapPartsNo < 0)
            return;
        if (editMapPartsNo >= 24)
            return;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        editMapInfo->partsInfos[editMapPartsNo].width = **args;
        editMapInfo->partsInfos[editMapPartsNo].depth = *args[1];
        int count = 0;
        int i = 0;
        int address = args[2].address;
        for (int i2 = 0; turn(i2 < 32); i2++)
            editMapInfo->partsInfos[editMapPartsNo].cells[i2] = 0;
        for (;;)
        {
            int letter = int8_t(*Pointer<uint8_t>(address + count));
            if (!letter)
                break;
            loopTurned();
            int partsInfos = int8_t(letter);
            bool c = true;
            if (partsInfos >= 48 && partsInfos < 58)
                partsInfos -= 48;
            else if (partsInfos == 120)
                partsInfos = 128;
            else if (partsInfos == 100)
                partsInfos = 129;
            else
                c = false;
            if (c)
            {
                editMapInfo->partsInfos[editMapPartsNo].cells[i] = partsInfos;
                i++;
            }
            if (i >= int(editMapInfo->partsInfos[editMapPartsNo].width * editMapInfo->partsInfos[editMapPartsNo].depth))
                break;
            count++;
        }
        editMapInfo->partsInfos[editMapPartsNo].word48 = *args[3];
        int arg = 4;
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            editMapInfo->partsInfos[editMapPartsNo].words4C[i2] = *args[arg];
            int nameArg = arg + 1;
            arg = nameArg + 1;
            strcpy(AddressOf(editMapInfo, partsInfos[editMapPartsNo].names[i2][0]), args[nameArg]);
        }
    }

    // void CommandROAD_PARTS(void **args): road part args[0], kinds 1, 1.
    DC_FUNCTION(0x176080, "CommandROAD_PARTS__FPPv", void, CommandROAD_PARTS, (Pointer<Pointer<int>> args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int part = **args;
        if (part < 0)
            return;
        if (part >= 24)
            return;
        w.editMapPartsNo = part;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        Pointer<uint8_t> bytes = args[1].as<uint8_t>();
        if (!*bytes)
            editMapInfo->parts[part].names[0].first = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, bytes);
            GenMdsName(AddressOf(editMapInfo, parts[part]), text);
        }
        editMapInfo->parts[part].arg240 = *args[2];
        editMapInfo->parts[part].liftY.bits = *args[3];
        editMapInfo->parts[part].kind = 1;
        editMapInfo->parts[part].subKind = 1;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = int(AddressOf(editMapInfo, parts[part]).address);
    }

    // void CommandROAD(void **args): road args[0] (0..5; 0x2D8 bytes at +0x13CB0; the parts number kept), kinds 1, 1.
    DC_FUNCTION(0x176170, "CommandROAD__FPPv", void, CommandROAD, (Pointer<Pointer<int>> args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int road = **args;
        if (road < 0)
            return;
        if (road >= 6)
            return;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        Pointer<uint8_t> bytes = args[1].as<uint8_t>();
        if (!*bytes)
            editMapInfo->roads[road].names[0].first = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, bytes);
            GenMdsName(AddressOf(editMapInfo, roads[road]), text);
        }
        editMapInfo->roads[road].arg240 = *args[2];
        editMapInfo->roads[road].liftY.bits = *args[3];
        editMapInfo->roads[road].kind = 1;
        editMapInfo->roads[road].subKind = 1;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = int(AddressOf(editMapInfo, roads[road]).address);
    }

    // void CommandRIVER_PARTS(void **args): river part args[0], kinds 1, 2.
    DC_FUNCTION(0x176260, "CommandRIVER_PARTS__FPPv", void, CommandRIVER_PARTS, (Pointer<Pointer<int>> args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int part = **args;
        if (part < 0)
            return;
        if (part >= 24)
            return;
        w.editMapPartsNo = part;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        Pointer<uint8_t> bytes = args[1].as<uint8_t>();
        if (!*bytes)
            editMapInfo->parts[part].names[0].first = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, bytes);
            GenMdsName(AddressOf(editMapInfo, parts[part]), text);
        }
        editMapInfo->parts[part].arg240 = *args[2];
        editMapInfo->parts[part].liftY.bits = *args[3];
        editMapInfo->parts[part].kind = 1;
        editMapInfo->parts[part].subKind = 2;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = int(AddressOf(editMapInfo, parts[part]).address);
    }

    // void CommandRIVER(void **args): river args[0] (0..15; 0x2D8 bytes at +0x14DC0): its model, an int, a float,
    // kinds 1 (river 7: 0x15) and 2 (river 6: 3); rivers 0..7 a second file (+0x1C0) and made the current owner.
    DC_FUNCTION(0x176350, "CommandRIVER__FPPv", void, CommandRIVER, (Pointer<Pointer<int>> args))
    {
        Frame<0xc0> frame;
        Pointer<char> text(frame + 0x40);
        World &w = world();
        int river = **args;
        if (river < 0)
            return;
        if (river >= 16)
            return;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        Pointer<uint8_t> bytes = args[1].as<uint8_t>();
        if (!*bytes)
            editMapInfo->rivers[river].names[0].first = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, bytes);
            GenMdsName(AddressOf(editMapInfo, rivers[river]), text);
        }
        editMapInfo->rivers[river].arg240 = *args[2];
        editMapInfo->rivers[river].liftY.bits = *args[3];
        editMapInfo->rivers[river].kind = 1;
        if (river == 7)
            editMapInfo->rivers[river].kind = 21;
        editMapInfo->rivers[river].subKind = 2;
        if (river == 6)
            editMapInfo->rivers[river].subKind = 3;
        if (river + 8 >= 16)
            return;
        if (!*args[4].as<uint8_t>())
            editMapInfo->rivers[river].names[7].first = 0;
        else
            sprintf(AddressOf(editMapInfo, rivers[river].names[7]), kPathFormat, g_CurrentDir_2, args[4].as<uint8_t>());
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = int(AddressOf(editMapInfo, rivers[river]).address);
    }

    // void CommandBRIDGE_PARTS(void **args): bridge part args[0], kinds 1, 3.
    DC_FUNCTION(0x1764b0, "CommandBRIDGE_PARTS__FPPv", void, CommandBRIDGE_PARTS, (Pointer<Pointer<int>> args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int part = **args;
        if (part < 0)
            return;
        if (part >= 24)
            return;
        w.editMapPartsNo = part;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        Pointer<uint8_t> bytes = args[1].as<uint8_t>();
        if (!*bytes)
            editMapInfo->parts[part].names[0].first = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, bytes);
            GenMdsName(AddressOf(editMapInfo, parts[part]), text);
        }
        editMapInfo->parts[part].arg240 = *args[2];
        editMapInfo->parts[part].liftY.bits = *args[3];
        editMapInfo->parts[part].kind = 1;
        editMapInfo->parts[part].subKind = 3;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = int(AddressOf(editMapInfo, parts[part]).address);
    }

    // void CommandLAKE_PARTS(void **args): lake part args[0] with its second file (+0x1C0), kinds 1, 4.
    DC_FUNCTION(0x1765a0, "CommandLAKE_PARTS__FPPv", void, CommandLAKE_PARTS, (Pointer<Pointer<int>> args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int part = **args;
        if (part < 0)
            return;
        if (part >= 24)
            return;
        w.editMapPartsNo = part;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        Pointer<uint8_t> bytes = args[1].as<uint8_t>();
        if (!*bytes)
            editMapInfo->parts[part].names[0].first = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, bytes);
            GenMdsName(AddressOf(editMapInfo, parts[part]), text);
            sprintf(AddressOf(editMapInfo, parts[part].names[7]), kPathFormat, g_CurrentDir_2, args[4]);
        }
        editMapInfo->parts[part].arg240 = *args[2];
        editMapInfo->parts[part].liftY.bits = *args[3];
        editMapInfo->parts[part].kind = 1;
        editMapInfo->parts[part].subKind = 4;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = int(AddressOf(editMapInfo, parts[part]).address);
    }

    // void CommandON_RIVER_PARTS(void **args): on-river part args[0] with its second file, kinds 1, 5.
    DC_FUNCTION(0x1766b0, "CommandON_RIVER_PARTS__FPPv", void, CommandON_RIVER_PARTS, (Pointer<Pointer<int>> args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int part = **args;
        if (part < 0)
            return;
        if (part >= 24)
            return;
        w.editMapPartsNo = part;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        Pointer<uint8_t> bytes = args[1].as<uint8_t>();
        if (!*bytes)
            editMapInfo->parts[part].names[0].first = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, bytes);
            GenMdsName(AddressOf(editMapInfo, parts[part]), text);
            sprintf(AddressOf(editMapInfo, parts[part].names[7]), kPathFormat, g_CurrentDir_2, args[4]);
        }
        editMapInfo->parts[part].arg240 = *args[2];
        editMapInfo->parts[part].liftY.bits = *args[3];
        editMapInfo->parts[part].kind = 1;
        editMapInfo->parts[part].subKind = 5;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = int(AddressOf(editMapInfo, parts[part]).address);
    }

    // void CommandOBJ_ANIME(void **args): the next of 128 object animations (144 bytes at +0x1A260; "obj_anime
    // over!!!" past them): its kind (0..3, else nothing more), an int, its name, three vectors; its number put in the
    // current owner's first free slot (sky +0x98, model or part +0x268; 8 halves), then counted.
    DC_FUNCTION(0x1767c0, "CommandOBJ_ANIME__FPPv", void, CommandOBJ_ANIME, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        static constexpr uint32_t kTo[] = {32, 36, 40, 64, 68, 72, 48, 52, 56};
        int editMapObjAnimes = w.editMapObjAnimes;
        if (w.editMapObjAnimes >= 128)
        {
            printf("obj_anime over!!!\n");
            return;
        }
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        int type = **args;
        editMapInfo->objAnimes[editMapObjAnimes].type = type;
        if (type < 0)
            return;
        if (type >= 4)
            return;
        editMapInfo->objAnimes[editMapObjAnimes].mode = *args[1];
        strcpy(AddressOf(editMapInfo, objAnimes[editMapObjAnimes]), args[2]);
        for (uint32_t field = 0; field < 9; field++)
            *Pointer<uint32_t>(editMapInfo.address + editMapObjAnimes * 144 + 0x1a260 + kTo[int(field)]) = *args[int(field) + 3];
        int editMapSky = w.editMapSky;
        Pointer<uint16_t> words;
        if (editMapSky)
            words = Pointer<uint16_t>(editMapSky + 152);
        if (w.editMapModel)
            words = Pointer<uint16_t>(w.editMapModel + 616);
        if (w.editMapPart)
            words = Pointer<uint16_t>(w.editMapPart + 616);
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                w.editMapObjAnimes++;
                return;
            }
            loopTurned();
            if (int16_t(words[i]) <= 0)
                break;
            i++;
        }
        words[i] = w.editMapObjAnimes;
        w.editMapObjAnimes++;
    }

    // void CommandENTRANCE(void **args): an entrance (144 bytes at +0x23260; "event over!!!" past 256) into the slot
    // before the count's: kind 1, the last map jump's name and target, its side ('L' / 'l' -1, 'R' / 'r' 1, else 0),
    // three vectors (point, turn, size: + 0x50, + 0x70, + 0x60); unless a sky is the current owner, its number put in
    // the model's or part's first free slot (+0x2C8) and the count back up.
    DC_FUNCTION(0x1769b0, "CommandENTRANCE__FPPv", void, CommandENTRANCE, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        static constexpr uint32_t kTo[] = {80, 84, 88, 112, 116, 120, 96, 100, 104};
        if (w.editMapEntrances >= 256)
        {
            printf("event over!!!\n");
            return;
        }
        w.editMapEntrances--;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        int editMapEntrances = w.editMapEntrances;
        editMapInfo->eventPoints[editMapEntrances].kind = 1;
        Pointer<uint8_t> bytes = args->as<uint8_t>();
        strcpy(AddressOf(editMapInfo, eventPoints[editMapEntrances].name), mapjump_name);
        editMapInfo->eventPoints[editMapEntrances].target = w.editMapJumpTarget;
        editMapInfo->eventPoints[editMapEntrances].side = 0;
        uint64_t direction = uint64_t(int8_t(*bytes));
        if (direction != 76 && direction != 108)
        {
            if (direction == 82 || direction == 114)
                editMapInfo->eventPoints[editMapEntrances].side = 1;
        }
        else
            editMapInfo->eventPoints[editMapEntrances].side = -1;
        for (uint32_t field = 0; field < 9; field++)
            *Pointer<uint32_t>(editMapInfo.address + editMapEntrances * 144 + 0x23260 + kTo[int(field)]) = *args[int(field) + 1];
        if (w.editMapSky)
            return;
        int editMapModel = w.editMapModel;
        Pointer<uint16_t> words;
        if (editMapModel)
            words = Pointer<uint16_t>(editMapModel + 712);
        if (w.editMapPart)
            words = Pointer<uint16_t>(w.editMapPart + 712);
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                w.editMapEntrances++;
                return;
            }
            loopTurned();
            if (int16_t(words[i]) <= 0)
                break;
            i++;
        }
        words[i] = w.editMapEntrances;
        w.editMapEntrances++;
    }

    // void CommandMAPJUMP(void **args): the map jump's target (args[0]) and name (args[1], at 0x1D19B30) noted; an
    // entrance for it at the count (kind 1, the name and target, 10.0 its size), its number in the model's or part's
    // first free slot, counted.
    DC_FUNCTION(0x176bb0, "CommandMAPJUMP__FPPv", void, CommandMAPJUMP, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.editMapJumpTarget = **args;
        strcpy(mapjump_name, args[1]);
        int editMapEntrances = w.editMapEntrances;
        if (w.editMapEntrances >= 256)
        {
            printf("event over!!!\n");
            return;
        }
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        editMapInfo->eventPoints[editMapEntrances].kind = 1;
        strcpy(AddressOf(editMapInfo, eventPoints[editMapEntrances].name), mapjump_name);
        editMapInfo->eventPoints[editMapEntrances].target = w.editMapJumpTarget;
        editMapInfo->eventPoints[editMapEntrances].side = 0;
        editMapInfo->eventPoints[editMapEntrances].size.x = 10.0f;
        editMapInfo->eventPoints[editMapEntrances].size.y = 10.0f;
        editMapInfo->eventPoints[editMapEntrances].size.z = 10.0f;
        int editMapModel = w.editMapModel;
        Pointer<uint16_t> words;
        if (editMapModel)
            words = Pointer<uint16_t>(editMapModel + 712);
        if (w.editMapPart)
            words = Pointer<uint16_t>(w.editMapPart + 712);
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                w.editMapEntrances++;
                return;
            }
            loopTurned();
            if (int16_t(words[i]) <= 0)
                break;
            i++;
        }
        words[i] = w.editMapEntrances;
        w.editMapEntrances++;
    }

    // void CommandPEOPLE(void **args): the next of 16 people (144 bytes at +0x18400): its number, name, four ints, a
    // float, its place (w 1.0), 0, a float, 0.
    DC_FUNCTION(0x176cf0, "CommandPEOPLE__FPPv", void, CommandPEOPLE, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int people = 0;
        int editMapPeople = w.editMapPeople;
        if (w.editMapPeople >= 16)
            return;
        Pointer<VillagerInfo> villagerInfo = AddressOf(w.editMapInfo, villagers[editMapPeople]);
        villagerInfo->number = editMapPeople;
        people = args->address;
        editMapPeople = villagerInfo.address;
        strcpy(editMapPeople, people);
        villagerInfo->partsNo = *args[1];
        villagerInfo->partsEntry = *args[2];
        villagerInfo->word50 = *args[3];
        villagerInfo->walks = *args[4];
        villagerInfo->walkSpeed.bits = *args[5];
        villagerInfo->pos.x.bits = *args[6];
        villagerInfo->pos.y.bits = *args[7];
        villagerInfo->pos.z.bits = *args[8];
        villagerInfo->pos.w = 1.0f;
        villagerInfo->rot.x = 0.0f;
        villagerInfo->rot.y.bits = *args[9];
        villagerInfo->rot.z = 0.0f;
        w.editMapPeople++;
    }

    // void CommandTIME_TABLE_NO(void **args): the timetable the next TIME_TABLEs fill (0..6, else 0).
    DC_FUNCTION(0x176df0, "CommandTIME_TABLE_NO__FPPv", void, CommandTIME_TABLE_NO, (Pointer<Pointer<int>> args))
    {
        int editMapTimeTable = **args;
        if (editMapTimeTable < 0)
            editMapTimeTable = 0;
        else if (editMapTimeTable >= 7)
            editMapTimeTable = 0;
        world().editMapTimeTable = editMapTimeTable;
    }

    // void CommandTIME_TABLE(void **args): entry args[0] of the timetable (64 bytes; 768 a table, from +0x18D00):
    // its 16 words -1, then args 1..6.
    DC_FUNCTION(0x176e20, "CommandTIME_TABLE__FPPv", void, CommandTIME_TABLE, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int hour = **args;
        if (hour < 0)
            return;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        int editMapTimeTable = w.editMapTimeTable;
        for (int i = 0; turn(i < 16); i++)
            editMapInfo->timeTables[editMapTimeTable * 192 + hour * 16 + i] = -1;
        for (int i = 0; turn(i < 6); i++)
            editMapInfo->timeTables[editMapTimeTable * 192 + hour * 16 + i] = *args[i + 1];
    }

    // void CommandTIME_STOP(void **args): the info's time stopped (+0x40).
    DC_FUNCTION(0x176ed0, "CommandTIME_STOP__FPPv", void, CommandTIME_STOP, (Pointer<Pointer<int>> args))
    {
        world().editMapInfo->timeStop = 1;
    }

    // void CommandSKY_FOLLOW(void **args): the sky's three follow flags (+0x1BE0).
    DC_FUNCTION(0x176ef0, "CommandSKY_FOLLOW__FPPv", void, CommandSKY_FOLLOW, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.editMapInfo->skyFollow[0] = **args;
        w.editMapInfo->skyFollow[1] = *args[1];
        w.editMapInfo->skyFollow[2] = *args[2];
    }

    // void CommandSHADOW_LEVEL(void **args): the shadow's level (+0x183F4), two floats (+0x183EC) and two ints
    // (+0x183F8).
    DC_FUNCTION(0x176f30, "CommandSHADOW_LEVEL__FPPv", void, CommandSHADOW_LEVEL, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.editMapInfo->shadowLevel = **args;
        w.editMapInfo->shadowNear.bits = *args[1];
        w.editMapInfo->shadowFar.bits = *args[2];
        w.editMapInfo->shadowAlphaNear = *args[3];
        w.editMapInfo->shadowAlphaFar = *args[4];
    }

    // void CommandEDITAREA_RECT(void **args): the next of 8 edit area boxes (32 bytes at +0x182D0): VectorMaxMin of
    // its two corners (args 3..5 and 0..2).
    DC_FUNCTION(0x176fb0, "CommandEDITAREA_RECT__FPPv", void, CommandEDITAREA_RECT, (Pointer<Pointer<int>> args))
    {
        Frame<0x30> frame;
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        World &w = world();
        if (w.editMapAreaRects >= 8)
            return;
        Pointer<EditAreaRect> editAreaRect = AddressOf(w.editMapInfo, areaRects[w.editMapAreaRects]);
        w.editMapAreaRects++;
        uint32_t field = 0;
        for (;;)
        {
            if (field >= 6)
            {
                VectorMaxMin(editAreaRect, AddressOf(editAreaRect, min), vector, vector2);
                return;
            }
            *Pointer<uint32_t>(values.address + (field < 3 ? 4 * field + 32 : 4 * (field - 3) + 16)) = *args[int(field)];
            field++;
        }
    }

    // void CommandBGM_NO(void **args): the map's tune (+0x48), printed.
    DC_FUNCTION(0x177060, "CommandBGM_NO__FPPv", void, CommandBGM_NO, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.editMapInfo->bgmNo = **args;
        printf("bgm = %d\n", w.editMapInfo->bgmNo);
    }

    // void CommandSOUND_SET(void **args): the map's sound set (+0x4C), printed.
    DC_FUNCTION(0x1770a0, "CommandSOUND_SET__FPPv", void, CommandSOUND_SET, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        w.editMapInfo->soundSet = **args;
        printf("sound set = %d\n", w.editMapInfo->soundSet);
    }

    // void CommandREVERBE(void **args): the two reverbs: each a name looked up (strcasecmp) in the 11 names at
    // 0x269320 (else 0) with its depth; kept (+0x50 / +0x58, +0x54 / +0x5C) and printed.
    DC_FUNCTION(0x1770e0, "CommandREVERBE__FPPv", void, CommandREVERBE2, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        uint32_t core = 0;
        int reverbIndex = 0;
        int reverbName = args->address;
        for (;;)
        {
            Pointer<uint8_t> bytes(rev[reverbIndex]);
            if (*bytes)
            {
                loopTurned();
                if (strcasecmp(bytes, reverbName))
                {
                    reverbIndex++;
                    continue;
                }
            }
            if (reverbIndex >= 11)
                reverbIndex = 0;
            w.editMapInfo->reverbIndex[int(core)] = reverbIndex;
            w.editMapInfo->reverbDepth[int(core)] = *args[core * 2 + 1];
            if (core)
            {
                printf("rev0 = %s %d\n", rev[int(w.editMapInfo->reverbIndex[0])], w.editMapInfo->reverbDepth[0]);
                printf("rev1 = %s %d\n", rev[int(w.editMapInfo->reverbIndex[1])], w.editMapInfo->reverbDepth[1]);
                return;
            }
            core = 1;
            reverbIndex = 0;
            reverbName = args[2].address;
        }
    }

    // void CommandMOTION_PARTS(void **args): the next of 4 motion parts (100 bytes at +0x17B40): its name and six
    // floats.
    DC_FUNCTION(0x177260, "CommandMOTION_PARTS__FPPv", void, CommandMOTION_PARTS, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int editMapMotionParts = w.editMapMotionParts;
        if (w.editMapMotionParts >= 4)
            return;
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        w.editMapMotionParts = editMapMotionParts + 1;
        strcpy(AddressOf(editMapInfo, motionParts[editMapMotionParts]), *args);
        uint32_t axis = 0;
        for (;;)
        {
            if (axis >= 6)
                return;
            editMapInfo->motionParts[editMapMotionParts].pos[int(axis)].bits = *args[int(axis) + 1];
            axis++;
        }
    }

    // void CommandPEOPLE2(void **args): the next person, the talking kind: its name, -1 -1, two ints, a float, its
    // place 0 (w 1.0), no talk event (-1, 0); made the talker TALK_EVENT / TALK_ROT / TALK_DIR set.
    DC_FUNCTION(0x177330, "CommandPEOPLE2__FPPv", void, CommandPEOPLE23, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int people = 0;
        int editMapPeople = w.editMapPeople;
        if (w.editMapPeople >= 16)
            return;
        Pointer<VillagerInfo> editMapTalker = AddressOf(w.editMapInfo, villagers[editMapPeople]);
        editMapTalker->number = editMapPeople;
        people = args->address;
        editMapPeople = editMapTalker.address;
        strcpy(editMapPeople, people);
        editMapTalker->partsNo = -1;
        editMapTalker->partsEntry = -1;
        editMapTalker->word50 = *args[1];
        editMapTalker->walks = *args[2];
        editMapTalker->walkSpeed.bits = *args[3];
        editMapTalker->pos.x = 0.0f;
        editMapTalker->pos.y = 0.0f;
        editMapTalker->pos.z = 0.0f;
        editMapTalker->pos.w = 1.0f;
        editMapTalker->rot.x = 0.0f;
        editMapTalker->rot.y = 0.0f;
        editMapTalker->rot.z = 0.0f;
        editMapTalker->talkEvent = -1;
        editMapTalker->talkEventOn = 0;
        w.editMapTalker = editMapTalker;
        w.editMapPeople++;
    }

    // void CommandSE_AMBIENT_OFF(void **args): the map's ambient sound off (+0x44).
    DC_FUNCTION(0x177410, "CommandSE_AMBIENT_OFF__FPPv", void, CommandSE_AMBIENT_OFF, (Pointer<Pointer<int>> args))
    {
        world().editMapInfo->ambientOff = 1;
    }

    // void CommandWIND(void **args): the wind (four floats at +0x60).
    DC_FUNCTION(0x177430, "CommandWIND__FPPv", void, CommandWIND, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        uint32_t axis = 0;
        for (;;)
        {
            if (axis >= 4)
                return;
            *Pointer<uint32_t>(w.editMapInfo.address + 96 + 4 * axis) = *args[int(axis)];
            axis++;
        }
    }

    // void CommandTALK_EVENT(void **args): the talker's event (+0x60) and its argument (+0x64).
    DC_FUNCTION(0x177480, "CommandTALK_EVENT__FPPv", void, CommandTALK_EVENT, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        if (!w.editMapTalker)
            return;
        w.editMapTalker->talkEvent = **args;
        w.editMapTalker->talkEventOn = *args[1];
    }

    // void CommandCHARA_AMBIENT(void **args): character light args[0] (1..4)'s ambient colour (+0x9A0 + 16 each;
    // alpha 0).
    DC_FUNCTION(0x1774b0, "CommandCHARA_AMBIENT__FPPv", void, CommandCHARA_AMBIENT, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int number = **args - 1;
        if (number < 0)
            return;
        Pointer<int> words(number < 4);
        if (!words)
            return;
        uint32_t channel = 0;
        for (;;)
        {
            if (channel >= 3)
            {
                words[619] = 0;
                return;
            }
            words = Pointer<int>((number << 4) + w.editMapInfo.address);
            words[int(channel) + 616] = *args[int(channel) + 1];
            channel++;
        }
    }

    // void CommandTALK_ROT(void **args): the talker's turn (+0x68).
    DC_FUNCTION(0x177530, "CommandTALK_ROT__FPPv", void, CommandTALK_ROT, (Pointer<Pointer<int>> args))
    {
        Pointer<VillagerInfo> editMapTalker = world().editMapTalker;
        if (!editMapTalker)
            return;
        editMapTalker->talkRot = **args;
    }

    // void CommandTALK_DIR(void **args): the talker's direction (+0x6C).
    DC_FUNCTION(0x177550, "CommandTALK_DIR__FPPv", void, CommandTALK_DIR, (Pointer<Pointer<int>> args))
    {
        Pointer<VillagerInfo> editMapTalker = world().editMapTalker;
        if (!editMapTalker)
            return;
        editMapTalker->talkDir = **args;
    }

    // void CommandPEOPLE_LIST(void **args): the 15 people slots (+0x1A200) from args 0..14.
    DC_FUNCTION(0x177570, "CommandPEOPLE_LIST__FPPv", void, CommandPEOPLE_LIST, (Pointer<Pointer<int>> args))
    {
        for (int i = 0; turn(i < 15); i++)
            world().editMapInfo->peopleList[i] = *args[i];
    }

    // CommandCD(void **): it calls strcpy.
    DC_FUNCTION(0x1741a0, "CommandCD__FPPv", int, CommandCD, (Pointer<Pointer<int>> args))
    {
        return strcpy(g_CurrentDir_2, *args);
    }

    // CommandFIRE(void **): a leaf (no calls).
    DC_FUNCTION(0x176970, "CommandFIRE__FPPv", void, CommandFIRE, (Pointer<Pointer<int>> unused))
    {
    }

    // CommandFLAME(void **): a leaf (no calls).
    DC_FUNCTION(0x176980, "CommandFLAME__FPPv", void, CommandFLAME, (Pointer<Pointer<int>> unused))
    {
    }

    // ConvertTime(float): a leaf (no calls).
    DC_FUNCTION(0x1740f0, "ConvertTime__Ff", Float, ConvertTime, (Float hourFrom))
    {
        Float hours = hourFrom - 10.0f;
        if (hours < 0.0f)
            hours += 24.0f;
        return hours / 2.0f;
    }

    // InvertTime(float): a leaf (no calls).
    DC_FUNCTION(0x174150, "InvertTime__Ff", Float, InvertTime, (Float editNowTime))
    {
        Float result = editNowTime * 2.0f + 10.0f;
        if (result <= 24.0f)
            return result;
        return result - 24.0f;
    }

    // test(void **): a leaf (no calls).
    DC_FUNCTION(0x1741d0, "test__FPPv", int, test, (Pointer<Pointer<int>> args))
    {
        return **args;
    }

    // CommandGRD_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175100, "CommandGRD_IMG__FPPv", void, CommandGRD_IMG, (Pointer<Pointer<int>> args))
    {
        CommandIMGSub(1, *args[1], *args);
    }

    // CommandBLD_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175130, "CommandBLD_IMG__FPPv", void, CommandBLD_IMG, (Pointer<Pointer<int>> args))
    {
        CommandIMGSub(2, *args[1], *args);
    }

    // CommandSKY_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175160, "CommandSKY_IMG__FPPv", void, CommandSKY_IMG, (Pointer<Pointer<int>> args))
    {
        int number = **args - 1;
        if (number < 0)
            return;
        if (number >= 4)
            return;
        CommandIMGSub(number + 3, *args[2], args[1]);
    }

    // CommandSUN_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x1751c0, "CommandSUN_IMG__FPPv", void, CommandSUN_IMG, (Pointer<Pointer<int>> args))
    {
        CommandIMGSub(7, *args[1], *args);
    }

    // CommandWATER_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x1751f0, "CommandWATER_IMG__FPPv", void, CommandWATER_IMG, (Pointer<Pointer<int>> args))
    {
        CommandIMGSub(21, *args[1], *args);
    }

    // CommandFIRE_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175220, "CommandFIRE_IMG__FPPv", void, CommandFIRE_IMG, (Pointer<Pointer<int>> args))
    {
        CommandIMGSub(24, *args[1], *args);
    }

    // CommandFLER_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175250, "CommandFLER_IMG__FPPv", void, CommandFLER_IMG, (Pointer<Pointer<int>> args))
    {
        CommandIMGSub(23, *args[1], *args);
    }

    // CommandIMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175280, "CommandIMG__FPPv", void, CommandIMG2, (Pointer<Pointer<int>> args))
    {
        int a = *args[2];
        CommandIMGSub(a, a, args[1]);
    }

    // GenMdsName(MAP_PARTS_INFO *, char *): it calls strlen, sprintf.
    DC_FUNCTION(0x175b00, "GenMdsName__FP14MAP_PARTS_INFOPc", int, GenMdsName, (Pointer<MapPartsInfo> mapPartsInfo, Pointer<char> source))
    {
        int length = strlen(source);
        if (source[length - 3] != 112 || source[length - 2] != 116 || source[length - 1] != 115)
        {
            sprintf(mapPartsInfo, "%s0.mds", source);
            sprintf(AddressOf(mapPartsInfo, names[1]), "%s1.mds", source);
            sprintf(AddressOf(mapPartsInfo, names[2]), "%s2.mds", source);
            sprintf(AddressOf(mapPartsInfo, names[3]), "%sm.mds", source);
            sprintf(AddressOf(mapPartsInfo, names[4]), "%ss.mds", source);
            sprintf(AddressOf(mapPartsInfo, names[5]), "%sa.mds", source);
            sprintf(AddressOf(mapPartsInfo, names[6]), "%sk.mds", source);
            return sprintf(AddressOf(mapPartsInfo, names[7]), 0x29a390);
        }
        Pointer<char> text = source;
        for (;;)
        {
            int letter = *text;
            if (!letter)
                return sprintf(mapPartsInfo, "%s", source);
            loopTurned();
            if (int8_t(letter) == 46)
                *text = 0;
            text++;
        }
    }

    // CommandBRIGHT(void **): a leaf (no calls).
    DC_FUNCTION(0x176990, "CommandBRIGHT__FPPv", void, CommandBRIGHT, (Pointer<Pointer<int>> unused))
    {
    }

    // CommandOBJECT_TIMER(void **): a leaf (no calls).
    DC_FUNCTION(0x1769a0, "CommandOBJECT_TIMER__FPPv", void, CommandOBJECT_TIMER, (Pointer<Pointer<int>> unused))
    {
    }
}
