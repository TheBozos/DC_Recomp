// DC_DECOMP_STUB_SYSCALLS=1, a coverage tool of dc-headless (decomp/README.md, "Verifying"), never the game's runs: what
// the engine has no service for, where the routines the game never calls go (the kernel's ExecPS2, the event flags,
// Exit; the cache's diagnostics; VSync's and the serial port's registers), answered here instead of ending the run:
// - a syscall with no service returns at once, its registers as they were; Exit ends the call that reached it;
// - cop0's TagLo and TagHi read 0, their writes dropped;
// - INTC_STAT (0x1000F000) reads every interrupt raised, the serial port's status (0x1000F130) idle; writes to both
//   and to its transmit FIFO (0x1000F180) are dropped.
// The generated code and the decompiled routines both reach these through the engine's entry points (bozo_syscall,
// bozo_cop0_read/write, bozo_io_read/write), which dc-headless links wrapped (-Wl,--wrap, by their mangled names), so
// none, on and both sides of the check behave alike and the routine's own code is what is compared. Without the
// variable every one goes to the engine.
#include "bozo/ee/dispatcher.h"
#include "bozo/runtime.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace
{
    bool stubbing()
    {
        static const bool stub = std::getenv("DC_DECOMP_STUB_SYSCALLS") != nullptr;
        return stub;
    }
    bool stubbedTag(uint32_t reg) { return stubbing() && (reg == 28 || reg == 29); }
}

extern "C" void __real__Z12bozo_syscallPhP12R5900ContextP7Runtimej(uint8_t *rdram, R5900Context *ctx, Runtime *rt,
                                                                    uint32_t code);

extern "C" void __wrap__Z12bozo_syscallPhP12R5900ContextP7Runtimej(uint8_t *rdram, R5900Context *ctx, Runtime *rt,
                                                                    uint32_t code)
{
    if (stubbing())
    {
        const int32_t n = ctx->r[3].sw[0];
        // The numbers the dispatcher serves (Dispatcher::syscall): SetupThread, SetupHeap, the SIF DMA's two, the
        // kernel's calls.
        const bool served = n == 60 || n == 61 || n == 118 || n == -118 || n == 119 || n == -119 ||
                            bozo::ee::kernelCallBySyscall(n) != bozo::ee::KernelCall::None;
        if (!served)
        {
            static int reported = 0;
            if (reported++ < 200)
                std::fprintf(stderr, "[dc:decomp] syscall %d at 0x%x: no service, stubbed\n", n, ctx->pc);
            // Exit (4): the program ends; here the call that reached it does (abort, _exit, the exception runtime's
            // terminate), unwound as a stop is, where returning would loop for ever in abort.
            if (n == 4)
                ctx->leaving = true;
            return;
        }
    }
    __real__Z12bozo_syscallPhP12R5900ContextP7Runtimej(rdram, ctx, rt, code);
}

// cop0's TagLo and TagHi (28, 29: the data cache's diagnostics, which _sceSDC and _sceIDC read and write walking the
// cache's lines). Every other cop0 register is the engine's.
extern "C" uint32_t __real__Z14bozo_cop0_readP12R5900ContextP7Runtimej(R5900Context *ctx, Runtime *rt, uint32_t reg);
extern "C" void __real__Z15bozo_cop0_writeP12R5900ContextP7Runtimejj(R5900Context *ctx, Runtime *rt, uint32_t reg,
                                                                      uint32_t value);


extern "C" uint32_t __wrap__Z14bozo_cop0_readP12R5900ContextP7Runtimej(R5900Context *ctx, Runtime *rt, uint32_t reg)
{
    return stubbedTag(reg) ? 0u : __real__Z14bozo_cop0_readP12R5900ContextP7Runtimej(ctx, rt, reg);
}

extern "C" void __wrap__Z15bozo_cop0_writeP12R5900ContextP7Runtimejj(R5900Context *ctx, Runtime *rt, uint32_t reg,
                                                                      uint32_t value)
{
    if (!stubbedTag(reg))
        __real__Z15bozo_cop0_writeP12R5900ContextP7Runtimejj(ctx, rt, reg, value);
}

// INTC_STAT (VSync's wait for the vblank's start) and the serial port (kputchar's). uint64_t is unsigned long on Linux,
// the last letter of bozo_io_write's mangled name (CMakeLists.txt's dc_u64_letter).
#ifndef _WIN32
#define __real__Z13bozo_io_writeP12R5900ContextP7Runtimejjy __real__Z13bozo_io_writeP12R5900ContextP7Runtimejjm
#define __wrap__Z13bozo_io_writeP12R5900ContextP7Runtimejjy __wrap__Z13bozo_io_writeP12R5900ContextP7Runtimejjm
#endif
extern "C" uint64_t __real__Z12bozo_io_readP12R5900ContextP7Runtimejj(R5900Context *ctx, Runtime *rt, uint32_t address,
                                                                      uint32_t size);
extern "C" void __real__Z13bozo_io_writeP12R5900ContextP7Runtimejjy(R5900Context *ctx, Runtime *rt, uint32_t address,
                                                                     uint32_t size, uint64_t value);

extern "C" uint64_t __wrap__Z12bozo_io_readP12R5900ContextP7Runtimejj(R5900Context *ctx, Runtime *rt, uint32_t address,
                                                                      uint32_t size)
{
    if (stubbing() && address == 0x1000f000u)
        return 0xffffffffu;
    if (stubbing() && address == 0x1000f130u)
        return 0;
    return __real__Z12bozo_io_readP12R5900ContextP7Runtimejj(ctx, rt, address, size);
}

extern "C" void __wrap__Z13bozo_io_writeP12R5900ContextP7Runtimejjy(R5900Context *ctx, Runtime *rt, uint32_t address,
                                                                     uint32_t size, uint64_t value)
{
    if (stubbing() && (address == 0x1000f000u || address == 0x1000f180u))
        return;
    __real__Z13bozo_io_writeP12R5900ContextP7Runtimejjy(ctx, rt, address, size, value);
}
