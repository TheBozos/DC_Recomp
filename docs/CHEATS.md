# Cheats and in-game options

Open the game's main menu, choose **Options**, then **Cheats**. The entry page also offers
**Game Options** (the original settings), **Graphics**, **Travel** (below) and **Quit Game**. Circle goes back; Circle on the entry page
closes Options through the original fade/exit lifecycle. Quit Game defaults to Cancel and requires
an explicit confirmation. It uses normal application shutdown and does not autosave.

The same cheat controls remain available in **F2 → Cheats**. Both interfaces share session settings.

**Graphics** sets the window from the controller: **Display** (windowed, fullscreen or borderless),
**Resolution** (the window's or full-screen size; borderless uses the monitor's), **Render scale** (50% to 200% of
the window's resolution for the 3D) and **Frame rate** (60 fps, or the monitor's refresh with the frames between the
game's interpolated), **Widescreen** (16:9: more of the scene at the sides, the HUD at the screen's edges, menus and
pictures centred), **Anti-aliasing** (off, 2x, 4x or 8x) and **Texture smoothing** (off, trilinear, 2x to 16x
anisotropic). Left/Right changes a row; **Apply and save** applies the choices at once and writes them to
`video.ini`, the same file as the launcher's Settings and **F2 → Video**. Nothing is stored in the game's save.

