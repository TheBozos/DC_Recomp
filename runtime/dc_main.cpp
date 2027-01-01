#include "bozo/app/frame_pacer.h"
#include "bozo/audio/wav.h"
#include "bozo/ee/dispatcher.h"
#include "bozo/hash.h"
#include "bozo/host/free_host.h"
#include "bozo/net/lockstep.h"
#include "bozo/port.h"
#include "dc_functions.h"
#include "dc_cheats.h"
#include "dc_ingame_cheats.h"
#include "dc_language.h"
#include "dc_text.h"
#include "bozo/text/translation.h"
#include "bozo/libs/libraries.h"
#include "dc_actions.h"
#include "dc_pad.h"
#include "dc_state.h"
#include "dc_warp.h"
#include "dc_camera.h"
#include "dc_coop.h"
#include <string>
#include <cstdlib>
#include <utility>
#include <vector>
#include <algorithm>
#include "dc_native_api.h"
#include "dc/decomp/record.h"
#include "dc/decomp/watch.h"
#include "dun_functions.h"
#include "title_functions.h"
#ifdef DC_AUDIT_INDIRECT
#include "dc_indirect_trace.h"
#endif
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <stdexcept>
#ifdef DC_WITH_WINDOW
#include "bozo/app/app.h"
#include "bozo/app/audio_device.h"
#include "bozo/app/device_pad.h"
#include "bozo/app/video_settings.h"
#include "bozo/app/window.h"
#include "bozo/net/netplay_tab.h"
#endif
#include "dc/decomp/guest.h"
#include "dc_build_identity.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"
namespace dc
{
    void installAudio(bozo::libs::Libraries &);
    void install(Runtime &, bozo::port::Registry &);
} // namespace dc
int main(int argc, char **argv)
{
    bozo::host::FreeOptions options;
    options.framePeriodCycles = 294912000 / 60;
    bool window = false;
    [[maybe_unused]] bool mute = false; // no sound device: --mute, and every --hidden run
    std::string cheatScript; // --cheat-script FILE
#ifdef DC_WITH_WINDOW
    window = true;
    bozo::app::setIdentity({"Dark Cloud", "DC_Recomp", "dc-recomp", "SCUS_971.11"});
    // What the game prints goes on to its console or pipe as before, and also into <user folder>/logs/<name>.log (the
    // launcher's "Open game logs", RecompLauncher's Logs); a crash writes <user folder>/crashes/crash-<time>.txt.
    bozo::app::startLogging();
    bozo::app::installCrashHandler();
    bozo::app::WindowOptions windowOptions;
    windowOptions.title = "Dark Cloud - BozoEngine";
    windowOptions.width = 960;
    windowOptions.height = 720;
#endif
    options.elf = DC_DEFAULT_ELF;
    options.iso = DC_DEFAULT_ISO;
    options.frames = window ? 0 : 120;
    options.printGameOutput = true;
    std::string wav, livePad, assetDir, dumpRam, language; // language: --language, else game.ini's
    std::string exportText, translationDir; // --export-text LANGUAGE FILE; --translations DIR (docs/TRANSLATIONS.md)
    std::string exportLanguage;
    // Online co-op (BozoEngine's lockstep, its docs/netplay.md): --net-host [port], --net-invite [file] (host with an
    // invite code), --net-join <addr:port or code>, --net-delay n ...
    bozo::net::CommandLine net;
    for (int i = 1; i < argc; ++i)
    {
        const std::string a = argv[i];
        const auto value = [&]() -> std::string { return i + 1 < argc ? std::string(argv[++i]) : std::string(); };
        if (a == "--frames" && i + 1 < argc)
            options.frames = std::stoul(argv[++i]);
        else if (a == "--pad-script" && i + 1 < argc)
        {
            // FILE for player 1; N=FILE for player N (2-4: the co-op probe's player 2, dc_coop.h).
            const std::string v = argv[++i];
            if (v.size() > 2 && v[1] == '=' && v[0] >= '1' && v[0] <= '4')
                (v[0] == '1' ? options.padScript : options.playerScripts[static_cast<size_t>(v[0] - '2')]) = v.substr(2);
            else
                options.padScript = v;
        }
        else if (a == "--live-pad" && i + 1 < argc)
            livePad = argv[++i];
        else if (a == "--card-dir" && i + 1 < argc)
            options.cardDir = argv[++i];
        else if (a == "--out" && i + 1 < argc)
            options.out = argv[++i];
        else if (a == "--elf" && i + 1 < argc)
            options.elf = argv[++i];
        else if (a == "--asset-dir" && i + 1 < argc)
            assetDir = argv[++i];
        else if (a == "--iso" && i + 1 < argc)
            options.iso = argv[++i];
        else if (a == "--wav" && i + 1 < argc)
            wav = argv[++i];
        else if (a == "--language" && i + 1 < argc) // en, fr, de, it, es or a translation file's (dc_language.h)
            language = argv[++i];
        else if (a == "--translations" && i + 1 < argc)
            translationDir = argv[++i];
        else if (a == "--export-text" && i + 2 < argc)
        {
            exportLanguage = argv[++i];
            exportText = argv[++i];
        }
        else if (a == "--headless")
            window = false;
        else if (a.rfind("--net-", 0) == 0 && net.consume(a, value))
        {
        }
        else if (a == "--profile-io")
            options.profileIo = true;
        else if (a == "--dump-ram" && i + 1 < argc)
            dumpRam = argv[++i];
        else if (a == "--load-state" && i + 1 < argc)
            options.loadState = argv[++i];
        else if (a == "--load-state-at" && i + 1 < argc)
            options.loadStateFrame = std::stoul(argv[++i]);
        else if (a == "--save-state" && i + 1 < argc)
            options.saveState = argv[++i];
        else if (a == "--save-state-at" && i + 1 < argc)
            options.saveStateFrame = std::stoul(argv[++i]);
        else if (a == "--cheat-script" && i + 1 < argc) // travel/progress commands by frame (dc_warp.cpp)
            cheatScript = argv[++i];
#ifdef DC_WITH_WINDOW
        else if (a == "--no-vsync")
            windowOptions.vsync = false;
        else if (a == "--fullscreen")
            windowOptions.fullscreen = true;
        else if (a == "--hidden") // never shown, and silent; captures read the game's offscreen picture
            windowOptions.hidden = mute = true;
        else if (a == "--mute") // no sound device (a --wav recording still gets every sample)
            mute = true;
        else if (a == "--capture-dir" && i + 1 < argc)
            windowOptions.captureDir = argv[++i];
        else if (a == "--capture-frame" && i + 1 < argc)
            windowOptions.captureFrames.push_back(std::stoull(argv[++i]));
#endif
        else
        {
            std::fprintf(stderr, "Usage: dc [--frames N] [--headless] [--elf FILE] [--iso FILE]\n"
                                 "          [--asset-dir DIR] [--card-dir DIR] [--pad-script FILE | --live-pad FILE] [--wav FILE]\n"
                                 "          [--out FILE] [--capture-dir DIR] [--capture-frame N] [--profile-io]\n"
                                 "          [--fullscreen] [--hidden] [--mute] [--no-vsync] [--dump-ram FILE]\n"
                                 "          [--load-state FILE [--load-state-at FRAME]] [--save-state FILE --save-state-at FRAME]\n"
                                 "          [--cheat-script FILE] [--language en|fr|de|it|es|KEY] [--translations DIR]\n"
                                 "          [--export-text en|fr|de|it|es FILE]\n");
            return a == "--help" ? 0 : 2;
        }
    }
#ifdef DC_WITH_WINDOW
    if (window && options.cardDir.empty())
    {
        bozo::app::migrateFrom(std::filesystem::path(options.elf).parent_path());
        options.cardDir = bozo::app::userDirectory().string();
    }
#endif
    if (!cheatScript.empty() && !dc::warp::loadScript(cheatScript))
        return 2;
    if (assetDir.empty())
    {
        const auto besideElf = std::filesystem::absolute(options.elf).parent_path();
        if (std::filesystem::is_regular_file(besideElf / "dc_textures.bin")) assetDir = besideElf.string();
    }
    dc::native::setAssetDirectory(assetDir);
    options.realTime = window;
    options.gameTag = "SCUS-97111"; // a save state loads only into Dark Cloud
    bozo::host::FreeHost host(options);
    bozo::ee::Dispatcher d(host);
    dc::installAudio(host.libraries());
    // Disc reads without the PS2 drive's time: the PC reads at once. With it, a load leapt the game's clock 0.7-0.9 s in
    // one frame, the MIDI driver's music with it, and the real-time sound cut the leap: the music skipped at loads.
    host.libraries().cd.driveTime = false;
    d.setFunctions(dc_function_table, dc_function_count, dc_resume_table, dc_resume_count);
    bozo::port::Registry registry;
    dc::native::setOriginal(dc::decomp::portOriginal); // its HUD hooks run the decompiled routines once bound
    dc::native::setRoutine(dc::decomp::portRoutine);   // and the routines it calls (SetTextureInfo)
    dc::install(d.runtime(), registry);
    // The hooks below wrap game functions: theirs run the decompiled routines once bound (below), as the Options do.
    dc::cheats::install(d.runtime(), registry, dc::decomp::portOriginal, dc::decomp::portRoutine);
    dc::warp::install(d.runtime(), registry, dc::decomp::portOriginal);
    dc::camera::install(d.runtime(), registry, dc::decomp::portOriginal, dc::decomp::portRoutine);
    dc::coop::install(d.runtime(), registry, dc::decomp::portOriginal);
    // The Options handlers it wraps run the decompiled MenuOptionKey and DrawMenuOption once bound (below).
    dc::cheats::installIngameMenu(d.runtime(), registry, dc::native::finishSceneForMenu, dc::decomp::portOriginal);
    dc::pad::install(registry);
    // The decompiled routines (decomp/README.md), last: none may replace one of the port's own overrides. The
    // overlays' tables (registered as modules below) for the routines of theirs that are bound.
    dc::decomp::install(d.runtime(), registry,
                        {{"title", title_function_table, title_function_count, title_resume_table, title_resume_count},
                         {"dun", dun_function_table, dun_function_count, dun_resume_table, dun_resume_count}},
                        options.elf); // BozoEngine's shared library routines bind on the ELF's original image
    dc::warp::setHome(dc::decomp::home); // the warp's reads of the game's state: the words that moved, natively
    dc::coop::setHome(dc::decomp::home, dc::decomp::nativeAt); // co-op reads and swaps the player's and monsters' data
    dc::camera::setHome(dc::decomp::home); // the dungeon camera's too (main's mode)
    dc::cheats::setHome(dc::decomp::home); // the cheats' too (the system message's entry)
    dc::language::setHome(dc::decomp::home); // LanguageCode, set before the first frame
    dc::pad::setHome(dc::decomp::home); // CGamePad's PAD_STATUS and motors (its native block)
    // Save states: DC's own part (the engine saves its runtime, libraries and host).
    host.stateSections()->add({"dc", [&](bozo::state::Archive &a) { dc::state::serialize(a, d.runtime()); },
                               [] { return dc::state::unsaveable(); }});
    // The game state that left guest RAM (decomp/README.md, "Native state"). Optional: a state saved before it existed
    // takes the world from the guest words it had then. Registered here, at start-up, not by a static initializer.
    host.stateSections()->add({"dc-world", [&](bozo::state::Archive &a) { dc::decomp::serializeWorld(a, d.runtime().memory.ram()); },
                               [&]
                               {
                                   // Asked again at the next safe point, not a frame later: at a frame's end a routine
                                   // is nearly always half-way (an online guest would wait past the session's timeout).
                                   std::string why = dc::decomp::stacksUnsaveable();
                                   if (!why.empty())
                                       host.requestSafePoint();
                                   return why;
                               },
                               [&] { dc::decomp::adoptWorld(d.runtime().memory.ram()); }});
    // The host binds the registry's overrides at the externals it is given: the main image's, and the overlays' the
    // registry answers (the decompiled overlay routines and their labels; without them every call there ran the
    // original). One there while another overlay is resident runs that overlay's function (decomp/core/install.cpp).
    std::vector<BozoExternalEntry> externals(dc_external_table, dc_external_table + dc_external_count);
    // The main image's functions the recompiler left out of its table (the toml's `native` ones: DC's soft-double
    // libm, libsdr's client side) that the registry answers: an override there too, else the decompiled routine (sqrt)
    // would never run and its recompiled body would read guest RAM.
    for (size_t i = 0; i < dc_function_count; ++i)
        if (registry.find(dc_function_table[i].address))
            externals.push_back({dc_function_table[i].address, 2u});
    for (const uint32_t site : dc::decomp::kNativeSites) // where the native routines' calls return
        if (registry.find(site))
            externals.push_back({site, 2u});
    using Externals = std::pair<const BozoExternalEntry *, size_t>; // (named: GCC 13 deduces the tables' unsized arrays)
    for (const auto &[table, count] : {Externals{title_external_table, title_external_count},
                                       Externals{dun_external_table, dun_external_count}})
        for (size_t i = 0; i < count; ++i)
            if (registry.find(table[i].address))
                externals.push_back(table[i]);
    std::stable_sort(externals.begin(), externals.end(), // the table's own entry first: it stays
                     [](const BozoExternalEntry &a, const BozoExternalEntry &b) { return a.address < b.address; });
    externals.erase(std::unique(externals.begin(), externals.end(),
                                [](const BozoExternalEntry &a, const BozoExternalEntry &b) { return a.address == b.address; }),
                    externals.end());
    // Online co-op: off until a player starts a session (F2's Online co-op tab, or --net-host / --net-join). Both
    // machines run the game from the host's state on the same inputs; EE RAM is compared every second.
    bozo::net::NetplayOptions netOptions;
    netOptions.gameTag = options.gameTag;
    netOptions.portVersion = DC_PORT_VERSION;
    netOptions.buildHash = DC_BUILD_IDENTITY; // not the program's bytes: each player's is compiled on their own PC
    // The game's variables are no longer in EE RAM: hashed with it (their bytes and addresses, no pointers or padding).
    // By the digest, not as a named section: the engine leaves the sections out while a routine is half-way, and it is at
    // most frames' ends.
    netOptions.portDigest = [&]
    {
        bozo::state::Archive a;
        dc::decomp::serializeWorld(a, d.runtime().memory.ram());
        return bozo::hash::xxh64(a.data().data(), a.data().size(), 0);
    };
    netOptions.maxPlayers = 4; // co-op: player 1 and three more (dc_coop)
    netOptions.cardFolder = options.cardDir;
    netOptions.hold = net.hold;
    netOptions.holdPlayers = net.holdPlayers;
    netOptions.notify = [window](const std::string &line)
    {
#ifdef DC_WITH_WINDOW
        if (window)
        {
            bozo::app::notify(line);
            return;
        }
#endif
        std::fprintf(stderr, "[dc:net] %s\n", line.c_str());
    };
    bozo::net::Lockstep lockstep(host, netOptions);
    // Online, each PC's picture follows its own player: the session's pad slot this PC plays (dc_coop).
    static bozo::net::Lockstep *s_lockstep = nullptr;
    s_lockstep = &lockstep;
    dc::coop::setLocalPlayer([] {
        const bozo::net::LockstepStatus status = s_lockstep->status();
        return status.live ? static_cast<int>(status.session.localSlot) : -1;
    });
    std::string error;
    if (!host.setUp(d, externals.data(), externals.size(), &registry, error))
    {
        std::fprintf(stderr, "%s\n", error.c_str());
        return 2;
    }
    auto module = [&](const char *name, auto *table, size_t count, auto *resume, size_t resumes)
    {
        const auto path = (assetDir.empty() ? std::filesystem::path(DC_IMAGE_DIR)
                                             : std::filesystem::path(assetDir) / "native_images") / (std::string(name) + ".identity");
        std::ifstream in(path, std::ios::binary);
        if (!in) throw std::runtime_error("Missing native image identity: " + path.string());
        std::vector<uint8_t> id{std::istreambuf_iterator<char>(in), {}};
        d.runtime().functions.addModule(0x1dabd00, 0x1f00000, d.runtime().memory.ram() + 0x1dabd00, std::move(id),
                                        table, count, resume, resumes);
    };
    // Translation files (dc_text.h, docs/TRANSLATIONS.md): the release's (translations/ beside the game, else the
    // source tree's), the player's (<user folder>/translations), then --translations; a later one's text wins.
    std::vector<std::filesystem::path> translationFolders;
    {
        const auto beside = std::filesystem::absolute(argv[0]).parent_path() / "translations";
        translationFolders.push_back(std::filesystem::is_directory(beside) ? beside : std::filesystem::path(DC_TRANSLATIONS_DIR));
#ifdef DC_WITH_WINDOW
        if (!bozo::app::userDirectory().empty())
            translationFolders.push_back(bozo::app::userDirectory() / "translations");
#endif
        if (!translationDir.empty())
            translationFolders.push_back(translationDir);
    }
    std::vector<std::string> translationErrors;
    const auto translations = bozo::text::loadAll(translationFolders, "SCUS-97111", translationErrors);
    for (const auto &e : translationErrors)
        std::fprintf(stderr, "[dc] translation file %s\n", e.c_str());
    for (const auto &t : translations)
        if (!dc::language::find(t.language) && !dc::language::addCustom(t.language, t.name, t.base.empty() ? "en" : t.base))
            std::fprintf(stderr, "[dc] translation '%s': its base '%s' is not one of %s; left out\n", t.language.c_str(),
                         t.base.c_str(), dc::language::keys().c_str());
    auto &disc = host.libraries().cd.disc;
    const auto openDisc = [&]
    {
        std::string why;
        if (!disc.isOpen() && !disc.open(host.libraries().cd.imagePath, why))
            std::fprintf(stderr, "[dc] %s\n", why.c_str());
        return disc.isOpen();
    };
    if (!exportText.empty())
    {
        // A template for translators: a language's text as it is on the player's own disc.
        const dc::language::Choice *from = dc::language::find(exportLanguage);
        std::string json, why;
        if (!from || from->custom)
        {
            std::fprintf(stderr, "--export-text %s: not one of the game's languages\n", exportLanguage.c_str());
            return 2;
        }
        if (!openDisc() || !dc::text::exportMessages(disc, from->code, json, why))
        {
            std::fprintf(stderr, "--export-text: %s\n", why.c_str());
            return 2;
        }
        std::ofstream(exportText, std::ios::binary) << json;
        std::printf("[dc] %s's text written to %s\n", from->name.c_str(), exportText.c_str());
        return 0;
    }

    // The game's language (dc_language.h): --language, else <user folder>/game.ini (the launcher's and RecompLauncher's
    // Game language), else English. The program is in memory now and has not run: its first file loads use it.
    bool languageFromIni = false;
#ifdef DC_WITH_WINDOW
    if (language.empty() && window && !bozo::app::userDirectory().empty())
    {
        language = dc::language::readIni(bozo::app::userDirectory() / "game.ini");
        languageFromIni = !language.empty();
    }
#endif
    const dc::language::Choice *choice = dc::language::find("en");
    if (!language.empty())
    {
        if (const auto *found = dc::language::find(language))
            choice = found;
        else if (!languageFromIni)
        {
            std::fprintf(stderr, "--language %s: not one of %s\n", language.c_str(), dc::language::keys().c_str());
            return 2;
        }
        else
            std::fprintf(stderr, "[dc] game.ini: language '%s' is not one of %s; English\n", language.c_str(),
                         dc::language::keys().c_str());
    }
    dc::language::apply(d.runtime().memory.ram(), *choice);
    if (choice->code != 1 || choice->custom)
        std::printf("[dc] language: %s (%s)\n", choice->name.c_str(), choice->key.c_str());
    // Its text laid over the disc before the game reads its file index: the files the disc lacks (Spanish's), and
    // its translation file's messages. English's own fixes, if a file gives some, too.
    {
        const auto t = std::find_if(translations.begin(), translations.end(),
                                    [&](const bozo::text::Translation &x) { return dc::language::find(x.language) == choice; });
        const bozo::text::Translation *translation = t == translations.end() ? nullptr : &*t;
        if ((choice->code != 1 || translation) && openDisc())
        {
            dc::text::Report report;
            const bool laid = dc::text::lay(disc, choice->code, 1, translation, report);
            for (const auto &note : report.notes)
                std::fprintf(stderr, "[dc] text: %s\n", note.c_str());
            if (laid && (report.added || report.replaced))
                std::printf("[dc] text: %d message files added, %d replaced, %d messages translated%s%s\n", report.added,
                            report.replaced, report.messages,
                            report.fallback ? (", " + std::to_string(report.fallback) + " left in English").c_str() : "",
                            translation ? (" (" + translation->sources.back().filename().string() + ")").c_str() : "");
        }
    }
    module("title", title_function_table, title_function_count, title_resume_table, title_resume_count);
    module("dun", dun_function_table, dun_function_count, dun_resume_table, dun_resume_count);
    bozo::app::FramePacer pacer;
    pacer.setPaced(window);
    const uint32_t normalCap = pacer.cap(); // 60, or PS2X_FRAME_CAP (0: unlimited, left alone)
    host.onFrame = [&](uint64_t f, const R5900Context *ctx)
    {
        dc::warp::onFrame(f);
        dc::decomp::record::frame(f);
        dc::native::setHostFrame(f);
        if (dc::cheats::takeIngameQuitRequest()) host.requestStop();
#ifdef DC_WITH_WINDOW
        // Fast-forward always on runs at the Video tab's fast-forward speed (the one the engine's hold uses).
        if (window && dc::cheats::enabled(dc::cheats::Cheat::FastForwardLock))
            if (const auto shared = bozo::app::video::shared(); shared.open)
                dc::cheats::setFastForwardPercent(shared.applied.fastForward);
        // Widescreen (the Video tab, video.ini's widescreen, PS2X_WIDESCREEN): a 16:9 picture showing more at the sides,
        // the HUD at the edges. A hidden run (a test) reads it from the environment alone, never the player's video.ini.
        if (window)
        {
            static const bool s_hiddenWide = [] { const char *e = std::getenv("PS2X_WIDESCREEN"); return e && (e[0] == '1' || e[0] == 'o'); }();
            bool wide = s_hiddenWide;
            if (!windowOptions.hidden)
                if (const auto shared = bozo::app::video::shared(); shared.open)
                    wide = shared.applied.widescreen;
            dc::native::setWidescreen(wide);
            bozo::app::setPictureAspect(wide ? 16.0f / 9.0f : 0.0f);
        }
#endif
        // Fast-forward always on raises the cap: the game's logic and clock advance per frame, so it simply runs more
        // of them. While the engine's fast forward is held (FramePacer::speedPercent), the pacer already runs the cap at
        // that speed: the cap stays normal then, so the two never stack.
        if (normalCap)
        {
            const bool engineFast = bozo::app::FramePacer::speedPercent().load(std::memory_order_relaxed) != 100u;
            pacer.setCap(engineFast ? normalCap : normalCap * static_cast<uint32_t>(dc::cheats::gameSpeedPercent()) / 100u);
        }
        pacer.frameEnd();
        static const unsigned long long every = [] {
            const char *e = std::getenv("DC_FRAME_EVERY"); // the clock line's interval in frames (60)
            return e && std::atoi(e) > 0 ? static_cast<unsigned long long>(std::atoi(e)) : 60ull;
        }();
        // DC_TRACE_CHECKPOINTS=from[,frames]: the engine's checkpoint trace (every checkpoint's pc and cycle, every
        // dispatch) over those frames, to find where two runs' clocks part.
        static const std::pair<unsigned long long, unsigned long long> traced = [] {
            const char *e = std::getenv("DC_TRACE_CHECKPOINTS");
            if (!e)
                return std::pair<unsigned long long, unsigned long long>{~0ull, 0};
            char *end = nullptr;
            const unsigned long long from = std::strtoull(e, &end, 10);
            const unsigned long long frames = *end == ',' ? std::strtoull(end + 1, nullptr, 10) : 1;
            return std::pair<unsigned long long, unsigned long long>{from, frames};
        }();
        if (f + 1 == traced.first || f + 1 == traced.first + traced.second)
            d.traceCheckpoints = f + 1 == traced.first;
        if (f % every == 0)
            std::printf("[dc] frame=%llu pc=%x cycles=%llu\n", (unsigned long long)f, ctx->pc,
                        (unsigned long long)d.now());
    };
    bozo::libs::LiveScriptInput liveInput(livePad);
    if (!livePad.empty())
        host.libraries().pad.input = &liveInput;
    bozo::audio::WavWriter recording;
    if (!wav.empty() && !recording.open(wav))
    {
        std::fprintf(stderr, "cannot open WAV %s\n", wav.c_str());
        return 2;
    }
#ifdef DC_WITH_WINDOW
    bozo::app::DevicePad devices;
    bozo::app::AudioDevice audio;
    if (window && options.padScript.empty() && livePad.empty())
        host.libraries().pad.input = &devices;
#endif
    host.onAudio = [&](uint64_t, const int16_t *pcm, size_t count)
    {
        if (recording.isOpen())
            recording.write(pcm, count);
#ifdef DC_WITH_WINDOW
        // Muted while fast-forwarding: sound made faster than real time would overflow the device's queue and be
        // dropped in bursts. A WAV recording keeps every sample.
        if (window && !mute && dc::cheats::gameSpeedPercent() == 100 &&
            bozo::app::FramePacer::speedPercent().load(std::memory_order_relaxed) == 100u)
            audio.push(pcm, count);
#endif
    };
    auto run = [&]()
    {
#ifdef DC_WITH_WINDOW
        if (window && !mute)
            audio.open();
#endif
        // The player's own dungeon controls (dc_actions.h), around whatever gives this PC's controllers; an online
        // session reads them through it.
        auto *const controllers = host.libraries().pad.input;
        dc::actions::Input controls(controllers);
        if (controllers)
            host.libraries().pad.input = &controls;
        const auto putBack = [&](void *) { host.libraries().pad.input = controllers; };
        const std::unique_ptr<void, decltype(putBack)> restore(&controls, putBack);
        uint64_t frames = 0;
        // DC_WATCH=lo-hi: the census of a guest block's readers and writers (decomp/include/dc/decomp/watch.h).
        dc::decomp::watch::start(d.runtime().memory.ram(), [&d]
                                 { const auto *frame = d.currentFrame(); return frame ? frame->ctx.pc : 0u; });
        // The save record's native home (decomp/include/dc/decomp/record.h), while the decompiled routines run.
        if (dc::decomp::running())
            dc::decomp::record::start(d.runtime().memory.ram(), [&d]
                                      {
                                          const auto *frame = d.currentFrame();
                                          return frame ? uint64_t(frame->ctx.r[31].uw[0]) << 32 | frame->ctx.pc : 0ull;
                                      });
        // The engine's services (its libraries' reads, writes and strings: sprintf, the sound and disc libraries...; its
        // save states and RAM hashes) reach the native blocks where they live, rather than taking them out of their
        // homes (an eviction) by touching the guest pages.
        if (dc::decomp::running())
            d.runtime().memory.setResolver(
                [](void *, uint32_t flat, uint32_t size) -> uint8_t * {
                    return flat < bozo::kRamSize ? dc::decomp::nativeAt(flat, size) : nullptr;
                },
                nullptr);
        if (std::string error; !net.start(lockstep, error))
        {
            std::fprintf(stderr, "[dc:net] %s\n", error.c_str());
            return 2;
        }
        try
        {
            if (const char *e = std::getenv("DC_TRACE_CHECKPOINTS"); e && std::strtoull(e, nullptr, 10) == 0)
                d.traceCheckpoints = true; // (from the start: before a frame ends)
            frames = host.run();
            dc::decomp::watch::stop();
            d.runtime().memory.setResolver(nullptr, nullptr);
            dc::decomp::record::stop();
        }
        catch (const std::exception &e)
        {
            std::fprintf(stderr, "[dc] native failure: %s\n", e.what());
            return 1;
        }
        lockstep.finish();
        dc::decomp::worldLeaving(d.runtime().memory.ram()); // the world, if in its guest home, for the exit's summary
        if (!dumpRam.empty())
            if (FILE *f = std::fopen(dumpRam.c_str(), "wb"))
            {
                std::fwrite(d.runtime().memory.ram(), 1, bozo::kRamSize, f);
                std::fclose(f);
            }
        std::printf("[dc] frames=%llu end=%s\n", (unsigned long long)frames, host.endReason().c_str());
        dc::decomp::watch::report([&host](uint32_t pc) { return host.functionAt(pc); });
        if (dc::decomp::running())
            dc::decomp::record::report([&host](uint32_t pc) { return host.functionAt(pc); });
        const auto &stats = host.stats();
        std::printf("[dc] compatibility: %llu register accesses, %llu unknown; %llu native VU0 calls\n",
                    (unsigned long long)stats.ioAccesses, (unsigned long long)stats.ioUnknown,
                    (unsigned long long)stats.vu0Calls);
        std::printf("[dc] calls: %llu kernel, %llu library, %llu port overrides\n", (unsigned long long)stats.kernelCalls,
                    (unsigned long long)stats.libraryCalls, (unsigned long long)stats.overrideCalls);
        // DC_CALL_STATS=1: the native library calls by function, most first.
        if (std::getenv("DC_CALL_STATS"))
        {
            std::vector<std::pair<uint64_t, std::string>> byName;
            for (const auto &[name, count] : stats.libraryByName)
                byName.emplace_back(count, name);
            std::sort(byName.rbegin(), byName.rend());
            for (const auto &[count, name] : byName)
                std::printf("[dc:lib] %10llu %s\n", (unsigned long long)count, name.c_str());
        }
        const auto &io = host.libraries().io;
        for (const auto &[site, counts] : stats.ioSites)
            std::printf("[dc:io] pc=%08x address=%08x reads=%llu writes=%llu %s\n", site.first, site.second,
                        (unsigned long long)counts[0], (unsigned long long)counts[1], host.functionAt(site.first).c_str());
        std::printf("[dc] native transfer services: %llu VIF0, %llu VIF1, %llu GIF submissions; %llu sync calls\n",
                    (unsigned long long)io.nativeSubmissions[0], (unsigned long long)io.nativeSubmissions[1],
                    (unsigned long long)io.nativeSubmissions[2], (unsigned long long)io.nativeSynchronizations);
        return host.endReason().rfind("FAULT:", 0) == 0 ? 1 : 0;
    };
    int result;
#ifdef DC_WITH_WINDOW
    if (window)
    {
        dc::cheats::registerMenu();
        bozo::net::registerNetplayTab(lockstep); // F2's Online co-op tab
        // video.ini (the launcher's Settings, the F2 Video tab and the in-game Graphics page) over the defaults, and the
        // environment over the file; --fullscreen keeps its meaning, the monitor as it is.
        bozo::app::video::loadAtStartup(windowOptions.width, windowOptions.height);
        if (windowOptions.fullscreen)
            bozo::app::video::edited().mode = bozo::app::video::WindowMode::Borderless;
        windowOptions.videoSettings = true;
        bozo::app::video::offerWidescreen(true); // the Video tab's Widescreen (see the frame hook)
        dc::cheats::setGraphicsAccess(&bozo::app::video::shared, &bozo::app::video::post);
        if (!bozo::app::userDirectory().empty()) // Options -> Language saves game.ini for the next start
            dc::cheats::setLanguageFile(bozo::app::userDirectory() / "game.ini");
        if (!bozo::app::userDirectory().empty()) // the Video tab's Camera (dc_camera.h)
            dc::camera::setSettingsFile(bozo::app::userDirectory() / "camera.ini");
        if (!bozo::app::userDirectory().empty()) // F2's Dungeon controls tab (dc_actions.h)
            dc::actions::setSettingsFile(bozo::app::userDirectory() / "dungeon_controls.ini");
        bozo::app::Game game;
        game.run = run;
        game.stop = [&] { host.requestStop(); };
        game.framesEnded = [&] { return host.framesEnded(); };
        // F5 saves the selected slot, F7 loads it, F6 / Shift+F6 pick the slot (0-9); also F2's Save states tab.
        game.saveState = [&](int slot) { host.requestSave(bozo::app::stateSlotPath(slot)); };
        game.loadState = [&](int slot) { host.requestLoad(bozo::app::stateSlotPath(slot)); };
        host.onStateMessage = [](bool, const std::string &message) { bozo::app::notify(message); };
        result = bozo::app::runWindow(windowOptions, game, &devices);
    }
    else
#endif
        result = run();
    recording.close();
#ifdef DC_AUDIT_INDIRECT
    if (!dcFinishIndirectTrace(result == 0)) result = 1;
#endif
    return result;
}
