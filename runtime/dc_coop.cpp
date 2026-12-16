// Co-op probe: a second player in the dungeon (dc_coop.h).
//
// What the game has: one player, CharaMain (a CCharacter of 0x11B0 bytes at 0x1EA1D20), loaded by the dungeon's
// LoadChara2 into the character pool (CDataAlloc2 0x1F06660: Toan takes 1.76 MB of its 3.36 MB) with its textures in
// block 0x11, moved by MoveChara and drawn by Draw_MainUnit (ReloadTexture(0x11), TextureAnime, Draw). Its pose: the
// motion banks at +0xC20 (eight pointers into the model's data, each with its MOTION_STATE) are applied by
// CCharacter::Step to the frame tree at +0xBC, also model data. So a second CCharacter sharing Toan's model shares his
// pose too; a figure with its own pose needs its own motion banks (or its own model).
//
// This probe: the second player's state is in game RAM (kState, above the stack's top, unused by the game), so save
// states and an online session's RAM hashes cover it, and it moves with player 2's pad only (the same input on every
// machine). Each frame, as Draw_MainUnit draws Toan, Toan is first moved to the second player's place, drawn there, and
// put back.
#include "dc_coop.h"
#include "bozo/libs/libraries.h"
#include "bozo/net/rules.h"
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

namespace dc::coop
{
    namespace
    {
        constexpr uint32_t kCharaMain = 0x01EA1D20u;                      // the player's CCharacter
        constexpr uint32_t kDraw = 0x00139310u, kDrawReturn = 0x01DAE1F4u; // CCharacter::Draw; its call in Draw_MainUnit
        constexpr uint32_t kSetPosition = 0x00138FB0u;                    // CCharacter::SetPosition(float, float, float)
        constexpr uint32_t kSetRotation = 0x00139150u;                    // CCharacter::SetRotation(float, float, float)
        constexpr uint32_t kDunResident = 0x01DB7450u;                    // a DUN overlay function: the overlay is in
        constexpr uint32_t kCamera = 0x01DC45E0u;                         // the dungeon's CCameraFollow (eye +0x260, look +0x270)
        constexpr uint32_t kMainMode = 0x002A2534u, kBtGameMode = 0x002A355Cu, kBtEventMode = 0x002A3608u;
        constexpr uint32_t kGameTask = 0x002A35ECu;                       // MoveChara's task: 0 free play
        constexpr uint32_t kReturnSentinel = 0x00080000u;                 // not code: a routine's jr ra lands here
        constexpr int kPlayer = 1;                                        // player 2's pad, on every machine

        // The second player, in game RAM: 0x1F80000 is _stack (the stack grows down from it) and nothing above it is
        // used up to 0x1FB4000 in a dungeon.
        constexpr uint32_t kState = 0x01F80000u;
        constexpr uint32_t kMagic = 0x504F4F43u; // "COOP"
        struct State
        {
            uint32_t magic, active;
            float x, y, z, yaw;
        };

        constexpr float kSpeed = 1.2f;     // per frame, about Toan's walk
        constexpr float kSpawn = 12.0f;    // beside player 1
        constexpr float kLeash = 300.0f;   // farther (another floor, a teleport): back beside player 1

        RecompiledFunction g_draw = nullptr;

        uint32_t rd32(const uint8_t *ram, uint32_t a)
        {
            uint32_t v;
            std::memcpy(&v, ram + (a & 0x1FFFFFFu), 4);
            return v;
        }
        float rdf(const uint8_t *ram, uint32_t a)
        {
            float v;
            std::memcpy(&v, ram + (a & 0x1FFFFFFu), 4);
            return v;
        }
        State load(const uint8_t *ram)
        {
            State s;
            std::memcpy(&s, ram + kState, sizeof s);
            return s;
        }
        void store(uint8_t *ram, const State &s) { std::memcpy(ram + kState, &s, sizeof s); }

        bool call(Runtime *rt, uint8_t *ram, const R5900Context *ctx, uint32_t address, std::initializer_list<uint32_t> ints,
                  std::initializer_list<float> floats)
        {
            RecompiledFunction routine = rt->functions.generated(address);
            if (!routine)
                return false;
            R5900Context c = *ctx;
            int reg = 4;
            for (const uint32_t a : ints)
                c.r[reg++].ud[0] = uint64_t(int64_t(int32_t(a)));
            int f = 12;
            for (const float v : floats)
                c.f[f++] = v;
            c.r[31].ud[0] = kReturnSentinel;
            c.leaving = false;
            routine(ram, &c, rt);
            return c.pc == kReturnSentinel && !c.leaving;
        }

