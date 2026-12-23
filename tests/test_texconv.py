"""tools/dc_texconv.py and tools/gs_layout.py on made-up pictures (never the game's): python -I tests/test_texconv.py"""
import random
import struct
import subprocess
import sys
import tempfile
import unittest
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import dc_texconv  # noqa: E402
import gs_layout  # noqa: E402


def noise(seed, size):
    return random.Random(seed).randbytes(size)


def tim2(width, height, texels, palette, image_type=5):
    header = struct.pack('<IIIHHBBBBHH', 0, len(palette), len(texels), 0x30, 256, 0, 1, 3, image_type, width, height)
    return b'TIM2'.ljust(0x10, b'\0') + header.ljust(0x30, b'\0') + texels + palette


def archive(magic, entries):
    """An IMG / IM2 archive of (name, picture)."""
    table, data, start = b'', b'', 0x10 + len(entries) * 0x30
    for name, picture in entries:
        table += name.ljust(0x20, b'\0') + struct.pack('<I', start + len(data)).ljust(0x10, b'\0')
        data += picture
    whole = (magic + struct.pack('<I', len(entries))).ljust(0x10, b'\0') + table + data
    return whole.ljust((len(whole) + 15) // 16 * 16, b'\0')


def expected_palette(raw):
    """The palette entry by entry, as the store's description has it."""
    out = b''
    for i in range(256):
        r, g, b, a = raw[((i & 0xE7) | (i & 8) << 1 | (i & 16) >> 1) * 4:][:4]
        out += bytes((r, g, b, 255 if a >= 0x80 else a * 2))
    return out


def fnv(data):
    h = 0x811C9DC5
    for b in data:
        h = (h ^ b) * 0x01000193 & 0xFFFFFFFF
    return h


class LayoutTests(unittest.TestCase):
    def test_strided_copies_match_the_addresses(self):
        # Page (128 x 64) and block edges, one GS column, a height that ends on an even column (260), wide pictures.
        for width, height in ((16, 4), (16, 8), (32, 32), (48, 12), (64, 64), (128, 64), (128, 128), (144, 68),
                              (256, 20), (384, 192), (640, 224), (512, 260)):
            with self.subTest(width=width, height=height):
                self.assertTrue(gs_layout.whole_cells(width, height))
                data = noise(width * 1000 + height, width * height)
                self.assertEqual(gs_layout.untwiddle8(data, width, height),
                                 gs_layout.untwiddle8_by_address(data, width, height))
                self.assertEqual(gs_layout.twiddled8(data, width, height),
                                 gs_layout.twiddled8_by_address(data, width, height))

    def test_other_sizes_go_by_address(self):
        for width, height in ((8, 8), (24, 16), (20, 6), (16, 2)):
            with self.subTest(width=width, height=height):
                self.assertFalse(gs_layout.whole_cells(width, height))
                data = noise(width, width * height)
                self.assertEqual(gs_layout.untwiddle8(data, width, height),
                                 gs_layout.untwiddle8_by_address(data, width, height))
                self.assertEqual(gs_layout.twiddled8(data, width, height),
                                 gs_layout.twiddled8_by_address(data, width, height))


class StoreTests(unittest.TestCase):
    def convert(self, folder, files):
        """The store the tool makes of a disc with these files, and the lines it printed."""
        root = Path(folder)
        index, data = b'', b''
        for blob in files:
            index += struct.pack('<8I', len(files) * 32, 0, 0, 0, len(data), len(blob), 0, 0)
            data += blob.ljust((len(blob) + 2047) // 2048 * 2048, b'\0')
        (root / 'DATA.HD2').write_bytes(index)
        (root / 'DATA.DAT').write_bytes(data)
        (root / 'store.bin').write_bytes(b'an older store')
        run = subprocess.run([sys.executable, '-I', str(ROOT / 'tools/dc_texconv.py'), folder, str(root / 'store.bin'),
                              '--progress'], check=True, capture_output=True, text=True)
        self.assertEqual(sorted(p.name for p in root.iterdir()), ['DATA.DAT', 'DATA.HD2', 'store.bin'])
        return (root / 'store.bin').read_bytes(), run.stdout.splitlines()

    def test_store_of_a_made_up_disc(self):
        first, second = noise(1, 1024), noise(2, 1024)
        plain, other, odd = noise(3, 64 * 32), noise(4, 64 * 32), noise(5, 24 * 16)
        twiddled = gs_layout.twiddled8_by_address(plain, 64, 32)
        files = [
            archive(b'IMG\0', [(b'face', tim2(64, 32, plain, first)), (b'face', tim2(64, 32, plain, first)),
                               (b'true_colour', tim2(16, 4, bytes(256), first, image_type=3))]),
            b'',
            # The same picture in GS order (one texture with the first), then the same texels under another palette.
            noise(6, 48) + archive(b'IM2\0', [(b'face', tim2(64, 32, twiddled, first)),
                                              (b'face', tim2(64, 32, twiddled, second))]),
            archive(b'IM2\0', [(b'face', tim2(64, 32, other, first)), (b'odd', tim2(24, 16, odd, second))]),
            archive(b'IMG\0', [(b'face', tim2(64, 32, plain, first))]),
        ]
        by_address = gs_layout.untwiddle8_by_address
        expected = [(b'face', 64, 32, first, plain, twiddled), (b'face', 64, 32, second, plain, twiddled),
                    (b'face', 64, 32, first, by_address(other, 64, 32), other),
                    (b'odd', 24, 16, second, by_address(odd, 24, 16), odd)]
        table, data = b'', b''
        for name, width, height, palette, texels, gs_order in expected:
            table += struct.pack('<32sHHIII', name, width, height, fnv(palette), 12 + 48 * len(expected) + len(data),
                                 zlib.crc32(gs_order))
            data += expected_palette(palette) + texels
        with tempfile.TemporaryDirectory() as folder:
            store, lines = self.convert(folder, files)
        self.assertEqual(store, struct.pack('<4sII', b'DCTX', 3, len(expected)) + table + data)
        percents = [int(line.split()[1]) for line in lines if line.startswith('TEXTURE_PROGRESS ')]
        self.assertEqual((percents[0], percents[-1]), (0, 100))
        self.assertEqual(percents, sorted(set(percents)))

    def test_a_failed_conversion_keeps_the_older_store_and_leaves_no_part(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            picture = archive(b'IMG\0', [(b'face', tim2(16, 4, bytes(64), bytes(1024)))])
            (root / 'DATA.HD2').write_bytes(struct.pack('<8I', 32, 0, 0, 0, 0, len(picture), 0, 0))
            (root / 'DATA.DAT').write_bytes(picture)
            out = root / 'store.bin'
            out.write_bytes(b'an older store')
            write, argv = dc_texconv.write_store, sys.argv

            def stopped(f, *rest):
                f.write(b'half a store')
                raise KeyboardInterrupt
            dc_texconv.write_store, sys.argv = stopped, ['dc_texconv.py', folder, str(out)]
            try:
                with self.assertRaises(KeyboardInterrupt):
                    dc_texconv.main()
            finally:
                dc_texconv.write_store, sys.argv = write, argv
            self.assertEqual(out.read_bytes(), b'an older store')
            self.assertFalse((root / 'store.bin.part').exists())


if __name__ == '__main__':
    unittest.main()
