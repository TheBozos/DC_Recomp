#pragma once
// The game's language. The USA disc carries the European release's French, German, Italian and Spanish text and
// menus next to the English ones (message files <name>_<n>.mes, menu folders commenu/a_<lang>), and its program still
// has the European language code: LanguageCode (a gp word, 1 on the USA disc) picks the files when the game loads
// them. The port sets it at boot from --language or <user folder>/game.ini. The USA disc lacks 48 of Spanish's (6)
// message files: the port builds them from the English ones and the release's Spanish translation file (dc_text.h).
// Translation files can also add languages of their own, on top of one of these (their "base").
#include <cstdint>
#include <deque>
#include <filesystem>
#include <string>

namespace dc::language
{
    struct Choice
    {
        std::string key;   // in game.ini and --language
        std::string name;  // in its own language (UTF-8)
        std::string label; // the name in ASCII (the in-game menu's font)
        uint32_t code;     // LanguageCode
        bool custom = false; // from a translation file
    };
    // English (1), French (3), German (4), Italian (5), Spanish (6), then those translation files added (addCustom).
    const std::deque<Choice> &choices();

    // A language of a translation file's own, on top of the choice `base`; false when `key` is taken or `base` is
    // not a choice. Call before anything holds a choice (the list's elements stay where they are all the same).
    bool addCustom(const std::string &key, const std::string &name, const std::string &base);

    // A choice by key ("en", "fr", "de", "it", "es" or a translation file's; any case), or nullptr.
    const Choice *find(const std::string &key);
    // The keys, as "en, fr, de, it, es" (for messages).
    std::string keys();

    // game.ini's "language" value: name = value lines, '#' and ';' start comments, [sections] are skipped; "" when the
    // file or the key is missing.
    std::string readIni(const std::filesystem::path &file);

    // Writes game.ini with that language (as the launcher writes it); false when it cannot.
    bool writeIni(const std::filesystem::path &file, const Choice &choice);

    // The language the game started in (the choice given to apply(), else the one LanguageCode in guest memory
    // holds), or nullptr.
    const Choice *current(const uint8_t *ram);

    // The game's language for its next loads: LanguageCode (before the first frame).
    void apply(uint8_t *ram, const Choice &choice);

    // Where LanguageCode lives (dc::decomp::home): the native world it moved to. Unset: guest RAM.
    void setHome(uint8_t *(*home)(uint8_t *ram, uint32_t address));
} // namespace dc::language
