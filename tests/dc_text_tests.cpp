// The game's text (dc_text.h): the font's characters, message files, and a translation laid over a small disc with
// the game's archive (DATA.HD2 / DATA.DAT) on it.
#include "dc_text.h"

#include "bozo/libs/cd.h"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>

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
    namespace fs = std::filesystem;

    void put16(std::vector<uint8_t> &d, size_t at, uint16_t v) { d[at] = uint8_t(v); d[at + 1] = uint8_t(v >> 8); }
    void put32(std::vector<uint8_t> &d, size_t at, uint32_t v) { for (int i = 0; i < 4; ++i) d[at + i] = uint8_t(v >> (8 * i)); }
    uint32_t get32(const std::vector<uint8_t> &d, size_t at) { return d[at] | d[at + 1] << 8 | d[at + 2] << 16 | uint32_t(d[at + 3]) << 24; }

    dc::text::Messages messages(std::initializer_list<std::pair<uint16_t, const char *>> list)
    {
        dc::text::Messages m;
        for (const auto &[id, text] : list)
        {
            std::string missing;
            m.ids.push_back(id);
            m.texts.push_back(dc::text::encode(text, missing));
        }
        return m;
    }

    size_t record(std::vector<uint8_t> &d, size_t at, uint32_t sector, uint32_t bytes, const std::string &name, bool dir)
    {
        const size_t length = (33 + name.size() + 1) & ~size_t(1);
        d[at] = uint8_t(length);
        put32(d, at + 2, sector);
        put32(d, at + 10, bytes);
        d[at + 25] = dir ? 2 : 0;
        d[at + 32] = uint8_t(name.size());
        std::memcpy(&d[at + 33], name.data(), name.size());
        return at + length;
    }

    // A disc with DATA.HD2 (sector 19) and DATA.DAT (from sector 20) holding these files.
    fs::path disc(const fs::path &folder, const std::vector<std::pair<std::string, std::vector<uint8_t>>> &files)
    {
        std::vector<uint8_t> dat;
        std::vector<uint8_t> index(files.size() * 32);
        std::vector<uint8_t> names;
        for (size_t i = 0; i < files.size(); ++i)
        {
            const auto &[name, bytes] = files[i];
            put32(index, i * 32, uint32_t(files.size() * 32 + names.size()));
            put32(index, i * 32 + 16, uint32_t(dat.size()));
            put32(index, i * 32 + 20, uint32_t(bytes.size()));
            put32(index, i * 32 + 24, uint32_t(dat.size() / 2048));
            put32(index, i * 32 + 28, uint32_t((bytes.size() + 2047) / 2048));
            names.insert(names.end(), name.begin(), name.end());
            names.push_back(0);
            dat.insert(dat.end(), bytes.begin(), bytes.end());
            dat.resize((dat.size() + 2047) / 2048 * 2048, 0);
        }
        index.insert(index.end(), names.begin(), names.end());
        std::vector<uint8_t> d(20 * 2048, 0);
        d[16 * 2048] = 1;
        std::memcpy(&d[16 * 2048 + 1], "CD001", 5);
        record(d, 16 * 2048 + 156, 18, 2048, std::string(1, '\0'), true);
        size_t at = record(d, 18 * 2048, 18, 2048, std::string(1, '\0'), true);
        at = record(d, at, 18, 2048, std::string(1, '\1'), true);
        at = record(d, at, 19, uint32_t(index.size()), "DATA.HD2;1", false);
        record(d, at, 20, uint32_t(dat.size()), "DATA.DAT;1", false);
        check(index.size() <= 2048, "test disc: the index fits its sector");
        std::memcpy(&d[19 * 2048], index.data(), index.size());
        d.insert(d.end(), dat.begin(), dat.end());
        const fs::path file = folder / "dc_text_test.iso";
        std::ofstream(file, std::ios::binary).write(reinterpret_cast<const char *>(d.data()), std::streamsize(d.size()));
        return file;
    }

    // A file of the archive as the disc now has it (its index read through findFile, as the game reads it).
    bool archiveFile(bozo::libs::DiscImage &d, const std::string &name, std::vector<uint8_t> &out, uint32_t &record)
    {
        uint32_t lbn = 0, bytes = 0, data = 0, dataBytes = 0;
        if (!d.findFile("cdrom0:\\DATA.HD2;1", lbn, bytes) || !d.findFile("\\DATA.DAT;1", data, dataBytes))
            return false;
        std::vector<uint8_t> index((bytes + 2047) / 2048 * 2048);
        d.read(lbn, uint32_t(index.size() / 2048), index.data());
        const uint32_t count = get32(index, 0) / 32;
        for (uint32_t i = 0; i < count; ++i)
        {
            const char *n = reinterpret_cast<const char *>(&index[get32(index, i * 32)]);
            if (name != n) continue;
            const uint32_t offset = get32(index, i * 32 + 16), size = get32(index, i * 32 + 20);
            std::vector<uint8_t> sectors((size + 2047) / 2048 * 2048);
            d.read(data + offset / 2048, uint32_t(sectors.size() / 2048), sectors.data());
            out.assign(sectors.begin(), sectors.begin() + size);
            record = i;
            return get32(index, i * 32 + 24) * 2048 == offset && get32(index, i * 32 + 28) == (size + 2047) / 2048;
        }
        return false;
    }

    std::string text(const dc::text::Messages &m, uint16_t id)
    {
        for (size_t i = 0; i < m.ids.size(); ++i)
            if (m.ids[i] == id) return dc::text::decode(m.texts[i]);
        return "<none>";
    }
} // namespace

