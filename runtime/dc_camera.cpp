// Camera in front of walls (dc_camera.h).
#include "dc_camera.h"
#include "bozo/ram_size.h"
#include "bozo/net/rules.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <mutex>
#include <string>
#include <vector>

namespace dc::camera
{
    namespace
    {
        // The dungeon's follow camera (a CCameraFollow; dc_warp.cpp's kCamera): CCamera's position at + 0x260, the
        // point it looks at (the party, followed) at + 0x270.
        constexpr uint32_t kCamera = 0x01DC45E0u;
        constexpr uint32_t kFollowStep = 0x001247D0u;      // CCameraFollow::Step(int): aims and steps the camera
        constexpr uint32_t kSetCollisionData = 0x001C0FC0u; // setCollisionData(CDungeonMap *, CCPoly *, float *, s, k)
        constexpr uint32_t kMainMode = 0x002A2534u;         // main()'s mode: 3 a dungeon (GameLoop)
        constexpr uint32_t kBtGameMode = 0x002A355Cu, kBtEventMode = 0x002A3608u; // 1 play; 0 no event running
        constexpr uint32_t kReturnSentinel = 0x00080000u;   // not code: a routine's jr ra lands here
        // checkCollision (0x1AB740), the party's move test, gathers the walls around a point the same way: the scratch
        // allocator (gp - 0x7468: base, + 8 the units used, + 0xC the capacity, 16-byte units; BufferAllClear puts its
        // base at address 0) emptied, 0x500 units taken (256 entries of 0x50), setCollisionData(the floor's map,
        // gp - 0x6338, ..., 20, 1.5): the walls in the box +-20 x +-30 x +-20 around the point. The scratch is still in
        // use when the camera steps (allocations made since the last reset): what the camera's tests overwrite there is
        // kept aside and put back, the units used too.
        constexpr uint32_t kAllocator = 0x7468u, kDungeonMap = 0x6338u;
        constexpr uint32_t kEntryUnits = 0x500u, kEntries = 256u, kEntrySize = 0x50u;
        constexpr float kBox = 20.0f, kBoxHeight = 1.5f;
        constexpr float kStep = 30.0f;    // between the boxes' centres along the line (each covers +-20 on every axis)
        constexpr float kMargin = 3.0f;   // the camera this far in front of the wall
        constexpr float kNearest = 6.0f;  // and never nearer the party than this

        std::atomic<bool> g_on{false};
        std::mutex g_fileLock;
        std::filesystem::path g_file;
        RecompiledFunction g_followStep = nullptr;

        bool probe()
        {
            static const bool on = std::getenv("DC_PROBE_CAMERA") != nullptr;
            return on;
        }
        // A word of the game's state where it lives now: guest RAM, or the native world it moved to (setHome).
        uint8_t *(*g_home)(uint8_t *ram, uint32_t address) = nullptr;
        uint8_t *at(const uint8_t *ram, uint32_t address)
        {
            uint8_t *const r = const_cast<uint8_t *>(ram);
            address &= bozo::kRamMask;
            return g_home ? g_home(r, address) : r + address;
        }
        uint32_t rd32(const uint8_t *ram, uint32_t address)
        {
            uint32_t v;
            std::memcpy(&v, at(ram, address), 4);
            return v;
        }
        float rdf(const uint8_t *ram, uint32_t address)
        {
            float v;
            std::memcpy(&v, at(ram, address), 4);
            return v;
        }
        void wr32(uint8_t *ram, uint32_t address, uint32_t v) { std::memcpy(at(ram, address), &v, 4); }
        void wrf(uint8_t *ram, uint32_t address, float v) { std::memcpy(at(ram, address), &v, 4); }

