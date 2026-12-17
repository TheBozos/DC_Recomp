// The native world (dc/decomp/world.h).
#include "dc/decomp/world.h"

#include "bozo/state.h"

#include <cstdio>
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

    void serializeWorld(bozo::state::Archive &a)
    {
        World &w = world();
        bozo::state::io(a, w.escapeDungeon);
        bozo::state::io(a, w.interiorOut);
        bozo::state::io(a, w.keyMode);
        bozo::state::io(a, w.playTimeCounting);
    }

    void adoptWorld(uint8_t *ram)
    {
        fromGuest(ram);
        for (const Home &h : kHomes)
            std::memset(ram + h.guest, 0, h.size);
    }
}