int main(int, char **argv)
{
    using namespace dc::text;
    // The font: the disc's own units for an inverted question mark, "Que" with an acute e and "?", a line break, a
    // space, a page code.
    std::string missing;
    const auto units = encode("\xC2\xBFQu\xC3\xA9?\n A{ff03}9", missing);
    const std::vector<uint16_t> want = {0xFD7B, 0xFD31, 0xFD4F, 0xFD89, 0xFD59, 0xFF00, 0xFF02, 0xFD21, 0xFF03, 0xFD78};
    check(units == want && missing.empty(), "encode: the disc's units");
    check(decode(units) == "\xC2\xBFQu\xC3\xA9?\n A{ff03}9", "decode: back");
    check(decode({0xFD00, 0xFA12}) == "{fd00}{fa12}", "decode: codes for what is not a character");
    const auto near = encode("\xC3\x81" "frica \xE2\x80\x9C" "x\xE2\x80\x9D \xE4\xB8\x80", missing);
    check(decode(near) == "Africa \"x\" ?" && missing.find("\xC3\x81") != std::string::npos, "encode: the nearest, and named");
    missing.clear();
    encode("{ff01}{zz}", missing);
    check(missing == " {ff01} {zz}", "encode: the end code and bad codes refused");

    // A message file: built and read back, its layout as the disc's.
    auto m = messages({{100, "Hola"}, {101, "Adi\xC3\xB3s\nfin"}});
    m.workspace.assign(40, 0x5A);
    const auto file = build(m);
    check(file[0] == 2 && get32(file, 4) == (100u | uint32_t(2 + 2 + 1) << 16), "build: count, first entry");
    check(file[2] + (file[3] << 8) == int(file.size() - 40) && (file.size() - 40) % 4 == 0, "build: end of text");
    check(file[12] == 0x01 && file[13] == 0xFF && file[14] == 0x00 && file[15] == 0xFF, "build: a message's lead");
    Messages back;
    check(parse(file, back) && back.ids == m.ids && back.texts == m.texts && back.workspace == m.workspace, "parse: round trip");
    check(!parse({1, 0, 0, 0}, back), "parse: refuses a file shorter than its entries");

    // A translation laid over a disc: Spanish lacks "gedit/s01/s01", has "sys/menu"; English has both.
    const fs::path folder = fs::path(argv[0]).parent_path();
    const auto en1 = build(messages({{10, "Hello"}, {11, "Bye"}, {12, "Again"}}));
    const auto en2 = build(messages({{1, "Menu"}, {2, "Quit"}, {999, ""}}));
    const auto es2 = build(messages({{1, "Men\xC3\xBA"}, {999, ""}})); // lacks 2, as the disc's s25_6 lacks 100
    const auto other = std::vector<uint8_t>(3000, 7);
    const fs::path iso = disc(folder, {{"gedit\\s01\\s01_1.mes", en1}, {"data\\other.bin", other},
                                       {"sys\\menu_1.mes", en2}, {"sys\\menu_6.mes", es2}, {"sys\\plain.mes", en2}});
    {
        bozo::libs::DiscImage d;
        std::string error;
        check(d.open(iso.string(), error), "lay: the disc opens");
        bozo::text::Translation t;
        t.language = "es";
        t.files["gedit/s01/s01"] = {{"10", "Hola"}, {"12", "Otra vez"}, {"99", "x"}};
        t.files["SYS/MENU"] = {{"1", "Men\xC3\xBA nuevo"}, {"2", "Salir"}};
        t.files["sys/plain.mes"] = {{"1", "Llano"}};
        t.files["nowhere/file"] = {{"1", "x"}};
        Report r;
        check(lay(d, 6, 1, &t, r), "lay: done");
        check(r.added == 1 && r.replaced == 2 && r.messages == 5 && r.fallback == 1, "lay: counts");
        check(r.notes.size() == 2, "lay: a note for the missing message and the missing file");
        std::vector<uint8_t> bytes;
        uint32_t rec = 0;
        Messages got;
        check(archiveFile(d, "gedit\\s01\\s01_6.mes", bytes, rec) && rec == 5 && parse(bytes, got), "lay: the new file in the index");
        check(text(got, 10) == "Hola" && text(got, 11) == "Bye" && text(got, 12) == "Otra vez", "lay: translated, the rest English");
        check(archiveFile(d, "sys\\menu_6.mes", bytes, rec) && rec == 3 && parse(bytes, got) && text(got, 1) == "Men\xC3\xBA nuevo",
              "lay: the disc's own Spanish file, its message replaced");
        check(got.ids == std::vector<uint16_t>{1, 2, 999} && text(got, 2) == "Salir", "lay: a message English has, added in order");
        check(archiveFile(d, "sys\\plain.mes", bytes, rec) && parse(bytes, got) && text(got, 1) == "Llano", "lay: a file of no language");
        check(archiveFile(d, "data\\other.bin", bytes, rec) && bytes == other, "lay: other files where they were");
        check(archiveFile(d, "sys\\menu_1.mes", bytes, rec) && bytes == en2, "lay: English untouched");
    }
    {
        // No translation: the language's missing files only, as English.
        bozo::libs::DiscImage d;
        std::string error;
        d.open(iso.string(), error);
        Report r;
        std::vector<uint8_t> bytes;
        uint32_t rec = 0;
        check(lay(d, 6, 1, nullptr, r) && r.added == 1 && r.replaced == 0 && r.fallback == 3, "lay: without a translation");
        check(archiveFile(d, "gedit\\s01\\s01_6.mes", bytes, rec) && bytes == en1, "lay: the English file as it was");
        bozo::libs::DiscImage english;
        english.open(iso.string(), error);
        Report none;
        check(lay(english, 1, 1, nullptr, none) && !none.added && !none.replaced && english.overlaySectors() == 0,
              "lay: English with no translation lays nothing");
    }
    {
        bozo::libs::DiscImage d;
        std::string error, json;
        d.open(iso.string(), error);
        check(exportMessages(d, 1, json, error) && json.find("\"gedit/s01/s01\": {") != std::string::npos &&
                  json.find("\"11\": \"Bye\"") != std::string::npos && json.find("plain") == std::string::npos,
              "export: the language's files and messages");
        bozo::text::Translation t;
        const fs::path out = folder / "dc_text_test.json";
        std::ofstream(out, std::ios::binary) << json;
        check(bozo::text::load(out, t, error) && t.files.at("sys/menu").at("1") == "Menu", "export: a translation file");
        fs::remove(out);
    }
    fs::remove(iso);
    std::printf("%s (%d failures)\n", failures ? "FAILED" : "dc_text: all checks passed", failures);
    return failures ? 1 : 0;
}
