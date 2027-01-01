# Changelog

## [0.12.0] - 2027-01-01

### Added
- **Dungeon controls** (F2): each thing you do in a dungeon has a button of its own: attack, block, lock on, next target,
  use item, interact (chests, doors), change character, the battle menu, the camera's turns and the first-person view.
  Attack with Square and keep Cross for chests, for instance. Menus, messages and towns keep the game's buttons, and
  nothing changes until you change it. Online, each player has their own.
- **Pixelated textures** (F2, Video): the 3D's textures unfiltered, as on a PS1. Light effects and the 2D stay as they are.
- The settings window can be moved and resized, and save states can be deleted from it.

### Changed
- BozoEngine 0.7.100 -> 0.7.131. Among its changes: the scenery no longer flickers at more than the game's own frame rate,
  the sound recovers faster after a long frame, and joining an online session works while a movie plays.
- Online co-op: everyone in a session needs 0.12.0.

### Save states
- States made with 0.8.6 to 0.11.0 load in this version.

## [0.11.0] - 2026-12-30

### Added
- **An AppImage for the Steam Deck** and other Linux systems, `DC_Recomp-<version>-x86_64.AppImage`: the Linux version
  with the compiler and everything else the build needs inside, so nothing has to be installed. It unpacks beside
  itself once, then opens the launcher; with `--play` it starts the game, for Steam's Gaming Mode. RecompLauncher can set
  the game up from it too. Not yet tried on a real Steam Deck. After an AppImage of VP2S by SylphiaWindy.

### Changed
- On SteamOS, the plain Linux archive says to use the AppImage instead of naming packages that cannot be installed there.
- Online co-op: everyone in a session needs 0.11.0.

### Save states
- States made with 0.8.6 to 0.10.2 load in this version.

## [0.10.2] - 2026-12-30

### Fixed
- **F2 → Cheats → Spawn item**: opening the list of items no longer stops the game. The fault was there since 0.8.5, the
  settings window's new look.

### Save states
- States made with 0.8.6 to 0.10.1 load in this version.

## [0.10.1] - 2026-12-28

### Fixed
- The game no longer stops when a dungeon asks for an item to use, such as the key of a locked door. The fault was new
  in 0.10.0.

### Save states
- States made with 0.8.6 to 0.10.0 load in this version.

## [0.10.0] - 2026-12-27

### Added
- **Online co-op, experimental** (**F2 → Online co-op**): two to four players in the dungeons together, each on their own
  PC. One hosts and gives the others an invite code; nothing has to be set up on a router. The host's game is sent to
  the guests, so everyone plays in the host's save. Players 2 to 4 appear in dungeons, each with their own character
  (**Select** changes it), life, weapon and camera; a player who falls gets up again when a teammate stands beside them
  for three seconds. In town, everyone watches player 1. Memory-card saves made online go to a separate `netplay`
  folder: your own are never touched. All players need the same version of the port, and all Windows or all Linux.
  It was tested with two to four copies on one PC, never yet between two real PCs: please report what you see. Joining
  within about 15 seconds of starting the game can time out: join again.

### Changed
- Setup is much shorter: converting the game's textures takes seconds instead of about six minutes, with the same
  result, and needs far less memory.
- BozoEngine 0.7.91 -> 0.7.100. Among its changes: the scenery stays in step while the camera turns at more than the
  game's own frame rate, the sound recovers smoothly after a long frame, and **Select + R3** held for a second opens the
  settings window.
- The decompiled code (`decomp/`) reads like ordinary C++: its parameters, variables, structures and tables have names. It
  plays the same as in 0.9.0.

### Fixed
- **Travel** works from a dungeon's back floor. It waited two minutes there and gave up, and so did **Next monster** and
  the other Travel rows.
