# Dark Cloud decompilation

Dark Cloud's own routines rewritten as readable C++, one at a time, each replacing the recompiled routine at its guest
address. This is not a matching decompilation (no attempt to rebuild SCUS_971.11 byte for byte): the goal is code
that says what the game does, behaves exactly like the original, and can later own the game's state natively.

The plan, shared with VP2S's decompilation (its `decomp/native-state` work):

1. **Typed views.** A C++ struct laid out like a game class (`src/object.h`: `CObject`), placed over the guest's
   bytes. The data stays in the 32 MB of EE RAM while recompiled code still reads it there.
2. **Routines.** Each of the class's routines ported to C++ against the view, bound by address (`DC_ROUTINE`), and
   checked against the recompiled original, below.
3. **Native state.** Once no recompiled code touches a piece of state any more, its storage moves out of guest RAM
   into a native struct, in a save-state section the netplay lockstep hashes (BozoEngine `FreeHost::hashSections`).
   Never two live copies. Now all of the game's .data and .bss (below, "Native state"); this branch pins
   BozoEngine 0.7.81 for its optional state sections, so older save states still load.

## Layout

| Path | What |
|---|---|
| `include/dc/decomp/guest.h` | Guest memory and pointers (`at`, `Ptr<T>`, `Vec4`) and the calling convention (`Call`). |
| `include/dc/decomp/records.h`, `tools/recview.py`, `tools/memview.py`, `tools/recmove.py` | The typed views over records reached through pointers too, and the tools that make them and move the others into the native world ("Typed records", "Typed views"). |
| `include/dc/decomp/routine.h` | `DC_ROUTINE(address, symbol, kind) { ... }`: a decompiled routine and its binding. |
| `core/install.cpp` | Binds every routine at start-up; the `DC_DECOMP` modes and the differential check. |
| `src/*.h`, `src/*.cpp` | The game's classes (views) and routines, one file per class or subsystem. |
| `src/shared.cpp`, `core/shared_sites.cpp` | The library functions BozoEngine's shared routines answer (`DC_SHARED`), and the generated code's sites their binding needs ("Shared library routines"). |
| `tools/shared_sites.py`, `tools/drop_routines.py` | Write `core/shared_sites.cpp` from the generated code; take DC's own copies of the `DC_SHARED` functions out of `src/`. |
| `tools/ref.sh`, `tools/verify.sh`, `tools/ramhash.py`, `tools/world.py` | The deterministic reference runs, their RAM hashes (the world's old homes masked, read from `core/world.cpp`) and diffs, the world against a reference's guest words. |
| `tools/coverage.sh`, `tools/coverage/` | The coverage suite: 81 scenarios (the opening, the title's attract scenes, treasure boxes, random walks of the town's menu, a fish caught, the shops, fishing, a house, the georama's edit menu, the East King's event, the menus, a save, its load and a new game among them, and script commands and library routines called directly), none against on. |
| `core/profile.cpp`, `tools/profile.py` | `DC_PROFILE`: a sampling profiler of the game's host thread, and its sums by function. |
| `tools/resumes.py` | Each routine's `DC_RESUMES` against the generated function's return addresses and checkpointed loop heads. |
| `tools/audit.py` | Static checks against the generated originals: address constants, typed views' fields, members named through a pointer and gp offsets no original uses, addresses taken from sp before `call.open`. |

Every `.cpp` here is built into `dc-headless` and `dc` (an object library, CMakeLists.txt). The address in each
`DC_ROUTINE` line is read by `tools/dc_bozo_externals.py`, which makes it an external of the generated code, so every
call to it, direct or indirect, reaches the decompiled routine.

## Writing a routine

- Read the recompiled routine (`build/<dir>/dc_gen/dc_*.cpp`: one statement per MIPS instruction, the symbol in a
  comment above it) and, for the structure, a Ghidra decompile (`build/re/decomp.sh`). The symbol table names every
  function (CodeWarrior C++ names, `nm`).
- Name what is understood (members, constants); keep what the game does even where it looks like a mistake, with a
  comment (`CObject::Initialize` gives its vectors a stale stack word as w).
- Do exactly what the original does to memory and to every general and floating-point register, temporaries
  included: dead by the ABI, a temporary can still reach memory (a later routine spills a dead register into its
  frame: a2 after `sceVu0CopyVector` ended up in a stack word of the main thread at 0x1fff4c8, nothing else changed),
  and then the run's RAM is no longer the reference's. Set them with `Call::leave*` in a block of their own, after
  the routine's real work, with a comment saying where they come from. VU0's registers are not compared by the check
  but are not all dead: `pre_trance_normal` loads a matrix into vf10-vf13 that `trance_normal` reads in later calls,
  and a VU0 register stored whole after a partial write carries its stale fields to memory (`trance_normal`'s normal
  gets vf22's old w). Read and leave those with `Call::readVf`/`leaveVf`; the RAM hash catches a miss. VU0's flags
  are free (the game clears the sticky ones before it reads them). The dead stack under sp is not reproduced.
- PS2 floats are not IEEE: arithmetic must go through `ps2float.h` (BozoEngine's `bozo::ps2f`), never the host's float
  unit: the FPU's add and sub truncate, VU0's (`ps2::vu`) round to nearest. Plain copies of float values are fine.
- EE time and stops: the thread may stop at any of the original's checkpoints (an event due) and then goes on from
  there in the recompiled original (BozoEngine kernel.md section 3b: code under an override *leaves* at a checkpoint;
  the stop is taken once the override returns). So a decompiled routine has every checkpoint the original has, in the
  same order and with the same cycles (`bozo::checkpoint(..., n, pc)` in the generated code: 8 at a call, 32 at a
  loop's turn back), and at each one the guest state is the original's at that pc: the registers, sp, its stack frame
  (`call.open(size, {saves})` as its prologue, `call.close` as its epilogue), ra at a call (`call.callSite(8, callee,
  site)`), VU0 registers a loop keeps (`ApplyMatrixN`'s matrix). When a checkpoint says the thread leaves
  (`call.checkpoint`/`callSite` true, `call.left()` after a nested routine) the routine returns at once and changes
  nothing more: its C++ state is dropped and the thread runs on from the guest state.
- Running on after a stop: in the routine again. Every pc the dispatcher can run a function on from after a stop
  inside it (each call's return address, each loop head a checkpoint names) is declared after the routine,
  `DC_RESUMES(0xADDR, 0xLABEL, ...)`, and bound at that pc (an `override` external there changes no generated code: a
  branch to it stays a goto; the dispatcher prefers an override at the pc to the original's resume entry). The body
  starts there with `call.from` = the label, from the guest state alone (`switch (call.from)` to a C++ label; the
  values it needs are in the registers and its frame, as the original's are). A nested level of a recursive routine
  runs on at its own label, its callers at theirs as each returns. So no original runs after a stop inside one of ours,
  which native state needs (an original would read the field's old guest word). `tools/resumes.py <build>/dc_gen`
  checks every routine's labels against the generated code's. DC_DECOMP=off leaves them unbound (bound, the
  original would run on inside an override, where generated code leaves at each recursive return: the town walk then
  drifts by a frame counter's tick); DC_DECOMP_SKIP runs the original's resume entry there. The check compares a resumed routine to the original's resume entry, run to the return the C++ side
  reached (every resume up to 4,096 per routine, then the usual sampling).
- A tail call the generated code makes to a known function (`j callee` after the epilogue: the frame popped, then the
  callee called directly, with no checkpoint) is `call.tailCall(callee)` after `r[29]` is set back: `callGuest` would
  charge a checkpoint and 8 cycles the original does not, and the frame left on would return with sp one frame low (the
  check found both in `sceVu0RotMatrix` and `sceVu0LightColorMatrix`; 21 tail calls, 10 of them popping a frame). Where
  the generated code makes it with `bozo_tail_call` (`sceResetttyinit`), the routine calls that too. A jump table's
  target that is none of its cases is dispatched as the generated code does (`bozo_call_indirect`: no checkpoint, ra
  kept), which is `call.tailCall(target)` too (8 routines; TMB's review of the shared library copies found it; and
  the 86 computed jumps of 32 game files whose fallback after their cases called the target as a call).
- Every register is compared at a routine's return, the dead ones too: `at` (r1) left as the original leaves it (the
  page of the last global it wrote, `InitEastKingEvent`), and the temporaries.
- Guest code is called on the thread's context (`call.callGuest(8, callee, site)`), so its own stops are taken as the
  original's would be (a recursive callee's return leaves too). A charge without the stop is not enough: VP2S found
  one that passed thousands of checks and still moved two scenes' RAM (the thread stopped later, at the caller's next
  checkpoint); in DC the routines had deferred 3,000 stops in r3 and 23,000 in the town walk before this rule. A
  routine of ours whose original calls blocking code works the same way (the block leaves in the callee). One that
  waits for a frame (a callee that spins until a vsync handler ends it: `wait_now_loading_vsync`) is marked
  `DC_WAITS(0xADDR)` (or `DC_OVERLAY_WAITS(module, 0xADDR)`) after it: the check cannot run it on its side, where
  nothing stops and the wait never ends, so it runs as in the on mode and is counted skipped. Its results are compared
  by the on mode's hashes and world (`tools/world.py`). Marked so far: `BtSystemScriptLoad`, the title's `RushInit`,
  `LoadData` and `OpeningInit`, `CGamePad::Init`, `MGInitVSyncCallBack` and `init_now_loading`, the shot effects'
  `Entry`s, `SndBgmFadeOutStop` (it waits for vblanks with `sceGsSyncV` as the music fades: its frames ended inside
  the check of `EditExit`, which put the clock back behind the last frame's end and stopped the run); a caller of a
  marked one is marked too (`EditExit`, `EditInLoop`). `DC_WAITS_FOR(0xADDR, object)` marks a routine that waits only
  when called on that object (its `a0`): `CRunScript`'s `run`, `resume`, `skip` and `exe` and `RunEvent` on the event's
  script (`kEdEventScript`), which loops on `_LOAD_SYNC` or `_LOAD_SND_SYNC` until a vsync lets the background read go
  on; the monsters' scripts stay checked. The event's own routines (`EdEventInit`, `EdRunEvent`, `EdResumeEvent`,
  `EdEventSkip`, `EdEventMode`, `EventMode`, `BtSystemScriptRun`) are `DC_WAITS`. A routine that calls `sceGsSyncV`,
  `WaitVSync` or `MGEndFrame`,
  or a caller of one, is marked (`main` and `EditLoop` among them). A check that runs past two minutes is named and
  ends the run (`[dc:decomp] the check of ... has run for two minutes`). A game frame that ends on a check's
  decompiled side is named too and ends the run (`[dc:decomp] a game frame ended in the check of ...`): the host's
  frame count and its last frame's clock cannot be put back with the rest.
- Where the generated code goes back to the dispatcher, ours does too, or the EE clock parts from the original's by a
  dispatch (8 cycles, a checkpoint) and the events due are taken elsewhere: a vblank then lands on the other side of a
  frame's end in some scene, and the game counts one frame more or less (coverage scenarios d1, d3 and d5 parted from
  none so, every check passing). A jump through a register (a jump table's `jr`) is `if (call.checkpoint(8, target))
  return; if (call.jump(target)) return;` before the `switch`: the dispatcher runs the thread on at the target, one of
  the routine's labels. A function that calls itself (13 of them: `CFrame`'s tree walks, `search_tree`,
  `CBound::UpDate`, `CheckRiverChain`) keeps the generated code's `recursed`: an invocation that made such a call
  returns through the dispatcher, unless it returns to one of its own calls to itself (a nested invocation:
  `call.recursedReturn(recursed, {sites})` after its close) or runs inside a port's out-call (a draw the port wraps),
  where it leaves instead right after its call to itself comes back (`call.recursionReturned(site)`). Both do nothing
  on the check's sides, where the original runs on a copy; the check cannot see them, so
  `DC_TRACE_CHECKPOINTS=frame[,frames]` prints the engine's checkpoint trace (every checkpoint's pc and cycle, every
  dispatch) to compare with a none run's line by line, and `DC_FRAME_EVERY=1` the clock at every frame's end. The same
  trace found the title and the dungeon sharing 12 addresses where one overlay's routine starts and the other's has a
  label: the thread running on at such a label went to the original (d4: a field's stale guest word read, the frame
  animations a frame behind from then on); a label of the resident module now wins there, and a resident routine's
  entry at another's label. The labels are overrides to the engine, and an override that does not come back to its
  return address (r31 as the label found it: what the last call there left) makes it stop there, the same as the
  generated code's return to the dispatcher, except at 0, where a handler or a thread returns to end: the vblank
  handler resumed after a round trip at `PlayTimeCount` (a frame long enough, the options screen open in town)
  faulted ("no code at 0x0"). A routine resumed at a label that returns to 0 hands the override its return address
  back, and the engine takes r31 (0) as the pc: the handler ends as the original's does.
- A routine the port wraps (the in-game cheats menu wraps the options' `MenuOptionKey` and `DrawMenuOption`,
  `runtime/dc_ingame_cheats.cpp`) is bound at its address all the same: the port's wrapper stays the address's
  function and calls the original through `dc::decomp::portOriginal(rt, addr)` (`core/install.cpp`), which runs the
  decompiled routine (or, unbound, the generated one).
- A routine the port replaces outright (its native renderer's sprites, packets and GS state: `src/sprite.cpp` and 76
  others) or one BozoEngine answers itself by its name (a kernel call such as `SyncDCache` or `_iSuspendThread`, a
  library function such as `__kernel_sinf` or `sqrt`: `FreeHost::setUp` binds them at every ELF function of that name)
  is decompiled all the same and marked `DC_REPLACED(0xADDR)`: never bound. Bound, it would take the port's or the
  engine's answer away (b87: the decompiled `__kernel_sinf` ran the game's float kernel where the engine's answers,
  and on mode drifted from none by a byte of the script VM's stack within 4 frames). The install asks the engine's
  library tables and kernel-call names (`engineAnswers`), lists every routine answered by the port or the engine
  without the mark and every mark neither answers, then stops.
- A routine in an overlay (the title's `title` module or the dungeon's `dun`, BozoEngine modules that share
  0x1DABD00..0x1F00000) is written with `DC_OVERLAY_ROUTINE(module, address, ...)` and `DC_OVERLAY_RESUMES(module,
  ...)`. It is bound at its address like any routine, but runs only while its module is the one resident there
  (`FunctionTable::generated(address)` is the module's function): otherwise the address belongs to the other overlay
  and its own generated code runs (`core/install.cpp`, `resident`). The modules' tables are passed to `install` by
  `dc_main.cpp`; `tools/dc_bozo_externals.py` writes the overlay routines' addresses to `dc_overlay_overrides.txt`,
  which becomes the overlay externals' overrides, and `tools/resumes.py` checks their labels against that module's
  generated code. The host binds the registry's overrides only at the externals `FreeHost::setUp` is given, so
  `dc_main.cpp` gives it the main image's together with each overlay external the registry answers. (Before that, no
  overlay routine ever ran: every call there went to the original, which kept the moved words in their guest homes.)
  The overlays' addresses collide: one overlay's routine can be another's call return label. A thread running on at
  such a pc while the other overlay is resident reaches the override first. `entry` then runs that overlay's function
  holding the pc from there (its resume entry), as the dispatcher would have with nothing bound.

### The routines' shape

A routine written from the generated code starts with one statement per instruction and its branches as jumps.
`tools/structure.py --write` gives the forward ones the shape of blocks: `if (c) goto L; ... L:` becomes
`if (!c) { ... }` (the condition turned round where it can be: `!=` for `==`, `>=` for `<`), innermost first; a
block that ends in a jump past the code after it takes that code as its `else`; a jump to the next line goes, and a
label nothing jumps to. A block does nothing at run time, so the resume dispatch's jumps to the labels inside one run
on as before; braces must pair inside it and no `case` may be in it. With `--loops`, a loop the original closes with
a back edge after its checkpoint (`L: ...; if (c) { if (call.checkpoint(32, X)) return; goto L; }`) becomes
`for (;;) { L: ...; if (!c) break; if (call.checkpoint(32, X)) return; }` (its body has no `break`, `continue` or
`case` of its own; a label the resume dispatch or a loop's entry at its test jumps to stays). 12,035 jumps became
blocks (1,611 with an else), 1,762 jumps to the next line went and 2,134 loops became `for (;;)`: 36384 gotos are left,
26638 of them the resume dispatch's `case`s, the rest a loop's entry at its test, the back edges of loops that hold
another's exit, and forward jumps whose code isn't a block (a jump out of one block into another, a shared exit).


`tools/fold.py --write` folds a temporary into its one use: `r[3].ud[0] = sx(a(call.ram).x);` then
`b(call.ram).y = r[3].uw[0];` becomes `b(call.ram).y = a(call.ram).x;`, and a chain of them one expression
(`f[0] = word(...); f[0] = bozo::fmul(call.ctx, f[1], f[0]);` becomes `f[0] = bozo::fmul(call.ctx, f[1], word(...));`).
Every register is compared at a routine's return and stands at each checkpoint as the original's, so only a write that
dies inside one stretch of plain statements goes: the write is a statement of its own (not a braceless `if`'s body:
b258's fold of `if (!bozo_native_instruction(...)) r[6].ud[0] = dword(...);` in `CGamePad` moved the title's runs,
which the check, sampling calls, did not see), its register is written again in full before any call, checkpoint,
label, brace, jump or `call.ctx` access (the FPU's `fadd`, `fsub`, `fmul` and `fdiv` are plain: they leave
FCR31 as it is, but for `fdiv`'s sticky division-by-zero bit), it is read once, nothing between writes what the value
reads (a register, or memory when it reads memory), and the value keeps its exact C++ type where it goes (`sx(X)`'s
low word is `uint32_t(X)`: X goes in as it is where its type is `uint32_t` or the use stores the whole word to a 32-bit
integer). 31,398 temporaries folded; the sources are 420357 lines.

## Verifying

Three checks, all needed before a routine counts as done:

1. **Binding alone changes nothing.** `DC_DECOMP=off` binds every routine but calls the recompiled original in
   place, with the world in its old guest home for the whole run (as loaded, back there after a state; brought out
   for the exit's summary and for a state written): the reference hashes must be the baseline's, bit for bit.
   `DC_DECOMP=none` binds nothing at all, the baseline itself (the world in its guest home too). The two agree on
   r3, r2 and the town walk, not on the boot: an original entered through off's wrapper runs inside an override,
   where a recursive original's every inner return leaves it, and `search_tree` (13.5 million calls building the
   disc's name tree) then stops far more often than in the game (frame 0 reached 11.8 million EE cycles later). The
   same holds for a routine skipped with `DC_DECOMP_SKIP`/`ONLY` (its labels stay bound): skipping `search_tree`
   moves the boot by 95 million cycles, so on the boot a bisection by skipping must leave it decompiled.
2. **Per call, differential.** `DC_DECOMP=check`: at the first 64 calls of each routine, every 256th after up to 1,000
   checks, then every 65,536th; called inside another decompiled routine (most calls, now the frame loops are decompiled
   too), until 8 checks, then every 65,536th call; never while a check runs (`DC_DECOMP_OUTER=1`: the outermost routine
   only; `DC_DECOMP_EVERY=1`: every call), the state (RAM, scratchpad, registers) is kept, the decompiled routine runs,
   the state is put back and the recompiled original runs (the decompiled routines it calls run their originals too;
   both sides with the cycle limit lifted, the decompiled side's guest calls on copies of the context, so neither stops
   half-way), and the two outcomes are compared: all of memory except the dead stack under the caller's sp, every GPR
   (128 bits) and FPR, HI/LO, FCR31, the return address, and the EE time charged (cycles and checkpoints). VU0's state
   is counted apart. The native state the decompiled side's calls move outside RAM is put back with the rest before the
   original runs: rand's sequence, the game's heap, the IOP heap, the disc library's drive and stream (not its open
   disc), the memory card library's (the cards, the result `sceMcSync` hands over, open files), and the compiled IOP
   modules' (the sound driver: its save-state part, `dc_audio.cpp`) when they can be saved then; and the port's in-game
   Options pages (`dc_ingame_cheats.cpp`), which wrap the options screen's keys with a page of their own (a Circle there
   goes back to their root page, and from the root starts the screen's fade: without it the two sides differed in
   `BattleMenuCursor` and `EdMenuMode`), the Cheats page's switches and one-shot edits (`dc_cheats.cpp`: the
   decompiled side took an edit and the original found none, and both toggled the same cheat: 15 failures of
   `motionDrive` and `EdMenuMode` in `dedits` and `options`), and the
   small facts the native renderer's hooks keep (`dc_native.cpp`: the depth of field's haze, a random walk at 0x1D18A00,
   2,050 failures of `MainDraw` and `EdDrawDOF` in the fishing scenario without it; the fishing line's points, counted,
   which ended `fishcatch` when `FishLineDraw` was checked from inside its loop). A state the port keeps outside RAM that
   a routine's hook moves belongs there. The run
   goes on from the original's outcome. At exit it prints each routine's calls, checks and failures; mismatches are printed as they
   happen (40, or `DC_DECOMP_REPORTS=n`).
3. **The whole run.** With the routines on (the default), the reference's RAM must be the baseline's with the game
   thread's stack and the world's old guest homes masked (`ramhash.py`'s `masked`: 0x1F80000-0x2000000, where the dead
   frames are; "Native state" below), and the world equal to the baseline's guest words (`world.py`). With the
   originals' frames written (above), r3 and r2 give the same `ram` on as off, bit for bit; the town walk differs in 124
   bytes of dead stack under sp. `ramhash.py a.bin b.bin` lists the ranges that differ. To find which routine moves it:
   `DC_DECOMP_ONLY=a,b` (symbol parts or 0x addresses) keeps only those decompiled, `DC_DECOMP_SKIP=a,b` the other way;
   `DC_DECOMP_TRACE=a,b` prints the first calls' sp and ra. The check lets VU0's registers differ; `DC_DECOMP_VF=n`
   (with the check) names the routines whose decompiled run leaves vf<n> other than the original's (three calls each),
   for a difference a later routine carries from a register to memory.

The references (local inputs, not in the repo: `build/re/map/dun.state`, its memory cards, `build/tmp/np/walk.pad`;
for the town, `build/re/decomp/town.cheat` and `town.pad`), deterministic: r3 and r2 walk the dungeon state with a
pad script; `t` warps from it to Norune with the port's cheat script (`54010 place 0`), walks, talks and opens menus
for 2,900 frames; `b` boots from power-on with no pad for 3,000 frames (`DC_REF_BOOT=1`: the disc's file table,
the sound's set-up, the opening). `decomp/tools/verify.sh <build>/dc-headless.exe [tag]` runs all four, on and in
check mode (`DC_VERIFY_MODES="none on check"` adds the baseline).

| Reference | Frames | `ram` (baseline) | `masked` |
|---|---|---|---|
| r3 | 54,600 | 051db307a44527b2 | b58262489ff8541d |
| r2 | 54,062 | 1e64422bdcde0da8 | ffee5883de2ab732 |
| t (town) | 57,400 | cff6d1c9c3d67a6f | e30ba050f2288532 |

(`masked` with the world's old homes masked: it changes with each field that moves; the 32 MB RAM build, BozoEngine
0.7.60 and 0.7.81 alike, DC_DECOMP=off; `build/tmp/np/run.sh` gives the same r3/r2 `ram` hashes from `build/bozo`; the town needs
`--cheat-script`, which the headless build now takes too.) A routine the references never call is not verified by
them: the check's summary lists the called ones.

**Coverage.** The four references see a dungeon, a town and the boot. `decomp/tools/coverage.sh <build>/dc-headless.exe
<tag> [frames] [jobs] [scenario...]` runs 23 more, none against on: 21 from the reference state to frame 58,200, each a
cheat script of `decomp/tools/coverage` warping to one of the seven dungeons (a monster summoned every 800 frames), the
seven towns, chapters 2, 4 and 6, the georama or the world map, then the same pad script (`wander.pad`: walking,
attacking, menus); `save` goes to Norune and saves to the memory card from the main menu (its own `save.pad`: the menu's
sixth entry in town, a new save directory, its file and icons); `menus` goes there too and opens every screen of the
town's menu but the save, a few keys in each (`menus.pad`: the characters, the weapons, the items, Atla's, the options,
the manual, then the move); `dmenus` the same in the first dungeon (`dmenus.pad`: the dungeon menu's entries a few keys
each, the map on SELECT); `shops` opens five of Norune's shops in turn with the warp's `shop <n>` (what a shopkeeper's
talk does when it ends: `EdSetShopNo`, the town's menu asked for), a few keys in each, then leaves it (`shops.pad`, 134
routines no other scenario reaches; its check runs to the end, 31,630 checks, none failed). The warp's `npc <i>` puts
the player next to a villager of the sub-maps for a talk. `fishing`: Muska Lacka's map event 133 (`townevent 133`)
starts fishing (town mode 16); the fish-bite cheat on, Cross held and tapped casts and reels (`fishing.pad`; its check
63,219 checks, none failed, once the port's native depth of field's haze seed is rolled back with the rest). `interior`:
the same town's event 131 walks into a house and gets an item (`GotoInterior`, `EditInLoop`); its check stops at frame
55,488 at the event script's sound wait (36,285 checks, none failed). `edit`: the warp's `menu 1` (`menu <k>` asks for
the town's menu of kind k, `EdInitMenu`'s) opens the georama's edit menu and visits its entries (`edit.pad`: the edit
mode's cursor, Analyze, the edit's save; its check 64,464 checks, none failed). `opening`: the warp's `place 400` (map
400: main mode 5, the opening's) plays the story's prologue (`OpeningInit`, its four scenes' motion and drawing) through
to the town, Cross pressed every 120 frames (the second scene waits for it), to frame 100,000 (`opening.frames`: a
scenario's own frame count): 108 routines no other scenario reaches; its check 252,300 checks, none failed, once two
mistyped constants of its scenes' character tables (0x1DEFFEE0 for 0x1DEFEE0 and 0x1DEFFF9C for 0x1DEFF9C) no longer put
a character outside RAM, and both title `SmokeProcess` routines take their puff's address from their own frame (taken
before `call.open`, it was the caller's: in on mode the second scene hung). `load` (`load.boot`) boots from power-on on
the cards `save`'s none run left (made first: a save is game data, never in the repo) and loads it from the title (START
through the attract run, Continue, the card, the file) into the town, 7,000 frames; `newgame` (`newgame.boot`) the same
presses on the reference cards, where there is no save to continue: a new game, its default names and the opening book,
9,000 frames; `attract` (`attract.boot`) boots on the reference cards and runs 12,000 frames with only one L2 press
(frame 100): the title's attract scenes (`InitProcTitle`, `InitProcB` and the next; 21 routines no other scenario
reaches; its check 45,020 checks, only the boot's two known failures). `boxes`: the warp's `box` puts the player next to
the floor's next treasure box (the dungeon map's events of kind 2, as `GetActiveIvent` reads them) and Cross opens it:
two of the Divine Beast Cave's second floor, four of a fifth floor of the fourth dungeon, to frame 60,200
(`BtGetTreasureboxSmall_Init` and its step, `CheckItemGet`, `SetSystemMes`: 19 routines no other scenario reaches; its
check stops at the dungeon warp's script wait as `d0`'s does, so they were checked alone, `DC_DECOMP_ONLY`: 4,340
checks, none failed). `bigbox` opens a big treasure box, which no floor the scenarios reach holds (a scan of 58 floors of
the seven dungeons found small boxes and other kinds only): on the Divine Beast Cave's second floor the warp's `poke`
clears the first two boxes' small word (+ 0x28 of their 0x40-byte box in `MainDungeonMap`, at 0x1DD0268 and 0x1DD02A8:
`MoveChara` then takes the big box's mode, 0x78) and `box` and Cross open them, to frame 57,000
(`BtGetTreasureboxBig_Init` twice, its step 298 times: 300 checks, none failed). `menuwalk` goes to Norune and walks the town's menu twice with random keys (`menuwalk.pad`, two
seeded walks of 40 keys in each entry but the save, chosen for the routines they reach): the weapons' status, attach and
costume screens, the items' sort, 52 routines no other scenario reaches; its check runs 106,066 checks, none failed,
until frame 74,783, where the town's script waits as `menus`' does. It found the Atla menu's texture load reading the
town number from 0x1D980DC, not 0x1DA80DC (on and none ended apart; `DC_DECOMP_SKIP` over the routines run in the 260
frames where they parted named `AtoraTextureEnter`). `townmenus` asks for the town's menus of kinds 10, 8 and 6 (`menu
<k>`: the fish record, the fish exchange, the naming) and presses keys in each (32 routines; its check 31,982 checks,
none failed). `eastking` opens the georama's edit menu in Norune, its Atla parts page (Cross), turns to the fifth
village (R1 five times), moves the cursor onto a part and sets the page's step to 3 (`poke`: the choice of a part whose
tips are all found, which the save has none of there), so the East King's event runs: the music faded and stopped,
`InitEastKingEvent`, its message window and Cross through its answers (`EastKingEventKey`, `EastKingMsgDraw`), to frame
59,400. `fishcatch` fishes with fish: the warp gives the rod (item 185) and three baits, then starts Matataki's
event 14, the fishing NPC's trigger, which opens its menu only on a frame Cross goes down while it runs (`GET_PADDOWN`):
Cross one frame after the event starts. Its first entry runs the fishing set-up (an unlisted function of the town's
event.stb: `_LOAD_MAIN_CHARA`, `_LOAD_FISHING_DATA` with the pond's rectangle); a seeded random walk then picks a bait
(Square at the water's edge, Cross: `FishingLoadEsa`), a step right faces the water, one Cross casts, and the bait is
left alone until a fish bites (the angling state 6, `BiteHook`); Cross then hooks it, the fight and the catch follow
(`FishingBattleFish`, `FishPullHook`, `FishingGetAngleFishSize`, `AddFishingPoint`, `SetFishingRank`), 67,500 frames, 59
routines no other scenario reaches. Its check stops at frame 55,620 at the event's script wait, so they were checked
alone (`DC_DECOMP_ONLY`): 6,099 checks, none failed, to its end. `dunwalk1`, `dunwalk2` and `dunwalk3` walk the first
dungeon's menu with random keys (Triangle opens it, then a seeded key every 27 frames to frame 72,000), 14 kinds of
usable items given (171 to 184, repair powder 177 twice more): items used (`ItemUseFunc`), an escape (`BtEscape_*`, back
to the georama), the weapon's element tags (`DrawWeaponElemTag`), the shot's fire bar, the option menu and the throw
check (`IsEnableTrushThrow`); 37 routines no other scenario reaches, checked alone: 1,411 checks, none failed. Of seeds
4 to 6, two add nothing new and the sixth ends the run at frame 55,188 with the decompiled code off as well (a menu
choice that ends the game); none is kept. `boss0`, `boss1` and `boss4` fight a dungeon's boss: the warp's `event 500`
(the boss's start) on its floor, the party at six, the no-damage cheat (and for Dran the health one: his fire otherwise
ends at the death screen, the dungeon's mode 0xCA, `DeadMes`, where `kill` waits for a free play that does not come),
then `kill` (the boss's death as from a blow, its defeat scene); 25 routines no other scenario reaches (the scenes'
`_LOAD_SCENE`, `_SYNC_SCENE_*`, sprites, the monsters' `_STATUS_SET_DEAD`), checked alone: 306 checks, none failed. The
other dungeons' bosses do not come on the save the scenarios start from: they are beaten in it. `gallery25` goes to the
Gallery of Time's last floor, whose arrival starts the story's scenes that follow (three maps of events with sprites,
lights and the sky; 21 routines no other scenario reaches; its check stops at frame 54,988 at an event script's wait, so
they were checked alone). It found `MulMatrix` leaving VU0 as it found it: the original keeps its rows in vf1-vf8 and
the product's in vf20-vf23, and `trance_normal` stores vf22 whole into each collision polygon's normal, so the product's
third row's w reached ten words of the collision scratch at 0x3C + 0x50 i (on and none ended apart; `DC_DECOMP_VF=22`
named the routines leaving vf22 other than the original's, `MGSetViewMatrix_sub` through its `MulMatrix`). `talk14`,
`talk23` and `talk38` talk with villagers: the warp's `npc <i>` puts the player next to one, Cross every 45 frames
starts the talk (the area's event 256: `EdTalkMode`, `_SET_TALK_MES`, `_GET_TALKNPC_INFO_ID`) and reads it through
(Brownboo's villagers 0 to 4, Yellow Drops' 0 to 5, area s28's first; the four big towns' villagers have no place there,
the warp finds none). 13 routines no other scenario reaches; their checks run to the end, 11,296 checks, none failed.
Which events use which script commands was read from the event.stb loaded in each place (its events' code from their
descriptors, jumps and calls followed, an extension's id the push n instructions before `21,n`, a heuristic): it found
the other unreached commands in none of the scripts loaded on arrival in the 52 places (story scenes load scripts of
their own). `deepfloors` fights the monsters of five deeper floors in turn (Divine Beast Cave 14, Wise Owl Forest 8 and
16, Shipwreck 9 and 17, the warp's `monster` four times on each, no damage taken): their scripts' commands that floor
2's monsters do not use (`_SET_ROT_CANSEL`, `_STATUS_SET_CLIPLEVEL`, `_SET_LOCKON_SW`, `_GET_MOVE_VEC`,
`_CHK_USER_INNER_PRODUCT`...), 14 routines no other scenario reaches, checked alone: 240 checks, none failed. `gatekey`
sets each monster of Divine Beast Cave's third floor to carry a gate key (`poke`: `CMonstorUnit` + 0x1E40C + 0x190 x the
monster's index), defeats them and steps on what they drop (the warp's `drop`: the next item of `CRandomItem`'s 32
slots, the player put on it): the key's pickup (`BtGetGateKey_Init`, `_Loop`, `SetGateKeyStack`); other dropped items
take paths already reached. `savewalk` walks the save screen with a seeded pad (`AtoraSelect`). `scripttown` and
`scriptdun` call the script commands no loaded script calls, in Norune and in Divine Beast Cave's second floor (the
warp's `ext <address> [int...]`: the routine called as the script VM's ext calls one, four zeros as its RS_STACKDATA
arguments, one every 6 frames, `_RUN_SCRIPT` last, as it keeps the dungeon busy); three that crash outside their own
scene were left out (`_EXIT_FISHING`, `_LOAD_BG_SPRITE_TEXTURE`, `_INIT_BEE`) and one that waits for ever
there (`_GET_OBJ_POS`: `libdunobj` reaches it, below). `libcalls` calls 42 library routines the game never calls (the warp's `call <address> [arg...]`: hex
integers in a0..t3, `f<number>` floats in f12.., `buf[+hex]` a scratch buffer below the stack holding a format string
and the floats 1..16): `memchr`, `memmove`, the soft double's helpers, `_sprintf_r` with `%f %e %g` (its `_dtoa_r` and
bignum routines), `strtodf`, the VU0 vector and matrix helpers, the C++ runtime's number decoders (`__floatdidf` was
left out: the original dies there too). These direct calls check the decompiled routines on the inputs given, not on the
game's; they found the tail calls above. 323 routines no other scenario reaches, checked alone: none failed.
`libtown1`..`libtown5` call the rest that can be called alone, 581 routines in Norune: each routine was first called by
itself from a town save state (one run of 75 frames, about 2 s; `hex hex 0 0`, then zeros, then `1` and three buffers),
and those that return go into the scenarios, one call every 4 frames. In a sequence a call can break the next ones with
the bad state it leaves (the original does the same): the frame tables `__register_frame*` registers from a buffer go
last, `CEditGround::Save` first, and `EdSetVillagerNextPos` and `CSHOT_EFFECT::EndEffect` (a null object) were left out;
`_mprec_log10` gets 14 (a buffer's address as its count would loop for minutes in the check). 528 routines no other
scenario reaches; their checks found `InitEastKingEvent`'s `at` and `sceResetttyinit`'s tail call. Five checks still
fail there, all check-mode effects of the kernel's and the IOP's state, which the check does not roll back:
`cmd_sem_init` (the semaphore the original side created), `cdvd_exit` (the semaphore it deleted), `PowerOffCB` (the
thread it made), `isceSifSetDma` (its DMA id) and `_send_to_iop` (its RPC count, as the boot's two); none and on answer
the same in each and end equal. `libdun` does the same from Divine Beast Cave's second floor for what crashes in town
(83 calls: the dungeon's status, the battle's mini screens, the shots' effects): 70 routines no other scenario reaches,
70 checks, none failed. `libmath` gives the library's deep paths the inputs that reach them: `sin` of 2^256
(`__kernel_rem_pio2`), `__kernel_rem_pio2f` called with the table `__ieee754_rem_pio2f` passes (the engine answers that
one itself), `_sprintf_r` with 1e300 and 1e-300, `strtod` of a 55-digit decimal and of the smallest normal (`__mdiff`,
`_multiply`, `_lshift`) and `_printf_r` with the game's reentrancy pointer; the warp's `call` takes `"text` (a string
put in its buffer) and `@hex` (the word at an address, through its native home) for them; and `CNPCharacter::SetSeq` on
a scratch object. 7 routines, 38 checks, none failed. `libobj` calls methods on the game's own objects in a dungeon (`@`
the pointer the game keeps): the item model manager's `DeleteModel` and `SetThrowModel`, the weapon level-up's
`SetLevelUpWeaponData`, the shot effects' `EndEffect`; 4 routines, none failed (`libdunobj`:
`CWeaponLevelUp::CureEffect` too). What the engine has no service for, where the routines the game never calls go,
`DC_DECOMP_STUB_SYSCALLS=1` answers in dc-headless (`runtime/dc_coverage_stubs.cpp`, a scenario with a `<name>.stub`
file; never the game's runs): a syscall with no service returns at once (`Exit` ends the warp's call that reached it,
unwound as a stop is), cop0's TagLo and TagHi read 0, INTC_STAT reads every interrupt raised and the serial port idle;
the generated code and the routines reach them through the engine's entry points, which dc-headless links wrapped, so
none and on meet them alike. `libkern` calls the kernel's wrappers the game never calls and the cache's diagnostics
(`_sceSDC`, `_sceIDC`): 61 routines, none failed. `libexit` calls the 23 that end in `Exit` (`abort`, `exit`,
`__assert`, the C++ runtime's `terminate` and `__throw`, the runtime errors): none returns, on either side, so there is
no check, and none and on end equal. `libfake` gives library routines and methods records of their own in the zeroed RAM
below the program (a 4 KB slot each from 0x80000, `poke`d: a frame state for `get_reg_addr` and `copy_reg`, an object
list for `frame_init`, a serve and its queue for `sceSifRegisterRpc`, the RPC packets' pool for `sceSifExecRequest` and
the `_request_*` handlers, a frame and its parent for `LookAt`) and the game's own objects (the town's collision models,
the player, the editor's camera, the debug font): 31 routines; three checks fail on the SIF command id the engine hands
out on each side (`sceSifExecRequest`, `_request_rdata`, `_request_bind`), as `isceSifSetDma`'s. `libcdbind` marks the
disc's command clients bound (`poke`) so `ncmd_prechk` and `scmd_prechk` return; their checks fail on the semaphore
`cmd_sem_init` creates on each side, as above. `libscript` calls six script commands from the town. These found two
routines that reached hardware registers as memory (`kputchar`'s serial port, `sceVpu0Reset`'s VIF0): through the
engine's map now, as the generated code does. The warp's `poke <address> <value>`
writes a word of the game's state and `peek <address>` prints one (hex, through its native home if it moved); `request
<n>` starts a town event as `EditLoop` does a trigger's. It prints the masked hashes side by side and the frame ends
whose EE clock differs (`DC_FRAME_EVERY` sets the clock line's interval, 60 by default). All 76 end equal, in RAM and in
every clock, and the save written to the card is byte for byte the baseline's (`DC_REF_KEEP_CARDS=1` keeps a run's cards
in `<tag>-cards`, `DC_REF_CARDS=<dir>` starts from others; with `DC_REF_BOOT=1` a pad script goes with the extra
arguments). With `DC_COVERAGE_ARGS` more `dc-headless` arguments for every run (`"--language fr"`: `attract`, `newgame`, `titleopt`, `titleskip` and `load` in French, German, Italian and Spanish answer the same in none and on, each language's hashes its own). With `DC_DECOMP_CALLS=1` the on runs print each routine's calls, as the check does: what a scenario reaches
past where its check stops. The 81 scenarios and the references reach 3,793 of the 3,821 routines bound (500 of them
BozoEngine's shared routines; 110 more are the port's, `DC_REPLACED`); the 28 left are all SDK library routines the game
links and never calls in play (the CD's streaming, tray and pause, the SIF's ELF loading, `sceVpu0Reset`, the thread
roots, the exception unwinder). The scenes the others need, reached: `menuinit`, `initsave` and `langset` call the debug
start menu's set-up, its save's and the language select's from the town, the frame after (what follows tears the town
down, so the run ends there); `intwalk` puts the interior's event in free walk for three frames with its fourth event
word set, where `EditInLoop` moves the characters (`MoveCharacter`); `dtrash` puts an item past the full bag's 50 (the
overflow the battle menu asks to throw, `CheckItemThrow`) and opens the dungeon's menu (`InitItemTrushStart`,
`ItemTrushKey`); `dcheats` turns on, in Divine Beast Cave's first floor, the eight cheats no other scenario does (durability, thirst, stamina, the frozen time of day, the fast lock, the revealed map, one-hit kills and the key finder) and goes next to its monsters: the key finder's `GetPosition` call was entered with the map routine's return as its pc, which a bound routine takes for a resume (on drifted from none, off faulted at 0x1DB0348); it now enters at the routine's address, as the port's other calls of game routines do; `dedits` makes the Cheats page's numbers and one-shot edits there (the cheat script's `edit`: the ABS and damage multipliers, the movement, Gilda, the bag's size, the weapon's ATK, its level-up through `GetWeaponMaxExp`, a bag item, an attachment and a weapon spawned through `GetItem`, an active slot's quantity); `options` opens the town menu's Options and every page of the port's (Game Options, Graphics, every Cheats row toggled, nudged and applied, Travel's choices, Language, Quit's Cancel), then walks, where the edits apply (`DC_PROBE_CHEATS=1` logs each page opened); `chargeshop` opens shop 100 (`shop <n>`, decimal: 100..105 the charge shop); `editsun` opens the
georama's edit menu in Yellow Drops (`YellowRequest`); `titleskip` (START every 10 frames from power-on) skips the
title's fade (`CScFader::Skip`) and `titleopt` opens the title's options and leaves them (`CScFader::In2`); `libfake`
also gives `_INIT_BEE` a fake character frame, `FishingExit` six constructed fish (`CFish::CFish`, the array the town
never loads), `CEditArea::DeleteMapParts` a zeroed area, `EdSetVillagerNextPos` the town's first villager and
`_LOAD_BG_SPRITE_TEXTURE` no names, `CDranMapField`'s `LoadModel` and `LoadCollision` a field already full (12 models
each: Divine Beast Cave's boss floor loads them, in a story state the warp does not make) and `__eh_rtime_match` an
exception context whose matcher answers (the C++ runtime's static one, `__get_eh_info` called first: its first call
clears it). `libdunobj` gives `_GET_OBJ_POS` a monster unit whose frame has the name the script asks for (from a save
state the live monster's search answers, from power-on its frames differ and it searches for ever). `menuloop` calls the
debug menu's set-up then its loop (`MenuLoop`), `dloader` the dungeon loader's (`LoaderInit`, `LoaderLoop`), each pair
in one frame: the retail `main()` turns the debug menu's mode 7 into mode 1 (map 0x321) and nothing sets the loader's
mode 9, so they run only when called. The warp's `call+ <address> [arg...]` and `poke+ <address> <value>` run the next
command in the same frame, before the game's own code sees the state between them. `datla` puts the dungeon in the
battle's attachment screen (`BtAtraGetShort_Init`, then `BtAtraGetShort_Loop`, left with CROSS). Of the other 28, 21
call the IOP's disc and module servers the port never binds (it answers the disc natively; the engine refuses a call on
a client it never bound): `sceCdStream`, `sceCdStSeek`, `sceSifLoadElf`; 5 are threads' bodies or wait (`_root`,
`topThread`, `_Cdvd_cbLoop`, `sceSifRpcLoop`, `sceCdDelayThread`), which a call cannot; `sceVpu0Reset` writes VIF0's
registers, which the port retired (the engine refuses them: graphics hardware, not stubbed); and `__sjpopnthrow` throws
with no handler, where the original faults too (in `__sjthrow`).
A run from a save state does not retrace a full run (a state written at frame n and loaded gives other hashes than the
run that wrote it), so a difference is narrowed with full runs (`--frames n` for each n), then `DC_TRACE_CHECKPOINTS` on
the first frame that differs. The check runs the whole suite too: `DC_COVERAGE_SIDE=check`
with `coverage.sh` (the 37 scenarios of the daily suite, 2,806,280 checks, only the boot's two known failures, 13 minutes with
six jobs). Every dungeon's and some maps' entry scene
used to hang it (`dunwalk1` at frame 54,050, `menus` at 58,150): the event script waits for a background load in a loop,
and on the check's sides, where no event is taken, it never loads; its routines are marked now (`DC_WAITS_FOR`, above).
The load and new-game scenarios check with only the boot's two known failures. A
world field's comparison once copied the 8-byte `oldVCount` into a 4-byte word and overwrote the check's own saved state
(a crash freeing it); the crash report named the routine.

What no scenario reaches, the check never sees: `tools/audit.py <decomp/src> <build>/dc_gen` reads every routine (all
3,943, one-line bodies too) against its original's generated body. An address-like constant (0x100000..0x20000000, the
hardware's registers aside) that the original never forms (a literal, a callee, a lui's value plus or ori an immediate,
gp plus one, such an address plus one more offset) is a likely typo, a code address of any routine aside; so is a named
constant of the file (`kTown = 0x...`) the routine uses when the original forms neither it nor an address up to 0x1000
past it; so are a gp offset the original never takes and an address taken from sp before the routine's `call.open` (on a
call, the caller's frame). It found the opening's two mistyped character tables (0x1DEFFEE0 in three routines), the
title smokes' frame, the Atla menu's town number (`kTown`) and the edit buttons' keys (`kKeys` 0x1D28F70, inside
`EdVillager`, for `eb_key` 0x1D18F70: no scenario runs the sequence), and nothing else: it prints no line. A typed
view's field is checked the same way (its instance's base, element and offset formed by the original), and a member
named through a pointer (`DC_FIELD`) must sit at an offset one of the original's loads or stores takes: a member
renamed to the wrong offset shows there (a planted one, in eight routines, did).
A typed view's field is checked the same way: `shopMenu(call.ram).tab` (or an element, `opChara(call.ram, 4).vtable`)
is its instance's base, element and offset, read from records.h, and the original must form that address (all 6,959
uses do; a view's base moved by 0x100 gives 90 findings).

### Co-op

`runtime/dc_coop.cpp` (players 2 to 4, `DC_COOP=1` or an online session) wraps game routines and swaps the player's data,
so it is checked on both codes. `tools/coop.sh <exe> <tag>` runs the eight scenarios of `tools/coop` (four players
fighting, knocked out and helped up, two floor changes, food, cures, a Limited Zone, back to town) in none and on: the
masked RAM hash and the hash of the memory past 32 MB, where those players live, must both match. `tools/coop_net.sh`
runs one of them online, two to four copies on one PC: every copy must end on the same 64 MB, with 0 desyncs
(`DC_NET_LATE=4`: the guests' games were elsewhere when the host took them in). The session compares the native world
too, not only EE RAM: `netOptions.hashSections` in `runtime/dc_main.cpp`. Players' settings may differ
(language, widescreen, camera): online, what the game leaves out of the picture is chosen for the wide frame on every PC.
Each player's launcher compiles the game, so the host compares `tools/dc_build_identity.py`'s number (the sources, the
compiler, the kind of build), not the programs' bytes.

Co-op reaches the game's bytes through its own `at`, `get`, `put` and `fill`: a variable of the small data through
`home` only (a range there, taken from its block with `nativeAt`, is a dead copy: the pause flag written that way left
players 2 to 4 moving while the game stood still), any other range through `nativeAt`, looked up again after every call.

## Speed

Headless, deterministic, from the reference state (medians of three alternating rounds, start-up of about 3.3 s
included, on a busy 16-thread machine): the town walk `t` (4,200 frames from the state's 53,200) takes 9.9 s with
nothing bound and 14.1 s decompiled; the coverage scenario `d4` (5,000 frames, a dungeon with battles) 16.1 s and 24.2
s. Both run hundreds of frames a second, far above the game's 60.

Most of the difference is calls. A decompiled routine calls the next through the engine, as the generated code does,
and the engine's way to an override (`bozo_call_indirect`, its library entry, `FreeHost::runOverride`, `entry()`),
with its lookups and counts, is where most of the time went when the decompiled `d4` took 3.4 times the baseline's
(2.4 in `t`). `Call::callGuest` now calls a routine of ours that no port override wraps directly (`run()`), with what
of that way guest code can see: the out-call's end and the time limit as the engine leaves them, the return address.
An out-call of its own would change nothing the engine asks (the caller is already inside one), so none is made. The
blocks native now are a mask, the world's homes are searched by address, and the main program's routines are found
through a small table. None of it moves the references' hashes or the scenarios' clocks.

A check copies and compares only the pages of RAM a side wrote (`core/pages.cpp`: they are write-protected, and freed at
their first write), and keeps the sound driver's state only when a routine reaches the driver (`dc_audio.cpp`'s entry
points). Before, each check copied and compared the 32 MB and saved the driver: 94% of a check run's time, more with
several runs at once. The four references' checks take 42 s where they took 9 minutes 37, every count, mismatch and hash
the same. `DC_DECOMP_FULL=1` looks at all of RAM and at the driver as well and stops the run at a change not seen (run
it after a change to either; none in r2 and in `dunwalk1` to frame 54,200).

`DC_PROFILE=<file>` (`core/profile.cpp`, Windows) samples the game's host thread every millisecond, its stack walked
through the unwind tables; `decomp/tools/profile.py <exe> <file>` sums the samples by function, self and inclusive. The
same file reports a crash of the headless build (which has no crash handler of its own): `[dc:crash]` lines on stderr
with the exception, the stack (addresses `nm` maps) and the decompiled routines it is in (a label's address after a
resumed one's name). An `abort` (a view of an address outside RAM: `at()` in `guest.h`) ends the process by a fast
fail, which no exception handler sees: a `SIGABRT` handler prints its stack and routines first.

## Probes (how the order was chosen)

`DC_PROBE(0xADDR, "symbol");` binds a routine without C++ only to count its calls; `DC_DECOMP=check
DC_DECOMP_PROBES=<file>` writes the counts at exit. A probe build is for counting only. The
first probe run (1,134 routines of at most 0x80 bytes) found 152 called by the r3 reference; the hottest are the
vector and matrix helpers (`VectorMaxMin`, `DistVector`, `MulMatrix`, `ApplyMatrixN`), `CFrame`'s transforms, the
script VM's stack (`CRunScript::push/pop`) and `CTextureManager::GetTexture`. The second (2,035 routines of at most
0x200 bytes, the libraries below 0x121000 left out: some are bound by name to native code) found 270 called by r3
and 868 by the town walk; the ranking is in `build/tmp/decomp/probe-rank.txt` (local).

## Done

Every function of the game whose code runs is decompiled: 3,943 routines. 3,443 are DC's own, in 142 files (2,628 that
call others, 815 leaves; 3,204 in the main program and 239 in the overlays, 177 in `title` and 62 in `dun`); 500 of
the main program's, its library code, are BozoEngine's shared routines ("Shared library routines"), DC's copies of them
gone from the tree. 110 of DC's own are `DC_REPLACED`: written and checked, never bound, the port's or the engine's own code answering
there. Left out are the library functions the engine answers by name and 8 alternate entries ("Next"). The four
references and the 23 coverage scenarios give the baseline's `masked` RAM in on mode (the scenarios its EE clock at
every frame's end too), and the check gives 0 failed on r3, r2 and t. The boot (`b`) gives the baseline's `masked` RAM
on and two known check failures: `init_all` (0x25099C) and `SndInit` (0x250AA4) each leave an IOP RPC client's word
one step behind the original's, because the check runs the original first and the IOP side has already answered it (a
check-mode effect of the boot's library calls; the on run matches).

The table is the first 769 routines' files, as they were written, kept for its notes: what each does, where the
references reach it, and the GS-era calls among them with what the port runs natively in their place. The rest follow
the same layout, one file per class or subsystem.

| File | Routines | Reached |
|---|---|---|
| `src/vector.cpp` (+ `vector.h`, the math as C++; now BozoEngine's shared routines but `PickUpNearPoly`) | libvu0: `sceVu0CopyVector`, `CopyVectorXYZ`, `AddVector`, `SubVector`, `ScaleVector`, `ScaleVectorXYZ`, `InterVectorXYZ`, `InnerProduct`, `OuterProduct`, `Normalize`, `ApplyMatrix`, `CopyMatrix`, `UnitMatrix`, `TransposeMatrix`, `InversMatrix`, `TransMatrix`, `CameraMatrix`, `RotMatrixY`; `MulMatrix`, `ApplyMatrixN`, `DistVector` (both), `vuabs`, `StretchBind2`, `pre_trance_normal`, `trance_normal`, `VectorMax`, `VectorMin`, the three `VectorMaxMin` | all (about 20 million calls per run) |
| `src/camera.cpp` | `CCamera`: `SetPos` (both), `SetNextPos`, `SetNextRef`, `GetDir`, `SetSpeed`, `GetAngleH`, `GetPos`, `GetRef`; `CCameraFollow`: `Get`/`Add` `Angle`, `Distance`, `Height` | all |
| `src/gamepad.cpp` | `AxisCalibration`; `CGamePad`: `GetLX`/`LY`/`RX`/`RY` and their float forms, `On`, `On2`, `Down`, `Down2`, `VibrationEnable`; the pad's read (`pad_button_read`, native state) | all |
| `src/frame.cpp` | `QuatToMat`; `CFrame`: `SetTransMatrix`, `SetPosition` (both), `SetRotation(fff)`, `GetRotation(f*)`, `SetRotType`, `SetScale` (both), `GetInverseMatrix`, `GetWorldPosition`, `SearchFrame` (recursive); `CFrameAttr::Initialize`; `CFrameVu1`: `Initialize`, `GetVisual`, `SetVisual`; `CVisualMDTVu1::GetMDTDataAddress` | all |
| `src/texture.cpp` | `CTextureManager`: `GetTexture(int)`, `GetTexture(char *, int)`, `GetTextureHandle`; `EnterTexture` (native state) | all but `EnterTexture` |
| `src/runscript.cpp` | `CRunScript`: `check_stack`, `push`, `push_int`, `push_float`, `push_ptr`, `pop`, `ext`; `GetStackFloat`, `SetStack`, `is_true` | all |
| `src/savedata.cpp` | `CSaveData` `GetDngStatus`, `GetConfigData`, `GetMapFlag`; `EdGetMapFlag` | all |
| `src/editparts.cpp` | `CEditPartsInfo` `GetPartsInfo`, `CheckComplete`; `CheckPartsInfo`; `CEditGround` `GetPartsObject`, `GetAreaCode`; `CEditArea` `CheckArea`, `GetCode`, `GetPos` (both); `GetSprite`; `run_event_check` | town |
| `src/editor.cpp` | `EdSaveFrameImage`, its `Task` and `Init` (native state); `CheckEditEffect` | town |
| `src/sysmes.cpp` | the system message: `SystemMesCheck`, `ClearSystemMes`, `SystemMesStep`, `SystemMesDraw`, `SetSystemMes` (native state) | all |
| `src/globals.cpp` | `Get`/`Set` `EscapeDngFlag`, `InteriorOutFlag`; `EdSetKeyMode`, `check_key_mode`; `PlayTimeCountFlag`, `PlayTimeCount`, `CSaveData::AddPlayTime`; `Get`/`SetMenuCharaEffectReadFlag`, `SetOldEffectKind`, `GetNowTestNo`, `initialize_data`, the boot's `init_all` (the IOP reboot and modules, the CD, the DMA channels' register blocks: two of the three words, GIF's and fromSPR's, are read nowhere, DMA remnants the native graphics never use) (native state) | all but `GetEscapeDngFlag`; `init_all` at boot |
| `src/strings.cpp` | `StrCmp`, `search_tree` (recursive, `strcasecmp` as guest code) | all |
| `src/events.cpp` | `CDungeonEventData::CheckSwitch`, `EdCheckTime`, `CheckEventPoint`, `CHitPointMark::Step`, `MGSetAmbient`, `MGGetAmbient`, `MGSetPLight`, `MGGetPLight` | all |
| `src/collision.cpp` (+ `chain.h`) | `Check_Point_Poly3_XYZ`, `IntersectionPoint_line_poly3` | all |
| `src/trig.cpp`, `src/motion.cpp` | `Sinf`, `Cosf`, `RotMatrixY`, `CreateSinTable` (the table's size and scale native); `QuatSlerp` | all but `CreateSinTable` |
| `src/character.cpp` | `CCharacter`: `GetPosition`, `GetWorldPosition`, `SetPosition(fff)`, `GetMotionParam`, `TextureAnime`, `FootSoundEnable`; `CNPCharacter`: `CheckDraw`, `ShadowStep` | all |
| `src/misc.cpp` | `CBound` `SetDir`, `UpDate` (recursive); `CDataAlloc2::Alloc`; `CWind::GetWindNoise`; `CMapParts::GetPosition`; `CMapObject::GetCollisionFrame`; `CNPCharacter::CheckSeq`; `CUserStatus::CheckLife`; `CSound::GetMidiState`; `GetSeInfo`, `GetCommonItemInfo`, `GetMenuIconInfo`, `GetMenuLangFlag`, `MenuTextureReload`, `RetCTex`, `GetNumberKeta`, `StatusErrCheck`, `FrameOnOff`, `CheckChar` (both copies), `keylock`, `setbilinear`, `EdCheckItemOver`, `EdSystemMesCheck`, `EdPadDown` | all but a few town-only ones in r3/r2 |
| `src/loading.cpp` | `check_now_loading`, `check_now_loading_vsync_end` | both (47 million calls in the town walk) |
| `src/edmes.cpp` | the town editor's messages: `EdSetSystemMes`, `EdSetHelpMes`, `EdClearSystemMes`, `EdSystemMesStep`, `EdSystemMesDraw`, `EdEditMainHelpMes`, `EdWalkToEditMes`, `EdEditBuildHelpMes`, `EdEditMoveHelpMes`, `EdFishingWalkHelpMes`, `EdFishingLostEsaMes` (native state) | town |
| `src/bgm.cpp` | the music: `SetBGMFile`, `SndBgmInit`, `Load`, `LoadBG`, `Play`, `Stop`, `RePlay`, `Check`, `SndGetBgmNo`, `SndSetBgmVol`, `SndGetBgmVol`, `SndGetDefaultBgmVol`, `SndBgmFadeIn`, `FadeOut`, `FadeInOut`, `SndCheckFade`; the battle music's `Init`, `Stop`, `Excg` (native state) | the volume, fade and battle mix every frame |
| `src/sound.cpp` | the rest of the sound module's state: `SndInit`, `SndInitialize`, `SndSetReadBuffer`, the sound set's, voice set's and SP SE set's `Set...File`, `Load`, `LoadBG`, `SyncBG` (and the music's `SyncBG`), `SndGetNowSetNo`, `SndSePlay(iii)`, the ambience (`Init`, `Play`, `Stop`, `SetVol`, `SetVolf`, `GetAmbientDefaultVol`), `LoadSoundInfo` and its tags `CommandREVERBE`, `CommandTABLE` (native state) | the ambience and SEs; the loads at boot and map changes |
| `src/edscreen.cpp`, `src/readbg.cpp` | the town editor's fade (`EdFadeInit`, `In`, `Out`, `OutCheck`, `InOut`) and opened item box (`EdInit`/`Set`/`Step`/`DrawOpenItemBox`); `InitReadBG`, `ReadBG` (native state) | town; `ReadBG` every frame |
| `src/cloth.cpp`, `src/texanime.cpp`, `src/files.cpp` | the cloth file's reader (`InitCloth` and its tags `SIZE`, `FRAME`, `NORMAL`, `FOLLOW`, `K`, `WINDEFFECT`, `GRAVITY`, `POLYDIVE`, `BOUND`); the texture animations' (`LoadCFGFile`, `TEX_ANIME`, `TEX_ANIME_DATA`, `DATA2`, `TEX_SCROLL_DATA`); the disc's file table (`InitCDFile`, `create_word_tree`, `SearchFile`, `CDRead`, `LoadFileBG`, `LoadPackFile`, `GetPackFile`) (native state) | the boot and map loads |
| `src/effects.cpp`, `src/worldcoord.cpp`, `src/motionproc.cpp` | the map's small effects (`EffectMacroStep`, `EffectSmoke`, `EffectWaterSpray`, `EffectHamon`); an event's coordinates (`SetWorldCoord`, `GetWorldPos`, `GetLocalPos`, `_SET_WORLD_COORD`, `RunEvent(CRunScript *...)`); `MotionProc2` (VU0 macro code as the original runs it) (native state) | |
| `src/dungeonmap.cpp`, `src/menuchara.cpp`, `src/thunder.cpp`, `src/edevent.cpp`, `src/weaponmenu.cpp`, `src/menuwaku.cpp`, `src/memcard.cpp`, `src/partscursor.cpp`, `src/openingbook.cpp`, `src/objanime.cpp`, `src/csound.cpp`, `src/seiton.cpp`, `src/riverchain.cpp` | `_SET_DUNGEON_MAP`; `StartLoadCharaMDS`, `MenuCharaMDSBuild2`; `EdInitThunderEffect`, `EdThunderEffect`; `EdEventPointDraw`, `EdEventPointCpPoly`, `EdDrawSysCursor`; `WeaponMenuAttachModeKey` and the menu's weapon models (`EnterWeaponModel`, `WeaponModelBuildFunc`); `DrawMenuWaku`; `CMemoryCardAccess::SearchMcType`, `MakeDir` (a jump table); `CEditGround::DrawPartsCursor`; `OpeningBookKey` (its jump table's targets resumable too); `ObjAnimePlay`, `ObjAnimeAllStop`, `ObjAnimeAllStart`; `CSound::Init`, `CSound::Step`; the 14 `Seiton...` boards and subs; `CEditArea::CheckRiverChain` (recursive, as `search_tree`) (native state) | |
| `src/mds.cpp`, `src/eddebug.cpp`, `src/readinfo.cpp` | a model file's load (`LoadMDSFile`, `CreateVisual`); the town editor's debug print and camera (`EdDDebug`, `EdDSetFont`, `EdDDrawFont`, `EdDCheck`, `EdOutPutFile`, `AddStr`, `EdDPrint`, `EdDPrintVector`, `EdDMoveCamera`, `EdDMoveCameraRef`); a character's info file (`ReadInfo` and its handlers `MODEL`, `SHADOW_MODEL`, `MOTION`, `SHADOW_MOTION`, `KEY_START`, `KEY`, `MOTION_END`, `CLOTH`, `BODY_SIZE`, `VERTEX_ANIME`, `SHADOW_VERTEX_ANIME`, the four `ALLOC_...`, `IMG`, `IMG_END`, `FOOT`, `EVENT`) (native state) | the map loads |
| `src/menumanual.cpp`, `src/optionmenu.cpp`, `src/savemenu.cpp` | the main menu's manual (`InitMenuManual`, `SetManualMsgBuffer`, `MenuManualKey`, `DrawManualMsg`, `ExitManualMenu`), options (`OptionMenuDraw`, `DrawOptionLRCur`, `MenuOptionKey`, `DrawMenuOption`: the last two wrapped by the port, below) and save screen (`SaveMenuTextureEnter`, `DrawMenuSave`, `DrawSaveBoard`, `DrawNewFileTemplete`) (native state) | not by the references |
| `src/btsystemscript.cpp` | the battle system's event script (`BtSystemScriptLoad`, `BtSystemScriptRun`, `BtSystemScriptAfter`, `BtSetMapJumpFloor`) (native state) | the map loads |
| `src/editbutton.cpp`, `src/memcheck.cpp`, `src/mapinfo.cpp`, `src/loadchr.cpp`, `src/edmenu.cpp`, `src/edrun.cpp`, `src/edeye.cpp`, `src/eastking.cpp`, `src/atoramenu.cpp`, `src/nowloading.cpp` | the editor's buttons (`EBInit`, `EBInitIntro`, `DrawButtonSub`, `init_draw_ok`, `set_draw_ok`, `button_scale`, `draw_ok`, `draw_ok_loop`) and their timed sequence (`EBInitialize`, `EBSetMotion`, `EBSetKey`, `EBLoop`, `EBDraw`, `EBIntroLoop`, `EBExit`, `EBDebug`, `EBFinishSound`); the memory check (`MemCheckInit`, `MemCheckLoop`) and the save screen's set-up (`InitSave`); a map's info file (`LoadInfo` and its tags `DEBUG`, `MOTION_PARTS`, `WATER_SURFACE`, `WATER_SHAKE`) its camera boxes (`SetCameraPos`), map jumps and doors (`SearchMapJump`, `GetMapJumpPos`, `GetDoorPos`); `_LOAD_CHR_FILE`, `_LOAD_SYNC`; the town editor's menus (`EdInitMenu`, `EdInitModeFinish` and `EdMenuMode`, both jump tables, `EdSetShopNo`, `EdSetNameRegChara`) and its event scripts (`EdSetEventScript`, `EdEventInit`, `EdInitEventParam`, `EdInitEventParamSimple`, `get_pack_file`, `get_buffer`, the script commands `_SKIP`, `_CLEAR_VILLAGER_BUFF`, `_ACTIVE_FILE_BUFFER` and `_GET_DUNGEON_FLOOR`); its eye camera (`InitEyeCamera`, `EyeCamera`, `EdEyeCamera`, `EdAGetViewAngleV`, `EdASetViewAngle`); the East King's event (`InitEastKingEvent`, `GetPrevEastKingSndVol`, `EastKingEventKey`); the Atla menu's first page (`InitMenuAtora1`) and its message after the fade (`MenuAtoraAfterFadeIn`); the "now loading" screen's start (`init_now_loading`, `now_loading_off`) (native state) | the map loads; the town |
| `src/btmini.cpp`, `src/btstatus.cpp`, `src/fishing.cpp`, `src/monstername.cpp`, `src/escapemsg.cpp`, `src/menuchara.cpp`, `src/charastatus.cpp`, `src/atoratip.cpp`, `src/atoratex.cpp`, `src/shotfirebar.cpp`, `src/trushitem.cpp` | the battle's small selects (`BtMiniChrSelect_Init`, `_Loop`, `BtMiniItemSelect`, `_Loop`) and escape (`BtEscape_Init`, `_Loop`), the gate key's and an attachment's pickups (`BtGetGateKey_Init`, `_Loop`, `BtGetAttach_Init`, `_Loop`), Atla found in a dungeon (`BtAtraGetShort_Init`, `BtAtraGetShort_Loop`, a jump table) and a small and a big treasure box (`BtGetTreasureboxSmall_Init`, `BtGetTreasureboxSmall_Loop`, `BtGetTreasureboxBig_Init`, `BtGetTreasureboxBig_Loop`: the big one's item grows into its place between the lid's frames 50 and 55); its status effects (`HealingWater`, `BtStatusAlarmInit`, `BtStatusAlarmAnime`, `BtStatusErrStep`, `WaterSplash_Init`, `StepWaterLing`); the fish exchange menu's set-up (`FishMenuTextureLoad`); the fishing's (`FishingInit`, `FishingExit`, the pond's fish `FishingLoadFish`, `FishingInitFish`, `FishingFishStatus`, `FishingFishKind`, `FishingInitFishStatus`, the bait's `FishingLoadEsa`, `FishingDeleteEsa`, `FishingGetEsaItemNo`, `FishingStepFish`, `FishingDrawFish`, `FishingBattleFish`, `FishingBattleToAngleFish`, `FishingGetBattleFish`, `FishingAngleFish`, `FishingGetAngleFishSize`, `FishingDeleteAngleFish`; `FishingDrawFish` has `ReloadTexture` send the fish's texture group through `GetVif1Packet`'s packet, which the port runs natively, keeping a record of what each GS memory place holds); the monster name window (`MonsterNameInit`, `MonsterNameMake`, `MonsterNamePosSet`, `MonsterNameDraw`, `Set`/`GetMonsterNameDrawFlag`); the dungeon's escape question (`DngEscapeMsgInit`, `DngEscapeMsgLoop`, `DngEscapeMsgDraw`); the battle's character change (`CharaChangeInitToGL`, `BtMenuLoadChara`, `CharaChangeInitToGL2`), `StartReadWepMDS`, the weapon effect (`DngWepEffectReadStart`, `MenuWeaponEffectSet`, `GetDngWepEffectPointer`, `Get`/`SetWepEffectMenuReadBuf`); a character's status icon (`CharaStatusMsgDraw`) and an item's arrows (`ItemNaviCursor`); the Atla plates (`DrawAtora`), the tips' relation marks (`AtoraTipRelationDraw`) and textures (`AtoraTextureEnter`, `AtoraTexInfoGet`, `RetCTexAtora`, `AtoraTipHoleTexInfoGet`); the fire bar shot (`CSHOT_FIREBAR::Step`); the item-throw window (`DrawTrushItem`) (native state) | the dungeon references; the menus |
| `src/titlekey.cpp`, `src/titletex.cpp`, `src/titlecloud.cpp`, `src/titlerush.cpp`, `src/titledraw.cpp`, `src/titleload.cpp`, `src/opening.cpp` (overlay `title`), `src/ozumond.cpp`, `src/dunloader.cpp`, `src/dunchara.cpp` (overlay `dun`) | the title's waits (`WaitKeyProcess`, `EffectSeireiKing`), its demo's pause (`PauseProcess`) and texture animations (`setTexAnime` and `setCloudTexScroll` through `MoveImageTest`, `setTexAnim` through `MGMoveImage`: all copy bands between the textures' GS base pointers, which the port runs natively between its texture records; their dead VIF1 packets throw if reached), its cloud (`DrawCloud`), its attract run (`RushInit`, `RushLoop`), its menu's frame (`DrawProcess` at 0x1DC9E70, a jump table; it draws the frame before from `MGGetFBuffBackTex`'s GS TEX0 word, which the port gives natively as the same identity, no GS), its screen (`DrawProcTitle`), scene A (`DrawProcA` in `src/titlescenea.cpp`: a storm's lightning over the characters, the map and its fires; its textures through `ReloadTexture`, once with `GetVif1Packet`'s packet, and its alpha through `setAlphaFlag`'s sceGsAlpha, GS-era calls the port runs natively) and the light on Atla (`AtraLight`, the rolling light `RollLight`, Atla's prism `EffectAtraPrizum`); the opening's set-up (`OpeningInit`), frame (`OpeningLoop`), subtitles' and scenes' loads (`LoadMessage`, a jump table, `LoadSceneBG`), music (`OpBgmPlay`), motion (`MotionProcess` at 0x1DB0090, a jump table), subtitles (`DrawMess`), scene A's set-up, dancers, motion and sounds (`OpA_InitProcess`, `LoadMotionData`, `OpA_MotionProcess`, `OpA_SoundProcess`) and scene B's set-up, motion and sounds (`OpB_InitProcess2`, `OpB_MotionProcess`, `OpB_SoundProcess`), scene C's third and fifth set-ups, sounds and motion (`OpC_InitProcess3`, `OpC_InitProcess5`, `OpC_SoundProcess`, `OpC_MotionProcess`), scene D's set-ups, draw and lens flare (`OpD_InitProcess`, `OpD_InitProcess2`, `OpD_DrawProcess`, `LensFreaProcess`, through the guest `LensFlare`), scene D's (`OpD_MotionProcess`, `OpD_SoundProcess`), its data load (`LoadData` at 0x1DB5420) and shadow (`DrawShadow`); Ozumond's actions (`BattleActionOn_Ozumond`, `_H`, `_F`, `BattleActionPlay_Ozumond`, `_H`, `_F`); the dungeon's debug loader menu (`LoaderLoop`, its dead VIF1 packet end resumable only); the dungeon's main character load and shot effects (`LoadChara2`, `MainChara_Effect`) (native state) | not by the references (the title, the boss) |
| `src/dununit.cpp` (overlay `dun`) | the target cursor (`DrawtargetCursor`), a unit's damage flash (`setUnitDamageColor`), its ambient pulse (`RsetUnitAmbientAnime`, `setUnitAmbientAnime`, `unitAmbientAnime`) (native state) | the dungeon references |
| `src/titlesmoke.cpp`, `src/setsumei.cpp` (overlay `title`) | both copies of `SmokeProcess` and of `setTexScroll` (two `MoveImageTest` copies a frame between the textures' GS base pointers: the port runs it natively, between its texture records); the instructions screen `Setsumei` (23 sprites, five moving objects) (native state) | not by the references (the title) |
| `src/editmap.cpp` | the town's map data: `InitInfo`, `LoadEditMapData` (its tag interpreter, 0x10000 bytes of frame) and 49 of its tags' commands (`SCN`, the lights, `FOG`, the backgrounds' colours, `DOF`, `IMGSub`, `SKY`, `SUN`, `GROUND`, `BUILD`, `WATER`, `WATER_SURFACE`, `WATER_SHAKE`, `EDITAREA`, the parts' (`BLD_`, `GRD_`, `ROAD_`, `RIVER_PARTS`, `PARTS_INFO`, `ROAD`, `RIVER`, `BRIDGE`, `LAKE`, `ON_RIVER`), `OBJ_ANIME`, `ENTRANCE`, `MAPJUMP`, `PEOPLE`, `PEOPLE2`, `PEOPLE_LIST`, the timetable's, `SKY_FOLLOW`, `SHADOW_LEVEL`, `EDITAREA_RECT`, `BGM_NO`, `SOUND_SET`, `REVERBE`, `MOTION_PARTS`, `SE_AMBIENT_OFF`, `WIND`, the talks' (`TALK_EVENT`, `TALK_ROT`, `TALK_DIR`), `CHARA_AMBIENT`); the tags that touch none of its words stay recompiled (native state) | the town load |
| `src/teigi.cpp`, `src/bodycol.cpp`, `src/dunmain.cpp` (overlay `dun`) | the floor definitions' parser `TEIGIAnalyz`; the dungeon script's body colours (`_SET_BODY_COL`, `_SET_BODY_COL_PARA`); the main unit's draw (`Draw_MainUnit`: the lamp's point light, the ambient pulse, the status error's and damage colours, the main character's and companion's draw) (native state) | the dungeon references |
| `src/dunwater.cpp`, `src/wepdamage.cpp`, `src/editmenu.cpp`, `src/dunenter.cpp`, `src/itemview.cpp` | the dungeon map's water (`CDungeonMap::DrawWater`: the nearest water cell's `CWater`, its parameters every 30 frames, its ripples, its VU1 draw called with no packet, a GS-era argument the port's native water draw ignores, the cell's frame and the water's sound by its distance); a weapon's damage panel (`DrawWepDamageDraw`: its frame, exp bar and numbers, a pulse whose sine the original throws away) and the repair / build choice (`DrawWeaponSelectDialog`); the town's menu (`EditMenuLoop`, a jump table of 22 modes; `EditMenuSelect`, a jump table: Atla's, the editor, the save, the option, the manual; `EditMenuInit`, `EditMenuDraw`, a jump table, `EditMenuStart`, `EditMenuToExit`, `EditMenuExit`), its moving icons (`DrawMoveMenuIcon`, `CalMoveFromMenuIcon`), its help window's switch (`GetDrawHelpWindow`), Atla's select (`AtoraSelect`, `AtoraSelectDraw`), the save's, option's and manual's screens' keys and draws (`EditSaveKey`, `EditSaveDraw`, `EdOptionSelect`, `OptionDraw`, `EdMenuManualKey`, `EdMenuManualDraw`) and the analysis screen (`AnalyzeBackDraw`, `ToAnalyzeEditDraw`, `ToAnalyzeEdit`, `AnalyzeEditDraw`, `AnalyzeEdit`, `FromAnalyzeEditDraw`, `FromAnalyzeEdit`, its three bars `AnalyzeBarDraw`); the menus' turning item model (`InitItemPolygonView`, `EnterItemPolygonView`, `LocalDrawItemPolygonView`, `DrawItemPolygonView`) and the debug item list (`DebugItemGetKey`, `DebugItemGetDraw`, `DrawItemDataView`); the dungeon's entrance screen (`DunEnterDraw`: its box is `MGFillBox`, a GS-era call the port runs natively), its keys (`DunEnterMenuKey`) and a floor's row (`DrawDunEnterFloorName`) (native state) | the dungeon references; the menus |
| `src/mainmenu.cpp`, `src/editin.cpp` | the main menu's set-up (`BattleMenuInit`), textures (`BattleMenuTexEnter`), choice (`BattleMenuSelect`, a jump table of 9 screens), icon bar (`DrawBtlMenuBar`), exit (`ExitBattleMenu`) and textures by name (`BtlMenuTexBlockEnter`); the icon bar coming in, drawn, going out and back (`BattleMenuAppear`, `DrawBattleMain`, `ToFromSelect`, `ForBackMenu`) and its screens' keys (`BattleMenuAtoraKey`, `BattleMenuOptionKey`, `BattleMenuSaveKey`, `BattleManualKey`, `InitItemTrushStart`); an interior's way in (`GotoInterior`), set-up (`EditInInit`), data (`LoadData`: map info, parts, effects, motion parts, water), camera (its `MoveCamera`) and frame (its `MainDraw`: texture groups through `GetVif1Packet`'s packet to `ReloadTexture`, the frame buffer's copy for the water (`MGGetFBuffTex`, `MGMoveImage`), the Z buffer's state (`MGSetGsZBUF`), `MGFillBox` and `set2DSprite`: GS-era calls the port runs natively) (native state) | the menus; the interiors |
| `src/itemmenu.cpp` | the menus' item mode's set-up (`InitItemMode`: the personal board, the save data's cursor, the bag's throwable goods, the weapon's slot, the icons' read, the character's model, the messages) and the character change (`ChangeMenuChara`) (native state) | the menus |
| `src/personalboard.cpp`, `src/editmain.cpp`, `src/itemshop.cpp`, `src/mapjump.cpp`, `src/eventitem.cpp` | the menus' tab row (`PersonalBoardTagDraw`: the characters', weapons' or villages' tabs; the behind tabs through `GetVif1Packet`'s packet to `set2DSprite`, which the port runs natively); the town editor's frame (`MainEditMode`: lights, water, wind, villagers, object animations, the clock and its keys, the day's banner, music and ambience, the windows lit by night, the timed parts) and its textures and models (`LoadTexture`); the item shop's textures (`ShopTextureLoadFix`) and work lists (`ItemShopMemoryAlloc`) and a cancelled deal undone (`ShopCancelGoodReturn2`); a dungeon map jump's load (`BtMapJumpLoad`: messages by floor band, the map's config, data, images and models, the treasure boxes, the item-get motions) and its cache cleared (`BtMapJumpCashClear`); the event and fishing item list's set-up (`InitEventItemSelect`), board (`DrawEventAndFishMenuBoard`), draw (`EventItemSelectDraw`), keys, frame and exit (`EventItemSelectKey`, `EventItemSelectLoop`, `EventItemSelectExit`) (native state) | the menus; the town; the map loads |
| `src/weaponlevelup.cpp` | the weapon level-up's frame (`CWeaponLevelUp::Step`: its states through a jump table, the effect's files, model, place, scale and sound, the waits on its motion) (native state) | the menus |
| `src/debugmenu.cpp` | the debug start menu (`MenuLoop`: its rows, keys, text through the debug font, and the pick) (native state) | not reached by the checks (main's debug mode) |
| `src/gamemain.cpp`, `src/editinit.cpp`, `src/editdraw.cpp`, `src/edmovechara.cpp`, `src/duncamera.cpp`, `src/dunbattle.cpp`, `src/dunmain.cpp` (the last three overlay `dun`) | the game's `main` (its mode loop: the debug menu, the title, the town editor, the dungeon, the save screen; the VIF1 channel, the old map); the town editor's set-up (`EditInit`: its effect buffer, the item box's model, the event flag, the system message) and frame (`MainDraw` at 0x17B7D0: the map flags, a black frame), the character's walk in town (`EdMoveChara`: its range, the music, the fishing's states, the key lock) and its reset (`EdMoveCharaInit`); the eye camera's yaw (`EdAGetViewAngleH`); the script's `_WORLD_MAP`, `_GET_OLD_MAPNO`, `_DRAW_THUNDER`, `_ALL_DRAW_FLAG` and the fade to an event (`FadeOutToEvent`); the Atla select's draw (`DrawAtoraSelect`); the dungeon's set-up (`GameInit`: the lamp, the mini map, the stay-frame and shadow textures), frame (`MainDraw` at 0x1DAE2A0: the minigames' shown flags and item model, four spinning parts, the lamp, the "wepready" texture; it calls MG's GS register setters `MGSetGsZBUF` and `MGSetGsALPHA` as guest code, as the original does), the follow camera's trial (`autoCamTrial`), a damage's sound and effect (`BtCheckDamageProc`) and the motion's drive (`motionDrive`); the opening's model load (`OPMdsLoad`), scene A's draw (`OpA_DrawProcess`), scene B's set-up (`OpB_InitProcess`), scene C's draw (`OpC_DrawProcess`: the fog colour, a flash), the rush's motion and sounds (`MotionProcess` at 0x1DC90A0, `SoundProcess`) (native state) | `main` and the dungeon's frame every run; the town; the opening at boot |
| `src/object.cpp` | `CObject`: 33 accessors, `Initialize`, `operator=`, `Step`, `GetDistance`, `GetDir`; `CObjectFrame`'s frame, switch and draws; `CWater`'s `operator=` | 15 of its 42 reached by the references and the coverage suite; the other 27 read by `tools/audit.py` only |

## Shared library routines

The game's library code (newlib, libm, libgcc, the CodeWarrior C++ and exception runtime, the Sony SDK libraries,
libvu0 and the game's own vector helpers) is the same code TMB and VP2S link. BozoEngine 0.7.89 took DC's hand-written
copies of it into its own library of shared routines (its `docs/specs/shared-decomp.md`, `runtime/decomp/lib/`), which
every port binds by masked signature. DC's copies left this tree: `src/shared.cpp` lists the 500 functions whose
shared routine runs in their place (`DC_SHARED(address, symbol, routine)`: 462 routines, some functions written twice
in the ELF), and what is left of `src/clib.cpp`, `src/syslib.cpp` and `src/vector.cpp` is what the engine or the port
answers anyway (`DC_REPLACED`: the float kernels, the thread and cache calls, the GIF and VIF packet builders), `kputchar`
and `sceVpu0Reset` (0.7.91's shared ones reach their hardware registers as RAM, which ends the run) and
`CFrame::PickUpNearPoly`.

At start-up `core/install.cpp` checks the engine's registry, reads the ELF's loaded segments and gp (the original
image, `--elf`), and runs the binder over every generated function of the main program, all but the listed ones
skipped; it stops unless the binder binds exactly the list, each with the routine named there. Each binding is then a
routine like DC's own: bound on, its labels, checked in check mode, left to the original in off mode. Its body runs
through `bozo::decomp::Call`, whose port hooks (`DcPort`) are DC's own `Call`: the same checkpoints, guest calls, jumps
and tail calls (through the dispatcher where the generated code makes them `bozo_tail_call`: `core/shared_sites.cpp`),
the patched instructions through `bozo_native_instruction`. Every guest view of theirs asks `bozo::decomp::g_nativeAt`
first, set to the native blocks' `nativeAt`: a shared routine reads and writes the game's state where it lives.

- Each `DC_SHARED` function and its labels (`DC_SHARED_RESUMES`) are externals of the generated code, as a
  `DC_ROUTINE`'s are (`tools/dc_bozo_externals.py`): without them a direct call in the generated code runs the
  recompiled original, which reaches the native blocks' guest pages and takes the blocks out (an eviction where the
  shared routine would have read them natively). install.cpp checks each binding's labels against them.
- `DC_DECOMP_SHARED=0`: none bound (the generated code runs there).
- `DC_DECOMP_SHARED_LIST=1`: prints the `DC_SHARED` line of every routine of DC's own that a shared routine matches,
  then stops (`src/shared.cpp` keeps the library files' ones: 27 game functions, empty ones and a setter, share a
  library routine's signature and stay DC's own).
- After a change to the recompiler's settings or `dc_native.patches`, `tools/shared_sites.py` writes the sites again.

## Native state

Step 3 moves a piece of state out of guest RAM once no recompiled code reads or writes it. The first candidates are
gp-relative globals: every access to them is in the generated code as `gp + offset` or as an absolute `lui`/`addiu`
pair, so "no recompiled access left" can be checked exactly (a class reached through pointers cannot, nor a global
whose address a routine hands out: `BtGetStatusPal` returns pointers into its palettes, so those stay). 810 words have left
(`world.h`, each with its old home):

| State | Fields (old homes) | Readers and writers |
|---|---|---|
| dungeon exits | `EscapeDngFlag` (0x2A2D54), `InteriorOutFlag` (0x2A2D58) | `src/globals.cpp` |
| the town's key mode | 0x2A1F14 (`check_key_mode`: 22,000 calls in the town walk) | `src/globals.cpp` |
| play time | the counting switch (0x2A1E94) | `src/globals.cpp` |
| the menu's character effect | loaded (0x2A2DD0), last kind (0x2A2DD4) | `src/globals.cpp` |
| the debug test number | 0x2A20D8 | `src/globals.cpp` |
| the editor's frame image | waiting to be saved (0x2A27AC) | `src/editor.cpp` |
| the system message | message (0x2A1EF0), position (0x2A1EF4), frames left (0x2A265C), delay (0x2A2660), wait for the button (0x2A2664) | `src/sysmes.cpp` |
| the sine table | its size (0x2A1E80), steps per radian (0x2A1E84) | `src/trig.cpp` |
| the town editor's messages | 13 words, 0x2A1F48, 0x2A1F4C, 0x2A276C..0x2A2794 | `src/edmes.cpp` |
| the music | tune, state, volume, fade (0x2A25F4..0x2A260C); the battle mix (0x2A2BD8..0x2A2BE0) | `src/bgm.cpp` |
| the sound module | the read buffer, the loaded sound, voice and SP SE sets, the ambience, the SE tables, the four background reads, the sound info (0x2A25E0..0x2A2658, one byte at 0x2A2650) | `src/sound.cpp` |
| the editor's fade and item box | 0x2A29F8..0x2A2A00, 0x2A2798..0x2A27A8 | `src/edscreen.cpp` |
| the background reads | the vsync last served, a frame count (0x2A24F4, 0x2A24F8) | `src/readbg.cpp` |
| the cloth file | the cloth, its bounds' tail, the frame, the allocator (0x2A24FC..0x2A2508) | `src/cloth.cpp` |
| the texture animations | the animation and its group being read (0x2A2684, 0x2A2688) | `src/texanime.cpp` |
| the disc's files | the count, the loaded pack, the name tree, DATA.DAT's first sector (0x2A24E4..0x2A24F0) | `src/files.cpp` |
| the map's effects | the frame count, the smoke's, spray's and ripple's textures (0x2A266C..0x2A2678) | `src/effects.cpp` |
| an event's coordinates | set or not (0x2A2A34) | `src/worldcoord.cpp` |
| the script's dungeon map | its number (0x2A2BE8) | `src/dungeonmap.cpp` |
| the motion | its data's base (0x2A25A0) | `src/motionproc.cpp` |
| the menu's character | its pack's read slot (0x2A2DE4) | `src/menuchara.cpp` |
| the editor's thunder | the flash, the first, the wait (0x2A274C..0x2A2754) | `src/thunder.cpp` |
| the editor's event points | the marker's turn, the twinkle's size and wait, their first-call bytes, their character made, the villagers' arrow bob and the point cursor's spin (0x2A2994..0x2A29A0, 0x2A29DC..0x2A29F4) | `src/edevent.cpp` |
| the weapon menu | a word it clears, its models' build buffer (0x2A2D98, 0x2A2DE0) | `src/weaponmenu.cpp` |
| the menus' frame | its cycle (0x2A2EEC), started (a byte, 0x2A2EF0) | `src/menuwaku.cpp` |
| the memory card | the type search: formatted at its start (0x2A2E84); the save directory: the file being written, its flag (a byte) (0x2A2E88, 0x2A2E8C) | `src/memcard.cpp` |
| the texture manager | a word its first texture sets, never read; that flag (a byte) (0x2A2470, 0x2A2474) | `src/texture.cpp` |
| the town editor's part cursor | a word its first call sets, never read; that flag (a byte) (0x2A2B20, 0x2A2B24) | `src/partscursor.cpp` |
| the opening's book | the name entry's buffer (0x2A2FCC) | `src/openingbook.cpp` |
| the map's animated objects | all held (0x2A267C) | `src/objanime.cpp` |
| the sound driver (`CSound`) | its IOP buffer; two words it clears; its first-call flag (a byte) (0x2A2588..0x2A2594) | `src/csound.cpp` |
| the town editor's river check | the kind of the part last looked at; its flag (a byte) (0x2A2728, 0x2A272C) | `src/riverchain.cpp` |
| a model file's load | the visuals' size, the frame count, loaded, its first-call byte (0x2A2390..0x2A239C) | `src/mds.cpp` |
| the editor's debug print | on (0x2A1F24, .sdata 1), the font, the frame count, its first-call byte (0x2A2740..0x2A2748) | `src/eddebug.cpp` |
| the menus' manual, options and save screen | the manual's message (0x2A2F9C); the options' texture, cursor breathing and mark's turn with their first-call bytes (0x2A2EC8, 0x2A2F08..0x2A2F14); the save screen's texture, cursor breathing and its byte (0x2A2EC4, 0x2A2F18, 0x2A2F1C) | `src/menumanual.cpp`, `src/optionmenu.cpp`, `src/savemenu.cpp` |
| a character's info file | the character, its pack, the four allocators, the texture block, the flags, vertex animation (model, shadow), the motion being read and its keys, the cloths made, the name lists' counts, the file and its size (26 words, 0x2A247C..0x2A24E0) | `src/readinfo.cpp` |
| the battle system's script | its buffer (0x2A3600) | `src/btsystemscript.cpp` |
| the dungeon's unit effects | the target cursor's size, the damage flash's colour, phase and switch, the ambient pulse's period, phase, turns and switch, with their first-call bytes (0x2A36D8..0x2A3700) | `src/dununit.cpp` |
| the title's smoke and scrolls | each copy's frame count, scroll position and offset with their first-call bytes (0x2A3114, 0x2A3118, 0x2A3174..0x2A3180, 0x2A3258..0x2A3264) | `src/titlesmoke.cpp` |
| the title's instructions screen | its two blink clocks, five alphas, the five objects' positions and headings, each with its first-call byte (44 words, 0x2A32F0..0x2A339C) | `src/setsumei.cpp` |
| the editor's buttons | the select (0x2A1F10, .sdata -1), two button words, their texture, the OK's button, frames and kind (0x2A26AC, 0x2A26C0, 0x2A26C8, 0x2A26D4..0x2A26DC) | `src/editbutton.cpp` |
| the editor's button sequence | on, the intro, their frames, the end's wait, the length, the result, the keys done and set, who moves, the finish's two sound switches, the debug, the OK's texture, a word read and never written, every key hit, a word written and never read, the pixels per frame (0x2A268C..0x2A26D0, 0x2A1F04..0x2A1F0C; .sdata 1, -1.0, 1.0) | `src/editbutton.cpp` |
| the memory check | its state, wait and two words (0x2A2578..0x2A2584) | `src/memcheck.cpp` |
| the debug start menu | the town, floor and event rows' values, the cursor, its first-call byte (0x2A2564..0x2A2574) | `src/debugmenu.cpp` |
| the battle's character change and weapon model | the weapon effect and its buffer, its character (a half), its buffer's start, the character's file and three weapons there, the buffer and voice (0x2A2DD8, 0x2A2DDC, 0x2A2DE8..0x2A2E04); the weapon model's buffer (0x2A2DCC) | `src/menuchara.cpp` |
| a map's info file | three words, the debug flag, the motion parts, the water and the last water (0x2A2B04..0x2A2B1C); the camera boxes' counter (0x2A2AF4, 0x2A2AF8) | `src/mapinfo.cpp` |
| the pad's read | the buttons last read and its guard (0x2A23A0, 0x2A23A4) | `src/gamepad.cpp` |
| the battle's small selects and escape | the character select's step, character and wait, the item select's step, the escape's file and step (0x2A2C3C..0x2A2C4C, 0x2A2C5C, 0x2A2C60) | `src/btmini.cpp` |
| the battle's status effects | the healing water's time and switch, the alarm's phase, the error's frames, the splash's timer (0x2A2B84..0x2A2BC8) | `src/btstatus.cpp` |
| the title's waits and pause | each wait and its first-call byte, the pause's state and byte (0x2A3028..0x2A303C, 0x2A32E8, 0x2A32EC) | `src/titlekey.cpp` |
| the title's texture animations | each one's phase and frame, the cloud scroll's position and line, their first-call bytes (0x2A3184..0x2A3190, 0x2A31BC, 0x2A31C0, 0x2A3268, 0x2A326C) | `src/titletex.cpp` |
| character file loads | the pending load (0x2A2A10) | `src/loadchr.cpp` |
| the fishing | the bait, the angled and the battle fish, the fish's texture group (0x2A2B40, 0x2A2B5C, 0x2A2B60, 0x2A2B50) | `src/fishing.cpp` |
| the dungeon floor | a map jump's floor (0x2A2BE4) | `src/globals.cpp` (`initialize_data`), `src/edrun.cpp` (`_GET_DUNGEON_FLOOR`), `src/btsystemscript.cpp` (`BtSetMapJumpFloor`, `BtSystemScriptAfter`) |
| Ozumond | its action wait, its attack's effect and shot timers (0x2A369C, 0x2A36A4..0x2A36B0), the machine gun's and flame's counters, a static the flame writes and its first-call byte (0x2A36A0, 0x2A36B4..0x2A36BC) | `src/ozumond.cpp` |
| the monster name window | the window, drawn, a half it clears (0x2A2E08, 0x2A2E10, 0x2A2E14) | `src/monstername.cpp` |
| the dungeon's escape question | its second window, picture texture and block (a half), answered (a half), the fade and choice (halves, .sdata: 128, 1) (0x2A2E0C, 0x2A2E18, 0x2A2E1C, 0x2A2E20, 0x2A20DC, 0x2A20E0) | `src/escapemsg.cpp` |
| the town editor's menus | the frame count, the kind, the shop, the naming character (0x2A2758, 0x2A275C, 0x2A2764, 0x2A2768) | `src/edmenu.cpp` |
| the town editor's event scripts | a script set, a word EdEventInit clears, the skip count, the script's stack record, the active file and buffer (0x2A2A08, 0x2A2A0C, 0x2A2A30, 0x2A2A48, 0x2A2A4C, 0x2A2A50) | `src/edrun.cpp` |
| the town editor's eye camera | its pitch (0x2A26F4) | `src/edeye.cpp` |
| the East King's event | the music playing before it (a half), the event music's buffer, the music's volume before it (a half) (0x2A2FA0, 0x2A2FA8, 0x2A2FA4) | `src/eastking.cpp` |
| the Atla menu | the village texture block (0x2A2EDC) | `src/atoramenu.cpp` |
| the title's rolling light | its angle, its first-call byte (0x2A32E0, 0x2A32E4) | `src/titledraw.cpp` |
| Atla's prism on the title | its two angles and their first-call bytes (0x2A32D0..0x2A32DC) | `src/titledraw.cpp` |
| the opening's music | its play form, next cue and the cue index (0x2A301C, 0x2A3020, 0x2A3024) | `src/opening.cpp` |
| the opening's scenes | the furthest end (0x2A3010), the scenes' file buffer, a pause only ever 0, the load's slot, scene and state, a scene read (0x2A2FE4, 0x2A2FFC..0x2A300C) | `src/opening.cpp` |
| the opening's end | the message buffer, the end's byte and frames (0x2A2FE8, 0x2A3014, 0x2A3018) | `src/opening.cpp`, `src/titlekey.cpp` |
| the opening's subtitles | the last message, the mark's blink and their first-call bytes (0x2A3040..0x2A304C) | `src/opening.cpp` |
| the opening's scene B | its swings' and cries' rests and their first-call bytes (0x2A31AC..0x2A31B8) | `src/opening.cpp` |
| the "now loading" screen | its skip, a word it clears (0x2A25B8, 0x2A25D4) | `src/nowloading.cpp` |
| a character's status icon and an item's arrows | the bob's phase, the arrows' cycle, their first-call bytes (0x2A2DAC..0x2A2DB8) | `src/charastatus.cpp` |
| the Atla tips' relation marks and plates | the blink cycle, its first-call byte (0x2A2EF4, 0x2A2EF8), the plates' frame count (0x2A2F00) | `src/atoratip.cpp` |
| the Atla parts' textures | the gray and gold holes, the two chip sheets (0x2A2EA8..0x2A2EB4) | `src/atoratex.cpp` |
| the title's cloud | its size, its first-call byte (0x2A310C, 0x2A3110) | `src/titlecloud.cpp` |
| the item-throw window | its pulse and first-call byte (0x2A2DA4, 0x2A2DA8) | `src/trushitem.cpp` |
| the title's attract run | ending (a byte), its fade's count, a word set once (0x2A33A4..0x2A33AC) | `src/titlerush.cpp` |
| the title menu, its screen and the light on Atla | the menu shown, its blink and first-call byte, the ring's spin, "press start"'s fade and its wait, the light's pulse (0x2A33B4..0x2A33C8, 0x2A33DC, 0x2A33E0) | `src/titledraw.cpp` |
| the title's opening data | its shadow model and effect buffer (0x2A30BC, 0x2A30D0) | `src/titleload.cpp` |
| the fire bar shot | its hit cycle, its first-call byte (0x2A2B7C, 0x2A2B80) | `src/shotfirebar.cpp` |
| the dungeon's loader menu | its choice, its first-call byte (0x2A3704, 0x2A3708) | `src/dunloader.cpp` |
| the dungeon's main character | Osmond's / Ruby's effect file (0x2A35DC) | `src/dunchara.cpp` |
| the town's map data | the info, the counts of its images, models, object animations, lights, entrances, water surfaces, people, edit area boxes and motion parts, a map jump's target, the timetable, the current sky, model, part, water surface and talker, the last part number, compiled (0x2A27B0..0x2A2808) | `src/editmap.cpp` |
| the boot's DMA channels | GIF's and fromSPR's register blocks (0x2A253C, 0x2A2540), read nowhere | `src/globals.cpp` (`init_all`) |
| the floor definitions | the end mark (0x2A2BF8) | `src/teigi.cpp` |
| the main menu | two words it zeroes, read nowhere (0x2A2E94, 0x2A2E9C); its fourth texture block, a weapon's level-up shown (0x2A2D00, 0x2A2D78); the music's volume when it opened (0x2A2CCC) | `src/mainmenu.cpp`, `src/weaponlevelup.cpp` |
| the menus' turning item model | its frame, loaded, entered (0x2A2F84..0x2A2F8C) | `src/itemview.cpp` |
| the villages' tabs | "viltag"'s and "vilname"'s textures (0x2A2EBC, 0x2A2EC0) | `src/personalboard.cpp`, `src/mainmenu.cpp`, `src/atoratex.cpp`, `src/editmenu.cpp` |
| the item icons | "itemicon"'s texture (0x2A2E98) | `src/mainmenu.cpp`, `src/eventitem.cpp`, `src/itemshop.cpp`, `src/fishing.cpp`, `src/itemview.cpp`, `src/misc.cpp` |
| the town editor's frame | the day counting on, the house whose windows it sets, the next timed part, each with its first-call byte (0x2A29AC..0x2A29C0) | `src/editmain.cpp` |
| the town editor's models | the name mark, the arrow, the active point's cursor (0x2A28FC, 0x2A2900, 0x2A2904) | `src/editmain.cpp`, `src/edevent.cpp` |
| the waiting frame | "stayframe"'s texture (0x2A280C) | `src/memcheck.cpp`, `src/editmain.cpp` |
| the item shop | the held goods' list (0x2A2C94) | `src/itemshop.cpp` |
| a dungeon map jump | the map loaded, the floor band whose messages are loaded (0x2A2BCC, 0x2A2BD0) | `src/mapjump.cpp` |
| the event item list | its scroll bar, its place, its rows' scroll, its boards, bag, texture block and loaded flag, its cursor's place (0x2A2F20..0x2A2F40, 0x2A2F48, 0x2A2F4C) | `src/eventitem.cpp` |
| the title's scene B | its map object's model (0x2A3194) | `src/opening.cpp` |
| the title's scene D | its lens flare's model (0x2A3274) | `src/opening.cpp` |
| the menus' item mode | its model buffer (0x2A2CF8) | `src/itemmenu.cpp` |
| the battle menu | its command and cursor (0x2A2D48, 0x2A2D4C) | `src/mainmenu.cpp` |
| the title's scene A | the lightning's frames and brightness, their first-call bytes, the thunder once (0x2A340C..0x2A3418, 0x2A33C4; `RushInit` clears the last) | `src/titlescenea.cpp`, `src/titlerush.cpp` |
| a treasure box, a pickup | the box's step (0x2A2C18), the big box's item, kind, aim and item's size (0x2A2C20, 0x2A2C24, 0x2A2C28, 0x2A354C), a pickup's model, image and pack files (0x2A353C..0x2A3544) | `src/btmini.cpp` |
| the interiors | the camera box's frame (0x2A2A88, `SetCameraPos` in `src/mapinfo.cpp` too), the camera's distance (0x2A1F94, .sdata 1), the event on arrival (0x2A282C), the way in a door (0x2A2928), the entrance (0x2A2820), the map's effect count (0x2A2AA8, `LoadInfo` in `src/mapinfo.cpp` too), the map's records and their count (0x2A2AB0, 0x2A2AB4; `SetCameraPos`, `SearchMapJump`, `GetMapJumpPos`, `GetDoorPos` in `src/mapinfo.cpp` too) | `src/editin.cpp` |
| the dungeon's main unit draw | the ambient pulse's angle and first-call byte (0x2A3628, 0x2A362C) | `src/dunmain.cpp` |
| the dungeon map's water | its 30 frames' counter and first-call byte (0x2A2BEC, 0x2A2BF0) | `src/dunwater.cpp` |
| a weapon's damage panel | its pulse's frames and first-call byte (0x2A2D80, 0x2A2D84) | `src/wepdamage.cpp` |
| the opening's scene A | the dancers' next motion and the end mark (0x2A30D8, 0x2A30DC) | `src/opening.cpp` |
| the opening's scene B motion | the scene's frame last seen and its first-call byte (0x2A31A4, 0x2A31A8) | `src/opening.cpp` |
| the battle's pickups | the gate key's item, the pickup's step (0x2A2C50, 0x2A2C54) | `src/btmini.cpp` |
| Atla found in a dungeon, a small treasure box | the step, Atla's box, its sparkle's file, Atla's message, its window's fade (0x2A2C1C, 0x2A2C38, 0x2A3530, 0x2A2C34, 0x2A352C); the box's item and its count, the item's scale (0x2A2C2C, 0x2A2C30, 0x2A3534) | `src/btmini.cpp` |
| the pond's fish | the fish and their count (0x2A2B58, 0x2A2B64) | `src/fishing.cpp` |
| the town's menu | its mode (0x2A2E44), the analysis bars' texture and speed-up (0x2A2E28, 0x2A2E60, a half), its buffer, group and rect, the help window's slide, message lines, remake flag and shown flag, the frame image's alpha (a half), the analysis step (a half), the sub-step, the icons' move and its time, back from a screen (a half), the analysis panels' texture (0x2A2E24..0x2A2E80) | `src/editmenu.cpp` |
| Atla's messages | their file (0x2A2ED0) | `src/editmenu.cpp`, `src/mainmenu.cpp`, `src/atoramenu.cpp` |
| the repair / build choice, the dungeon's entrance screen | each cursor's frames and first-call byte (0x2A2D88..0x2A2D94, 0x2A2F60, 0x2A2F64); the entrance's dungeon names texture (0x2A2F58) | `src/wepdamage.cpp`, `src/dunenter.cpp` |
| an interior's frame | two function statics and their first-call bytes, read nowhere (0x2A2AE4..0x2A2AF0) | `src/editin.cpp` |
| the opening's scene D draw | three sprite fades (function statics) and their first-call bytes (0x2A32B8..0x2A32CC), the sky's ambient (0x2A3270) | `src/opening.cpp` |
| the opening's scene A motion | the camera shake's divisor, the third character's lift (0x2A311C, 0x2A3120) and the title cloud's up byte (0x2A30B8) | `src/opening.cpp`, `src/titlecloud.cpp` |
| the opening's scene C set-up | the sound cues' frame, the effect buffer (0x2A31F4, 0x2A31D0) | `src/opening.cpp` |
| the opening's scene C motion | three function statics (the last kind, the glow, the sway's scale) and their first-call bytes (0x2A31F8..0x2A320C) | `src/opening.cpp` |
| the opening's scene C sounds | seven function statics (a 40.0f, a reset word, a played flag, four step sounds' rests) and their first-call bytes (0x2A3210..0x2A3244) | `src/opening.cpp` |
| the opening's scene A sounds | ten function statics (the music, four rests, a played flag, two reset words, the next scene read, the sound file loaded) and their first-call bytes (0x2A3124..0x2A3170) | `src/opening.cpp` |
| the opening's scene D | its six sounds' flags, the step sounds' rest, the motion's step, each with its first-call byte (0x2A3278..0x2A32B4) | `src/opening.cpp` |
| the analysis screen | its background's frame (0x2A2E64, a half) | `src/editmenu.cpp`, cleared by `EditMenuSelect` |
| the dungeon script's body colours | the slot set last (0x2A2C70) | `src/bodycol.cpp` |
| the menus' sort commands | each list's order: the shop's items and attachments, the Atla tips, the items, the attachments, the stock's (0x2A2000, 0x2A2004, 0x2A2148, 0x2A21B0, 0x2A21B4, 0x2A2218, 0x2A221C; .sdata, 1) | `src/seiton.cpp` |

A field moves only when every routine that touches it is decompiled *and resumable*: a stop inside one of them must
not run the rest of it as original code, which would use the dead guest word (see "Running on after a stop"). The
port's own code that reads the game's state by address goes through `dc::decomp::home` (the word where it lives now;
`tools/porthomes.py` lists the port's addresses that are old homes and fails on one not routed there; it also fails on
a decompiled routine that still names an old home's gp offset or address in its code, which is how `EBInit`'s texture,
`SetCameraPos`'s box, the title's alpha and `BattleActionOn_Ozumond_F`'s counter were found writing dead words):
the warp (`runtime/dc_warp.cpp`) reads the editor's fade and the map jump's floor, and calls game routines through
their overrides, so a decompiled one keeps the native world (before this, the town reference's warp waited on the
dead guest words and the run left the baseline's path).
Candidates come from listing each gp word's accessors in the generated code (`BZ_W(28) + 0x...` and absolute
`lui`/`addiu` pairs), then checking none of them hands its address out; `tools/resumes.py` checks the labels.

- **Home**: `dc::decomp::World` (`include/dc/decomp/world.h`), initialised as the ELF initialises the guest words
  (`.sdata`: key mode 0xFFFF, play time on, test number 1, no message (-1) at position 8, the sine table's 1024 and
  1024 / 2 pi; `.sbss`: 0). One live copy: the guest words are dead.
- **Save states**: the section `dc-world` (BozoEngine 0.7.81's optional sections, registered in `dc_main.cpp` at
  start-up, not by a static initializer): each field with its old home's address and size, then its bytes. A state saved
  before the section existed loads through `absent`: the world is taken from the guest words, which are then zeroed; a
  field a state lacks is taken the same way, one the build lacks is skipped. (States written before the fields carried
  their address, a count and then the fields in the order of then, load by position.)
- **Original code** (DC_DECOMP=off, DC_DECOMP_SKIP, the check's reference side) still reads and writes the guest words.
  While it runs, the world is in its old guest home: copied there when original code starts under decompiled code, back
  when it ends, and the guest words are put back as they were (`GuestHome`/`NativeHome`, `core/install.cpp`). The check
  compares the world as well as RAM and registers. DC_DECOMP=off keeps it there for the whole run: its labels unbound,
  an original that stopped inside a routine runs on outside any `GuestHome` and must still find the guest words.
- **Verifying**: `tools/ramhash.py` masks the old homes as it masks the stack. `tools/world.py <log> <ram.bin>` compares the
  world printed at exit with a reference run's guest words (one made before the move).
- **Round trip**: a state saved with `dc-world` and loaded again reproduces the run bit for bit (the r3 walk saved at
  frame 54,000, and the town walk at 55,500, each run on to its end both ways; the old `dun.state`, without the
  section, migrates on every reference run). Load a town state without `--cheat-script`: the script replays a warp
  whose frame is already past.
- Lockstep netplay (not on this branch) would name `dc-world` in `hashSections`, as VP2S does for its world.

### Typed records

A .bss record whose every access is at a fixed address moves the same way, as a typed struct of the native world:
its fields named and typed, `world().record.field` in the routines instead of `word(call, 0x...)`. Each field's
comment gives its offset in the original (float bits stay `uint32_t`), each field a home of its own in `kHomes`, so the
save state's section, the original code's copies and the masks follow; bytes nothing reads stay in guest RAM.

| Record | Fields | Readers and writers |
|---|---|---|
| `NameSelect` (0x1DABC40, 44 bytes) | the name entry: the character, the focus, the name's length, the table, the cursor, the step and its frames, the frame's place, the blink, the language, the texture block, drawn | `src/nameenter.cpp`, `src/saveusers.cpp` |
| `SaveMenu` (0x1DA8AD0, 52 bytes) | the save screen: its mode, step and saved step, the slot and the slots' scroll, the result, the new file board, the message, the timer, the texture, on | `src/savemenu.cpp`, `src/saveusers.cpp` |
| `SysCur` (0x1D90460, 12 bytes) | the menus' cursor's eased x and y | `src/itemmenu.cpp`, `src/mainmenu.cpp`, `src/mapmove.cpp`, `src/weaponmenu.cpp` |
| `FishRecordMenu` (0x1D903C0, 36 bytes) | the fish record board: the cursor's column and row, its state and frames, the alpha, the textures, the texture block | `src/fishing.cpp`, `src/saveusers.cpp`, `src/weaponmenu.cpp` |
| `DebugStatus` (0x1D56460, 84 bytes) | the dungeon's debug information: its page and 20 settings (named by offset; DebugInfomationInit's values) | `src/debugmenu.cpp`, `src/dunbattle.cpp`, `src/duncamera.cpp`, `src/dunmain.cpp`, `src/dunmap.cpp`, `src/dunmove.cpp`, `src/monstorunit.cpp` |
| `StatusColor` (0x1D564B8, 12 bytes) | the battle status window's colour by the ailment | `src/btstatus.cpp`, `src/dunmain.cpp` |
| `OpenBook` (0x1DABC70, 14 bytes) | the opening book: shown, its texture block, its step, the fade, the message window's word | `src/openingbook.cpp`, `src/runscript.cpp` |
| `MenuMove` (0x1D9EDB0, 32 bytes) | the move screen (the world map's): its mode, the map chosen and loaded, the speed, the message, the argument, the step and its frames | `src/mapmove.cpp` |
| `EdCur` (0x1D9EF50, 12 bytes) | the town menu's cursor: x, y, its row | `src/editmenu.cpp` |
| `EditMenuStatus` (0x1D19BD0, 28 bytes) | the town's edit mode, the part in the cursor, the Atla chosen | `src/atoramenu.cpp`, `src/editdraw.cpp`, `src/editinit.cpp`, `src/editmain.cpp`, `src/editmenu.cpp`, `src/edmenu.cpp` |
| `EdExchangeInfo` (0x1D19BB0, 28 bytes) | the town player's character and the event points' words | `src/edevent.cpp`, `src/editin.cpp`, `src/editmain.cpp`, `src/edmovechara.cpp`, `src/mapjump.cpp` |
| `MenuChara` (0x1D90470, 12 bytes) | the battle menu's character ring: the character in focus, their count, the ring's state, its progress, the wait | `src/mainmenu.cpp` |
| `EastKing` (0x1DAA840, 28 bytes), `EastKingMsg` (0x1DAA860, 12 bytes) | the East King's event: the word its argument points to, its number, ready, its file buffer, its state and frames; its message, shown, the fade | `src/eastking.cpp`, `src/saveusers.cpp`, `src/stockitem.cpp` |
| `FishMenu` (0x1D90390, 40 bytes) | the fish exchange: its texture block, loaded, its file buffer, nine fields named by offset | `src/fishing.cpp`, `src/saveusers.cpp` |

A record reached through a file's own helper (a constant for its address, a lambda taking an offset) moves once the
helper names the field instead: `mapmove.cpp`'s `mv(w.menuMove.map)` and `mainmenu.cpp`'s `mv(w.menuCharaRing.state)` set r1
as the original's access does.
A record moves only when nothing else can reach it: `tools/recmove.py <spec.json> --game <dir>` (the record's address,
size and fields) rewrites the accesses and refuses a record any of whose addresses is mentioned another way in
`decomp/src` or `runtime/` (a pointer to it passed on, an access inside a field, a width that does not fit, a lui base's
low half that lands in it: `savemenu.cpp` reached its record as `0x1DB0000 + (short)0x8AD4`, now `nB`, which leaves the
upper half in at as the original does), or a word of the ELF's or the overlays' data pointing into it. Each is checked
on a scenario that reaches it (none and on equal, the fields equal to the none run's guest words by `tools/world.py`).

### Typed views

A record that something else also reaches through a pointer (passed to a routine, kept in another record, an access
inside a field) keeps its bytes where they live, in its native block (below), and gets a typed view instead:
`include/dc/decomp/records.h` lays it out as the original (every offset asserted, the bytes no routine names kept as
padding), and `shopMenu(call.ram).tab` reads the field through `Ptr` wherever the block is, so the view and every
pointer access meet the same bytes. Each field keeps the type the routines' accessor gave it (`uint32_t` for a `word`,
float bits included), so no expression's arithmetic changes. `tools/recview.py <spec.json> [--from <old.json>] --write`
rewrites the accesses at a field's start and as wide as it (a narrower read is cast; a narrower write, an access between
fields and a pointer passed on stay as they were, reaching the same bytes) and puts the struct in records.h; `--from`
renames a view's fields once they are known. One type can have several instances (a class's objects: the 19 message
windows of `ClsMes` share one struct, each its own accessor). The dungeon overlay's .bss (0x1DC4414..0x1F06B00) is the
title overlay's too, loaded at the same addresses, so a view there rewrites only the main program's and the dungeon's
routines (the spec's modules), never the title's (the title's own objects, whose symbols are in the overlay's section, get views of their own with
the title module: an instance's modules, its fourth element, override the spec's). Only a native region's whole host pages move, so an object near a
region's start or end can lie part in its block and part in guest RAM: one lookup of the whole object finds neither
there and lands on the guest pages, whose fault takes the block out (`MenuWepLevelUp` across .bss's end did that at
boot: 59 blocks native, not 60). The view of an object within a host page of a region's end returns its fields'
references instead (`...Fields`, the same syntax): from one lookup when its bytes are all in one place (`viewWhole`),
else each field its own. Nothing moves, so a view changes no RAM: none and on still give the baseline's masked RAM,
and the blocks native the whole run are as many as before.

The views below name the records by size; past them, every other object the decompiled routines still reached at a
fixed address (234 symbols, 589 accesses: small state, the float vectors and matrices, the class objects such as the
effect models, and the `@NNN` initializers, .data arrays a routine copies to its stack) has a view too (`FVector` and
`FMatrix` shared by the plain vectors and matrices, the other instances of a class added to that class's view). recview
also rewrites `*Ptr<intN_t>{call.ram, 0x...}` (a signed read cast back to its sign), and an object whose size is no
multiple of its widest field's has the tail padding in its struct (its array elements still step by its own size).
No access to a fixed address of the game's data is left: the dungeon maps' copy loops (`MainDungeonMap` to
`UraDungeonMap`, a 68 KB map copied member by member) name the map's members (`DngMap`: the view level, the models'
counts and frames, the gate key, the random seed, the rooms, the treasure boxes, the Atla balls), recview reads a
file's sign-extending helpers (`sbyte`, `shalf`) as the field cast back to its signed width, and the SDK's library
words no symbol names have views of their own (libgraph's load-image GIF tag templates, `LoadImageTags`: a GS
packet's header, still built and handed on as the original does; the kernel's top-thread request, `TopThreadRequest`).

**Members through `this`.** A class's methods reach its members through `this` (r4 on entry, or the saved register a
method copies it into), wherever the object lives: the heap, a stack, another object. `tools/memview.py <Class>=<Type>
... --write` names those accesses: `DC_FIELD(CFrame, parent, call.ram, r[16].uw[0])` is the member's own bytes at that
address through `Ptr`, typed as the member, so nothing about the access changes but its name (`--draft <dir>` writes
each class's offsets and the methods reaching them, the specs' starting point). `this` is followed only where the text
makes it certain: r4 until it is written, a call or a label; a copy made before any branch or label, written nowhere
else in the method, to the method's end for a saved register (s0-s8), else to the next call or label. 87 classes have
their members named this way (74 of them types with no fixed-address object: `CFrame`, `CBound`, `CEffect`,
`CRunScript`, `CTexture`...; the others the views above, `CCharacter`, `ClsMes`, `DngMap`...): 4,433 accesses. Where
the code doesn't show what a member holds it keeps a placeholder (`word84`: 103 of 1,097). A member past a type's
known size, or one only another register reaches (a pointer the method loads, an object in an array), stays an
offset for now.

**Members through the world's pointers.** The native world keeps the original's pointer globals (`dunStatus`, the
original's `UserStatus`; `nowMonstorUnit`, `pbBoard`'s `PerBoardPt`, `nowWeaponHave`...). `memview.py
ptr:<field>=<Type>` follows a register loaded from one (`r[16].ud[0] = sx(world().dunStatus);`) from the load until
it is written, a label, or (a register calls don't keep) a call (a checkpoint keeps them all: the thread leaves with its context), and names its accesses the same way: 30 pointers,
883 accesses, typed by what writes them (`dunStatus`, `menuUserStatus`, `shopParty`, `ccStatus`: `CDngStatusData`;
`nowDngMap`: `DngMap`; `edChara`, `interiorChara`: `CMainChara`), with 7 records of their own (`PersonalBoard`,
`HaveItem`, `WeaponHave`, `AttachList`, `ItemPack`, `InteriorInfo`, `EditMapInfo`).

**Members through arguments.** A routine's mangled name types its arguments (`SetParent__6CFrameFP6CFrame` takes a
`CFrame *` in r5; a float takes an FP register, not one of these), so `memview.py --args` follows each pointer or
reference argument to a class with a type the same way as `this`. The original's records named in those signatures
got types of their own (44: `ScriptStackData` for `RS_STACKDATA`, `MotionState`, `EditPartRecord`, `PadStatus`,
`VillagerInfo`, `Tim2Header`...; memview's `ALIAS` maps the original's names to them). Some of them hold the GS
register values the original builds its packets from (`GsAlphaReg`, `GsTestReg`, `GsTex0Reg`, `GsTexaReg`,
`GsZbufReg`, `Vif1Packet`, `SpriteRgba`, `Tim2Header`'s pixel format): named, as the original has them, nothing
new built on them. A template's instance takes its alias's type (`CRect<i>`: `IntRect`, `CVector3<f>`:
`FVector3`, `CDataAlloc2<1>`: `CDataAlloc2`); a pointer to a pointer (`PP9CMapParts`) types nothing.

**Members through registers.** `tools/memflow.py --ptrs tools/ptrs.json --pointees tools/pointees.json --uses --write`
carries a register's type through each routine from the top down: `this`, the typed arguments, the world's pointers,
a view object's fixed address (in the overlays' shared range, the object of the routine's own module), copies, a
typed register plus a constant (the same object further on: `DC_MEMBER(T, member, call.ram, r[16].uw[0] + 0x8)`,
the address as the original forms it, named), an array view's element (an index shifted by at least the element's
size), a pointer member's load, a stack word a typed register was stored to (while nothing overwrites it, and across
a call only where the routine passes no stack address on), and, with `--uses`, a value a later call takes as a typed
argument (followed from its assignment through copies to every call that takes it, all agreeing, with no label a jump
reaches between). A label only jumps from above reach (`goto L;`, `if (...) goto L;`, a jump table's `case ...:
goto L;`) keeps what they and the path falling into it all agree on; one a jump from below reaches (a loop's) forgets
every type (a resume label, named only by the resume dispatch, `switch (call.from)`, follows its call and keeps the
saved registers'), a call the registers it doesn't keep. A path ends at a `goto`, `return`, `break` or `continue`:
after a block that ends so, the state from before it. A lambda's body (a hand-written routine's) is walked on its own,
and a call to it writes what its body writes. A routine memflow's RETURNS lists (CDungeonEventMan::SearchSlot: a
free CDungeonEvent or 0) leaves its type in v0. A world pointer field ptrs.json types counts as a typed term in a
sum (`(r[17].uw[0] << 2) + world().dunStatus`). An index of several values (a row and a column: dungeon x 25 + floor)
reaches the array the access lands in whose element size divides every term. After a loop the state is what its
breaks agree on (a loop with none is left only by a jump); at a loop's head a register the body only steps by
constants (`r[20] = r[20] + 0x190`) stays a multiple of their gcd when it came in as one; a loop of jumps (`record: ...
if (...) goto record;`) keeps, at its label, what the ways in agree on for the registers it never writes, and a pointer
it only steps by its type's size (walking the map's records, 0xC0 apart) keeps its type, and so does one it only
sets to a member loaded from itself whose pointee is its own type (a list's `next`: the texture animations' entries),
at such a loop's label or at a label inside a `for` the jumps from below reach; `r[x] = {}` is 0, and a
product with a constant (`r[2].uw[0] * 0x34u`, hand-written) an index like a shift. An address an access forms itself (`half(call, ((DC_FIELD(ClsMes,
winTblCount, ...) << 3) + r[4].uw[0]) + 0xc4)`) is named like a register's, the expression kept as it is. An access
whose address loads a pointer member itself names the member's pointee's member (`pc->operand`:
`DC_FIELD(ScriptInstruction, operand, call.ram, DC_FIELD(CRunScript, pc, ...))`). In a hand-written routine an
offset may be decimal (`+ 8`) and its `local(0xb4)` (a lambda over `word(call, call.sp() + off)`) is that stack
slot. An `else` block starts from what was known before its `if`, not from what the `if` block left, and after
it only the paths that reach there meet (a plain `else`: the two blocks'; an `else if`: those and the path around
both). A fixed
array's element is reached by its address plus index terms adding up to a multiple of its element's size, any size
(the random map's 0x4C-byte cells); in the overlays' shared range, only an object the routine's module already uses
or one whose constant says which overlay holds it (`// 128 of them, in the title overlay`). A
`for (;;)`'s head is reached from before the loop and from its body's end: a register the body writes (one calls
don't keep, when the body calls out) has no type there, and the code after the loop, reached from its `break`s, has
no more than the head's types. After an `if` / `else` block a register keeps a type only when the block's start and
end agree on it (the paths through and around it); inside the block its assignments count; the one statement of an
`if` without braces counts for nothing. `--infer tools/pointees.json` finds what a pointer member points to
(a pointer loaded from an array member takes its elements' pointee)
from the calls the code passes its value to (a routine's mangled name types its arguments): 156 members, the base
class taken where the calls name a class and its base (`CCharacter.rootFrame`: `CFrame`, the object a `CFrameVu1`).

A view's member may be another view's object or an array of them (`CCharacter chara; // + 0x10`, `MonsterModel
units[16]; // + 0x1FCD0`) or an array of words (`uint32_t counts[8]; // + 0x40`): the tools flatten them, so a fixed
place is `DC_MEMBER(CMonstorUnit, units[1].chara.rootFrame, ...)`, a fixed word `counts[3]`. memflow also knows a
value to be an index times k (shift-add chains, `bozo::mult` by a known constant, the opening's `mult` lambda) and an object's address plus such
an index: where the object's type has an array member of k-byte elements there, an access names the element's
member (`DC_MEMBER(MonsterSlot, state, call.ram, r[1].uw[0] - 0x1c30)`) or, for an array of words, the element
(`DC_ELEMENT(CWeaponElement, sizes, call.ram, r[3].uw[0] + 0x420)`: an element of `sizes` at an index the text
doesn't show). `--misses <tsv>` lists the typed objects' offsets no member names yet, the most reached first.
What the text doesn't show stays an offset: the bases loaded from untyped memory, the stack's locals, the objects no
view describes yet.

| View | Fields | Readers and writers |
|---|---|---|
| `ShopMenu` (0x1D900D0, 424 bytes) | the item shops: the shop, the focus, the bag's tab, the cursor, both lists' scroll (rows and eased pixels), the cursor frame, the phase and its frames, the fade, the keeper's model, motion, talk and message, the idle frames | `src/itemshop.cpp`, `src/shopdraw.cpp`, `src/saveusers.cpp` |
| `ChangeMenu` (0x1DA8D30, 96 bytes) | the dungeon's quick character change: the cursor and its row, the count, the step and its timers, the ring's turn, the variant, the mark, opened by an item | `src/charachange.cpp` |
| `WepMenu` (0x1D9EA70, 380 bytes) | the weapon menu: how it opened, its screen, the slot and the character, the attach and element choices, the step and its frames, the personal board embedded at + 0x14 (kind, page, cursor, list, thumb, scroll), the attach screens' column and row | `src/weaponmenu.cpp`, `src/mainmenu.cpp`, `src/wepdamage.cpp` |
| `ItemMenuMode` (0x1D9EBF0, 392 bytes) | the item menu: its mode, the character, the dialog, the categories, the equipped weapon, the step and its frames, the personal board embedded at + 0x20, the messages' weapon | `src/itemmenu.cpp`, `src/saveusers.cpp`, `src/trushitem.cpp`, `src/weaponmenu.cpp` |
| `EdEventInfo` (0x1D3D1D0, 1104 bytes) | the town's event: its number, the map jump's music, the camera, the player, the villagers and the NPCs' switches, the message windows, the time, the wind, the ground and the parts, the talk, the interior and outside, the background, the filter, the lights, the arguments, the next event, the result | `src/edrun.cpp`, `src/edevent.cpp`, `src/worldcoord.cpp`, `src/btsystemscript.cpp` and 12 others |
| `BtEventInfo` (0x1D56740, 192 bytes) | the dungeon's event: its place and turn, how it started, the next, running and reloaded events, the script's requests and their results' places, the floor's clear event, the main character, the box or trap, the bee | `src/dunmove.cpp`, `src/btsystemscript.cpp`, `src/dunmain.cpp`, `src/dungeonmap.cpp`, `src/btmini.cpp`, `src/savescript.cpp` |
| `mgRenderInfo` (0x1C75520, 848 bytes) | the renderer: the projection, the view matrix's column, the screen's scale, centre and depth, the clip distances, the eye, the camera's pitch and yaw, the screen matrix, the draw mode, the fog (its matrices whole stay reached by address) | `src/events.cpp`, `src/editdraw.cpp`, `src/opening.cpp`, `src/statics.cpp`, `src/texmanager.cpp` |
| `ClsMes` (6,072 bytes; 19 instances: `systemMessage`, the town's `editMes1`.., the menus' `commonMenuMes1`.., the dungeon's `dngMes1`.., `btEventMes0`/`1`, `eastKingMsgCls`, `atoraNameMes`) | the message window: its place, cell and size, the text's measure, the balloon and its tail, the fade, the typewriter (speed, characters shown, the page), the colour, the waits, the message, the frame, the cursor, the text variables and numbers, the lines' places, the buffers | 34 files: `src/mainmenu.cpp`, `src/edevent.cpp`, `src/dunmain.cpp`, `src/weaponmenu.cpp` .. |
| `BtActStatus` (0x1DC4480, 336 bytes) | the dungeon's action state: the motions, the action's kind, running, frame and scale, the hit recovery and guard, the jump, the gauge, the weapon drawn and its tip, the floor, the move and lunge vectors, the camera's shake | `src/charakeys.cpp`, `src/dunmove.cpp`, `src/dunbattle.cpp`, `src/dunmain.cpp`, `src/ozumond.cpp` and 11 others |
| `MenuAtoraSel` (0x1DA80D0, 428 bytes) | the Atla menu: its mode, the village and the part, the personal board embedded at + 0x14, the tips, the step and its frames, the saved message buffer | `src/atoramenu.cpp`, `src/saveusers.cpp`, `src/optionmenu.cpp` and 3 others |
| `DEnterMenu` (0x1DA8B80, 428 bytes) | the dungeon's entry: the dungeon, the list's top, scroll and thumb, the floors, the cursor and the pick, the texture, its mode and frames | `src/dunenter.cpp` |
| `OptionMenu` (0x1DA8A40, 136 bytes) | the options screen: the cursor, mode and timer, the twelve options' values (vibration, the message speed, the sound, the clock, the map...) | `src/saveusers.cpp`, `src/optionmenu.cpp`, `src/savemenu.cpp` |
| `ManualMenu` (0x1DAA870, 52 bytes) | the manual: its page, step and frames, the images | `src/menumanual.cpp`, `src/saveusers.cpp` |
| `ShopDataMove` (0x1D90280, 268 bytes) | the shop's moving icon: its item, place and motion, the item's copy | `src/itemshop.cpp` |
| `EdMoveCharaInfo` (0x1D19670, 176 bytes) | the town's move: the clock or scale, the character, the cameras, the ground, the tables, the event hit, the events to run | `src/edmovechara.cpp`, `src/editmain.cpp`, `src/editin.cpp` |
| `DngMessMan` (0x1EA7690, 40 bytes) | the dungeon's message: pending, its frames and hold, the items' names and values, the message | `src/dunmove.cpp`, `src/dunbattle.cpp`, `src/wepdamage.cpp` and 2 others |
| `CCharacter` (4,528 bytes; `charaMain`, `charaHand`, `menuCharaFrame`, `sceneData`; the title's `opChara` (23), `titleLogo`, `titleCloud`, `titleCloudSky`, `titleEffect`, `opKomono`) | the characters and models: the vtable, the frames, the motion block (its frame, speed, steps, the held frame and mode, the key data), the motion's override, flags, number and state, the cloth's wind | `src/opening.cpp`, `src/charakeys.cpp`, `src/titlescenea.cpp`, `src/dunbattle.cpp` and 15 others |
| `CDebugFont` (540 bytes; `dbgMsg`, the dungeon's, `debugFont`, the town's) | the debug fonts: their place and box, the texture, the text's length | `src/debugmenu.cpp`, `src/dunmain.cpp`, `src/editinit.cpp`, `src/editmain.cpp` |
| `midi_state` (0x1CE8240, 1,024 bytes) | the sound library's eight banks (the IOP data, the offset, the count) and nine channels' fades | `src/csound.cpp`, `src/motion.cpp` |
| `CDataAlloc2` (16 bytes; 40 instances: the town's, the menus', the shops', the dungeon's and the battle's buffers) | the data allocators: the area, the blocks handed out, the size | 24 files |
| `MenuWepLevelUp` (0x1DAA8E0, 4,912 bytes) | the weapon level-up screen, the CWeaponLevelUp object embedded | `src/weaponlevelup.cpp`, `src/itemmenu.cpp`, `src/statics.cpp` |
| `McAccess` (0x1DA8280, 1,984 bytes) | the memory card's access: the slots, the result | `src/savemenu.cpp`, `src/saveusers.cpp` |
| `MenuMes` (0x1D903F0, 32 bytes), `dof` (0x1D19960, 28 bytes), `sync_camera_ref_offset` (0x1D3EF80, 16 bytes) | a menu message's place, alpha and window; the depth of field's distances; the camera's offset | `src/mainmenu.cpp`, `src/editdraw.cpp`, `src/editmain.cpp` .. |
| `gBank` (0x1CE8200, 64 bytes) | the sound library's banks | `src/csound.cpp`, `src/motion.cpp` |
| `mgDBuff` (0x1C752D0, 560 bytes), `mgWindowRect`, `mgBackColor`, `GiftagAD` (16 bytes each) | the renderer's two draw environments' clear colour (the GS's RGBAQ bytes in their packets), the window, the back colour, an A+D GIF tag: GS state the original code builds, named, not used anew | `src/events.cpp`, `src/texmanager.cpp` .. |
| `CWeaponFx` (0x1E58F40, 1,344 bytes), `EnemyLifeGage` (0x1E58F20, 24 bytes), `BombInfo` (0x1EB62F0, 32 bytes), `activeItem` (0x1EC7870, 60 bytes), `velo` (0x1DC2550, 16 bytes), `rogoAlphaA`, `ruby_effect_vec`, `DngMap` (`mainDungeonMap`, `uraDungeonMap`: the map's number) | the dungeon: the weapon effect's colours, the enemy's life gauge, the bomb's aim, the item in hand, the player's velocity, the floor title's alpha, a shot's destination, the map | `src/dunbattle.cpp`, `src/dunmove.cpp`, `src/dunmain.cpp` .. |
| `ukip` (0x1D56350, 64 bytes) | the fishing line's four points | `src/fishing.cpp` |
| `CScript` (58,112 bytes; the title's `opScript`, the opening's, and `titleScript`, the title scenes') | the title overlay's script: its step, act and cue, the fade, the loads, the characters' entries (on, motion), the face changes, the subtitles, the beam, the sound requests | `src/opening.cpp`, `src/titlescenea.cpp`, `src/titlerush.cpp` and 5 others |
| `ObjAnimeSeq` (OBJ_ANIME_SEQ, 144 bytes; the opening's windmill (2), door and torches (12)) | a map object's animation: its type and mode, start, end and speed | `src/opening.cpp` |
| `CFire` (64 bytes; four), `TitleVec4` (16 bytes; eleven, and the dancer's 35 position and rotation keys), `TitleMotionInfo`, `TitleMotionTable`, `TitleMapObj`, `TeigiTag` (the opening's 26 scene-list tags), `CharaTexOp`, `CharaTexLoad`, `CharaF`, `Face`, `OpFogRate`, `CCursol`, `TitleSprite`, `SeireiKing`, `TaimatsuFrames` | the title overlay's fires, vectors, motions, map objects, tags, texture slots, the dancers' frames, the face images, the fog, the title menu's cursor | `src/opening.cpp`, `src/title.cpp`, `src/titlerush.cpp`, `src/titlescenea.cpp` |

### The native blocks

Some state is reached through pointers, so its bytes cannot move word by word. All of the game's .bss and .data move as
regions, each in blocks of equal whole host pages (`core/record.cpp`'s `kSpecs`, 64 blocks at most): the data arena
(`GlobalDataBuffer` and the allocators `InitializeDataBuffer` carves after it: 26 MB of models, textures, motions, maps
and scripts, 0x2AB080..0x1C74990, with the allocators themselves, `VisualData`..`ActiveData1`, by their host page: the
range starts at `SinTable`, 0x2AA010), in 22 blocks; the main program's .bss after it, to the overlays
(0x1C74990..0x1DABD00, 1.2 MB: the texture manager's records, `TexManager`; the pack files' headers, `header_buff`, the
names' tree `strcasecmp` searches; the system messages, `SystemMesBuffer`; `CSaveData`, `save_data`: the play time, the
flags, the party, the items and weapons, the towns, the dungeon's status; the bone matrices, `def_vrtx`; the messages
and their windows; the loading screen; the town's villagers, `EdVillager`; the characters' animations and texture
animations; the inside view's and the motions' parts; the dungeon map's build data; the scripts' arguments; the map's
animated objects; the files' paths; the bees' and the monsters' tables; the dungeon's weapon frames; the save files'
table; the rest of the game's tables there) in 21 blocks and the sound driver's sequence and effect tables
(`sq_inf_tbl`, `se_inf_tbl`) in one, with the pad's state (`GamePad`, 0x1CBC540..0x1CBC9B0: the port fills its
PAD_STATUS and runs its motors, `runtime/dc_pad.cpp`, through `home`), but for the sound driver's buffers, which the
engine's services reach every frame (`msinCtx`..`transData`, 0x1CE7570..0x1CECF00: `ezTransToIOP` sends them); and the
overlays' data (the dungeon overlay's .bss, 0x1DC4414..0x1F06B00: its shot effects, monsters, the characters' effects,
the map field, the NPCs, the hit marks, the collision data; the title overlay has its .data and .bss at the same
addresses) in 10; and the main program's .data (`__data_start`..the first word the native world holds,
0x24FAC0..0x2A1E80: its tables, strings and other initialised state) in 8; and the small data after it, to the arena
(0x2A1E80..0x2AA010: the game's .sdata and .sbss, the objects whose address is passed, `statusRGBColor_*`, `Fade`,
`CFade`, `WindowPos`, `use_item`..., and the libraries' .bss, which the engine's own services never read) in 2, where
the words the native world holds keep old copies nothing reads (`home` finds the world first). The engine's own
services (a file read into a region, `sceCdRead`; a sound bank sent from it, `ezTransToIOP`; `sprintf` on a name there,
or with a format there; `sceSdRemote`'s request to the IOP), its save states and its RAM hashes reach a block where it
lives: `dc_main.cpp` gives the engine's memory a resolver (BozoEngine's `GuestMemory::setResolver`) that answers with
`nativeAt`, which the libraries' guest accessors ask first. The port's sound driver writes its IOP replies through it
(`runtime/dc_sound.cpp`), and the native world's copies to and from its old guest home go through `at()`. What still
reaches a block's guest pages takes one block out until the next frame, not the region: in r3, r2 and the town walk,
nothing (every block native the whole run; before the resolver, 493 evictions in the town walk's 4,200 frames); at boot,
4 (a file read across two regions or across a region's start, which the engine writes in guest RAM since no one
native run holds it all; the libgraph's `sceGsSyncVCallback`, which the port runs as recompiled code). An object
across a chunk's end is reached natively while both chunks are home (`nativeAt`). DC_ARENA=0 leaves the arena in guest
RAM. A census (below) listed the guest code touching each; a table of their host pages maps an address to its block.
Each moves whole (`include/dc/decomp/record.h`) into a native array, which `at()` and `home()` reach instead of guest
RAM: its whole host pages, since guest RAM is not page-aligned on the host. The bytes on a partial page at either end of
a region stay in guest RAM, but where a region ends at the next one's start (the .data, the small data, the arena and
the .bss to the sound driver run on end to end): the first takes the host page they share whole, the next starts after
it. In on mode only: the check copies all of RAM around each routine it checks. The port's readers reach them where they
live: its texture hooks (`resolveBinding`, the model's bindings, `CleanUpTextureList`'s record moves) read through
`gameBytes`/`gameCopy`, the renderer's texel hashes gather a range across two blocks there, and the in-game menu reads
through `gameHome` (as raw guest reads, the texture manager's records were taken out 44,000 times in r3).

- **Its users first**: every loader of a block's pointers is decompiled (the save data's, the dungeon status's, the
  menus' and the dungeon's own copies, all gp words now native); then a census with the access watch
  (`DC_WATCH=lo-hi`, `include/dc/decomp/watch.h`) on the references lists the guest code that still touches it,
  decompiled in turn. For the villagers: `CCharacter`'s and `CNPCharacter`'s set-up, step and draw, the town's
  villager move, draw, search and event step, the anime data's set-up, and the texture animation's slots (the port's
  probe hooks on them run the decompiled routines).
- **Nothing reads a stale copy**: a block's host pages are taken away (PAGE_NOACCESS). A touch by anything else (guest
  code, or native code reading guest RAM directly: the libraries' `memcpy`, `memset` and `strcpy`) faults into a
  vectored handler, which puts that block back in its guest pages and lets the access run on. It comes home as soon
  as the decompiled routine's call that took it out returns, else at a decompiled routine's entry in a later frame.
  "[dc:record]" at exit lists, by block, the callees that took it out and every touch.
- **Every access a decompiled routine makes goes through `at()`**: its views, `word()`, and its 128-bit `lq`/`sq`
  (guest.h; the engine's own `load128`/`store128` read flat guest RAM, which would take a block out).
- **The port's own reads** of the game's memory (`runtime/dc_native.cpp`: `rd32`, `rdf`, `rd64`, `wr64` and the
  texture records' names, `gameBytes`) reach a block's native home too, and its hooks that run a routine's original
  (the texture animation, the fire, the texture list's clean-up, the HUD's, the probes') run the decompiled routine
  once it is bound (`originalOf`); the routines it only calls (the cheats' item and weapon lookups, `portRoutine`)
  stay bound and run decompiled too.
- **The engine's `memcpy`, `memset`, `strcpy`, `strcmp` and `strlen`** called by a decompiled routine on a native
  block do not take it out: the work is done through `at()` (`strcmp` with the engine's -1, 0 or 1), then the library
  runs on none (`memcpy` and `memset` with 0 bytes, the string functions on an empty string in guest RAM: one the call
  reached, else the zero word of the game's text at 0x100000), its arguments put back and v0 set to its result (the
  engine charges no time by length). "[dc:record] natively" counts them. Guest code's calls still take the block out.
  The game's own string routines that the engine's library does not take (`memcmp`, `memmove`, `strcasecmp`,
  `strcat`, `strncmp`, `strncpy`) are BozoEngine's shared routines ("Shared library routines"), which read through
  `g_nativeAt` too.
- **Save states** keep the blocks in the RAM section: the engine writes and reads RAM through the resolver
  (`GuestMemory::visit`, a host page at a time), so saving or loading takes no block out.
- DC_RECORD=0 keeps them in guest RAM.

## Next

- More coverage. The 81 scenarios reach every dungeon (with battles, deeper floors' monsters too), every town, three
  chapters, the georama, the world map, every screen of the town's menu, a save to the memory card, its load from the
  title and a new game's start; the dungeon's menu and map, five shops, fishing (a fish caught too), a house, the
  georama's edit menu, the opening, the town menu's random walks, the title's attract scenes, the treasure boxes (a big one too), three
  bosses, the Gallery of Time's last floor's scenes and talks with villagers; `thunder`, `edevent`, `worldcoord`,
  `texture` and `partscursor` only as far as the scenarios happen to reach them.
  What none reaches, `tools/audit.py` reads statically.
- Every routine is decompiled (3,943: each of the main ELF's functions whose code runs, and 239 of the overlays');
  what is left out is the library functions the engine answers itself (by name, at the recompiler's external table's
  addresses: `FreeHost::setUp`) and 8 alternate entries. 110 of them are `DC_REPLACED`.
- The game's state is native: 1,344 fields (4,621 bytes) in the native world, every other byte of its .data and .bss in the native
  blocks. What stays in guest RAM is the sound driver's buffers (which the engine's services read and write
  there every frame), the stacks, the heap, the code, and the bytes on the partial host pages at the ends of the
  regions; nothing takes a block out in a normal run.
- Every object a routine reaches at a fixed address is named: a typed record of the native world, or a typed view
  (records.h: 498 objects), and no fixed-address access is left. The classes' methods name the members they reach
  through `this`, every routine those it reaches through its typed arguments, the world's 30 pointers and what the
  getters return (`tools/memflow.py`), and by hand the rest: the stack frames' locals (286 frame views: the tables
  copied onto the stack, the paths and name lists, the boxes' corners...), the arrays reached through an index, the
  objects a loop walks. 33,372 accesses are named (`DC_FIELD`, `DC_MEMBER`, `DC_ELEMENT`; records.h: 806 types),
  about 84% of the routines' guest memory accesses. What is left raw is the GS and VIF packet builders (`sprite.cpp`,
  `frame.cpp`, `texmanager.cpp`, `syslib.cpp`), the copy loops over blocks no view splits (`CCharacter::operator=`,
  `CSHOT_EFFECT::Entry`, `SetupViewMonstor`), the strings, message codes and `int *`/`float *` out-parameters a
  routine walks, the 2-D tables and the scalars a routine reaches through an index (the option rows, the language
  rows' alphas). Every use is checked by `tools/audit.py` against its original.
