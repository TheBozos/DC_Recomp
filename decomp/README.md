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
  the routine's real work, with a comment saying where they come from. VU0's registers are not compared by the check
  but are not all dead: `pre_trance_normal` loads a matrix into vf10-vf13 that `trance_normal` reads in later calls,
  and a VU0 register stored whole after a partial write carries its stale fields to memory (`trance_normal`'s normal
  gets vf22's old w). Read and leave those with `Call::readVf`/`leaveVf`; the RAM hash catches a miss. VU0's flags
  are free (the game clears the sticky ones before it reads them). The dead stack under sp is not reproduced.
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
2. **Per call, differential.** `DC_DECOMP=check`: at the first 64 calls of each routine, every 256th after up to
   1,000 checks, then every 65,536th (`DC_DECOMP_EVERY=1`: every call), the state (RAM, scratchpad, registers) is kept, the decompiled routine runs, the
   state is put back and the recompiled original runs (the decompiled routines it calls run their originals too), and
   the two outcomes are compared: all of memory except the dead stack under the caller's sp, every GPR (128 bits) and
   FPR, HI/LO, FCR31, the return address, and the EE time charged (cycles and checkpoints). VU0's state is counted
   apart. The run goes on from the original's outcome. At exit it prints each routine's calls, checks and failures;
   mismatches are printed as they happen (40, or `DC_DECOMP_REPORTS=n`).
3. **The whole run.** With the routines on (the default), the reference's RAM must be the baseline's with the game
   thread's stack masked (`ramhash.py`'s `masked`: 0x1F80000-0x2000000, where its dead frames are), and bit for bit
   (`ram`) as long as no routine calls guest code: one that does (through `GuestCall`) does not write the original's
   own frame (its saved ra, s0...), which only leaves dead words under sp. `ramhash.py a.bin b.bin` lists the ranges
   that differ. To find which routine moves it: `DC_DECOMP_ONLY=a,b` (symbol parts or 0x addresses) keeps only those
   decompiled, `DC_DECOMP_SKIP=a,b` the other way; `DC_DECOMP_TRACE=a,b` prints the first calls' sp and ra.

The references (local inputs, not in the repo: `build/re/map/dun.state`, its memory cards, `build/tmp/np/walk.pad`;
for the town, `build/re/decomp/town.cheat` and `town.pad`), deterministic: r3 and r2 walk the dungeon state with a
pad script; `t` warps from it to Norune with the port's cheat script (`54010 place 0`), walks, talks and opens menus
for 2,900 frames. `decomp/tools/verify.sh <build>/dc-headless.exe [tag]` runs all three, on and in check mode.

| Reference | Frames | `ram` (baseline) | `masked` |
|---|---|---|---|
| r3 | 54,600 | 051db307a44527b2 | 1a319f23ab4f7468 |
| r2 | 54,062 | 1e64422bdcde0da8 | 9d464a12d889b613 |
| t (town) | 57,400 | cff6d1c9c3d67a6f | 0ec0831c356293b2 |

(the 32 MB RAM build; `build/tmp/np/run.sh` gives the same r3/r2 `ram` hashes from `build/bozo`; the town needs
`--cheat-script`, which the headless build now takes too.) A routine the references never call is not verified by
them: the check's summary lists the called ones.

## Choosing what to do next

`DC_PROBE(0xADDR, "symbol");` binds a routine without C++ only to count its calls; `DC_DECOMP=check
DC_DECOMP_PROBES=<file>` writes the counts at exit. A probe build is for counting only: binding a routine that calls
others defers the stops it calls for to its return, which moves the deterministic timing (the hashes change). The
first probe run (1,134 routines of at most 0x80 bytes) found 152 called by the r3 reference; the hottest are the
vector and matrix helpers (`VectorMaxMin`, `DistVector`, `MulMatrix`, `ApplyMatrixN`), `CFrame`'s transforms, the
script VM's stack (`CRunScript::push/pop`) and `CTextureManager::GetTexture`. The second (2,035 routines of at most
0x200 bytes, the libraries below 0x121000 left out: some are bound by name to native code) found 270 called by r3
and 868 by the town walk; the ranking is in `build/tmp/decomp/probe-rank.txt` (local).

## Done

135 routines bound: 109 leaves and 26 that call others (9 of them guest code through `GuestCall`). All but 28 `CObject`
accessors are reached by the references; the check gives 0 failed on all three (r3 27,046 checks, r2 23,242, town
31,219), and the whole runs give the baseline's `masked` RAM.

