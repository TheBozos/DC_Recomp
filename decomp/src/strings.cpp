// The game's string routines: StrCmp (names up to "__"), search_tree (a NAME_TREE by name).
#include "strings.h"

#include "dc/decomp/routine.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        int8_t at(const Call &call, uint32_t p) { return static_cast<int8_t>(*Ptr<uint8_t>{call.ram, p}); }

        // A name's length up to its end or to "__" (what follows is a suffix StrCmp ignores): the original's loop at
        // `label`, its checkpoint (32 cycles) at each character. The pointer and the count in registers `pointer`,
        // `count` (left alone when it stops at once); v0 the character it stops at ('_' at "__"), v1 '_' once it has
        // seen a character. False: the thread left.
        bool nameLength(const Call &call, uint32_t p, int pointer, int count, uint32_t label, uint32_t &n)
        {
            for (n = 0;; )
            {
                const int8_t c = at(call, p + n);
                call.leave(2, static_cast<uint32_t>(static_cast<int32_t>(c)));
                if (c == 0)
                    return true;
                if (call.checkpoint(32, label))
                    return false;
                call.leave(3, '_');
                if (c == '_')
                {
                    const int8_t d = at(call, p + n + 1);
                    call.leave(2, static_cast<uint32_t>(static_cast<int32_t>(d)));
                    if (d == '_')
                        return true;
                }
                ++n;
                call.leave(count, n), call.leave(pointer, p + n);
            }
        }
    }

    // int StrCmp(char *a, char *b): 1 when the names (up to "__") are the same, else 0.
    void strCmp(const Call &call)
    {
        auto &r = call.ctx->r;
        const uint32_t a = call.arg(0), b = call.arg(1);
        call.leaveCopy(6, 4), call.leaveCopy(7, 5);
        r[8] = {}, r[9] = {};
        uint32_t n = 0, m = 0;
        if (!nameLength(call, a, 6, 8, 0x128608, n) || !nameLength(call, b, 7, 9, 0x128644, m))
            return;
        if (n != m)
        {
            r[2] = {};
            return;
        }
        r[6] = {};
        for (uint32_t i = 0; i < n; ++i)
        {
            call.leave(2, 1); // i < n
            if (call.checkpoint(32, 0x128698))
                return;
            const int8_t x = at(call, a + i), y = at(call, b + i);
            call.leave(3, static_cast<uint32_t>(static_cast<int32_t>(x)));
            call.leave(2, static_cast<uint32_t>(static_cast<int32_t>(y)));
            if (x != y)
            {
                r[2] = {};
                return;
            }
            call.leave(4, a + i + 1), call.leave(5, b + i + 1), call.leave(6, i + 1);
        }
        call.ret(1);
    }

    DC_ROUTINE(0x1285f0, "StrCmp__FPcPc", leaf, v0) { strCmp(call); }

    namespace
    {
        // NAME_TREE *search_tree(NAME_TREE *, char *), one level of it: the node (+ 0x00 its name, strcasecmp: guest
        // code) or the first of its children (+ 0x08 the first, + 0x0C the next) that has the name. The registers
        // move as the original's: s1 the node, then the child; s0 the name.
        void searchTree(const Call &call)
        {
            constexpr uint32_t kStrcasecmp = 0x105238;
            auto &r = call.ctx->r;
            call.open(0x30, {{31, 0x20}, {17, 0x10}, {16, 0}});
            r[17] = r[4], r[16] = r[5];
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(*Ptr<uint32_t>{call.ram, r[17].uw[0]})));
            if (call.callGuest(8, kStrcasecmp, 0x13ef14))
                return;
            if (r[2].ud[0] == 0)
                r[2] = r[17];
            else
            {
                r[17].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(*Ptr<uint32_t>{call.ram, r[17].uw[0] + 0x8})));
                while (r[17].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x13ef34))
                        return;
                    r[4] = r[17], r[5] = r[16];
                    if (call.callSite(8, 0x13eef0, 0x13ef44))
                        return;
                    searchTree(call);
                    if (call.left())
                        return;
                    if (r[2].ud[0] != 0)
                        break;
                    r[17].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(*Ptr<uint32_t>{call.ram, r[17].uw[0] + 0xc})));
                }
                if (r[17].ud[0] == 0)
                    r[2] = {};
            }
            call.close(0x30, {{31, 0x20}, {17, 0x10}, {16, 0}});
        }
    }

    DC_ROUTINE(0x13eef0, "search_tree__FP9NAME_TREEPc", calls, v0) { searchTree(call); }
}