        struct V
        {
            float x, y, z;
        };
        V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
        V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
        V operator*(V a, float s) { return {a.x * s, a.y * s, a.z * s}; }
        float dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
        V cross(V a, V b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
        V load(const uint8_t *ram, uint32_t address) { return {rdf(ram, address), rdf(ram, address + 4u), rdf(ram, address + 8u)}; }

        // Where the segment from + t x d (t in 0..1) crosses the triangle a b c (either side), Möller-Trumbore.
        bool crosses(V from, V d, V a, V b, V c, float &t)
        {
            const V e1 = b - a, e2 = c - a, p = cross(d, e2);
            const float det = dot(e1, p);
            if (std::fabs(det) < 1e-9f)
                return false;
            const float inv = 1.0f / det;
            const V s = from - a;
            const float u = dot(s, p) * inv;
            if (u < 0.0f || u > 1.0f)
                return false;
            const V q = cross(s, e1);
            const float v = dot(d, q) * inv;
            if (v < 0.0f || u + v > 1.0f)
                return false;
            t = dot(e2, q) * inv;
            return t > 0.0f && t <= 1.0f;
        }

        RecompiledFunction g_setCollisionData = nullptr; // install

        // A compiled game routine on a copy of the hook's context (its frame below the current stack, its return to a
        // sentinel), as dc_warp.cpp calls them; false when it did not come back there.
        bool call(Runtime *rt, uint8_t *ram, const R5900Context *ctx, uint32_t address, std::initializer_list<uint32_t> ints,
                  std::initializer_list<float> floats, int32_t &result)
        {
            RecompiledFunction routine = rt->functions.generated(address);
            if (address == kSetCollisionData && g_setCollisionData)
                routine = g_setCollisionData;
            if (!routine)
                return false;
            R5900Context c = *ctx;
            c.pc = address;
            int reg = 4;
            for (const uint32_t a : ints)
                c.r[reg++].ud[0] = uint64_t(int64_t(int32_t(a)));
            int f = 12;
            for (const float v : floats)
                c.f[f++] = v;
            c.r[31].ud[0] = kReturnSentinel;
            c.leaving = false;
            routine(ram, &c, rt);
            if (c.pc != kReturnSentinel || c.leaving)
                return false;
            result = static_cast<int32_t>(c.r[2].uw[0]);
            return true;
        }

        // The nearest wall on the line from `from` to `to` (0..1 along it), 1 when none.
        float nearestWall(uint8_t *ram, const R5900Context *ctx, Runtime *rt, V from, V to)
        {
            const uint32_t gp = ctx->r[28].uw[0];
            const uint32_t allocator = rd32(ram, gp - kAllocator), map = rd32(ram, gp - kDungeonMap);
            if (allocator == 0u || map == 0u)
                return 1.0f;
            const uint32_t base = rd32(ram, allocator), used = rd32(ram, allocator + 8u);
            const int32_t capacity = static_cast<int32_t>(rd32(ram, allocator + 0xCu));
            if (capacity < static_cast<int32_t>(kEntryUnits + 1u) || capacity > 0x10000)
                return 1.0f;
            // The whole scratch (a box with more than 256 walls writes past its entries, as the party's own test may).
            static std::vector<uint8_t> s_kept;
            s_kept.assign(ram + (base & bozo::kRamMask), ram + (base & bozo::kRamMask) + size_t(capacity) * 16u);
            const uint32_t centre = base + kEntryUnits * 16u; // the box's centre, after the entries
            const V d = to - from;
            const float length = std::sqrt(dot(d, d));
            const int boxes = static_cast<int>(std::ceil(length / kStep)) + 1;
            float nearest = 1.0f;
            int walls = 0;
            for (int k = 0; k < boxes; ++k)
            {
                const V c = from + d * (boxes > 1 ? float(k) / float(boxes - 1) : 0.0f);
                wr32(ram, allocator + 8u, kEntryUnits + 1u); // as checkCollision: the scratch emptied, then taken
                wrf(ram, centre, c.x);
                wrf(ram, centre + 4u, c.y);
                wrf(ram, centre + 8u, c.z);
                wrf(ram, centre + 12u, 1.0f);
                int32_t count = 0;
                if (!call(rt, ram, ctx, kSetCollisionData, {map, base, centre}, {kBox, kBoxHeight}, count))
                    break;
                if (count > static_cast<int32_t>(kEntries) && probe())
                    std::fprintf(stderr, "[dc:camera] %d walls in one box: past the scratch's 256 entries\n", count);
                count = std::clamp(count, 0, static_cast<int32_t>(kEntries));
                walls += count;
                for (int32_t i = 0; i < count; ++i)
                {
                    const uint32_t e = base + static_cast<uint32_t>(i) * kEntrySize;
                    // CheckHit's own skip for the party's moves and the camera (its mask 4): those polygons pass.
                    if (static_cast<int16_t>(rd32(ram, e + 0x44u) >> 16) & 4)
                        continue;
                    float t = 1.0f;
                    if (crosses(from, d, load(ram, e), load(ram, e + 0x10u), load(ram, e + 0x20u), t) && t < nearest)
                        nearest = t;
                }
            }
            std::memcpy(ram + (base & bozo::kRamMask), s_kept.data(), s_kept.size());
            wr32(ram, allocator + 8u, used);
            if (probe())
            {
                static int s_logged = 0;
                if (s_logged++ % 120 == 0)
                    std::fprintf(stderr, "[dc:camera] line %.1f, %d boxes, %d walls, nearest %.3f\n", length, boxes, walls, nearest);
            }
            return nearest;
        }

        void followStepHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            const uint32_t camera = ctx->r[4].uw[0], back = ctx->r[31].uw[0];
            g_followStep(ram, ctx, rt);
            // Only once the step came back (an event due may make it leave and go on later), for the dungeon camera in
            // play (not an event's camera).
            if (!g_on.load(std::memory_order_relaxed) || bozo::net::live() || camera != kCamera || ctx->leaving || ctx->pc != back)
                return;
            if (static_cast<int32_t>(rd32(ram, kMainMode)) != 3 || static_cast<int32_t>(rd32(ram, kBtGameMode)) != 1 ||
                rd32(ram, kBtEventMode) != 0u)
                return;
            const V eye = load(ram, camera + 0x260u), look = load(ram, camera + 0x270u);
            const V d = eye - look;
            const float length = std::sqrt(dot(d, d));
            if (!(length > kNearest)) // also NaN
                return;
            const float wall = nearestWall(ram, ctx, rt, look, eye);
            if (wall >= 1.0f)
                return;
            const float distance = std::max(kNearest, wall * length - kMargin);
            if (distance >= length)
                return;
            const V moved = look + d * (distance / length);
            wrf(ram, camera + 0x260u, moved.x);
            wrf(ram, camera + 0x264u, moved.y);
            wrf(ram, camera + 0x268u, moved.z);
        }

