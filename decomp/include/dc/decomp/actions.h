#pragma once
// The pad's buttons for what the player does in a dungeon, each on its own (the port's controls by action,
// runtime/dc_actions.h). With the game's own controls they are the buttons the original asks for.
#include "dc_actions.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

namespace dc::game
{
    inline int actionButtons(actions::Action action)
    {
        const decomp::World &w = decomp::world();
        uint32_t own = 0;
        switch (action)
        {
        case actions::Attack:
        case actions::Interact: own = w.dunActionButton; break;
        case actions::LockOn: own = w.dunMenuButton; break;
        case actions::UseItem: own = 128; break;
        case actions::Block:
        case actions::CameraRight: own = 8; break;
        case actions::NextTarget:
        case actions::CameraLeft: own = 4; break;
        case actions::CameraBehind: own = 1; break;
        case actions::FirstPerson: own = 2; break;
        case actions::ChangeCharacter: own = 256; break;
        case actions::Menu: own = 16; break;
        case actions::Count: break;
        }
        return actions::buttonsFor(GamePad->pads[0].buttons, action, own);
    }
}
