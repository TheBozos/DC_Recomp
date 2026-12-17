// The native blocks (record.h): the save record, the town's villagers and eight more of the .bss.
#include "dc/decomp/record.h"

#include "dc/decomp/guest.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <utility>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace dc::decomp
{
    NativeBlock g_blocks[kBlocks] = {};
    uint32_t g_blocksLo = 0, g_blocksSpan = 0; // no block native yet: no address passes the first test
    uint8_t g_blockPage[kBlockPages] = {};

    namespace record
    {
        namespace
        {
            struct Spec
            {
                const char *name;
                uint32_t lo, size;
                // Its first host page taken whole: the other bytes there, before the block, are never touched in a run
                // (else only the block's whole pages move, and the bytes on its partial pages stay in guest RAM).
                bool head;
            };
            constexpr Spec kSpecs[kSpecBlocks + 1] = {
                // CSaveData (save_data). The page after it is the sound driver's (msinBf), touched all the time.
                {"save record", 0x1CD4140u, 0x131C0u, true},
                // EdVillager: the town's villagers (CNPCharacter, 0x4CC bytes each).
                {"villagers", 0x1D25B90u, 0xCE40u, false},
                // def_vrtx: the bone matrices the motions make (64 bytes each, 16 per motion step).
                {"bones", 0x1CECF00u, 0xBB80u, false},
                // SystemMessage (a ClsMes), mes_data and mes_buff: the system message's window, the messages read and
                // their buffer.
                {"messages", 0x1CFB630u, 0x1D350u, false},
                // anime_data: the characters' animation data.
                {"anime data", 0x1D41970u, 0x6E00u, false},
                // InteriorParts and MotionParts: the inside view's parts, the motions' parts.
                {"parts", 0x1D4D5F0u, 0x6100u, false},
                // buildMapDat and buildMapWork: the dungeon map's build data and work.
                {"map build", 0x1D56DA0u, 0xED80u, false},
                // argStrBuff and argValBuff: the scripts' string and value arguments.
                {"script args", 0x1D65C20u, 0x1C200u, false},
                // BeeTbl and MonsterTexAnim: the bees' table, the monsters' texture animations.
                {"monster anime", 0x1D87380u, 0x8700u, false},
                // DngWeaponFrm: the dungeon's weapon frames.
                {"dungeon weapons", 0x1D91630u, 0xD440u, false},
                // header_buff: the pack files' headers (their names' tree, read by strcasecmp; 256 KB).
                {"pack headers", 0x1C7B0C0u, 0x40000u, false},
                // sq_inf_tbl and se_inf_tbl: the sound driver's sequence and sound effect tables (GetSeNo's).
                {"sound tables", 0x1CE8640u, 0x4800u, false},
                // FrameObjAnim: the map's animated objects' sequences (OBJ_ANIME_SEQ).
                {"object anime", 0x1D81F20u, 0x1B00u, false},
                // SaveFileInfo: the save files' table the memory card menus fill.
                {"save files", 0x1D9EF80u, 0x18C0u, false},
                // EditMes2, EditEventMes1/2, EditNameMes, EditSystemMes, EditHelpMes: the town editor's message windows
                // (ClsMes, 0x17C0 bytes each).
                {"editor messages", 0x1D1CD10u, 0x8E80u, false},
                // CommonMenuMes1-3 and AtoraNameMes: the menus' message windows (ClsMes).
                {"menu messages", 0x1DA0B90u, 0x5F00u, false},
                // CharaTexAnimeData: the characters' texture animations (CTextureAnime's slots).
                {"chara tex anime", 0x1D37450u, 0x2C00u, false},
                // SystemMesBuffer: the system messages read at boot (sceCdRead fills it, once).
                {"system messages", 0x1CBCA00u, 0x17740u, false},
                // The dungeon overlay's .bss: its shot effects (ShotEffect, 0x326F0 bytes), monsters (MainMonstorUnit),
                // the characters' effects (CharaMainEffect, CharaMainEffectCrash), the map field (DranMapField), the
                // NPCs (NPCUnit), the hit marks (HitMark) and the collision data (CColData). The title overlay, loaded
                // at the same addresses, reaches them only through the decompiled routines too.
                {"shot effects", 0x1EC8940u, 0x326F0u, false},
                {"monster units", 0x1DF87D0u, 0x10DE0u, false},
                {"chara effects", 0x1E8DA60u, 0x142C0u, false},
                {"map field", 0x1DE6200u, 0x9C00u, false},
                {"npc units", 0x1EA8460u, 0x7BC0u, false},
                {"hit marks", 0x1EBE140u, 0x6600u, false},
                {"collision data", 0x1EFC140u, 0x3D90u, false},
                // TexManager: the CTextureManager every model's material finds its texture in (its records' names,
                // sizes and GS places; the port's texture hooks and the in-game menu's font read them through home).
                {"texture manager", 0x1C75870u, 0x4E50u, false},
                // GlobalDataBuffer: the data arena (CDataAlloc<1, 0x1690000> and the allocators InitializeDataBuffer
                // carves after it: models, textures, motions, maps, scripts), in kArenaChunks blocks of equal whole
                // host pages: the engine's file reads into it and its sound transfers from it take one chunk out.
                // DC_ARENA=0 leaves it in guest RAM. The range starts at SinTable (0x2AA010) so that the host page
                // with the allocators themselves (VisualData..ActiveData1, 0x2AB010..0x2AB080: each a CDataAlloc's
                // base, top and size, passed as `this`) and SinTable's last 0x50 bytes is the first chunk's.
                {"arena", 0x2AA010u, 0x19CA980u, false},
            };
            constexpr uint32_t pooled(uint32_t size) { return (size + 63u) & ~63u; }
            constexpr uint32_t poolSize()
            {
                uint32_t n = 0;
                for (const Spec &s : kSpecs)
                    n += pooled(s.size);
                return n;
            }
            alignas(64) uint8_t g_pool[poolSize()];
            // The libraries' memcpy and memset (native services: they copy guest RAM directly).
            constexpr uint32_t kMemcpy = 0x1033B0u, kMemset = 0x103568u, kStrcpy = 0x105568u, kStrcmp = 0x105420u,
                               kStrlen = 0x105680u;
            // A zero byte of guest RAM that nothing writes: the game's text at 0x100000 (its first word, a nop). The
            // string functions run on an empty string there when the call reached none in guest RAM.
            constexpr uint32_t kTextZero = 0x100000u;
            uint64_t g_libc[5] = {}; // the calls done natively: memcpy, memset, strcpy, strcmp, strlen

            struct Block
            {
                uint8_t *native = nullptr; // its native home (in g_pool)
                uintptr_t pageLo = 0, pageHi = 0; // the host pages taken away
                bool armed = false;
                uint64_t evictedAt = 0, evictions = 0, reclaims = 0;
                std::map<uint32_t, uint64_t> windows; // the callees that took it out, and how often
                std::map<uint64_t, uint64_t> byGuest;   // the guest pc (and ra) running at an eviction
                std::map<uintptr_t, uint64_t> byNative; // the native instruction that touched it (a module offset)
            };
            Block g_state[kBlocks];
            char g_names[kBlocks][16] = {}; // a block's name in the report (an arena chunk's: "arena N")
            uint8_t *g_ram = nullptr;
            std::function<uint64_t()> g_pc; // the running guest code's pc, its ra in the high half
            std::atomic<uint64_t> g_frame{0};
            std::atomic<uint64_t> g_out{0}; // the armed blocks out in guest RAM (a bit each)
            std::mutex g_mutex;

#ifdef _WIN32
            void protect(const Block &b, DWORD mode)
            {
                DWORD old = 0;
                VirtualProtect(reinterpret_cast<void *>(b.pageLo), b.pageHi - b.pageLo, mode, &old);
            }

            // Back into guest RAM: the pages given back, the native bytes copied into them.
            void evict(int i)
            {
                protect(g_state[i], PAGE_READWRITE);
                std::memcpy(g_ram + g_blocks[i].lo, g_state[i].native, g_blocks[i].size);
                g_blocks[i].native = nullptr;
                g_out.fetch_or(uint64_t(1) << i, std::memory_order_relaxed);
            }

            // Home again: the guest bytes copied into the native array, the pages taken away.
            void bringHome(int i)
            {
                std::memcpy(g_state[i].native, g_ram + g_blocks[i].lo, g_blocks[i].size);
                protect(g_state[i], PAGE_NOACCESS);
                g_blocks[i].native = g_state[i].native;
                g_out.fetch_and(~(uint64_t(1) << i), std::memory_order_relaxed);
            }

            // The block whose pages hold `at` (an access across a block's first page boundary may report its first
            // byte, below them: up to 64 bytes below count, after every block's own pages).
            int blockAt(uintptr_t at)
            {
                for (int i = 0; i < kBlocks; ++i)
                    if (g_state[i].armed && at >= g_state[i].pageLo && at < g_state[i].pageHi)
                        return i;
                for (int i = 0; i < kBlocks; ++i)
                    if (g_state[i].armed && at + 64 >= g_state[i].pageLo && at < g_state[i].pageHi)
                        return i;
                return -1;
            }

            LONG CALLBACK handler(EXCEPTION_POINTERS *e)
            {
                if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION ||
                    e->ExceptionRecord->NumberParameters < 2 || !g_ram)
                    return EXCEPTION_CONTINUE_SEARCH;
                const int i = blockAt(static_cast<uintptr_t>(e->ExceptionRecord->ExceptionInformation[1]));
                if (i < 0)
                    return EXCEPTION_CONTINUE_SEARCH;
                std::lock_guard<std::mutex> lock(g_mutex);
                if (g_blocks[i].native) // another thread's fault may have evicted it already
                {
                    Block &b = g_state[i];
                    evict(i);
                    ++b.evictions;
                    b.evictedAt = g_frame.load(std::memory_order_relaxed);
                    ++b.byGuest[g_pc ? g_pc() : 0];
                    ++b.byNative[static_cast<uintptr_t>(e->ContextRecord->Rip) -
                                 reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr))];
                }
                return EXCEPTION_CONTINUE_EXECUTION;
            }
