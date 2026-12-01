#pragma once
// The game's language. The USA disc carries the European release's French, German and Italian text and menus next
// to the English ones (message files <name>_<n>.mes, menu folders commenu/a_<lang>), and its program still has the
// European language code: LanguageCode (0x2A1E88, 1 on the USA disc) picks the files when the game loads them. The
// port sets it at boot from --language or <user folder>/game.ini. Spanish (6) is not offered: the USA disc lacks 42
// of its 90 story text files.
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace dc::language
{
    constexpr uint32_t kLanguageCode = 0x2A1E88;

    struct Choice
    {
        const char *key;  // in game.ini and --language
        const char *name; // in its own language
        uint32_t code;    // LanguageCode
    };
    const std::vector<Choice> &choices(); // English (1), French (3), German (4), Italian (5)

    // A choice by key ("en", "fr", "de", "it"; any case), or nullptr.
    const Choice *find(const std::string &key);

    // game.ini's "language" value: name = value lines, '#' and ';' start comments, [sections] are skipped; "" when the
    // file or the key is missing.
    std::string readIni(const std::filesystem::path &file);

    // Writes game.ini with that language (as the launcher writes it); false when it cannot.
    bool writeIni(const std::filesystem::path &file, const Choice &choice);

    // The choice LanguageCode in guest memory holds, or nullptr (Spanish, or a code no choice has).
    const Choice *current(const uint8_t *ram);

    // The game's language for its next loads: LanguageCode in guest memory (before the first frame).
    void apply(uint8_t *ram, const Choice &choice);
} // namespace dc::language
