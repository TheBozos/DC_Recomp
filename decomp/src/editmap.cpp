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
        for (int i = 0; turn(i < 128); i++)
            w.editMapInfo->objAnimes[i].type = -1;
        w.editMapInfo->partsEffects[0].kind = 0;
        for (int i = 0; turn(i < 64); i++)
            w.editMapInfo->partsEffects[i].kind = 0;
        w.editMapInfo->modelEffects[0].kind = 0;
        for (int i = 0; turn(i < 64); i++)
            w.editMapInfo->modelEffects[i].kind = 0;
        w.editMapInfo->objTimers[0].name = 0;
        for (int i = 0; turn(i < 128); i++)
            w.editMapInfo->objTimers[i].name = 0;
        w.editMapInfo->eventPoints[0].kind = 0;
        for (int i = 0; turn(i < 256); i++)
            w.editMapInfo->eventPoints[i].kind = 0;
    }

    // int LoadEditMapData(EDIT_MAP_INFO *info, char *file, int map): the scene file loaded into the load buffer
    // (readBuffer; LoadFile2, else the "g" form of its extension's third letter with LoadFile), the info emptied and
    // its defaults set (the scene name "scene.scn", the screen's 320 x 740, 2, 52, 32, the fog and the light's
    // defaults, 16 slots -1), the counters reset; then a ".cfb" file's list run (each tag's handler with its
    // arguments' addresses at sp + 0xFA90), or the text parsed, each tag's handler called and the tag's number and
    // arguments (ints as they are, strings packed in words) written into sp + 0x90 after it; then the ends marked, the
    // counters kept in the info, for maps 0..4 the 16 entrances' names and places from 0x267070, and with no lights
    // of its own the 12 default ones from 0x266FB0. 1.
    DC_FUNCTION(0x174390, "LoadEditMapData__FP13EDIT_MAP_INFOPci", void, LoadEditMapData, (int info, int file, int map2))
    {
        Frame<0x103a0> frame;
        Pointer<FileSize> fileSize(frame + 0x8c);
        Pointer<uint8_t> bytes(frame + 0x90);
        Pointer<uint32_t> values(frame + 0xfa90);
        Pointer<uint8_t> bytes2(frame + 0xfb10);
        Pointer<uint32_t> values2(frame + 0xff34);
        World &w = world();
        static constexpr uint32_t kNames[] = {0x25a0, 0x25e0, 0x2620, 0x2660};
        w.editMapInfo = Pointer<EditMapInfo>(info);
        int i = file;
        for (;;)
        {
            int n = int8_t(*Pointer<uint8_t>(i));
            if (!n)
                break;
            loopTurned();
            if (int8_t(n) == 46)
            {
                i++;
                break;
            }
            i++;
        }
        if (!LoadFile2(file, w.readBuffer, fileSize, 0))
        {
            *Pointer<uint8_t>(i + 2) = 103;
            LoadFile(file, w.readBuffer, fileSize);
        }
        int readBuffer = w.readBuffer;
        int n = bytes.address;
        w.editMapLight = 0;
        editMapDir().firstChar = 0;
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
        mapJumpName().firstChar = 0;
        w.editMapTimeTable = 0;
        w.editMapWaterSurface = 0;
        w.editMapAreaRects = 0;
        w.editMapMotionParts = 0;
        strcpy(w.editMapInfo, 0x29a7c8 /* "scene.scn" */);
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
        for (int i2 = 0; turn(i2 < 16); i2++)
            w.editMapInfo->peopleList[i2] = -1;
        if (!strcmp(i, 0x29a7d8 /* "cfb" */))
        {
            w.editMapCompiled = 1;
            int n2 = readBuffer;
            while (turn(n2 - readBuffer < fileSize->size))
            {
                int n3 = *Pointer<uint32_t>(n2);
                int n4 = n2 + 4;
                if (n3 < 0)
                    break;
                int i2 = 0;
                for (;;)
                {
                    int n5 = *Pointer<uint32_t>(n4);
                    n2 = n4 + 4;
                    if (n5 < 0)
                        break;
                    values[i2] = n2;
                    i2++;
                    if (n5)
                    {
                        n4 = n2 + 4;
                        loopTurned();
                    }
                    else
                    {
                        n4 = n2 + ((uint32_t(strlen(n2) + 4) >> 2) << 2);
                        loopTurned();
                    }
                }
                callAt<void>(CommandExe_4[n3], values);
            }
        }
        else
        {
            CScriptInterpreter_construct(bytes2);
            CScriptInterpreter_SetScript(bytes2, readBuffer, fileSize->size);
            CScriptInterpreter_SetTAG(bytes2, Command_5, 61);
            CScriptInterpreter_SetFunction(bytes2, func_table, 1);
            do
            {
                int nextTAG = CScriptInterpreter_GetNextTAG(bytes2);
                if (nextTAG < 0)
                    break;
                callAt<void>(CommandExe_4[nextTAG], values2);
                *Pointer<uint32_t>(n) = nextTAG;
                int n2 = n + 4;
                int n3 = nextTAG * 5;
                int i2 = (Command_5 + (n3 * 20 + 4)).address;
                int i3 = 0;
                do
                {
                    int n4 = *Pointer<uint32_t>(i2);
                    i2 += 4;
                    if (n4 < 0)
                        break;
                    *Pointer<uint32_t>(n2) = n4;
                    int n5 = n2 + 4;
                    if (!n4)
                    {
                        int n6 = ((strlen(values2[i3]) + 4) >> 2) << 2;
                        memset(n5, 0, n6);
                        strcpy(n5, values2[i3]);
                        n2 = n5 + n6;
                    }
                    else
                    {
                        *Pointer<uint32_t>(n5) = *Pointer<uint32_t>(values2[i3]);
                        n2 = n5 + 4;
                    }
                    i3++;
                } while (turn(true));
                *Pointer<uint32_t>(n2) = -1;
                n = n2 + 4;
            } while (turn(true));
            *Pointer<uint32_t>(n) = -1;
        }
        w.editMapInfo->images[w.editMapImages].name = 0;
        w.editMapInfo->images[w.editMapImages].value40 = -1;
        // The last model's four name bytes, its index x 0x2D8 (mult, mult1, mult, mult).
        for (int i2 = 0; i2 < 4; i2++)
        {
            int editMapInfo = w.editMapInfo.address;
            int editMapModels = w.editMapModels;
            uint64_t n2 = uint64_t(editMapModels * 728);
            *Pointer<uint8_t>(int(n2) + editMapInfo + kNames[i2]) = 0;
        }
        w.editMapInfo->objAnimeCount = w.editMapObjAnimes;
        w.editMapInfo->countB = w.editMapCountB;
        w.editMapInfo->countC = w.editMapCountC;
        w.editMapInfo->objTimerCount = w.editMapCountD;
        w.editMapInfo->eventPointCount = w.editMapEntrances;
        if (map2 >= 0 && map2 < 5)
        {
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                Pointer<VillagerInfo> villagerInfo = AddressOf(w.editMapInfo, villagers[i2]);
                strcpy(villagerInfo, EditCharaData[i2 + map2 * 20].name);
                villagerInfo->number = i2;
                villagerInfo->partsNo = EditCharaData[i2 + map2 * 20].partsNo;
                villagerInfo->partsEntry = EditCharaData[i2 + map2 * 20].partsEntry;
                villagerInfo->waitCompEvent = EditCharaData[i2 + map2 * 20].waitCompEvent;
            }
        }
        if (!w.editMapInfo->timeStop)
        {
            for (int i2 = 0; turn(i2 < 12); i2++)
            {
                for (uint32_t n2 = 0; n2 < 3; n2++)
                    *Pointer<uint32_t>(i2 * 64 + w.editMapInfo.address + 304 + 16 * n2) = *Pointer<uint32_t>(4 * n2 + def_light.address + i2 * 16);
            }
        }
        Pointer<EditMapInfo> editMapInfo = w.editMapInfo;
        if (editMapInfo->soundSet >= 0)
            return;
        editMapInfo->ambientOff = 1;
    }

    // The handlers. Each gets the list of its arguments' addresses (a0): an int or float argument is the word at its
    // address, a string argument the address itself. The "current owner" (editMapSky / editMapModel / editMapPart) is
    // the last sky or sun, model or part a command made: OBJ_ANIME, ENTRANCE and MAPJUMP note their number in its
    // eight slots.

    // void CommandSCN(void **args): the scene's name, copied to the info's head.
    DC_FUNCTION(0x174ae0, "CommandSCN__FPPv", void, CommandSCN, (Pointer<InfoArgs> args))
    {
        strcpy(world().editMapInfo, args->args[0]);
    }

    // void CommandLIGHT_NO(void **args): the light the next commands set, 1..12 (kept 0..11).
    DC_FUNCTION(0x174b10, "CommandLIGHT_NO__FPPv", void, CommandLIGHT_NO, (int args))
    {
        World &w = world();
        w.editMapLight = *Pointer<uint32_t>(*Pointer<uint32_t>(args)) - 1;
        if (w.editMapLight < 0)
            w.editMapLight = 0;
        if (w.editMapLight < 12)
            return;
        w.editMapLight = 11;
    }

    // void CommandAMBIENT(void **args): the light's ambient colour (+0x70).
    DC_FUNCTION(0x174b60, "CommandAMBIENT__FPPv", void, CommandAMBIENT, (int args))
    {
        World &w = world();
        uint32_t n = (w.editMapLight << 4) + w.editMapInfo.address;
        *Pointer<uint32_t>(n + 112) = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        *Pointer<uint32_t>(n + 116) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        *Pointer<uint32_t>(n + 120) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n + 124) = 0x43000000;
    }

    // void CommandLIGHT_C(void **args): the light's direction (x, y, z normalized; args 0..2) and colour (args 3..5)
    // for its lamp args[6] (1..4): the direction's parts at +0x130 + 0x10 each, the colour at +0x430, 128 its alpha.
    DC_FUNCTION(0x174be0, "CommandLIGHT_C__FPPv", void, CommandLIGHT_C, (Pointer<InfoArgs> args))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x60);
        World &w = world();
        int n = *Pointer<uint32_t>(args->args[6]);
        vector->x.bits = *Pointer<uint32_t>(args->args[0]);
        vector->y.bits = *Pointer<uint32_t>(args->args[1]);
        vector->z.bits = *Pointer<uint32_t>(args->args[2]);
        vector->w = 0.0f;
        sceVu0Normalize(vector, vector);
        uint32_t n2 = (w.editMapLight << 6) + w.editMapInfo.address;
        Pointer<EditMapInfo>(n2)->lampDirs[n - 1] = vector->x.bits;
        Pointer<EditMapInfo>(n2)->lampDirs[n + 3] = vector->y.bits;
        Pointer<EditMapInfo>(n2)->lampDirs[n + 7] = vector->z.bits;
        Pointer<EditMapInfo>(n2)->lampDirs[n + 11] = vector->w.bits;
        uint32_t n3 = 0;
        for (;;)
        {
            if (n3 >= 3)
            {
                Pointer<EditMapInfo>(n2)->lampColors[(n - 1) * 4 + 3] = Float(128.0f).bits;
                return;
            }
            Pointer<EditMapInfo>(n2 + 4 * n3)->lampColors[(n - 1) * 4] = *Pointer<uint32_t>(Pointer<InfoArgs>(args.address + 4 * n3)->args[3]);
            n3++;
        }
    }

    // void CommandFOG(void **args): the light's fog (20 bytes at +0x8B0): near, far, its colour's three bytes, and
    // two floats.
    DC_FUNCTION(0x174d70, "CommandFOG__FPPv", void, CommandFOG, (int args))
    {
        World &w = world();
        w.editMapInfo->fogs[w.editMapLight].nearZ.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        w.editMapInfo->fogs[w.editMapLight].farZ.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        w.editMapInfo->fogs[w.editMapLight].rgb[0] = *Pointer<uint8_t>(*Pointer<uint32_t>(args + 8));
        w.editMapInfo->fogs[w.editMapLight].rgb[1] = *Pointer<uint8_t>(*Pointer<uint32_t>(args + 12));
        w.editMapInfo->fogs[w.editMapLight].rgb[2] = *Pointer<uint8_t>(*Pointer<uint32_t>(args + 16));
        w.editMapInfo->fogs[w.editMapLight].value0C.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 20));
        w.editMapInfo->fogs[w.editMapLight].value10.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 24));
    }

    // void CommandBG_COL(void **args): the light's background colour (+0x730).
    DC_FUNCTION(0x174e80, "CommandBG_COL__FPPv", void, CommandBG_COL, (int args))
    {
        World &w = world();
        uint32_t n = (w.editMapLight << 4) + w.editMapInfo.address;
        *Pointer<uint32_t>(n + 1840) = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        *Pointer<uint32_t>(n + 1844) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        *Pointer<uint32_t>(n + 1848) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n + 1852) = 0x43000000;
    }

    // void CommandBG_COL2(void **args): the light's second background colour (+0x7F0).
    DC_FUNCTION(0x174f00, "CommandBG_COL2__FPPv", void, CommandBG_COL23, (int args))
    {
        World &w = world();
        uint32_t n = (w.editMapLight << 4) + w.editMapInfo.address;
        *Pointer<uint32_t>(n + 2032) = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        *Pointer<uint32_t>(n + 2036) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        *Pointer<uint32_t>(n + 2040) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n + 2044) = 0x43000000;
    }

    // void CommandDOF(void **args): the depth of field (+0x183D0): two times (ConvertTime of args 0 and 1), then an
    // int, two floats and two ints.
    DC_FUNCTION(0x174f80, "CommandDOF__FPPv", void, CommandDOF, (Pointer<InfoArgs> args))
    {
        World &w = world();
        Float convertTime = ConvertTime(asFloat(*Pointer<uint32_t>(args->args[0])));
        w.editMapInfo->dof.word00 = convertTime;
        Float convertTime2 = ConvertTime(asFloat(*Pointer<uint32_t>(args->args[1])));
        w.editMapInfo->dof.word04 = convertTime2;
        w.editMapInfo->dof.level = *Pointer<uint32_t>(args->args[2]);
        w.editMapInfo->dof.rangeNear.bits = *Pointer<uint32_t>(args->args[3]);
        w.editMapInfo->dof.rangeFar.bits = *Pointer<uint32_t>(args->args[4]);
        w.editMapInfo->dof.alpha = *Pointer<uint32_t>(args->args[5]);
        w.editMapInfo->dof.word18 = *Pointer<uint32_t>(args->args[6]);
    }

    // void CommandIMGSub(int a, int b, char *name): the next image (72 bytes at +0x9E0): a and b at +0x40 / +0x44,
    // its file the map's folder + name.
    DC_FUNCTION(0x175060, "CommandIMGSub__FiiPc", void, CommandIMGSub, (int a2, int b, int name2))
    {
        World &w = world();
        int n = w.editMapImages * 72 + w.editMapInfo.address;
        *Pointer<uint32_t>(n + 2592) = a2;
        *Pointer<uint32_t>(n + 2596) = b;
        sprintf(AddressOf(w.editMapInfo, images[w.editMapImages]), kPathFormat, g_CurrentDir_2, name2);
        w.editMapImages++;
    }

    // void CommandSKY(void **args): sky 1..5 (248 bytes each at +0x1BF0) named, made the current owner.
    DC_FUNCTION(0x1752b0, "CommandSKY__FPPv", void, CommandSKY, (int args))
    {
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args)) - 1;
        if (n < 0)
            return;
        if (n >= 5)
            return;
        int n2 = n * 248;
        sprintf(w.editMapInfo.address + n2 + 7152, kPathFormat, g_CurrentDir_2, *Pointer<uint32_t>(args + 4));
        w.editMapSky = w.editMapInfo.address + n2 + 7152;
        w.editMapModel = 0;
        w.editMapPart = nullptr;
    }

    // void CommandSUN(void **args): sun 1..4 (248 bytes each at +0x20C8) named, made the current owner.
    DC_FUNCTION(0x175350, "CommandSUN__FPPv", void, CommandSUN, (int args))
    {
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args)) - 1;
        if (n < 0)
            return;
        if (n >= 4)
            return;
        int n2 = n * 248;
        sprintf(w.editMapInfo.address + n2 + 8392, kPathFormat, g_CurrentDir_2, *Pointer<uint32_t>(args + 4));
        w.editMapSky = w.editMapInfo.address + n2 + 8392;
        w.editMapModel = 0;
        w.editMapPart = nullptr;
    }

    // void CommandGROUND(void **args): the next model (0x2D8 bytes at +0x25A0), kind 1.
    DC_FUNCTION(0x1753f0, "CommandGROUND__FPPv", void, CommandGROUND, (int args))
    {
        World &w = world();
        int n = w.editMapInfo.address + w.editMapModels * 728;
        *Pointer<uint32_t>(n + 10216) = 1;
        for (int i = 0; turn(i < 9); i++)
        {
            int n2 = *Pointer<uint32_t>(args + i * 4);
            if (!*Pointer<uint8_t>(n2))
                *Pointer<uint8_t>(n + 9632 + i * 64) = 0;
            else
                sprintf(n + 9632 + (i << 6), kPathFormat, g_CurrentDir_2, n2);
        }
        for (uint32_t n2 = 0; n2 < 3; n2++)
            *Pointer<uint32_t>(n + 10220 + 4 * n2) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 32 + 4 * n2));
        for (uint32_t n2 = 0; n2 < 3; n2++)
            *Pointer<uint32_t>(n + 10232 + 4 * n2) = (3.1415927f * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(args + 44 + 4 * n2))) / 180.0f).bits;
        w.editMapSky = 0;
        w.editMapModel = n + 9632;
        w.editMapPart = nullptr;
        w.editMapModels++;
    }

    // void CommandBUILD(void **args): the next model, kind 2.
    DC_FUNCTION(0x175540, "CommandBUILD__FPPv", void, CommandBUILD, (int args))
    {
        World &w = world();
        int n = w.editMapInfo.address + w.editMapModels * 728;
        *Pointer<uint32_t>(n + 10216) = 2;
        for (int i = 0; turn(i < 9); i++)
        {
            int n2 = *Pointer<uint32_t>(args + i * 4);
            if (!*Pointer<uint8_t>(n2))
                *Pointer<uint8_t>(n + 9632 + i * 64) = 0;
            else
                sprintf(n + 9632 + (i << 6), kPathFormat, g_CurrentDir_2, n2);
        }
        for (uint32_t n2 = 0; n2 < 3; n2++)
            *Pointer<uint32_t>(n + 10220 + 4 * n2) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 32 + 4 * n2));
        for (uint32_t n2 = 0; n2 < 3; n2++)
            *Pointer<uint32_t>(n + 10232 + 4 * n2) = (3.1415927f * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(args + 44 + 4 * n2))) / 180.0f).bits;
        w.editMapSky = 0;
        w.editMapModel = n + 9632;
        w.editMapPart = nullptr;
        w.editMapModels++;
    }

    // void CommandWATER(void **args): the next model, kind 0x15.
    DC_FUNCTION(0x175690, "CommandWATER__FPPv", void, CommandWATER, (int args))
    {
        World &w = world();
        int n = w.editMapInfo.address + w.editMapModels * 728;
        *Pointer<uint32_t>(n + 10216) = 21;
        for (int i = 0; turn(i < 9); i++)
        {
            int n2 = *Pointer<uint32_t>(args + i * 4);
            if (!*Pointer<uint8_t>(n2))
                *Pointer<uint8_t>(n + 9632 + i * 64) = 0;
            else
                sprintf(n + 9632 + (i << 6), kPathFormat, g_CurrentDir_2, n2);
        }
        for (uint32_t n2 = 0; n2 < 3; n2++)
            *Pointer<uint32_t>(n + 10220 + 4 * n2) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 32 + 4 * n2));
        for (uint32_t n2 = 0; n2 < 3; n2++)
            *Pointer<uint32_t>(n + 10232 + 4 * n2) = (3.1415927f * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(args + 44 + 4 * n2))) / 180.0f).bits;
        w.editMapSky = 0;
        w.editMapModel = n + 9632;
        w.editMapPart = nullptr;
        w.editMapModels++;
    }

    // void CommandWATER_SURFACE(void **args): the next of 8 water surfaces (192 bytes at +0x17CD0): its name, two
    // ints, three vectors (w 1.0), a fourth, six ints; the current parts number noted (+0x18); the last surface kept.
    DC_FUNCTION(0x1757e0, "CommandWATER_SURFACE__FPPv", void, CommandWATER_SURFACE, (Pointer<InfoArgs> args))
    {
        World &w = world();
        int editMapWaterSurfaces = w.editMapWaterSurfaces;
        if (w.editMapWaterSurfaces >= 8)
            return;
        int n = int(AddressOf(w.editMapInfo, waters[editMapWaterSurfaces]).address);
        w.editMapWaterSurfaces = editMapWaterSurfaces + 1;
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
        *Pointer<uint32_t>(n + 24) = w.editMapPartsNo;
        w.editMapWaterSurface = n;
    }

    // void CommandWATER_SHAKE(void **args): the last surface's first free shake (16 bytes from +0x80; free when its
    // two floats are 0): two ints as floats, then args 3 and 2.
    DC_FUNCTION(0x175970, "CommandWATER_SHAKE__FPPv", void, CommandWATER_SHAKE, (int args))
    {
        static constexpr uint32_t kFrom[] = {0, 4, 12, 8};
        int editMapWaterSurface = world().editMapWaterSurface;
        if (!editMapWaterSurface)
            return;
        int i = 0;
        do
        {
            bool c = 0.0f == asFloat(*Pointer<uint32_t>(i * 16 + editMapWaterSurface + 140));
            if (c)
                c = 0.0f == asFloat(*Pointer<uint32_t>(i * 16 + editMapWaterSurface + 136));
            if (c)
                break;
            i++;
        } while (turn(true));
        uint32_t n = 0;
        for (;;)
        {
            if (n >= 4)
                return;
            Float f2 = asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(args + kFrom[int(n)])));
            if (n < 2)
                f2 = Float(int(f2.bits));
            *Pointer<uint32_t>(i * 16 + editMapWaterSurface + 128 + 4 * n) = f2.bits;
            n++;
        }
    }

    // void CommandEDITAREA(void **args): edit area args[0] (92 bytes at +0xDBA0): its file, two ints and five
    // floats.
    DC_FUNCTION(0x175a10, "CommandEDITAREA__FPPv", void, CommandEDITAREA, (int args))
    {
        int n = int(AddressOf(world().editMapInfo, areas[int(*Pointer<uint32_t>(*Pointer<uint32_t>(args)))]).address);
        int n2 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n2))
            *Pointer<uint8_t>(n) = 0;
        else
            sprintf(n, kPathFormat, g_CurrentDir_2, n2);
        uint32_t n3 = 0;
        for (;;)
        {
            if (n3 >= 7)
                return;
            int n4 = *Pointer<uint32_t>(args + 8 + 4 * n3);
            *Pointer<uint32_t>(n + 64 + 4 * n3) = *Pointer<uint32_t>(n4);
            n3++;
        }
    }

    // void CommandBLD_PARTS(void **args): building part args[0] (0..23; 0x2D8 bytes at +0xDD10), kinds 2, 0.
    DC_FUNCTION(0x175c90, "CommandBLD_PARTS__FPPv", void, CommandBLD_PARTS, (int args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = int(AddressOf(w.editMapInfo, parts[n]).address);
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, n3);
            GenMdsName(n2, text);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 2;
        *Pointer<uint32_t>(n2 + 580) = 0;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = Pointer<MapPartsInfo>(n2);
    }

    // void CommandGRD_PARTS(void **args): ground part args[0], kinds 1, 0.
    DC_FUNCTION(0x175d80, "CommandGRD_PARTS__FPPv", void, CommandGRD_PARTS, (int args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = int(AddressOf(w.editMapInfo, parts[n]).address);
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, n3);
            GenMdsName(n2, text);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 0;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = Pointer<MapPartsInfo>(n2);
    }

    // void CommandPARTS_INFO(void **args): the current parts number's info (292 bytes at +0x12150): its width and
    // depth, its layout (32 halves: '0'..'9' as 0..9, 'x' 0x80, 'd' 0x81, up to width x depth of them), an int and six
    // (int, name) pairs.
    DC_FUNCTION(0x175e70, "CommandPARTS_INFO__FPPv", void, CommandPARTS_INFO, (int args))
    {
        World &w = world();
        int editMapPartsNo = w.editMapPartsNo;
        if (editMapPartsNo < 0)
            return;
        if (editMapPartsNo >= 24)
            return;
        Pointer<InitPartsInfo> initPartsInfo = AddressOf(w.editMapInfo, partsInfos[editMapPartsNo]);
        initPartsInfo->width = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        initPartsInfo->depth = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        int i = 0;
        int i2 = 0;
        int n = *Pointer<uint32_t>(args + 8);
        for (int i3 = 0; turn(i3 < 32); i3++)
            *Pointer<uint16_t>(i3 * 2 + initPartsInfo.address + 8) = 0;
        for (;;)
        {
            int n2 = int8_t(*Pointer<uint8_t>(n + i));
            if (!n2)
                break;
            loopTurned();
            int i3 = int8_t(n2);
            bool c = true;
            if (i3 >= 48 && i3 < 58)
                i3 -= 48;
            else if (i3 == 120)
                i3 = 128;
            else if (i3 == 100)
                i3 = 129;
            else
                c = false;
            if (c)
            {
                *Pointer<uint16_t>(i2 * 2 + initPartsInfo.address + 8) = i3;
                i2++;
            }
            if (i2 >= int(initPartsInfo->width * initPartsInfo->depth))
                break;
            i++;
        }
        initPartsInfo->word48 = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        int n2 = 4;
        for (int i3 = 0; turn(i3 < 6); i3++)
        {
            *Pointer<uint32_t>(i3 * 4 + initPartsInfo.address + 76) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + n2 * 4));
            int n3 = n2 + 1;
            n2 = n3 + 1;
            strcpy(AddressOf(initPartsInfo, gap04C[i3 * 32 + 24]), *Pointer<uint32_t>(args + n3 * 4));
        }
    }

    // void CommandROAD_PARTS(void **args): road part args[0], kinds 1, 1.
    DC_FUNCTION(0x176080, "CommandROAD_PARTS__FPPv", void, CommandROAD_PARTS, (int args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = int(AddressOf(w.editMapInfo, parts[n]).address);
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, n3);
            GenMdsName(n2, text);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 1;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = Pointer<MapPartsInfo>(n2);
    }

    // void CommandROAD(void **args): road args[0] (0..5; 0x2D8 bytes at +0x13CB0; the parts number kept), kinds 1, 1.
    DC_FUNCTION(0x176170, "CommandROAD__FPPv", void, CommandROAD, (int args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 6)
            return;
        int n2 = int(AddressOf(w.editMapInfo, roads[n]).address);
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, n3);
            GenMdsName(n2, text);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 1;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = Pointer<MapPartsInfo>(n2);
    }

    // void CommandRIVER_PARTS(void **args): river part args[0], kinds 1, 2.
    DC_FUNCTION(0x176260, "CommandRIVER_PARTS__FPPv", void, CommandRIVER_PARTS, (int args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = int(AddressOf(w.editMapInfo, parts[n]).address);
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, n3);
            GenMdsName(n2, text);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 2;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = Pointer<MapPartsInfo>(n2);
    }

    // void CommandRIVER(void **args): river args[0] (0..15; 0x2D8 bytes at +0x14DC0): its model, an int, a float,
    // kinds 1 (river 7: 0x15) and 2 (river 6: 3); rivers 0..7 a second file (+0x1C0) and made the current owner.
    DC_FUNCTION(0x176350, "CommandRIVER__FPPv", void, CommandRIVER, (Pointer<InfoArgs> args))
    {
        Frame<0xc0> frame;
        Pointer<char> text(frame + 0x40);
        World &w = world();
        int n = *Pointer<uint32_t>(args->args[0]);
        if (n < 0)
            return;
        if (n >= 16)
            return;
        Pointer<MapPartsInfo> mapPartsInfo = AddressOf(w.editMapInfo, rivers[n]);
        int args2 = args->args[1];
        if (!*Pointer<uint8_t>(args2))
            mapPartsInfo->names[0].first = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, args2);
            GenMdsName(mapPartsInfo, text);
        }
        mapPartsInfo->arg240 = *Pointer<uint32_t>(args->args[2]);
        mapPartsInfo->float264.bits = *Pointer<uint32_t>(args->args[3]);
        mapPartsInfo->kind = 1;
        if (n == 7)
            mapPartsInfo->kind = 21;
        mapPartsInfo->subKind = 2;
        if (n == 6)
            mapPartsInfo->subKind = 3;
        if (n + 8 >= 16)
            return;
        int args3 = args->args[4];
        if (!*Pointer<uint8_t>(args3))
            mapPartsInfo->names[7].first = 0;
        else
            sprintf(AddressOf(mapPartsInfo, names[7]), kPathFormat, g_CurrentDir_2, args3);
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = mapPartsInfo;
    }

    // void CommandBRIDGE_PARTS(void **args): bridge part args[0], kinds 1, 3.
    DC_FUNCTION(0x1764b0, "CommandBRIDGE_PARTS__FPPv", void, CommandBRIDGE_PARTS, (int args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = int(AddressOf(w.editMapInfo, parts[n]).address);
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, n3);
            GenMdsName(n2, text);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 3;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = Pointer<MapPartsInfo>(n2);
    }

    // void CommandLAKE_PARTS(void **args): lake part args[0] with its second file (+0x1C0), kinds 1, 4.
    DC_FUNCTION(0x1765a0, "CommandLAKE_PARTS__FPPv", void, CommandLAKE_PARTS, (int args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = int(AddressOf(w.editMapInfo, parts[n]).address);
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, n3);
            GenMdsName(n2, text);
            sprintf(n2 + 448, kPathFormat, g_CurrentDir_2, *Pointer<uint32_t>(args + 16));
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 4;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = Pointer<MapPartsInfo>(n2);
    }

    // void CommandON_RIVER_PARTS(void **args): on-river part args[0] with its second file, kinds 1, 5.
    DC_FUNCTION(0x1766b0, "CommandON_RIVER_PARTS__FPPv", void, CommandON_RIVER_PARTS, (int args))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x30);
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = int(AddressOf(w.editMapInfo, parts[n]).address);
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(text, kPathFormat, g_CurrentDir_2, n3);
            GenMdsName(n2, text);
            sprintf(n2 + 448, kPathFormat, g_CurrentDir_2, *Pointer<uint32_t>(args + 16));
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 5;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = Pointer<MapPartsInfo>(n2);
    }

    // void CommandOBJ_ANIME(void **args): the next of 128 object animations (144 bytes at +0x1A260; "obj_anime
    // over!!!" past them): its kind (0..3, else nothing more), an int, its name, three vectors; its number put in the
    // current owner's first free slot (sky +0x98, model or part +0x268; 8 halves), then counted.
    DC_FUNCTION(0x1767c0, "CommandOBJ_ANIME__FPPv", void, CommandOBJ_ANIME, (int args))
    {
        World &w = world();
        static constexpr uint32_t kTo[] = {32, 36, 40, 64, 68, 72, 48, 52, 56};
        int editMapObjAnimes = w.editMapObjAnimes;
        if (w.editMapObjAnimes >= 128)
        {
            printf(0x29a830 /* "obj_anime over!!!\n" */);
            return;
        }
        Pointer<ObjAnimeSeq> objAnimeSeq = AddressOf(w.editMapInfo, objAnimes[editMapObjAnimes]);
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        objAnimeSeq->type = n;
        if (n < 0)
            return;
        if (n >= 4)
            return;
        objAnimeSeq->mode = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        strcpy(objAnimeSeq, *Pointer<uint32_t>(args + 8));
        for (uint32_t n2 = 0; n2 < 9; n2++)
            *Pointer<uint32_t>(objAnimeSeq.address + kTo[int(n2)]) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12 + 4 * n2));
        int editMapSky = w.editMapSky;
        int n2 = 0;
        if (editMapSky)
            n2 = editMapSky + 152;
        int editMapModel = w.editMapModel;
        if (editMapModel)
            n2 = editMapModel + 616;
        int editMapPart = w.editMapPart.address;
        if (editMapPart)
            n2 = editMapPart + 616;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                w.editMapObjAnimes++;
                return;
            }
            loopTurned();
            if (int16_t(*Pointer<uint16_t>(n2 + i * 2)) <= 0)
                break;
            i++;
        }
        *Pointer<uint16_t>(n2 + i * 2) = w.editMapObjAnimes;
        w.editMapObjAnimes++;
    }

    // void CommandENTRANCE(void **args): an entrance (144 bytes at +0x23260; "event over!!!" past 256) into the slot
    // before the count's: kind 1, the last map jump's name and target, its side ('L' / 'l' -1, 'R' / 'r' 1, else 0),
    // three vectors (point, turn, size: + 0x50, + 0x70, + 0x60); unless a sky is the current owner, its number put in
    // the model's or part's first free slot (+0x2C8) and the count back up.
    DC_FUNCTION(0x1769b0, "CommandENTRANCE__FPPv", void, CommandENTRANCE, (Pointer<InfoArgs> args))
    {
        World &w = world();
        static constexpr uint32_t kTo[] = {80, 84, 88, 112, 116, 120, 96, 100, 104};
        int editMapEntrances = w.editMapEntrances;
        if (w.editMapEntrances >= 256)
        {
            printf(0x29a848 /* "event over!!!\n" */);
            return;
        }
        w.editMapEntrances = editMapEntrances - 1;
        Pointer<EdEventPoint> edEventPoint = AddressOf(w.editMapInfo, eventPoints[w.editMapEntrances]);
        edEventPoint->kind = 1;
        int args2 = args->args[0];
        strcpy(AddressOf(edEventPoint, name), mapjump_name);
        edEventPoint->target = w.editMapJumpTarget;
        edEventPoint->side = 0;
        uint64_t n = uint64_t(int8_t(*Pointer<uint8_t>(args2)));
        if (n != 76 && n != 108)
        {
            if (n == 82 || n == 114)
                edEventPoint->side = 1;
        }
        else
            edEventPoint->side = -1;
        for (uint32_t n2 = 0; n2 < 9; n2++)
            *Pointer<uint32_t>(edEventPoint.address + kTo[int(n2)]) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4 + 4 * n2));
        if (w.editMapSky)
            return;
        int editMapModel = w.editMapModel;
        int n2 = 0;
        if (editMapModel)
            n2 = editMapModel + 712;
        int editMapPart = w.editMapPart.address;
        if (editMapPart)
            n2 = editMapPart + 712;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                w.editMapEntrances++;
                return;
            }
            loopTurned();
            if (int16_t(*Pointer<uint16_t>(n2 + i * 2)) <= 0)
                break;
            i++;
        }
        *Pointer<uint16_t>(n2 + i * 2) = w.editMapEntrances;
        w.editMapEntrances++;
    }

    // void CommandMAPJUMP(void **args): the map jump's target (args[0]) and name (args[1], at 0x1D19B30) noted; an
    // entrance for it at the count (kind 1, the name and target, 10.0 its size), its number in the model's or part's
    // first free slot, counted.
    DC_FUNCTION(0x176bb0, "CommandMAPJUMP__FPPv", void, CommandMAPJUMP, (int args))
    {
        World &w = world();
        w.editMapJumpTarget = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        strcpy(mapjump_name, *Pointer<uint32_t>(args + 4));
        int editMapEntrances = w.editMapEntrances;
        if (w.editMapEntrances >= 256)
        {
            printf(0x29a848 /* "event over!!!\n" */);
            return;
        }
        Pointer<EdEventPoint> edEventPoint = AddressOf(w.editMapInfo, eventPoints[editMapEntrances]);
        edEventPoint->kind = 1;
        strcpy(AddressOf(edEventPoint, name), mapjump_name);
        edEventPoint->target = w.editMapJumpTarget;
        edEventPoint->side = 0;
        edEventPoint->size.x = 10.0f;
        edEventPoint->size.y = 10.0f;
        edEventPoint->size.z = 10.0f;
        int editMapModel = w.editMapModel;
        int n = 0;
        if (editMapModel)
            n = editMapModel + 712;
        int editMapPart = w.editMapPart.address;
        if (editMapPart)
            n = editMapPart + 712;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                w.editMapEntrances++;
                return;
            }
            loopTurned();
            if (int16_t(*Pointer<uint16_t>(n + i * 2)) <= 0)
                break;
            i++;
        }
        *Pointer<uint16_t>(n + i * 2) = w.editMapEntrances;
        w.editMapEntrances++;
    }

    // void CommandPEOPLE(void **args): the next of 16 people (144 bytes at +0x18400): its number, name, four ints, a
    // float, its place (w 1.0), 0, a float, 0.
    DC_FUNCTION(0x176cf0, "CommandPEOPLE__FPPv", void, CommandPEOPLE, (int args))
    {
        World &w = world();
        int n = 0;
        int editMapPeople = w.editMapPeople;
        bool c;
        Pointer<VillagerInfo> villagerInfo;
        if (w.editMapPeople >= 16)
            c = false;
        else
        {
            villagerInfo = AddressOf(w.editMapInfo, villagers[editMapPeople]);
            villagerInfo->number = editMapPeople;
            n = *Pointer<uint32_t>(args);
            editMapPeople = villagerInfo.address;
            c = true;
        }
        if (!c)
            return;
        strcpy(editMapPeople, n);
        villagerInfo->partsNo = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        villagerInfo->partsEntry = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        villagerInfo->word50 = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        villagerInfo->walks = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 16));
        villagerInfo->walkSpeed.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 20));
        villagerInfo->pos.x.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 24));
        villagerInfo->pos.y.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 28));
        villagerInfo->pos.z.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 32));
        villagerInfo->pos.w = 1.0f;
        villagerInfo->rot.x = 0.0f;
        villagerInfo->rot.y.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 36));
        villagerInfo->rot.z = 0.0f;
        w.editMapPeople++;
    }

    // void CommandTIME_TABLE_NO(void **args): the timetable the next TIME_TABLEs fill (0..6, else 0).
    DC_FUNCTION(0x176df0, "CommandTIME_TABLE_NO__FPPv", void, CommandTIME_TABLE_NO, (Pointer<InfoArgs> args))
    {
        int n = *Pointer<uint32_t>(args->args[0]);
        if (n < 0)
            n = 0;
        else if (n >= 7)
            n = 0;
        world().editMapTimeTable = n;
    }

    // void CommandTIME_TABLE(void **args): entry args[0] of the timetable (64 bytes; 768 a table, from +0x18D00):
    // its 16 words -1, then args 1..6.
    DC_FUNCTION(0x176e20, "CommandTIME_TABLE__FPPv", void, CommandTIME_TABLE, (Pointer<InfoArgs> args))
    {
        World &w = world();
        int n = *Pointer<uint32_t>(args->args[0]);
        if (n < 0)
            return;
        int n2 = int(AddressOf(w.editMapInfo, timeTables[w.editMapTimeTable * 192 + n * 16]).address);
        for (int i = 0; turn(i < 16); i++)
            Element(EditMapInfo, timeTables, uint32_t(n2 + i * 4)) = -1;
        for (int i = 0; turn(i < 6); i++)
            Element(EditMapInfo, timeTables, uint32_t(n2 + i * 4)) = *Pointer<uint32_t>(args->args[i + 1]);
    }

    // void CommandTIME_STOP(void **args): the info's time stopped (+0x40).
    DC_FUNCTION(0x176ed0, "CommandTIME_STOP__FPPv", void, CommandTIME_STOP, (int args))
    {
        world().editMapInfo->timeStop = 1;
    }

    // void CommandSKY_FOLLOW(void **args): the sky's three follow flags (+0x1BE0).
    DC_FUNCTION(0x176ef0, "CommandSKY_FOLLOW__FPPv", void, CommandSKY_FOLLOW, (int args))
    {
        World &w = world();
        w.editMapInfo->skyFollow[0] = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        w.editMapInfo->skyFollow[1] = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        w.editMapInfo->skyFollow[2] = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
    }

    // void CommandSHADOW_LEVEL(void **args): the shadow's level (+0x183F4), two floats (+0x183EC) and two ints
    // (+0x183F8).
    DC_FUNCTION(0x176f30, "CommandSHADOW_LEVEL__FPPv", void, CommandSHADOW_LEVEL, (int args))
    {
        World &w = world();
        w.editMapInfo->shadowLevel = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        w.editMapInfo->shadowNear.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        w.editMapInfo->shadowFar.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        w.editMapInfo->shadowAlphaNear = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        w.editMapInfo->shadowAlphaFar = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 16));
    }

    // void CommandEDITAREA_RECT(void **args): the next of 8 edit area boxes (32 bytes at +0x182D0): VectorMaxMin of
    // its two corners (args 3..5 and 0..2).
    DC_FUNCTION(0x176fb0, "CommandEDITAREA_RECT__FPPv", void, CommandEDITAREA_RECT, (int args))
    {
        Frame<0x30> frame;
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        World &w = world();
        int editMapAreaRects = w.editMapAreaRects;
        if (w.editMapAreaRects >= 8)
            return;
        int n = int(AddressOf(w.editMapInfo, areaRects[editMapAreaRects]).address);
        w.editMapAreaRects = editMapAreaRects + 1;
        uint32_t n2 = 0;
        for (;;)
        {
            if (n2 >= 6)
            {
                VectorMaxMin(n, n + 16, vector, vector2);
                return;
            }
            *Pointer<uint32_t>(values.address + (n2 < 3 ? 4 * n2 + 32 : 4 * (n2 - 3) + 16)) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4 * n2));
            n2++;
        }
    }

    // void CommandBGM_NO(void **args): the map's tune (+0x48), printed.
    DC_FUNCTION(0x177060, "CommandBGM_NO__FPPv", void, CommandBGM_NO, (int args))
    {
        World &w = world();
        w.editMapInfo->bgmNo = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        printf(0x29a858 /* "bgm = %d\n" */, w.editMapInfo->bgmNo);
    }

    // void CommandSOUND_SET(void **args): the map's sound set (+0x4C), printed.
    DC_FUNCTION(0x1770a0, "CommandSOUND_SET__FPPv", void, CommandSOUND_SET, (int args))
    {
        World &w = world();
        w.editMapInfo->soundSet = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        printf(0x29a870 /* "sound set = %d\n" */, w.editMapInfo->soundSet);
    }

    // void CommandREVERBE(void **args): the two reverbs: each a name looked up (strcasecmp) in the 11 names at
    // 0x269320 (else 0) with its depth; kept (+0x50 / +0x58, +0x54 / +0x5C) and printed.
    DC_FUNCTION(0x1770e0, "CommandREVERBE__FPPv", void, CommandREVERBE2, (Pointer<InfoArgs> args))
    {
        World &w = world();
        uint32_t n = 0;
        int i = 0;
        int args2 = args->args[0];
        for (;;)
        {
            int n2 = rev[i];
            if (*Pointer<uint8_t>(n2))
            {
                loopTurned();
                if (strcasecmp(n2, args2))
                {
                    i++;
                    continue;
                }
            }
            if (i >= 11)
                i = 0;
            *Pointer<uint32_t>(w.editMapInfo.address + 80 + 4 * n) = i;
            *Pointer<uint32_t>(w.editMapInfo.address + 88 + 4 * n) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4 + 8 * n));
            if (n)
            {
                printf(0x29a8f0 /* "rev0 = %s %d\n" */, rev[int(w.editMapInfo->reverbIndex[0])], w.editMapInfo->reverbDepth[0]);
                printf(0x29a900 /* "rev1 = %s %d\n" */, rev[int(w.editMapInfo->reverbIndex[1])], w.editMapInfo->reverbDepth[1]);
                return;
            }
            n = 1;
            i = 0;
            args2 = args->args[2];
        }
    }

    // void CommandMOTION_PARTS(void **args): the next of 4 motion parts (100 bytes at +0x17B40): its name and six
    // floats.
    DC_FUNCTION(0x177260, "CommandMOTION_PARTS__FPPv", void, CommandMOTION_PARTS, (Pointer<InfoArgs> args))
    {
        World &w = world();
        int editMapMotionParts = w.editMapMotionParts;
        if (w.editMapMotionParts >= 4)
            return;
        int n = int(AddressOf(w.editMapInfo, motionParts[editMapMotionParts]).address);
        w.editMapMotionParts = editMapMotionParts + 1;
        strcpy(n, args->args[0]);
        uint32_t n2 = 0;
        for (;;)
        {
            if (n2 >= 6)
                return;
            *Pointer<uint32_t>(n + 64 + 4 * n2) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4 + 4 * n2));
            n2++;
        }
    }

    // void CommandPEOPLE2(void **args): the next person, the talking kind: its name, -1 -1, two ints, a float, its
    // place 0 (w 1.0), no talk event (-1, 0); made the talker TALK_EVENT / TALK_ROT / TALK_DIR set.
    DC_FUNCTION(0x177330, "CommandPEOPLE2__FPPv", void, CommandPEOPLE23, (int args))
    {
        World &w = world();
        int n = 0;
        int editMapPeople = w.editMapPeople;
        bool c;
        Pointer<VillagerInfo> villagerInfo;
        if (w.editMapPeople >= 16)
            c = false;
        else
        {
            villagerInfo = AddressOf(w.editMapInfo, villagers[editMapPeople]);
            villagerInfo->number = editMapPeople;
            n = *Pointer<uint32_t>(args);
            editMapPeople = villagerInfo.address;
            c = true;
        }
        if (!c)
            return;
        strcpy(editMapPeople, n);
        villagerInfo->partsNo = -1;
        villagerInfo->partsEntry = -1;
        villagerInfo->word50 = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        villagerInfo->walks = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        villagerInfo->walkSpeed.bits = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        villagerInfo->pos.x = 0.0f;
        villagerInfo->pos.y = 0.0f;
        villagerInfo->pos.z = 0.0f;
        villagerInfo->pos.w = 1.0f;
        villagerInfo->rot.x = 0.0f;
        villagerInfo->rot.y = 0.0f;
        villagerInfo->rot.z = 0.0f;
        villagerInfo->talkEvent = -1;
        villagerInfo->talkEventOn = 0;
        w.editMapTalker = villagerInfo;
        w.editMapPeople++;
    }

    // void CommandSE_AMBIENT_OFF(void **args): the map's ambient sound off (+0x44).
    DC_FUNCTION(0x177410, "CommandSE_AMBIENT_OFF__FPPv", void, CommandSE_AMBIENT_OFF, (int args))
    {
        world().editMapInfo->ambientOff = 1;
    }

    // void CommandWIND(void **args): the wind (four floats at +0x60).
    DC_FUNCTION(0x177430, "CommandWIND__FPPv", void, CommandWIND, (int args))
    {
        uint32_t n = 0;
        for (;;)
        {
            if (n >= 4)
                return;
            *Pointer<uint32_t>(world().editMapInfo.address + 96 + 4 * n) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4 * n));
            n++;
        }
    }

    // void CommandTALK_EVENT(void **args): the talker's event (+0x60) and its argument (+0x64).
    DC_FUNCTION(0x177480, "CommandTALK_EVENT__FPPv", void, CommandTALK_EVENT, (int args))
    {
        World &w = world();
        int editMapTalker = w.editMapTalker.address;
        if (!editMapTalker)
            return;
        *Pointer<uint32_t>(editMapTalker + 96) = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        w.editMapTalker->talkEventOn = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
    }

    // void CommandCHARA_AMBIENT(void **args): character light args[0] (1..4)'s ambient colour (+0x9A0 + 16 each;
    // alpha 0).
    DC_FUNCTION(0x1774b0, "CommandCHARA_AMBIENT__FPPv", void, CommandCHARA_AMBIENT, (int args))
    {
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args)) - 1;
        if (n < 0)
            return;
        int n2 = n < 4;
        if (!n2)
            return;
        int n3 = n << 4;
        uint32_t n4 = 0;
        for (;;)
        {
            if (n4 >= 3)
            {
                Member(FVector, w, uint32_t(n2 + 2476)) = 0.0f;
                return;
            }
            n2 = n3 + world().editMapInfo.address;
            *Pointer<uint32_t>(n2 + 2464 + 4 * n4) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4 + 4 * n4));
            n4++;
        }
    }

    // void CommandTALK_ROT(void **args): the talker's turn (+0x68).
    DC_FUNCTION(0x177530, "CommandTALK_ROT__FPPv", void, CommandTALK_ROT, (int args))
    {
        int editMapTalker = world().editMapTalker.address;
        if (!editMapTalker)
            return;
        *Pointer<uint32_t>(editMapTalker + 104) = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
    }

    // void CommandTALK_DIR(void **args): the talker's direction (+0x6C).
    DC_FUNCTION(0x177550, "CommandTALK_DIR__FPPv", void, CommandTALK_DIR, (int args))
    {
        int editMapTalker = world().editMapTalker.address;
        if (!editMapTalker)
            return;
        *Pointer<uint32_t>(editMapTalker + 108) = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
    }

    // void CommandPEOPLE_LIST(void **args): the 15 people slots (+0x1A200) from args 0..14.
    DC_FUNCTION(0x177570, "CommandPEOPLE_LIST__FPPv", void, CommandPEOPLE_LIST, (int args))
    {
        for (int i = 0; turn(i < 15); i++)
            world().editMapInfo->peopleList[i] = *Pointer<uint32_t>(*Pointer<uint32_t>(args + i * 4));
    }

    // CommandCD(void **): it calls strcpy.
    DC_FUNCTION(0x1741a0, "CommandCD__FPPv", int, CommandCD, (Pointer<InfoArgs> a0))
    {
        return strcpy(g_CurrentDir_2, a0->args[0]);
    }

    // CommandFIRE(void **): a leaf (no calls).
    DC_FUNCTION(0x176970, "CommandFIRE__FPPv", void, CommandFIRE, (int a0))
    {
    }

    // CommandFLAME(void **): a leaf (no calls).
    DC_FUNCTION(0x176980, "CommandFLAME__FPPv", void, CommandFLAME, (int a0))
    {
    }

    // ConvertTime(float): a leaf (no calls).
    DC_FUNCTION(0x1740f0, "ConvertTime__Ff", Float, ConvertTime, (Float a0))
    {
        Float f2 = a0 - 10.0f;
        if (f2 < 0.0f)
            f2 += 24.0f;
        return f2 / 2.0f;
    }

    // InvertTime(float): a leaf (no calls).
    DC_FUNCTION(0x174150, "InvertTime__Ff", Float, InvertTime, (Float a0))
    {
        Float f2 = a0 * 2.0f + 10.0f;
        if (f2 <= 24.0f)
            return f2;
        return f2 - 24.0f;
    }

    // test(void **): a leaf (no calls).
    DC_FUNCTION(0x1741d0, "test__FPPv", int, test, (Pointer<InfoArgs> a0))
    {
        return *Pointer<uint32_t>(a0->args[0]);
    }

    // CommandGRD_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175100, "CommandGRD_IMG__FPPv", void, CommandGRD_IMG, (Pointer<InfoArgs> a0))
    {
        CommandIMGSub(1, *Pointer<uint32_t>(a0->args[1]), a0->args[0]);
    }

    // CommandBLD_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175130, "CommandBLD_IMG__FPPv", void, CommandBLD_IMG, (Pointer<InfoArgs> a0))
    {
        CommandIMGSub(2, *Pointer<uint32_t>(a0->args[1]), a0->args[0]);
    }

    // CommandSKY_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175160, "CommandSKY_IMG__FPPv", void, CommandSKY_IMG, (Pointer<InfoArgs> a0))
    {
        int n = *Pointer<uint32_t>(a0->args[0]) - 1;
        if (n < 0)
            return;
        if (n >= 4)
            return;
        CommandIMGSub(n + 3, *Pointer<uint32_t>(a0->args[2]), a0->args[1]);
    }

    // CommandSUN_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x1751c0, "CommandSUN_IMG__FPPv", void, CommandSUN_IMG, (Pointer<InfoArgs> a0))
    {
        CommandIMGSub(7, *Pointer<uint32_t>(a0->args[1]), a0->args[0]);
    }

    // CommandWATER_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x1751f0, "CommandWATER_IMG__FPPv", void, CommandWATER_IMG, (Pointer<InfoArgs> a0))
    {
        CommandIMGSub(21, *Pointer<uint32_t>(a0->args[1]), a0->args[0]);
    }

    // CommandFIRE_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175220, "CommandFIRE_IMG__FPPv", void, CommandFIRE_IMG, (Pointer<InfoArgs> a0))
    {
        CommandIMGSub(24, *Pointer<uint32_t>(a0->args[1]), a0->args[0]);
    }

    // CommandFLER_IMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175250, "CommandFLER_IMG__FPPv", void, CommandFLER_IMG, (Pointer<InfoArgs> a0))
    {
        CommandIMGSub(23, *Pointer<uint32_t>(a0->args[1]), a0->args[0]);
    }

    // CommandIMG(void **): it calls CommandIMGSub.
    DC_FUNCTION(0x175280, "CommandIMG__FPPv", void, CommandIMG2, (Pointer<InfoArgs> a0))
    {
        int n = *Pointer<uint32_t>(a0->args[2]);
        CommandIMGSub(n, n, a0->args[1]);
    }

    // GenMdsName(MAP_PARTS_INFO *, char *): it calls strlen, sprintf.
    DC_FUNCTION(0x175b00, "GenMdsName__FP14MAP_PARTS_INFOPc", int, GenMdsName, (int a0, int a1))
    {
        int n = a1 + (strlen(a1) - 3);
        if (int8_t(*Pointer<uint8_t>(n)) != 112 || int8_t(*Pointer<uint8_t>(n + 1)) != 116 || int8_t(*Pointer<uint8_t>(n + 2)) != 115)
        {
            sprintf(a0, 0x29a7f0 /* "%s0.mds" */, a1);
            sprintf(a0 + 64, 0x29a7f8 /* "%s1.mds" */, a1);
            sprintf(a0 + 128, 0x29a800 /* "%s2.mds" */, a1);
            sprintf(a0 + 192, 0x29a808 /* "%sm.mds" */, a1);
            sprintf(a0 + 256, 0x29a810 /* "%ss.mds" */, a1);
            sprintf(a0 + 320, 0x29a818 /* "%sa.mds" */, a1);
            sprintf(a0 + 384, 0x29a820 /* "%sk.mds" */, a1);
            return sprintf(a0 + 448, 0x29a390);
        }
        int i = a1;
        for (;;)
        {
            int n2 = int8_t(*Pointer<uint8_t>(i));
            if (!n2)
                return sprintf(a0, 0x29a7e8 /* "%s" */, a1);
            loopTurned();
            if (int8_t(n2) == 46)
                *Pointer<uint8_t>(i) = 0;
            i++;
        }
    }

    // CommandBRIGHT(void **): a leaf (no calls).
    DC_FUNCTION(0x176990, "CommandBRIGHT__FPPv", void, CommandBRIGHT, (int a0))
    {
    }

    // CommandOBJECT_TIMER(void **): a leaf (no calls).
    DC_FUNCTION(0x1769a0, "CommandOBJECT_TIMER__FPPv", void, CommandOBJECT_TIMER, (int a0))
    {
    }
}
