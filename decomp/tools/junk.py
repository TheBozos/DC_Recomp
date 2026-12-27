"""What differs between the original and the decompiled code once the stack's leftovers are set apart.

junk.py <original> <a> <b> [lines]     each a ref.sh tag (or a ram.bin): the original's run (DC_DECOMP=none) and two of
the decompiled code's, with DC_STACK_JUNK=<word> set to two words.

The original copies values it never set (a vector's fourth component, a structure's padding): whatever its stack held.
Those words, and what is computed from them, follow DC_STACK_JUNK's word, so they differ between <a> and <b>. A word
that is the same in <a> and <b> but not in <original> is a real difference: listed, with the count. Exit 0 when none.
The stack and the moved state are masked as in ramhash.py.
"""
import os, pathlib, re, sys

HERE = pathlib.Path(__file__).resolve().parent
RUNS = pathlib.Path(os.environ.get('DC_REF_DIR', 'D:/DC_Recomp/build')) / 'tmp' / 'decomp'
STACK = (0x1F80000, 0x2000000)
MOVED = [(int(a, 16), int(n)) for a, n in re.findall(r'\{0x([0-9a-fA-F]+), (\d), offsetof\(World',
                                                     (HERE.parent / 'core' / 'world.cpp').read_text(encoding='utf-8'))]

def load(name):
    path = pathlib.Path(name) if name.endswith('.bin') else RUNS / name / 'ram.bin'
    with open(path, 'rb') as f:
        m = bytearray(f.read(1 << 25))
    m[STACK[0]:STACK[1]] = bytes(STACK[1] - STACK[0])
    for at, size in MOVED:
        m[at:at + size] = bytes(size)
    return bytes(m)

o, a, b = (load(n) for n in sys.argv[1:4])
most = int(sys.argv[4]) if len(sys.argv) > 4 else 20
real, junk = [], 0
for p in range(0, len(o), 4096):
    if o[p:p + 4096] == a[p:p + 4096] == b[p:p + 4096]:
        continue
    for q in range(p, p + 4096, 4):
        x, y, z = o[q:q + 4], a[q:q + 4], b[q:q + 4]
        if y != z:
            junk += 1
        elif x != y:
            real.append(q)
print(f'{len(real)} words differ, {junk} set apart (the stack\'s leftovers)')
for q in real[:most]:
    print(f'  {q:#09x}  {int.from_bytes(o[q:q + 4], "little"):08x} | {int.from_bytes(a[q:q + 4], "little"):08x}')
sys.exit(1 if real else 0)