- Linux without a graphics driver (Mesa's software renderer): parts of the picture close to the camera are no longer
  drawn too dark.

### Save states
- States made with 0.8.6 and 0.9.0 load in this version. A state made with this version does not load in an older one.

### Linux
- Checked on Ubuntu 24.04, without a graphics card: prepared by the launcher from the disc, then the same game memory as
  on Windows after a tour of three towns and seven dungeon floors, after 81 scripted scenarios, and in online co-op with
  two and four players. Not checked on a Linux graphics card for this version.

## [0.9.0] - 2026-12-22

### Changed
- The game's own code is now decompiled: its 3,943 routines are rewritten as readable C++ (`decomp/`) and run in place
  of the recompiled ones, and the game's own variables live in native structures instead of the emulated PS2 memory.
  It is meant to play exactly as before: 81 scripted scenarios (towns, dungeons, bosses, shops, georama, fishing,
  menus, saves) end with the same game memory as the original code. A few routines that no scenario reaches were only
  compared with the original by reading, so please report anything that behaves differently.
- BozoEngine 0.7.60 -> 0.7.91. Among its changes: less stutter at high render scales, steadier sound timing, full
  screen in the monitor's own mode for sizes it does not list, and less GPU work for ordinary draws.

### Save states
- States made with 0.8.6 (**F5** / **F7**) load in this version. A state made with this version does not load in 0.8.6 or
  older, which says so and carries on. Memory-card saves work in both.

### Linux
- Checked on Ubuntu 24.04: prepared by the launcher from the disc, then the same game memory as on Windows after a tour
  of three towns and the six story dungeons.
- Known: on a PC with no graphics driver (Mesa's software renderer), parts of the picture close to the camera are drawn
  too dark. The picture was not compared on a Linux graphics card for this version.

## [0.8.6] - 2026-12-22

### Fixed
- Widescreen: the towns' day clock no longer jumps to the left for a frame now and then while you walk (its face, or its
  hand alone), nor do the dungeon's attack gauge and the rest of its HUD.
- Widescreen: no more missing wedge of ground at the side of the picture in dungeons (a map section beside the party
  was skipped whole).
- Widescreen: the load screen no longer shows a small grey box, an empty message window, at the top left.

## [0.8.5] - 2026-12-14

### Added
- Camera in front of walls (**F2 → Video → Camera**, off by default; issue #91): in dungeons, a wall or pillar
  between the camera and your party brings the camera in front of it instead of hiding the party, and the camera
  eases back out once the way is clear. The game's own wall collision decides what is a wall.

### Fixed
- Shadows lay at one height whatever the ground's (issue #92): every character's, NPC's and monster's shadow was cast
  on the ground at the level of the world's origin, so on higher ground (the Sun & Moon Temple's upper floors and
  stairs, parts of Norune and Queens) it was hidden under the floor or drawn on a lower one. Shadows are now cast at the
  feet, at whatever height they stand, as on the PS2. They stay flat there, as the game draws them: they do not bend
  over steps.

### Changed
- The settings window (F2) is BozoEngine's new one, made for a controller as well as the mouse: its sections in a
  column, each setting a row with what it does, LB / RB to change section. The Cheats and Travel tabs follow it,
  grouped under headings, each label beside its control. The Video tab gains a VSync setting, and the window a Quit
  game button.
- BozoEngine moves from 0.7.41 to 0.7.60.

## [0.8.4] - 2026-12-08

### Fixed
- After an update, the game could still be the previous version's: DC Launcher's Play started the game built before the
  update until you pressed Rebuild now, and RecompLauncher did not build it again at all, so the update's fixes
  were missing. Play now builds the game again first (only what changed), and RecompLauncher rebuilds it after each
  update.
- F9 starts a capture burst (ten pictures a second into the user folder's `captures`) without any sign on screen, so a
  handheld button mapped to F9 could start one unseen; the waits it adds distorted the music. The burst now says so
  when it starts and stops, and shows "Capturing: N pictures (F9 stops)" at the top right while it runs.

### Changed
- BozoEngine moves from 0.7.27 to 0.7.41.

## [0.8.3] - 2026-12-05

### Added
- **Spanish.** The USA disc carries the European release's Spanish text and menus, but lacks 48 of its message files (most story scenes after Norune, Steve's last lessons, the opening narration). The game now builds them when it starts, from your disc's English files and the release's `translations/es.json`, a Spanish translation of them written for the port: no European disc is needed. Choose **Español** in the launcher's **Settings → Game language**, the game's **Options → Language** or RecompLauncher's **Language** (`--language es` for one run). The "ride the submarine?" choice, which the USA disc's Spanish file keeps under the wrong number, has its text too.
- **Translation files**: UTF-8 JSON in the user folder's `translations/` can change any message of any of the game's languages, or add a language of its own on top of one of them. `--export-text <language> <file>` writes a language's text from your disc as a file to start from. See [docs/TRANSLATIONS.md](docs/TRANSLATIONS.md).

### Changed
- BozoEngine moves from 0.7.12 to 0.7.27, which adds translation files and files laid over the disc image.

## [0.8.2] - 2026-12-04

### Fixed
- The dungeon HUD's three item slots show the items set in them, and the box at the bottom left shows the weapon; they kept their empty box.
- Widescreen: the top-left health, weapon and water gauges move to the screen's edge as one piece. With 120 HP or more, or many water drops, their last digit or drops stayed in the middle of the screen.
- Widescreen: the dungeons' torch flames burn on the torches again. Only a thin, cut-off strip of each flame showed, beside the torch.

## [0.8.1] - 2026-12-04

### Fixed
- Toan's sweat drop when Macho and Komacho's house is finished (Norune) no longer draws as a black box. The drop and the item-get picture share one place in the PS2's video memory, and the drop was drawn from the item-get picture; event sprites and the message windows' picture copies now take the picture the game last sent there.

## [0.8.0] - 2026-12-03

### Added
- **A Linux download**, `DC_Recomp-<version>-linux.tar.gz`: the same launcher for Linux (`dc-launcher`), the code and the SDL3 and Dear ImGui sources. It builds the game with your system's compiler, Python and FFmpeg; **Prepare the game** names the packages to install for your distribution when one is missing, and the Update button installs the next Linux release. Saves and settings are in `~/.local/share/dc_recomp`. The Linux build plays exactly as the Windows one: the same game memory, byte for byte, after a 60,000-frame scripted route from a new game through Norune into Divine Beast Cave.
- RecompLauncher can install and run the Linux download too (`recomplauncher.json`: `kit/python3`, the system's, for the setup step; `game/dc` to play).

### Fixed
- The game starts faster: its converted textures file (about 380 MB) is mapped instead of read whole at start, so only the textures drawn are read from the disk. Reading it held the start for 10 s and more on Linux under WSL, and the game could not be closed until it ended.

### Known limits
- Linux is checked on Ubuntu 26.04 under WSL2 (Mesa's software OpenGL): the release archive, its install, the launcher's self-check and whole flow, preparing from the disc with the system's tools, and the game it builds. A Linux PC with its own graphics driver, a controller and sound are unverified.

## [0.7.1] - 2026-12-03

### Fixed
- The music no longer skips ahead at loads, in the attract demo after the title as in play. Each disc read was charged a PS2 drive's time, so a load moved the game's clock 0.7 to 0.9 s ahead in one frame; the music driver followed that clock, and the part made too early was cut to stay in time with the PC. Reads now take no drive time, as the PC reads the disc at once.
- Widescreen: the dungeon's attack plate (bottom left) no longer flickers when attacking. The plate moved to the screen's edge, but the charge gauge the game draws in its place after an attack stayed at the 4:3 place, so the plate jumped back and forth with every attack.

### Changed
- BozoEngine moves from 0.5.0 to 0.7.12, which adds the option to read the disc without the drive's time.

## [0.7.0] - 2026-12-01

### Added
- Game language: French, German and Italian ([#64](https://github.com/TheBozos/DC_Recomp/issues/64)). The USA disc also carries the European release's translations of the text and menus, and the game picks them by a language code it still has; the port sets it when the game starts, from the launcher's **Settings → Game language**, the game's **Options → Language** (applied at the next start), RecompLauncher's **Language** (all three write `game.ini` in the user folder) or `--language en|fr|de|it`. Spanish is not offered: the USA disc lacks about half of its story text.

### Fixed
- Building after an update that moves to a newer BozoEngine release compiles the port's files again: the engine's unpacked files took the archive's old dates, so the build could keep files compiled against the previous engine.

### Known limits
- Some European texts are longer than the boxes the USA layout gives them and run past their edge (the name entry's help).
- The Italian text names Circle for confirming in places (the name entry's help and its Yes/No); Cross confirms, as in the USA game.

## [0.6.1] - 2026-12-01

### Fixed
- The game now writes its log (`logs\` in its user folder: `%APPDATA%\DC_Recomp`, or RecompLauncher's `recompdata`), so the launcher's **Open game logs** and RecompLauncher's **Logs** show it, and a crash leaves a report in `crashes\`. Until now the game started neither, so both stayed empty.

## [0.6.0] - 2026-12-01

### Added
- RecompLauncher support: releases carry a `recomplauncher.json` ([#63](https://github.com/TheBozos/DC_Recomp/issues/63)). RecompLauncher checks the disc against the USA dump, prepares the game with the release's own build, starts it, shows the video settings (display mode, widescreen, frame rate, render scale, anti-aliasing, texture smoothing) on the game's page and backs up the memory cards. A game set up there keeps its saves, settings and logs in its `recompdata` folder.
- Preparing again without a disc image uses the one the earlier preparation kept in the game folder, so an update can be built after the original image was deleted.

### Changed
- BozoEngine comes from its releases instead of a git submodule: `cmake/bozo_engine.json` pins BozoEngine 0.5.0 (the same code as before, commit c27ce41) and the SHA-256 of its archive, which the build downloads once and checks. A release still carries the engine's source, so preparing the game stays offline.

## [0.5.2] - 2026-11-30

### Fixed
- Preparing a release unzipped over an earlier one no longer fails with "manifest 'build.ninja' still dirty after 100 tries" ([#60](https://github.com/TheBozos/DC_Recomp/issues/60)). The zip dates its files at the release's commit time, which an unzip west of UTC can place hours in the future; preparation now dates those files now. It also dates now every file that changed since the last preparation, so an update is always compiled in full even when its files are dated before the old build. The first preparation after this update builds everything again, once.
- The launcher's Update button installs the new release: the installer it runs (`tools/apply_update.py`) was missing from every release so far, so installs of 0.5.1 and earlier still need this one unzipped over them by hand.

## [0.5.1] - 2026-11-30

### Fixed
- Widescreen: models at the picture's sides (monsters, NPCs, plants, rocks, map pieces) no longer vanish outside the old 4:3 area. The game skipped any model lying wholly outside the 4:3 frame; that test now uses the frame actually drawn. 4:3 is unchanged.

## [0.5.0] - 2026-11-28

### Added
- Widescreen (Video tab, the in-game Graphics page, `widescreen = on` in `video.ini`): a 16:9 picture with more of the scene at the sides, nothing stretched; the HUD moves to the screen's edges (the town clock, the dungeon's status, floor and attack gauge, the minimap), menus and full-screen pictures stay centred, fades and backgrounds cover the whole width.
- The in-game Graphics page also sets widescreen, anti-aliasing and texture smoothing.
- Travel (Options → Travel, F2 → Travel): warp to any town or area, to any floor of any dungeon (boss floors included), next to the floor's monsters; every georama part, the whole world map, and a story chapter select. A story dungeon's floors ahead of its allies say which chapter to advance to first. See [the cheat reference](docs/CHEATS.md).
- `--cheat-script FILE`: travel, story and cheat commands by frame for scripted test runs, with dialogue read through (`talk 1`), the game's state logged (`where`: map, floor, chapter, party, the active character, the monsters' HP, the game-cleared mark) and a map's own events (`townevent`).
- The whole story by script: [docs/playthrough.cheat](docs/playthrough.cheat) beats every story boss (Dran, Master Utan, La Saia, King's Curse, Minotaur Joe, the Dark Genie) through the game's own fights and defeat scenes, plays the ending and the credits and saves the cleared game, headless. Script commands for it: `event`, `kill`, `party`, `item`, `press`, `until`.

### Changed
- BozoEngine moves to its current master (c27ce41): the widescreen setting and picture shape it needs, among other engine work.

### Known limits
- Gameplay testing covers, headless and by script: every town and area map, every dungeon floor (the Demon Shaft's 100 included), every story boss, the ending and the cleared save; every ally switched in and fighting with real input; the cleared save opening the Demon Shaft through the world map. A complete playthrough by hand, the allies' own join scenes and georama town building are unverified, as is full visual parity.
- A few areas warped to outside their story show an empty or dark view (s11, s12, s14, s38, s39, s96).
- Linux is not qualified.

## [0.4.0] - 2026-11-24

### Added
- Save states: F5 saves the game at any moment into one of ten slots, F7 loads it back (F6 / Shift+F6 pick the slot, F2 lists them); also `--save-state` / `--load-state` on the command line.
- Hidden test runs: `--hidden` runs the game silently without showing its window, and `--capture-frame` then reads the game's offscreen picture. `--mute` runs without a sound device.

### Fixed
- Character shadows no longer vanish with anti-aliasing on (Video tab).
- Town water no longer turns into a mirror of the cliffs after the menu has been opened.

### Changed
- The controller is read natively: the game's pad code takes the PC controller's state directly and sends rumble back to it, with no PS2 pad library in between.
- Sound commands, sound-hardware settings (volumes, reverb) and sample uploads go straight to the game's natively compiled sound drivers, with no PS2 SIF (EE-to-IOP) transfer layer in between.
- Fast forward is the engine's: hold **`** or a gamepad's touchpad (rebindable in the Controls tab) at the Video tab's speed, 2x to 10x or unlimited. The Cheats menu keeps **Fast-forward always on**, at that same speed; its own speed row is gone.
- BozoEngine moves to its current master (d04e9d8): anti-aliasing, texture smoothing, F12 screenshots, save-state pictures, rumble strength, pause in the background and the settings window from a gamepad.
- The game's PS2 cache-maintenance calls are answered natively instead of by the emulated console kernel: kernel calls during play drop to none after boot.
- Leftover PS2 graphics and DMA setup calls at boot, loading screens and mode changes are retired, the renderer no longer reads GS register images, and the vblank wait and video-mode setup are DC's own: the game calls no PS2 graphics library function.

### Known limits
- Gameplay testing covers the new-game opening, Norune, Divine Beast Cave, Matataki, Georama, saving and loading, and save states; a complete story playthrough and full visual parity are unverified.
- Linux and widescreen are not qualified.

## [0.3.0] - 2026-11-09

### Added
- Graphics page in the game's Options (controller): display mode, resolution, render scale and frame rate, applied at once and saved to `video.ini`.
- Cheats: weapon level-up, reveal floor map, fish always bite, item spawner, fast-forward (hold ` or the touchpad, or lock it on), damage multiplier, one-hit kills, no damage taken and a key finder on the dungeon map.

### Changed
- More of the game runs natively: the per-frame and loading-screen DMA transfers, the per-frame GS display swap and the startup GS sync-path calls are gone, and model, remake, shadow and cloth builds no longer reserve space for console packet data.
- BozoEngine moves to its current main (8a4ac05), which adds the calls the Graphics page uses.

### Fixed
- The game now reads `video.ini`: the launcher's display settings and the F2 Video tab apply (the game ignored them). `--fullscreen` still opens borderless over the monitor.

### Known limits
- Gameplay testing covers Norune, Divine Beast Cave, Matataki, Georama, saving and loading; a complete story playthrough and full visual parity are unverified.
- Linux and widescreen are not qualified.

## [0.2.0] - 2026-11-09

### Changed
- BozoEngine moves to its current main (296ac6d), with the other ports' engine work since 0.1.0.

### Fixed
- Frame-rate drops in heavy interiors (36-42 FPS in a house interior): a model's texture is checked once per draw instead of once per piece.
- Loading screens no longer wait forever on the newer engine: the game's own vsync interrupt handler is kept.

### Known limits
- Gameplay testing covers Norune, Divine Beast Cave, Matataki, Georama, saving and loading; a complete story playthrough and full visual parity are unverified.
- Linux and widescreen are not qualified.

## [0.1.0] - 2026-11-08

### Added
- First Windows release with the TMB-style launcher, bundled offline build kit and English/French interface.
- Disc verification, resumable local preparation, Play, video settings, maintenance and verified release updates.
- In-game Cheats and Quit Game, including resource toggles, equipped weapon power, ABS multiplier, Gilda, active consumable quantities, movement speed, lighting freeze and safe inventory sizing.

### Fixed
- Sky feedback and brightness boundaries, stale texture bindings after weapon menus, sprite seams, shadow alpha and water refraction.
- Companion-menu load cancellation and expensive normal-play diagnostics.

### Known limits
- Active gameplay testing covers Norune, Divine Beast Cave and Matataki; a complete story playthrough and full visual parity are unverified.
- The release retains the gameplay-qualified engine revision. The newer-engine loading stall remains deferred.
- Linux and widescreen are not qualified.

[0.2.0]: https://github.com/TheBozos/DC_Recomp/releases/tag/v0.2.0
[0.1.0]: https://github.com/TheBozos/DC_Recomp/releases/tag/v0.1.0
