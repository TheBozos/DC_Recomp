"""porthomes.py [repo]: the port's own code (runtime/, recomp/) that names a guest address which is now a native field's
old home (core/world.cpp kHomes). Each hit must reach the word through dc::decomp::home (the warp's rd/wr do), never
guest RAM directly: the guest word is dead while the world is native. Lists them; exits 1 when a hit's file does not
use home (dc_warp.cpp's setHome) and the line does not call it (dc::decomp::home, dc_native.cpp's homeWord).

Then the decompiled routines (decomp/src): a gp offset (gpWord(call, -0x....)) or a 0x2Axxxx address in code (not
comments) that is an old home means a routine still reaches the moved word in guest RAM, where nobody else looks for
it: every such hit is an error, unless the line also names the native field (a table that maps the offset to it)
or follows a "(porthomes: keys)" comment that says the offsets in the next lines are keys mapped to native fields."""
import glob
import os
import re
import sys

repo = sys.argv[1] if len(sys.argv) > 1 else '.'
world = open(os.path.join(repo, 'decomp', 'core', 'world.cpp'), encoding='utf-8').read()
homes = [(int(a, 16), int(s)) for a, s in re.findall(r'\{0x([0-9a-f]+), (\d+), offsetof', world)]
files = []
for pattern in ('runtime/*.cpp', 'runtime/*.h', 'recomp/*.patches', 'recomp/*.toml'):
    files += glob.glob(os.path.join(repo, pattern))
bad = 0
for fn in sorted(files):
    text = open(fn, encoding='utf-8', errors='replace').read()
    whole = 'g_home' in text  # dc_warp.cpp: its rd/wr go through the home it is given
    for i, line in enumerate(text.splitlines(), 1):
        routed = whole or re.search(r'\b(decomp::home|homeWord)\(', line)  # dc_native.cpp's diagnostics: per line
        for m in re.finditer(r'0x0*([0-9A-Fa-f]{5,8})u?\b', line):
            v = int(m.group(1), 16)
            if any(a <= v < a + s for a, s in homes):
                print(f"{os.path.relpath(fn, repo)}:{i}: 0x{v:x}{'' if routed else '  NOT ROUTED'}")
                bad += not routed
stale = 0
for fn in sorted(glob.glob(os.path.join(repo, 'decomp', 'src', '*.cpp'))):
    keys = 0
    for i, line in enumerate(open(fn, encoding='utf-8', errors='replace'), 1):
        code = line.split('//')[0]
        keys = 5 if '(porthomes: keys)' in line else max(keys - 1, 0)
        if keys or 'w.' in code or 'World::' in code:
            continue  # the offset is mapped to its field on this line
        hits = [0x2a97f0 - int(m.group(1), 16) for m in re.finditer(r'(?<![\w+])-0x([0-9a-fA-F]{4})\b', code)]
        hits += [int(m.group(1), 16) for m in re.finditer(r'\b0x(2[aA][0-9a-fA-F]{4})\b', code)]
        for v in hits:
            if any(a <= v < a + s for a, s in homes):
                print(f"{os.path.relpath(fn, repo)}:{i}: 0x{v:x} STALE (a moved word read in guest RAM)")
                stale += 1
print(f"{len(homes)} homes; {bad} not routed; {stale} stale in decomp/src")
sys.exit(1 if bad or stale else 0)
