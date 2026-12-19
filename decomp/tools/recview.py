"""recview.py spec.json [--from old.json] [--write]: a typed view over a record the game reaches through pointers too (decomp/README.md,
"Typed views"). The record's bytes stay where they live (a native block, else guest RAM); the view names them.
spec: {"record": "ShopMenu", "type": "ShopMenu", "accessor": "shopMenu", "base": "0x1d900d0", "size": 424,
       "comment": "...", "fields": [[offset, name, size, comment], ...]}
Every access in decomp/src of the form byte/half/word/dword(call, 0xADDR) at a field's start, as wide as the field,
becomes accessor(call.ram).name; a narrower read there is cast. Anything else stays as it was (a narrower write, an
access inside a field or between fields, a pointer passed on): it reaches the same bytes. Each field has the type the
accessor gave (uint8_t .. uint64_t), so no expression changes its arithmetic. --write rewrites the sources (adding
dc/decomp/records.h where needed) and puts the struct in include/dc/decomp/records.h (replacing the record's own).
--from: the record's view as an earlier spec named it; its fields' uses are renamed to this spec's names (by offset).
"instances": [[accessor, base, comment], ...] in place of accessor and base: one type, several objects (a class's
instances, the message windows). "modules": the routines rewritten, by their module (main: DC_ROUTINE, else
DC_OVERLAY_ROUTINE's first argument): an overlay's .bss holds another overlay's objects at the same addresses (the
dungeon's and the title's, 0x1DC4414..0x1F06B00), so there a view names only its own overlay's and the main
program's accesses; elsewhere every module's.
An instance within a host page of a native region's start or end (core/record.cpp's regions: only a region's whole host
pages move, wherever guest RAM's host alignment puts them) may lie partly in its native block and partly in guest RAM,
where one lookup for the whole object would find neither: its accessor returns the fields' references (a ...Fields
struct, the same syntax), from one lookup when the object's bytes are all in one place (viewWhole), else each its own.
An instance's fourth element, its modules, overrides the spec's (a class the dungeon and the title both have); its fifth,
a count, makes it an array of that many objects one after the other: accessor(call.ram, i).field.""" 
import glob, json, os, re, sys

P = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '')
spec = json.load(open(sys.argv[1])); write = '--write' in sys.argv
size = spec['size']; T = spec['type']
modules = spec.get('modules')
insts = [(i[0], int(i[1], 16), i[2] if len(i) > 2 else '', i[3] if len(i) > 3 and i[3] is not None else modules,
          i[4] if len(i) > 4 else 1) for i in spec.get('instances', [[spec.get('accessor'), spec.get('base', '0')]])]
OVERLAY = (0x1DC4414, 0x1F06B00)  # the dungeon overlay's .bss, the title overlay's .data and .bss (core/record.cpp)
W = {'byte': 1, 'half': 2, 'word': 4, 'dword': 8}
fields = sorted(spec['fields'])
prev_end = 0
for f in fields:
    assert f[0] >= prev_end, f'{f[1]} overlaps the field before it'
    assert f[2] in (1, 2, 4, 8) and f[0] % f[2] == 0, f'{f[1]}: size {f[2]} at +0x{f[0]:x}'
    prev_end = f[0] + f[2]
assert prev_end <= size
at = {b + e * size + f[0]: (i, f, e) for i in insts for b in [i[1]] for e in range(i[4]) for f in fields}
inside = lambda x: next((i for i in insts if i[1] <= x < i[1] + size * i[4]), None)
routine = re.compile(r'\bDC_(?:(ROUTINE)|OVERLAY_ROUTINE)\(\s*(\w+)?')
acc = re.compile(r'\b(byte|half|word|dword)\(call, 0x([0-9a-f]+)\)'
                 r'|\*Ptr<(u?)int(8|16|32|64)_t>\{call\.ram, 0x([0-9a-f]+)\}'
                 r'|\b(sbyte|shalf)\(call, 0x([0-9a-f]+)\)')  # a file's sign-extending reads (to uint64_t)
changed = {}; counts = {'field': 0, 'cast': 0, 'raw': 0}
# --from OLD.json: the view as an earlier spec named it (the same record): its fields renamed by offset.
renames = {}
if '--from' in sys.argv:
    old = json.load(open(sys.argv[sys.argv.index('--from') + 1]))
    assert old['type'] == T
    oldBy = {f[0]: f for f in old['fields']}
    for f in fields:
        o = oldBy.get(f[0])
        assert o is None or o[2] == f[2], f'{f[1]}: its size changed'
        if o and o[1] != f[1]:
            renames[o[1]] = f[1]
