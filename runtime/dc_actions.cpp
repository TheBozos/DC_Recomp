// The dungeon's controls by action (dc_actions.h).
#include "dc_actions.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <mutex>
#include <string>
#include <system_error>

namespace dc::actions
{
    namespace
    {
        namespace pad = bozo::libs;

        struct Entry
        {
            const char *key, *name, *description;
            uint16_t button;
        };
        constexpr Entry kActions[Count] = {
            {"attack", "Attack", "Swing, shoot, throw: your weapon.", pad::kPadCross},
            {"interact", "Interact", "Open chests and doors, pick up what you stand before.", pad::kPadCross},
            {"use_item", "Use item", "Use or throw the selected item.", pad::kPadSquare},
            {"block", "Block", "While locked on to a monster.", pad::kPadR1},
            {"lock_on", "Lock on", "Lock on to a monster, or let it go.", pad::kPadCircle},
            {"next_target", "Next target", "While locked on.", pad::kPadL1},
            {"camera_left", "Turn camera left", "While not locked on. The right stick turns it too.", pad::kPadL1},
            {"camera_right", "Turn camera right", "While not locked on. The right stick turns it too.", pad::kPadR1},
            {"camera_behind", "Camera behind you", nullptr, pad::kPadL2},
            {"first_person", "First-person view", nullptr, pad::kPadR2},
            {"change_character", "Change character", nullptr, pad::kPadSelect},
            {"menu", "Battle menu", "Opens it. Inside, the buttons are the game's.", pad::kPadTriangle},
        };
        struct Choice
        {
            const char *key, *name;
            uint16_t button;
        };
        constexpr Choice kButtons[kChoices] = {
            {"cross", "Cross", pad::kPadCross},          {"circle", "Circle", pad::kPadCircle},
            {"square", "Square", pad::kPadSquare},       {"triangle", "Triangle", pad::kPadTriangle},
            {"l1", "L1", pad::kPadL1},                   {"r1", "R1", pad::kPadR1},
            {"l2", "L2", pad::kPadL2},                   {"r2", "R2", pad::kPadR2},
            {"l3", "L3", pad::kPadL3},                   {"r3", "R3", pad::kPadR3},
            {"select", "Select", pad::kPadSelect},
        };
        // The pressures' mark: the last two bytes of a state whose first two are the actions held.
        constexpr uint8_t kMark[2] = {0xDC, 0xAC};

        std::mutex g_lock;
        Map g_map = defaults();
        std::filesystem::path g_file;

        void save(const Map &map, const std::filesystem::path &file)
        {
            if (file.empty())
                return;
            const std::filesystem::path tmp = file.string() + ".tmp";
            {
                std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
                out << "# Dark Cloud's dungeon controls (the settings window, F2: Dungeon controls): the button of each action,\n"
                       "# as the PS2's pad names them (cross, circle, square, triangle, l1, r1, l2, r2, l3, r3, select).\n"
                       "\n[dungeon]\n";
                for (int a = 0; a < Count; ++a)
                    for (const Choice &c : kButtons)
                        if (c.button == map[static_cast<size_t>(a)])
                            out << kActions[a].key << " = " << c.key << "\n";
                if (!out)
                    return;
            }
            std::error_code ec;
            std::filesystem::rename(tmp, file, ec);
        }

        void readEnvironment()
        {
            if (const char *env = std::getenv("DC_DUNGEON_CONTROLS"); env && *env)
                parse(env, g_map);
        }
    }

    const Map &defaults()
    {
        static const Map map = [] {
            Map m{};
            for (int a = 0; a < Count; ++a)
                m[static_cast<size_t>(a)] = kActions[a].button;
            return m;
        }();
        return map;
    }

    Map current()
    {
        std::lock_guard<std::mutex> lock(g_lock);
        return g_map;
    }

    void set(const Map &map)
    {
        std::lock_guard<std::mutex> lock(g_lock);
        if (map == g_map)
            return;
        g_map = map;
        save(g_map, g_file);
    }

    const char *name(Action action) { return kActions[action].name; }
    const char *describe(Action action) { return kActions[action].description; }
    uint16_t choice(int index) { return kButtons[index].button; }
    const char *choiceName(int index) { return kButtons[index].name; }

    bool mayShare(Action a, Action b)
    {
        if (a > b)
            std::swap(a, b);
        return (a == Attack && b == Interact) ||
               ((a == Block || a == NextTarget) && (b == CameraLeft || b == CameraRight));
    }

    bool parse(const std::string &source, Map &map)
    {
        // Comments go first: theirs may hold a comma.
        std::string text;
        bool comment = false;
        for (const char c : source)
        {
            comment = c != '\n' && (comment || c == '#' || c == ';');
            if (!comment)
                text += c;
        }
        bool known = true;
        size_t at = 0;
        while (at < text.size())
        {
            const size_t end = std::min(text.find_first_of(",\n", at), text.size());
            std::string line = text.substr(at, end - at);
            at = end + 1;
            line.erase(std::remove_if(line.begin(), line.end(), [](unsigned char c) { return std::isspace(c) != 0; }), line.end());
            std::transform(line.begin(), line.end(), line.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            if (line.empty() || line.front() == '[')
                continue;
            const size_t equal = line.find('=');
            const std::string key = line.substr(0, equal), value = equal == std::string::npos ? "" : line.substr(equal + 1);
            const auto *action = std::find_if(std::begin(kActions), std::end(kActions), [&](const Entry &e) { return key == e.key; });
            const auto *button = std::find_if(std::begin(kButtons), std::end(kButtons), [&](const Choice &c) { return value == c.key; });
            if (action == std::end(kActions) || button == std::end(kButtons))
                known = false;
            else
                map[static_cast<size_t>(action - kActions)] = button->button;
        }
        return known;
    }

    void setSettingsFile(const std::filesystem::path &file)
    {
        std::ifstream in(file, std::ios::binary);
        const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        std::lock_guard<std::mutex> lock(g_lock);
        g_file = file;
        parse(text, g_map);
        readEnvironment();
    }

    void encode(const Map &map, bozo::libs::PadInputState &state)
    {
        // The pressures a pad with only buttons gives, so no controller's own ever read as the mark.
        for (size_t i = 0; i < state.pressure.size(); ++i)
            state.pressure[i] = state.buttons & bozo::libs::kPadPressureOrder[i] ? 0xFF : 0x00;
        if (map == defaults())
            return;
        uint32_t actions = 0;
        for (int a = 0; a < Count; ++a)
            if (state.buttons & map[static_cast<size_t>(a)])
                actions |= 1u << a;
        state.pressure.fill(0);
        state.pressure[0] = static_cast<uint8_t>(actions);
        state.pressure[1] = static_cast<uint8_t>(actions >> 8);
        state.pressure[10] = kMark[0];
        state.pressure[11] = kMark[1];
    }

    uint32_t held(const bozo::libs::PadInputState &state)
    {
        if (state.pressure[10] != kMark[0] || state.pressure[11] != kMark[1])
            return 0;
        return kOwnControls | (static_cast<uint32_t>(state.pressure[0] | state.pressure[1] << 8) << 16);
    }

    void Input::read(uint32_t frame, int player, bozo::libs::PadInputState &out)
    {
        inner_->read(frame, player, out);
        encode(current(), out);
    }
}
