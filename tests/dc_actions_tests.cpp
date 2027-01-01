// The dungeon's controls by action (runtime/dc_actions.h): the game's own controls add nothing, the player's own put each
// action's bit above the pad's buttons, also after an online session's wire, and the settings text is read back.
#include "../runtime/dc_actions.h"
#include "bozo/net/wire.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

namespace
{
    namespace actions = dc::actions;
    namespace libs = bozo::libs;
    int failures = 0;
    void check(bool ok, const char *what)
    {
        if (!ok)
        {
            ++failures;
            std::printf("FAIL %s\n", what);
        }
    }
    struct Controller : libs::PadInput
    {
        libs::PadInputState state;
        int rumbles = 0;
        void read(uint32_t, int, libs::PadInputState &out) override { out = state; }
        void rumble(int, bool, uint8_t) override { ++rumbles; }
    };
    uint32_t heldAfter(const actions::Map &map, uint16_t buttons)
    {
        libs::PadInputState state;
        state.buttons = buttons;
        state.pressure.fill(0xDC); // a controller's own pressures never read as the actions
        actions::encode(map, state);
        check(state.buttons == buttons, "the buttons stay the pad's");
        const uint32_t held = actions::held(state);
        check(actions::held(bozo::net::fromWire(bozo::net::toWire(state))) == held, "the actions held cross an online session");
        return held;
    }
}

int main()
{
    using namespace dc::actions;
    for (int b = 0; b < 16; ++b)
        check(heldAfter(defaults(), static_cast<uint16_t>(1u << b)) == 0, "the game's controls add nothing");
    check(buttonsFor(0x40u, Attack, 0x40u) == 0x40, "the game's controls ask for the game's button");

    Map map = defaults();
    check(parse("attack = square, use_item=L3 , interact=cross", map), "a list is read");
    check(map[Attack] == libs::kPadSquare && map[UseItem] == libs::kPadL3 && map[Interact] == libs::kPadCross &&
              map[Block] == libs::kPadR1, "and changes only what it names");
    check(heldAfter(map, libs::kPadSquare) == (kOwnControls | bit(Attack)), "Square attacks, and no longer uses the item");
    check(heldAfter(map, libs::kPadCross) == (kOwnControls | bit(Interact)), "Cross interacts, and no longer attacks");
    check(heldAfter(map, libs::kPadL3) == (kOwnControls | bit(UseItem)), "L3 uses the item");
    check(heldAfter(map, libs::kPadR1) == (kOwnControls | bit(Block) | bit(CameraRight)), "R1 blocks and turns the camera");
    check(heldAfter(map, 0) == kOwnControls, "nothing held: the mark alone");
    check(buttonsFor(kOwnControls, Attack, 0x40u) == static_cast<int>(bit(Attack)), "the player's controls ask for the action");
    for (int a = 0; a < Count; ++a)
        check((bit(static_cast<Action>(a)) & (kPadButtons | kOwnControls)) == 0, "the actions' bits are their own");

    Map bad = defaults();
    check(!parse("attack=start\nblock=l2\nfly=cross", bad) && bad[Attack] == libs::kPadCross && bad[Block] == libs::kPadL2,
          "unknown names are left out, the rest is taken");

    const auto file = std::filesystem::temp_directory_path() / "dc_actions_tests.ini";
    std::filesystem::remove(file);
    setSettingsFile(file);
    set(map);
    Map read = defaults();
    {
        std::ifstream in(file, std::ios::binary);
        check(parse(std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()), read) && read == map,
              "the settings file holds the choices");
    }
    Controller controller;
    controller.state.buttons = libs::kPadSquare;
    Input input(&controller);
    libs::PadInputState out;
    input.read(0, 0, out);
    input.rumble(0, true, 1);
    check(held(out) == (kOwnControls | bit(Attack)) && controller.rumbles == 1, "the controller is read with the choices");
    set(defaults());
    std::filesystem::remove(file);
    std::printf("Dungeon controls: %d failures\n", failures);
    return failures ? 1 : 0;
}
