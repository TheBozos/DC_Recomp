#pragma once
#include <cstdint>
struct Runtime;
namespace bozo::port { class Registry; }
namespace dc::pad {
    // CGamePad's per-frame controller read and vibration, native: the PC's controller (the engine's PadInput) fills the
    // game's PAD_STATUS directly, with no libpad port, mode handshake or pad DMA buffer in between.
    void install(bozo::port::Registry &);
    // Extra buttons for player 1 on top of the controller, until changed (DC's word: Cross 0x40); 0 none. Game thread.
    void press(unsigned buttons);
    // Where the game's words live now (dc::decomp::home: CGamePad's native block), for its reads and writes.
    void setHome(uint8_t *(*home)(uint8_t *ram, uint32_t address));
}
