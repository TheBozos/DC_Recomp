// The native world (dc/decomp/world.h).
#include "dc/decomp/world.h"

#include "bozo/state.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace dc::decomp
{
    World &world()
    {
        static World w;
        return w;
    }

    const Home kHomes[] = {
        {0x2a2d54, 2, offsetof(World, escapeDungeon)},
        {0x2a2d58, 2, offsetof(World, interiorOut)},
        {0x2a1f14, 4, offsetof(World, keyMode)},
        {0x2a1e94, 4, offsetof(World, playTimeCounting)},
        {0x2a2dd0, 2, offsetof(World, menuCharaEffectRead)},
        {0x2a2dd4, 2, offsetof(World, oldEffectKind)},
        {0x2a20d8, 4, offsetof(World, nowTestNo)},
        {0x2a27ac, 4, offsetof(World, saveFrameImage)},
        {0x2a1ef0, 4, offsetof(World, systemMes)},
        {0x2a1ef4, 4, offsetof(World, systemMesPos)},
        {0x2a265c, 4, offsetof(World, systemMesLeft)},
        {0x2a2660, 4, offsetof(World, systemMesDelay)},
        {0x2a2664, 4, offsetof(World, systemMesWait)},
        {0x2a1e80, 4, offsetof(World, sinSize)},
        {0x2a1e84, 4, offsetof(World, sinSteps)},
    };
    const size_t kHomeCount = sizeof kHomes / sizeof kHomes[0];

    void toGuest(uint8_t *ram)
    {
        const auto *w = reinterpret_cast<const uint8_t *>(&world());
        for (const Home &h : kHomes)
            std::memcpy(ram + h.guest, w + h.field, h.size);
    }
    void fromGuest(uint8_t *ram)
    {
        auto *w = reinterpret_cast<uint8_t *>(&world());
        for (const Home &h : kHomes)
            std::memcpy(w + h.field, ram + h.guest, h.size);
    }

    void serializeWorld(bozo::state::Archive &a, uint8_t *ram)
    {
        auto *w = reinterpret_cast<uint8_t *>(&world());
        uint32_t count = static_cast<uint32_t>(kHomeCount);
        bozo::state::io(a, count);
        if (count > kHomeCount)
        {
            std::fprintf(stderr, "[dc:decomp] dc-world: %u fields, this build knows %zu\n", count, kHomeCount);
            std::abort();
        }
        for (size_t i = 0; i < kHomeCount; ++i)
            if (i < count)
                a.raw(w + kHomes[i].field, kHomes[i].size);
            else // a field added since the state was written: still in its guest home there
            {
                std::memcpy(w + kHomes[i].field, ram + kHomes[i].guest, kHomes[i].size);
                std::memset(ram + kHomes[i].guest, 0, kHomes[i].size);
            }
    }

    void adoptWorld(uint8_t *ram)
    {
        fromGuest(ram);
        for (const Home &h : kHomes)
            std::memset(ram + h.guest, 0, h.size);
    }
}
