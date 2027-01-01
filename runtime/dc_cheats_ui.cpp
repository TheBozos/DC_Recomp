#include "dc_cheats.h"
#include "dc_warp.h"
#include "dc_camera.h"
#include "dc_actions.h"
#include "bozo/app/settings_tabs.h"
#include "imgui.h"
#include <algorithm>
#include <cstdio>
#include <string>

// The Cheats and Travel tabs of the settings window (F2), in its look (bozo/app/settings_tabs.h): each setting a row,
// its label and what it does on the left, its control on the right.
namespace dc::cheats
{
    namespace
    {
        namespace ui = bozo::app::ui;

        float buttonWidth(const char *label)
        {
            return ImGui::CalcTextSize(label, nullptr, true).x + 2.0f * ImGui::GetStyle().FramePadding.x;
        }

        bool cheatRow(const char *label, Cheat cheat, const char *description)
        {
            bool on = enabled(cheat);
            if (!ui::toggleRow(label, description, &on))
                return false;
            setEnabled(cheat, on);
            return true;
        }

        // The row's control side: `button` (when given) at its right, the rest of the width for the control before it.
        float controlWidth(const char *button)
        {
            const float rest = button ? buttonWidth(button) + ImGui::GetStyle().ItemSpacing.x : 0.0f;
            return std::max(60.0f, ui::rowWidth() - rest);
        }

        // The button after a row's control (or alone, at the right): true when pressed while enabled.
        bool rowButton(const char *button, bool enabled, bool &focused)
        {
            ImGui::BeginDisabled(!enabled);
            const bool pressed = ui::button(button, true);
            focused = focused || ImGui::IsItemFocused();
            ImGui::EndDisabled();
            return pressed && enabled;
        }

        // A number typed in (kept within lo..hi), with a button at its right: true when the button is pressed.
        bool numberRow(const char *label, const char *description, int *value, int lo, int hi, int step, int stepFast,
                       const char *button, bool enabled)
        {
            ui::beginRow(label, description);
            ImGui::SetNextItemWidth(controlWidth(button));
            ImGui::InputInt("##value", value, step, stepFast);
            bool focused = ImGui::IsItemFocused();
            *value = std::clamp(*value, lo, hi);
            ImGui::SameLine();
            const bool pressed = rowButton(button, enabled, focused);
            ui::endRow(focused);
            return pressed;
        }

        // One of a list too long for side by side choices (a drop-down), with an optional button at its right: true
        // when the button is pressed. The names are strings, not pointers: an item's (spawnItem) is in a copy that ends
        // with the call.
        bool listRow(const char *label, const char *description, int *index, int count, std::string (*name)(int), const char *button)
        {
            ui::beginRow(label, description);
            ImGui::SetNextItemWidth(controlWidth(button));
            if (ImGui::BeginCombo("##list", name(*index).c_str()))
            {
                for (int i = 0; i < count; ++i)
                    if (ImGui::Selectable(name(i).c_str(), i == *index))
                        *index = i;
                ImGui::EndCombo();
            }
            bool focused = ImGui::IsItemFocused(), pressed = false;
            if (button)
            {
                ImGui::SameLine();
                pressed = rowButton(button, true, focused);
            }
            ui::endRow(focused);
            return pressed;
        }

        // A row whose control is one button, at its right.
        bool actionRow(const char *label, const char *description, const char *button, bool enabled = true)
        {
            ui::beginRow(label, description);
            const ImVec2 at = ImGui::GetCursorScreenPos();
            ImGui::SetCursorScreenPos(ImVec2(at.x + ui::rowWidth() - buttonWidth(button), at.y));
            bool focused = false;
            const bool pressed = rowButton(button, enabled, focused);
            ui::endRow(focused);
            return pressed;
        }

        void note(const char *text)
        {
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertU32ToFloat4(ui::palette().dim));
            ImGui::TextWrapped("%s", text);
            ImGui::PopStyleColor();
        }

