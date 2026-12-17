// DC_PROFILE=<file>: a sampling profiler for the host thread that starts the program (the game's). A thread suspends
// it every millisecond (spinning on the performance counter: a core), reads its instruction pointer and walks its
// stack (the x64 unwind tables), and at exit writes one line a sample: the addresses, leaf first, relative to the
// image base the linker chose (0x140000000), so `nm` maps them. decomp/tools/profile.py <exe> <file> sums them by
// function, self and inclusive. Nothing runs without DC_PROFILE.
#ifdef _WIN32
#include <windows.h>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <vector>

namespace
{
    struct Profiler
    {
        static constexpr int kDepth = 48;
        HANDLE target = nullptr;
        std::thread sampler;
        std::atomic<bool> stop{false};
        std::vector<uint64_t> samples; // each: count, then that many addresses
        const char *path = nullptr;

        Profiler()
        {
            path = std::getenv("DC_PROFILE");
            if (!path || !*path)
                return;
            DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &target,
                            THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, 0);
            sampler = std::thread([this] { run(); });
        }
        ~Profiler()
        {
            if (!target)
                return;
            stop = true;
            sampler.join();
            const uint64_t base = reinterpret_cast<uint64_t>(GetModuleHandleW(nullptr));
            if (FILE *f = std::fopen(path, "w"))
            {
                for (size_t i = 0; i < samples.size();)
                {
                    const uint64_t n = samples[i++];
                    for (uint64_t k = 0; k < n; ++k)
                        std::fprintf(f, k ? " %llx" : "%llx",
                                     (unsigned long long)(samples[i++] - base + 0x140000000ull));
                    std::fputc('\n', f);
                }
                std::fclose(f);
            }
            CloseHandle(target);
        }
        void run()
        {
            uint64_t stack[kDepth];
            LARGE_INTEGER frequency, now, next;
            QueryPerformanceFrequency(&frequency);
            QueryPerformanceCounter(&next);
            while (!stop)
            {
                next.QuadPart += frequency.QuadPart / 1000;
                do
                    std::this_thread::yield(), QueryPerformanceCounter(&now);
                while (now.QuadPart < next.QuadPart);
                if (SuspendThread(target) == (DWORD)-1)
                    continue;
                CONTEXT c{};
                c.ContextFlags = CONTEXT_FULL;
                int n = 0;
                if (GetThreadContext(target, &c))
                    while (n < kDepth && c.Rip)
                    {
                        stack[n++] = c.Rip;
                        DWORD64 imageBase = 0;
                        PRUNTIME_FUNCTION fn = RtlLookupFunctionEntry(c.Rip, &imageBase, nullptr);
                        if (!fn)
                        {
                            // A leaf with no unwind data: its return address is on top of the stack.
                            c.Rip = *reinterpret_cast<DWORD64 *>(c.Rsp);
                            c.Rsp += 8;
                            continue;
                        }
                        void *handlerData = nullptr;
                        DWORD64 establisher = 0;
                        RtlVirtualUnwind(UNW_FLAG_NHANDLER, imageBase, c.Rip, fn, &c, &handlerData, &establisher,
                                         nullptr);
                    }
                ResumeThread(target);
                samples.push_back(n);
                samples.insert(samples.end(), stack, stack + n);
            }
        }
    };
    Profiler g_profiler;
}
#endif
