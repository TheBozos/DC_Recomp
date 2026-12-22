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
        constexpr uint32_t kTags = 0x2679d0, kHandlers = 0x2691b0, kFunctions = 0x2692b0, kStrcpy = 0x105568,
                           kStrlen = 0x105680, kMemset = 0x103568;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint64_t get(uint32_t v) { return sx(v); }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        bool lessThan(uint64_t a, int64_t b) { return static_cast<int64_t>(a) < b; }

        constexpr uint32_t kSprintf = 0x105058, kPrintf = 0x104698, kStrcasecmp = 0x105238, kGenMdsName = 0x175b00,
                           kConvertTime = 0x1740f0, kNormalize = 0x121648, kVectorMaxMin = 0x123070;
        constexpr uint32_t kPathFormat = 0x29a7e0, kMapDir = 0x1d19af0, kJumpName = 0x1d19b30, kReverbs = 0x269320;

        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        // An int argument: the word at the address the list holds.
        uint32_t arg(const Call &call, uint32_t args, uint32_t i) { return word(call, word(call, args + 4 * i)); }

        // sprintf(dest, "%s%s", the map's folder, r7): its arguments as the original sets them (r2 0x1D20000 left).
        void pathArgs(const Call &call, uint32_t dest)
        {
            auto &r = call.ctx->r;
            r[4].ud[0] = sx(dest);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(kPathFormat);
            r[2].ud[0] = 0x1d20000;
            r[6].ud[0] = sx(kMapDir);
        }

        // AMBIENT / BG_COL / BG_COL2: the light's colour at the info's off + the light x 16 (r, g, b; 128 alpha).
        void colour(const Call &call, uint32_t off)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            const World &w = world();
            const uint32_t args = r[4].uw[0];
            const uint32_t at = (static_cast<uint32_t>(w.editMapLight) << 4) + w.editMapInfo;
            for (uint32_t k = 0; k < 3; ++k)
            {
                f[0] = word(call, word(call, args + 4 * k));
                r[k == 2 ? 4 : 5].ud[0] = get(w.editMapInfo);
                r[3].ud[0] = sx(at);
                word(call, at + off + 4 * k) = f[0];
            }
            r[5].ud[0] = 0x43000000;
            r[4].ud[0] = get(w.editMapInfo);
            r[3].ud[0] = sx(at);
            word(call, at + off + 12) = 0x43000000; // 128.0f
        }

        // SKY / SUN: slot args[0] (1..limit; 248 bytes each at off) named (the map's folder + args[1]), made the
        // current owner.
        void skyCommand(const Call &call, int64_t limit, uint32_t off, uint32_t named)
        {
            auto &r = call.ctx->r;
            World &w = world();
            static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
            if (call.from == named)
                goto owner;
            call.open(0x20, saves);
            r[3].ud[0] = sx(arg(call, r[4].uw[0], 0) - 1);
            if (sd(r[3].ud[0]) < 0)
                goto done;
            r[1].ud[0] = sd(r[3].ud[0]) < limit ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto done;
            r[16].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
            r[2].ud[0] = sx(w.editMapInfo + r[16].uw[0]);
            r[7].ud[0] = sx(word(call, r[4].uw[0] + 4));
            pathArgs(call, r[2].uw[0] + off);
            if (call.callGuest(8, kSprintf, named))
                return;
        owner:
            r[3].ud[0] = sx(w.editMapInfo + r[16].uw[0] + off);
            w.editMapSky = r[3].uw[0], w.editMapModel = 0, w.editMapPart = 0;
        done:
            call.close(0x20, saves);
        }

        // GROUND / BUILD / WATER: the next model (0x2D8 bytes at +0x25A0) of its kind (+0x248): its 9 files (the
        // map's folder + each name; none, empty), a vector (+0x24C) and three angles in degrees made radians (pi /
        // 180; +0x258); made the current owner, counted.
        void modelCommand(const Call &call, uint32_t kind, uint32_t head, uint32_t named)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            World &w = world();
            static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
            if (call.from != head)
            {
                if (call.from == named)
                    goto next;
                call.open(0x40, saves);
                r[18] = r[4];
                r[4].ud[0] = get(w.editMapModels);
                r[3].ud[0] = 0x2d8;
                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                r[3].ud[0] = get(w.editMapInfo);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[17].ud[0] = sx(r[4].uw[0] + 0x25a0);
                r[3].ud[0] = kind;
                word(call, r[4].uw[0] + 0x27e8) = kind;
                r[16] = {};
                goto test;
            }
            for (;;)
            {
                r[7].ud[0] = sx(word(call, r[18].uw[0] + (r[16].uw[0] << 2)));
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = sx(r[17].uw[0] + (r[16].uw[0] << 6));
                    byte(call, r[3].uw[0]) = 0;
                }
                else
                {
                    r[2].ud[0] = sx(r[16].uw[0] << 6);
                    pathArgs(call, r[17].uw[0] + r[2].uw[0]);
                    if (call.callGuest(8, kSprintf, named))
                        return;
                }
            next:
                r[16].ud[0] = sx(r[16].uw[0] + 1);
            test:
                r[3].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, head))
                    return;
            }
            for (uint32_t k = 0; k < 3; ++k)
            {
                r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x20 + 4 * k));
                f[0] = word(call, r[3].uw[0]);
                word(call, r[17].uw[0] + 0x24c + 4 * k) = f[0];
            }
            for (uint32_t k = 0; k < 3; ++k)
            {
                r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x2c + 4 * k));
                f[1] = gpWord(call, -0x7f50); // pi
                f[0] = bozo::fmul(call.ctx, f[1], word(call, r[3].uw[0]));
                {
                    r[3].ud[0] = 0x43340000;
                    f[2] = 0x43340000; // 180.0f
                }
                f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
                word(call, r[17].uw[0] + 0x258 + 4 * k) = f[0];
            }
            w.editMapSky = 0, w.editMapModel = r[17].uw[0], w.editMapPart = 0;
            ++w.editMapModels;
            r[3].ud[0] = get(w.editMapModels);
            call.close(0x40, saves);
        }

        // The parts commands: part args[0] (0..limit-1; 0x2D8 bytes at +0xDD10, a road's at +0x13CB0): its model
        // (GenMdsName of the map's folder + args[1]; none, empty), [a second file, the map's folder + args[4], at
        // +0x1C0], an int (+0x240), a float (+0x264), its two kinds (+0x248, +0x244); made the current owner. All but
        // ROAD keep the number for PARTS_INFO.
        struct Parts
        {
            uint32_t named, made, second; // the return sites: sprintf, GenMdsName, the second sprintf (0: none)
            int64_t limit;
            bool numbered, road;
            uint32_t kind, kind2;
        };
        void partsCommand(const Call &call, const Parts &p)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            World &w = world();
            static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
            if (call.from == p.named)
                goto named;
            if (call.from == p.made)
                goto made;
            if (p.second != 0 && call.from == p.second)
                goto props;
            call.open(0xb0, saves);
            r[17] = r[4];
            r[4].ud[0] = sx(arg(call, r[4].uw[0], 0));
            if (sd(r[4].ud[0]) < 0)
                goto done;
            r[3].ud[0] = sd(r[4].ud[0]) < p.limit ? 1 : 0;
            if (r[3].ud[0] == 0)
                goto done;
            if (p.numbered)
                w.editMapPartsNo = static_cast<int32_t>(r[4].uw[0]);
            r[3].ud[0] = 0x2d8;
            r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
            r[3].ud[0] = sx(w.editMapInfo + r[4].uw[0]);
            if (p.road)
            {
                r[1].ud[0] = 0x13cb0;
                r[16].ud[0] = sx(r[3].uw[0] + 0x13cb0);
            }
            else
                r[16].ud[0] = sx(r[3].uw[0] + 0xdd10);
            r[7].ud[0] = sx(word(call, r[17].uw[0] + 4));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
            if (r[3].ud[0] == 0)
            {
                byte(call, r[16].uw[0]) = 0;
                goto props;
            }
            pathArgs(call, call.sp() + 0x30);
            if (call.callGuest(8, kSprintf, p.named))
                return;
        named:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, kGenMdsName, p.made))
                return;
        made:
            if (p.second != 0)
            {
                r[7].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
                pathArgs(call, r[16].uw[0] + 0x1c0);
                if (call.callGuest(8, kSprintf, p.second))
                    return;
            }
        props:
            r[3].ud[0] = sx(arg(call, r[17].uw[0], 2));
            word(call, r[16].uw[0] + 0x240) = r[3].uw[0];
            f[0] = word(call, word(call, r[17].uw[0] + 0xc));
            word(call, r[16].uw[0] + 0x264) = f[0];
            r[3].ud[0] = p.kind;
            word(call, r[16].uw[0] + 0x248) = p.kind;
            if (p.kind2 != 0)
                r[3].ud[0] = p.kind2;
            word(call, r[16].uw[0] + 0x244) = p.kind2;
            w.editMapSky = 0, w.editMapModel = 0, w.editMapPart = r[16].uw[0];
        done:
            call.close(0xb0, saves);
        }

        // PEOPLE / PEOPLE2: the next of 16 people (144 bytes at +0x18400) numbered, its name's strcpy set up (a0
        // the person, a1 args[0]); false past 16.
        bool personHead(const Call &call)
        {
            auto &r = call.ctx->r;
            const World &w = world();
            r[17] = r[4];
            r[5] = {};
            r[4].ud[0] = get(w.editMapPeople);
            r[1].ud[0] = w.editMapPeople < 16 ? 1 : 0;
            if (r[1].ud[0] == 0)
                return false;
            r[2].ud[0] = sx(r[4].uw[0] * 9);
            r[3].ud[0] = sx(r[4].uw[0] * 144);
            r[2].ud[0] = sx(w.editMapInfo + r[3].uw[0]);
            r[1].ud[0] = 0x18400;
            r[16].ud[0] = sx(r[2].uw[0] + 0x18400);
            word(call, r[16].uw[0] + 0x44) = r[4].uw[0];
            r[5].ud[0] = sx(word(call, r[17].uw[0]));
            r[4] = r[16];
            return true;
        }

        // BGM_NO / SOUND_SET: an int kept at the info's off, then printed (format fmt).
        void soundCommand(const Call &call, uint32_t off, uint32_t fmt, uint32_t site)
        {
            auto &r = call.ctx->r;
            const World &w = world();
            if (call.from == site)
                goto done;
            call.open(0x10, {{31, 0}});
            r[3].ud[0] = sx(arg(call, r[4].uw[0], 0));
            r[2].ud[0] = get(w.editMapInfo);
            word(call, w.editMapInfo + off) = r[3].uw[0];
            r[3].ud[0] = get(w.editMapInfo);
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(fmt);
            r[5].ud[0] = sx(word(call, w.editMapInfo + off));
            if (call.callGuest(8, kPrintf, site))
                return;
        done:
            call.close(0x10, {{31, 0}});
        }

        // REVERBE's printf ("rev0 = %s %d\n" / "rev1 = ..."): reverb k's name and depth.
        void printReverb(const Call &call, uint32_t k)
        {
            auto &r = call.ctx->r;
            const World &w = world();
            r[6].ud[0] = get(w.editMapInfo);
            r[2].ud[0] = sx(kReverbs);
            r[3].ud[0] = sx(kReverbs + (word(call, w.editMapInfo + 0x50 + 4 * k) << 2));
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(k == 0 ? 0x29a8f0u : 0x29a900u);
            r[5].ud[0] = sx(word(call, r[3].uw[0]));
            r[6].ud[0] = sx(word(call, w.editMapInfo + 0x58 + 4 * k));
        }

        // TIME_STOP / SE_AMBIENT_OFF: a flag of the info's set.
        void flag(const Call &call, uint32_t off)
        {
            auto &r = call.ctx->r;
            r[4].ud[0] = 1;
            r[3].ud[0] = get(world().editMapInfo);
            word(call, r[3].uw[0] + off) = 1;
        }

        // TALK_ROT / TALK_DIR: an int of the talker's (none, nothing).
        void talkerWord(const Call &call, uint32_t off)
        {
            auto &r = call.ctx->r;
            r[5].ud[0] = get(world().editMapTalker);
            if (r[5].ud[0] == 0)
                return;
            r[3].ud[0] = sx(arg(call, r[4].uw[0], 0));
            word(call, r[5].uw[0] + off) = r[3].uw[0];
        }
    }

    // void InitInfo(): the info emptied (0x2C260 bytes), then a word of each of its five tables' entries: the 128
    // object animations' types (+0x1A270, -1), the 64 parts' and models' effects' kinds (+0x20670, +0x1EA70, 0), the
    // 128 object timers' names' first bytes (+0x22260) and the 256 event points' kinds (+0x23270).
    DC_FUNCTION(0x1741e0, "InitInfo__Fv", void, InitInfo, ())
    {
        World &w = world();
        memset(w.editMapInfo, 0, 0x2c260);
        // Each table: its first word set before the loop (as the original), then each entry's.
        Pointer<EditMapInfo>(w.editMapInfo)->objAnimes[0].type = -1;
        for (int i = 0; turn(i < 128); i++)
            Pointer<EditMapInfo>(w.editMapInfo)->objAnimes[i].type = -1;
        Pointer<EditMapInfo>(w.editMapInfo)->partsEffects[0].kind = 0;
        for (int i2 = 0; turn(i2 < 64); i2++)
            Pointer<EditMapInfo>(w.editMapInfo)->partsEffects[i2].kind = 0;
        Pointer<EditMapInfo>(w.editMapInfo)->modelEffects[0].kind = 0;
        for (int i3 = 0; turn(i3 < 64); i3++)
            Pointer<EditMapInfo>(w.editMapInfo)->modelEffects[i3].kind = 0;
        Pointer<EditMapInfo>(w.editMapInfo)->objTimers[0].name = 0;
        for (int i4 = 0; turn(i4 < 128); i4++)
            Pointer<EditMapInfo>(w.editMapInfo)->objTimers[i4].name = 0;
        Pointer<EditMapInfo>(w.editMapInfo)->eventPoints[0].kind = 0;
        int i5 = 0;
        for (;;)
        {
            if (i5 >= 256)
                return;
            loopTurned();
            Pointer<EditMapInfo>(w.editMapInfo)->eventPoints[i5].kind = 0;
            i5++;
        }
    }

    // int LoadEditMapData(EDIT_MAP_INFO *info, char *file, int map): the scene file loaded into the load buffer
    // (readBuffer; LoadFile2, else the "g" form of its extension's third letter with LoadFile), the info emptied and
    // its defaults set (the scene name "scene.scn", the screen's 320 x 740, 2, 52, 32, the fog and the light's
    // defaults, 16 slots -1), the counters reset; then a ".cfb" file's list run (each tag's handler with its
    // arguments' addresses at sp + 0xFA90), or the text parsed, each tag's handler called and the tag's number and
    // arguments (ints as they are, strings packed in words) written into sp + 0x90 after it; then the ends marked, the
    // counters kept in the info, for maps 0..4 the 16 entrances' names and places from 0x267070, and with no lights
    // of its own the 12 default ones from 0x266FB0. 1.
    DC_FUNCTION(0x174390, "LoadEditMapData__FP13EDIT_MAP_INFOPci", void, LoadEditMapData, (int info, int file, int map))
    {
        Frame<0x103a0> frame;
        World &w = world();
        static constexpr uint32_t kNames[] = {0x25a0, 0x25e0, 0x2620, 0x2660};
        int i, n, readBuffer, n2, i2, n3, n4, n5, i3, n6;
        int nextTAG, n7, n8, n9, i4, i5, n10, n11, n12, n13;
        int i6, editMapInfo, editMapModels, i7, i8, n15, n16;
        uint64_t n14;
        Pointer<VillagerInfo> villagerInfo;
        Pointer<VillagerDefault> villagerDefault;
        uint32_t n17;
        Pointer<EditMapInfo> editMapInfo2;
        w.editMapInfo = info;
        i = file;
        for (;;)
        {
            n = int8_t(*Pointer<uint8_t>(i));
            if (!n)
                goto L1;
            loopTurned();
            if (int8_t(n) == 46)
                break;
            i++;
        }
        i++;
    L1:
        if (!LoadFile2(file, w.readBuffer, frame + 0x8c, 0))
        {
            *Pointer<uint8_t>(i + 2) = 103;
            LoadFile(file, w.readBuffer, frame + 0x8c);
        }
        readBuffer = w.readBuffer;
        n2 = frame + 0x90;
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
        w.editMapTalker = 0;
        w.editMapPartsNo = -1;
        w.editMapJumpTarget = 0;
        mapJumpName().firstChar = 0;
        w.editMapTimeTable = 0;
        w.editMapWaterSurface = 0;
        w.editMapAreaRects = 0;
        w.editMapMotionParts = 0;
        strcpy(w.editMapInfo, 0x29a7c8 /* "scene.scn" */);
        *Pointer<uint32_t>(w.editMapInfo + 7136) = 1;
        *Pointer<uint32_t>(w.editMapInfo + 7140) = 0;
        *Pointer<uint32_t>(w.editMapInfo + 7144) = 1;
        *Pointer<uint32_t>(w.editMapInfo + 0x183ec) = 0x43a00000;
        *Pointer<uint32_t>(w.editMapInfo + 0x183f0) = 0x44390000;
        *Pointer<uint32_t>(w.editMapInfo + 0x183f4) = 2;
        *Pointer<uint32_t>(w.editMapInfo + 0x183f8) = 52;
        *Pointer<uint32_t>(w.editMapInfo + 0x183fc) = 32;
        *Pointer<uint32_t>(w.editMapInfo + 72) = -1;
        *Pointer<uint32_t>(w.editMapInfo + 76) = -1;
        *Pointer<uint32_t>(w.editMapInfo + 80) = 2;
        *Pointer<uint32_t>(w.editMapInfo + 84) = 4;
        *Pointer<uint32_t>(w.editMapInfo + 88) = 5;
        *Pointer<uint32_t>(w.editMapInfo + 92) = 30;
        *Pointer<uint32_t>(w.editMapInfo + 68) = 0;
        *Pointer<uint32_t>(w.editMapInfo + 96) = *Pointer<uint32_t>(0x2a186c);
        *Pointer<uint32_t>(w.editMapInfo + 100) = 0;
        *Pointer<uint32_t>(w.editMapInfo + 104) = *Pointer<uint32_t>(0x2a1870);
        *Pointer<uint32_t>(w.editMapInfo + 108) = *Pointer<uint32_t>(0x2a1878);
        for (i2 = 0; turn(i2 < 16); i2++)
            Pointer<EditMapInfo>(w.editMapInfo)->peopleList[i2] = -1;
        if (!strcmp(i, 0x29a7d8 /* "cfb" */))
        {
            w.editMapCompiled = 1;
            n3 = readBuffer;
            while (turn(n3 - readBuffer < int(Pointer<FileSize>(frame + 0x8c)->size)))
            {
                n4 = *Pointer<uint32_t>(n3);
                n5 = n3 + 4;
                if (n4 < 0)
                    break;
                i3 = 0;
                for (;;)
                {
                    n6 = *Pointer<uint32_t>(n5);
                    n3 = n5 + 4;
                    if (n6 < 0)
                        break;
                    *Pointer<uint32_t>((i3 << 2) + (frame + 0) + 64144) = n3;
                    i3++;
                    if (n6)
                    {
                        n5 = n3 + 4;
                        loopTurned();
                    }
                    else
                    {
                        n5 = n3 + ((uint32_t(strlen(n3) + 4) >> 2) << 2);
                        loopTurned();
                    }
                }
                callAt<void>(*Pointer<uint32_t>((n4 << 2) + kHandlers), int(frame + 0xfa90));
            }
        }
        else
        {
            CScriptInterpreter_construct(frame + 0xfb10);
            CScriptInterpreter_SetScript(frame + 0xfb10, readBuffer, Pointer<FileSize>(frame + 0x8c)->size);
            CScriptInterpreter_SetTAG(frame + 0xfb10, kTags, 61);
            CScriptInterpreter_SetFunction(frame + 0xfb10, kFunctions, 1);
            do
            {
                nextTAG = CScriptInterpreter_GetNextTAG(frame + 0xfb10);
                if (nextTAG < 0)
                    break;
                n7 = frame + 0xff34;
                callAt<void>(*Pointer<uint32_t>((nextTAG << 2) + kHandlers), n7);
                *Pointer<uint32_t>(n2) = nextTAG;
                n8 = n2 + 4;
                n9 = nextTAG * 5;
                i4 = n9 * 20 + 0x2679d4;
                i5 = 0;
                do
                {
                    n10 = *Pointer<uint32_t>(i4);
                    i4 += 4;
                    if (n10 < 0)
                        break;
                    *Pointer<uint32_t>(n8) = n10;
                    n11 = n8 + 4;
                    if (!n10)
                    {
                        n12 = n7 + (i5 << 2);
                        n13 = ((strlen(*Pointer<uint32_t>(n12)) + 4) >> 2) << 2;
                        memset(n11, 0, n13);
                        strcpy(n11, *Pointer<uint32_t>(n12));
                        n8 = n11 + n13;
                    }
                    else
                    {
                        *Pointer<uint32_t>(n11) = *Pointer<uint32_t>(*Pointer<uint32_t>(n7 + (i5 << 2)));
                        n8 = n11 + 4;
                    }
                    i5++;
                } while (turn(true));
                *Pointer<uint32_t>(n8) = -1;
                n2 = n8 + 4;
            } while (turn(true));
            *Pointer<uint32_t>(n2) = -1;
        }
        Pointer<EditMapInfo>(w.editMapInfo)->images[w.editMapImages].name = 0;
        Pointer<EditMapInfo>(w.editMapInfo)->images[w.editMapImages].value40 = -1;
        // The last model's four name bytes, its index x 0x2D8 (mult, mult1, mult, mult).
        for (i6 = 0; i6 < 4; i6++)
        {
            editMapInfo = w.editMapInfo;
            editMapModels = w.editMapModels;
            n14 = uint64_t(editMapModels * 728);
            *Pointer<uint8_t>(int(n14) + editMapInfo + kNames[i6]) = 0;
        }
        *Pointer<uint32_t>(w.editMapInfo + 0x1a240) = w.editMapObjAnimes;
        *Pointer<uint32_t>(w.editMapInfo + 0x1a248) = w.editMapCountB;
        *Pointer<uint32_t>(w.editMapInfo + 0x1a244) = w.editMapCountC;
        *Pointer<uint32_t>(w.editMapInfo + 0x1a24c) = w.editMapCountD;
        *Pointer<uint32_t>(w.editMapInfo + 0x1a250) = w.editMapEntrances;
        if (map >= 0 && map < 5)
        {
            for (i7 = 0; turn(i7 < 16); i7++)
            {
                villagerInfo = Pointer<VillagerInfo>(w.editMapInfo + i7 * 144 + 0x18400);
                villagerDefault = Pointer<VillagerDefault>(i7 * 20 + (map * 400 + 0x267070));
                strcpy(villagerInfo.address, villagerDefault->name);
                villagerInfo->number = i7;
                villagerInfo->partsNo = int16_t(villagerDefault->partsNo);
                villagerInfo->partsEntry = int16_t(villagerDefault->partsEntry);
                villagerInfo->waitCompEvent = int16_t(villagerDefault->waitCompEvent);
            }
        }
        if (!Pointer<EditMapInfo>(w.editMapInfo)->timeStop)
        {
            for (i8 = 0; turn(i8 < 12); i8++)
            {
                n15 = i8 << 4;
                n16 = i8 << 6;
                for (n17 = 0; n17 < 3; n17++)
                    *Pointer<uint32_t>(n16 + w.editMapInfo + 304 + 16 * n17) = *Pointer<uint32_t>(4 * n17 + 0x266fb0 + n15);
            }
        }
        editMapInfo2 = Pointer<EditMapInfo>(w.editMapInfo);
        if (int(editMapInfo2->soundSet) >= 0)
            return;
        editMapInfo2->ambientOff = 1;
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
        uint32_t n = args;
        uint32_t n2 = (w.editMapLight << 4) + w.editMapInfo;
        *Pointer<uint32_t>(n2 + 112) = *Pointer<uint32_t>(*Pointer<uint32_t>(n));
        *Pointer<uint32_t>(n2 + 116) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 4));
        *Pointer<uint32_t>(n2 + 120) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 8));
        *Pointer<uint32_t>(n2 + 124) = 0x43000000;
    }

    // void CommandLIGHT_C(void **args): the light's direction (x, y, z normalized; args 0..2) and colour (args 3..5)
    // for its lamp args[6] (1..4): the direction's parts at +0x130 + 0x10 each, the colour at +0x430, 128 its alpha.
    DC_FUNCTION(0x174be0, "CommandLIGHT_C__FPPv", void, CommandLIGHT_C, (Pointer<InfoArgs> args))
    {
        Frame<0x70> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(args->args[6]);
        Pointer<FVector>(frame + 0x60)->x = *Pointer<uint32_t>(args->args[0]);
        int n2 = frame + 0x64;
        Member(FVector, y, uint32_t(n2)) = *Pointer<uint32_t>(args->args[1]);
        int n3 = frame + 0x68;
        Member(FVector, z, uint32_t(n3)) = *Pointer<uint32_t>(args->args[2]);
        int n4 = frame + 0x6c;
        Member(FVector, w, uint32_t(n4)) = 0;
        int n5 = frame + 0x60;
        sceVu0Normalize(n5, n5);
        uint32_t n6 = (w.editMapLight << 6) + w.editMapInfo;
        int n7 = n - 1;
        int n8 = n7 << 2;
        Pointer<EditMapInfo>(n8 + n6)->lampDirs[0] = Pointer<FVector>(frame + 0x60)->x;
        Pointer<EditMapInfo>(n8 + n6)->lampDirs[4] = *Pointer<uint32_t>(n2);
        Pointer<EditMapInfo>(n8 + n6)->lampDirs[8] = *Pointer<uint32_t>(n3);
        Pointer<EditMapInfo>(n8 + n6)->lampDirs[12] = *Pointer<uint32_t>(n4);
        int n9 = n7 << 4;
        uint32_t n10 = 0;
        for (;;)
        {
            if (n10 >= 3)
            {
                Pointer<EditMapInfo>(n9 + n6)->lampColors[3] = Float(128.0f).bits;
                return;
            }
            Pointer<EditMapInfo>(n9 + n6 + 4 * n10)->lampColors[0] = *Pointer<uint32_t>(Pointer<InfoArgs>(args.address + 4 * n10)->args[3]);
            n10++;
        }
    }

    // void CommandFOG(void **args): the light's fog (20 bytes at +0x8B0): near, far, its colour's three bytes, and
    // two floats.
    DC_FUNCTION(0x174d70, "CommandFOG__FPPv", void, CommandFOG, (int args))
    {
        World &w = world();
        uint32_t n = args;
        *Pointer<uint32_t>(w.editMapLight * 20 + w.editMapInfo + 2224) = *Pointer<uint32_t>(*Pointer<uint32_t>(n));
        *Pointer<uint32_t>(w.editMapLight * 20 + w.editMapInfo + 2228) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 4));
        *Pointer<uint8_t>(w.editMapLight * 20 + w.editMapInfo + 2232) = *Pointer<uint8_t>(*Pointer<uint32_t>(n + 8));
        *Pointer<uint8_t>(w.editMapLight * 20 + w.editMapInfo + 2233) = *Pointer<uint8_t>(*Pointer<uint32_t>(n + 12));
        *Pointer<uint8_t>(w.editMapLight * 20 + w.editMapInfo + 2234) = *Pointer<uint8_t>(*Pointer<uint32_t>(n + 16));
        *Pointer<uint32_t>(w.editMapLight * 20 + w.editMapInfo + 2236) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 20));
        *Pointer<uint32_t>(w.editMapLight * 20 + w.editMapInfo + 2240) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 24));
    }

    // void CommandBG_COL(void **args): the light's background colour (+0x730).
    DC_FUNCTION(0x174e80, "CommandBG_COL__FPPv", void, CommandBG_COL, (int args))
    {
        World &w = world();
        uint32_t n = args;
        uint32_t n2 = (w.editMapLight << 4) + w.editMapInfo;
        *Pointer<uint32_t>(n2 + 1840) = *Pointer<uint32_t>(*Pointer<uint32_t>(n));
        *Pointer<uint32_t>(n2 + 1844) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 4));
        *Pointer<uint32_t>(n2 + 1848) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 8));
        *Pointer<uint32_t>(n2 + 1852) = 0x43000000;
    }

    // void CommandBG_COL2(void **args): the light's second background colour (+0x7F0).
    DC_FUNCTION(0x174f00, "CommandBG_COL2__FPPv", void, CommandBG_COL23, (int args))
    {
        World &w = world();
        uint32_t n = args;
        uint32_t n2 = (w.editMapLight << 4) + w.editMapInfo;
        *Pointer<uint32_t>(n2 + 2032) = *Pointer<uint32_t>(*Pointer<uint32_t>(n));
        *Pointer<uint32_t>(n2 + 2036) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 4));
        *Pointer<uint32_t>(n2 + 2040) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 8));
        *Pointer<uint32_t>(n2 + 2044) = 0x43000000;
    }

    // void CommandDOF(void **args): the depth of field (+0x183D0): two times (ConvertTime of args 0 and 1), then an
    // int, two floats and two ints.
    DC_FUNCTION(0x174f80, "CommandDOF__FPPv", void, CommandDOF, (Pointer<InfoArgs> args))
    {
        World &w = world();
        Float convertTime = ConvertTime(asFloat(*Pointer<uint32_t>(args->args[0])));
        *Pointer<uint32_t>(w.editMapInfo + 0x183d0) = convertTime.bits;
        Float convertTime2 = ConvertTime(asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4))));
        *Pointer<uint32_t>(w.editMapInfo + 0x183d4) = convertTime2.bits;
        *Pointer<uint32_t>(w.editMapInfo + 0x183e0) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 8));
        *Pointer<uint32_t>(w.editMapInfo + 0x183d8) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 12));
        *Pointer<uint32_t>(w.editMapInfo + 0x183dc) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 16));
        *Pointer<uint32_t>(w.editMapInfo + 0x183e4) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 20));
        *Pointer<uint32_t>(w.editMapInfo + 0x183e8) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 24));
    }

    // void CommandIMGSub(int a, int b, char *name): the next image (72 bytes at +0x9E0): a and b at +0x40 / +0x44,
    // its file the map's folder + name.
    DC_FUNCTION(0x175060, "CommandIMGSub__FiiPc", void, CommandIMGSub, (int a, int b, int name))
    {
        World &w = world();
        int n = w.editMapImages * 72 + w.editMapInfo;
        *Pointer<uint32_t>(n + 2592) = a;
        *Pointer<uint32_t>(n + 2596) = b;
        sprintf(int(w.editMapInfo + w.editMapImages * 72 + 2528), kPathFormat, kMapDir, name);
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
        sprintf(int(w.editMapInfo + n2 + 7152), kPathFormat, kMapDir, int(*Pointer<uint32_t>(args + 4)));
        w.editMapSky = w.editMapInfo + n2 + 7152;
        w.editMapModel = 0;
        w.editMapPart = 0;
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
        sprintf(int(w.editMapInfo + n2 + 8392), kPathFormat, kMapDir, int(*Pointer<uint32_t>(args + 4)));
        w.editMapSky = w.editMapInfo + n2 + 8392;
        w.editMapModel = 0;
        w.editMapPart = 0;
    }

    // void CommandGROUND(void **args): the next model (0x2D8 bytes at +0x25A0), kind 1.
    DC_FUNCTION(0x1753f0, "CommandGROUND__FPPv", void, CommandGROUND, (int args))
    {
        World &w = world();
        int n = w.editMapInfo + w.editMapModels * 728;
        int n2 = n + 9632;
        *Pointer<uint32_t>(n + 10216) = 1;
        for (int i = 0; turn(i < 9); i++)
        {
            int n3 = *Pointer<uint32_t>(args + (i << 2));
            if (!*Pointer<uint8_t>(n3))
                *Pointer<uint8_t>(n2 + (i << 6)) = 0;
            else
                sprintf(int(n2 + (i << 6)), kPathFormat, kMapDir, n3);
        }
        for (uint32_t n4 = 0; n4 < 3; n4++)
            *Pointer<uint32_t>(n2 + 588 + 4 * n4) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 32 + 4 * n4));
        for (uint32_t n5 = 0; n5 < 3; n5++)
            *Pointer<uint32_t>(n2 + 600 + 4 * n5) = (asFloat(*Pointer<uint32_t>(0x2a18a0)) * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(args + 44 + 4 * n5))) / 180.0f).bits;
        w.editMapSky = 0;
        w.editMapModel = n2;
        w.editMapPart = 0;
        w.editMapModels++;
    }

    // void CommandBUILD(void **args): the next model, kind 2.
    DC_FUNCTION(0x175540, "CommandBUILD__FPPv", void, CommandBUILD, (int args))
    {
        World &w = world();
        int n = w.editMapInfo + w.editMapModels * 728;
        int n2 = n + 9632;
        *Pointer<uint32_t>(n + 10216) = 2;
        for (int i = 0; turn(i < 9); i++)
        {
            int n3 = *Pointer<uint32_t>(args + (i << 2));
            if (!*Pointer<uint8_t>(n3))
                *Pointer<uint8_t>(n2 + (i << 6)) = 0;
            else
                sprintf(int(n2 + (i << 6)), kPathFormat, kMapDir, n3);
        }
        for (uint32_t n4 = 0; n4 < 3; n4++)
            *Pointer<uint32_t>(n2 + 588 + 4 * n4) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 32 + 4 * n4));
        for (uint32_t n5 = 0; n5 < 3; n5++)
            *Pointer<uint32_t>(n2 + 600 + 4 * n5) = (asFloat(*Pointer<uint32_t>(0x2a18a0)) * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(args + 44 + 4 * n5))) / 180.0f).bits;
        w.editMapSky = 0;
        w.editMapModel = n2;
        w.editMapPart = 0;
        w.editMapModels++;
    }

    // void CommandWATER(void **args): the next model, kind 0x15.
    DC_FUNCTION(0x175690, "CommandWATER__FPPv", void, CommandWATER, (int args))
    {
        World &w = world();
        int n = w.editMapInfo + w.editMapModels * 728;
        int n2 = n + 9632;
        *Pointer<uint32_t>(n + 10216) = 21;
        for (int i = 0; turn(i < 9); i++)
        {
            int n3 = *Pointer<uint32_t>(args + (i << 2));
            if (!*Pointer<uint8_t>(n3))
                *Pointer<uint8_t>(n2 + (i << 6)) = 0;
            else
                sprintf(int(n2 + (i << 6)), kPathFormat, kMapDir, n3);
        }
        for (uint32_t n4 = 0; n4 < 3; n4++)
            *Pointer<uint32_t>(n2 + 588 + 4 * n4) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 32 + 4 * n4));
        for (uint32_t n5 = 0; n5 < 3; n5++)
            *Pointer<uint32_t>(n2 + 600 + 4 * n5) = (asFloat(*Pointer<uint32_t>(0x2a18a0)) * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(args + 44 + 4 * n5))) / 180.0f).bits;
        w.editMapSky = 0;
        w.editMapModel = n2;
        w.editMapPart = 0;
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
        int n = w.editMapInfo + editMapWaterSurfaces * 192 + 0x17cd0;
        w.editMapWaterSurfaces = editMapWaterSurfaces + 1;
        strcpy(n, args->args[0]);
        uint32_t n2 = n;
        *Pointer<uint32_t>(n2 + 16) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4));
        *Pointer<uint32_t>(n2 + 20) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 8));
        *Pointer<uint32_t>(n2 + 32) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 12));
        *Pointer<uint32_t>(n2 + 36) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 16));
        *Pointer<uint32_t>(n2 + 40) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 20));
        *Pointer<uint32_t>(n2 + 44) = 0x3f800000;
        *Pointer<uint32_t>(n2 + 48) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 24));
        *Pointer<uint32_t>(n2 + 52) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 28));
        *Pointer<uint32_t>(n2 + 56) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 32));
        *Pointer<uint32_t>(n2 + 60) = 0x3f800000;
        *Pointer<uint32_t>(n2 + 64) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 36));
        *Pointer<uint32_t>(n2 + 68) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 40));
        *Pointer<uint32_t>(n2 + 72) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 44));
        *Pointer<uint32_t>(n2 + 76) = 0x3f800000;
        *Pointer<uint32_t>(n2 + 96) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 48));
        *Pointer<uint32_t>(n2 + 100) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 52));
        *Pointer<uint32_t>(n2 + 104) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 56));
        *Pointer<uint32_t>(n2 + 108) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 60));
        *Pointer<uint32_t>(n2 + 80) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 64));
        *Pointer<uint32_t>(n2 + 84) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 68));
        *Pointer<uint32_t>(n2 + 88) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 72));
        *Pointer<uint32_t>(n2 + 112) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 76));
        *Pointer<uint32_t>(n2 + 116) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 80));
        *Pointer<uint32_t>(n2 + 120) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 84));
        *Pointer<uint32_t>(n2 + 24) = w.editMapPartsNo;
        w.editMapWaterSurface = n2;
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
        int n;
        do
        {
            n = (i << 4) + editMapWaterSurface;
            bool c = 0.0f == asFloat(*Pointer<uint32_t>(n + 140));
            if (c)
                c = 0.0f == asFloat(*Pointer<uint32_t>(n + 136));
            if (c)
                break;
            i++;
        } while (turn(true));
        uint32_t n2 = 0;
        for (;;)
        {
            if (n2 >= 4)
                return;
            Float f = asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(args + kFrom[int(n2)])));
            if (n2 < 2)
                f = Float(int(f.bits));
            *Pointer<uint32_t>(n + 128 + 4 * n2) = f.bits;
            n2++;
        }
    }

    // void CommandEDITAREA(void **args): edit area args[0] (92 bytes at +0xDBA0): its file, two ints and five
    // floats.
    DC_FUNCTION(0x175a10, "CommandEDITAREA__FPPv", void, CommandEDITAREA, (int args))
    {
        int n = world().editMapInfo + *Pointer<uint32_t>(*Pointer<uint32_t>(args)) * 92 + 56224;
        int n2 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n2))
            *Pointer<uint8_t>(n) = 0;
        else
            sprintf(n, kPathFormat, kMapDir, n2);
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
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = w.editMapInfo + n * 728 + 56592;
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(int(frame + 0x30), kPathFormat, kMapDir, n3);
            GenMdsName(n2, frame + 0x30);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 2;
        *Pointer<uint32_t>(n2 + 580) = 0;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = n2;
    }

    // void CommandGRD_PARTS(void **args): ground part args[0], kinds 1, 0.
    DC_FUNCTION(0x175d80, "CommandGRD_PARTS__FPPv", void, CommandGRD_PARTS, (int args))
    {
        Frame<0xb0> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = w.editMapInfo + n * 728 + 56592;
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(int(frame + 0x30), kPathFormat, kMapDir, n3);
            GenMdsName(n2, frame + 0x30);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 0;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = n2;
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
        Pointer<InitPartsInfo> initPartsInfo(w.editMapInfo + editMapPartsNo * 292 + 0x12150);
        initPartsInfo->width = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        initPartsInfo->depth = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        int i = 0;
        int i2 = 0;
        int n = *Pointer<uint32_t>(args + 8);
        for (int i3 = 0; turn(i3 < 32); i3++)
            *Pointer<uint16_t>((i3 << 1) + initPartsInfo.address + 8) = 0;
        for (;;)
        {
            int n2 = int8_t(*Pointer<uint8_t>(n + i));
            if (!n2)
                break;
            loopTurned();
            int i4 = int8_t(n2);
            bool c = true;
            if (i4 >= 48 && i4 < 58)
                i4 -= 48;
            else if (i4 == 120)
                i4 = 128;
            else if (i4 == 100)
                i4 = 129;
            else
                c = false;
            if (c)
            {
                *Pointer<uint16_t>((i2 << 1) + initPartsInfo.address + 8) = i4;
                i2++;
            }
            if (i2 >= int(initPartsInfo->width * initPartsInfo->depth))
                break;
            i++;
        }
        initPartsInfo->word48 = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        int n3 = 4;
        int i5 = 0;
        for (;;)
        {
            if (i5 >= 6)
                return;
            loopTurned();
            *Pointer<uint32_t>((i5 << 2) + initPartsInfo.address + 76) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + (n3 << 2)));
            int n4 = n3 + 1;
            n3 = n4 + 1;
            strcpy(initPartsInfo.address + (i5 << 5) + 100, *Pointer<uint32_t>(args + (n4 << 2)));
            i5++;
        }
    }

    // void CommandROAD_PARTS(void **args): road part args[0], kinds 1, 1.
    DC_FUNCTION(0x176080, "CommandROAD_PARTS__FPPv", void, CommandROAD_PARTS, (int args))
    {
        Frame<0xb0> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = w.editMapInfo + n * 728 + 56592;
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(int(frame + 0x30), kPathFormat, kMapDir, n3);
            GenMdsName(n2, frame + 0x30);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 1;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = n2;
    }

    // void CommandROAD(void **args): road args[0] (0..5; 0x2D8 bytes at +0x13CB0; the parts number kept), kinds 1, 1.
    DC_FUNCTION(0x176170, "CommandROAD__FPPv", void, CommandROAD, (int args))
    {
        Frame<0xb0> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 6)
            return;
        int n2 = w.editMapInfo + n * 728 + 0x13cb0;
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(int(frame + 0x30), kPathFormat, kMapDir, n3);
            GenMdsName(n2, frame + 0x30);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 1;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = n2;
    }

    // void CommandRIVER_PARTS(void **args): river part args[0], kinds 1, 2.
    DC_FUNCTION(0x176260, "CommandRIVER_PARTS__FPPv", void, CommandRIVER_PARTS, (int args))
    {
        Frame<0xb0> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = w.editMapInfo + n * 728 + 56592;
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(int(frame + 0x30), kPathFormat, kMapDir, n3);
            GenMdsName(n2, frame + 0x30);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 2;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = n2;
    }

    // void CommandRIVER(void **args): river args[0] (0..15; 0x2D8 bytes at +0x14DC0): its model, an int, a float,
    // kinds 1 (river 7: 0x15) and 2 (river 6: 3); rivers 0..7 a second file (+0x1C0) and made the current owner.
    DC_FUNCTION(0x176350, "CommandRIVER__FPPv", void, CommandRIVER, (Pointer<InfoArgs> args))
    {
        Frame<0xc0> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address));
        if (n < 0)
            return;
        if (n >= 16)
            return;
        Pointer<MapPartsInfo> mapPartsInfo(w.editMapInfo + n * 728 + 0x14dc0);
        int n2 = *Pointer<uint32_t>(args.address + 4);
        if (!*Pointer<uint8_t>(n2))
            mapPartsInfo->names[0].first = 0;
        else
        {
            sprintf(int(frame + 0x40), kPathFormat, kMapDir, n2);
            GenMdsName(mapPartsInfo, frame + 0x40);
        }
        mapPartsInfo->arg240 = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 8));
        mapPartsInfo->float264 = *Pointer<uint32_t>(args->args[3]);
        mapPartsInfo->kind = 1;
        if (n == 7)
            mapPartsInfo->kind = 21;
        mapPartsInfo->subKind = 2;
        if (n == 6)
            mapPartsInfo->subKind = 3;
        if (n + 8 >= 16)
            return;
        int args2 = args->args[4];
        if (!*Pointer<uint8_t>(args2))
            mapPartsInfo->names[7].first = 0;
        else
            sprintf(int(mapPartsInfo.address + 448), kPathFormat, kMapDir, args2);
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = mapPartsInfo.address;
    }

    // void CommandBRIDGE_PARTS(void **args): bridge part args[0], kinds 1, 3.
    DC_FUNCTION(0x1764b0, "CommandBRIDGE_PARTS__FPPv", void, CommandBRIDGE_PARTS, (int args))
    {
        Frame<0xb0> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = w.editMapInfo + n * 728 + 56592;
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(int(frame + 0x30), kPathFormat, kMapDir, n3);
            GenMdsName(n2, frame + 0x30);
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 3;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = n2;
    }

    // void CommandLAKE_PARTS(void **args): lake part args[0] with its second file (+0x1C0), kinds 1, 4.
    DC_FUNCTION(0x1765a0, "CommandLAKE_PARTS__FPPv", void, CommandLAKE_PARTS, (int args))
    {
        Frame<0xb0> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = w.editMapInfo + n * 728 + 56592;
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(int(frame + 0x30), kPathFormat, kMapDir, n3);
            GenMdsName(n2, frame + 0x30);
            sprintf(int(n2 + 448), kPathFormat, kMapDir, int(*Pointer<uint32_t>(args + 16)));
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 4;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = n2;
    }

    // void CommandON_RIVER_PARTS(void **args): on-river part args[0] with its second file, kinds 1, 5.
    DC_FUNCTION(0x1766b0, "CommandON_RIVER_PARTS__FPPv", void, CommandON_RIVER_PARTS, (int args))
    {
        Frame<0xb0> frame;
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        if (n < 0)
            return;
        if (n >= 24)
            return;
        w.editMapPartsNo = n;
        int n2 = w.editMapInfo + n * 728 + 56592;
        int n3 = *Pointer<uint32_t>(args + 4);
        if (!*Pointer<uint8_t>(n3))
            *Pointer<uint8_t>(n2) = 0;
        else
        {
            sprintf(int(frame + 0x30), kPathFormat, kMapDir, n3);
            GenMdsName(n2, frame + 0x30);
            sprintf(int(n2 + 448), kPathFormat, kMapDir, int(*Pointer<uint32_t>(args + 16)));
        }
        *Pointer<uint32_t>(n2 + 576) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n2 + 612) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n2 + 584) = 1;
        *Pointer<uint32_t>(n2 + 580) = 5;
        w.editMapSky = 0;
        w.editMapModel = 0;
        w.editMapPart = n2;
    }

    // void CommandOBJ_ANIME(void **args): the next of 128 object animations (144 bytes at +0x1A260; "obj_anime
    // over!!!" past them): its kind (0..3, else nothing more), an int, its name, three vectors; its number put in the
    // current owner's first free slot (sky +0x98, model or part +0x268; 8 halves), then counted.
    DC_FUNCTION(0x1767c0, "CommandOBJ_ANIME__FPPv", void, CommandOBJ_ANIME, (int args))
    {
        World &w = world();
        static constexpr uint32_t kTo[] = {32, 36, 40, 64, 68, 72, 48, 52, 56};
        int editMapObjAnimes, n, editMapSky, n3 = 0, editMapModel, editMapPart, i, n4;
        Pointer<ObjAnimeSeq> objAnimeSeq;
        uint32_t n2;
        editMapObjAnimes = w.editMapObjAnimes;
        if (w.editMapObjAnimes >= 128)
        {
            printf(int(0x29a830 /* "obj_anime over!!!\n" */));
            return;
        }
        objAnimeSeq = Pointer<ObjAnimeSeq>(w.editMapInfo + editMapObjAnimes * 144 + 0x1a260);
        n = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        objAnimeSeq->type = n;
        if (n < 0)
            return;
        if (n >= 4)
            return;
        objAnimeSeq->mode = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        strcpy(objAnimeSeq.address, *Pointer<uint32_t>(args + 8));
        for (n2 = 0; n2 < 9; n2++)
            *Pointer<uint32_t>(objAnimeSeq.address + kTo[int(n2)]) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12 + 4 * n2));
        editMapSky = w.editMapSky;
        if (editMapSky)
            n3 = editMapSky + 152;
        editMapModel = w.editMapModel;
        if (editMapModel)
            n3 = editMapModel + 616;
        editMapPart = w.editMapPart;
        if (editMapPart)
            n3 = editMapPart + 616;
        i = 0;
        for (;;)
        {
            if (i >= 8)
                goto L1;
            loopTurned();
            n4 = n3 + (i << 1);
            if (int16_t(*Pointer<uint16_t>(n4)) <= 0)
                break;
            i++;
        }
        *Pointer<uint16_t>(n4) = w.editMapObjAnimes;
    L1:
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
        int editMapEntrances, args2, editMapModel, n3 = 0, editMapPart, i, n4;
        Pointer<EdEventPoint> edEventPoint;
        uint64_t n;
        uint32_t n2;
        editMapEntrances = w.editMapEntrances;
        if (w.editMapEntrances >= 256)
        {
            printf(int(0x29a848 /* "event over!!!\n" */));
            return;
        }
        w.editMapEntrances = editMapEntrances - 1;
        edEventPoint = Pointer<EdEventPoint>(w.editMapInfo + w.editMapEntrances * 144 + 0x23260);
        edEventPoint->kind = 1;
        args2 = args->args[0];
        strcpy(edEventPoint.address + 48, kJumpName);
        edEventPoint->target = w.editMapJumpTarget;
        edEventPoint->side = 0;
        n = uint64_t(int8_t(*Pointer<uint8_t>(args2)));
        if (n != 76 && n != 108)
        {
            if (n == 82 || n == 114)
                edEventPoint->side = 1;
        }
        else
            edEventPoint->side = -1;
        for (n2 = 0; n2 < 9; n2++)
            *Pointer<uint32_t>(edEventPoint.address + kTo[int(n2)]) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4 + 4 * n2));
        if (w.editMapSky)
            return;
        editMapModel = w.editMapModel;
        if (editMapModel)
            n3 = editMapModel + 712;
        editMapPart = w.editMapPart;
        if (editMapPart)
            n3 = editMapPart + 712;
        i = 0;
        for (;;)
        {
            if (i >= 8)
                goto L1;
            loopTurned();
            n4 = n3 + (i << 1);
            if (int16_t(*Pointer<uint16_t>(n4)) <= 0)
                break;
            i++;
        }
        *Pointer<uint16_t>(n4) = w.editMapEntrances;
    L1:
        w.editMapEntrances++;
    }

    // void CommandMAPJUMP(void **args): the map jump's target (args[0]) and name (args[1], at 0x1D19B30) noted; an
    // entrance for it at the count (kind 1, the name and target, 10.0 its size), its number in the model's or part's
    // first free slot, counted.
    DC_FUNCTION(0x176bb0, "CommandMAPJUMP__FPPv", void, CommandMAPJUMP, (int args))
    {
        World &w = world();
        int editMapEntrances, editMapModel, n = 0, editMapPart, i, n2;
        Pointer<EdEventPoint> edEventPoint;
        w.editMapJumpTarget = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        strcpy(kJumpName, *Pointer<uint32_t>(args + 4));
        editMapEntrances = w.editMapEntrances;
        if (w.editMapEntrances >= 256)
        {
            printf(int(0x29a848 /* "event over!!!\n" */));
            return;
        }
        edEventPoint = Pointer<EdEventPoint>(w.editMapInfo + editMapEntrances * 144 + 0x23260);
        edEventPoint->kind = 1;
        strcpy(edEventPoint.address + 48, kJumpName);
        edEventPoint->target = w.editMapJumpTarget;
        edEventPoint->side = 0;
        edEventPoint->size.x = Float(10.0f).bits;
        edEventPoint->size.y = Float(10.0f).bits;
        edEventPoint->size.z = Float(10.0f).bits;
        editMapModel = w.editMapModel;
        if (editMapModel)
            n = editMapModel + 712;
        editMapPart = w.editMapPart;
        if (editMapPart)
            n = editMapPart + 712;
        i = 0;
        for (;;)
        {
            if (i >= 8)
                goto L1;
            loopTurned();
            n2 = n + (i << 1);
            if (int16_t(*Pointer<uint16_t>(n2)) <= 0)
                break;
            i++;
        }
        *Pointer<uint16_t>(n2) = w.editMapEntrances;
    L1:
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
        int n2 = 0;
        if (w.editMapPeople >= 16)
            c = false;
        else
        {
            n2 = w.editMapInfo + editMapPeople * 144 + 0x18400;
            *Pointer<uint32_t>(n2 + 68) = editMapPeople;
            n = *Pointer<uint32_t>(args);
            editMapPeople = n2;
            c = true;
        }
        if (!c)
            return;
        strcpy(editMapPeople, n);
        uint32_t n3 = n2;
        *Pointer<uint32_t>(n3 + 72) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        *Pointer<uint32_t>(n3 + 76) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        *Pointer<uint32_t>(n3 + 80) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        *Pointer<uint32_t>(n3 + 84) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 16));
        *Pointer<uint32_t>(n3 + 88) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 20));
        *Pointer<uint32_t>(n3 + 112) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 24));
        *Pointer<uint32_t>(n3 + 116) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 28));
        *Pointer<uint32_t>(n3 + 120) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 32));
        Pointer<VillagerInfo>(n3)->pos.w = Float(1.0f).bits;
        Pointer<VillagerInfo>(n3)->rot.x = 0;
        Pointer<VillagerInfo>(n3)->rot.y = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 36));
        Pointer<VillagerInfo>(n3)->rot.z = 0;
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
        int n2 = w.editMapInfo + w.editMapTimeTable * 768 + (n << 6) + 0x18d00;
        for (int i = 0; turn(i < 16); i++)
            Element(EditMapInfo, timeTables, uint32_t(n2 + (i << 2))) = -1;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 6)
                return;
            loopTurned();
            int n3 = i2 << 2;
            Element(EditMapInfo, timeTables, uint32_t(n2 + n3)) = *Pointer<uint32_t>(*Pointer<uint32_t>(n3 + args.address + 4));
            i2++;
        }
    }

    // void CommandTIME_STOP(void **args): the info's time stopped (+0x40).
    DC_FUNCTION(0x176ed0, "CommandTIME_STOP__FPPv", void, CommandTIME_STOP, (int args))
    {
        *Pointer<uint32_t>(world().editMapInfo + 64) = 1;
    }

    // void CommandSKY_FOLLOW(void **args): the sky's three follow flags (+0x1BE0).
    DC_FUNCTION(0x176ef0, "CommandSKY_FOLLOW__FPPv", void, CommandSKY_FOLLOW, (int args))
    {
        World &w = world();
        uint32_t n = args;
        *Pointer<uint32_t>(w.editMapInfo + 7136) = *Pointer<uint32_t>(*Pointer<uint32_t>(n));
        *Pointer<uint32_t>(w.editMapInfo + 7140) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 4));
        *Pointer<uint32_t>(w.editMapInfo + 7144) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 8));
    }

    // void CommandSHADOW_LEVEL(void **args): the shadow's level (+0x183F4), two floats (+0x183EC) and two ints
    // (+0x183F8).
    DC_FUNCTION(0x176f30, "CommandSHADOW_LEVEL__FPPv", void, CommandSHADOW_LEVEL, (int args))
    {
        World &w = world();
        uint32_t n = args;
        *Pointer<uint32_t>(w.editMapInfo + 0x183f4) = *Pointer<uint32_t>(*Pointer<uint32_t>(n));
        *Pointer<uint32_t>(w.editMapInfo + 0x183ec) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 4));
        *Pointer<uint32_t>(w.editMapInfo + 0x183f0) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 8));
        *Pointer<uint32_t>(w.editMapInfo + 0x183f8) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 12));
        *Pointer<uint32_t>(w.editMapInfo + 0x183fc) = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 16));
    }

    // void CommandEDITAREA_RECT(void **args): the next of 8 edit area boxes (32 bytes at +0x182D0): VectorMaxMin of
    // its two corners (args 3..5 and 0..2).
    DC_FUNCTION(0x176fb0, "CommandEDITAREA_RECT__FPPv", void, CommandEDITAREA_RECT, (int args))
    {
        Frame<0x30> frame;
        World &w = world();
        int editMapAreaRects = w.editMapAreaRects;
        if (w.editMapAreaRects >= 8)
            return;
        int n = w.editMapInfo + (editMapAreaRects << 5) + 0x182d0;
        w.editMapAreaRects = editMapAreaRects + 1;
        uint32_t n2 = 0;
        for (;;)
        {
            if (n2 >= 6)
            {
                VectorMaxMin(n, n + 16, frame + 0x10, frame + 0x20);
                return;
            }
            *Pointer<uint32_t>(frame + 0 + (n2 < 3 ? 4 * n2 + 32 : 4 * (n2 - 3) + 16)) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4 * n2));
            n2++;
        }
    }

    // void CommandBGM_NO(void **args): the map's tune (+0x48), printed.
    DC_FUNCTION(0x177060, "CommandBGM_NO__FPPv", void, CommandBGM_NO, (int args))
    {
        World &w = world();
        *Pointer<uint32_t>(w.editMapInfo + 72) = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        printf(int(0x29a858 /* "bgm = %d\n" */), int(*Pointer<uint32_t>(w.editMapInfo + 72)));
    }

    // void CommandSOUND_SET(void **args): the map's sound set (+0x4C), printed.
    DC_FUNCTION(0x1770a0, "CommandSOUND_SET__FPPv", void, CommandSOUND_SET, (int args))
    {
        World &w = world();
        *Pointer<uint32_t>(w.editMapInfo + 76) = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        printf(int(0x29a870 /* "sound set = %d\n" */), int(*Pointer<uint32_t>(w.editMapInfo + 76)));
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
            int n2 = *Pointer<uint32_t>((i << 2) + kReverbs);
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
            *Pointer<uint32_t>(w.editMapInfo + 80 + 4 * n) = i;
            *Pointer<uint32_t>(w.editMapInfo + 88 + 4 * n) = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4 + 8 * n));
            if (n)
            {
                printf(int(0x29a8f0), int(*Pointer<uint32_t>((*Pointer<uint32_t>(w.editMapInfo + 80) << 2) + kReverbs)), int(*Pointer<uint32_t>(w.editMapInfo + 88)));
                printf(int(0x29a900), int(*Pointer<uint32_t>((*Pointer<uint32_t>(w.editMapInfo + 84) << 2) + kReverbs)), int(*Pointer<uint32_t>(w.editMapInfo + 92)));
                return;
            }
            n = 1;
            i = 0;
            args2 = *Pointer<uint32_t>(args.address + 8);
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
        int n = w.editMapInfo + editMapMotionParts * 100 + 0x17b40;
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
        int n2 = 0;
        if (w.editMapPeople >= 16)
            c = false;
        else
        {
            n2 = w.editMapInfo + editMapPeople * 144 + 0x18400;
            *Pointer<uint32_t>(n2 + 68) = editMapPeople;
            n = *Pointer<uint32_t>(args);
            editMapPeople = n2;
            c = true;
        }
        if (!c)
            return;
        strcpy(editMapPeople, n);
        uint32_t n3 = n2;
        Pointer<VillagerInfo>(n3)->partsNo = -1;
        Pointer<VillagerInfo>(n3)->partsEntry = -1;
        Pointer<VillagerInfo>(n3)->word50 = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
        Pointer<VillagerInfo>(n3)->walks = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 8));
        Pointer<VillagerInfo>(n3)->walkSpeed = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 12));
        Pointer<VillagerInfo>(n3)->pos.x = 0;
        Pointer<VillagerInfo>(n3)->pos.y = 0;
        Pointer<VillagerInfo>(n3)->pos.z = 0;
        Pointer<VillagerInfo>(n3)->pos.w = Float(1.0f).bits;
        Pointer<VillagerInfo>(n3)->rot.x = 0;
        Pointer<VillagerInfo>(n3)->rot.y = 0;
        Pointer<VillagerInfo>(n3)->rot.z = 0;
        Pointer<VillagerInfo>(n3)->talkEvent = -1;
        Pointer<VillagerInfo>(n3)->talkEventOn = 0;
        w.editMapTalker = n3;
        w.editMapPeople++;
    }

    // void CommandSE_AMBIENT_OFF(void **args): the map's ambient sound off (+0x44).
    DC_FUNCTION(0x177410, "CommandSE_AMBIENT_OFF__FPPv", void, CommandSE_AMBIENT_OFF, (int args))
    {
        *Pointer<uint32_t>(world().editMapInfo + 68) = 1;
    }

    // void CommandWIND(void **args): the wind (four floats at +0x60).
    DC_FUNCTION(0x177430, "CommandWIND__FPPv", void, CommandWIND, (int args))
    {
        uint32_t n = 0;
        for (;;)
        {
            if (n >= 4)
                return;
            *Pointer<uint32_t>(world().editMapInfo + 96 + 4 * n) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4 * n));
            n++;
        }
    }

    // void CommandTALK_EVENT(void **args): the talker's event (+0x60) and its argument (+0x64).
    DC_FUNCTION(0x177480, "CommandTALK_EVENT__FPPv", void, CommandTALK_EVENT, (int args))
    {
        World &w = world();
        int editMapTalker = w.editMapTalker;
        if (!editMapTalker)
            return;
        *Pointer<uint32_t>(editMapTalker + 96) = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
        *Pointer<uint32_t>(w.editMapTalker + 100) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4));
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
                Member(FVector, w, uint32_t(n2 + 2476)) = 0;
                return;
            }
            n2 = n3 + world().editMapInfo;
            *Pointer<uint32_t>(n2 + 2464 + 4 * n4) = *Pointer<uint32_t>(*Pointer<uint32_t>(args + 4 + 4 * n4));
            n4++;
        }
    }

    // void CommandTALK_ROT(void **args): the talker's turn (+0x68).
    DC_FUNCTION(0x177530, "CommandTALK_ROT__FPPv", void, CommandTALK_ROT, (int args))
    {
        int editMapTalker = world().editMapTalker;
        if (!editMapTalker)
            return;
        *Pointer<uint32_t>(editMapTalker + 104) = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
    }

    // void CommandTALK_DIR(void **args): the talker's direction (+0x6C).
    DC_FUNCTION(0x177550, "CommandTALK_DIR__FPPv", void, CommandTALK_DIR, (int args))
    {
        int editMapTalker = world().editMapTalker;
        if (!editMapTalker)
            return;
        *Pointer<uint32_t>(editMapTalker + 108) = *Pointer<uint32_t>(*Pointer<uint32_t>(args));
    }

    // void CommandPEOPLE_LIST(void **args): the 15 people slots (+0x1A200) from args 0..14.
    DC_FUNCTION(0x177570, "CommandPEOPLE_LIST__FPPv", void, CommandPEOPLE_LIST, (int args))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 15)
                return;
            loopTurned();
            int n = i << 2;
            Pointer<EditMapInfo>(n + world().editMapInfo)->peopleList[0] = *Pointer<uint32_t>(*Pointer<uint32_t>(args + n));
            i++;
        }
    }

    // CommandCD(void **): it calls strcpy.
    DC_FUNCTION(0x1741a0, "CommandCD__FPPv", int, CommandCD, (Pointer<InfoArgs> a0))
    {
        return strcpy(0x1d19af0, a0->args[0]);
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
        Float f = a0 - 10.0f;
        if (f < 0.0f)
            f += 24.0f;
        return f / 2.0f;
    }

    // InvertTime(float): a leaf (no calls).
    DC_FUNCTION(0x174150, "InvertTime__Ff", Float, InvertTime, (Float a0))
    {
        Float f = a0 * 2.0f + 10.0f;
        if (f <= 24.0f)
            return f;
        return f - 24.0f;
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
        CommandIMGSub(n + 3, *Pointer<uint32_t>(*Pointer<uint32_t>(a0.address + 8)), *Pointer<uint32_t>(a0.address + 4));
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
            sprintf(a0, int(0x29a7f0), a1);
            sprintf(int(a0 + 64), int(0x29a7f8), a1);
            sprintf(int(a0 + 128), int(0x29a800), a1);
            sprintf(int(a0 + 192), int(0x29a808), a1);
            sprintf(int(a0 + 256), 2730000, a1);
            sprintf(int(a0 + 320), int(0x29a818), a1);
            sprintf(int(a0 + 384), int(0x29a820), a1);
            return sprintf(int(a0 + 448), int(0x29a390));
        }
        int i = a1;
        for (;;)
        {
            int n2 = int8_t(*Pointer<uint8_t>(i));
            if (!n2)
                return sprintf(a0, int(0x29a7e8), a1);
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
