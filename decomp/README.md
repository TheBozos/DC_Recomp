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
- Do exactly what the original does to memory and to the registers a caller can see: v0/v1 or f0, and nothing else
  that survives a call. Temporaries are free. The dead stack under sp is not reproduced.
- PS2 floats are not IEEE: arithmetic must go through `bozo::ps2f` (BozoEngine `ops_fpu.h`), never the host's float
  unit. Plain copies of float values are fine.
- EE time: a leaf charges none. A routine that calls others must charge what the original charges at each call
  (`bozo::checkpoint`) or the deterministic timing moves; not needed yet (`Kind::leaf` only so far).

## Verifying

Three checks, all needed before a routine counts as done:

1. **Binding alone changes nothing.** `DC_DECOMP=off` binds every routine but calls the recompiled original: the
   reference hashes must be the baseline's, bit for bit (the externals' call path charges the same EE time).
2. **Per call, differential.** `DC_DECOMP=check`: at the first 64 calls of each routine and every 256th after, the
   state (RAM, scratchpad, registers) is kept, the decompiled routine runs, the state is put back and the recompiled
   original runs, and the two outcomes are compared: all of memory except the dead stack under the caller's sp, the
   registers a caller may read (v0, v1, s0-s7, gp, sp, fp, ra in full 128 bits; f0, f20-f31), the return address,
   and the EE time charged (cycles and checkpoints). The run goes on from the original's outcome. At exit it prints
   each routine's calls, checks and failures; every mismatch is printed as it happens.
3. **The whole run.** With the routines on (the default), the reference's RAM must match the baseline's, the main
   stack masked (`ramhash.py`'s `masked`); `ramhash.py a.bin b.bin` lists the ranges that differ.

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

58 routines bound, all leaves. "Checked" is the per-call differential check on r3 (54,600 frames) and r2; the whole
run with them on gives the baseline's RAM, bit for bit (not only masked), on both.

| File | Routines | Called by the references (checked, 0 failed) |
|---|---|---|
| `src/vector.cpp` | `VectorMax`, `VectorMin`, the three `VectorMaxMin` | all 5 (1.6 million calls per r3 run) |
| `src/camera.cpp` | `CCamera`: `SetPos`, `SetNextPos`, `SetNextRef`, `GetDir`, `SetSpeed`, `GetAngleH`; `CCameraFollow`: `Get`/`Add` `Angle`, `Distance`, `Height` | all 12 |
| `src/gamepad.cpp` | `AxisCalibration`; `CGamePad`: `On`, `On2`, `Down`, `Down2`, `VibrationEnable` | all 6 |
| `src/object.cpp` | `CObject`: 33 accessors, `Initialize`, `operator=` | 3 (`SetPosition(fff)`, `SetRotation(fff)`, `GetRotation(float *)`); the other 32 are not reached by the dungeon walk: written from the recompiled code, not yet checked |

## Next

- Routines that call others: their calls must go through the runtime as the generated code's do (the checkpoint's
  EE time, an event taken at it, the stop it may call for). A stop inside a decompiled routine resumes in the
  recompiled original's labels, so a non-leaf routine needs either to never stop (calls in place, as a port override
  already runs guest code) or its own resume points. To settle before the hot non-leaf helpers (`DistVector(a, b)`,
  `CObject::GetDistance`, `CGamePad::GetLX`...).
- More references: one that reaches object creation (`CObject::Initialize`), the town, the menus; a boot-to-dungeon
  run from no state.
- Then the native state (step 3 above), once a class's every reader and writer is ported.
