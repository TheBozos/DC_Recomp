#include "dc_text.h"

#include "bozo/libs/cd.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>

namespace dc::text
{
    namespace
    {
        // The font's glyphs (unit 0xFD00 + index) as characters. Read off the disc's own text in its five languages;
        // the glyphs not named here (button icons, signs whose meaning is not certain) stay codes, "{fdxx}".
        struct Glyph { uint8_t index; char32_t c; };
        const std::vector<Glyph> &glyphs()
        {
            static const std::vector<Glyph> list = []
            {
                std::vector<Glyph> g;
                for (int i = 0; i < 26; ++i)
                {
                    g.push_back({uint8_t(0x21 + i), char32_t('A' + i)});
                    g.push_back({uint8_t(0x3B + i), char32_t('a' + i)});
                }
                for (int i = 0; i < 10; ++i)
                    g.push_back({uint8_t(0x6F + i), char32_t('0' + i)});
                const Glyph more[] = {
                    {0x55, U'\''}, {0x57, U'"'}, {0x58, U'!'}, {0x59, U'?'}, {0x5B, U'&'}, {0x5D, U'-'}, {0x60, U'%'},
                    {0x6B, U':'}, {0x6C, U','}, {0x6D, U'.'}, {0x79, U'\u0153'}, {0x7A, U'\u00A1'}, {0x7B, U'\u00BF'}, {0x7C, U'\u00C4'},
                    {0x7D, U'\u00C7'}, {0x7E, U'\u00C8'}, {0x7F, U'\u00C9'}, {0x80, U'\u00D6'}, {0x81, U'\u00DC'}, {0x82, U'\u00DF'}, {0x83, U'\u00E0'},
                    {0x84, U'\u00E1'}, {0x85, U'\u00E2'}, {0x86, U'\u00E4'}, {0x87, U'\u00E7'}, {0x88, U'\u00E8'}, {0x89, U'\u00E9'}, {0x8A, U'\u00EA'},
                    {0x8C, U'\u00EC'}, {0x8D, U'\u00ED'}, {0x8E, U'\u00EE'}, {0x8F, U'\u00EF'}, {0x90, U'\u00F1'}, {0x91, U'\u00F2'}, {0x92, U'\u00F3'},
                    {0x93, U'\u00F4'}, {0x94, U'\u00F6'}, {0x95, U'\u00F9'}, {0x96, U'\u00FA'}, {0x97, U'\u00FB'}, {0x98, U'\u00FC'}, {0x99, U'\u00DA'},
                    {0x9B, U'\u0152'}, {0x9C, U'\u00D3'}, {0xAC, U'\u00D1'}};
                g.insert(g.end(), std::begin(more), std::end(more));
                return g;
            }();
            return list;
        }

        // What a character the font lacks is written as.
        std::u32string nearest(char32_t c)
        {
            static const std::map<char32_t, std::u32string> map = {
                {U'\u00C1', U"A"}, {U'\u00C0', U"A"}, {U'\u00C2', U"A"}, {U'\u00CD', U"I"}, {U'\u00CC', U"I"}, {U'\u00CE', U"I"}, {U'\u00CF', U"I"},
                {U'\u00D2', U"O"}, {U'\u00D4', U"O"}, {U'\u00D9', U"U"}, {U'\u00DB', U"U"}, {U'\u00CA', U"E"}, {U'\u00CB', U"E"}, {U'\u00EB', U"e"},
                {U'\u00E3', U"a"}, {U'\u00F5', U"o"}, {U'\u00C3', U"A"}, {U'\u00D5', U"O"}, {U'\u00E5', U"a"}, {U'\u00F8', U"o"}, {U'\u00E6', U"ae"},
                {U'\u2018', U"'"}, {U'\u2019', U"'"}, {U'\u201A', U"'"}, {U'`', U"'"}, {U'\u00B4', U"'"}, {U'\u201C', U"\""}, {U'\u201D', U"\""},
                {U'\u201E', U"\""}, {U'\u00AB', U"\""}, {U'\u00BB', U"\""}, {U'\u2026', U"..."}, {U'\u2013', U"-"}, {U'\u2014', U"-"},
                {U'\u00A0', U" "}, {U'\t', U" "}};
            if (const auto it = map.find(c); it != map.end())
                return it->second;
            return U"?";
        }

