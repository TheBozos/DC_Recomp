# Dark Cloud decompilation

Dark Cloud's own code rewritten as readable C++: every function of the game whose code runs, 3,943 routines. This is not
a matching decompilation (no attempt to rebuild SCUS_971.11 byte for byte): the goal is code that says what the game does
and behaves exactly like the original. Each routine replaces the recompiled one at its address, and the game's state
lives in native structures, not in the PS2's memory image.

| | Routines |
|---|---|
| Ordinary C++ functions (`DC_FUNCTION`), in `src/` | 3,431 |
| Still by registers (`DC_ROUTINE`): eight thread, cache and VU0 kernel calls (`src/syslib.cpp`) and two shells that must run on from a save state, `main` and `MGEndFrame` | 10 |
| Library code (newlib, libm, the Sony SDK, libvu0) answered by BozoEngine's shared routines (`src/shared.cpp`) | 500 |

## Layout

| Path | What |
|---|---|
| `src/*.cpp` | The game's routines, one file per class or subsystem. |
| `include/dc/decomp/functions.h` | Every function of the game by its name, with its parameters and result. |
| `include/dc/decomp/records.h` | The game's classes and structures (about 800), every offset asserted, and the named objects of each type. |
| `include/dc/decomp/globals.h` | The game's tables and buffers by name. |
| `include/dc/decomp/texts.h` | The game's texts and where it keeps each: `printf("OK\n")` finds its address there when compiled. |
| `include/dc/decomp/world.h`, `core/world.cpp` | The game's variables as one C++ struct, `World`. |
| `include/dc/decomp/types.h` | `Float`, `Pointer<T>`, `Address`. |
| `include/dc/decomp/game.h` | `DC_FUNCTION`, calls, locals with an address. |
| `include/dc/decomp/guest.h`, `routine.h` | The register form: the PS2's memory, `Call`, `DC_ROUTINE`. |
| `core/install.cpp` | Binds the routines, runs them, the `DC_DECOMP` modes, the differential check. |
| `core/record.cpp` | The native blocks. |
| `core/pages.cpp`, `watch.cpp`, `profile.cpp` | What a check looks at, the memory watch, the profiler. |
| `core/shared_sites.cpp`, `tools/shared_sites.py` | The generated code's places the shared routines need (written again after a change to the recompiler's settings). |
| `tools/` | The checks ("Verifying"). |

Every `.cpp` here is built into `dc-headless` and `dc` (an object library, CMakeLists.txt). `tools/dc_bozo_externals.py`
reads the address of each routine and makes it an external of the generated code, so every call to it, direct or not,
reaches the C++.

## A routine

```cpp
// int BtMiniChrSelect_Loop(): one frame of the character select; 1 once it closed.
DC_FUNCTION(0x1d32d0, "BtMiniChrSelect_Loop__Fv", int, BtMiniChrSelect_Loop, ())
{
    World &w = world();
    ...
    StartQuickChange(w.readBuffer, 0x17, item, w.btMiniChr);
```

`DC_FUNCTION(address, symbol, result, name, (parameters))`; an overlay's is `DC_OVERLAY_FUNCTION(title | dun, ...)`,
since the title's and the dungeon's code share their addresses. The symbol is the original's own (CodeWarrior C++ names).

- **Calls** are by name (`functions.h`), whatever answers: a routine here, the port's own version, the engine's library.
  A virtual method goes through its class's table (`Method<R(P...)>` in `records.h`), a computed address through
  `callAt<R>(address, ...)`.
- **A routine handed to another** is its `address`: `MenuPolygonDraw(alpha, MenuCharaPolyDraw.address)`.
- **Names** of parameters and locals are ours, from what each one holds; `unused` is a parameter the routine never reads.
- **`fromUnsigned(value)`** is the PS2's way from an unsigned number to a float (halved, converted, doubled).
- **`Float`** is the PS2's float. Its arithmetic is not IEEE (no infinities, other rounding), so nothing is computed with
  the host's floats; plain copies may be.
- **`Pointer<T>`** is an address the game keeps in 32 bits. It reaches the bytes where they live, native block or not.
  `p.as<U>()` sees another type there, `AddressOf(p, member)` is a member's address.
- **The game's variables** are `world().name`; its named objects `mainMenu()`, `GamePad`, `CharaMain`.
- **Texts** are texts: `printf("OK\n")`. The game passes a text's address, looked up in `texts.h` when the code is compiled; a
  text it does not hold does not compile. Where one file uses two copies of a text, the second keeps its address with the
  text beside it.
