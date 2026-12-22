// The town's map data (LoadEditMapData): an EDIT_MAP_INFO (0x2C260 bytes: InitInfo empties it) filled from the map's
// scene file, either its compiled form (".cfb": a list of tag numbers, each with its arguments, run through the
// handlers at 0x2691B0) or its text (a CScriptInterpreter with the 61 tags at 0x2679D0, each tag's arguments packed
// into the same compiled list after its handler ran). The handlers (Command...) fill the info: the scene, the
// lights, fog, background, the sky and sun, the ground, buildings and water models, the parts, roads, rivers, the
// object animations, entrances and map jumps, the people and their timetables, the edit areas, music and sounds.
// The info's address and the loader's counters and last names left guest RAM for the native world (world.h:
// editMap...): these routines are their only readers and writers.
#include "dc/decomp/ps2float.h"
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
                if (k == 0)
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
    DC_ROUTINE(0x1741e0, "InitInfo__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        const World &w = world();
        if (call.from == 0x174200)
            goto emptied;
        call.open(0x10, {{31, 0}});
        r[4].ud[0] = get(w.editMapInfo);
        r[5] = {};
        r[2].ud[0] = 0x20000;
        r[6].ud[0] = 0x2c260;
        if (call.callGuest(8, kMemset, 0x174200))
            return;
    emptied:
        // Each table: its first word set before the loop (as the original), then each entry's.
        r[4].ud[0] = sx(0xffffffffu);
        r[3].ud[0] = get(w.editMapInfo);
        r[1].ud[0] = sx(r[3].uw[0] + 0x20000);
        DC_MEMBER(EditMapInfo, objAnimes[0].type, call.ram, r[3].uw[0] + 0x1a270) = r[4].uw[0];
        r[6] = {};
        goto animeTest;
        for (;;)
        {
            r[5].ud[0] = sx(0xffffffffu);
            r[4].ud[0] = get(w.editMapInfo);
            r[3].ud[0] = sx(r[6].uw[0] * 0x90 + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000);
            DC_MEMBER(EditMapInfo, objAnimes[0].type, call.ram, r[3].uw[0] + 0x1a270) = r[5].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 1);
        animeTest:
            r[3].ud[0] = lessThan(r[6].ud[0], 128) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x174220))
                return;
        }
        r[3].ud[0] = get(w.editMapInfo);
        r[1].ud[0] = sx(r[3].uw[0] + 0x20000);
        DC_MEMBER(EditMapInfo, partsEffects[0].kind, call.ram, r[3].uw[0] + 0x20670) = 0;
        r[5] = {};
        goto entranceTest;
    entrance:
        r[4].ud[0] = get(w.editMapInfo);
        r[3].ud[0] = sx(r[5].uw[0] * 0x70 + r[4].uw[0]);
        r[1].ud[0] = sx(r[3].uw[0] + 0x20000);
        DC_MEMBER(EditMapInfo, partsEffects[0].kind, call.ram, r[3].uw[0] + 0x20670) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    entranceTest:
        r[3].ud[0] = lessThan(r[5].ud[0], 64) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x174270))
                return;
            goto entrance;
        }
        r[3].ud[0] = get(w.editMapInfo);
        r[1].ud[0] = sx(r[3].uw[0] + 0x20000);
        DC_MEMBER(EditMapInfo, modelEffects[0].kind, call.ram, r[3].uw[0] + 0x1ea70) = 0;
        r[5] = {};
        goto jumpTest;
        for (;;)
        {
            r[4].ud[0] = get(w.editMapInfo);
            r[3].ud[0] = sx(r[5].uw[0] * 0x70 + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000);
            DC_MEMBER(EditMapInfo, modelEffects[0].kind, call.ram, r[3].uw[0] + 0x1ea70) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        jumpTest:
            r[3].ud[0] = lessThan(r[5].ud[0], 64) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1742bc))
                return;
        }
        r[3].ud[0] = get(w.editMapInfo);
        r[1].ud[0] = sx(r[3].uw[0] + 0x20000);
        DC_MEMBER(EditMapInfo, objTimers[0].name, call.ram, r[3].uw[0] + 0x22260) = 0;
        r[5] = {};
        goto personTest;
        for (;;)
        {
            r[4].ud[0] = get(w.editMapInfo);
            r[3].ud[0] = sx((r[5].uw[0] << 5) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000);
            DC_MEMBER(EditMapInfo, objTimers[0].name, call.ram, r[3].uw[0] + 0x22260) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        personTest:
            r[3].ud[0] = lessThan(r[5].ud[0], 128) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x174308))
                return;
        }
        r[3].ud[0] = get(w.editMapInfo);
        r[1].ud[0] = sx(r[3].uw[0] + 0x20000);
        DC_MEMBER(EditMapInfo, eventPoints[0].kind, call.ram, r[3].uw[0] + 0x23270) = 0;
        r[5] = {};
        goto timeTest;
        for (;;)
        {
            r[4].ud[0] = get(w.editMapInfo);
            r[3].ud[0] = sx(r[5].uw[0] * 0x90 + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000);
            DC_MEMBER(EditMapInfo, eventPoints[0].kind, call.ram, r[3].uw[0] + 0x23270) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        timeTest:
            r[3].ud[0] = lessThan(r[5].ud[0], 256) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x17434c))
                return;
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x1741e0, 0x174200, 0x174220, 0x174270, 0x1742bc, 0x174308, 0x17434c);

    // int LoadEditMapData(EDIT_MAP_INFO *info, char *file, int map): the scene file loaded into the load buffer
    // (readBuffer; LoadFile2, else the "g" form of its extension's third letter with LoadFile), the info emptied and
    // its defaults set (the scene name "scene.scn", the screen's 320 x 740, 2, 52, 32, the fog and the light's
    // defaults, 16 slots -1), the counters reset; then a ".cfb" file's list run (each tag's handler with its
    // arguments' addresses at sp + 0xFA90), or the text parsed, each tag's handler called and the tag's number and
    // arguments (ints as they are, strings packed in words) written into sp + 0x90 after it; then the ends marked, the
    // counters kept in the info, for maps 0..4 the 16 entrances' names and places from 0x267070, and with no lights
    // of its own the 12 default ones from 0x266FB0. 1.
    DC_ROUTINE(0x174390, "LoadEditMapData__FP13EDIT_MAP_INFOPci", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kFrame = 0x103a0, kArgs = 0xfa90; // the interpreter at sp + 0xFB10, its arguments at sp + 0xFF34
        const auto info = [&] { return w.editMapInfo; };
        switch (call.from)
        {
        case 0x1743d4: goto dotCheck;
        case 0x17441c: goto loaded2;
        case 0x174440: goto loaded;
        case 0x174460: goto emptied;
        case 0x1744d0: goto named;
        case 0x1745d0: goto slot;
        case 0x174610: goto compared;
        case 0x17462c: goto record;
        case 0x174640: goto argument;
        case 0x17467c: goto measured;
        case 0x1746c4: goto recordTest;
        case 0x1746f0: goto made;
        case 0x174708: goto handed;
        case 0x174724: goto tagged;
        case 0x174740: goto nextTag;
        case 0x174750: goto tagGot;
        case 0x174784: goto handled;
        case 0x1747b4: goto field;
        case 0x1747e8: goto fieldMeasured;
        case 0x174808: goto fieldZeroed;
        case 0x174818: goto fieldCopied;
        case 0x1749d8: goto entranceNamed;
        case 0x174978: goto entrance;
        case 0x174a20: goto light;
        default: break;
        }
        call.open(kFrame, saves);
        r[16] = r[5];
        r[21] = r[6];
        w.editMapInfo = r[4].uw[0];
        r[17] = r[16];
        goto dotTest;
    dotCheck:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(r[2].ud[0] << 56) >> 56);
        r[2].ud[0] = 0x2e;
        if (r[3].ud[0] == 0x2e)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        }
        else
        {
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        dotTest:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1743d4))
                    return;
                goto dotCheck;
            }
        }
        r[5].ud[0] = sx(world().readBuffer);
        r[4] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x8c);
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x17441c)) // LoadFile2
            return;
    loaded2:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x67;
            byte(call, r[17].uw[0] + 2) = 0x67; // 'g'
            r[5].ud[0] = sx(world().readBuffer);
            r[4] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x8c);
            if (call.callGuest(8, 0x13f360, 0x174440)) // LoadFile
                return;
        }
    loaded:
        r[18].ud[0] = sx(world().readBuffer);
        r[16].ud[0] = sx(call.sp() + 0x90);
        w.editMapLight = 0;
        r[1].ud[0] = 0x1d20000;
        editMapDir(call.ram).firstChar = 0;
        w.editMapCompiled = 0;
        if (call.callGuest(8, 0x1741e0, 0x174460)) // InitInfo
            return;
    emptied:
        w.editMapImages = 0;
        w.editMapCleared = 0;
        w.editMapModels = 0;
        r[2].ud[0] = 1;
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
        r[2].ud[0] = sx(0xffffffffu);
        w.editMapPartsNo = -1;
        w.editMapJumpTarget = 0;
        r[1].ud[0] = 0x1d20000;
        mapJumpName(call.ram).firstChar = 0;
        w.editMapTimeTable = 0;
        w.editMapWaterSurface = 0;
        w.editMapAreaRects = 0;
        w.editMapMotionParts = 0;
        r[4].ud[0] = get(info());
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29a7c8); // "scene.scn"
        if (call.callGuest(8, kStrcpy, 0x1744d0))
            return;
    named:
    {
        // The defaults: each store as the original makes it (r2 the info, r3 / r4 the value).
        const auto set = [&](uint32_t off, uint32_t v) {
            r[2].ud[0] = get(info());
            word(call, r[2].uw[0] + off) = v;
        };
        const auto setHigh = [&](uint32_t off, uint32_t v) {
            r[2].ud[0] = get(info());
            r[1].ud[0] = sx(r[2].uw[0] + 0x20000);
            word(call, r[2].uw[0] + off) = v;
        };
        r[3].ud[0] = 1;
        set(0x1be0, 1);
        set(0x1be4, 0);
        set(0x1be8, 1);
        r[3].ud[0] = 0x43a00000;
        setHigh(0x183ec, 0x43a00000); // 320.0f
        r[3].ud[0] = 0x44390000;
        setHigh(0x183f0, 0x44390000); // 740.0f
        r[4].ud[0] = 2;
        setHigh(0x183f4, 2);
        r[3].ud[0] = 0x34;
        setHigh(0x183f8, 0x34);
        r[3].ud[0] = 0x20;
        setHigh(0x183fc, 0x20);
        r[3].ud[0] = sx(0xffffffffu);
        set(0x48, 0xffffffff);
        set(0x4c, 0xffffffff);
        set(0x50, 2);
        r[3].ud[0] = 4;
        set(0x54, 4);
        r[3].ud[0] = 5;
        set(0x58, 5);
        r[3].ud[0] = 0x1e;
        set(0x5c, 0x1e);
        set(0x44, 0);
        f[0] = gpWord(call, -0x7f84);
        set(0x60, f[0]);
        set(0x64, 0);
        f[0] = gpWord(call, -0x7f80);
        set(0x68, f[0]);
        f[0] = gpWord(call, -0x7f78);
        set(0x6c, f[0]);
    }
        r[5] = {};
        goto slotTest;
    slot:
        r[4].ud[0] = sx(0xffffffffu);
        r[3].ud[0] = get(info());
        r[2].ud[0] = sx((r[5].uw[0] << 2) + r[3].uw[0]);
        r[1].ud[0] = sx(r[2].uw[0] + 0x20000);
        DC_ELEMENT(EditMapInfo, peopleList, call.ram, r[2].uw[0] + 0x1a200) = 0xffffffff;
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    slotTest:
        r[2].ud[0] = lessThan(r[5].ud[0], 16) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1745d0))
                return;
            goto slot;
        }
        r[4] = r[17];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29a7d8); // "cfb"
        if (call.callGuest(8, 0x105420, 0x174610)) // strcmp
            return;
    compared:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            w.editMapCompiled = 1;
            r[16] = r[18];
            goto recordTest;
            for (;;)
            {
            record:
                r[17].ud[0] = sx(word(call, r[16].uw[0]));
                r[16].ud[0] = sx(r[16].uw[0] + 4);
                if (static_cast<int64_t>(r[17].ud[0]) < 0)
                    goto ended;
                r[19] = {};
            argument:
                r[3].ud[0] = sx(word(call, r[16].uw[0]));
                r[16].ud[0] = sx(r[16].uw[0] + 4);
                if (!(static_cast<int64_t>(r[3].ud[0]) < 0))
                {
                    r[2].ud[0] = sx((r[19].uw[0] << 2) + call.sp());
                    r[1].ud[0] = sx(r[2].uw[0] + 0x10000);
                    word(call, r[2].uw[0] + kArgs) = r[16].uw[0];
                    r[19].ud[0] = sx(r[19].uw[0] + 1);
                    if (r[3].ud[0] != 0)
                    {
                        r[16].ud[0] = sx(r[16].uw[0] + 4);
                        if (call.checkpoint(32, 0x174640))
                            return;
                        goto argument;
                    }
                    r[4] = r[16];
                    if (call.callGuest(8, kStrlen, 0x17467c))
                        return;
                measured:
                    r[2].ud[0] = sx(((r[2].uw[0] + 4) >> 2) << 2);
                    r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                    if (call.checkpoint(32, 0x174640))
                        return;
                    goto argument;
                }
                r[4].ud[0] = sx((call.sp() + 0x7a98) + 0x7ff8);
                r[3].ud[0] = sx(r[17].uw[0] << 2);
                r[2].ud[0] = sx(kHandlers + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                if (call.callGuest(8, r[2].uw[0], 0x1746c4)) // the tag's handler
                    return;
            recordTest:
                r[3].ud[0] = sx(r[16].uw[0] - r[18].uw[0]);
                r[2].ud[0] = static_cast<int64_t>(r[3].ud[0]) < static_cast<int64_t>(sx(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x8c))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x17462c))
                    return;
            }
        }
        else
        {
            r[4].ud[0] = sx((call.sp() + 0x7b18) + 0x7ff8);
            if (call.callGuest(8, 0x15f2b0, 0x1746f0)) // CScriptInterpreter::CScriptInterpreter
                return;
        made:
            r[4].ud[0] = sx((call.sp() + 0x7b18) + 0x7ff8);
            r[5] = r[18];
            r[6].ud[0] = sx(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x8c));
            if (call.callGuest(8, 0x15f270, 0x174708)) // CScriptInterpreter::SetScript
                return;
        handed:
            r[2].ud[0] = 0x260000;
            r[5].ud[0] = sx(kTags);
            r[4].ud[0] = sx((call.sp() + 0x7b18) + 0x7ff8);
            r[6].ud[0] = 0x3d;
            if (call.callGuest(8, 0x15f250, 0x174724)) // CScriptInterpreter::SetTAG
                return;
        tagged:
            r[4].ud[0] = sx((call.sp() + 0x7b18) + 0x7ff8);
            r[2].ud[0] = 0x270000;
            r[5].ud[0] = sx(kFunctions);
            r[6].ud[0] = 1;
            if (call.callGuest(8, 0x15f260, 0x174740)) // CScriptInterpreter::SetFunction
                return;
        nextTag:
            r[4].ud[0] = sx((call.sp() + 0x7b18) + 0x7ff8);
            if (call.callGuest(8, 0x15f100, 0x174750)) // CScriptInterpreter::GetNextTAG
                return;
        tagGot:
            r[17] = r[2];
            if (!(static_cast<int64_t>(r[17].ud[0]) < 0))
            {
                r[22].ud[0] = sx((call.sp() + 0x7f3c) + 0x7ff8);
                r[4] = r[22];
                r[3].ud[0] = sx(r[17].uw[0] << 2);
                r[2].ud[0] = sx(kHandlers + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                if (call.callGuest(8, r[2].uw[0], 0x174784)) // the tag's handler
                    return;
            handled:
                word(call, r[16].uw[0]) = r[17].uw[0];
                r[16].ud[0] = sx(r[16].uw[0] + 4);
                r[3].ud[0] = sx((r[17].uw[0] << 2) + r[17].uw[0]);
                r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
                r[2].ud[0] = sx(kTags + r[3].uw[0]);
                r[17].ud[0] = sx(r[2].uw[0] + 4); // the tag's argument kinds (100 bytes a tag)
                r[18] = {};
            field:
                r[2].ud[0] = sx(word(call, r[17].uw[0]));
                r[17].ud[0] = sx(r[17].uw[0] + 4);
                if (!(static_cast<int64_t>(r[2].ud[0]) < 0))
                {
                    word(call, r[16].uw[0]) = r[2].uw[0];
                    r[16].ud[0] = sx(r[16].uw[0] + 4);
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(r[18].uw[0] << 2);
                        r[19].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(word(call, r[19].uw[0]));
                        if (call.callGuest(8, kStrlen, 0x1747e8))
                            return;
                    fieldMeasured:
                        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0] + 4) >> 2));
                        r[20].ud[0] = sx(r[2].uw[0] << 2);
                        r[4] = r[16];
                        r[5] = {};
                        r[6] = r[20];
                        if (call.callGuest(8, kMemset, 0x174808))
                            return;
                    fieldZeroed:
                        r[5].ud[0] = sx(word(call, r[19].uw[0]));
                        r[4] = r[16];
                        if (call.callGuest(8, kStrcpy, 0x174818))
                            return;
                    fieldCopied:
                        r[16].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
                    }
                    else
                    {
                        r[2].ud[0] = sx(word(call, word(call, r[22].uw[0] + (r[18].uw[0] << 2))));
                        word(call, r[16].uw[0]) = r[2].uw[0];
                        r[16].ud[0] = sx(r[16].uw[0] + 4);
                    }
                    r[18].ud[0] = sx(r[18].uw[0] + 1);
                    if (call.checkpoint(32, 0x1747b4))
                        return;
                    goto field;
                }
                r[2].ud[0] = sx(0xffffffffu);
                word(call, r[16].uw[0]) = 0xffffffff;
                r[16].ud[0] = sx(r[16].uw[0] + 4);
                if (call.checkpoint(32, 0x174740))
                    return;
                goto nextTag;
            }
            r[2].ud[0] = sx(0xffffffffu);
            word(call, r[16].uw[0]) = 0xffffffff;
        }
    ended:
    {
        r[4].ud[0] = get(info());
        r[3].ud[0] = get(w.editMapImages);
        DC_MEMBER(EditMapInfo, images[0].name, call.ram, (r[3].uw[0] * 72 + r[4].uw[0]) + 0x9e0) = 0;
        r[5].ud[0] = sx(0xffffffffu);
        r[4].ud[0] = get(info());
        r[3].ud[0] = get(w.editMapImages);
        r[2].ud[0] = sx(r[3].uw[0] * 72 + r[4].uw[0]);
        DC_MEMBER(EditMapInfo, images[0].value40, call.ram, r[2].uw[0] + 0xa20) = 0xffffffff;
        // The last model's four name bytes, its index x 0x2D8 (mult, mult1, mult, mult).
        static constexpr uint32_t kNames[4] = {0x25a0, 0x25e0, 0x2620, 0x2660};
        r[4].ud[0] = 0x2d8;
        for (int i = 0; i < 4; ++i)
        {
            r[3].ud[0] = get(info());
            r[2].ud[0] = get(w.editMapModels);
            r[2].ud[0] = i == 1 ? bozo::mult(call.ctx->hi1, call.ctx->lo1, r[2].uw[0], r[4].uw[0])
                                : bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            byte(call, r[2].uw[0] + kNames[i]) = 0;
        }
        const auto keep = [&](uint32_t off, int32_t v) {
            r[3].ud[0] = get(v);
            r[2].ud[0] = get(info());
            r[1].ud[0] = sx(r[2].uw[0] + 0x20000);
            word(call, r[2].uw[0] + off) = r[3].uw[0];
        };
        keep(0x1a240, w.editMapObjAnimes);
        keep(0x1a248, w.editMapCountB);
        keep(0x1a244, w.editMapCountC);
        keep(0x1a24c, w.editMapCountD);
        keep(0x1a250, w.editMapEntrances);
    }
        if (!(static_cast<int64_t>(r[21].ud[0]) < 0))
        {
            r[1].ud[0] = lessThan(r[21].ud[0], 5) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[16] = {};
                goto entranceTest;
            entrance:
                r[2].ud[0] = get(info());
                r[1].ud[0] = 0x18400;
                r[17].ud[0] = sx((r[2].uw[0] + (r[16].uw[0] * 0x90)) + r[1].uw[0]);
                r[2].ud[0] = 0x260000;
                r[3].ud[0] = sx(0x267070u + ((r[21].uw[0] * 25) << 4));
                r[2].ud[0] = sx(r[16].uw[0] * 20);
                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                r[5].ud[0] = sx(DC_FIELD(VillagerDefault, name, call.ram, r[18].uw[0]));
                if (call.callGuest(8, kStrcpy, 0x1749d8))
                    return;
            entranceNamed:
                DC_MEMBER(VillagerInfo, number, call.ram, r[17].uw[0] + 0x44) = r[16].uw[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_MEMBER(VillagerDefault, partsNo, call.ram, r[18].uw[0] + 4))));
                DC_MEMBER(VillagerInfo, partsNo, call.ram, r[17].uw[0] + 0x48) = r[2].uw[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_MEMBER(VillagerDefault, partsEntry, call.ram, r[18].uw[0] + 6))));
                DC_MEMBER(VillagerInfo, partsEntry, call.ram, r[17].uw[0] + 0x4c) = r[2].uw[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_MEMBER(VillagerDefault, waitCompEvent, call.ram, r[18].uw[0] + 0x10))));
                DC_MEMBER(VillagerInfo, waitCompEvent, call.ram, r[17].uw[0] + 0x5c) = r[2].uw[0];
                r[16].ud[0] = sx(r[16].uw[0] + 1);
            entranceTest:
                r[2].ud[0] = lessThan(r[16].ud[0], 16) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x174978))
                        return;
                    goto entrance;
                }
            }
        }
        r[2].ud[0] = get(info());
        r[2].ud[0] = sx(DC_MEMBER(EditMapInfo, timeStop, call.ram, r[2].uw[0] + 0x40));
        if (r[2].ud[0] != 0)
            goto done;
        r[3] = {};
        goto lightTest;
        for (;;)
        {
        light:
            r[4].ud[0] = sx(r[3].uw[0] << 4);
            r[5].ud[0] = sx(r[3].uw[0] << 6);
            for (uint32_t k = 0; k < 3; ++k)
            {
                r[2].ud[0] = sx(0x266fb0 + 4 * k + r[4].uw[0]);
                f[0] = word(call, r[2].uw[0]);
                r[2].ud[0] = get(info());
                r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                word(call, r[2].uw[0] + 0x130 + 0x10 * k) = f[0];
            }
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        lightTest:
            r[2].ud[0] = lessThan(r[3].ud[0], 12) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x174a20))
                return;
        }
    done:
        r[3].ud[0] = get(info());
        r[2].ud[0] = sx(DC_MEMBER(EditMapInfo, soundSet, call.ram, r[3].uw[0] + 0x4c));
        if (static_cast<int64_t>(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = 1;
            DC_MEMBER(EditMapInfo, ambientOff, call.ram, r[3].uw[0] + 0x44) = 1;
        }
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x103a0;
        call.close(kFrame, saves);
    }
    DC_RESUMES(0x174390, 0x1743d4, 0x17441c, 0x174440, 0x174460, 0x1744d0, 0x1745d0, 0x174610, 0x17462c, 0x174640,
               0x17467c, 0x1746c4, 0x1746f0, 0x174708, 0x174724, 0x174740, 0x174750, 0x174784, 0x1747b4, 0x1747e8,
               0x174808, 0x174818, 0x174978, 0x1749d8, 0x174a20);

    // The handlers. Each gets the list of its arguments' addresses (a0): an int or float argument is the word at its
    // address, a string argument the address itself. The "current owner" (editMapSky / editMapModel / editMapPart) is
    // the last sky or sun, model or part a command made: OBJ_ANIME, ENTRANCE and MAPJUMP note their number in its
    // eight slots.

    // void CommandSCN(void **args): the scene's name, copied to the info's head.
    DC_ROUTINE(0x174ae0, "CommandSCN__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x174af8)
            goto done;
        call.open(0x10, {{31, 0}});
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = get(world().editMapInfo);
        if (call.callGuest(8, kStrcpy, 0x174af8))
            return;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x174ae0, 0x174af8);

    // void CommandLIGHT_NO(void **args): the light the next commands set, 1..12 (kept 0..11).
    DC_ROUTINE(0x174b10, "CommandLIGHT_NO__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[3].ud[0] = sx(arg(call, r[4].uw[0], 0) - 1);
        w.editMapLight = static_cast<int32_t>(r[3].uw[0]);
        if (w.editMapLight < 0)
            w.editMapLight = 0;
        r[3].ud[0] = w.editMapLight < 12 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = 11;
            w.editMapLight = 11;
        }
    }

    // void CommandAMBIENT(void **args): the light's ambient colour (+0x70).
    DC_ROUTINE(0x174b60, "CommandAMBIENT__FPPv", leaf, none)
    {
        colour(call, 0x70);
    }

    // void CommandLIGHT_C(void **args): the light's direction (x, y, z normalized; args 0..2) and colour (args 3..5)
    // for its lamp args[6] (1..4): the direction's parts at +0x130 + 0x10 each, the colour at +0x430, 128 its alpha.
    DC_ROUTINE(0x174be0, "CommandLIGHT_C__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        const World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        if (call.from != 0x174c4c)
        {
            call.open(0x70, saves);
            r[20] = r[4];
            r[16].ud[0] = sx(word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x18)));
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60) = word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
            r[17].ud[0] = sx(call.sp() + 0x64);
            DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = word(call, DC_ELEMENT(InfoArgs, args, call.ram, r[4].uw[0] + 4));
            r[2].ud[0] = sx(DC_ELEMENT(InfoArgs, args, call.ram, r[4].uw[0] + 8));
            f[0] = word(call, r[2].uw[0]);
            r[18].ud[0] = sx(call.sp() + 0x68);
            DC_MEMBER(FVector, z, call.ram, r[18].uw[0]) = f[0];
            r[19].ud[0] = sx(call.sp() + 0x6c);
            DC_MEMBER(FVector, w, call.ram, r[19].uw[0]) = 0;
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5] = r[4];
            if (call.callGuest(8, kNormalize, 0x174c4c))
                return;
        }
    {
        const uint32_t light = (static_cast<uint32_t>(w.editMapLight) << 6) + w.editMapInfo;
        f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.editMapLight) << 6);
        r[4].ud[0] = sx(light);
        r[3].ud[0] = sx(r[16].uw[0] - 1);
        r[6].ud[0] = sx(r[3].uw[0] << 2);
        r[4].ud[0] = sx(r[6].uw[0] + light);
        DC_ELEMENT(EditMapInfo, lampDirs, call.ram, r[4].uw[0] + 0x130) = f[0];
        for (uint32_t k = 0; k < 3; ++k)
        {
            f[0] = word(call, r[17 + k].uw[0]);
            r[5].ud[0] = get(w.editMapInfo);
            r[4].ud[0] = sx(r[6].uw[0] + light);
            DC_ELEMENT(EditMapInfo, lampDirs, call.ram, r[4].uw[0] + 0x140 + 0x10 * k) = f[0];
        }
        r[6].ud[0] = sx(r[3].uw[0] << 4);
        for (uint32_t k = 0; k < 3; ++k)
        {
            const uint32_t at = DC_ELEMENT(InfoArgs, args, call.ram, r[20].uw[0] + 0xc + 4 * k);
            f[0] = word(call, at);
            if (k == 0)
            {
                r[5].ud[0] = get(w.editMapInfo);
                r[4].ud[0] = sx(light);
            }
            else
                r[4].ud[0] = get(w.editMapInfo);
            r[3].ud[0] = sx(r[6].uw[0] + light);
            DC_ELEMENT(EditMapInfo, lampColors, call.ram, r[3].uw[0] + 0x430 + 4 * k) = f[0];
        }
        r[5].ud[0] = 0x43000000;
        r[4].ud[0] = get(w.editMapInfo);
        r[3].ud[0] = sx(r[6].uw[0] + light);
        DC_ELEMENT(EditMapInfo, lampColors, call.ram, r[3].uw[0] + 0x43c) = 0x43000000; // 128.0f
    }
        call.close(0x70, saves);
    }
    DC_RESUMES(0x174be0, 0x174c4c);

    // void CommandFOG(void **args): the light's fog (20 bytes at +0x8B0): near, far, its colour's three bytes, and
    // two floats.
    DC_ROUTINE(0x174d70, "CommandFOG__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        const World &w = world();
        const uint32_t args = r[4].uw[0];
        static constexpr uint32_t kTo[7] = {0x8b0, 0x8b4, 0x8b8, 0x8b9, 0x8ba, 0x8bc, 0x8c0};
        for (uint32_t k = 0; k < 7; ++k)
        {
            r[3].ud[0] = sx(word(call, args + 4 * k));
            const bool isByte = k >= 2 && k <= 4;
            if (isByte)
                r[7].ud[0] = byte(call, r[3].uw[0]);
            else
                f[0] = word(call, r[3].uw[0]);
            const bool last = k == 6;
            r[last ? 5 : 6].ud[0] = get(w.editMapInfo);
            r[last ? 4 : 5].ud[0] = get(w.editMapLight);
            r[3].ud[0] = sx(static_cast<uint32_t>(w.editMapLight) * 20 + w.editMapInfo);
            if (isByte)
                byte(call, r[3].uw[0] + kTo[k]) = static_cast<uint8_t>(r[7].uw[0]);
            else
                word(call, r[3].uw[0] + kTo[k]) = f[0];
        }
    }

    // void CommandBG_COL(void **args): the light's background colour (+0x730).
    DC_ROUTINE(0x174e80, "CommandBG_COL__FPPv", leaf, none)
    {
        colour(call, 0x730);
    }

    // void CommandBG_COL2(void **args): the light's second background colour (+0x7F0).
    DC_ROUTINE(0x174f00, "CommandBG_COL2__FPPv", leaf, none)
    {
        colour(call, 0x7f0);
    }

    // void CommandDOF(void **args): the depth of field (+0x183D0): two times (ConvertTime of args 0 and 1), then an
    // int, two floats and two ints.
    DC_ROUTINE(0x174f80, "CommandDOF__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        const World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x174fa0: goto first;
        case 0x174fc0: goto second;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, kConvertTime, 0x174fa0))
            return;
    first:
        r[2].ud[0] = get(w.editMapInfo);
        r[1].ud[0] = sx(w.editMapInfo + 0x20000);
        word(call, w.editMapInfo + 0x183d0) = f[0];
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 4));
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, kConvertTime, 0x174fc0))
            return;
    second:
    {
        r[3].ud[0] = get(w.editMapInfo);
        r[1].ud[0] = sx(w.editMapInfo + 0x20000);
        word(call, w.editMapInfo + 0x183d4) = f[0];
        struct Field { uint32_t from, to; bool isInt; };
        static constexpr Field kFields[5] = {{8, 0x183e0, true}, {0xc, 0x183d8, false}, {0x10, 0x183dc, false},
                                             {0x14, 0x183e4, true}, {0x18, 0x183e8, true}};
        for (const Field &field : kFields)
        {
            r[3].ud[0] = sx(word(call, r[16].uw[0] + field.from));
            if (field.isInt)
                r[4].ud[0] = sx(word(call, r[3].uw[0]));
            else
                f[0] = word(call, r[3].uw[0]);
            r[3].ud[0] = get(w.editMapInfo);
            r[1].ud[0] = sx(w.editMapInfo + 0x20000);
            word(call, w.editMapInfo + field.to) = field.isInt ? r[4].uw[0] : f[0];
        }
    }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x174f80, 0x174fa0, 0x174fc0);

    // void CommandIMGSub(int a, int b, char *name): the next image (72 bytes at +0x9E0): a and b at +0x40 / +0x44,
    // its file the map's folder + name.
    DC_ROUTINE(0x175060, "CommandIMGSub__FiiPc", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        if (call.from == 0x1750d8)
            goto named;
        call.open(0x10, {{31, 0}});
        r[7] = r[6];
        r[6].ud[0] = get(w.editMapInfo);
        r[3].ud[0] = get(w.editMapImages);
        r[2].ud[0] = sx(static_cast<uint32_t>(w.editMapImages) * 72 + w.editMapInfo);
        word(call, r[2].uw[0] + 0xa20) = r[4].uw[0];
        r[4].ud[0] = get(w.editMapInfo);
        word(call, r[2].uw[0] + 0xa24) = r[5].uw[0];
        r[2].ud[0] = sx(static_cast<uint32_t>(w.editMapImages) * 9);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.editMapImages) * 72);
        pathArgs(call, w.editMapInfo + r[3].uw[0] + 0x9e0);
        if (call.callGuest(8, kSprintf, 0x1750d8))
            return;
    named:
        ++w.editMapImages;
        r[3].ud[0] = get(w.editMapImages);
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x175060, 0x1750d8);

    // void CommandSKY(void **args): sky 1..5 (248 bytes each at +0x1BF0) named, made the current owner.
    DC_ROUTINE(0x1752b0, "CommandSKY__FPPv", calls, none)
    {
        skyCommand(call, 5, 0x1bf0, 0x175318);
    }
    DC_RESUMES(0x1752b0, 0x175318);

    // void CommandSUN(void **args): sun 1..4 (248 bytes each at +0x20C8) named, made the current owner.
    DC_ROUTINE(0x175350, "CommandSUN__FPPv", calls, none)
    {
        skyCommand(call, 4, 0x20c8, 0x1753b8);
    }
    DC_RESUMES(0x175350, 0x1753b8);

    // void CommandGROUND(void **args): the next model (0x2D8 bytes at +0x25A0), kind 1.
    DC_ROUTINE(0x1753f0, "CommandGROUND__FPPv", calls, none)
    {
        modelCommand(call, 1, 0x175434, 0x17546c);
    }
    DC_RESUMES(0x1753f0, 0x175434, 0x17546c);

    // void CommandBUILD(void **args): the next model, kind 2.
    DC_ROUTINE(0x175540, "CommandBUILD__FPPv", calls, none)
    {
        modelCommand(call, 2, 0x175584, 0x1755bc);
    }
    DC_RESUMES(0x175540, 0x175584, 0x1755bc);

    // void CommandWATER(void **args): the next model, kind 0x15.
    DC_ROUTINE(0x175690, "CommandWATER__FPPv", calls, none)
    {
        modelCommand(call, 0x15, 0x1756d4, 0x17570c);
    }
    DC_RESUMES(0x175690, 0x1756d4, 0x17570c);

    // void CommandWATER_SURFACE(void **args): the next of 8 water surfaces (192 bytes at +0x17CD0): its name, two
    // ints, three vectors (w 1.0), a fourth, six ints; the current parts number noted (+0x18); the last surface kept.
    DC_ROUTINE(0x1757e0, "CommandWATER_SURFACE__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        if (call.from == 0x17583c)
            goto named;
        call.open(0x30, saves);
        r[17] = r[4];
        r[4].ud[0] = get(w.editMapWaterSurfaces);
        r[1].ud[0] = w.editMapWaterSurfaces < 8 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto done;
        r[3].ud[0] = sx(r[4].uw[0] * 192);
        r[1].ud[0] = 0x17cd0;
        r[16].ud[0] = sx((w.editMapInfo + r[3].uw[0]) + 0x17cd0);
        r[2].ud[0] = sx(r[4].uw[0] + 1);
        w.editMapWaterSurfaces = static_cast<int32_t>(r[2].uw[0]);
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[17].uw[0]));
        r[4] = r[16];
        if (call.callGuest(8, kStrcpy, 0x17583c))
            return;
    named:
    {
        struct Field { uint32_t from, to; bool isInt; };
        static constexpr Field kFields[] = {
            {0x4, 0x10, true},   {0x8, 0x14, true},   {0xc, 0x20, false},  {0x10, 0x24, false}, {0x14, 0x28, false},
            {0x18, 0x30, false}, {0x1c, 0x34, false}, {0x20, 0x38, false}, {0x24, 0x40, false}, {0x28, 0x44, false},
            {0x2c, 0x48, false}, {0x30, 0x60, false}, {0x34, 0x64, false}, {0x38, 0x68, false}, {0x3c, 0x6c, false},
            {0x40, 0x50, true},  {0x44, 0x54, true},  {0x48, 0x58, true},  {0x4c, 0x70, true},  {0x50, 0x74, true},
            {0x54, 0x78, true}};
        const uint32_t s = r[16].uw[0];
        for (const Field &field : kFields)
        {
            r[3].ud[0] = sx(word(call, r[17].uw[0] + field.from));
            if (field.isInt)
            {
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
                word(call, s + field.to) = r[3].uw[0];
            }
            else
            {
                f[0] = word(call, r[3].uw[0]);
                word(call, s + field.to) = f[0];
            }
            if (field.to == 0x28 || field.to == 0x38 || field.to == 0x48)
            {
                r[4].ud[0] = 0x3f800000;
                word(call, s + field.to + 4) = 0x3f800000; // 1.0f
            }
        }
        r[3].ud[0] = get(w.editMapPartsNo);
        word(call, s + 0x18) = r[3].uw[0];
        w.editMapWaterSurface = s;
    }
    done:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1757e0, 0x17583c);

    // void CommandWATER_SHAKE(void **args): the last surface's first free shake (16 bytes from +0x80; free when its
    // two floats are 0): two ints as floats, then args 3 and 2.
    DC_ROUTINE(0x175970, "CommandWATER_SHAKE__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        if (call.from != 0x175980)
        {
            r[6].ud[0] = get(world().editMapWaterSurface);
            if (r[6].ud[0] == 0)
                return;
            r[3] = {};
        }
    shake:
        r[5].ud[0] = sx((r[3].uw[0] << 4) + r[6].uw[0]);
        f[0] = word(call, r[5].uw[0] + 0x8c);
        f[1] = 0;
        {
            bool free = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(free);
            if (free)
            {
                f[0] = word(call, r[5].uw[0] + 0x88);
                free = bozo::ps2f::eq(f[1], f[0]);
                call.leaveCondition(free);
            }
            if (free)
            {
                static constexpr uint32_t kFrom[4] = {0, 4, 0xc, 8};
                for (uint32_t k = 0; k < 4; ++k)
                {
                    r[3].ud[0] = sx(word(call, r[4].uw[0] + kFrom[k]));
                    f[0] = word(call, r[3].uw[0]);
                    if (k < 2)
                        f[0] = bozo::ps2f::fromInt(f[0]);
                    word(call, r[5].uw[0] + 0x80 + 4 * k) = f[0];
                }
                return;
            }
        }
        r[3].ud[0] = sx(r[3].uw[0] + 1);
        if (call.checkpoint(32, 0x175980))
            return;
        goto shake;
    }
    DC_RESUMES(0x175970, 0x175980);

    // void CommandEDITAREA(void **args): edit area args[0] (92 bytes at +0xDBA0): its file, two ints and five
    // floats.
    DC_ROUTINE(0x175a10, "CommandEDITAREA__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        if (call.from == 0x175a7c)
            goto props;
        call.open(0x30, saves);
        r[17] = r[4];
        r[5].ud[0] = sx(arg(call, r[4].uw[0], 0) * 92);
        r[16].ud[0] = sx((world().editMapInfo + r[5].uw[0]) + 0xdba0);
        r[7].ud[0] = sx(word(call, r[4].uw[0] + 4));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
        if (r[3].ud[0] == 0)
        {
            byte(call, r[16].uw[0]) = 0;
            goto props;
        }
        pathArgs(call, r[16].uw[0]);
        if (call.callGuest(8, kSprintf, 0x175a7c))
            return;
    props:
        for (uint32_t k = 0; k < 7; ++k)
        {
            r[3].ud[0] = sx(word(call, r[17].uw[0] + 8 + 4 * k));
            if (k < 2)
            {
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
                word(call, r[16].uw[0] + 0x40 + 4 * k) = r[3].uw[0];
            }
            else
            {
                f[0] = word(call, r[3].uw[0]);
                word(call, r[16].uw[0] + 0x40 + 4 * k) = f[0];
            }
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x175a10, 0x175a7c);

    // void CommandBLD_PARTS(void **args): building part args[0] (0..23; 0x2D8 bytes at +0xDD10), kinds 2, 0.
    DC_ROUTINE(0x175c90, "CommandBLD_PARTS__FPPv", calls, none)
    {
        partsCommand(call, {0x175d10, 0x175d20, 0, 24, true, false, 2, 0});
    }
    DC_RESUMES(0x175c90, 0x175d10, 0x175d20);

    // void CommandGRD_PARTS(void **args): ground part args[0], kinds 1, 0.
    DC_ROUTINE(0x175d80, "CommandGRD_PARTS__FPPv", calls, none)
    {
        partsCommand(call, {0x175e00, 0x175e10, 0, 24, true, false, 1, 0});
    }
    DC_RESUMES(0x175d80, 0x175e00, 0x175e10);

    // void CommandPARTS_INFO(void **args): the current parts number's info (292 bytes at +0x12150): its width and
    // depth, its layout (32 halves: '0'..'9' as 0..9, 'x' 0x80, 'd' 0x81, up to width x depth of them), an int and six
    // (int, name) pairs.
    DC_ROUTINE(0x175e70, "CommandPARTS_INFO__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x175f04: goto clear;
        case 0x175f28: goto layout;
        case 0x175ffc: goto pair;
        case 0x176044: goto named;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[4].ud[0] = get(world().editMapPartsNo);
        if (sd(r[4].ud[0]) < 0)
            goto done;
        r[3].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] == 0)
            goto done;
        r[4].ud[0] = sx(r[4].uw[0] * 292);
        r[1].ud[0] = 0x12150;
        r[16].ud[0] = sx((world().editMapInfo + r[4].uw[0]) + 0x12150);
        r[3].ud[0] = sx(arg(call, r[19].uw[0], 0));
        DC_MEMBER(InitPartsInfo, width, call.ram, r[16].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(arg(call, r[19].uw[0], 1));
        DC_MEMBER(InitPartsInfo, depth, call.ram, r[16].uw[0] + 0x4) = r[3].uw[0];
        r[5] = {}, r[6] = {};
        r[7].ud[0] = sx(word(call, r[19].uw[0] + 8));
        r[4] = {};
        goto clearTest;
    clear:
        r[3].ud[0] = sx((r[4].uw[0] << 1) + r[16].uw[0]);
        half(call, r[3].uw[0] + 8) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    clearTest:
        r[3].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x175f04))
                return;
            goto clear;
        }
        goto layoutTest;
    layout:
    {
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(r[3].ud[0] << 56) >> 56);
        bool set = true;
        r[3].ud[0] = sd(r[4].ud[0]) < 48 ? 1 : 0;
        if (r[3].ud[0] == 0 && (r[1].ud[0] = sd(r[4].ud[0]) < 58 ? 1 : 0) != 0)
            r[4].ud[0] = sx(r[4].uw[0] - 48); // '0'..'9'
        else if ((r[3].ud[0] = 0x78) == r[4].ud[0])
            r[4].ud[0] = 0x80; // 'x'
        else if ((r[3].ud[0] = 0x64) == r[4].ud[0])
            r[4].ud[0] = 0x81; // 'd'
        else
            set = false;
        if (set)
        {
            r[3].ud[0] = sx((r[6].uw[0] << 1) + r[16].uw[0]);
            half(call, r[3].uw[0] + 8) = static_cast<uint16_t>(r[4].uw[0]);
            r[6].ud[0] = sx(r[6].uw[0] + 1);
        }
        r[4].ud[0] = sx(DC_MEMBER(InitPartsInfo, width, call.ram, r[16].uw[0]));
        r[3].ud[0] = sx(DC_MEMBER(InitPartsInfo, depth, call.ram, r[16].uw[0] + 0x4));
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
        r[1].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto pairs;
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    }
    layoutTest:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0] + r[5].uw[0])));
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x175f28))
                return;
            goto layout;
        }
    pairs:
        r[3].ud[0] = sx(arg(call, r[19].uw[0], 3));
        DC_MEMBER(InitPartsInfo, word48, call.ram, r[16].uw[0] + 0x48) = r[3].uw[0];
        r[17].ud[0] = 4;
        r[18] = {};
        goto pairTest;
        for (;;)
        {
        pair:
            word(call, ((r[18].uw[0] << 2) + r[16].uw[0]) + 0x4c) = word(call, word(call, r[19].uw[0] + (r[17].uw[0] << 2)));
            r[17].ud[0] = sx(r[17].uw[0] + 1);
            r[3].ud[0] = sx(r[16].uw[0] + (r[18].uw[0] << 5));
            r[2] = r[17];
            r[17].ud[0] = sx(r[17].uw[0] + 1);
            r[2].ud[0] = sx(r[19].uw[0] + (r[2].uw[0] << 2));
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            r[4].ud[0] = sx(r[3].uw[0] + 0x64);
            if (call.callGuest(8, kStrcpy, 0x176044))
                return;
        named:
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        pairTest:
            r[3].ud[0] = sd(r[18].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x175ffc))
                return;
        }
    done:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x175e70, 0x175f04, 0x175f28, 0x175ffc, 0x176044);

    // void CommandROAD_PARTS(void **args): road part args[0], kinds 1, 1.
    DC_ROUTINE(0x176080, "CommandROAD_PARTS__FPPv", calls, none)
    {
        partsCommand(call, {0x176100, 0x176110, 0, 24, true, false, 1, 1});
    }
    DC_RESUMES(0x176080, 0x176100, 0x176110);

    // void CommandROAD(void **args): road args[0] (0..5; 0x2D8 bytes at +0x13CB0; the parts number kept), kinds 1, 1.
    DC_ROUTINE(0x176170, "CommandROAD__FPPv", calls, none)
    {
        partsCommand(call, {0x1761f0, 0x176200, 0, 6, false, true, 1, 1});
    }
    DC_RESUMES(0x176170, 0x1761f0, 0x176200);

    // void CommandRIVER_PARTS(void **args): river part args[0], kinds 1, 2.
    DC_ROUTINE(0x176260, "CommandRIVER_PARTS__FPPv", calls, none)
    {
        partsCommand(call, {0x1762e0, 0x1762f0, 0, 24, true, false, 1, 2});
    }
    DC_RESUMES(0x176260, 0x1762e0, 0x1762f0);

    // void CommandRIVER(void **args): river args[0] (0..15; 0x2D8 bytes at +0x14DC0): its model, an int, a float,
    // kinds 1 (river 7: 0x15) and 2 (river 6: 3); rivers 0..7 a second file (+0x1C0) and made the current owner.
    DC_ROUTINE(0x176350, "CommandRIVER__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1763d4: goto named;
        case 0x1763e4: goto props;
        case 0x17647c: goto owner;
        default: break;
        }
        call.open(0xc0, saves);
        r[18] = r[4];
        r[16].ud[0] = sx(arg(call, r[4].uw[0], 0));
        if (sd(r[16].ud[0]) < 0)
            goto done;
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] == 0)
            goto done;
        r[3].ud[0] = 0x2d8;
        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
        r[1].ud[0] = 0x14dc0;
        r[17].ud[0] = sx((w.editMapInfo + r[4].uw[0]) + 0x14dc0);
        r[7].ud[0] = sx(word(call, r[18].uw[0] + 4));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
        if (r[3].ud[0] == 0)
        {
            DC_FIELD(MapPartsInfo, names[0].first, call.ram, r[17].uw[0]) = 0;
            goto props;
        }
        pathArgs(call, call.sp() + 0x40);
        if (call.callGuest(8, kSprintf, 0x1763d4))
            return;
    named:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, kGenMdsName, 0x1763e4))
            return;
    props:
        r[3].ud[0] = sx(arg(call, r[18].uw[0], 2));
        DC_FIELD(MapPartsInfo, arg240, call.ram, r[17].uw[0]) = r[3].uw[0];
        f[0] = word(call, DC_MEMBER(InfoArgs, args[0], call.ram, r[18].uw[0] + 0xc));
        DC_FIELD(MapPartsInfo, float264, call.ram, r[17].uw[0]) = f[0];
        DC_FIELD(MapPartsInfo, kind, call.ram, r[17].uw[0]) = 1;
        r[3].ud[0] = 7;
        if (r[16].ud[0] == 7)
        {
            r[3].ud[0] = 0x15;
            DC_FIELD(MapPartsInfo, kind, call.ram, r[17].uw[0]) = 0x15;
        }
        DC_FIELD(MapPartsInfo, subKind, call.ram, r[17].uw[0]) = 2;
        r[3].ud[0] = 6;
        if (r[16].ud[0] == 6)
        {
            r[3].ud[0] = 3;
            DC_FIELD(MapPartsInfo, subKind, call.ram, r[17].uw[0]) = 3;
        }
        r[3].ud[0] = sx(r[16].uw[0] + 8);
        r[1].ud[0] = sd(r[3].ud[0]) < 16 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto done;
        r[7].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[18].uw[0] + 0x10));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
        if (r[3].ud[0] == 0)
        {
            DC_MEMBER(MapPartsInfo, names[7].first, call.ram, r[17].uw[0] + 0x1c0) = 0;
            goto owner;
        }
        pathArgs(call, r[17].uw[0] + 0x1c0);
        if (call.callGuest(8, kSprintf, 0x17647c))
            return;
    owner:
        w.editMapSky = 0, w.editMapModel = 0, w.editMapPart = r[17].uw[0];
    done:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x176350, 0x1763d4, 0x1763e4, 0x17647c);

    // void CommandBRIDGE_PARTS(void **args): bridge part args[0], kinds 1, 3.
    DC_ROUTINE(0x1764b0, "CommandBRIDGE_PARTS__FPPv", calls, none)
    {
        partsCommand(call, {0x176530, 0x176540, 0, 24, true, false, 1, 3});
    }
    DC_RESUMES(0x1764b0, 0x176530, 0x176540);

    // void CommandLAKE_PARTS(void **args): lake part args[0] with its second file (+0x1C0), kinds 1, 4.
    DC_ROUTINE(0x1765a0, "CommandLAKE_PARTS__FPPv", calls, none)
    {
        partsCommand(call, {0x176620, 0x176630, 0x176650, 24, true, false, 1, 4});
    }
    DC_RESUMES(0x1765a0, 0x176620, 0x176630, 0x176650);

    // void CommandON_RIVER_PARTS(void **args): on-river part args[0] with its second file, kinds 1, 5.
    DC_ROUTINE(0x1766b0, "CommandON_RIVER_PARTS__FPPv", calls, none)
    {
        partsCommand(call, {0x176730, 0x176740, 0x176760, 24, true, false, 1, 5});
    }
    DC_RESUMES(0x1766b0, 0x176730, 0x176740, 0x176760);

    // void CommandOBJ_ANIME(void **args): the next of 128 object animations (144 bytes at +0x1A260; "obj_anime
    // over!!!" past them): its kind (0..3, else nothing more), an int, its name, three vectors; its number put in the
    // current owner's first free slot (sky +0x98, model or part +0x268; 8 halves), then counted.
    DC_ROUTINE(0x1767c0, "CommandOBJ_ANIME__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1767f8: goto done;
        case 0x176868: goto named;
        case 0x176910: goto slot;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[4].ud[0] = get(w.editMapObjAnimes);
        r[3].ud[0] = w.editMapObjAnimes < 128 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29a830; // "obj_anime over!!!\n"
            if (call.callGuest(8, kPrintf, 0x1767f8))
                return;
            goto done;
        }
        r[3].ud[0] = sx(r[4].uw[0] * 9);
        r[4].ud[0] = sx(r[4].uw[0] * 144);
        r[1].ud[0] = 0x1a260;
        r[16].ud[0] = sx((w.editMapInfo + r[4].uw[0]) + 0x1a260);
        r[3].ud[0] = sx(arg(call, r[18].uw[0], 0));
        DC_MEMBER(ObjAnimeSeq, type, call.ram, r[16].uw[0] + 0x10) = r[3].uw[0];
        if (sd(r[3].ud[0]) < 0)
            goto done;
        r[3].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] == 0)
            goto done;
        r[2].ud[0] = sx(arg(call, r[18].uw[0], 1));
        DC_MEMBER(ObjAnimeSeq, mode, call.ram, r[16].uw[0] + 0x14) = r[2].uw[0];
        r[5].ud[0] = sx(word(call, r[18].uw[0] + 8));
        r[4] = r[16];
        if (call.callGuest(8, kStrcpy, 0x176868))
            return;
    named:
    {
        static constexpr uint32_t kTo[9] = {0x20, 0x24, 0x28, 0x40, 0x44, 0x48, 0x30, 0x34, 0x38};
        for (uint32_t k = 0; k < 9; ++k)
        {
            r[3].ud[0] = sx(word(call, r[18].uw[0] + 0xc + 4 * k));
            f[0] = word(call, r[3].uw[0]);
            word(call, r[16].uw[0] + kTo[k]) = f[0];
        }
        r[3].ud[0] = get(w.editMapSky);
        if (r[3].ud[0] != 0)
            r[17].ud[0] = sx(r[3].uw[0] + 0x98);
        r[3].ud[0] = get(w.editMapModel);
        if (r[3].ud[0] != 0)
            r[17].ud[0] = sx(r[3].uw[0] + 0x268);
        r[3].ud[0] = get(w.editMapPart);
        if (r[3].ud[0] != 0)
            r[17].ud[0] = sx(r[3].uw[0] + 0x268);
        r[4] = {};
        goto slotTest;
    }
    slot:
        r[5].ud[0] = sx(r[17].uw[0] + (r[4].uw[0] << 1));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(half(call, r[5].uw[0]))));
        if (sd(r[3].ud[0]) <= 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(w.editMapObjAnimes)));
            half(call, r[5].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            goto counted;
        }
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    slotTest:
        r[3].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x176910))
                return;
            goto slot;
        }
    counted:
        ++w.editMapObjAnimes;
        r[3].ud[0] = get(w.editMapObjAnimes);
    done:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1767c0, 0x1767f8, 0x176868, 0x176910);

    // void CommandENTRANCE(void **args): an entrance (144 bytes at +0x23260; "event over!!!" past 256) into the slot
    // before the count's: kind 1, the last map jump's name and target, its side ('L' / 'l' -1, 'R' / 'r' 1, else 0),
    // three vectors (point, turn, size: + 0x50, + 0x70, + 0x60); unless a sky is the current owner, its number put in
    // the model's or part's first free slot (+0x2C8) and the count back up.
    DC_ROUTINE(0x1769b0, "CommandENTRANCE__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1769ec: goto done;
        case 0x176a40: goto named;
        case 0x176b44: goto slot;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[3].ud[0] = get(w.editMapEntrances);
        r[2].ud[0] = w.editMapEntrances < 256 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29a848; // "event over!!!\n"
            if (call.callGuest(8, kPrintf, 0x1769ec))
                return;
            goto done;
        }
        w.editMapEntrances = static_cast<int32_t>(r[3].uw[0] - 1);
        r[3].ud[0] = get(w.editMapEntrances);
        r[2].ud[0] = sx(r[3].uw[0] * 9);
        r[3].ud[0] = sx(r[3].uw[0] * 144);
        r[1].ud[0] = 0x23260;
        r[16].ud[0] = sx((w.editMapInfo + r[3].uw[0]) + 0x23260);
        r[2].ud[0] = 1;
        DC_FIELD(EdEventPoint, kind, call.ram, r[16].uw[0]) = 1;
        r[19].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[18].uw[0]));
        r[4].ud[0] = sx(r[16].uw[0] + 0x30);
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = sx(kJumpName);
        if (call.callGuest(8, kStrcpy, 0x176a40))
            return;
    named:
    {
        r[3].ud[0] = get(w.editMapJumpTarget);
        DC_FIELD(EdEventPoint, target, call.ram, r[16].uw[0]) = r[3].uw[0];
        DC_FIELD(EdEventPoint, side, call.ram, r[16].uw[0]) = 0;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[19].uw[0])));
        const uint64_t side = r[4].ud[0];
        if ((r[3].ud[0] = 0x4c, side == 0x4c) || (r[3].ud[0] = 0x6c, side == 0x6c))
        {
            r[3].ud[0] = sx(0xffffffffu);
            DC_FIELD(EdEventPoint, side, call.ram, r[16].uw[0]) = 0xffffffff;
        }
        else if ((r[3].ud[0] = 0x52, side == 0x52) || (r[3].ud[0] = 0x72, side == 0x72))
        {
            r[3].ud[0] = 1;
            DC_FIELD(EdEventPoint, side, call.ram, r[16].uw[0]) = 1;
        }
        static constexpr uint32_t kTo[9] = {0x50, 0x54, 0x58, 0x70, 0x74, 0x78, 0x60, 0x64, 0x68};
        for (uint32_t k = 0; k < 9; ++k)
        {
            r[3].ud[0] = sx(word(call, r[18].uw[0] + 4 + 4 * k));
            f[0] = word(call, r[3].uw[0]);
            word(call, r[16].uw[0] + kTo[k]) = f[0];
        }
        r[3].ud[0] = get(w.editMapSky);
        if (r[3].ud[0] != 0)
            goto done;
        r[3].ud[0] = get(w.editMapModel);
        if (r[3].ud[0] != 0)
            r[17].ud[0] = sx(r[3].uw[0] + 0x2c8);
        r[3].ud[0] = get(w.editMapPart);
        if (r[3].ud[0] != 0)
            r[17].ud[0] = sx(r[3].uw[0] + 0x2c8);
        r[4] = {};
        goto slotTest;
    }
    slot:
        r[5].ud[0] = sx(r[17].uw[0] + (r[4].uw[0] << 1));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(half(call, r[5].uw[0]))));
        if (sd(r[3].ud[0]) <= 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(w.editMapEntrances)));
            half(call, r[5].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            goto counted;
        }
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    slotTest:
        r[3].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x176b44))
                return;
            goto slot;
        }
    counted:
        ++w.editMapEntrances;
        r[3].ud[0] = get(w.editMapEntrances);
    done:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1769b0, 0x1769ec, 0x176a40, 0x176b44);

    // void CommandMAPJUMP(void **args): the map jump's target (args[0]) and name (args[1], at 0x1D19B30) noted; an
    // entrance for it at the count (kind 1, the name and target, 10.0 its size), its number in the model's or part's
    // first free slot, counted.
    DC_ROUTINE(0x176bb0, "CommandMAPJUMP__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x176be0: goto noted;
        case 0x176c00: goto done;
        case 0x176c44: goto named;
        case 0x176c8c: goto slot;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = sx(arg(call, r[4].uw[0], 0));
        w.editMapJumpTarget = static_cast<int32_t>(r[2].uw[0]);
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 4));
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = sx(kJumpName);
        if (call.callGuest(8, kStrcpy, 0x176be0))
            return;
    noted:
        r[3].ud[0] = get(w.editMapEntrances);
        r[2].ud[0] = w.editMapEntrances < 256 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29a848; // "event over!!!\n"
            if (call.callGuest(8, kPrintf, 0x176c00))
                return;
            goto done;
        }
        r[2].ud[0] = sx(r[3].uw[0] * 9);
        r[3].ud[0] = sx(r[3].uw[0] * 144);
        r[1].ud[0] = 0x23260;
        r[17].ud[0] = sx((w.editMapInfo + r[3].uw[0]) + 0x23260);
        r[2].ud[0] = 1;
        DC_FIELD(EdEventPoint, kind, call.ram, r[17].uw[0]) = 1;
        r[4].ud[0] = sx(r[17].uw[0] + 0x30);
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = sx(kJumpName);
        if (call.callGuest(8, kStrcpy, 0x176c44))
            return;
    named:
        r[3].ud[0] = get(w.editMapJumpTarget);
        DC_FIELD(EdEventPoint, target, call.ram, r[17].uw[0]) = r[3].uw[0];
        DC_FIELD(EdEventPoint, side, call.ram, r[17].uw[0]) = 0;
        r[3].ud[0] = 0x41200000; // 10.0f
        DC_FIELD(EdEventPoint, size.x, call.ram, r[17].uw[0]) = 0x41200000;
        DC_FIELD(EdEventPoint, size.y, call.ram, r[17].uw[0]) = 0x41200000;
        DC_FIELD(EdEventPoint, size.z, call.ram, r[17].uw[0]) = 0x41200000;
        r[3].ud[0] = get(w.editMapModel);
        if (r[3].ud[0] != 0)
            r[16].ud[0] = sx(r[3].uw[0] + 0x2c8);
        r[3].ud[0] = get(w.editMapPart);
        if (r[3].ud[0] != 0)
            r[16].ud[0] = sx(r[3].uw[0] + 0x2c8);
        r[4] = {};
        goto slotTest;
    slot:
        r[5].ud[0] = sx(r[16].uw[0] + (r[4].uw[0] << 1));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(half(call, r[5].uw[0]))));
        if (sd(r[3].ud[0]) <= 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(w.editMapEntrances)));
            half(call, r[5].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            goto counted;
        }
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    slotTest:
        r[3].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x176c8c))
                return;
            goto slot;
        }
    counted:
        ++w.editMapEntrances;
        r[3].ud[0] = get(w.editMapEntrances);
    done:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x176bb0, 0x176be0, 0x176c00, 0x176c44, 0x176c8c);

    // void CommandPEOPLE(void **args): the next of 16 people (144 bytes at +0x18400): its number, name, four ints, a
    // float, its place (w 1.0), 0, a float, 0.
    DC_ROUTINE(0x176cf0, "CommandPEOPLE__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        if (call.from == 0x176d48)
            goto named;
        call.open(0x30, saves);
        if (!personHead(call))
            goto done;
        if (call.callGuest(8, kStrcpy, 0x176d48))
            return;
    named:
    {
        struct Field { uint32_t from, to; bool isInt; };
        static constexpr Field kFields[8] = {{0x4, 0x48, true},   {0x8, 0x4c, true},   {0xc, 0x50, true},
                                             {0x10, 0x54, true},  {0x14, 0x58, false}, {0x18, 0x70, false},
                                             {0x1c, 0x74, false}, {0x20, 0x78, false}};
        const uint32_t p = r[16].uw[0];
        for (const Field &field : kFields)
        {
            r[3].ud[0] = sx(word(call, r[17].uw[0] + field.from));
            if (field.isInt)
            {
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
                word(call, p + field.to) = r[3].uw[0];
            }
            else
            {
                f[0] = word(call, r[3].uw[0]);
                word(call, p + field.to) = f[0];
            }
        }
        r[3].ud[0] = 0x3f800000;
        DC_MEMBER(VillagerInfo, pos.w, call.ram, p + 0x7c) = 0x3f800000; // 1.0f
        DC_MEMBER(VillagerInfo, rot.x, call.ram, p + 0x80) = 0;
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x24));
        f[0] = word(call, r[3].uw[0]);
        DC_MEMBER(VillagerInfo, rot.y, call.ram, p + 0x84) = f[0];
        DC_MEMBER(VillagerInfo, rot.z, call.ram, p + 0x88) = 0;
        ++w.editMapPeople;
        r[3].ud[0] = get(w.editMapPeople);
    }
    done:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x176cf0, 0x176d48);

    // void CommandTIME_TABLE_NO(void **args): the timetable the next TIME_TABLEs fill (0..6, else 0).
    DC_ROUTINE(0x176df0, "CommandTIME_TABLE_NO__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        if (sd(r[4].ud[0]) < 0)
            r[4] = {};
        else if ((r[3].ud[0] = sd(r[4].ud[0]) < 7 ? 1 : 0) == 0)
            r[4] = {};
        world().editMapTimeTable = static_cast<int32_t>(r[4].uw[0]);
    }

    // void CommandTIME_TABLE(void **args): entry args[0] of the timetable (64 bytes; 768 a table, from +0x18D00):
    // its 16 words -1, then args 1..6.
    DC_ROUTINE(0x176e20, "CommandTIME_TABLE__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        const World &w = world();
        switch (call.from)
        {
        case 0x176e68: goto clear;
        case 0x176e94: goto copy;
        default: break;
        }
        r[3].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[6].ud[0] = sx(word(call, r[3].uw[0]));
        if (sd(r[6].ud[0]) < 0)
            return;
        r[5].ud[0] = get(w.editMapTimeTable);
        r[3].ud[0] = sx(r[5].uw[0] * 3);
        r[5].ud[0] = sx(w.editMapInfo + r[5].uw[0] * 768);
        r[3].ud[0] = sx(r[5].uw[0] + (r[6].uw[0] << 6));
        r[1].ud[0] = 0x18d00;
        r[6].ud[0] = sx(r[3].uw[0] + 0x18d00);
        r[7] = {};
        goto clearTest;
    clear:
        r[5].ud[0] = sx(0xffffffffu);
        r[3].ud[0] = sx(r[6].uw[0] + (r[7].uw[0] << 2));
        DC_ELEMENT(EditMapInfo, timeTables, call.ram, r[3].uw[0]) = 0xffffffff;
        r[7].ud[0] = sx(r[7].uw[0] + 1);
    clearTest:
        r[3].ud[0] = sd(r[7].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x176e68))
                return;
            goto clear;
        }
        r[7] = {};
        goto copyTest;
        for (;;)
        {
        copy:
            r[8].ud[0] = sx(r[7].uw[0] << 2);
            r[5].ud[0] = sx(word(call, word(call, r[8].uw[0] + r[4].uw[0] + 4)));
            r[3].ud[0] = sx(r[6].uw[0] + r[8].uw[0]);
            DC_ELEMENT(EditMapInfo, timeTables, call.ram, r[3].uw[0]) = r[5].uw[0];
            r[7].ud[0] = sx(r[7].uw[0] + 1);
        copyTest:
            r[3].ud[0] = sd(r[7].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x176e94))
                return;
        }
    }
    DC_RESUMES(0x176e20, 0x176e68, 0x176e94);

    // void CommandTIME_STOP(void **args): the info's time stopped (+0x40).
    DC_ROUTINE(0x176ed0, "CommandTIME_STOP__FPPv", leaf, none)
    {
        flag(call, 0x40);
    }

    // void CommandSKY_FOLLOW(void **args): the sky's three follow flags (+0x1BE0).
    DC_ROUTINE(0x176ef0, "CommandSKY_FOLLOW__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        const World &w = world();
        const uint32_t args = r[4].uw[0];
        for (uint32_t k = 0; k < 3; ++k)
        {
            const int value = k == 2 ? 4 : 5;
            r[value].ud[0] = sx(word(call, word(call, args + 4 * k)));
            r[3].ud[0] = get(w.editMapInfo);
            word(call, w.editMapInfo + 0x1be0 + 4 * k) = r[value].uw[0];
        }
    }

    // void CommandSHADOW_LEVEL(void **args): the shadow's level (+0x183F4), two floats (+0x183EC) and two ints
    // (+0x183F8).
    DC_ROUTINE(0x176f30, "CommandSHADOW_LEVEL__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        const World &w = world();
        const uint32_t args = r[4].uw[0];
        struct Field { uint32_t to; int reg; }; // reg: the int's register, or -1 a float
        static constexpr Field kFields[5] = {{0x183f4, 5}, {0x183ec, -1}, {0x183f0, -1}, {0x183f8, 5}, {0x183fc, 4}};
        for (uint32_t k = 0; k < 5; ++k)
        {
            const Field &field = kFields[k];
            r[3].ud[0] = sx(word(call, args + 4 * k));
            if (field.reg >= 0)
                r[field.reg].ud[0] = sx(word(call, r[3].uw[0]));
            else
                f[0] = word(call, r[3].uw[0]);
            r[3].ud[0] = get(w.editMapInfo);
            r[1].ud[0] = sx(w.editMapInfo + 0x20000);
            word(call, w.editMapInfo + field.to) = field.reg >= 0 ? r[field.reg].uw[0] : f[0];
        }
    }

    // void CommandEDITAREA_RECT(void **args): the next of 8 edit area boxes (32 bytes at +0x182D0): VectorMaxMin of
    // its two corners (args 3..5 and 0..2).
    DC_ROUTINE(0x176fb0, "CommandEDITAREA_RECT__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        if (call.from == 0x177048)
            goto done;
        call.open(0x30, {{31, 0}});
        r[5].ud[0] = get(w.editMapAreaRects);
        r[1].ud[0] = w.editMapAreaRects < 8 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto done;
        r[1].ud[0] = 0x182d0;
        r[3].ud[0] = sx((w.editMapInfo + (r[5].uw[0] << 5)) + 0x182d0);
        r[2].ud[0] = sx(r[5].uw[0] + 1);
        w.editMapAreaRects = static_cast<int32_t>(r[2].uw[0]);
        for (uint32_t k = 0; k < 6; ++k)
        {
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 4 * k));
            f[0] = word(call, r[2].uw[0]);
            word(call, call.sp() + (k < 3 ? 0x20 + 4 * k : 0x10 + 4 * (k - 3))) = f[0];
        }
        r[4] = r[3];
        r[5].ud[0] = sx(r[3].uw[0] + 0x10);
        r[6].ud[0] = sx(call.sp() + 0x10);
        r[7].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, kVectorMaxMin, 0x177048))
            return;
    done:
        call.close(0x30, {{31, 0}});
    }
    DC_RESUMES(0x176fb0, 0x177048);

    // void CommandBGM_NO(void **args): the map's tune (+0x48), printed.
    DC_ROUTINE(0x177060, "CommandBGM_NO__FPPv", calls, none)
    {
        soundCommand(call, 0x48, 0x29a858, 0x177090); // "bgm = %d\n"
    }
    DC_RESUMES(0x177060, 0x177090);

    // void CommandSOUND_SET(void **args): the map's sound set (+0x4C), printed.
    DC_ROUTINE(0x1770a0, "CommandSOUND_SET__FPPv", calls, none)
    {
        soundCommand(call, 0x4c, 0x29a870, 0x1770d0); // "sound set = %d\n"
    }
    DC_RESUMES(0x1770a0, 0x1770d0);

    // void CommandREVERBE(void **args): the two reverbs: each a name looked up (strcasecmp) in the 11 names at
    // 0x269320 (else 0) with its depth; kept (+0x50 / +0x58, +0x54 / +0x5C) and printed.
    DC_ROUTINE(0x1770e0, "CommandREVERBE__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        const World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        uint32_t stage = 0;
        switch (call.from)
        {
        case 0x177108: goto compare;
        case 0x177114: goto compared;
        case 0x177178: stage = 1; goto compare;
        case 0x177184: stage = 1; goto compared;
        case 0x177208: goto printed;
        case 0x177238: goto done;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[16] = {};
        r[17].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        goto test;
    compare:
        r[5] = r[17];
        if (call.callGuest(8, kStrcasecmp, stage == 0 ? 0x177114 : 0x177184))
            return;
    compared:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        test:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(kReverbs + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, stage == 0 ? 0x177108 : 0x177178))
                    return;
                goto compare;
            }
        }
        r[1].ud[0] = sd(r[16].ud[0]) < 11 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[16] = {};
        r[2].ud[0] = get(w.editMapInfo);
        word(call, w.editMapInfo + 0x50 + 4 * stage) = r[16].uw[0];
        r[3].ud[0] = sx(word(call, word(call, r[18].uw[0] + 4 + 8 * stage)));
        r[2].ud[0] = get(w.editMapInfo);
        word(call, w.editMapInfo + 0x58 + 4 * stage) = r[3].uw[0];
        if (stage == 0)
        {
            stage = 1;
            r[16] = {};
            r[17].ud[0] = sx(word(call, r[18].uw[0] + 8));
            goto test;
        }
        printReverb(call, 0);
        if (call.callGuest(8, kPrintf, 0x177208))
            return;
    printed:
        printReverb(call, 1);
        if (call.callGuest(8, kPrintf, 0x177238))
            return;
    done:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1770e0, 0x177108, 0x177114, 0x177178, 0x177184, 0x177208, 0x177238);

    // void CommandMOTION_PARTS(void **args): the next of 4 motion parts (100 bytes at +0x17B40): its name and six
    // floats.
    DC_ROUTINE(0x177260, "CommandMOTION_PARTS__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        if (call.from == 0x1772c4)
            goto named;
        call.open(0x30, saves);
        r[17] = r[4];
        r[4].ud[0] = get(w.editMapMotionParts);
        r[1].ud[0] = w.editMapMotionParts < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto done;
        r[3].ud[0] = sx(r[4].uw[0] * 100);
        r[1].ud[0] = 0x17b40;
        r[16].ud[0] = sx((w.editMapInfo + r[4].uw[0] * 100) + 0x17b40);
        r[2].ud[0] = sx(r[4].uw[0] + 1);
        w.editMapMotionParts = static_cast<int32_t>(r[2].uw[0]);
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[17].uw[0]));
        r[4] = r[16];
        if (call.callGuest(8, kStrcpy, 0x1772c4))
            return;
    named:
        for (uint32_t k = 0; k < 6; ++k)
        {
            r[3].ud[0] = sx(word(call, r[17].uw[0] + 4 + 4 * k));
            f[0] = word(call, r[3].uw[0]);
            word(call, r[16].uw[0] + 0x40 + 4 * k) = f[0];
        }
    done:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x177260, 0x1772c4);

    // void CommandPEOPLE2(void **args): the next person, the talking kind: its name, -1 -1, two ints, a float, its
    // place 0 (w 1.0), no talk event (-1, 0); made the talker TALK_EVENT / TALK_ROT / TALK_DIR set.
    DC_ROUTINE(0x177330, "CommandPEOPLE2__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        if (call.from == 0x177388)
            goto named;
        call.open(0x30, saves);
        if (!personHead(call))
            goto done;
        if (call.callGuest(8, kStrcpy, 0x177388))
            return;
    named:
    {
        const uint32_t p = r[16].uw[0];
        r[4].ud[0] = sx(0xffffffffu);
        DC_MEMBER(VillagerInfo, partsNo, call.ram, p + 0x48) = 0xffffffff;
        DC_MEMBER(VillagerInfo, partsEntry, call.ram, p + 0x4c) = 0xffffffff;
        r[3].ud[0] = sx(arg(call, r[17].uw[0], 1));
        DC_MEMBER(VillagerInfo, word50, call.ram, p + 0x50) = r[3].uw[0];
        r[3].ud[0] = sx(arg(call, r[17].uw[0], 2));
        DC_MEMBER(VillagerInfo, walks, call.ram, p + 0x54) = r[3].uw[0];
        f[0] = word(call, word(call, r[17].uw[0] + 0xc));
        DC_MEMBER(VillagerInfo, walkSpeed, call.ram, p + 0x58) = f[0];
        DC_MEMBER(VillagerInfo, pos.x, call.ram, p + 0x70) = 0;
        DC_MEMBER(VillagerInfo, pos.y, call.ram, p + 0x74) = 0;
        DC_MEMBER(VillagerInfo, pos.z, call.ram, p + 0x78) = 0;
        r[3].ud[0] = 0x3f800000;
        DC_MEMBER(VillagerInfo, pos.w, call.ram, p + 0x7c) = 0x3f800000; // 1.0f
        DC_MEMBER(VillagerInfo, rot.x, call.ram, p + 0x80) = 0;
        DC_MEMBER(VillagerInfo, rot.y, call.ram, p + 0x84) = 0;
        DC_MEMBER(VillagerInfo, rot.z, call.ram, p + 0x88) = 0;
        DC_MEMBER(VillagerInfo, talkEvent, call.ram, p + 0x60) = 0xffffffff;
        DC_MEMBER(VillagerInfo, talkEventOn, call.ram, p + 0x64) = 0;
        w.editMapTalker = p;
        ++w.editMapPeople;
        r[3].ud[0] = get(w.editMapPeople);
    }
    done:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x177330, 0x177388);

    // void CommandSE_AMBIENT_OFF(void **args): the map's ambient sound off (+0x44).
    DC_ROUTINE(0x177410, "CommandSE_AMBIENT_OFF__FPPv", leaf, none)
    {
        flag(call, 0x44);
    }

    // void CommandWIND(void **args): the wind (four floats at +0x60).
    DC_ROUTINE(0x177430, "CommandWIND__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        const World &w = world();
        for (uint32_t k = 0; k < 4; ++k)
        {
            f[0] = word(call, word(call, r[4].uw[0] + 4 * k));
            r[3].ud[0] = get(w.editMapInfo);
            word(call, w.editMapInfo + 0x60 + 4 * k) = f[0];
        }
    }

    // void CommandTALK_EVENT(void **args): the talker's event (+0x60) and its argument (+0x64).
    DC_ROUTINE(0x177480, "CommandTALK_EVENT__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        const World &w = world();
        r[5].ud[0] = get(w.editMapTalker);
        if (r[5].ud[0] == 0)
            return;
        r[3].ud[0] = sx(arg(call, r[4].uw[0], 0));
        word(call, r[5].uw[0] + 0x60) = r[3].uw[0];
        r[4].ud[0] = sx(word(call, word(call, r[4].uw[0] + 4)));
        r[3].ud[0] = get(w.editMapTalker);
        word(call, r[3].uw[0] + 0x64) = r[4].uw[0];
    }

    // void CommandCHARA_AMBIENT(void **args): character light args[0] (1..4)'s ambient colour (+0x9A0 + 16 each;
    // alpha 0).
    DC_ROUTINE(0x1774b0, "CommandCHARA_AMBIENT__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        const World &w = world();
        r[5].ud[0] = sx(arg(call, r[4].uw[0], 0) - 1);
        if (sd(r[5].ud[0]) < 0)
            return;
        r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] == 0)
            return;
        r[5].ud[0] = sx(r[5].uw[0] << 4);
        for (uint32_t k = 0; k < 3; ++k)
        {
            f[0] = word(call, word(call, r[4].uw[0] + 4 + 4 * k));
            r[3].ud[0] = sx(r[5].uw[0] + w.editMapInfo);
            word(call, r[3].uw[0] + 0x9a0 + 4 * k) = f[0];
        }
        DC_MEMBER(FVector, w, call.ram, r[3].uw[0] + 0x9ac) = 0;
    }

    // void CommandTALK_ROT(void **args): the talker's turn (+0x68).
    DC_ROUTINE(0x177530, "CommandTALK_ROT__FPPv", leaf, none)
    {
        talkerWord(call, 0x68);
    }

    // void CommandTALK_DIR(void **args): the talker's direction (+0x6C).
    DC_ROUTINE(0x177550, "CommandTALK_DIR__FPPv", leaf, none)
    {
        talkerWord(call, 0x6c);
    }

    // void CommandPEOPLE_LIST(void **args): the 15 people slots (+0x1A200) from args 0..14.
    DC_ROUTINE(0x177570, "CommandPEOPLE_LIST__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        const World &w = world();
        if (call.from == 0x17757c)
            goto slot;
        r[6] = {};
        goto test;
    slot:
        r[7].ud[0] = sx(r[6].uw[0] << 2);
        r[5].ud[0] = sx(word(call, word(call, r[4].uw[0] + r[7].uw[0])));
        r[3].ud[0] = sx(r[7].uw[0] + w.editMapInfo);
        r[1].ud[0] = sx(r[3].uw[0] + 0x20000);
        DC_ELEMENT(EditMapInfo, peopleList, call.ram, r[3].uw[0] + 0x1a200) = r[5].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 1);
    test:
        r[3].ud[0] = sd(r[6].ud[0]) < 15 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17757c))
                return;
            goto slot;
        }
    }
    DC_RESUMES(0x177570, 0x17757c);

    // CommandCD(void **): it calls strcpy.
    DC_ROUTINE(0x1741a0, "CommandCD__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1741bc: goto L1741bc;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d19af0;
        if (call.callGuest(8, 0x105568, 0x1741bc)) // strcpy
            return;
    L1741bc:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1741a0, 0x1741bc);


    // CommandFIRE(void **): a leaf (no calls).
    DC_ROUTINE(0x176970, "CommandFIRE__FPPv", leaf, v0)
    {
        return;
    }

    // CommandFLAME(void **): a leaf (no calls).
    DC_ROUTINE(0x176980, "CommandFLAME__FPPv", leaf, v0)
    {
        return;
    }

    // ConvertTime(float): a leaf (no calls).
    DC_ROUTINE(0x1740f0, "ConvertTime__Ff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[2].ud[0] = 0x41200000;
        f[12] = bozo::fsub(call.ctx, f[12], r[2].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L174128;
        }
        r[2].ud[0] = 0x41c00000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fadd(call.ctx, f[12], f[0]);
    L174128:
        r[2].ud[0] = 0x40000000;
        f[12] = bozo::fdiv(call.ctx, f[12], r[2].uw[0]);
        f[0] = f[12];
        return;
    }

    // InvertTime(float): a leaf (no calls).
    DC_ROUTINE(0x174150, "InvertTime__Ff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[12] = bozo::fadd(call.ctx, bozo::fmul(call.ctx, f[12], 0x40000000u), 0x41200000u);
        r[2].ud[0] = 0x41c00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L174190;
        }
        f[12] = bozo::fsub(call.ctx, f[12], f[0]);
    L174190:
        f[0] = f[12];
        return;
    }

    // test(void **): a leaf (no calls).
    DC_ROUTINE(0x1741d0, "test__FPPv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0])));
        return;
    }

    // CommandGRD_IMG(void **): it calls CommandIMGSub.
    DC_ROUTINE(0x175100, "CommandGRD_IMG__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x175120: goto L175120;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        r[6].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x175060, 0x175120)) // CommandIMGSub
            return;
    L175120:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x175100, 0x175120);

    // CommandBLD_IMG(void **): it calls CommandIMGSub.
    DC_ROUTINE(0x175130, "CommandBLD_IMG__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x175150: goto L175150;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        r[6].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = 2;
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x175060, 0x175150)) // CommandIMGSub
            return;
    L175150:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x175130, 0x175150);

    // CommandSKY_IMG(void **): it calls CommandIMGSub.
    DC_ROUTINE(0x175160, "CommandSKY_IMG__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1751ac: goto L1751ac;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0])) - 0x1);
        if (sd(r[3].ud[0]) < 0)
            goto L175188;
        r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L175188:
        }
        else
        {
            r[3].ud[0] = sx(r[3].uw[0] + 0x3);
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
            r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            r[4] = r[3];
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            if (call.callGuest(8, 0x175060, 0x1751ac)) // CommandIMGSub
                return;
        }
    L1751ac:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x175160, 0x1751ac);

    // CommandSUN_IMG(void **): it calls CommandIMGSub.
    DC_ROUTINE(0x1751c0, "CommandSUN_IMG__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1751e0: goto L1751e0;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        r[6].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = 7;
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x175060, 0x1751e0)) // CommandIMGSub
            return;
    L1751e0:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1751c0, 0x1751e0);

    // CommandWATER_IMG(void **): it calls CommandIMGSub.
    DC_ROUTINE(0x1751f0, "CommandWATER_IMG__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x175210: goto L175210;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        r[6].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = 0x15;
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x175060, 0x175210)) // CommandIMGSub
            return;
    L175210:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1751f0, 0x175210);

    // CommandFIRE_IMG(void **): it calls CommandIMGSub.
    DC_ROUTINE(0x175220, "CommandFIRE_IMG__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x175240: goto L175240;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        r[6].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = 0x18;
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x175060, 0x175240)) // CommandIMGSub
            return;
    L175240:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x175220, 0x175240);

    // CommandFLER_IMG(void **): it calls CommandIMGSub.
    DC_ROUTINE(0x175250, "CommandFLER_IMG__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x175270: goto L175270;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        r[6].ud[0] = sx(DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0]));
        r[4].ud[0] = 0x17;
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x175060, 0x175270)) // CommandIMGSub
            return;
    L175270:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x175250, 0x175270);

    // CommandIMG(void **): it calls CommandIMGSub.
    DC_ROUTINE(0x175280, "CommandIMG__FPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1752a0: goto L1752a0;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x8));
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        r[6].ud[0] = sx(DC_MEMBER(InfoArgs, args[0], call.ram, r[4].uw[0] + 0x4));
        r[4] = r[5];
        if (call.callGuest(8, 0x175060, 0x1752a0)) // CommandIMGSub
            return;
    L1752a0:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x175280, 0x1752a0);

    // GenMdsName(MAP_PARTS_INFO *, char *): it calls strlen, sprintf.
    DC_ROUTINE(0x175b00, "GenMdsName__FP14MAP_PARTS_INFOPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x175b2c: goto L175b2c;
        case 0x175b70: goto L175b70;
        case 0x175bb0: goto L175bb0;
        case 0x175bd0: goto L175bd0;
        case 0x175be8: goto L175be8;
        case 0x175c00: goto L175c00;
        case 0x175c18: goto L175c18;
        case 0x175c30: goto L175c30;
        case 0x175c48: goto L175c48;
        case 0x175c60: goto L175c60;
        case 0x175c74: goto L175c74;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[17];
        r[4] = r[17];
        if (call.callGuest(8, 0x105680, 0x175b2c)) // strlen
            return;
    L175b2c:
        r[16].ud[0] = sx(r[16].uw[0] + (r[2].uw[0] - 0x3));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        r[2].ud[0] = 0x70;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0] + 0x1)));
            r[2].ud[0] = 0x74;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0] + 0x2)));
                r[2].ud[0] = 0x73;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[16] = r[17];
                    goto L175b8c;
                    for (;;)
                    {
                    L175b70:
                        r[3].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 56) >> 56);
                        r[2].ud[0] = 0x2e;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            byte(call, r[16].uw[0]) = static_cast<uint8_t>(0);
                        }
                        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    L175b8c:
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x175b70))
                            return;
                    }
                    r[4] = r[18];
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29a7e8;
                    r[6] = r[17];
                    if (call.callGuest(8, 0x105058, 0x175bb0)) // sprintf
                        return;
                L175bb0:
                    goto L175c74;
                }
            }
        }
        r[4] = r[18];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a7f0;
        r[6] = r[17];
        if (call.callGuest(8, 0x105058, 0x175bd0)) // sprintf
            return;
    L175bd0:
        r[4].ud[0] = sx(r[18].uw[0] + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a7f8;
        r[6] = r[17];
        if (call.callGuest(8, 0x105058, 0x175be8)) // sprintf
            return;
    L175be8:
        r[4].ud[0] = sx(r[18].uw[0] + 0x80);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a800;
        r[6] = r[17];
        if (call.callGuest(8, 0x105058, 0x175c00)) // sprintf
            return;
    L175c00:
        r[4].ud[0] = sx(r[18].uw[0] + 0xc0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a808;
        r[6] = r[17];
        if (call.callGuest(8, 0x105058, 0x175c18)) // sprintf
            return;
    L175c18:
        r[4].ud[0] = sx(r[18].uw[0] + 0x100);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a810;
        r[6] = r[17];
        if (call.callGuest(8, 0x105058, 0x175c30)) // sprintf
            return;
    L175c30:
        r[4].ud[0] = sx(r[18].uw[0] + 0x140);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a818;
        r[6] = r[17];
        if (call.callGuest(8, 0x105058, 0x175c48)) // sprintf
            return;
    L175c48:
        r[4].ud[0] = sx(r[18].uw[0] + 0x180);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a820;
        r[6] = r[17];
        if (call.callGuest(8, 0x105058, 0x175c60)) // sprintf
            return;
    L175c60:
        r[4].ud[0] = sx(r[18].uw[0] + 0x1c0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a390;
        if (call.callGuest(8, 0x105058, 0x175c74)) // sprintf
            return;
    L175c74:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x175b00, 0x175b2c, 0x175b70, 0x175bb0, 0x175bd0, 0x175be8, 0x175c00, 0x175c18, 0x175c30, 0x175c48,
               0x175c60, 0x175c74);

    // CommandBRIGHT(void **): a leaf (no calls).
    DC_ROUTINE(0x176990, "CommandBRIGHT__FPPv", leaf, v0)
    {
        return;
    }

    // CommandOBJECT_TIMER(void **): a leaf (no calls).
    DC_ROUTINE(0x1769a0, "CommandOBJECT_TIMER__FPPv", leaf, v0)
    {
        return;
    }
}
