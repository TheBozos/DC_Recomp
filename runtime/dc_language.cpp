#include "dc_language.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <fstream>

namespace dc::language
{
    namespace
    {
        std::deque<Choice> &list()
        {
            static std::deque<Choice> l = {{"en", "English", "English", 1},
                                           {"fr", "Fran\xC3\xA7" "ais", "Francais", 3},
                                           {"de", "Deutsch", "Deutsch", 4},
                                           {"it", "Italiano", "Italiano", 5},
                                           {"es", "Espa\xC3\xB1ol", "Espanol", 6}};
            return l;
        }
        const Choice *applied = nullptr;
        constexpr uint32_t kLanguageCode = 0x2A1E88; // LanguageCode (gp - 0x7968); a native field (world.h) now
        uint8_t *(*g_home)(uint8_t *ram, uint32_t address) = nullptr;
        // LanguageCode where it lives now: guest RAM, or the native world it moved to (setHome).
        uint8_t *language(const uint8_t *ram)
        {
            uint8_t *r = const_cast<uint8_t *>(ram);
            return g_home ? g_home(r, kLanguageCode) : r + kLanguageCode;
        }

        std::string lower(std::string k)
        {
            std::transform(k.begin(), k.end(), k.begin(), [](unsigned char c) { return char(std::tolower(c)); });
            return k;
        }
    } // namespace

    const std::deque<Choice> &choices() { return list(); }

    bool addCustom(const std::string &key, const std::string &name, const std::string &base)
    {
        const Choice *on = find(base);
        if (key.empty() || find(key) || !on)
            return false;
        // The menu's ASCII: Latin-1's accented letters without their accents, anything else beyond ASCII as '?'.
        static const char latin1[] = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUYTsaaaaaaaceeeeiiiidnooooo/ouuuuyty";
        std::string label;
        const std::string shown = name.empty() ? key : name;
        for (size_t i = 0; i < shown.size(); ++i)
        {
            const auto c = static_cast<unsigned char>(shown[i]);
            if (c < 0x80) label += char(c);
            else if (c == 0xC3 && i + 1 < shown.size() && static_cast<unsigned char>(shown[i + 1]) >= 0x80 &&
                     static_cast<unsigned char>(shown[i + 1]) < 0xC0)
                label += latin1[static_cast<unsigned char>(shown[++i]) - 0x80];
            else if ((c & 0xC0) == 0xC0) label += '?';
        }
        list().push_back({lower(key), shown, label, on->code, true});
        return true;
    }

    const Choice *find(const std::string &key)
    {
        const std::string k = lower(key);
        for (const Choice &c : choices())
            if (k == c.key)
                return &c;
        return nullptr;
    }

    std::string keys()
    {
        std::string s;
        for (const Choice &c : choices())
            s += (s.empty() ? "" : ", ") + c.key;
        return s;
    }

    std::string readIni(const std::filesystem::path &file)
    {
        std::ifstream in(file);
        std::string line, value;
        auto trim = [](std::string s)
        {
            const size_t first = s.find_first_not_of(" \t\r");
            return first == std::string::npos ? std::string() : s.substr(first, s.find_last_not_of(" \t\r") - first + 1);
        };
        while (std::getline(in, line))
        {
            line = trim(line.substr(0, line.find_first_of("#;")));
            const size_t equal = line.find('=');
            if (line.empty() || line.front() == '[' || equal == std::string::npos)
                continue;
            if (trim(line.substr(0, equal)) == "language")
                value = trim(line.substr(equal + 1));
        }
        return value;
    }

    bool writeIni(const std::filesystem::path &file, const Choice &choice)
    {
        const std::filesystem::path tmp = file.string() + ".tmp";
        {
            std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
            out << "# Dark Cloud's own settings (the launcher and RecompLauncher write this file; the game reads it when it starts).\n"
                   "# language: en (English), fr (French), de (German), it (Italian) or es (Spanish), or a translation\n"
                   "# file's own (docs/TRANSLATIONS.md).\n"
                   "\n[game]\nlanguage = "
                << choice.key << "\n";
            if (!out)
                return false;
        }
        std::error_code ec;
        std::filesystem::rename(tmp, file, ec);
        return !ec;
    }

    const Choice *current(const uint8_t *ram)
    {
        uint32_t code = 0;
        std::memcpy(&code, language(ram), sizeof(code));
        if (applied && applied->code == code)
            return applied;
        for (const Choice &c : choices())
            if (c.code == code)
                return &c;
        return nullptr;
    }

    void apply(uint8_t *ram, const Choice &choice)
    {
        std::memcpy(language(ram), &choice.code, sizeof(choice.code));
        applied = &choice;
    }

    void setHome(uint8_t *(*home)(uint8_t *ram, uint32_t address)) { g_home = home; }
} // namespace dc::language