        void drawCheats()
        {
            char line[192];
            ui::heading("Party");
            cheatRow("Infinite health", Cheat::InfiniteHealth, "Keeps your party's HP full.");
            cheatRow("Infinite weapon durability", Cheat::InfiniteWeaponDurability, "Keeps equipped weapons at full WHP.");
            cheatRow("Infinite thirst", Cheat::InfiniteThirst, "Keeps your party's thirst gauges full.");
            cheatRow("Infinite stamina", Cheat::InfiniteStamina, "Keeps the bottom-left attack/combo gauge full.");
            cheatRow("No damage taken", Cheat::NoDamageTaken, "Monster attacks never land: no damage, knock-down or theft.");

            ui::heading("Combat");
            int abs = absMultiplier();
            if (ui::sliderRow("Weapon ABS multiplier", "The ABS your weapon earns in combat, multiplied.", &abs, 1, 16, "%dx"))
                setAbsMultiplier(abs);
            int damage = damageMultiplier();
            if (ui::sliderRow("Damage multiplier", "The damage your party deals to monsters, multiplied.", &damage, 1, 16, "%dx"))
                setDamageMultiplier(damage);
            cheatRow("One-hit kills", Cheat::OneHitKills, "Any hit that deals damage defeats the monster; immunities still apply.");

            ui::heading("Equipped weapon");
            const int current = equippedWeaponAttack();
            static int attack = 100;
            if (current >= 0)
                std::snprintf(line, sizeof line, "Now %d. Applies when gameplay resumes; the edited ATK is included when you save your game.", current);
            else
                std::snprintf(line, sizeof line, "No equipped weapon available.");
            if (numberRow("Weapon ATK (0-999)", line, &attack, 0, 999, 1, 10, "Apply", current >= 0))
                requestWeaponAttack(attack);
            if (actionRow("Level up equipped weapon", "Fills its ABS; choose Level up in the weapon menu. Not for default weapons.",
                          "Fill ABS", current >= 0))
                requestWeaponLevelUp();

            ui::heading("Items and Gilda");
            static int gold = 1000;
            std::snprintf(line, sizeof line, "Now %d.", gilda());
            if (numberRow("Gilda (0-65535)", line, &gold, 0, 65535, 100, 1000, "Apply", gilda() >= 0))
                requestGilda(gold);
            static int slot = 0, quantity = 1;
            const char *const slots[] = {"Left", "Middle", "Right"};
            ui::choiceRow("Active consumable slot", "One of the dungeon HUD's three item slots (top middle).", &slot, slots, 3);
            const auto item = activeConsumable(slot);
            if (item.id >= 0)
                std::snprintf(line, sizeof line, "Item ID %d: %d held, maximum %d. Applies when gameplay resumes; included in game saves.", item.id, item.quantity, item.maximum);
            else
                std::snprintf(line, sizeof line, "Equip a consumable in this HUD slot first.");
            if (numberRow("Quantity", line, &quantity, 1, std::max(1, item.maximum), 1, 10, "Apply", item.id >= 0 && item.maximum >= 1))
                requestConsumableQuantity(slot, quantity);
            static int capacity = 50;
            std::snprintf(line, sizeof line, "%d slots now; the items held need at least %d. Applies when gameplay resumes; included in game saves. Existing items are never discarded.",
                          inventorySize(), minimumInventorySize());
            if (numberRow("Inventory size (1-100)", line, &capacity, std::min(100, minimumInventorySize()), 100, 1, 10, "Apply",
                          inventorySize() >= 0))
                requestInventorySize(capacity);
            static int spawn = 0, spawnCount = 1;
            const int items = spawnItemCount();
            if (items)
            {
                spawn = std::clamp(spawn, 0, items - 1);
                listRow("Spawn item", "Story and key items are excluded.", &spawn, items, [](int i) -> std::string { return spawnItem(i).name; }, nullptr);
                ui::beginRow("Spawn count", "Given when gameplay resumes, while there is room.");
                ImGui::SetNextItemWidth(controlWidth("Give item"));
                ImGui::SliderInt("##count", &spawnCount, 1, 10);
                bool focused = ImGui::IsItemFocused();
                ImGui::SameLine();
                if (rowButton("Give item", true, focused))
                    requestSpawn(spawnItem(spawn).id, spawnCount);
                ui::endRow(focused);
            }
            else
                note("Item names appear once the game has loaded its messages.");

            ui::heading("Dungeons and the world");
            cheatRow("Key finder", Cheat::KeyFinder, "The monster carrying the floor's key blinks gold on the map.");
            cheatRow("Reveal floor map", Cheat::RevealFloorMap, "Shows the whole dungeon floor on the map, chests and Atla included.");
            int speed = movementPercent();
            if (ui::sliderRow("Movement speed", "How fast your party walks and runs.", &speed, 50, 200, "%d%%"))
                setMovementPercent(speed);
            cheatRow("Freeze time of day", Cheat::FreezeTimeOfDay, "Holds sky and lighting; game timers continue.");
            cheatRow("Fish always bite", Cheat::FishingHelper, "Fish near the bait take it and stay hooked until you reel in.");
            cheatRow("Fast-forward always on", Cheat::FastForwardLock,
                     "At the Video tab's fast-forward speed. Or hold the Fast forward binding (Controls tab: ` or the touchpad). Sound is muted.");

            ImGui::Spacing();
            note("Cheats reset each launch: toggles off, ABS 1x, movement 100%.");
        }

        // Travel and progress (dc_warp.h): carried out when the game is idle (a town's free walk, a dungeon's free
        // play), through the game's own fades and loads.
        void drawTravel()
        {
            ui::beginRow("Status", "Each runs as soon as you are walking freely in a town or a dungeon (not in a menu, a talk or an interior).");
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + ui::rowWidth());
            ImGui::TextWrapped("%s", dc::warp::status().c_str());
            ImGui::PopTextWrapPos();
            ui::endRow();

