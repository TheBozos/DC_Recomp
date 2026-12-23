#!/usr/bin/env python3
"""Offline conversion of Dark Cloud's 8-bit textures into a native store, from the user's own disc files.

DC enters its textures from IMG archives (CTextureManager::EnterIMGFile, 0x132BA0): "IMG\\0", a count, then 0x30-byte
entries (name, + 0x20 the offset of a TIM2 picture). Twice as many sit in the same directory under "IM2\\0" (the map
pieces' textures among them). EnterTexture (0x1313B0) keeps 8-bit pictures in GS memory order
(Conv8to32: the game sends them as a CT32 image of half the width), so the native adapter does not decode those at
runtime (BaldHuman's rule: no GS layout function in the game; texels in GS order only through an offline conversion).
This tool reads the same pictures from the disc (TIM2: 8-bit indices, a 256-colour CT32 palette): plain in IMG
archives; in GS memory order in IM2 ones (EnterIMGFile tells EnterTexture they are already converted, and it copies
them unchanged), which tools/gs_layout.py resolves here, offline. It writes them to a store the adapter loads at
startup, keyed by the record's name, size and palette.

  tools/dc_texconv.py <game dir with DATA.HD2 / DATA.DAT> <output file, e.g. build/textures/dc_textures.bin>

Store: "DCTX", version 3, count; per texture: name (32 bytes), width, height (u16), palette hash (u32, FNV-1a 32 of
the 1024 palette bytes as the disc holds them, as EnterTexture copies them into the record), offset (u32), texel CRC
(u32, CRC-32 of all the texels in GS order, as EnterTexture leaves them in main memory: one name can hold many
pictures with the same palette and size, 14 of Toan's 256 x 128 expression sheets among them, all alike in their
first rows), then at the offset the palette as RGBA8 (256 x 4, alpha 0x80 = 255, CSM1 entry order resolved) and
width x height indices.

The disc holds 8,990 of these pictures, 3,501 of them distinct. A first pass over the files finds the distinct ones (a
picture's key needs its GS-order CRC only, which an IM2 picture has as it is), a second one reads and converts those
straight into the store: little memory, and no work on the copies. The store takes its name once it is whole.
Generated from the user's disc: never committed.
"""
import os
import struct
import sys
import zlib

from functools import lru_cache
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from gs_layout import twiddled8, untwiddle8

# The first pass' share of the progress: its share of the time.
SCAN_PERCENT = 75


@lru_cache(maxsize=4096)
def fnv1a32(data):
    h = 0x811C9DC5
    for b in data:
        h = ((h ^ b) * 0x01000193) & 0xFFFFFFFF
    return h


ALPHA = bytes(255 if a >= 0x80 else a * 2 for a in range(256))


def rgba8(raw_palette):
    """The disc's 1024 palette bytes as RGBA8 in entry order, alpha 0x80 = 255."""
    # The GS reads a 256-colour CT32 palette stored as a 16 x 16 image with entries 8-15 and 16-23 of each 32 swapped.
    palette = bytearray(raw_palette)
    for i in range(0, 1024, 32 * 4):
        palette[i + 32:i + 64] = raw_palette[i + 64:i + 96]
        palette[i + 64:i + 96] = raw_palette[i + 32:i + 64]
    palette[3::4] = palette[3::4].translate(ALPHA)
    return palette


def archives(blob):
    """Offsets of the "IMG\0" and "IM2\0" magics in a file."""
    for magic in (b'IMG\x00', b'IM2\x00'):
        pos = 0
        while True:
            k = blob.find(magic, pos)
            if k < 0:
                break
            pos = k + 4
            yield k


def pictures(blob):
    """Each (name, TIM2 picture offset) of every IMG / IM2 archive in a file (standalone or embedded).

    IM2 ("IM2\0") is the same directory under another magic; the map pieces' textures (s140101...) are kept in them."""
    for k in sorted(archives(blob)):
        if k % 16 or k + 0x10 > len(blob):
            continue
        count = struct.unpack_from('<I', blob, k + 4)[0]
        if not 0 < count < 2000 or k + 0x10 + count * 0x30 > len(blob):
            continue
        for e in range(count):
            entry = k + 0x10 + e * 0x30
            name = blob[entry:entry + 0x20].split(b'\x00')[0]
            picture = k + struct.unpack_from('<I', blob, entry + 0x20)[0]
            if name and picture + 0x30 <= len(blob) and blob[picture:picture + 4] == b'TIM2':
                yield name, picture, blob[k:k + 4] == b'IM2\x00'


