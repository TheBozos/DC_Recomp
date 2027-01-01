#pragma once
// The dungeon's controls by action (F2 -> Dungeon controls): which of the pad's buttons attacks, interacts, blocks and so
// on, each on its own. The game asks for buttons, and one button does several things: Cross attacks, opens chests and
// doors and confirms in the menus. Here each action of a dungeon has a bit of its own above the pad's 16 in CGamePad's
// button word, and the dungeon's checks (decomp/src/dunmove.cpp, charakeys.cpp, dunbattle.cpp, ozumond.cpp) ask for it
// (buttonsFor). Menus, messages and towns keep asking for the pad's buttons.
//
// With the game's own controls (the default) nothing is added to the word and the checks ask for the game's buttons.
//
// The choices are each PC's own. They are applied where the PC's controller is read (Input), and the actions held travel
// in the pad state's pressures, which Dark Cloud never reads: an online session sends them with the buttons, so every PC
// plays each player's actions by that player's choices.
#include "bozo/libs/pad.h"
#include <array>
#include <cstdint>
#include <filesystem>
#include <string>

namespace dc::actions
{
    enum Action : int
    {
        Attack, Interact, UseItem, Block, LockOn, NextTarget, CameraLeft, CameraRight, CameraBehind, FirstPerson,
        ChangeCharacter, Menu, Count
    };

    // The button word's bits above the pad's: an action held, and the mark that the word has them (the player's choices
    // are not the game's).
    constexpr uint32_t kOwnControls = 1u << 30;
    constexpr uint32_t bit(Action action) { return 1u << (16 + action); }
    constexpr uint32_t kPadButtons = 0xFFFFu;

    // What a dungeon check asks the pad for: the action's bit, or the game's own buttons for it when `held` (the word it
    // tests) has none.
    constexpr int buttonsFor(uint32_t held, Action action, uint32_t own)
    {
        return static_cast<int>(held & kOwnControls ? bit(action) : own);
    }

    // A button for each action, as the pad's bits (bozo::libs::PadButton).
    using Map = std::array<uint16_t, Count>;
    const Map &defaults();
    Map current();
    void set(const Map &map); // saved to the settings file when one is set
    const char *name(Action action);       // "Attack"
    const char *describe(Action action);   // one line for the settings window
    // The buttons an action can have, in the settings window's order, and their names ("Cross").
    constexpr int kChoices = 11;
    uint16_t choice(int index);
    const char *choiceName(int index);
    // Whether two actions may share a button: the game's own pairs (attack and interact: what stands before the
    // character decides; block and next target with the camera's turns: whether a target is locked).
    bool mayShare(Action a, Action b);

    // <user folder>/dungeon_controls.ini: read now, written on each change. DC_DUNGEON_CONTROLS ("attack=square,...")
    // overrides it for a run.
    void setSettingsFile(const std::filesystem::path &file);
    // "attack=square" lines or a comma-separated list, over `map`: false when something in it is not known (the rest is
    // still taken).
    bool parse(const std::string &text, Map &map);

    // The actions held, written into a pad state (encode) and read back from one (held: 0 with the game's controls, else
    // kOwnControls and the bits).
    void encode(const Map &map, bozo::libs::PadInputState &state);
    uint32_t held(const bozo::libs::PadInputState &state);

    // This PC's controllers with the player's choices applied, around another input.
    class Input final : public bozo::libs::PadInput
    {
    public:
        explicit Input(bozo::libs::PadInput *inner) : inner_(inner) {}
        void read(uint32_t frame, int player, bozo::libs::PadInputState &out) override;
        void rumble(int player, bool small, uint8_t large) override { inner_->rumble(player, small, large); }

    private:
        bozo::libs::PadInput *inner_;
    };
}
