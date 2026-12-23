// Dark Cloud decompilation: a C++ stack of its own for the decompiled routines a thread runs (decomp/README.md, "How a
// native routine stops"), so that a stop inside one sets the stack aside, its locals and callers with it, and the thread runs on
// from there later.
#pragma once

namespace dc::decomp::fiber
{
    struct Stack; // one stack, with where it runs on
    Stack *create(void (*body)());  // body never returns: it switches away
    void destroy(Stack *stack);     // one that does not run
    void switchTo(Stack *to);       // from the stack that runs now (null: the host's own)
    Stack *running();               // null: the host's own
}