            ui::heading("Places");
            static int place = 0;
            if (listRow("Town or area", "At its default entrance.", &place, dc::warp::placeCount(),
                        [](int i) -> std::string { return dc::warp::place(i).name; }, "Warp there"))
                dc::warp::requestPlace(dc::warp::place(place).map);
            static int dungeon = 0, floor = 1;
            listRow("Dungeon", nullptr, &dungeon, dc::warp::dungeonCount(), [](int i) -> std::string { return dc::warp::dungeon(i).name; }, nullptr);
            const int floors = dc::warp::dungeon(dungeon).floors;
            floor = std::clamp(floor, 1, floors);
            ui::beginRow("Floor", "The last floor is the boss's. A floor reached by warp counts as reached on the entrance menu.");
            ImGui::SetNextItemWidth(controlWidth("Warp to that floor"));
            ImGui::SliderInt("##floor", &floor, 1, floors);
            floor = std::clamp(floor, 1, floors);
            bool focused = ImGui::IsItemFocused();
            ImGui::SameLine();
            if (rowButton("Warp to that floor", true, focused))
                dc::warp::requestDungeon(dungeon, floor - 1);
            ui::endRow(focused);
            if (actionRow("Next monster", "In a dungeon: next to the next live monster of the floor, in turn.", "Teleport"))
                dc::warp::requestMonster();

            ui::heading("Progress");
            if (actionRow("Unlock every georama part",
                          "Every town's buildings, villagers and elements, as if every Atla were opened. The dungeons' Atla are then empty.",
                          "Unlock"))
                dc::warp::requestGeorama();
            if (actionRow("Open the whole world map", "Every town and dungeon on the world map, and the World Map item.", "Open"))
                dc::warp::requestWorld();
            static int chapter = 2; // 1-based, as the warp counts them
            int index = std::clamp(chapter, 1, dc::warp::chapterCount()) - 1;
            const bool advance = listRow("Story chapter",
                                         "Sets the story state a playthrough has when that chapter starts (allies and their weapons, the "
                                         "dungeons before it cleared, the places visited). It never moves the story back. Save first: "
                                         "it is meant for testing, and skipped key items and house events are not all recreated.",
                                         &index, dc::warp::chapterCount(), [](int i) -> std::string { return dc::warp::chapterName(i + 1); }, "Advance");
            chapter = index + 1;
            if (advance)
                dc::warp::requestChapter(chapter);
        }
    }

    // The Dungeon controls tab (dc_actions.h): a button for each thing done in a dungeon.
    namespace
    {
        void drawDungeonControls()
        {
            namespace actions = dc::actions;
            ImGui::TextWrapped("The button of each action in the dungeons. Menus, messages and towns keep the game's buttons. "
                               "They are the PS2 pad's: the Controls tab says which key or button of yours each one is.");
            actions::Map map = actions::current();
            const char *names[actions::kChoices];
            for (int i = 0; i < actions::kChoices; ++i)
                names[i] = actions::choiceName(i);
            const auto row = [&](actions::Action action) {
                uint16_t &button = map[static_cast<size_t>(action)];
                int index = 0;
                for (int i = 0; i < actions::kChoices; ++i)
                    if (actions::choice(i) == button)
                        index = i;
                std::string text = actions::describe(action) ? actions::describe(action) : "";
                std::string others; // the actions this button does too, the game's own pairs aside
                for (int other = 0; other < actions::Count; ++other)
                    if (other != action && map[static_cast<size_t>(other)] == button &&
                        !actions::mayShare(action, static_cast<actions::Action>(other)))
                        others += (others.empty() ? "" : ", ") + std::string(actions::name(static_cast<actions::Action>(other)));
                if (!others.empty())
                    text += (text.empty() ? "" : " ") + std::string(names[index]) + " is also: " + others + ".";
                if (ui::choiceRow(actions::name(action), text.empty() ? nullptr : text.c_str(), &index, names, actions::kChoices))
                    button = actions::choice(index);
            };
            ui::heading("Fighting");
            for (const actions::Action a : {actions::Attack, actions::Block, actions::LockOn, actions::NextTarget, actions::UseItem})
                row(a);
            ui::heading("Exploring");
            for (const actions::Action a : {actions::Interact, actions::ChangeCharacter, actions::Menu})
                row(a);
            ui::heading("Camera");
            for (const actions::Action a : {actions::CameraLeft, actions::CameraRight, actions::CameraBehind, actions::FirstPerson})
                row(a);
            ImGui::BeginDisabled(map == actions::defaults());
            if (ui::button("Back to the game's controls"))
                map = actions::defaults();
            ImGui::EndDisabled();
            actions::set(map);
        }
    }

    void registerMenu()
    {
        ui::registerTab("Dungeon controls", drawDungeonControls);
        ui::registerTab("Cheats", drawCheats);
        ui::registerTab("Travel", drawTravel);
        // After the Video tab's picture options: the dungeon camera (dc_camera.h).
        ui::registerVideoOptions([] {
            ui::heading("Camera");
            bool walls = dc::camera::avoidWalls();
            if (ui::toggleRow("Camera in front of walls",
                              "In dungeons, a wall or pillar between the camera and your party brings the camera in front "
                              "of it. Off: as the game, which lets them hide your party.",
                              &walls))
                dc::camera::setAvoidWalls(walls);
        });
    }
}
