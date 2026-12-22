// The game's language setting (dc_language.h): the choices, game.ini's reading and LanguageCode in guest memory.
#include "dc_language.h"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>

namespace
{
    int failures = 0;
    void check(bool ok, const char *what)
    {
        if (!ok)
        {
            ++failures;
            std::printf("FAIL: %s\n", what);
        }
    }
    std::string iniWith(const std::filesystem::path &file, const char *text)
    {
        std::ofstream(file, std::ios::binary | std::ios::trunc) << text;
        return dc::language::readIni(file);
    }
}

int main(int, char **argv)
{
    using namespace dc::language;
    constexpr uint32_t kLanguageCode = 0x2A1E88; // its place in guest RAM (no home set: dc::language::setHome)
    check(choices().size() == 5, "five languages");
    check(find("en") && find("en")->code == 1, "English is the USA disc's own code 1");
    check(find("fr") && find("fr")->code == 3, "French 3");
    check(find("DE") && find("DE")->code == 4, "German 4, any case");
    check(find("it") && find("it")->code == 5, "Italian 5");
    check(find("es") && find("es")->code == 6 && find("es")->label == "Espanol", "Spanish 6, its menu label in ASCII");
    check(!find("") && !find("jp") && !find("english"), "anything else refused");
    check(keys() == "en, fr, de, it, es", "the keys");

    // A translation file's own language, on top of one of the game's.
    check(addCustom("PT", "Portugu\xC3\xAA" "s", "en"), "a custom language");
    check(find("pt") && find("pt")->code == 1 && find("pt")->custom && find("pt")->label == "Portugues", "its code and label");
    check(!addCustom("es", "x", "en") && !addCustom("xx", "x", "zz") && !addCustom("", "x", "en"), "taken, bad base, no key");
    const Choice *spanish = find("es");
    addCustom("ca", "Catal\xC3\xA0", "es");
    check(find("es") == spanish && find("ca")->code == 6 && find("ca")->label == "Catala", "choices stay where they are");

    const auto file = std::filesystem::path(argv[0]).parent_path() / "dc_language_test.ini";
    check(iniWith(file, "# Dark Cloud\n[game]\nlanguage = fr\n") == "fr", "section and comment skipped");
    check(iniWith(file, "[game]\r\n  language=it  ; Italiano\r\n") == "it", "CRLF, spaces and a trailing comment");
    check(iniWith(file, "[game]\nlanguages = de\nlang = de\n") == "", "only the language key");
    check(iniWith(file, "# language = de\n") == "", "a commented line");
    std::filesystem::remove(file);
    check(readIni(file) == "", "no file");

    std::vector<uint8_t> ram(32u << 20, 0);
    const uint32_t usa = 1;
    std::memcpy(ram.data() + kLanguageCode, &usa, 4);
    apply(ram.data(), *find("de"));
    uint32_t code = 0;
    std::memcpy(&code, ram.data() + kLanguageCode, 4);
    check(code == 4, "LanguageCode written");
    check(ram[kLanguageCode - 1] == 0 && ram[kLanguageCode + 4] == 0, "nothing around it");
    apply(ram.data(), *find("pt"));
    check(current(ram.data()) == find("pt"), "current: the language applied, not the first with its code");

    std::printf("%s (%d failures)\n", failures ? "FAILED" : "dc_language: all checks passed", failures);
    return failures ? 1 : 0;
}
