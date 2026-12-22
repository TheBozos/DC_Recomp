#pragma once

#include <cstdint>

struct Runtime;
struct R5900Context;
namespace bozo::port { class Registry; }

namespace dc::cheats
{
    enum class Cheat { InfiniteHealth, InfiniteWeaponDurability, InfiniteThirst, InfiniteStamina, FreezeTimeOfDay, FastForwardLock, FishingHelper, RevealFloorMap, OneHitKills, NoDamageTaken, KeyFinder };
    bool enabled(Cheat cheat);
    void setEnabled(Cheat cheat, bool on);
    // Fast-forward always on: the frame cap is raised to the Video tab's fast-forward speed and the sound is muted.
    // Holding fast forward is the engine's (its FastForward binding: ` or the touchpad by default); the two never
    // stack. Game logic runs per frame.
    int fastForwardPercent();
    void setFastForwardPercent(int value); // the Video tab's speed, copied each frame (0: as fast as the PC goes)
    int gameSpeedPercent();                // 100, or fastForwardPercent() while locked on
    int equippedWeaponAttack(); // game-thread snapshot; -1 when no weapon is equipped
    void requestWeaponAttack(int value); // one edit, applied on the game thread
    int absMultiplier();
    void setAbsMultiplier(int value); // 1..16, positive combat rewards only
    int damageMultiplier();
    void setDamageMultiplier(int value); // 1..16, damage the party deals to monsters
    int movementPercent();
    void setMovementPercent(int value); // 50..200, horizontal movement before collision
    int gilda();
    void requestGilda(int value); // 0..65535
    int inventorySize();
    int minimumInventorySize();
    void requestInventorySize(int value); // 1..100; never hide or discard existing items
    struct Consumable { int id=-1, quantity=0, maximum=0; };
    Consumable activeConsumable(int slot);
    void requestConsumableQuantity(int slot,int quantity);
    // Weapon level-up: fills the equipped weapon's ABS to the game's own threshold (GetWeaponMaxExp); the player then
    // levels it up in the weapon menu as usual. Refused for default weapons, the Serpent Sword and level 99.
    void requestWeaponLevelUp();
    // Item spawner: the bag items, attachments and weapons the game's GetItem may give without touching story
    // progress (event/key items, default and story weapons, unused IDs excluded), with their names read from the
    // game's resident system messages. Empty until the game has loaded them.
    struct SpawnItem { int id = 0; char name[32] = {}; };
    int spawnItemCount();
    SpawnItem spawnItem(int index);
    void requestSpawn(int id, int count); // count 1..10; stops at the first refusal (bag/attachment/weapon full)
    // Authoritative player state only. Called on the game thread at Options
    // entry/exit and gameplay updates, never against inventory preview copies.
    void refreshPlayer(const uint8_t *ram,const R5900Context *ctx);
    void applyPlayerEdits(uint8_t *ram,const R5900Context *ctx);
    // original: what the hooks below run as the game's own (decomp/README.md: the decompiled routine when there is
    // one); without it, the recompiled functions.
    using Original = void (*)(uint8_t *, R5900Context *, Runtime *);
    // original: a hooked routine's original (decomp's portOriginal); routine: one only called (portRoutine).
    void install(Runtime &runtime, bozo::port::Registry &registry, Original (*original)(Runtime &, uint32_t) = nullptr,
                 Original (*routine)(Runtime &, uint32_t) = nullptr);
    void registerMenu();
    // Save states: after a load, the mirrors of game values and the queued edits are dropped.
    void stateLoaded();
    // Where a game word lives (dc::decomp::home): the words that left guest RAM for the native world are read and
    // written there. Unset: guest RAM.
    void setHome(uint8_t *(*home)(uint8_t *ram, uint32_t address));
    // The byte at a game address where it lives now (setHome's: a native block, the native world, else guest RAM),
    // for the in-game menu's reads and writes.
    uint8_t *gameHome(const uint8_t *ram, uint32_t address);
}
