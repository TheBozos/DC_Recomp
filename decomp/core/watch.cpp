// The access watch (watch.h).
#include "dc/decomp/watch.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <tuple>
#include <utility>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace dc::decomp::watch
{
    namespace
    {
        struct Range { uint32_t lo, hi; };
        struct Key
        {
            uint32_t pc, range, offset; // the guest pc; the touched guest address's range (its lo), and offset in it
            bool write;
            bool operator<(const Key &o) const
            {
                return std::tie(pc, range, offset, write) < std::tie(o.pc, o.range, o.offset, o.write);
            }
        };

        uint8_t *g_ram = nullptr;
        std::vector<Range> g_ranges;
        std::function<uint32_t()> g_pc;
        uintptr_t g_pageLo = 0, g_pageHi = 0; // the host pages taken away
        std::map<Key, uint64_t> g_byGuest;
        struct Chain
        {
            uintptr_t at[8] = {}; // the instruction and its callers, as module offsets (0: none)
            bool write = false;
            bool operator<(const Chain &o) const
            {
                return std::tie(write, at[0], at[1], at[2], at[3], at[4], at[5], at[6], at[7]) <
                       std::tie(o.write, o.at[0], o.at[1], o.at[2], o.at[3], o.at[4], o.at[5], o.at[6], o.at[7]);
            }
        };
        std::map<Chain, uint64_t> g_byNative;
        uint64_t g_outside = 0; // touches on the pages but outside the ranges
        thread_local uintptr_t t_page = 0; // the page given back for this thread's single step
        std::mutex g_mutex;

#ifdef _WIN32
        uintptr_t moduleBase() { return reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr)); }

        void protect(uintptr_t page, DWORD mode)
        {
            DWORD old = 0;
            VirtualProtect(reinterpret_cast<void *>(page), 0x1000, mode, &old);
        }

        // The faulting instruction and its callers (x64 unwind on a copy of the context).
        Chain chain(const CONTEXT &faulted, bool write)
        {
            Chain out;
            out.write = write;
            CONTEXT c = faulted;
            const uintptr_t base = moduleBase();
            for (int i = 0; i < 8 && c.Rip; ++i)
            {
                out.at[i] = static_cast<uintptr_t>(c.Rip) - base;
                DWORD64 imageBase = 0;
                RUNTIME_FUNCTION *fe = RtlLookupFunctionEntry(c.Rip, &imageBase, nullptr);
                if (!fe)
                {
                    c.Rip = *reinterpret_cast<DWORD64 *>(c.Rsp);
                    c.Rsp += 8;
                    continue;
                }
                void *handlerData = nullptr;
                DWORD64 establisher = 0;
                RtlVirtualUnwind(UNW_FLAG_NHANDLER, imageBase, c.Rip, fe, &c, &handlerData, &establisher, nullptr);
            }
            return out;
        }

        LONG CALLBACK handler(EXCEPTION_POINTERS *e)
        {
            const DWORD code = e->ExceptionRecord->ExceptionCode;
            if (code == EXCEPTION_ACCESS_VIOLATION && e->ExceptionRecord->NumberParameters >= 2)
            {
                const uintptr_t at = static_cast<uintptr_t>(e->ExceptionRecord->ExceptionInformation[1]);
                if (at < g_pageLo || at >= g_pageHi)
                    return EXCEPTION_CONTINUE_SEARCH;
                const bool write = e->ExceptionRecord->ExceptionInformation[0] == 1;
                const uint32_t guest = static_cast<uint32_t>(at - reinterpret_cast<uintptr_t>(g_ram));
                {
                    std::lock_guard<std::mutex> lock(g_mutex);
                    bool inside = false;
                    for (const Range &r : g_ranges)
                        if (guest >= r.lo && guest < r.hi)
                        {
                            inside = true;
                            ++g_byGuest[{g_pc ? g_pc() : 0, r.lo, guest - r.lo, write}];
                            ++g_byNative[chain(*e->ContextRecord, write)];
                            break;
                        }
                    if (!inside)
                        ++g_outside;
                }
                // Give the page (and the next, for an access across the boundary) back for one instruction.
                t_page = at & ~uintptr_t(0xfff);
                protect(t_page, PAGE_READWRITE);
                if (t_page + 0x1000 < g_pageHi)
                    protect(t_page + 0x1000, PAGE_READWRITE);
                e->ContextRecord->EFlags |= 0x100; // the trap flag: single step
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (code == EXCEPTION_SINGLE_STEP && t_page)
            {
                protect(t_page, PAGE_NOACCESS);
                if (t_page + 0x1000 < g_pageHi)
                    protect(t_page + 0x1000, PAGE_NOACCESS);
                t_page = 0;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            return EXCEPTION_CONTINUE_SEARCH;
        }
#endif
    }

    void start(uint8_t *ram, std::function<uint32_t()> pc)
    {
        const char *env = std::getenv("DC_WATCH");
        if (!env || !*env)
            return;
        for (const char *p = env; *p;)
        {
            char *end = nullptr;
            const uint32_t lo = static_cast<uint32_t>(std::strtoul(p, &end, 16));
            if (*end != '-')
                break;
            const uint32_t hi = static_cast<uint32_t>(std::strtoul(end + 1, &end, 16));
            if (hi > lo && hi <= 0x2000000u)
                g_ranges.push_back({lo, hi});
            p = *end == ',' ? end + 1 : end;
            if (*end != ',')
                break;
        }
        if (g_ranges.empty())
        {
            std::fprintf(stderr, "[dc:watch] DC_WATCH=%s: no range (lo-hi in hex)\n", env);
            return;
        }
#ifdef _WIN32
        g_ram = ram;
        g_pc = std::move(pc);
        uint32_t lo = g_ranges[0].lo, hi = g_ranges[0].hi;
        for (const Range &r : g_ranges)
            lo = std::min(lo, r.lo), hi = std::max(hi, r.hi);
        g_pageLo = (reinterpret_cast<uintptr_t>(ram) + lo) & ~uintptr_t(0xfff);
        g_pageHi = (reinterpret_cast<uintptr_t>(ram) + hi + 0xfff) & ~uintptr_t(0xfff);
        AddVectoredExceptionHandler(1, handler);
        for (uintptr_t page = g_pageLo; page < g_pageHi; page += 0x1000)
            protect(page, PAGE_NOACCESS);
        std::printf("[dc:watch] watching 0x%x..0x%x (%zu ranges, %llu pages)\n", lo, hi, g_ranges.size(),
                    (unsigned long long)((g_pageHi - g_pageLo) / 0x1000));
#else
        (void)ram;
        (void)pc;
        std::fprintf(stderr, "[dc:watch] only on Windows\n");
#endif
    }

    void stop()
    {
#ifdef _WIN32
        if (g_ram)
            for (uintptr_t page = g_pageLo; page < g_pageHi; page += 0x1000)
                protect(page, PAGE_READWRITE);
#endif
    }

    void report(const std::function<std::string(uint32_t)> &name)
    {
        if (g_ranges.empty() || !g_ram)
            return;
        stop();
        std::lock_guard<std::mutex> lock(g_mutex);
        // By range and guest function: its touches, reads and writes, and the offsets' span.
        struct Sum { uint64_t reads = 0, writes = 0; uint32_t lo = ~0u, hi = 0; std::string name; };
        std::map<std::pair<uint32_t, std::string>, Sum> byName;
        for (const auto &[k, n] : g_byGuest)
        {
            const std::string f = name ? name(k.pc) : std::string();
            Sum &s = byName[{k.range, f.empty() ? "?" : f}];
            (k.write ? s.writes : s.reads) += n;
            s.lo = std::min(s.lo, k.offset);
            s.hi = std::max(s.hi, k.offset);
        }
        std::vector<std::pair<uint64_t, std::pair<uint32_t, std::string>>> order;
        for (const auto &[f, s] : byName)
            order.emplace_back(s.reads + s.writes, f);
        std::sort(order.rbegin(), order.rend());
        std::printf("[dc:watch] %zu guest functions, %llu touches outside the ranges\n", order.size(),
                    (unsigned long long)g_outside);
        for (const auto &[n, f] : order)
        {
            const Sum &s = byName[f];
            std::printf("[dc:watch] guest %10llu reads %10llu writes  0x%07x +0x%05x..+0x%05x  %s\n",
                        (unsigned long long)s.reads, (unsigned long long)s.writes, f.first, s.lo, s.hi,
                        f.second.c_str());
        }
        for (const auto &[k, n] : g_byNative)
        {
            std::printf("[dc:watch] native %s %llu", k.write ? "write" : "read", (unsigned long long)n);
            for (uintptr_t a : k.at)
                if (a)
                    std::printf(" +0x%llx", (unsigned long long)a);
            std::printf("\n");
        }
        // The pcs themselves, for a closer look (DC_WATCH_PCS=1).
        if (std::getenv("DC_WATCH_PCS"))
            for (const auto &[k, n] : g_byGuest)
                std::printf("[dc:watch] pc 0x%08x 0x%07x +0x%05x %s %llu\n", k.pc, k.range, k.offset,
                            k.write ? "write" : "read", (unsigned long long)n);
    }
}
