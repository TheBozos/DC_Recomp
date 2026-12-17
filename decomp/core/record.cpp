// The save record's native home (record.h).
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
    // save_data's whole host pages (start() sets them: guest RAM is not page-aligned on the host).
    NativeBlock g_record{0x1CD4140u, 0, nullptr};

    namespace record
    {
        namespace
        {
            constexpr uint32_t kSaveData = 0x1CD4140u, kSaveDataSize = 0x131C0u;
            alignas(64) uint8_t g_native[kSaveDataSize];
            uint8_t *g_ram = nullptr;
            std::function<uint64_t()> g_pc; // the running guest code's pc, its ra in the high half
            std::atomic<uint64_t> g_frame{0};
            uint64_t g_evictedAt = 0;
            uint64_t g_evictions = 0, g_reclaims = 0;
            std::map<uint32_t, uint64_t> g_windows; // the callees that took the record out, and how often
            std::map<uint64_t, uint64_t> g_byGuest;   // the guest pc (and ra) running at an eviction
            std::map<uintptr_t, uint64_t> g_byNative; // the native instruction that touched it (a module offset)
            std::mutex g_mutex;
            uintptr_t g_pageLo = 0, g_pageHi = 0; // the host pages taken away

#ifdef _WIN32
            void protect(DWORD mode)
            {
                DWORD old = 0;
                VirtualProtect(reinterpret_cast<void *>(g_pageLo), g_pageHi - g_pageLo, mode, &old);
            }

            // Back into guest RAM: the pages given back, the native bytes copied into them.
            void evict()
            {
                protect(PAGE_READWRITE);
                std::memcpy(g_ram + g_record.lo, g_native, g_record.size);
                g_record.native = nullptr;
            }

            LONG CALLBACK handler(EXCEPTION_POINTERS *e)
            {
                if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION ||
                    e->ExceptionRecord->NumberParameters < 2 || !g_ram)
                    return EXCEPTION_CONTINUE_SEARCH;
                const uintptr_t at = static_cast<uintptr_t>(e->ExceptionRecord->ExceptionInformation[1]);
                // (An access across the pages' first boundary may report its first byte, below them.)
                if (at + 64 < g_pageLo || at >= g_pageHi)
                    return EXCEPTION_CONTINUE_SEARCH;
                std::lock_guard<std::mutex> lock(g_mutex);
                if (g_record.native) // another thread's fault may have evicted it already
                {
                    evict();
                    ++g_evictions;
                    g_evictedAt = g_frame.load(std::memory_order_relaxed);
                    ++g_byGuest[g_pc ? g_pc() : 0];
                    ++g_byNative[static_cast<uintptr_t>(e->ContextRecord->Rip) -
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
            // The check copies all of RAM before and after each routine it checks (each copy would evict the block):
            // there the block stays in guest RAM, and the check compares the routines alone.
            if (const char *e = std::getenv("DC_DECOMP"); e && std::strcmp(e, "check") == 0)
                return;
            // From the record's start (its first page's other bytes, SystemMesBuffer's last, are never touched in a
            // run: a touch there would only take the record out) to the end of its last whole page (the page after is
            // the sound driver's, touched all the time: the record's last bytes there stay in guest RAM).
            const uintptr_t base = reinterpret_cast<uintptr_t>(ram);
            g_pageLo = (base + kSaveData) & ~uintptr_t(0xfff);
            g_pageHi = (base + kSaveData + kSaveDataSize) & ~uintptr_t(0xfff);
            g_record.lo = kSaveData;
            g_record.size = static_cast<uint32_t>(g_pageHi - base - kSaveData);
            g_ram = ram;
            g_pc = std::move(pc);
            AddVectoredExceptionHandler(1, handler);
            std::memcpy(g_native, ram + g_record.lo, g_record.size);
            protect(PAGE_NOACCESS);
            g_record.native = g_native;
#else
            (void)ram;
            (void)pc;
#endif
        }

        void reclaim()
        {
#ifdef _WIN32
            if (g_record.native || !g_ram || g_frame.load(std::memory_order_relaxed) == g_evictedAt)
                return;
            std::lock_guard<std::mutex> lock(g_mutex);
            std::memcpy(g_native, g_ram + g_record.lo, g_record.size);
            protect(PAGE_NOACCESS);
            g_record.native = g_native;
            ++g_reclaims;
#endif
        }

        void returned(uint32_t callee)
        {
#ifdef _WIN32
            if (g_record.native || !g_ram)
                return;
            std::lock_guard<std::mutex> lock(g_mutex);
            std::memcpy(g_native, g_ram + g_record.lo, g_record.size);
            protect(PAGE_NOACCESS);
            g_record.native = g_native;
            ++g_windows[callee];
#else
            (void)callee;
#endif
        }

        bool native() { return g_record.native != nullptr; }

        void frame(uint64_t f) { g_frame.store(f, std::memory_order_relaxed); }

        void stop()
        {
#ifdef _WIN32
            if (!g_ram)
                return;
            std::lock_guard<std::mutex> lock(g_mutex);
            if (g_record.native)
                evict();
            g_ram = nullptr; // for good: no reclaim
#endif
        }

        void report(const std::function<std::string(uint32_t)> &name)
        {
            for (const auto &[callee, n] : g_windows)
                std::printf("[dc:record] callee %8llu  0x%08x %s\n", (unsigned long long)n, callee,
                            name ? name(callee).c_str() : "");
            if (!g_evictions && !g_reclaims && g_byGuest.empty())
            {
                std::printf("[dc:record] 0x%x..0x%x native the whole run (no eviction)\n", g_record.lo,
                            g_record.lo + g_record.size);
                return;
            }
            std::printf("[dc:record] 0x%x..0x%x: %llu evictions, %llu reclaims\n", g_record.lo,
                        g_record.lo + g_record.size, (unsigned long long)g_evictions,
                        (unsigned long long)g_reclaims);
            std::vector<std::pair<uint64_t, uint64_t>> order;
            for (const auto &[at, n] : g_byGuest)
                order.emplace_back(n, at);
            std::sort(order.rbegin(), order.rend());
            for (const auto &[n, at] : order)
            {
                const uint32_t pc = static_cast<uint32_t>(at), ra = static_cast<uint32_t>(at >> 32);
                std::printf("[dc:record] guest %8llu  0x%08x %s  (ra 0x%08x %s)\n", (unsigned long long)n, pc,
                            name ? name(pc).c_str() : "", ra, name ? name(ra).c_str() : "");
            }
            for (const auto &[at, n] : g_byNative)
                std::printf("[dc:record] native %8llu  +0x%llx\n", (unsigned long long)n, (unsigned long long)at);
        }
    }
}
