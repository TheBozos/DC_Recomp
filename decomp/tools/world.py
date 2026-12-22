"""The world's fields (decomp/core/install.cpp prints them at exit: "[dc:decomp] world: 0x<guest>/<size> 0x<value> ...")
against a reference run's guest words, the run made before they left guest RAM (or with them still there).
    world.py <run.log> <reference ram.bin>
Prints each field, 'same' or 'DIFFERS', and exits 1 if one differs."""
import re, sys

line = next(l for l in open(sys.argv[1], errors='replace') if '[dc:decomp] world:' in l)
ram = open(sys.argv[2], 'rb').read()
bad = 0
for guest, size, value in re.findall(r'0x([0-9a-f]+)/(\d) 0x([0-9a-f]+)', line):
    guest, size, value = int(guest, 16), int(size), int(value, 16)
    ref = int.from_bytes(ram[guest:guest + size], 'little')
    ok = ref == value
    bad += not ok
    print(f'0x{guest:06x} native 0x{value:x} reference 0x{ref:x} {"same" if ok else "DIFFERS"}')
sys.exit(1 if bad else 0)
