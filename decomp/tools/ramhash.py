"""RAM hashes of a dc-headless --dump-ram file (decomp/README.md, "Verifying").

ramhash.py ram.bin              -> "ram <16 hex> masked <16 hex>"
ramhash.py a.bin b.bin          -> the byte ranges where the two dumps differ, the stack's marked

ram: sha256 of the 32 MB of EE RAM (what build/tmp/np/run.sh prints). masked: the same with the main thread's stack
(0x1F80000-0x2000000: crt0's _stack 0x1F80000 and its 512 KB, the game's code running near the top, sp 0x1FFFxxx)
zeroed: what a decompiled routine leaves different there is dead data under sp (the recompiled original's frames).
"""
import hashlib, sys

RAM = 32 * 1024 * 1024
STACK = (0x1F80000, 0x2000000)

def load(path):
    with open(path, 'rb') as f:
        return f.read(RAM)

def masked(ram):
    return ram[:STACK[0]] + bytes(STACK[1] - STACK[0]) + ram[STACK[1]:]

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