- **Constants** are values: `*axis = {0.0f, 1.0f, 0.0f, 0.0f}`, `setAll(sizes, {3, 1, 3})`. `copyBlock` is a copy the original
  makes in a loop, whose turns take time.
- **`word90`, `half042`** in a structure is a field by its offset: the game only clears or copies it, or what it means is not
  known. The comment beside it says what is.
- **Locals handed out by address** stand on the game's own stack: `Local<Mat4> m;` or, laid out as the original's,
  `Frame<0x50> frame; Pointer<FVector> place(frame + 0x30);`. They start at zero. The original reads a few values it
  never set (a vector's fourth component, a chest's height as it looks for a free place) and gets whatever the stack
  held; here that is always zero.
- **`turn(condition)`** and **`loopTurned()`** mark a loop's turn back, `jumpTable()` a switch the original makes through
  a table. They take the time the original's branch takes and let the thread stop there. Leave them out and the game's
  clock parts from the original's.
- **`from(address, ...)`** on a call says which call it is to a port hook that asks (`runtime/dc_caller.h`);
  **`portSite(address, {registers})`** is a place inside a routine where the port has code of its own
  (`runtime/dc_port.cpp`).
- **What the port or the engine answers itself** (the native renderer's sprites and packets, some kernel and math calls)
  is decompiled too, marked `DC_REPLACED(address)` and never bound. The start stops if a mark is missing or wrong.
- **`DC_WAITS(address)`** marks a routine that waits for a frame, `DC_WAITS_FOR(address, object)` one that does only on that
  object: the differential check cannot run those.
- What the game does stays, even where it looks like a mistake, with a comment.

### How a native routine stops

The game is threads that stop when an event is due (a vblank, a semaphore). A routine entered from generated code runs on
a C++ stack of its own; when its thread stops, in it or below, the stack is set aside (`setAside`) and goes on when the
thread does. A routine reached from inside itself through a call it makes keeps the original's order of returns
(`Machine::Level`).

A save state can be written only when nothing is half-way, at a frame's end: only `main` and `MGEndFrame` are live
there, which is why those two keep labels a thread can start from. A state made by 0.9.0 or before may stand inside other
routines. It is known by its missing mark (`kRestartable`): the originals then run, with the game's variables back in
the PS2's memory, until `main` starts its next frame, and the C++ takes over. At most frames' ends something is half-way:
a save, and an online game that sends or takes a state, ask again at every safe point until nothing is
(`DC_TRACE_STACKS=1` names what they wait for). The online check compares the game's variables through
`NetplayOptions::portDigest`, which does not wait.

Two stacks of a thread can wait at the same site with the same `sp` (a routine without a frame, called through a port's
hook): `g_aside` keeps the innermost last, and that one goes on first.

### Compiler flags

`-fno-strict-aliasing -fwrapv -fno-aggressive-loop-optimizations`: the game reads one address as several types and
lets its integers wrap.

## Native state

The game's state is out of the PS2's 32 MB, never with two live copies.

- **The world** (`world.h`): the game's variables reached only by name, about 1,340 fields, each with its old address in a
  comment and in `core/world.cpp`.
- **The native blocks** (`core/record.cpp`): everything reached through pointers too, all of .data and .bss with the
  26 MB data arena, moved as whole host pages into native arrays. `at()` (and so `Pointer`) reaches a block where it
  lives. The guest pages it left are closed: a touch by anything that does not know of it faults, the block goes back
  there until the next frame, and `[dc:record]` lists it at exit. In a normal run that never happens.
- **Still in guest RAM**: the sound driver's buffers (the engine's services use them every frame), the stacks, the heap, the
  code and the bytes on partial pages at the regions' ends.
- **The port's code** reaches the game's bytes through `dc::decomp::home` (a variable) or `nativeAt` (a range, looked up
  again after every call), never by a raw address: `tools/porthomes.py` fails on one that does.
- **The engine's** file reads, sound transfers, string functions, save states and RAM hashes ask `nativeAt` too
  (`GuestMemory::setResolver`).
- **Save states** hold the world in a section of its own, `dc-world`, each field under its old address: a field an older
  state lacks is taken from the guest words. The online session compares it (`netOptions.hashSections`).

`DC_RECORD=0` and `DC_ARENA=0` keep the blocks, or the arena, in guest RAM.

## Verifying

The original is the reference: `DC_DECOMP=none` runs the recompiled game, nothing bound. With `PS2X_DETERMINISTIC=1` two
runs of the same code are the same, bit for bit, so a routine is right when the whole game's memory and clock stay the
original's.

| `DC_DECOMP` | |
|---|---|
| `on` (default) | The C++ runs. |
| `none` | Nothing bound: the original. |
| `off` | Bound, but each routine calls its original. |
| `check` | Each routine's calls are sampled: both versions run from the same state and are compared. |

