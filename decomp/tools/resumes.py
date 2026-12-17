"""Each decompiled routine's resume labels against the generated code's (decomp/README.md, "Writing a routine").

The dispatcher runs a function on from a pc inside it after a stop there: its calls' return addresses (ra set before
each call, `BZ_D(31) = 0x...ull;`) and the heads its loops' checkpoints name (`checkpoint(..., 0xLABEL)`, a label
inside it). A routine whose original has any must declare them all with
DC_RESUMES, or the thread runs on in the original after a stop there (which then reads guest RAM the native world
left). Prints the routines that miss some (and labels declared that are not the original's), exits 1 if any.

    resumes.py <build>/dc_gen
"""
import pathlib, re, sys

gen = pathlib.Path(sys.argv[1])
root = pathlib.Path(__file__).resolve().parent.parent
labels = {}
for f in gen.glob('*.cpp'):
    text = f.read_text(errors='replace')
    for m in re.finditer(r'^static void body_0x([0-9a-f]+)\(.*?\n\{\n(.*?)\n\}\n', text, re.S | re.M):
        start, body = int(m.group(1), 16), m.group(2)
        here = set(int(x, 16) for x in re.findall(r'^L_([0-9a-f]+):;', body, re.M))
        sites = set(int(x, 16) for x in re.findall(r'BZ_D\(31\) = 0x([0-9a-f]+)ull;', body))
        heads = set(int(x, 16) for x in re.findall(r'bozo::checkpoint\(rdram, ctx, rt, \d+, 0x([0-9a-f]+)u\)', body))
        labels.setdefault(start, set()).update((sites | (heads & here)) - {start})
declared, routines = {}, {}
for p in (root / 'src').glob('*.cpp'):
    t = p.read_text()
    for a, args in re.findall(r'DC_RESUMES\(\s*0x([0-9a-f]+),([^)]*)\)', t):
        declared[int(a, 16)] = set(int(x, 16) for x in re.findall(r'0x([0-9a-f]+)', args))
    for a, sym in re.findall(r'DC_ROUTINE\(\s*0x([0-9a-f]+),\s*"([^"]+)"', t):
        routines[int(a, 16)] = sym
bad = 0
for a, sym in sorted(routines.items()):
    want, have = labels.get(a, set()), declared.get(a, set())
    if want != have:
        bad += 1
        print(f'0x{a:06x} {sym}: missing {sorted(hex(x) for x in want - have)} extra {sorted(hex(x) for x in have - want)}')
print(f'{len(routines)} routines, {sum(1 for a in routines if labels.get(a))} with labels, {bad} not matching')
sys.exit(1 if bad else 0)
