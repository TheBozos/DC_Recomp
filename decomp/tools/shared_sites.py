"""The generated code's sites BozoEngine's shared routines bind by (decomp/README.md, "Shared library routines").

Reads the recompiler's output for the main ELF (build/decomp/dc_gen/dc_*.cpp) and writes decomp/core/shared_sites.cpp:
- every bozo_tail_call (a tail call through the dispatcher), as (the entry of the function holding it, its target):
  BindOptions::tailCallSites, so that a shared routine makes each tail call in the form the generated code does;
- every bozo_native_instruction site (dc_native.patches' patched instructions): BindOptions::patched.

    python -I decomp/tools/shared_sites.py [build/decomp/dc_gen] [decomp/core/shared_sites.cpp]

Run it again after a change to the recompiler's settings or the patches; install.cpp fails at start-up when a shared
routine's binding reaches a site this table does not have (the binder's notes name it).
"""
import pathlib
import re
import sys

here = pathlib.Path(__file__).resolve().parents[2]
gen = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else here / "build/decomp/dc_gen"
out = pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else here / "decomp/core/shared_sites.cpp"

body = re.compile(r"^(?:static )?void body_0x([0-9a-f]+)\(")
tail = re.compile(r"bozo_tail_call\(rdram, ctx, rt, 0x([0-9a-f]+)u\)")
native = re.compile(r"bozo_native_instruction\(rdram, ctx, rt, 0x([0-9a-f]+)u\)")

tails, patched = set(), set()
for f in sorted(gen.glob("dc_[0-9]*.cpp")):
    entry = None
    for line in f.read_text(encoding="utf-8", errors="replace").splitlines():
        m = body.match(line)
        if m:
            entry = int(m.group(1), 16)
            continue
        for t in tail.findall(line):
            if entry is None:
                sys.exit(f"{f.name}: a bozo_tail_call outside any function body")
            tails.add((entry, int(t, 16)))
        for p in native.findall(line):
            patched.add(int(p, 16))
if not tails:
    sys.exit(f"no bozo_tail_call in {gen}: is it the recompiler's output?")


def rows(items, per):
    items = list(items)
    return "\n".join("    " + " ".join(items[i:i + per]) for i in range(0, len(items), per))


text = f"""// Written by decomp/tools/shared_sites.py from the recompiler's output (build/decomp/dc_gen): do not edit.
// The generated code's sites BozoEngine's shared routines bind by (install.cpp, bindSharedRoutines): its tail calls
// through the dispatcher (bozo_tail_call: the entry of the function holding one, its target) and its patched
// instructions (bozo_native_instruction, recomp/dc_native.patches).
#include "dc/decomp/routine.h"

namespace dc::decomp
{{
    const SharedSite kSharedTailCalls[] = {{
{rows((f"{{0x{a:06x}, 0x{t:06x}}}," for a, t in sorted(tails)), 4)}
    }};
    const size_t kSharedTailCallCount = sizeof kSharedTailCalls / sizeof kSharedTailCalls[0];
    const uint32_t kSharedPatched[] = {{
{rows((f"0x{p:06x}," for p in sorted(patched)), 8)}
    }};
    const size_t kSharedPatchedCount = sizeof kSharedPatched / sizeof kSharedPatched[0];
}}
"""
out.write_text(text, encoding="utf-8", newline="\n")
print(f"{out}: {len(tails)} tail-call sites, {len(patched)} patched sites")
