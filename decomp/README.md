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
   Never two live copies. Not started: it needs every reader and writer of the state ported first, and BozoEngine's
   optional state sections (so older save states still load).

## Layout

| Path | What |
|---|---|
| `include/dc/decomp/guest.h` | Guest memory and pointers (`at`, `Ptr<T>`, `Vec4`) and the calling convention (`Call`). |
| `include/dc/decomp/routine.h` | `DC_ROUTINE(address, symbol, kind) { ... }`: a decompiled routine and its binding. |
| `core/install.cpp` | Binds every routine at start-up; the `DC_DECOMP` modes and the differential check. |
| `src/*.h`, `src/*.cpp` | The game's classes (views) and routines, one file per class or subsystem. |
| `tools/ref.sh`, `tools/ramhash.py` | The deterministic reference run and its RAM hashes and diffs. |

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
  the routine's real work, with a comment saying where they come from. VU0's registers and flags are free (no spill of
  them seen; the game clears VU0's sticky flags before it reads them). The dead stack under sp is not reproduced.
- PS2 floats are not IEEE: arithmetic must go through `ps2float.h` (BozoEngine's `bozo::ps2f`), never the host's float
  unit: the FPU's add and sub truncate, VU0's (`ps2::vu`) round to nearest. Plain copies of float values are fine.
- EE time: a leaf (`Kind::leaf`) charges none. A routine that calls others (`Kind::calls`) charges what the original
  charges at each of its calls (`call.charge(n)`, n from the original's `bozo::checkpoint(..., n, ...)` there: 8 at a
  plain call), in the same order, whether it calls a decompiled routine as C++ or guest code through `GuestCall`.
  `GuestCall` runs guest code to its return on a copy of the context, where it takes no event and makes no stop
  (BozoEngine kernel.md section 3b, guest code under an override); the events due wait for the thread's next
  checkpoint, as they do when the original routine is bound. A routine that may block (waits on a semaphore, a
  thread, the DMA) cannot be one of ours.

## Verifying

Three checks, all needed before a routine counts as done:

1. **Binding alone changes nothing.** `DC_DECOMP=off` binds every routine but calls the recompiled original (a
   `Kind::calls` one on a copy of the context, as `GuestCall` does): the reference hashes must be the baseline's, bit
   for bit.
2. **Per call, differential.** `DC_DECOMP=check`: at the first 64 calls of each routine and every 256th after
   (`DC_DECOMP_EVERY=1`: every call), the state (RAM, scratchpad, registers) is kept, the decompiled routine runs, the
   state is put back and the recompiled original runs (the decompiled routines it calls run their originals too), and
   the two outcomes are compared: all of memory except the dead stack under the caller's sp, every GPR (128 bits) and
   FPR, HI/LO, FCR31, the return address, and the EE time charged (cycles and checkpoints). VU0's state is counted
   apart. The run goes on from the original's outcome. At exit it prints each routine's calls, checks and failures;
   mismatches are printed as they happen (40, or `DC_DECOMP_REPORTS=n`).
3. **The whole run.** With the routines on (the default), the reference's RAM must be the baseline's, bit for bit;
   `ramhash.py a.bin b.bin` lists the ranges that differ. To find which routine moves it: `DC_DECOMP_ONLY=a,b` (symbol
   parts or 0x addresses) keeps only those decompiled, `DC_DECOMP_SKIP=a,b` the other way.

The references (local inputs, not in the repo: `build/re/map/dun.state`, its memory cards, `build/tmp/np/walk.pad`),
from the dungeon state walking with a pad script, deterministic:

```
bash decomp/tools/ref.sh <build>/dc-headless.exe r3 54600   # ram 051db307a44527b2 masked 4fdcdb6a4dc90c28
bash decomp/tools/ref.sh <build>/dc-headless.exe r2 54062   # ram 1e64422bdcde0da8 masked f01544cd9cc3651a
DC_DECOMP=check bash decomp/tools/ref.sh <build>/dc-headless.exe r3c 54600   # then grep dc:decomp in its log
```

(the 32 MB RAM build; `build/tmp/np/run.sh` gives the same `ram` hashes from `build/bozo`). A routine the reference
never calls is not verified by it: the check's summary lists the called ones.

## Choosing what to do next

`DC_PROBE(0xADDR, "symbol");` binds a routine without C++ only to count its calls; `DC_DECOMP=check
DC_DECOMP_PROBES=<file>` writes the counts at exit. A probe build is for counting only: binding a routine that calls
others defers the stops it calls for to its return, which moves the deterministic timing (the hashes change). The
first probe run (1,134 routines of at most 0x80 bytes) found 152 called by the r3 reference; the hottest are the
vector and matrix helpers (`VectorMaxMin`, `DistVector`, `MulMatrix`, `ApplyMatrixN`), `CFrame`'s transforms, the
script VM's stack (`CRunScript::push/pop`) and `CTextureManager::GetTexture`.

## Done

74 routines bound: 64 leaves and 10 that call others. "Checked" is the per-call differential check on r3 (54,600
frames, 25,940 checks) and r2, temporaries included, 0 failed; the whole run with them on gives the baseline's RAM, bit
for bit, on both.

| File | Routines | Called by the references (checked, 0 failed) |
|---|---|---|
| `src/vector.cpp` | libvu0 `sceVu0CopyVector`, `sceVu0SubVector`; `DistVector(v)`, `DistVector(a, b)`, `vuabs`; `VectorMax`, `VectorMin`, the three `VectorMaxMin` | all 10 (5.6 million calls per r3 run) |
| `src/camera.cpp` | `CCamera`: `SetPos` (both), `SetNextPos`, `SetNextRef`, `GetDir`, `SetSpeed`, `GetAngleH`, `GetPos`, `GetRef`; `CCameraFollow`: `Get`/`Add` `Angle`, `Distance`, `Height` | all 15 (`SetPos(CFrame *, fff)` inside `SetPos(float *)`) |
| `src/gamepad.cpp` | `AxisCalibration`; `CGamePad`: `GetLX`/`LY`/`RX`/`RY` and their float forms, `On`, `On2`, `Down`, `Down2`, `VibrationEnable` | all 14 (`AxisCalibration` and the int getters only inside the float getters, checked as part of them) |
| `src/object.cpp` | `CObject`: 33 accessors, `Initialize`, `operator=` | 3 (`SetPosition(fff)`, `SetRotation(fff)`, `GetRotation(float *)`); the other 32 are not reached by the dungeon walk: written from the recompiled code, not yet checked |

## Next

- More references: one that reaches object creation (`CObject::Initialize`), the town, the menus; a boot-to-dungeon
  run from no state.
- Then the native state (step 3 above), once a class's every reader and writer is ported.