| Control | Effect and limits |
|---|---|
| Infinite health | Keeps all party HP full and cancels queued loss |
| Weapon durability | Refills equipped WHP; prevents wear, breakage and auto-repair powder consumption |
| Infinite thirst | Refills party thirst, cancels queued depletion and resets dehydration damage timers |
| Combo stamina | Holds the bottom-left dungeon attack/combo gauge at 100 and clears exhaustion; does not grant Stamina Drink/Dran's Feather effects |
| Equipped weapon ATK | One edit to the active character's equipped weapon, 0–999 |
| Weapon ABS multiplier | 1–16× positive combat ABS rewards, after original bonus modifiers; retains the normal maximum and full-ABS notification |
| Gilda | One edit, 0–65,535, matching the game's unsigned money field |
| Consumable quantity | One edit to an existing active HUD slot, 1–99, further limited by available bag capacity |
| Movement speed | 50–200% horizontal player displacement before collision; leaves gravity unchanged |
| Freeze time of day | Holds one shared time input for outdoor sky and lighting; game/story timers and menu fades continue |
| Inventory size | One edit, 1–100 slots; refuses shrinkage that would hide an occupied entry or exceed capacity with active quantities |
| Level up equipped weapon | Fills the equipped weapon's ABS to the game's own threshold; choose **Level up** in the weapon menu as usual. Refused for default weapons, the Serpent Sword and level 99 |
| Reveal floor map | Marks every floor cell of the current dungeon floor explored, on arrival and when switched on; unopened chests, Atla and trap circles show too |
| Fish always bite | A fish near the bait never leaves it, and a hooked fish stays hooked until you reel in; fish kinds, sizes and points are unchanged |
| Spawn item / Spawn count / Give item | Gives up to 10 of a bag item, attachment or weapon through the game's own give-item routine, while there is room. Event, key and story items, default and story weapons are not offered |
| Fast-forward always on | Runs the game at the **Video** tab's fast-forward speed (2×–10× or unlimited, 3× by default). To fast-forward only while a button is held, use the engine's **Fast forward** binding (**`** or a gamepad's **touchpad** by default, rebindable in the **Controls** tab), at the same speed; the two never stack. Sound is muted while fast |
| Damage multiplier | 1–16× damage you deal to monsters, capped at the monster's remaining HP; immunities stay |
| One-hit kills | Any hit that deals damage defeats the monster; immunities stay |
| No damage taken | Monster attacks never land: no damage, knock-down, status or theft. Poison already active, traps and thirst still apply |
| Key finder | The monster carrying the current floor's key blinks as a gold square on the dungeon map |

On the in-game list, Up/Down selects and scrolls through all 27 rows. Cross toggles on/off rows;
Left/Right sets them off/on. ATK, quantities and capacity use Left/Right ±1, L1/R1 ±10, L2/R2 ±100.
Gilda uses ±1/100/1000; movement uses ±5%. Select the active slot (1–3, left to right on the HUD)
before changing its quantity. Empty slots cannot create items. The row hint describes each control.

Select the corresponding **Apply** row for ATK, Gilda, quantity or inventory size. Edits are queued
for the game thread and applied when Options closes or gameplay resumes. Increasing inventory size
may allow a larger quantity afterward; close and reopen Options to refresh the displayed limit.
Quantity requests retain the expected item ID, so changing the selected item before application
cannot silently edit a different item. Resizing never deletes or moves items.

Toggles start off, ABS and damage start at 1×, movement at 100% on each launch. These settings are not
stored in saves. Restored resources and one-time inventory edits **are** included if the game saves
afterward. Disabling a resource cheat restores normal depletion from its current value.

## Travel

**Options → Travel** in the game (or **F2 → Travel**) moves you anywhere and fast-forwards the story. Each request
waits until you walk freely in a town, an interior or a dungeon, back floors included (not in a menu or a conversation), then goes
through the game's own fade and loading, so you arrive as the game would bring you there.

| Control | Effect and limits |
|---|---|
| Town or area / Warp to the town | Every town and area the disc has a map for (52), at its default entrance |
| Dungeon / Floor / Warp to the floor | Any floor of the seven dungeons (Demon Shaft included). The last floor is the boss's: its door and its fight are set up by the game as on a normal arrival. A warped-to floor counts as reached on the dungeon's entrance menu. A dungeon's story floors need the allies of its chapter (the Wise Owl Forest two, the Shipwreck three, ... the Gallery of Time six; Divine Beast Cave from floor 11 two; the Demon Shaft none): ahead of the story the warp says which chapter to advance to first |
| Next monster | In a dungeon: next to the next live monster of the floor, in turn |
| Unlock georama parts | Every building, villager and element of every town, as if every Atla had been opened (through the game's own Atla routines; elements already owned are not given twice). The dungeons' Atla are then empty. The Sun Sphere stays the Coliseum's |
| Open the world map | Every town and dungeon on the world map, and the World Map item |
| Story chapter / Advance the story | The story state a playthrough has when that chapter begins: the chapter counter, the allies and their weapons, the dungeons before it cleared, the places visited, the story flags the transition scenes set. It never moves the story back |

The story chapters are 1 Norune, 2 Matataki and Wise Owl Forest, 3 Queens and the Shipwreck, 4 Muska Lacka and
the Sun & Moon Temple, 5 Yellow Drops and the Moon Sea, 6 Dark Heaven Castle and the Gallery of Time, and 7 the
post-game (the game counts as cleared: the Demon Shaft opens). **Save first:** advancing the story is meant for
testing; key items handed out in the middle of a chapter and the georama house events of skipped chapters are not
all recreated, and an advanced save is not the same as a played one.

### Scripted runs

`--cheat-script FILE` drives the same requests by frame, for hidden test runs. Each line is
`<frame> <command> [arguments]` (`#` starts a comment); commands run in order, each once the game is idle:

| Command | Effect |
|---|---|
| `place <map>` | Warp to a town or area by map number (Norune 0, Matataki 1, Queens 2, Muska Lacka 3, Brownboo 14, Yellow Drops 23, Dark Heaven Castle 40, ...) |
| `dungeon <dungeon> <floor>` | Warp to a dungeon (0 Divine Beast Cave ... 6 Demon Shaft) and floor (1-based) |
| `monster`, `georama`, `world`, `chapter <1-7>` | As the Travel rows |
| `flag <n> <0/1>`, `intflag <n> <value>` | A story flag or counter, through the game's own setter |
| `cheat <name> <0/1>` | `health`, `durability`, `thirst`, `stamina`, `time`, `fast`, `fishing`, `map`, `onehit`, `nodamage`, `key` |
| `edit <what> [value] [count]` | The Cheats page's numbers and one-shot edits: `abs`, `damage` (1-16), `move` (50-200), `gilda`, `bag`, `atk`, `levelup`, `spawn <id> [count]`, `qty <slot> <quantity>`; the one-shot edits apply at the party's next step, as when Options closes |
| `talk <0/1>` | Cross tapped every 16 frames while a conversation or an event waits, so a run reads through the story |
| `wait <frames>` | The next command that many frames later |
| `party <1-6>` | The allies up to that many, as their join scenes give them (the party size, each ally's weapon, its default weapon selected) |
| `item <n> [count]` | A story or bag item by the scripts' item number, through the game's own give-item routine |
| `slot <0-2> <item>` | In a dungeon: that active item slot (the HUD's three, top middle) holds the item, its icon shows once the item menu is next left (tests) |
| `status16 <offset> <value>` | In a dungeon: a half-word of the dungeon's status (`6` Toan's maximum health, `18` his health), for tests of the HUD |
| `event <n>` | In a dungeon: start that dungeon event as the game's triggers do (500: the boss's start in Divine Beast Cave, Wise Owl Forest and the Moon Sea; 403: King's Curse's) |
| `kill` | In a dungeon: defeat every live monster of the floor, bosses included, through the game's own poison tick (its countdown at 1, its strength past the HP): the death, the kill count and a boss's defeat scene follow as from a blow. Waits up to two minutes for free play with a live monster |
| `until intflag <n> <value>`, `until flag <n>` | Wait (up to 20 minutes) for the story to set that counter or flag |
| `press <buttons> <frames>` | Buttons held on top of the controller (`cross`, `circle`, `square`, `triangle`, `l1`, `r1`, `l2`, `r2`, `up`, `down`, `left`, `right`, `start`, `select`, joined with `+`) |
| `townevent <n>` | In a town or area's free walk: run that map's own event, as its triggers do (the game's `RunEvent`) |
| `where`, `peek` | The game's state in the log (`[dc:warp]`): mode, map, dungeon, floor, chapter, party, the game-cleared mark, the Demon Shaft's visits, deepest floors; in a dungeon also the active character and each monster's HP. `where` in turn, `peek` at once |

[`docs/playthrough.cheat`](playthrough.cheat) is a whole story in one script: from an early Norune save, each
chapter's allies join, each boss is fought (its trigger, then `kill`) and each defeat scene sets the story, from
Dran to the Dark Genie and the ending. Run it with `--hidden --cheat-script docs/playthrough.cheat` on a card whose
save is loaded by the `--pad-script` that reaches Norune's free walk (or start the script's frames later).

## Implementation and bounded validation

Only the game thread writes player state. The native UI publishes atomic settings and queues edits.
Original resource boundaries handle health/thirst/WHP before death or breakage checks. Stamina requires
the DUN call site and an identity-matched dungeon module. Player snapshots resolve the save's embedded
status in town as well as the dungeon, and avoid weapon-menu preview copies.

The ABS hook is an inline native boundary in the monster's positive reward branch, after bonus
modifiers and after the reverse-ABS branch. It scales the reward before the original addition/cap;
it does not lower the level-up threshold or multiply reverse-ABS penalties. Movement changes only
identified player MoveCheck callers in town and the active DUN module; collision still runs.
The time hold wraps sky and lighting inputs rather than stopping a global clock.

The controller page owns a converted copy of the common game font, with transparent glyph gutters,
and draws native UI geometry. It extends no guest menu arrays and allocates no guest text buffers.
The original Options load/fade/exit handlers and original settings remain available. Only the outer
Options help draw is suppressed on custom pages to avoid overlapping their footer.

`dc_native_cheats` checks disabled CPU/player-state equivalence against real compiled resource
routines, death/break prevention, preview isolation, six-character weapon selection, one-shot edit
bounds and unchanged neighboring bytes. New cases execute the compiled monster reward tail with
normal/multiplied/capped ABS and a reverse-ABS penalty; check bag occupancy, safe resizing and stale
item requests; and observe the inputs reaching collision and both lighting renderers.
`dc_native_ingame_cheats` exercises controller navigation, scrolling, every cheat, original Options
transitions and the quit confirmation's default/cancel/one-shot behaviour. Native-window captures
check layout and original settings access. Full retail combat and all movement/lighting situations
remain part of manual gameplay testing.

### Level-up, map, fishing, spawner, fast-forward, combat and key finder

Hook points, all in the main program (the DUN overlay is reached through the main routines it calls, with
return-address checks and the identity-matched DUN module):

- **Level-up**: a one-shot edit at the player's status tick. ABS (`WEAPON_HAVE+0x14`) is set to the compiled
  `GetWeaponMaxExp` (0x232080) result; the weapon menu's own flow then applies stat gains, attachment absorption,
  synthsphere counting, `level+1` and the ABS reset. A kill at full ABS never levels a weapon in the original either.
- **Map**: `FlushCheckMask` (0x1C3C00, after the floor build clears it) and `checkMask` (0x1C39C0, walking updates)
  write the 20×20 explored grid (`CDungeonMap+0x8710`) and room flags for cells that have floor, on the two DUN map
  objects only (0x1DC4BE0, 0x1DD56F0); column 19, which no floor reaches, is left alone. The grid is not saved.
- **Fishing**: `rand_check` (0x240050) gets probability 0 for the LeaveFood/LeaveHook rolls only, still drawing its
  `rand()`; `CFish::Step` (0x240480) holds a hooked fish's timer (state 8, `+0x58`) at 1. DC1 has no line break.
- **Spawner**: the compiled `CheckItemGet` (0x1BDD40), `CheckWeaponRot` (0x1BDF90) and `GetItem` (0x1BE060) run on a
  copy of the hook's context with a sentinel return. Names come from the resident system messages (`SystemMes`,
  key = number + 100; a weapon's number from `ComItemInfo`, indexed id − 0x51). The allow-list excludes the 53
  event-flagged bag items (every floor gate key among them), unused IDs, the Synthsphere and default/story weapons.
- **Fast-forward**: always on raises the frame pacer's cap to the Video tab's speed (the game's clock advances per
  frame); while the engine's hold is active (`FramePacer::speedPercent`) the cap stays normal and the pacer applies
  that speed itself, so they never stack. Audio is not queued while fast. `PS2X_FRAME_CAP=0` runs are left unlimited.
- **Damage dealt**: an instruction hook at 0x1DC3F4 (`subu v0,v0,s4` in `CMonstorUnit::CheckDmg`, a native site)
  scales the final damage before the original subtraction. Every player attack reaches monster HP there.
- **Damage taken**: `CheckHitUser` (0x1B5920) answers "no hit" (-1) to DUN `BtCheckDamageProc` (return 0x1DBB0E0).
- **Key finder**: after `CMonstorUnit::DrawMapSymbol` (0x1D7AA0, from DUN `MainDraw`), the live monster holding a
  gate key (`unit+i*400+0x1E470`; the floor's own key, `NowDngMap+0x464`, first) is located through its own virtual
  `GetPosition` and marked with the port's native `set2DSpriteC4` rectangle at the map's transform. No packet is built.

`dc_native_cheat_extras` checks each hook's decisions against recording stubs. A scripted dungeon run checked the
page, map reveal, the key marker, level-up (Dagger ABS 27 → 32), spawning (two Fire), fast-forward (60 → 180 frames
per second at 300%) and full HP with no damage taken. `DC_PROBE_CHEATS=1` logs applied level-ups and spawns.
Fishing and the damage multiplier still need play-testing in a fishing spot and in combat.