| File | Routines | Reached |
|---|---|---|
| `src/vector.cpp` (+ `vector.h`, the math as C++) | libvu0: `sceVu0CopyVector`, `CopyVectorXYZ`, `AddVector`, `SubVector`, `ScaleVector`, `ScaleVectorXYZ`, `InterVectorXYZ`, `InnerProduct`, `OuterProduct`, `Normalize`, `ApplyMatrix`, `CopyMatrix`, `UnitMatrix`, `TransposeMatrix`, `InversMatrix`, `TransMatrix`; `MulMatrix`, `ApplyMatrixN`, `DistVector` (both), `vuabs`, `StretchBind2`, `pre_trance_normal`, `trance_normal`, `VectorMax`, `VectorMin`, the three `VectorMaxMin` | all (about 20 million calls per run) |
| `src/camera.cpp` | `CCamera`: `SetPos` (both), `SetNextPos`, `SetNextRef`, `GetDir`, `SetSpeed`, `GetAngleH`, `GetPos`, `GetRef`; `CCameraFollow`: `Get`/`Add` `Angle`, `Distance`, `Height` | all |
| `src/gamepad.cpp` | `AxisCalibration`; `CGamePad`: `GetLX`/`LY`/`RX`/`RY` and their float forms, `On`, `On2`, `Down`, `Down2`, `VibrationEnable` | all (`AxisCalibration` and the int getters checked inside their callers) |
| `src/frame.cpp` | `QuatToMat`; `CFrame`: `SetTransMatrix`, `SetPosition` (both), `SetRotation(fff)`, `GetRotation(f*)`, `SetRotType`, `SetScale` (both), `GetInverseMatrix` and `GetWorldPosition` (`GetLWMatrix` as guest code) | all |
| `src/texture.cpp` | `CTextureManager`: `GetTexture(int)`, `GetTexture(char *, int)`, `GetTextureHandle` (its lookup as guest code) | all |
| `src/runscript.cpp` | `CRunScript`: `check_stack`, `push`, `push_int`, `push_float`, `push_ptr`, `pop`; `GetStackFloat`, `SetStack` | all |
| `src/savedata.cpp` | `CSaveData` `GetDngStatus`, `GetConfigData`, `GetMapFlag`; `EdGetMapFlag` | all but `GetMapFlag` (reached only through `EdGetMapFlag`) |
| `src/editparts.cpp` | `CEditPartsInfo` `GetPartsInfo`, `CheckComplete`; `CheckPartsInfo`; `CEditGround::GetPartsObject`; `GetSprite` | town |
| `src/globals.cpp` | `Get`/`Set` `EscapeDngFlag`, `InteriorOutFlag`; `EdSetKeyMode`, `check_key_mode`; `PlayTimeCountFlag`, `PlayTimeCount`, `CSaveData::AddPlayTime` | all but `GetEscapeDngFlag` |
| `src/loading.cpp` | `check_now_loading`, `check_now_loading_vsync_end` | both (47 million calls in the town walk) |
| `src/object.cpp` | `CObject`: 33 accessors, `Initialize`, `operator=` | 7 (`SetPosition(fff)`, `SetRotation(fff)`, `GetRotation(float *)`, `SetScale(fff)`, `Initialize`, `SetVelocity`, `GetVelocity(CVector3 *)`); the other 28 written from the recompiled code, not yet checked |

## Native state

Step 3 moves a piece of state out of guest RAM once no recompiled code reads or writes it. The first candidates are
gp-relative globals: every access to them is in the generated code as `gp + offset` or as an absolute `lui`/`addiu`
pair, so "no recompiled access left" can be checked exactly (a class reached through pointers cannot). `src/globals.cpp`
has every reader and writer of four of them decompiled and checked: `EscapeDngFlag` (0x2A2D54), `InteriorOutFlag`
(0x2A2D58), the town's key mode (0x2A1F14, `check_key_mode`, 22,000 calls in the town walk) and the play-time switch
(0x2A1E94). They still live at their guest addresses: a native home needs a save-state section, and a new section in
BozoEngine 0.7.60 (main's pin) makes every older DC save state fail to load. BozoEngine 0.7.81 has optional sections
(VP2S's PR #368: `Section::absent` migrates the value from RAM when an old state has no section). Next: on 0.7.81, a
`dc-world` section holding them, registered explicitly at start-up, the guest words no longer written.

## Next

- More references: combat, a boot from no state (title, new game), the other towns and dungeons (`place`,
  `dungeon` in the cheat script).
- The probe ranking's next: the remaining `CFrame` methods (`GetWorldPosition`, `SetScale`, `GetRotation`, the
  matrix getters), `CEditPartsInfo`/`CEditGround` (town), `CSaveData` getters, `Sinf`/`Cosf`/`RotMatrixY`,
  `IntersectionPoint_line_poly3`, `Check_Point_Poly3_XYZ`, `CHitPointMark`/`CHitValue`.
- Then the native state (step 3 above), once a class's every reader and writer is ported.
