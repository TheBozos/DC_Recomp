// The pages of guest RAM written since a point (pages.h).
#include "pages.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <mutex>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace dc::decomp::pages
{
    namespace
    {
        uint8_t *g_ram = nullptr;
        uint32_t g_size = 0, g_shift = 0, g_count = 0; // g_shift: how far into its host page RAM starts
        bool g_tracked = false;
        std::vector<uint8_t> g_flags;    // a piece in g_list
        std::vector<uint32_t> g_list;    // reserved whole: the fault handler never allocates
        std::vector<uint32_t> g_sorted;
        std::mutex g_mutex;

        bool partial(uint32_t piece) { return end(piece) - begin(piece) != kPage; }

        void mark(uint32_t piece)
        {
            if (!g_flags[piece])
                g_flags[piece] = 1, g_list.push_back(piece);
        }

#ifdef _WIN32
        // Pieces [first, last), whole pages.
        void protect(uint32_t first, uint32_t last, DWORD mode)
        {
            DWORD old = 0;
            if (first < last && !VirtualProtect(g_ram + begin(first), size_t(last - first) * kPage, mode, &old))
            {
                std::fprintf(stderr, "[dc:decomp] the check's pages: VirtualProtect failed (%lu)\n", GetLastError());
                std::abort();
            }
        }

        LONG CALLBACK handler(EXCEPTION_POINTERS *e)
        {
            if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION ||
                e->ExceptionRecord->NumberParameters < 2 || e->ExceptionRecord->ExceptionInformation[0] != 1)
                return EXCEPTION_CONTINUE_SEARCH;
            const uintptr_t at = e->ExceptionRecord->ExceptionInformation[1], ram = reinterpret_cast<uintptr_t>(g_ram);
            if (at < ram || at - ram >= g_size)
                return EXCEPTION_CONTINUE_SEARCH;
            std::lock_guard<std::mutex> lock(g_mutex);
            uint32_t piece = pieceAt(static_cast<uint32_t>(at - ram));
            // A write across a page's end may report its first byte, on a page free already: the next page's then.
            if (g_flags[piece] && (at & (kPage - 1)) >= kPage - 64 && piece + 1 < g_count)
                ++piece;
            if (!g_flags[piece])
            {
                mark(piece);
                protect(piece, piece + 1, PAGE_READWRITE);
            }
            return EXCEPTION_CONTINUE_EXECUTION; // or another thread's fault freed it
        }
#endif
    }

    uint32_t count() { return g_count; }
    uint32_t pieceAt(uint32_t at) { return (at + g_shift) / kPage; }
    uint32_t begin(uint32_t piece) { return piece == 0 ? 0 : piece * kPage - g_shift; }
    uint32_t end(uint32_t piece) { return std::min(g_size, (piece + 1) * kPage - g_shift); }

    bool start(uint8_t *ram, uint32_t size)
    {
        g_ram = ram, g_size = size;
        g_shift = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ram) & (kPage - 1));
        g_count = pieceAt(size - 1) + 1;
        g_flags.assign(g_count, 0);
        g_list.reserve(g_count);
        for (uint32_t i = 0; i < g_count; ++i)
            mark(i);
#ifdef _WIN32
        const char *watch = std::getenv("DC_WATCH");
        g_tracked = !(watch && *watch) && AddVectoredExceptionHandler(1, handler) != nullptr;
#endif
        return g_tracked;
    }

    const std::vector<uint32_t> &written()
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_sorted = g_list;
        std::sort(g_sorted.begin(), g_sorted.end());
        return g_sorted;
    }

    void clear()
    {
        if (!g_tracked)
            return;
#ifdef _WIN32
        std::lock_guard<std::mutex> lock(g_mutex);
        std::sort(g_list.begin(), g_list.end());
        for (size_t i = 0; i < g_list.size();)
        {
            size_t j = i;
            while (j < g_list.size() && g_list[j] == g_list[i] + (j - i) && !partial(g_list[j]))
                ++j;
            if (j == i)
            {
                ++i; // a partial piece: never protected, listed again below
                continue;
            }
            protect(g_list[i], g_list[j - 1] + 1, PAGE_READONLY);
            i = j;
        }
        for (const uint32_t piece : g_list)
            g_flags[piece] = 0;
        g_list.clear();
        if (partial(0))
            mark(0);
        if (partial(g_count - 1))
            mark(g_count - 1);
#endif
    }
}
