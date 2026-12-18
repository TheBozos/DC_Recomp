// DC_PROFILE=<file>: a sampling profiler for the host thread that starts the program (the game's). A thread suspends
// it every millisecond (spinning on the performance counter: a core), reads its instruction pointer and walks its
// stack (the x64 unwind tables), and at exit writes one line a sample: the addresses, leaf first, relative to the
// image base the linker chose (0x140000000), so `nm` maps them. decomp/tools/profile.py <exe> <file> sums them by
// function, self and inclusive. Nothing runs without DC_PROFILE.
// A crash of the headless build (which has no crash handler of its own: the window build installs the engine's) prints
// "[dc:crash]" lines to stderr: the exception's code and address, then the faulting thread's stack walked the same
// way, rebased the same way, for decomp/tools/profile.py's symbols (or `nm`), and the decompiled routines it is in.
// A build that installs its own handler later replaces this one.
#ifdef _WIN32
#include <windows.h>

#include <atomic>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <vector>

namespace dc::decomp
{
    void crashNote(std::FILE *out); // install.cpp: the decompiled routines running
}

namespace
{
    // The stack of a thread's context, leaf first: n addresses into out.
    int walk(CONTEXT c, uint64_t *out, int depth)
    {
        int n = 0;
        while (n < depth && c.Rip)
        {
            out[n++] = c.Rip;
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
            RtlVirtualUnwind(UNW_FLAG_NHANDLER, imageBase, c.Rip, fn, &c, &handlerData, &establisher, nullptr);
        }
        return n;
    }

    uint64_t rebased(uint64_t a)
    {
        return a - reinterpret_cast<uint64_t>(GetModuleHandleW(nullptr)) + 0x140000000ull;
    }

    LONG WINAPI crashed(EXCEPTION_POINTERS *e)
    {
        const EXCEPTION_RECORD &r = *e->ExceptionRecord;
        std::fprintf(stderr, "[dc:crash] exception %08lx at %llx", (unsigned long)r.ExceptionCode,
                     (unsigned long long)rebased(reinterpret_cast<uint64_t>(r.ExceptionAddress)));
        if (r.ExceptionCode == EXCEPTION_ACCESS_VIOLATION && r.NumberParameters >= 2)
            std::fprintf(stderr, " (%s %llx)", r.ExceptionInformation[0] ? "writing" : "reading",
                         (unsigned long long)r.ExceptionInformation[1]);
        std::fputc('\n', stderr);
        uint64_t stack[64];
        const int n = walk(*e->ContextRecord, stack, 64);
        std::fprintf(stderr, "[dc:crash] stack");
        for (int i = 0; i < n; ++i)
            std::fprintf(stderr, " %llx", (unsigned long long)rebased(stack[i]));
        std::fputc('\n', stderr);
        dc::decomp::crashNote(stderr);
        std::fflush(stderr);
        return EXCEPTION_CONTINUE_SEARCH;
    }

    // abort() (std::terminate's too) ends the process by a fast fail, which no exception filter sees: its stack and the
    // decompiled routines running, printed first.
    void aborted(int)
    {
        CONTEXT c{};
        RtlCaptureContext(&c);
        uint64_t stack[64];
        const int n = walk(c, stack, 64);
        std::fprintf(stderr, "[dc:crash] abort; stack");
        for (int i = 0; i < n; ++i)
            std::fprintf(stderr, " %llx", (unsigned long long)rebased(stack[i]));
        std::fputc('\n', stderr);
        dc::decomp::crashNote(stderr);
        std::fflush(stderr);
    }

    struct CrashReport
    {
        CrashReport()
        {
            std::signal(SIGABRT, aborted);
            SetUnhandledExceptionFilter(crashed);
            ULONG guarantee = 64 * 1024; // room for the report on a thread that overflowed its stack
            SetThreadStackGuarantee(&guarantee);
        }
    };
    CrashReport g_crashReport;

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
            if (FILE *f = std::fopen(path, "w"))
            {
                for (size_t i = 0; i < samples.size();)
                {
                    const uint64_t n = samples[i++];
                    for (uint64_t k = 0; k < n; ++k)
                        std::fprintf(f, k ? " %llx" : "%llx",
                                     (unsigned long long)rebased(samples[i++]));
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
                const int n = GetThreadContext(target, &c) ? walk(c, stack, kDepth) : 0;
                ResumeThread(target);
                samples.push_back(n);
                samples.insert(samples.end(), stack, stack + n);
            }
        }
    };
    Profiler g_profiler;
}
#endif