def locate(blob, picture):
    """An 8-bit TIM2 picture as (width, height, offset of its texels, offset of its palette), or None."""
    header = picture + 0x10
    image_size = struct.unpack_from('<I', blob, header + 0x08)[0]
    header_size = struct.unpack_from('<H', blob, header + 0x0C)[0]
    clut_colours = struct.unpack_from('<H', blob, header + 0x0E)[0]
    clut_type, image_type = blob[header + 0x12], blob[header + 0x13]
    width, height = struct.unpack_from('<HH', blob, header + 0x14)
    if image_type != 5 or clut_colours < 256 or (clut_type & 0x3F) != 3 or width == 0 or height == 0:
        return None
    pixels = header + header_size
    clut = pixels + image_size
    if clut + 1024 > len(blob) or pixels + width * height > len(blob):
        return None
    return width, height, pixels, clut


class Progress:
    """The TEXTURE_PROGRESS lines tools/dc_build.py reads (texture_percent): each whole percent once, going up."""

    def __init__(self, wanted):
        self.wanted, self.last = wanted, -1

    def at(self, percent):
        if self.wanted and percent > self.last:
            print(f'TEXTURE_PROGRESS {percent}', flush=True)
            self.last = percent


def distinct_pictures(index, dat, progress):
    """The distinct 8-bit pictures of the disc's files, in their order: (key, offset of the texels in DATA.DAT, offset
    of the palette, whether the texels are in GS order), the key being (name, width, height, palette hash, texel CRC)."""
    files = [struct.unpack_from('<8I', index, i * 32)[4:6] for i in range(struct.unpack_from('<I', index, 0)[0] // 32)]
    files = [(offset, size) for offset, size in files if 0 < size <= 64 * 1024 * 1024]
    total, done = sum(size for _, size in files), 0
    store = {}
    for offset, size in files:
        progress.at(done * SCAN_PERCENT // total)
        done += size
        dat.seek(offset)
        blob = dat.read(size)
        for name, picture, twiddled in pictures(blob):
            found = locate(blob, picture)
            if not found:
                continue
            width, height, pixels, clut = found
            texels = blob[pixels:pixels + width * height]
            # IM2: the texels are in GS memory order on the disc (EnterIMGFile passes EnterTexture its "already
            # converted" flag for that magic, and EnterTexture copies them instead of running Conv8to32).
            texel_hash = zlib.crc32(texels if twiddled else twiddled8(texels, width, height))
            key = (name, width, height, fnv1a32(blob[clut:clut + 1024]), texel_hash)
            store.setdefault(key, (offset + pixels, offset + clut, twiddled))
    return [(key, *place) for key, place in store.items()]


def write_store(f, store, dat, progress):
    f.write(struct.pack('<4sII', b'DCTX', 3, len(store)))
    offset = 12 + len(store) * 48
    for (name, width, height, palette_hash, texel_hash), _, _, _ in store:
        f.write(struct.pack('<32sHHIII', name, width, height, palette_hash, offset, texel_hash))
        offset += 1024 + width * height
    for (_, width, height, _, _), pixels, clut, twiddled in store:
        progress.at(SCAN_PERCENT + f.tell() * (100 - SCAN_PERCENT) // (offset + 1))
        dat.seek(pixels)
        texels = dat.read(width * height)
        dat.seek(clut)
        f.write(rgba8(dat.read(1024)))
        f.write(untwiddle8(texels, width, height) if twiddled else texels)


def main():
    wanted = len(sys.argv) == 4 and sys.argv[3] == '--progress'
    if len(sys.argv) != 3 and not wanted:
        print(__doc__)
        return 1
    game, out = sys.argv[1], sys.argv[2]
    with open(f'{game}/DATA.HD2', 'rb') as f:
        index = f.read()
    progress = Progress(wanted)
    progress.at(0)
    # Under another name until it is whole: a setup stopped half-way never leaves a store that looks finished.
    part = out + '.part'
    try:
        with open(f'{game}/DATA.DAT', 'rb') as dat:
            store = distinct_pictures(index, dat, progress)
            with open(part, 'wb') as f:
                write_store(f, store, dat, progress)
        os.replace(part, out)
    except BaseException:
        if os.path.exists(part):
            os.remove(part)
        raise
    progress.at(100)
    print(f'{len(store)} 8-bit textures -> {out}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