        void save()
        {
            std::lock_guard<std::mutex> lock(g_fileLock);
            if (g_file.empty())
                return;
            const std::filesystem::path tmp = g_file.string() + ".tmp";
            {
                std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
                out << "# Dark Cloud's camera (the settings window, F2: Video, Camera).\n"
                       "# walls: 1 brings the dungeon camera in front of a wall between it and the party, 0 as the game.\n"
                       "\n[camera]\nwalls = "
                    << (g_on.load() ? 1 : 0) << "\n";
                if (!out)
                    return;
            }
            std::error_code ec;
            std::filesystem::rename(tmp, g_file, ec);
        }
    }

    bool avoidWalls() { return g_on.load(std::memory_order_relaxed); }
    float wallAlong(uint8_t *ram, const R5900Context *ctx, Runtime *rt, const float from[3], const float to[3])
    {
        return nearestWall(ram, ctx, rt, {from[0], from[1], from[2]}, {to[0], to[1], to[2]});
    }
    void setAvoidWalls(bool on)
    {
        if (g_on.exchange(on) != on)
            save();
    }
    void setSettingsFile(const std::filesystem::path &file)
    {
        {
            std::lock_guard<std::mutex> lock(g_fileLock);
            g_file = file;
        }
        std::ifstream in(file);
        std::string line;
        while (std::getline(in, line))
        {
            line = line.substr(0, line.find_first_of("#;"));
            line.erase(std::remove_if(line.begin(), line.end(), [](char c) { return c == ' ' || c == '\t' || c == '\r'; }), line.end());
            if (line.rfind("walls=", 0) == 0)
                g_on = line.substr(6) == "1";
        }
        if (const char *env = std::getenv("DC_CAMERA_WALLS"))
            g_on = std::string(env) == "1";
    }

    void install(Runtime &runtime, bozo::port::Registry &registry, RecompiledFunction (*original)(Runtime &, uint32_t),
                 RecompiledFunction (*routine)(Runtime &, uint32_t))
    {
        // setCollisionData, which it only calls: the decompiled routine once bound (decomp's portRoutine).
        g_setCollisionData = routine ? routine(runtime, kSetCollisionData) : nullptr;
        if (const char *env = std::getenv("DC_CAMERA_WALLS"))
            g_on = std::string(env) == "1";
        // Its original: the decompiled routine once bound (decomp's portOriginal), else the recompiled one.
        if ((g_followStep = original ? original(runtime, kFollowStep) : runtime.functions.generated(kFollowStep)))
            registry.registerFunction(kFollowStep, &followStepHook);
    }
    void setHome(uint8_t *(*home)(uint8_t *ram, uint32_t address)) { g_home = home; }
}
