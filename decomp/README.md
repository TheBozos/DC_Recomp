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
   Never two live copies. Started with four small globals (below, "Native state"); this branch pins BozoEngine
   0.7.81 for its optional state sections, so older save states still load.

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
- EE time and stops: the thread may stop at any of the original's checkpoints (an event due) and then goes on from
  there in the recompiled original (BozoEngine kernel.md section 3b: code under an override *leaves* at a checkpoint;
  the stop is taken once the override returns). So a decompiled routine has every checkpoint the original has, in the
  same order and with the same cycles (`bozo::checkpoint(..., n, pc)` in the generated code: 8 at a call, 32 at a
  loop's turn back), and at each one the guest state is the original's at that pc: the registers, sp, its stack frame
  (`call.open(size, {saves})` as its prologue, `call.close` as its epilogue), ra at a call (`call.callSite(8, callee,
  site)`), VU0 registers a loop keeps (`ApplyMatrixN`'s matrix). When a checkpoint says the thread leaves
  (`call.checkpoint`/`callSite` true, `call.left()` after a nested routine) the routine returns at once and changes
  nothing more: its C++ state is dropped and the original runs on from the guest state. Guest code is called on the
  thread's context (`call.callGuest(8, callee, site)`), so its own stops are taken as the original's would be (a
  recursive callee's return leaves too). A charge without the stop is not enough: VP2S found one that passed thousands
  of checks and still moved two scenes' RAM (the thread stopped later, at the caller's next checkpoint); in DC the
  routines had deferred 3,000 stops in r3 and 23,000 in the town walk before this rule. A routine of ours whose original
  calls blocking code works the same way (the block leaves in the callee).

## Verifying

Three checks, all needed before a routine counts as done:

1. **Binding alone changes nothing.** `DC_DECOMP=off` binds every routine but calls the recompiled original in
   place: the reference hashes must be the baseline's, bit for bit.
2. **Per call, differential.** `DC_DECOMP=check`: at the first 64 calls of each routine, every 256th after up to
   1,000 checks, then every 65,536th (`DC_DECOMP_EVERY=1`: every call), the state (RAM, scratchpad, registers) is kept, the decompiled routine runs, the
   state is put back and the recompiled original runs (the decompiled routines it calls run their originals too; both
   sides with the cycle limit lifted, the decompiled side's guest calls on copies of the context, so neither stops
   half-way), and
   the two outcomes are compared: all of memory except the dead stack under the caller's sp, every GPR (128 bits) and
   FPR, HI/LO, FCR31, the return address, and the EE time charged (cycles and checkpoints). VU0's state is counted
   apart. The run goes on from the original's outcome. At exit it prints each routine's calls, checks and failures;
   mismatches are printed as they happen (40, or `DC_DECOMP_REPORTS=n`).
3. **The whole run.** With the routines on (the default), the reference's RAM must be the baseline's with the game
   thread's stack and the world's old guest homes masked (`ramhash.py`'s `masked`: 0x1F80000-0x2000000, where the
   dead frames are; "Native state" below), and the world equal to the baseline's guest words (`world.py`). With
   the originals' frames written (above), r3 and r2 give the same `ram` on as off, bit for bit; the town walk differs
   in 124 bytes of dead stack under sp. `ramhash.py a.bin b.bin` lists the ranges
   that differ. To find which routine moves it: `DC_DECOMP_ONLY=a,b` (symbol parts or 0x addresses) keeps only those
   decompiled, `DC_DECOMP_SKIP=a,b` the other way; `DC_DECOMP_TRACE=a,b` prints the first calls' sp and ra.

The references (local inputs, not in the repo: `build/re/map/dun.state`, its memory cards, `build/tmp/np/walk.pad`;
for the town, `build/re/decomp/town.cheat` and `town.pad`), deterministic: r3 and r2 walk the dungeon state with a
pad script; `t` warps from it to Norune with the port's cheat script (`54010 place 0`), walks, talks and opens menus
for 2,900 frames. `decomp/tools/verify.sh <build>/dc-headless.exe [tag]` runs all three, on and in check mode.

| Reference | Frames | `ram` (baseline) | `masked` |
|---|---|---|---|
| r3 | 54,600 | 051db307a44527b2 | 6965e2aaf5fe6181 |
| r2 | 54,062 | 1e64422bdcde0da8 | 181dea7f6d87e3eb |
| t (town) | 57,400 | cff6d1c9c3d67a6f | 7676c66ee851a7c8 |

(the 32 MB RAM build, BozoEngine 0.7.60 and 0.7.81 alike, DC_DECOMP=off; `build/tmp/np/run.sh` gives the same r3/r2 `ram` hashes from `build/bozo`; the town needs
`--cheat-script`, which the headless build now takes too.) A routine the references never call is not verified by
them: the check's summary lists the called ones.

## Choosing what to do next

`DC_PROBE(0xADDR, "symbol");` binds a routine without C++ only to count its calls; `DC_DECOMP=check
DC_DECOMP_PROBES=<file>` writes the counts at exit. A probe build is for counting only. The
first probe run (1,134 routines of at most 0x80 bytes) found 152 called by the r3 reference; the hottest are the
vector and matrix helpers (`VectorMaxMin`, `DistVector`, `MulMatrix`, `ApplyMatrixN`), `CFrame`'s transforms, the
script VM's stack (`CRunScript::push/pop`) and `CTextureManager::GetTexture`. The second (2,035 routines of at most
0x200 bytes, the libraries below 0x121000 left out: some are bound by name to native code) found 270 called by r3
and 868 by the town walk; the ranking is in `build/tmp/decomp/probe-rank.txt` (local).

## Done

146 routines bound: 114 leaves and 32 that call others (11 of them guest code through `callGuest`; two recursive). All but 28 `CObject`
accessors are reached by the references; the check gives 0 failed on all three (r3 27,046 checks, r2 23,242, town
31,219), and the whole runs give the baseline's `masked` RAM.

| File | Routines | Reached |
|---|---|---|
| `src/vector.cpp` (+ `vector.h`, the math as C++) | libvu0: `sceVu0CopyVector`, `CopyVectorXYZ`, `AddVector`, `SubVector`, `ScaleVector`, `ScaleVectorXYZ`, `InterVectorXYZ`, `InnerProduct`, `OuterProduct`, `Normalize`, `ApplyMatrix`, `CopyMatrix`, `UnitMatrix`, `TransposeMatrix`, `InversMatrix`, `TransMatrix`; `MulMatrix`, `ApplyMatrixN`, `DistVector` (both), `vuabs`, `StretchBind2`, `pre_trance_normal`, `trance_normal`, `VectorMax`, `VectorMin`, the three `VectorMaxMin` | all (about 20 million calls per run) |
| `src/camera.cpp` | `CCamera`: `SetPos` (both), `SetNextPos`, `SetNextRef`, `GetDir`, `SetSpeed`, `GetAngleH`, `GetPos`, `GetRef`; `CCameraFollow`: `Get`/`Add` `Angle`, `Distance`, `Height` | all |
| `src/gamepad.cpp` | `AxisCalibration`; `CGamePad`: `GetLX`/`LY`/`RX`/`RY` and their float forms, `On`, `On2`, `Down`, `Down2`, `VibrationEnable` | all (`AxisCalibration` and the int getters checked inside their callers) |
| `src/frame.cpp` | `QuatToMat`; `CFrame`: `SetTransMatrix`, `SetPosition` (both), `SetRotation(fff)`, `GetRotation(f*)`, `SetRotType`, `SetScale` (both), `GetInverseMatrix` and `GetWorldPosition` (`GetLWMatrix` as guest code), `SearchFrame` (recursive); `CFrameAttr::Initialize` | all |
| `src/texture.cpp` | `CTextureManager`: `GetTexture(int)`, `GetTexture(char *, int)`, `GetTextureHandle` (its lookup as guest code) | all |
| `src/runscript.cpp` | `CRunScript`: `check_stack`, `push`, `push_int`, `push_float`, `push_ptr`, `pop`; `GetStackFloat`, `SetStack` | all |
| `src/savedata.cpp` | `CSaveData` `GetDngStatus`, `GetConfigData`, `GetMapFlag`; `EdGetMapFlag` | all but `GetMapFlag` (reached only through `EdGetMapFlag`) |
| `src/editparts.cpp` | `CEditPartsInfo` `GetPartsInfo`, `CheckComplete`; `CheckPartsInfo`; `CEditGround::GetPartsObject`; `GetSprite` | town |
| `src/globals.cpp` | `Get`/`Set` `EscapeDngFlag`, `InteriorOutFlag`; `EdSetKeyMode`, `check_key_mode`; `PlayTimeCountFlag`, `PlayTimeCount`, `CSaveData::AddPlayTime` | all but `GetEscapeDngFlag` |
| `src/strings.cpp` | `StrCmp` (names up to `__`), `search_tree` (recursive, `strcasecmp` as guest code) | all |
| `src/events.cpp` | `CDungeonEventData::CheckSwitch`, `EdCheckTime`, `CHitPointMark::Step`, `MGSetAmbient`, `MGSetPLight` | all |
| `src/trig.cpp`, `src/character.cpp` | `Sinf` (the game's table, `__fixsfsi` as guest code); `CCharacter::GetPosition` | all |
| `src/loading.cpp` | `check_now_loading`, `check_now_loading_vsync_end` | both (47 million calls in the town walk) |
| `src/object.cpp` | `CObject`: 33 accessors, `Initialize`, `operator=` | 7 (`SetPosition(fff)`, `SetRotation(fff)`, `GetRotation(float *)`, `SetScale(fff)`, `Initialize`, `SetVelocity`, `GetVelocity(CVector3 *)`); the other 28 written from the recompiled code, not yet checked |

## Native state

Step 3 moves a piece of state out of guest RAM once no recompiled code reads or writes it. The first candidates are
gp-relative globals: every access to them is in the generated code as `gp + offset` or as an absolute `lui`/`addiu`
pair, so "no recompiled access left" can be checked exactly (a class reached through pointers cannot). Four have left:
`EscapeDngFlag` (was 0x2A2D54), `InteriorOutFlag` (0x2A2D58), the town's key mode (0x2A1F14, `check_key_mode`, 22,000
calls in the town walk) and the play-time switch (0x2A1E94). Their readers and writers are in `src/globals.cpp`.

- **Home**: `dc::decomp::World` (`include/dc/decomp/world.h`), initialised as the ELF initialises the guest words
  (`.sdata`: key mode 0xFFFF, play time on; `.sbss`: 0). One live copy: the guest words are dead.
- **Save states**: the section `dc-world` (BozoEngine 0.7.81's optional sections, registered in `dc_main.cpp` at start-up,
  not by a static initializer). A state saved before it existed loads through `absent`: the world is taken from the guest
  words, which are then zeroed.
- **Original code** (DC_DECOMP=off, DC_DECOMP_SKIP, the check's reference side) still reads and writes the guest words.
  While it runs, the world is in its old guest home: copied there when original code starts under decompiled code, back
  when it ends, and the guest words are put back as they were (`GuestHome`/`NativeHome`, `core/install.cpp`). The check
  compares the world as well as RAM and registers.
- **Verifying**: `tools/ramhash.py` masks the old homes as it masks the stack. `tools/world.py <log> <ram.bin>` compares the
  world printed at exit with a reference run's guest words (one made before the move).
- **Round trip**: a state saved with `dc-world` and loaded again reproduces the run bit for bit (the r3 walk saved at
  frame 54,000, and the town walk at 55,500, each run on to its end both ways; the old `dun.state`, without the
  section, migrates on every reference run). Load a town state without `--cheat-script`: the script replays a warp
  whose frame is already past.
- Lockstep netplay (not on this branch) would name `dc-world` in `hashSections`, as VP2S does for its world.

## Next

- More references: combat, a boot from no state (title, new game), the other towns and dungeons (`place`,
  `dungeon` in the cheat script).
- The probe ranking's next: the remaining `CFrame` methods (`GetWorldPosition`, `SetScale`, `GetRotation`, the
  matrix getters), `CEditPartsInfo`/`CEditGround` (town), `CSaveData` getters, `Sinf`/`Cosf`/`RotMatrixY`,
  `IntersectionPoint_line_poly3`, `Check_Point_Poly3_XYZ`, `CHitPointMark`/`CHitValue`.
- Then the native state (step 3 above), once a class's every reader and writer is ported.
