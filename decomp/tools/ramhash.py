"""RAM hashes of a dc-headless --dump-ram file (decomp/README.md, "Verifying").

ramhash.py ram.bin              -> "ram <16 hex> masked <16 hex>"
ramhash.py a.bin b.bin          -> the byte ranges where the two dumps differ, the stack's marked

ram: sha256 of the 32 MB of EE RAM (what build/tmp/np/run.sh prints). masked: the same with the main thread's stack
(0x1F80000-0x2000000: crt0's _stack 0x1F80000 and its 512 KB, the game's code running near the top, sp 0x1FFFxxx)
zeroed: what a decompiled routine leaves different there is dead data under sp (the recompiled original's frames).
The world's old guest homes (MOVED, as decomp/core/world.cpp's kHomes) are zeroed too: dead words once their state
lives natively (compare the fields themselves with world.py).
"""
import hashlib, sys

RAM = 32 * 1024 * 1024
STACK = (0x1F80000, 0x2000000)
MOVED = [(0x2A2D54, 2), (0x2A2D58, 2), (0x2A1F14, 4), (0x2A1E94, 4)]

def load(path):
    with open(path, 'rb') as f:
        return f.read(RAM)

def masked(ram):
    m = bytearray(ram)
    m[STACK[0]:STACK[1]] = bytes(STACK[1] - STACK[0])
    for at, size in MOVED:
        m[at:at + size] = bytes(size)
    return bytes(m)

def h(b):
    return hashlib.sha256(b).hexdigest()[:16]

def ranges(a, b):
    out, start = [], None
    for i in range(0, RAM, 4):
        same = a[i:i + 4] == b[i:i + 4]
        if not same and start is None:
            start = i
        elif same and start is not None:
            out.append((start, i)); start = None
    if start is not None:
        out.append((start, RAM))
    return out

if len(sys.argv) == 2:
    ram = load(sys.argv[1])
    print(f'ram {h(ram)} masked {h(masked(ram))}')
else:
    a, b = load(sys.argv[1]), load(sys.argv[2])
    if a == b:
        print('identical'); sys.exit(0)
    rs = ranges(a, b)
    print(f'{len(rs)} ranges, {sum(e - s for s, e in rs)} bytes')
    for s, e in rs[:60]:
        where = ' (main stack)' if STACK[0] <= s < STACK[1] else ''
        print(f'  0x{s:07x}-0x{e:07x} {e - s:6d}{where}')