        uint32_t word(const uint8_t *p) { return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24; }
        void put16(std::vector<uint8_t> &d, size_t at, uint16_t v) { d[at] = uint8_t(v); d[at + 1] = uint8_t(v >> 8); }
        void put32(std::vector<uint8_t> &d, size_t at, uint32_t v) { for (int i = 0; i < 4; ++i) d[at + i] = uint8_t(v >> (8 * i)); }

        std::string lower(std::string s)
        {
            for (char &c : s) c = c == '/' ? '\\' : char(std::tolower(static_cast<unsigned char>(c)));
            return s;
        }

        constexpr uint16_t kEnd = 0xFF01, kLine = 0xFF00, kSpace = 0xFF02;
        constexpr size_t kWorkspace = 31752;   // the bytes after a message file's text
        // InitCDFile (0x13F210) reads DATA.HD2 into its stack frame, 0x4B050 bytes from sp + 0x30; create_word_tree
        // (0x13EFD0) builds the names' tree in 0x40000 bytes at 0x1C7B0C0. Neither checks: an index past them would
        // overwrite the game's memory.
        constexpr size_t kIndexLimit = 0x4B050 - 0x30 - 0x100, kTreeLimit = 0x40000 - 0x1000;

        // The disc's archive: DATA.HD2's records (32 bytes: name offset, 3 words, offset in DATA.DAT, size, first
        // sector, sectors) and DATA.DAT's first sector.
        struct Archive
        {
            std::vector<uint8_t> index;
            uint32_t data = 0, count = 0;
            std::map<std::string, uint32_t> byName; // lower case, backslashes
            std::string name(uint32_t i) const
            {
                const uint32_t at = word(&index[i * 32]);
                if (at >= index.size()) return {};
                const auto nul = std::find(index.begin() + at, index.end(), uint8_t(0));
                return std::string(index.begin() + at, nul);
            }
        };

        bool readArchive(bozo::libs::DiscImage &disc, Archive &a, std::string &error)
        {
            uint32_t lbn = 0, bytes = 0, dataBytes = 0;
            if (!disc.findFile("\\DATA.HD2;1", lbn, bytes) || !disc.findFile("\\DATA.DAT;1", a.data, dataBytes) || bytes < 32)
            {
                error = "the disc has no DATA.HD2 / DATA.DAT";
                return false;
            }
            std::vector<uint8_t> sectors(size_t((bytes + 2047) / 2048) * 2048);
            if (!disc.read(lbn, uint32_t(sectors.size() / 2048), sectors.data()))
            {
                error = "DATA.HD2 cannot be read";
                return false;
            }
            a.index.assign(sectors.begin(), sectors.begin() + bytes);
            a.count = word(&a.index[0]) / 32;
            if (!a.count || a.count * 32 > bytes)
            {
                error = "DATA.HD2 is not the archive's index";
                return false;
            }
            for (uint32_t i = 0; i < a.count; ++i)
                a.byName.emplace(lower(a.name(i)), i);
            return true;
        }

        bool readFile(bozo::libs::DiscImage &disc, const Archive &a, uint32_t i, std::vector<uint8_t> &out)
        {
            const uint8_t *r = &a.index[i * 32];
            const uint32_t offset = word(r + 16), size = word(r + 20);
            if (offset % 2048 || size > 16u << 20) return false;
            std::vector<uint8_t> sectors(size_t((size + 2047) / 2048) * 2048);
            if (!sectors.empty() && !disc.read(a.data + offset / 2048, uint32_t(sectors.size() / 2048), sectors.data()))
                return false;
            out.assign(sectors.begin(), sectors.begin() + size);
            return true;
        }