        bool freePlay(const uint8_t *ram)
        {
            return static_cast<int32_t>(rd32(ram, kMainMode)) == 3 && static_cast<int32_t>(rd32(ram, kBtGameMode)) == 1 &&
                   rd32(ram, kBtEventMode) == 0u && rd32(ram, kGameTask) == 0u;
        }

        // One frame of the second player: spawn beside player 1, walk with the d-pad or the left stick, relative to
        // the camera (up: away from it).
        void step(uint8_t *ram, Runtime *rt, State &s)
        {
            const float px = rdf(ram, kCharaMain + 0x10u), py = rdf(ram, kCharaMain + 0x14u), pz = rdf(ram, kCharaMain + 0x18u);
            const float fx = s.x - px, fz = s.z - pz;
            if (s.magic != kMagic || !s.active || !std::isfinite(s.x) || fx * fx + fz * fz > kLeash * kLeash)
            {
                s = {kMagic, 1u, px + kSpawn, py, pz, rdf(ram, kCharaMain + 0x64u)};
                return;
            }
            auto &libraries = rt->port->libraries();
            const bozo::libs::PadInputState pad = libraries.pad.peek(kPlayer, static_cast<uint32_t>(libraries.framesEnded));
            float ax = 0.0f, ay = 0.0f; // right, up
            if (pad.buttons & (1u << 4)) ay += 1.0f;
            if (pad.buttons & (1u << 6)) ay -= 1.0f;
            if (pad.buttons & (1u << 5)) ax += 1.0f;
            if (pad.buttons & (1u << 7)) ax -= 1.0f;
            const float sx = (pad.lx - 128.0f) / 127.0f, sy = (128.0f - pad.ly) / 127.0f;
            if (sx * sx + sy * sy > 0.09f)
                ax = sx, ay = sy;
            const float amount = std::sqrt(ax * ax + ay * ay);
            s.y = py; // the dungeons' floors are flat: player 1's height
            if (amount < 0.01f)
                return;
            // The camera's forward on the floor.
            const float cx = rdf(ram, kCamera + 0x270u) - rdf(ram, kCamera + 0x260u);
            const float cz = rdf(ram, kCamera + 0x278u) - rdf(ram, kCamera + 0x268u);
            const float cl = std::sqrt(cx * cx + cz * cz);
            if (!(cl > 0.001f))
                return;
            const float fwx = cx / cl, fwz = cz / cl;  // forward
            const float rgx = -fwz, rgz = fwx;         // right
            float dx = fwx * ay + rgx * ax, dz = fwz * ay + rgz * ax;
            const float scale = kSpeed * std::fmin(amount, 1.0f) / amount;
            dx *= scale, dz *= scale;
            s.x += dx, s.z += dz;
            s.yaw = std::atan2(dx, dz);
        }

        void second(uint8_t *ram, R5900Context *ctx, Runtime *rt);

        void drawHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            // Before Toan's own draw: the hook's context is an outcall's, so the original leaves for the runtime at its
            // first inner return and ends later; routines run on a copy of it (call) come back.
            if (ctx->r[4].uw[0] == kCharaMain && ctx->r[31].uw[0] == kDrawReturn && enabled() &&
                rt->functions.generated(kDunResident))
                second(ram, ctx, rt);
            g_draw(ram, ctx, rt);
        }

        void second(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            State s = load(ram);
            if (freePlay(ram))
            {
                step(ram, rt, s);
                store(ram, s);
            }
            if (s.magic != kMagic || !s.active)
                return;
            // Toan where the second player stands, drawn, then back.
            const float x = rdf(ram, kCharaMain + 0x10u), y = rdf(ram, kCharaMain + 0x14u), z = rdf(ram, kCharaMain + 0x18u);
            const float rx = rdf(ram, kCharaMain + 0x60u), ry = rdf(ram, kCharaMain + 0x64u), rz = rdf(ram, kCharaMain + 0x68u);
            call(rt, ram, ctx, kSetPosition, {kCharaMain}, {s.x, s.y, s.z});
            call(rt, ram, ctx, kSetRotation, {kCharaMain}, {rx, s.yaw, rz});
            call(rt, ram, ctx, kDraw, {kCharaMain}, {});
            call(rt, ram, ctx, kSetPosition, {kCharaMain}, {x, y, z});
            call(rt, ram, ctx, kSetRotation, {kCharaMain}, {rx, ry, rz});
        }
    }

    bool enabled()
    {
        static const bool probe = [] {
            const char *v = std::getenv("DC_COOP");
            return v && *v == '1';
        }();
        return probe || bozo::net::live();
    }

    void install(Runtime &runtime, bozo::port::Registry &registry)
    {
        g_draw = registry.find(kDraw);
        if (!g_draw)
            g_draw = runtime.functions.generated(kDraw);
        if (g_draw)
            registry.registerFunction(kDraw, &drawHook);
    }
}
