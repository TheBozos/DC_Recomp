// Dark Cloud decompilation: the decompiled routines' stacks (fiber.h): Windows' fibers, ucontext elsewhere.
#include "fiber.h"

#include <cstddef>
#include <cstdio>
#include <cstdlib>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/mman.h>
#include <ucontext.h>
#endif

namespace dc::decomp::fiber
{
    namespace
    {
        // Reserved, not used: a page is only real once it is touched. The routines run the engine's services on it too.
        constexpr size_t kStackSize = 8u << 20;
        thread_local Stack *t_running = nullptr;

        [[noreturn]] void fail(const char *what)
        {
            std::fprintf(stderr, "[dc:decomp] %s\n", what);
            std::abort();
        }
    }

    Stack *running() { return t_running; }

#ifdef _WIN32
    struct Stack
    {
        void *fiber;
        void (*body)();
    };
    namespace
    {
        thread_local void *t_host = nullptr;
        void WINAPI start(void *self)
        {
            static_cast<Stack *>(self)->body();
            fail("a decompiled routine's stack ended");
        }
    }
    Stack *create(void (*body)())
    {
        Stack *s = new Stack{nullptr, body};
        s->fiber = CreateFiberEx(64u << 10, kStackSize, FIBER_FLAG_FLOAT_SWITCH, start, s);
        if (!s->fiber)
            fail("no memory for a decompiled routine's stack");
        return s;
    }
    void destroy(Stack *stack)
    {
        DeleteFiber(stack->fiber);
        delete stack;
    }
    void switchTo(Stack *to)
    {
        if (!t_host)
        {
            t_host = IsThreadAFiber() ? GetCurrentFiber() : ConvertThreadToFiberEx(nullptr, FIBER_FLAG_FLOAT_SWITCH);
            if (!t_host)
                fail("the game's thread cannot switch stacks");
        }
        t_running = to;
        SwitchToFiber(to ? to->fiber : t_host);
    }
#else
    struct Stack
    {
        ucontext_t context;
        void (*body)();
    };
    namespace
    {
        thread_local ucontext_t t_host;
        void start()
        {
            t_running->body();
            fail("a decompiled routine's stack ended");
        }
    }
    Stack *create(void (*body)())
    {
        Stack *s = new Stack{{}, body};
        void *memory = mmap(nullptr, kStackSize, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
        if (memory == MAP_FAILED || getcontext(&s->context) != 0)
            fail("no memory for a decompiled routine's stack");
        s->context.uc_stack.ss_sp = memory;
        s->context.uc_stack.ss_size = kStackSize;
        s->context.uc_link = nullptr;
        makecontext(&s->context, start, 0);
        return s;
    }
    void destroy(Stack *stack)
    {
        munmap(stack->context.uc_stack.ss_sp, kStackSize);
        delete stack;
    }
    void switchTo(Stack *to)
    {
        Stack *from = t_running;
        t_running = to;
        swapcontext(from ? &from->context : &t_host, to ? &to->context : &t_host);
    }
#endif
}
