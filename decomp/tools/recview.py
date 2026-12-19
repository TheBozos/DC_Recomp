"""recview.py spec.json [--from old.json] [--write]: a typed view over a record the game reaches through pointers too (decomp/README.md,
"Typed views"). The record's bytes stay where they live (a native block, else guest RAM); the view names them.
spec: {"record": "ShopMenu", "type": "ShopMenu", "accessor": "shopMenu", "base": "0x1d900d0", "size": 424,
       "comment": "...", "fields": [[offset, name, size, comment], ...]}
Every access in decomp/src of the form byte/half/word/dword(call, 0xADDR) at a field's start, as wide as the field,
becomes accessor(call.ram).name; a narrower read there is cast. Anything else stays as it was (a narrower write, an
access inside a field or between fields, a pointer passed on): it reaches the same bytes. Each field has the type the
accessor gave (uint8_t .. uint64_t), so no expression changes its arithmetic. --write rewrites the sources (adding
dc/decomp/records.h where needed) and puts the struct in include/dc/decomp/records.h (replacing the record's own).
--from: the record's view as an earlier spec named it; its fields' uses are renamed to this spec's names (by offset)."""
import glob, json, os, re, sys

P = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '')
spec = json.load(open(sys.argv[1])); write = '--write' in sys.argv
base = int(spec['base'], 16); size = spec['size']; acc_name = spec['accessor']; T = spec['type']
W = {'byte': 1, 'half': 2, 'word': 4, 'dword': 8}
fields = sorted(spec['fields'])
prev_end = 0
for f in fields:
    assert f[0] >= prev_end, f'{f[1]} overlaps the field before it'
    assert f[2] in (1, 2, 4, 8) and f[0] % f[2] == 0, f'{f[1]}: size {f[2]} at +0x{f[0]:x}'
    prev_end = f[0] + f[2]
assert prev_end <= size
at = {base + f[0]: f for f in fields}
acc = re.compile(r'\b(byte|half|word|dword)\(call, 0x([0-9a-f]+)\)')
changed = {}; counts = {'field': 0, 'cast': 0, 'raw': 0}
# --from OLD.json: the view as an earlier spec named it (the same record): its fields renamed by offset.
renames = {}
if '--from' in sys.argv:
    old = json.load(open(sys.argv[sys.argv.index('--from') + 1]))
    assert old['accessor'] == acc_name and int(old['base'], 16) == base
    oldBy = {f[0]: f for f in old['fields']}
    for f in fields:
        o = oldBy.get(f[0])
        assert o is None or o[2] == f[2], f'{f[1]}: its size changed'
        if o and o[1] != f[1]:
            renames[o[1]] = f[1]
view_ref = re.compile(r'\b%s\(call\.ram\)\.(\w+)\b' % re.escape(acc_name))
for fn in sorted(glob.glob(P + 'decomp/src/*.cpp')):
    text = open(fn, encoding='utf-8').read(); out = []; n = 0
    if renames:
        text = view_ref.sub(lambda m: f'{acc_name}(call.ram).{renames.get(m.group(1), m.group(1))}', text)
        if text != open(fn, encoding='utf-8').read():
            n += 1
    for line in text.split('\n'):
        code, sep, comment = line.partition('//')
        def rep(m):
            a = int(m.group(2), 16)
            if not (base <= a < base + size):
                return m.group(0)
            f = at.get(a); w = W[m.group(1)]
            if f is None:
                counts['raw'] += 1; return m.group(0)
            ref = f'{acc_name}(call.ram).{f[1]}'
            if w == f[2]:
                counts['field'] += 1; return ref
            after = code[m.end():].lstrip()
            if w < f[2] and not (after.startswith('=') and not after.startswith('==')) and not re.match(r'[-+*/&|^]=|\+\+|--', after):
                counts['cast'] += 1; return f'static_cast<uint{8 * w}_t>({ref})'
            counts['raw'] += 1; return m.group(0)
        new = acc.sub(rep, code)
        if new != code: n += 1
        out.append(new + sep + comment)
    if n:
        t = '\n'.join(out)
        if '"dc/decomp/records.h"' not in t:
            t, k = re.subn(r'(#include "dc/decomp/routine\.h"\n)', r'\1#include "dc/decomp/records.h"\n', t, count=1)
            assert k == 1, fn
        changed[fn] = (t, n)
for fn, (t, n) in changed.items():
    print(f'{fn.replace(chr(92), "/").split("/")[-1]}: {n} lines')
print(f'{counts["field"]} accesses name a field, {counts["cast"]} cast, {counts["raw"]} left as they were')

# The struct: the fields at their offsets, the bytes between them kept as padding.
lines = []
lines.append(f'    // {spec["comment"]}'.rstrip())
lines.append(f'    struct {T}')
lines.append('    {')
pos = 0
for f in fields:
    if f[0] > pos:
        lines.append(f'        uint8_t gap{pos:03X}[0x{f[0] - pos:X}];')
    lines.append(f'        uint{8 * f[2]}_t {f[1]}; // + 0x{f[0]:02X}: {f[3]}'.rstrip())
    pos = f[0] + f[2]
if size > pos:
    lines.append(f'        uint8_t gap{pos:03X}[0x{size - pos:X}];')
lines.append('    };')
lines.append(f'    static_assert(sizeof({T}) == 0x{size:X});')
for f in fields:
    lines.append(f'    static_assert(offsetof({T}, {f[1]}) == 0x{f[0]:X});')
lines.append(f'    constexpr uint32_t k{T} = 0x{base:X};')
lines.append(f'    inline {T} &{acc_name}(uint8_t *ram) {{ return *Ptr<{T}>{{ram, k{T}}}; }}')
block = '\n'.join(lines)
begin, end = f'    // <view {T}>', f'    // </view {T}>'
print(block)
if write:
    for fn, (t, n) in changed.items():
        open(fn, 'w', encoding='utf-8', newline='').write(t)
    h = P + 'decomp/include/dc/decomp/records.h'
    s = open(h, encoding='utf-8').read()
    whole = f'{begin}\n{block}\n{end}\n'
    if begin in s:
        s = s[:s.index(begin)] + whole + s[s.index(end) + len(end) + 1:]
    else:
        s = s.replace('    // </views>\n', whole + '\n    // </views>\n')
    open(h, 'w', encoding='utf-8', newline='\n').write(s)
