// Dark Cloud's sound-library selection. Engine services and translation are game independent.
#include "dc_audio_modules.h"
#include "bozo/state.h"
#include <algorithm>
#include <cctype>
#include <functional>
#include <memory>
#include <stdexcept>
namespace dc
{
    namespace
    {
        std::unique_ptr<bozo::native::irx::CompiledLibraries> sound;
        // The decompilation's check (decomp/core/install.cpp) keeps the modules' state only when a routine reaches
        // them: called before each entry from the EE side. Null outside the check.
        std::function<void()> onTouch;
        void touch()
        {
            if (onTouch)
                onTouch();
        }
        struct TouchingServer
        {
            bozo::libs::SifState::RpcHandler handler;
            void operator()(bozo::libs::Libraries &l, bozo::libs::Guest &g, const bozo::libs::NativeRpcRequest &r) const
            {
                touch();
                handler(l, g, r);
            }
        };
    }
    void audioOnTouch(bozo::libs::Libraries &libraries, std::function<void()> f)
    {
        onTouch = std::move(f);
        // The modules register their RPC servers as they start (and again when a state is loaded): those not wrapped yet.
        for (auto &[id, handler] : libraries.sif.servers)
            if (handler && !handler.target<TouchingServer>())
                handler = TouchingServer{std::move(handler)};
    }
    void installAudio(bozo::libs::Libraries &libraries)
    {
        sound = std::make_unique<bozo::native::irx::CompiledLibraries>(libraries, 0x80000);
        addDcAudioImages(*sound);
        libraries.mc.slotMask = 3; // DC uses slot 1 for the physical port card.
        libraries.audioProvider = [](uint64_t cycle) { touch(); return sound->advanceTo(cycle); };
        libraries.sif.transfer = [](uint32_t address, const uint8_t *bytes, uint32_t count)
        { touch(); sound->writeBuffer(address, bytes, count); };
        libraries.sif.allocateBuffer = [](uint32_t bytes) { touch(); return sound->allocateBuffer(bytes); };
        libraries.sif.freeBuffer = [](uint32_t address) { touch(); return sound->freeBuffer(address); };
        libraries.sif.resetProvider = [] { touch(); sound->reset(); };
        libraries.sif.moduleLoader = [](const std::string &path)
        {
            auto name = path.substr(path.find_last_of("/\\") + 1);
            if (const auto version = name.find(';'); version != std::string::npos)
                name.resize(version);
            for (char &c : name)
                c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            // These services are answered directly at their EE APIs by Bozo's native pad and memory-card libraries.
            if (name == "SIO2MAN.IRX" || name == "PADMAN.IRX" || name == "MCMAN.IRX" || name == "MCSERV.IRX")
                return 1;
            touch();
            return sound->startImage(name + ";1");
        };
    }
    // Save states: the compiled sound modules' IOP host, and why it cannot be saved right now (empty: it can).
    void audioState(bozo::state::Archive &a)
    {
        if (sound)
            sound->serialize(a);
    }
    std::string audioUnsaveable() { return sound ? sound->unsaveable() : std::string(); }
} // namespace dc