**Whole runs.** `tools/coverage.sh <dc-headless> <tag> [frames] [jobs] [scenario...]` plays 82 scenarios in none and on: every
dungeon and town, the menus, a locked gate, shops, fishing, the georama, bosses, the story's scenes, the opening, a save and its load, a
new game, the cheats, and library routines called directly (`tools/coverage/`: a cheat script and a pad script each).
It prints both RAM hashes and the frames whose clock differs. `DC_COVERAGE_NONE=<tag>` takes the none side of an earlier
run. The game's stack is masked, and the variables' old homes.

**The stack's leftovers.** The original copies values it never set, so a few words of a run's memory hold junk of its stack,
where the C++ has zero. Run the on side twice, `DC_STACK_JUNK=<word>` set to two different words, then
`tools/junk.py <none> <a> <b>`: what follows the word is junk, what is the same in both runs and not in the original's is a
real difference. None is allowed beyond the known ones below.

| Scenario | Known difference |
|---|---|
| `boss4` | The boss's start position is a vector the original never sets; the fight follows from it. |
| `opening`, `scripttown` | 0x2A9FD0 and 0x2A9FD8: leftover registers copied into the sound library's send buffer, read by nothing. |
| `libtown1` | 0x1F070C4: a stack address the test itself passes. |
| The dungeon scenarios | The clock only, by a few cycles, in one of the two runs (`d2`, `d3` in both): a message that is not found leaves its window's size unset. |

**Per call.** `DC_DECOMP=check` (or `DC_COVERAGE_SIDE=check` with coverage.sh) compares memory, the results and the registers a
caller may read. It prints each mismatch, then every routine's calls, checks and failures. `DC_DECOMP_EVERY=1` checks every
call, `DC_DECOMP_OUTER=1` only the outermost. State the port keeps outside the game's memory and a hook moves must be
put back between the two sides (`core/install.cpp`). A check cannot tell
the stack's leftovers apart, so it names them too: the fourth word of a copied vector, the upper half of a flag, a
result nobody reads. It ends a run that waits inside a checked routine (the boot's `init_all`, some map changes), and
it fails on the kernel's or the IOP's own state, which is not put back: a semaphore, thread, DMA or RPC number.

**Statically.** `tools/audit.py <decomp/src> <dc_gen> [--where]` reads every routine against its original's generated code:
calls one has and the other lacks, variables, tables and texts the original never reaches, and `texts.h` against the game's
data. It covers what no scenario runs. Build with
`-Wtype-limits -Wsign-compare` after a change to a table's type: a comparison that lost its sign shows there.

**Co-op.** `tools/coop.sh <exe> <tag>` runs eight scenarios for four players in none and on, `tools/coop_net.sh` one of them online,
two to four copies on one PC, which must end on the same 64 MB with no desync.

**References.** `tools/verify.sh <exe> [tag]` runs four longer runs from local inputs (not in the repo): two walks in a dungeon, one
in a town, the boot.

### Finding a difference

- `DC_DECOMP_ONLY=a,b` keeps only those routines decompiled (parts of symbols or addresses), `DC_DECOMP_SKIP=a,b` all but those.
- `DC_DECOMP=check DC_DECOMP_CHECK=a,b` compares only those routines and runs the others decompiled.
- `BOZO_WATCH=<address>` prints who writes a word; `DC_WATCH=lo-hi` which guest code touches a range.
- `DC_FRAME_EVERY=1` prints the clock at every frame's end; `DC_TRACE_CHECKPOINTS=frame[,frames]` every place the thread
  could stop, to compare line by line with a none run's.
- `DC_DECOMP_CALLS=1` prints each routine's calls, `DC_TRACE_STACKS=1` the stacks set aside.
- `tools/ramhash.py a.bin b.bin` lists the ranges that differ, `tools/world.py <log> <ram.bin>` the variables.
- `DC_PROFILE=<file>` samples the game's thread, `tools/profile.py <exe> <file>` sums it by function. A crash of the headless
  build prints its stack and the routines it is in (`[dc:crash]`).
- Narrow it with full runs (`--frames n`): a run from a save state is not the run that wrote it, bit for bit.

## History

The routines were first written by registers, one C++ statement per instruction, each compared with its original down
to the last register (0.9.0). A converter then turned them into the functions here: it reads that form as the program it
is, finds the parameters, locals, loops and types, and writes C++ again. The register form's sources are at commit
`9429be5`, the converter and its hand-written parts at `267c5bb` (`decomp/tools/native`). Neither is needed to work on the
code: edit `src/` by hand, then run the checks.