#endif
        }

        void start(uint8_t *ram, std::function<uint64_t()> pc)
        {
#ifdef _WIN32
            if (const char *e = std::getenv("DC_RECORD"); e && e[0] == '0')
                return;
            if (const char *e = std::getenv("DC_WATCH"); e && *e)
                return;
            // The check copies all of RAM before and after each routine it checks (each copy would evict the blocks):
            // there they stay in guest RAM, and the check compares the routines alone.
            if (const char *e = std::getenv("DC_DECOMP"); e && std::strcmp(e, "check") == 0)
                return;
            const uintptr_t base = reinterpret_cast<uintptr_t>(ram);
            g_ram = ram;
            g_pc = std::move(pc);
            AddVectoredExceptionHandler(1, handler);
            uint32_t offset = 0;
            const char *arena = std::getenv("DC_ARENA");
            const bool arenaOn = !(arena && arena[0] == '0');
            for (int k = 0; k <= kSpecBlocks; ++k)
            {
                const Spec &s = kSpecs[k];
                uint8_t *const pool = g_pool + offset;
                offset += pooled(s.size);
                const bool isArena = k == kSpecBlocks;
                if (isArena && !arenaOn)
                    continue;
                // Guest RAM is not page-aligned on the host: the block's whole host pages only (its head page too
                // where the spec says so).
                const uintptr_t from = base + s.lo, to = base + s.lo + s.size;
                const uintptr_t pageLo = s.head ? from & ~uintptr_t(0xfff) : (from + 0xfff) & ~uintptr_t(0xfff);
                const uintptr_t pageHi = to & ~uintptr_t(0xfff);
                if (pageHi <= pageLo)
                    continue;
                // The arena: kArenaChunks blocks of equal whole pages (the last one shorter), each native in the
                // arena's pool at its own offset.
                const uintptr_t pages = (pageHi - pageLo) >> 12;
                const uintptr_t step = isArena ? ((pages + kArenaChunks - 1) / kArenaChunks) << 12 : pageHi - pageLo;
                for (int c = 0; c < (isArena ? kArenaChunks : 1); ++c)
                {
                    const int i = isArena ? kSpecBlocks + c : k;
                    Block &b = g_state[i];
                    b.pageLo = pageLo + c * step;
                    b.pageHi = std::min(pageHi, b.pageLo + step);
                    if (b.pageHi <= b.pageLo)
                        continue;
                    g_blocks[i].lo = s.head ? s.lo : static_cast<uint32_t>(b.pageLo - base);
                    g_blocks[i].size = static_cast<uint32_t>(b.pageHi - base - g_blocks[i].lo);
                    b.native = pool + (g_blocks[i].lo - s.lo);
                    if (isArena)
                        std::snprintf(g_names[i], sizeof g_names[i], "arena %d", c);
                    else
                        std::snprintf(g_names[i], sizeof g_names[i], "%s", s.name);
                    b.armed = true;
                    bringHome(i);
                }
            }
            // The span starts on a host page (the record's head page may start before its first byte), and each of its
            // pages names its block.
            uintptr_t first = ~uintptr_t(0), last = 0;
            for (const Block &b : g_state)
                if (b.armed)
                    first = std::min(first, b.pageLo), last = std::max(last, b.pageHi);
            if (last > first)
            {
                if ((last - first) >> 12 > kBlockPages)
                {
                    std::fprintf(stderr, "[dc:record] the blocks span more than %u host pages\n", kBlockPages);
                    std::abort();
                }
                for (int i = 0; i < kBlocks; ++i)
                    if (g_state[i].armed)
                        for (uintptr_t page = g_state[i].pageLo; page < g_state[i].pageHi; page += 0x1000)
                            g_blockPage[(page - first) >> 12] = static_cast<uint8_t>(i + 1);
                g_blocksLo = static_cast<uint32_t>(first - base);
                g_blocksSpan = static_cast<uint32_t>(last - first);
            }
#else
            (void)ram;
            (void)pc;
#endif
        }

        void reclaim()
        {
#ifdef _WIN32
            if (!g_out.load(std::memory_order_relaxed) || !g_ram)
                return;
            const uint64_t frame = g_frame.load(std::memory_order_relaxed);
            std::lock_guard<std::mutex> lock(g_mutex);
            for (int i = 0; i < kBlocks; ++i)
                if (g_state[i].armed && !g_blocks[i].native && g_state[i].evictedAt != frame)
                {
                    bringHome(i);
                    ++g_state[i].reclaims;
                }
#endif
        }

        bool libc(uint8_t *ram, uint32_t callee, uint32_t (&args)[3], int32_t &v0)
        {
            const bool known = callee == kMemcpy || callee == kMemset || callee == kStrcpy || callee == kStrcmp ||
                               callee == kStrlen;
            if (!known || !g_ram)
                return false;
            auto touches = [](uint32_t a, uint32_t n)
            {
                for (const NativeBlock &b : g_blocks)
                    if (b.native && a < b.lo + b.size && a + n > b.lo)
                        return true;
                return false;
            };
            const uint32_t to = args[0], from = args[1];
            const uint32_t zero = ram[kTextZero] == 0 ? kTextZero : 0;
            // The length of a string through at() (0x100000 at most), or ~0u.
            auto length = [ram](uint32_t s)
            {
                for (uint32_t n = 0; n < 0x100000u; ++n)
                    if (!*at(ram, s + n, 1))
                        return n;
                return ~0u;
            };
            if (callee == kStrlen)
            {
                const uint32_t n = length(to);
                if (n == ~0u || !touches(to, n + 1) || !zero)
                    return false;
                args[0] = zero;
                v0 = static_cast<int32_t>(n);
                ++g_libc[4];
                return true;
            }
            if (callee == kStrcmp)
            {
                // The engine's: -1, 0 or 1 (never the bytes' difference), the first bytes that differ, else the NUL.
                int32_t result = 0;
                uint32_t i = 0;
                for (;; ++i)
                {
                    const uint8_t x = *at(ram, to + i, 1), y = *at(ram, from + i, 1);
                    if (x != y)
                    {
                        result = x < y ? -1 : 1;
                        break;
                    }
                    if (!x || i >= 0x100000u)
                        break;
                }
                if (i >= 0x100000u || (!touches(to, i + 1) && !touches(from, i + 1)) || !zero)
                    return false;
                args[0] = args[1] = zero;
                v0 = result;
                ++g_libc[3];
                return true;
            }
            if (callee == kStrcpy)
            {
                // The string's length found through at(); its bytes and the NUL copied the same way. The library then
                // copies an empty string onto itself: a NUL in guest RAM (the copy's, else the source's), so it writes
                // nothing that changes and returns as before (the caller sets v0, the library's dst).
                uint32_t n = 0;
                while (*at(ram, from + n, 1))
                    if (++n >= 0x100000u)
                        return false;
                if (!touches(to, n + 1) && !touches(from, n + 1))
                    return false;
                const uint32_t nul = !touches(to + n, 1) ? to + n : !touches(from + n, 1) ? from + n : zero;
                if (!nul)
                    return false;
                std::vector<uint8_t> copy(n + 1);
                for (uint32_t i = 0; i <= n; ++i)
                    copy[i] = *at(ram, from + i, 1);
                for (uint32_t i = 0; i <= n; ++i)
                    *at(ram, to + i, 1) = copy[i];
                args[0] = args[1] = nul;
                v0 = static_cast<int32_t>(to);
                ++g_libc[2];
                return true;
            }
            const uint32_t bytes = args[2];
            if (!bytes)
                return false;
            if (!touches(to, bytes) && !(callee == kMemcpy && touches(from, bytes)))
                return false;
            // Byte by byte through at(): each byte where it lives (a block's native home, else guest RAM); memcpy as
            // the library's memmove, through a copy.
            if (callee == kMemset)
                for (uint32_t i = 0; i < bytes; ++i)
                    *at(ram, to + i, 1) = static_cast<uint8_t>(from);
            else
            {
                std::vector<uint8_t> copy(bytes);
                for (uint32_t i = 0; i < bytes; ++i)
                    copy[i] = *at(ram, from + i, 1);
                for (uint32_t i = 0; i < bytes; ++i)
                    *at(ram, to + i, 1) = copy[i];
            }
            ++g_libc[callee == kMemset];
            args[2] = 0;
            v0 = static_cast<int32_t>(to);
            return true;
        }

        uint64_t native()
        {
            uint64_t mask = 0;
            for (int i = 0; i < kBlocks; ++i)
                if (g_blocks[i].native)
                    mask |= uint64_t(1) << i;
            return mask;
        }

        void returned(uint32_t callee, uint64_t before)
        {
#ifdef _WIN32
            if (!(g_out.load(std::memory_order_relaxed) & before) || !g_ram)
                return;
            std::lock_guard<std::mutex> lock(g_mutex);
            for (int i = 0; i < kBlocks; ++i)
                if ((before >> i & 1) && !g_blocks[i].native)
                {
                    bringHome(i);
                    ++g_state[i].windows[callee];
                }
#else
            (void)callee;
            (void)before;
#endif
        }

        void frame(uint64_t f) { g_frame.store(f, std::memory_order_relaxed); }

        void stop()
        {
#ifdef _WIN32
            if (!g_ram)
                return;
            std::lock_guard<std::mutex> lock(g_mutex);
            for (int i = 0; i < kBlocks; ++i)
                if (g_blocks[i].native)
                    evict(i);
            g_ram = nullptr; // for good: no reclaim
#endif
        }

        void report(const std::function<std::string(uint32_t)> &name)
        {
            if (g_libc[0] || g_libc[1] || g_libc[2] || g_libc[3] || g_libc[4])
                std::printf("[dc:record] natively: %llu memcpy, %llu memset, %llu strcpy, %llu strcmp, %llu strlen\n",
                            static_cast<unsigned long long>(g_libc[0]), static_cast<unsigned long long>(g_libc[1]),
                            static_cast<unsigned long long>(g_libc[2]), static_cast<unsigned long long>(g_libc[3]),
                            static_cast<unsigned long long>(g_libc[4]));
            for (int i = 0; i < kBlocks; ++i)
            {
                const Block &b = g_state[i];
                const NativeBlock &n = g_blocks[i];
                const char *tag = g_names[i];
                if (!b.armed)
                    continue;
                for (const auto &[callee, count] : b.windows)
                    std::printf("[dc:record] %s: callee %8llu  0x%08x %s\n", tag, (unsigned long long)count, callee,
                                name ? name(callee).c_str() : "");
                if (!b.evictions && !b.reclaims && b.byGuest.empty())
                {
                    std::printf("[dc:record] %s: 0x%x..0x%x native the whole run (no eviction)\n", tag, n.lo,
                                n.lo + n.size);
                    continue;
                }
                std::printf("[dc:record] %s: 0x%x..0x%x: %llu evictions, %llu reclaims\n", tag, n.lo, n.lo + n.size,
                            (unsigned long long)b.evictions, (unsigned long long)b.reclaims);
                std::vector<std::pair<uint64_t, uint64_t>> order;
                for (const auto &[at, count] : b.byGuest)
                    order.emplace_back(count, at);
                std::sort(order.rbegin(), order.rend());
                for (const auto &[count, at] : order)
                {
                    const uint32_t pc = static_cast<uint32_t>(at), ra = static_cast<uint32_t>(at >> 32);
                    std::printf("[dc:record] %s: guest %8llu  0x%08x %s  (ra 0x%08x %s)\n", tag,
                                (unsigned long long)count, pc, name ? name(pc).c_str() : "", ra,
                                name ? name(ra).c_str() : "");
                }
                for (const auto &[at, count] : b.byNative)
                    std::printf("[dc:record] %s: native %8llu  +0x%llx\n", tag, (unsigned long long)count,
                                (unsigned long long)at);
            }
        }
    }
}