view_ref = re.compile(r'\b(%s)\(call\.ram((?:, \d+)?)\)\.(\w+)\b' % '|'.join(re.escape(i[0]) for i in insts))
for fn in sorted(glob.glob(P + 'decomp/src/*.cpp')):
    text = open(fn, encoding='utf-8').read(); out = []; n = 0
    if renames:
        text = view_ref.sub(lambda m: f'{m.group(1)}(call.ram{m.group(2)}).{renames.get(m.group(3), m.group(3))}', text)
        if text != open(fn, encoding='utf-8').read():
            n += 1
    module = None
    for line in text.split('\n'):
        code, sep, comment = line.partition('//')
        r = routine.search(code)
        if r:
            module = 'main' if r.group(1) else r.group(2)
        def rep(m):
            if m.group(6):
                a, w, signed = int(m.group(7), 16), {'sbyte': 1, 'shalf': 2}[m.group(6)], 'widen'
            elif m.group(1):
                a, w, signed = int(m.group(2), 16), W[m.group(1)], False
            else:
                a, w, signed = int(m.group(5), 16), int(m.group(4)) // 8, m.group(3) != 'u'
            inst = inside(a)
            if inst is None:
                return m.group(0)
            if inst[3] is not None and OVERLAY[0] <= a < OVERLAY[1] and module not in inst[3]:
                counts['other module'] = counts.get('other module', 0) + 1; return m.group(0)
            hit = at.get(a)
            if hit is None or hit[0] is not inst:
                counts['raw'] += 1; return m.group(0)
            i, f, e = hit
            ref = f'{i[0]}(call.ram{", %d" % e if i[4] > 1 else ""}).{f[1]}'
            after = code[m.end():].lstrip()
            if signed == 'widen':  # a read only: the field's low bytes, sign-extended to 64 bits as the helper does
                if w > f[2]:
                    counts['raw'] += 1; return m.group(0)
                counts['cast'] += 1
                return f'static_cast<uint64_t>(static_cast<int64_t>(static_cast<int{8 * w}_t>({ref})))'
            write = (after.startswith('=') and not after.startswith('==')) or re.match(r'[-+*/&|^]=|\+\+|--', after)
            if w == f[2] and not signed:
                counts['field'] += 1; return ref
            if w == f[2] and not write:
                counts['cast'] += 1; return f'static_cast<int{8 * w}_t>({ref})'
            if w == f[2] and after.startswith('=') and not after.startswith('=='):
                counts['field'] += 1; return ref  # a plain store: the same bits
            if w == f[2]:
                counts['raw'] += 1; return m.group(0)
            if w < f[2] and not write:
                counts['cast'] += 1; return f'static_cast<{"" if signed else "u"}int{8 * w}_t>({ref})'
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
print(f'{counts["field"]} accesses name a field, {counts["cast"]} cast, {counts["raw"]} left as they were'
      + (f', {counts["other module"]} in other modules\' routines' if 'other module' in counts else ''))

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
align = max([f[2] for f in fields] + [1]); padded = -(-size // align) * align
if padded == size:
    lines.append(f'    static_assert(sizeof({T}) == 0x{size:X});')
else:  # the object's size is no multiple of its widest field's: the struct is that much longer (arrays step by 0x{size})
    lines.append(f'    static_assert(sizeof({T}) == 0x{padded:X}); // the object is 0x{size:X} bytes: the rest is tail padding')
for f in fields:
    lines.append(f'    static_assert(offsetof({T}, {f[1]}) == 0x{f[0]:X});')
regions = [(int(lo, 16), int(lo, 16) + int(n, 16)) for lo, n in
           re.findall(r'\{"[^"]+", 0x([0-9A-Fa-f]+)u, 0x([0-9A-Fa-f]+)u', open(P + 'decomp/core/record.cpp', encoding='utf-8').read())]
near = lambda b, e: any(max(b, x - 0x1000) < min(e, x + 0x1000) for r in regions for x in r)
split = [i for i in insts if near(i[1], i[1] + size * i[4])]
if split:
    lines.append(f'    // {T} by its fields, each looked up on its own: an object across a native region\'s end (above).')
    lines.append(f'    struct {T}Fields')
    lines.append('    {')
    for f in fields:
        lines.append(f'        uint{8 * f[2]}_t &{f[1]};')
    lines.append('    };')
for inst in insts:
    a, b, c, _, count = inst
    k = 'k' + a[0].upper() + a[1:]
    if c:
        lines.append(f'    // {c}')
    lines.append(f'    constexpr uint32_t {k} = 0x{b:X};' + (f' // {count} of them' if count > 1 else ''))
    param, addr = ('uint8_t *ram, uint32_t i', f'{k} + i * 0x{size:X}') if count > 1 else ('uint8_t *ram', k)
    if inst in split:
        whole = ', '.join(f'*reinterpret_cast<uint{8 * f[2]}_t *>(p + 0x{f[0]:X})' for f in fields)
        refs = ', '.join(f'*Ptr<uint{8 * f[2]}_t>{{ram, o + 0x{f[0]:X}}}' for f in fields)
        lines.append(f'    inline {T}Fields {a}({param})')
        lines.append('    {')
        lines.append(f'        const uint32_t o = {addr};')
        lines.append(f'        if (uint8_t *p = viewWhole(ram, o, 0x{size:X}))')
        lines.append(f'            return {{{whole}}};')
        lines.append(f'        return {{{refs}}};')
        lines.append('    }')
    else:
        lines.append(f'    inline {T} &{a}({param}) {{ return *Ptr<{T}>{{ram, {addr}}}; }}')
print('by field:', ', '.join(i[0] for i in split) or 'none', file=sys.stderr)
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