        // The bytes create_word_tree takes for these names: a 16-byte node per distinct path prefix with its last
        // part's name, and its root.
        size_t treeBytes(const std::vector<std::string> &names)
        {
            std::set<std::string> seen;
            size_t total = 16;
            for (const auto &name : names)
            {
                const std::string path = lower(name);
                for (size_t at = 0;;)
                {
                    const size_t end = path.find('\\', at);
                    const std::string prefix = path.substr(0, end);
                    if (seen.insert(prefix).second)
                        total += 16 + (end == std::string::npos ? path.size() : end) - at + 1;
                    if (end == std::string::npos) break;
                    at = end + 1;
                }
            }
            return total;
        }

        std::string suffix(uint32_t code) { return "_" + std::to_string(code) + ".mes"; }
    } // namespace

    std::vector<uint16_t> encode(const std::string &utf8, std::string &missing)
    {
        std::vector<uint16_t> out;
        std::u32string text;
        if (!bozo::text::decodeUtf8(utf8, text))
        {
            missing += " (not UTF-8)";
            return out;
        }
        static const std::map<char32_t, uint8_t> byChar = []
        {
            std::map<char32_t, uint8_t> m;
            for (const Glyph &g : glyphs()) m.emplace(g.c, g.index);
            return m;
        }();
        const auto one = [&](char32_t c) -> bool
        {
            if (c == U' ') { out.push_back(kSpace); return true; }
            if (c == U'\n') { out.push_back(kLine); return true; }
            if (const auto it = byChar.find(c); it != byChar.end()) { out.push_back(uint16_t(0xFD00 | it->second)); return true; }
            return false;
        };
        for (size_t i = 0; i < text.size(); ++i)
        {
            const char32_t c = text[i];
            if (c == U'{')
            {
                const size_t close = text.find(U'}', i);
                uint32_t value = 0;
                bool ok = close != std::u32string::npos && close - i == 5;
                for (size_t k = i + 1; ok && k < close; ++k)
                {
                    const char32_t h = text[k];
                    const int d = h >= '0' && h <= '9' ? int(h - '0') : h >= 'a' && h <= 'f' ? int(h - 'a' + 10) : h >= 'A' && h <= 'F' ? int(h - 'A' + 10) : -1;
                    ok = d >= 0;
                    value = value * 16 + uint32_t(d);
                }
                if (ok && value != kEnd)
                {
                    out.push_back(uint16_t(value));
                    i = close;
                    continue;
                }
                // Not a code (or the end code, which would cut the message): named, and a '?' for it.
                const bool group = close != std::u32string::npos && close - i <= 8;
                missing += " " + bozo::text::encodeUtf8(text.substr(i, group ? close - i + 1 : 1));
                out.push_back(uint16_t(0xFD00 | 0x59));
                if (group) i = close;
                continue;
            }
            if (one(c)) continue;
            std::string name = bozo::text::encodeUtf8(std::u32string(1, c));
            if (missing.find(" " + name) == std::string::npos) missing += " " + name;
            for (const char32_t n : nearest(c))
                if (!one(n)) out.push_back(uint16_t(0xFD00 | 0x59));
        }
        return out;
    }

    std::string decode(const std::vector<uint16_t> &units)
    {
        static const std::map<uint8_t, char32_t> byIndex = []
        {
            std::map<uint8_t, char32_t> m;
            for (const Glyph &g : glyphs()) m.emplace(g.index, g.c);
            return m;
        }();
        std::u32string out;
        char code[8];
        for (const uint16_t u : units)
        {
            if (u == kSpace) { out += U' '; continue; }
            if (u == kLine) { out += U'\n'; continue; }
            if ((u >> 8) == 0xFD)
                if (const auto it = byIndex.find(uint8_t(u)); it != byIndex.end()) { out += it->second; continue; }
            std::snprintf(code, sizeof code, "{%04x}", u);
            for (const char *p = code; *p; ++p) out += char32_t(*p);
        }
        return bozo::text::encodeUtf8(out);
    }

