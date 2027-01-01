// The Cheats and Travel tabs of the settings window (F2), drawn with ImGui and no window: every control is clicked, and
// each drop-down that opens must list its entries by name (a list opened on names that no longer exist stopped the
// game: 0.8.5 to 0.10.1, the spawn item list).
#include "../runtime/dc_actions.h"
#include "../runtime/dc_cheats.h"
#include "../runtime/dc_warp.h"
#include "bozo/app/settings_tabs.h"
#include "bozo/port.h"
#include "bozo/runtime.h"
#include "imgui.h"
#include "imgui_internal.h"
#include <cstdio>
#include <cstring>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace
{
    constexpr float kWidth = 1200.0f, kHeight = 5000.0f; // tall enough for a whole tab: nothing to scroll
    int failures = 0;

    void check(bool ok, const std::string &what)
    {
        if (!ok)
        {
            ++failures;
            std::printf("FAIL %s\n", what.c_str());
        }
    }

    // The game's message table (n, then (key, offset) pairs, then the 16-bit text), one word per message.
    void messageTable(uint8_t *ram, const std::vector<std::pair<int, std::string>> &entries)
    {
        constexpr uint32_t kMessages = 0x600000, kMessagesPointer = 0x2A2528;
        const auto write16 = [&](uint32_t at, int value) {
            const auto half = uint16_t(value);
            std::memcpy(ram + at, &half, sizeof half);
        };
        const int n = int(entries.size());
        std::vector<int> text;
        write16(kMessages, n);
        for (int i = 0; i < n; ++i)
        {
            write16(kMessages + 4 + 4 * i, entries[size_t(i)].first);
            write16(kMessages + 6 + 4 * i, n + 1 + int(text.size()));
            for (const char ch : entries[size_t(i)].second)
                text.push_back(ch >= 'a' ? 0xFD3B + ch - 'a' : 0xFD21 + ch - 'A');
            text.push_back(0xFF01);
        }
        for (size_t i = 0; i < text.size(); ++i)
            write16(kMessages + 2 * uint32_t(2 * n + 2) + 2 * uint32_t(i), text[i]);
        std::memcpy(ram + kMessagesPointer, &kMessages, sizeof kMessages);
    }

    // One frame of a tab; the text it draws when asked for (every entry of an open list, the ones out of sight too).
    std::string frame(const bozo::app::ui::Tab &tab, bool text = false)
    {
        ImGui::GetIO().DeltaTime = 1.0f / 60.0f;
        ImGui::NewFrame();
        ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
        ImGui::SetNextWindowSize(ImVec2(kWidth, kHeight));
        ImGui::Begin(tab.name.c_str(), nullptr, ImGuiWindowFlags_NoDecoration);
        if (text)
            ImGui::LogToBuffer();
        tab.draw();
        std::string drawn;
        if (text)
        {
            drawn = GImGui->LogBuffer.c_str();
            ImGui::LogFinish();
        }
        ImGui::End();
        ImGui::Render();
        return drawn;
    }

    void press(const bozo::app::ui::Tab &tab, ImGuiKey key)
    {
        ImGui::GetIO().AddKeyEvent(key, true);
        frame(tab);
        ImGui::GetIO().AddKeyEvent(key, false);
        frame(tab);
    }

    // Clicks down the tab's control side; the text drawn with each list open, one per list.
    std::vector<std::string> openLists(const bozo::app::ui::Tab &tab)
    {
        ImGuiIO &io = ImGui::GetIO();
        std::set<ImGuiID> seen;
        std::vector<std::string> lists;
        for (int i = 0; i < 3; ++i)
            frame(tab);
        for (const float x : {0.6f, 0.75f, 0.95f})
            for (float y = 4.0f; y < kHeight; y += 12.0f)
            {
                io.AddMousePosEvent(kWidth * x, y);
                frame(tab);
                io.AddMouseButtonEvent(ImGuiMouseButton_Left, true);
                frame(tab);
                io.AddMouseButtonEvent(ImGuiMouseButton_Left, false);
                frame(tab);
                if (GImGui->OpenPopupStack.Size == 0)
                    continue;
                frame(tab); // a list measures itself on its first frame
                if (seen.insert(GImGui->OpenPopupStack[0].PopupId).second)
                    lists.push_back(frame(tab, true));
                press(tab, ImGuiKey_Escape);
                check(GImGui->OpenPopupStack.Size == 0, tab.name + ": Escape closes a list");
            }
        return lists;
    }

    bool lists(const std::vector<std::string> &drawn, const std::vector<std::string> &names)
    {
        for (const std::string &text : drawn)
        {
            bool all = true;
            for (const std::string &name : names)
                all = all && text.find(name) != std::string::npos;
            if (all)
                return true;
        }
        return false;
    }
}

int main()
{
    namespace cheats = dc::cheats;
    namespace warp = dc::warp;
    auto runtime = std::make_unique<Runtime>();
    uint8_t *ram = runtime->memory.ram();
    messageTable(ram, {{0x91 + 100, "Bread"}, {0x97 + 100, "Cheese"}, {0x5B + 100, "Attack"}});
    R5900Context context;
    cheats::refreshPlayer(ram, &context);
    check(cheats::spawnItemCount() == 3, "three items to give");

    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.DisplaySize = ImVec2(kWidth, kHeight);
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures; // no renderer: the font's textures are never uploaded

    cheats::registerMenu();
    for (const auto &tab : bozo::app::ui::tabs())
    {
        const std::vector<std::string> drawn = openLists(tab);
        std::printf("%s: %zu list(s) opened\n", tab.name.c_str(), drawn.size());
        if (tab.name == "Cheats")
            check(drawn.size() == 1 && lists(drawn, {"Bread", "Cheese", "Attack"}), "the spawn item list names its items");
        if (tab.name == "Dungeon controls") // no list: a choice each, clicked through
        {
            check(dc::actions::current() != dc::actions::defaults(), "the dungeon controls change with a click");
            dc::actions::Map shared = dc::actions::defaults();
            shared[dc::actions::Attack] = shared[dc::actions::UseItem];
            dc::actions::set(shared);
            check(frame(tab, true).find("Square is also: Use item.") != std::string::npos, "a button with two actions says so");
            dc::actions::set(dc::actions::defaults());
            check(frame(tab, true).find("is also") == std::string::npos, "the game's own controls have nothing to say");
        }
        if (tab.name == "Travel")
        {
            std::vector<std::string> places, dungeons, chapters;
            for (int i = 0; i < warp::placeCount(); ++i)
                places.emplace_back(warp::place(i).name);
            for (int i = 0; i < warp::dungeonCount(); ++i)
                dungeons.emplace_back(warp::dungeon(i).name);
            for (int i = 1; i <= warp::chapterCount(); ++i)
                chapters.emplace_back(warp::chapterName(i));
            check(drawn.size() == 3 && lists(drawn, places), "the places list names every place");
            check(lists(drawn, dungeons), "the dungeons list names every dungeon");
            check(lists(drawn, chapters), "the chapters list names every chapter");
        }
    }
    ImGui::DestroyContext();
    std::printf("dc cheats ui: %s\n", failures ? "FAILED" : "ok");
    return failures != 0;
}
