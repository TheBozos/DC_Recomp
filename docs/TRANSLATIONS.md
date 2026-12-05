# Translations

Dark Cloud's text can come from translation files: plain UTF-8 JSON that anyone can write, fix and share. The port
uses them in two ways:

- **Spanish.** The USA disc carries the European release's Spanish text and menus next to its English, but 48 of
  Spanish's message files are missing from it: most of the story scenes after Norune, the dungeon events of Steve's
  last lessons, and the opening narration. The port builds those files when the game starts, from the English ones
  on your disc and the release's `translations/es.json`, a translation of them written for the port. No European disc
  is needed. A message the file does not have stays in English.
- **Your own.** A file can change any message of any of the game's languages, or add a language of its own (on top
  of one of the game's, for its menus and the text it does not translate).

## Where the files go

| Folder | What |
| --- | --- |
| `translations/` beside the game | The release's files (`es.json`). An update replaces them. |
| `translations/` in the user folder | Yours. Updates never touch them. On Windows: `%APPDATA%\DC_Recomp\translations` (from RecompLauncher: in its `recompdata` folder). |
| `--translations DIR` | One more folder, for a run (testing a file). |

The game reads them when it starts, in that order; for the same language, a later file's messages replace the
earlier ones'. A file that cannot be read is skipped, and its error (with the line) is in the game's log.

Choose the language as usual: the launcher's **Settings → Game language**, the game's **Options → Language**, or
`language = <key>` in `game.ini` (`--language <key>` for one run). A language a file adds is listed in the game's
**Options → Language**; the launcher lists the game's five.

## The format

```json
{
  "format": "bozo-translation-1",
  "game": "SCUS-97111",
  "language": "es",
  "name": "Español",
  "base": "",
  "author": "Who wrote it",
  "notes": "Anything players should know",
  "files": {
    "gedit/s01/s01": {
      "10101": "¿Qué? ¿Quién eres tú?\n¡Ajá! Tú...{ff03}Seguro que estás con el monstruo\nque arrasó la aldea.",
      "10102": "..."
    }
  }
}
```

- `language`: `en`, `fr`, `de`, `it`, `es`, or a key of your own (`pt`, `ca`...). A new key needs `base`: the game's
  language it starts from (its menus, item names and every message you do not give).
- `files`: the game's message files, by their name in the disc's archive without the language suffix:
  `gedit/s01/s01` is `gedit\s01\s01_<n>.mes`. Each holds messages by their number.
- A message's text:
  - `\n` is a line break, and `{ff03}` a new page (the player presses a button).
  - `{xxxx}` is one of the game's codes: a name, an item, a colour, a button icon, a choice. Keep every code of the
    original, in the same order.
  - A line holds about 40 characters, and a page 3 lines. The game does not wrap: text past the box's edge is cut.
  - The font has `A`-`Z`, `a`-`z`, `0`-`9`, the space, `' " ! ? & - % : , .` and `á é í ó ú ü ñ ¡ ¿ É Ó Ú Ñ à è ì
    ò ù â ê î ô û ä ö ç œ ß Ä Ö Ü Ç È Œ`. A character it lacks is shown as the nearest it has (`Á` as `A`, `“` as
    `"`) or `?`, and named in the log. There is no `Á`, `Í`, `;`, `(`, `)` or `…`.
- A file can give only some messages: the others keep the language's text. A number the language's file lacks but
  its base (English for the game's own languages) has is added: the USA disc's Spanish `gedit\s25\s25_6.mes` keeps
  its one choice as message 155 where the game asks for 100, and `es.json` gives 100.

### Starting a translation

Export a language's text from your own disc and edit it:

```powershell
& "<game folder>\dc.exe" --elf "<game folder>\SCUS_971.11" --iso "<game folder>\disc.iso" --export-text en english.json
```

Set `language`, `name` and `base` (for a new language), translate the messages you want, delete the ones you do not
change if you like, and put the file in the user folder's `translations/`.

### What it cannot change

Text that is drawn as pictures stays as the disc has it: the dungeon names shown when you enter a floor, the title
screen, and the menus' pictures. The menus' words come from the language's own menu files on the disc
(`commenu/a_<lang>`), so a new language uses its base's menus.

Item names and the menus' short texts (`meswin/system`, `meswin/sysarticle`, `meswin/system14`) are message files
like the rest, but the game draws them with another font. Its letters, digits and punctuation are the dialogue's,
but where the dialogue font has its accented letters, this one has pairs of letters that save width (the European
names use them: in `GenioLámpara` one glyph is `ám`, in `Puñal` one is `ña`). Those pairs are not mapped, so an
accented letter in these files shows as some other pair: write them without accents, or leave them out. An export
shows the pairs as `{fdxx}` codes, and they stay as they are when the file is read back.

## How it works

`runtime/dc_text.cpp` (and BozoEngine's `bozo/text/translation.h` for the files, `DiscImage::addData` /
`replaceFile` for the disc):

1. Before the game's first frame, the port reads the disc's archive index, `DATA.HD2`.
2. For the chosen language (LanguageCode, `runtime/dc_language.h`), every English message file without a twin in
   that language is built from the English one, and the translation file's messages replace theirs in the
   language's files.
3. The files built are laid after the disc's last sector, and a new `DATA.HD2` with their records (changed ones
   repointed, new ones added after the disc's) replaces the disc's. The game reads its index from it as from the
   disc; nothing is written to the disc image.

The game reads `DATA.HD2` into a 0x4B020-byte buffer on its stack and builds its names' tree in 0x40000 bytes; the
port checks both before it lays anything (Spanish's 48 files take 3 KB of the first and 1.3 KB of the second).