    bool parse(const std::vector<uint8_t> &file, Messages &out)
    {
        if (file.size() < 4) return false;
        const uint32_t count = file[0] | file[1] << 8, end = file[2] | file[3] << 8;
        const size_t base = 4 + 4 * size_t(count);
        if (base > file.size() || end < base || end > file.size()) return false;
        out = {};
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint8_t *e = &file[4 + 4 * i];
            const uint16_t id = uint16_t(e[0] | e[1] << 8);
            const int32_t where = int16_t(e[2] | e[3] << 8);
            const int64_t first = int64_t(where) - count - 1; // in units after the entries
            if (first < 0 || base + 2 * size_t(first) > end) return false;
            std::vector<uint16_t> text;
            for (size_t at = base + 2 * size_t(first); at + 1 < end; at += 2)
            {
                const uint16_t u = uint16_t(file[at] | file[at + 1] << 8);
                if (u == kEnd) break;
                text.push_back(u);
            }
            out.ids.push_back(id);
            out.texts.push_back(std::move(text));
        }
        out.workspace.assign(file.begin() + end, file.end());
        return true;
    }

    std::vector<uint8_t> build(const Messages &m)
    {
        const size_t count = m.ids.size(), base = 4 + 4 * count;
        std::vector<uint16_t> text;
        std::vector<uint8_t> file(base, 0);
        put16(file, 0, uint16_t(count));
        for (size_t i = 0; i < count; ++i)
        {
            text.push_back(kEnd);
            text.push_back(kLine);
            put16(file, 4 + 4 * i, m.ids[i]);
            put16(file, 6 + 4 * i, uint16_t(text.size() + count + 1));
            text.insert(text.end(), m.texts[i].begin(), m.texts[i].end());
        }
        text.push_back(kEnd);
        for (const uint16_t u : text) { file.push_back(uint8_t(u)); file.push_back(uint8_t(u >> 8)); }
        // The end of the text, as the disc's files have it: after a zero unit, at a multiple of 4.
        file.resize((file.size() + 2 + 3) / 4 * 4, 0);
        put16(file, 2, uint16_t(file.size()));
        if (m.workspace.empty())
            file.resize(file.size() + kWorkspace, 0);
        else
            file.insert(file.end(), m.workspace.begin(), m.workspace.end());
        return file;
    }

    bool lay(bozo::libs::DiscImage &disc, uint32_t code, uint32_t baseCode, const bozo::text::Translation *translation,
             Report &report)
    {
        Archive a;
        std::string error;
        if (!readArchive(disc, a, error)) { report.notes.push_back(error); return false; }

        // The language's message files: name (as the index has it) -> the base file it is built from when the disc
        // lacks it (or none).
        struct Target { std::string name, key; int32_t index = -1, from = -1, base = -1; };
        std::map<std::string, Target> targets; // by key: the name without "_<code>.mes", lower case
        const std::string baseEnd = suffix(baseCode), end = suffix(code);
        for (uint32_t i = 0; i < a.count; ++i)
        {
            const std::string name = a.name(i), low = lower(name);
            if (low.size() <= baseEnd.size() || low.compare(low.size() - baseEnd.size(), baseEnd.size(), baseEnd)) continue;
            // dun\message\old_data holds development leftovers the game never reads (steeb07_1.mes is one).
            if (low.find("\\old_data\\") != std::string::npos) continue;
            const std::string key = low.substr(0, low.size() - baseEnd.size());
            Target t;
            t.key = key;
            t.base = int32_t(i);
            if (const auto twin = a.byName.find(key + end); twin != a.byName.end())
                t.name = a.name(twin->second), t.index = int32_t(twin->second);
            else
                t.name = name.substr(0, name.size() - baseEnd.size()) + end, t.from = int32_t(i);
            targets.emplace(key, t);
        }
        // Files of no language ("<name>.mes") a translation names.
        std::map<std::string, std::map<std::string, std::string>> messages; // key -> message -> text
        if (translation)
            for (const auto &[file, list] : translation->files)
            {
                std::string key = lower(file);
                if (key.size() > 4 && key.compare(key.size() - 4, 4, ".mes") == 0) key.resize(key.size() - 4);
                if (!targets.count(key))
                {
                    if (const auto plain = a.byName.find(key + ".mes"); plain != a.byName.end())
                        targets.emplace(key, Target{a.name(plain->second), key, int32_t(plain->second), -1, -1});
                    else
                    {
                        report.notes.push_back("\"" + file + "\": no such message file");
                        continue;
                    }
                }
                messages[key].insert(list.begin(), list.end());
            }

        // Build what changes.
        struct Laid { std::string name; int32_t index; std::vector<uint8_t> bytes; };
        std::vector<Laid> laid;
        for (auto &[key, t] : targets)
        {
            const auto wanted = messages.find(key);
            if (t.from < 0 && wanted == messages.end()) continue; // on the disc, unchanged
            std::vector<uint8_t> bytes;
            Messages m;
            if (!readFile(disc, a, uint32_t(t.from >= 0 ? t.from : t.index), bytes) || !parse(bytes, m))
            {
                report.notes.push_back(t.name + ": cannot be read as a message file");
                continue;
            }
            // The base language's ids: a message the language's file lacks but its base has can be added (the USA
            // disc's gedit\s25\s25_6.mes holds its one choice as message 155, where the game asks for 100).
            Messages base;
            if (wanted != messages.end() && t.from < 0 && t.base >= 0)
            {
                std::vector<uint8_t> baseBytes;
                if (!readFile(disc, a, uint32_t(t.base), baseBytes) || !parse(baseBytes, base)) base = Messages{};
            }
            std::set<std::string> given;
            if (wanted != messages.end())
                for (const auto &[id, text] : wanted->second)
                {
                    char *stop = nullptr;
                    const long value = std::strtol(id.c_str(), &stop, 10);
                    const bool valid = !id.empty() && !*stop && value >= 0 && value <= 0xFFFF;
                    const bool has = valid && std::find(m.ids.begin(), m.ids.end(), uint16_t(value)) != m.ids.end();
                    const bool inBase = valid && std::find(base.ids.begin(), base.ids.end(), uint16_t(value)) != base.ids.end();
                    if (!has && !inBase)
                    {
                        report.notes.push_back(t.name + ": no message " + id);
                        continue;
                    }
                    std::string missing;
                    auto units = encode(text, missing);
                    if (!missing.empty())
                        report.notes.push_back(t.name + " message " + id + ": not in the font:" + missing);
                    if (!has)
                    {
                        // Added in id order, before the first greater one (the files end with 999).
                        size_t k = 0;
                        while (k < m.ids.size() && m.ids[k] < uint16_t(value)) ++k;
                        m.ids.insert(m.ids.begin() + std::ptrdiff_t(k), uint16_t(value));
                        m.texts.insert(m.texts.begin() + std::ptrdiff_t(k), units);
                    }
                    // Every message with that id (a file may repeat one).
                    for (size_t k = 0; k < m.ids.size(); ++k)
                        if (m.ids[k] == uint16_t(value)) m.texts[k] = units;
                    given.insert(id);
                    ++report.messages;
                }
            if (t.from >= 0)
                report.fallback += int(m.ids.size() - std::min(m.ids.size(), given.size()));
            laid.push_back({t.name, t.index, build(m)});
        }
        if (laid.empty()) return true;

        // The new index: changed records point at the laid data; new ones follow the disc's, their names after the
        // disc's names.
        std::vector<std::string> names;
        for (uint32_t i = 0; i < a.count; ++i) names.push_back(a.name(i));
        size_t added = 0, addedNames = 0;
        for (const Laid &l : laid)
            if (l.index < 0) { ++added; addedNames += l.name.size() + 1; names.push_back(l.name); }
        const size_t indexBytes = a.index.size() + added * 32 + addedNames;
        if (indexBytes > kIndexLimit || treeBytes(names) > kTreeLimit)
        {
            report.notes.push_back("the game's file index would not fit its buffers: no text laid");
            return false;
        }
        std::vector<uint8_t> index(a.count * 32);
        std::memcpy(index.data(), a.index.data(), index.size());
        const uint32_t shift = uint32_t(added * 32);
        for (uint32_t i = 0; i < a.count; ++i) put32(index, i * 32, word(&index[i * 32]) + shift);
        std::vector<uint8_t> nameBlock(a.index.begin() + a.count * 32, a.index.end());
        for (const Laid &l : laid)
        {
            const uint32_t sector = disc.addData(l.bytes) - a.data;
            std::vector<uint8_t> rec(32, 0);
            if (l.index >= 0)
                std::memcpy(rec.data(), &a.index[size_t(l.index) * 32], 32), ++report.replaced;
            else
                ++report.added;
            put32(rec, 16, sector * 2048);
            put32(rec, 20, uint32_t(l.bytes.size()));
            put32(rec, 24, sector);
            put32(rec, 28, uint32_t((l.bytes.size() + 2047) / 2048));
            if (l.index >= 0)
            {
                put32(rec, 0, word(&index[size_t(l.index) * 32]));
                std::memcpy(&index[size_t(l.index) * 32], rec.data(), 32);
            }
            else
            {
                put32(rec, 0, uint32_t(a.count * 32 + shift + nameBlock.size()));
                index.insert(index.end(), rec.begin(), rec.end());
                nameBlock.insert(nameBlock.end(), l.name.begin(), l.name.end());
                nameBlock.push_back(0);
            }
        }
        index.insert(index.end(), nameBlock.begin(), nameBlock.end());
        disc.replaceFile("\\DATA.HD2;1", index);
        return true;
    }

    bool exportMessages(bozo::libs::DiscImage &disc, uint32_t code, std::string &json, std::string &error)
    {
        Archive a;
        if (!readArchive(disc, a, error)) return false;
        const auto quote = [](const std::string &s)
        {
            std::string q = "\"";
            for (const char c : s)
            {
                if (c == '"' || c == '\\') q += '\\', q += c;
                else if (c == '\n') q += "\\n";
                else q += c;
            }
            return q + "\"";
        };
        const std::string end = suffix(code);
        std::map<std::string, uint32_t> files; // key (forward slashes, the index's case) -> record
        for (uint32_t i = 0; i < a.count; ++i)
        {
            const std::string name = a.name(i), low = lower(name);
            if (low.size() > end.size() && low.compare(low.size() - end.size(), end.size(), end) == 0)
            {
                std::string key = name.substr(0, name.size() - end.size());
                std::replace(key.begin(), key.end(), '\\', '/');
                files.emplace(key, i);
            }
        }
        json = "{\n  \"format\": \"bozo-translation-1\",\n  \"game\": \"SCUS-97111\",\n  \"language\": \"xx\",\n"
               "  \"name\": \"\",\n  \"base\": \"\",\n  \"files\": {";
        bool firstFile = true;
        for (const auto &[key, i] : files)
        {
            std::vector<uint8_t> bytes;
            Messages m;
            if (!readFile(disc, a, i, bytes) || !parse(bytes, m) || m.ids.empty()) continue;
            json += std::string(firstFile ? "" : ",") + "\n    " + quote(key) + ": {";
            firstFile = false;
            std::set<uint16_t> seen;
            bool firstMessage = true;
            for (size_t k = 0; k < m.ids.size(); ++k)
            {
                if (!seen.insert(m.ids[k]).second) continue;
                json += std::string(firstMessage ? "" : ",") + "\n      \"" + std::to_string(m.ids[k]) + "\": " + quote(decode(m.texts[k]));
                firstMessage = false;
            }
            json += "\n    }";
        }
        json += "\n  }\n}\n";
        return true;
    }
} // namespace dc::text
