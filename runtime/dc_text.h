#pragma once
// The game's text and translation files (docs/TRANSLATIONS.md). Dark Cloud's text is in message files
// (<name>_<language code>.mes) in its archive, DATA.DAT, which DATA.HD2 indexes. A translation file
// (bozo/text/translation.h) gives messages new text; the port builds the message files it changes and lays them over
// the disc with a DATA.HD2 that points at them (DiscImage::addData / replaceFile), before the game reads DATA.HD2.
//
// A message file: u16 count, u16 end of text (bytes from the file's start), `count` entries of (u16 id, u16 where:
// the text's first unit is at unit where - count - 1 after the entries), then the text, 16-bit units: each message
// follows an 0xFF01 (end of the last) and an 0xFF00, and runs to the next 0xFF01. Then 31,752 bytes the game uses
// as work space. A unit 0xFDxx is a glyph of the font, 0xFF02 a space, 0xFF00 a line break, others are codes.
#include "bozo/text/translation.h"

#include <cstdint>
#include <string>
#include <vector>

namespace bozo::libs { class DiscImage; }

namespace dc::text
{
    // A translation's text in the game's units: characters as glyphs, "\n" as a line break, "{xxxx}" as the unit
    // 0xxxxx (the game's codes: pages, names, colours, button icons). A character the font lacks is written as the
    // nearest it has (an accent dropped), or '?', and named in `missing`.
    std::vector<uint16_t> encode(const std::string &utf8, std::string &missing);
    // The units as such text (what a translator starts from).
    std::string decode(const std::vector<uint16_t> &units);

    struct Messages
    {
        std::vector<uint16_t> ids;
        std::vector<std::vector<uint16_t>> texts; // each to its 0xFF01, excluded
        std::vector<uint8_t> workspace;           // the bytes after the text, kept as the file had them
    };
    bool parse(const std::vector<uint8_t> &file, Messages &out);
    std::vector<uint8_t> build(const Messages &messages);

    // What laying a translation did, for the log.
    struct Report
    {
        int replaced = 0, added = 0, messages = 0, fallback = 0; // fallback: messages left in the base language
        std::vector<std::string> notes;
    };

    // Lays the game's text for language `code` (LanguageCode, dc_language.h) over the disc: every message file of
    // the base language (`baseCode`, English: 1) that has no `code` twin on the disc is added, built from the base
    // file; then `translation`'s messages (it may be null) replace theirs in the `code` files. The disc must be open.
    // False, with the reason in the report, when the disc's archive cannot be read or the new index does not fit
    // the game's buffer; nothing is laid then.
    bool lay(bozo::libs::DiscImage &disc, uint32_t code, uint32_t baseCode, const bozo::text::Translation *translation,
             Report &report);

    // The message files of a language on the disc, as a translation file's "files" (for tools/dc_text.py's
    // template; the port does not use it itself).
    bool exportMessages(bozo::libs::DiscImage &disc, uint32_t code, std::string &json, std::string &error);
} // namespace dc::text
