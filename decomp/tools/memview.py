"""Name the members a class's methods reach through `this` (decomp/README.md, "Typed views").

  python decomp/tools/memview.py <Class>=<Type> [...] [--write]
  python decomp/tools/memview.py --draft <dir> [ptr:<field> ...]
  python decomp/tools/memview.py ptr:<field>=<Type> [...] [--write]

--draft writes <dir>/<Class>.json for every class with methods: the offsets its methods reach through `this`, each
with its widest access's size and the methods that reach it (a view spec's fields, to be named; recview.py writes the
struct of a spec without instances too).

<Class> is the class as the routines' mangled names give it (`CDungeonMap` in "DrawDummyModel__11CDungeonMapFP7CCamera"),
<Type> its view's struct in include/dc/decomp/records.h (`DngMap`). In each of the class's methods, `this` is r4 on
entry, until r4 is written, a call or a label; a register the method copies it into (`r[16] = r[4];`, while r4 is
still `this`, before any branch or label) is `this` after the copy when nothing else in the method writes that
register: a saved register (s0-s8) to the method's end, any other until a call or a label. An access
through it at a field's offset becomes `DC_FIELD(Type, field, call.ram, r[16].uw[0])`: the field's own bytes through
Ptr, as the access was (the object may lie anywhere: the heap, a stack, across a native block's end). The rules for
width are recview's: as wide as the field, the field; narrower and a read, cast; a narrower write, an access between
fields or past the struct, left as it was. With --write the sources are rewritten; else the counts only.

ptr:<field>=<Type>: a pointer the native world holds (`world().dunStatus`, the original's UserStatus): in every routine,
a register loaded from it (`r[16].ud[0] = sx(world().dunStatus);`) points to a <Type> from the load on, until the
register is written, a label, or (one calls don't keep) a call; its accesses are named the same way.
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'src')
RECORDS = os.path.join(HERE, '..', 'include', 'dc', 'decomp', 'records.h')
W = {'byte': 1, 'half': 2, 'word': 4, 'dword': 8}


def layouts():
    """Type -> (size or None, {offset: (field, size)}) from records.h's structs (their offsetof asserts and the field
    lines' uintN_t)."""
    text = open(RECORDS, encoding='utf-8').read()
    out = {}
    for m in re.finditer(r'\n    struct (\w+)\n    \{\n(.*?)\n    \};', text, re.S):
        fields = {}
        for f in re.finditer(r'uint(8|16|32|64)_t (\w+); // \+ 0x([0-9A-Fa-f]+)', m.group(2)):
            fields[int(f.group(3), 16)] = (f.group(2), int(f.group(1)) // 8)
        size = re.search(r'static_assert\(sizeof\(' + m.group(1) + r'\) == 0x([0-9A-Fa-f]+)\)', text)
        out[m.group(1)] = (int(size.group(1), 16) if size else None, fields)
    return out


ROUTINE = re.compile(r'^\s*DC_(?:OVERLAY_)?ROUTINE\(')
NAME = re.compile(r'"([^"]+)"')
METHOD = re.compile(r'(\w+?)__(\d+)(.+)')


def routines(lines):
    """Every routine's first line and its name's match (the name may be on the next line): each one's block runs to the
    next one's; a method's name gives its class (`__` and the class's length)."""
    out = []
    for k, line in enumerate(lines):
        if ROUTINE.match(line):
            m = NAME.search(line) or NAME.search(lines[k + 1])
            assert m, line
            out.append((k, METHOD.match(m.group(1)) or re.match(r'(.+)()()', m.group(1))))
    return out
BASE = r'(?:r\[(?P<r{0}>\d+)\]\.uw\[0\]|(?P<a{0}>call\.arg\(0\)))(?: \+ 0x(?P<o{0}>[0-9a-f]+))?'
ACC = re.compile(r'\b(?P<acc>byte|half|word|dword)\(call, ' + BASE.format(1) + r'\)'
                 r'|\*Ptr<(?P<u>u?)int(?P<bits>8|16|32|64)_t>\{call\.ram, ' + BASE.format(2) + r'\}'
                 r'|\b(?P<sx>sbyte|shalf)\(call, ' + BASE.format(3) + r'\)')  # a file's sign-extending reads
WRITE = re.compile(r'\br\[(\d+)\](?:\.u[dw]\[0\])? = ')
LABEL = re.compile(r'^\s*\w+:\s*$')
CALLEE_SAVED = set(range(16, 24)) | {30}  # s0-s7, s8: kept across calls


def rewrite(lines, start, end, T, fields, size, counts, seen=None, method=None, ptr=None):
    """The method's lines [start, end): `this` tracked as the module's text says, its accesses named. With ptr (a
    native world's field holding a pointer), any routine's lines: a register loaded from that field points to a T from
    the load until it is written, a label, or (a register calls don't keep) a call."""
    body = lines[start:end]
    load = re.compile(r'\s*r\[(\d+)\]\.ud\[0\] = (?:sx\()?(?:world\(\)|w)\.%s\)?;' % re.escape(ptr)) if ptr else None
    loaded = {}  # register -> the load's line
    copies = {}
    for k, line in enumerate(body):
        c = re.match(r'\s*r\[(\d+)\] = r\[4\];', line.split('//')[0])
        if c:
            copies.setdefault(int(c.group(1)), []).append(k)
    writes = {}
    for k, line in enumerate(body):
        for w in WRITE.finditer(line.split('//')[0]):
            writes.setdefault(int(w.group(1)), []).append(k)
    # A copy counts when every path to the code after it goes through it: no branch or label before it in the method
    # (the resume dispatch aside: a resumed method's saved registers are as they were).
    straight = set()
    dispatch = None
    for k, line in enumerate(body):
        code = line.split('//')[0]
        ind = len(code) - len(code.lstrip())
        if dispatch is not None:
            if code.strip() == '}' and ind == dispatch:
                dispatch = None
            continue
        if code.strip().startswith('switch (call.from)'):
            dispatch = ind
            continue
        if 'goto ' in code or LABEL.match(code) or 'return' in code and 'call.' not in code:
            break
        straight.add(k)
    this4 = ptr is None
    saved = {}  # register -> line from which it is `this`
    for k, line in enumerate(body):
        code, sep, comment = line.partition('//')
        if LABEL.match(code) or 'callGuest' in code or 'checkpoint' in code:
            this4 = False
            for r in [r for r in saved if r not in CALLEE_SAVED]:  # a call or a jump here may have changed it
                del saved[r]
            for r in [r for r in loaded if LABEL.match(code) or r not in CALLEE_SAVED]:
                del loaded[r]

        def rep(m):
            g = next(n for n in '123' if m.group('r' + n) or m.group('a' + n))
            r = 4 if m.group('a' + g) else int(m.group('r' + g))
            if not ((r == 4 and this4) or (r in saved and k > saved[r]) or (r in loaded and k > loaded[r])):
                return m.group(0)
            o = int(m.group('o' + g) or '0', 16)
            hit = fields.get(o)
            if m.group('acc'):
                w, signed = W[m.group('acc')], False
            elif m.group('bits'):
                w, signed = int(m.group('bits')) // 8, m.group('u') != 'u'
            else:
                w, signed = {'sbyte': 1, 'shalf': 2}[m.group('sx')], 'widen'
            base = 'call.arg(0)' if m.group('a' + g) else f'r[{r}].uw[0]'
            if seen is not None:
                seen.setdefault(o, [0, set()])
                seen[o][0] = max(seen[o][0], w)
                seen[o][1].add(method)
                return m.group(0)
            if hit is None or (size and o >= size):
                counts['raw'] += 1
                return m.group(0)
            f, fw = hit
            ref = f'DC_FIELD({T}, {f}, call.ram, {base})'
            after = code[m.end():].lstrip()
            write = (after.startswith('=') and not after.startswith('==')) or re.match(r'[-+*/&|^]=|\+\+|--', after)
            plain = after.startswith('=') and not after.startswith('==')
            if signed == 'widen':  # a read: the member's low bytes, sign-extended to 64 bits as the helper does
                if w > fw:
                    counts['raw'] += 1
                    return m.group(0)
                counts['cast'] += 1
                return f'static_cast<uint64_t>(static_cast<int64_t>(static_cast<int{8 * w}_t>({ref})))'
            if w == fw and (not signed or plain):  # the member itself (a signed plain store writes the same bits)
                counts['field'] += 1
                return ref
            if w == fw and not write:
                counts['cast'] += 1
                return f'static_cast<int{8 * w}_t>({ref})'
            if w < fw and not write:
                counts['cast'] += 1
                return f'static_cast<{"" if signed else "u"}int{8 * w}_t>({ref})'
            counts['raw'] += 1
            return m.group(0)

        new = ACC.sub(rep, code)
        body[k] = new + sep + comment
        # r4 stops being `this` once written; a copy of it while it is, written nowhere else, is `this` from here on
        for w in WRITE.finditer(code):
            r = int(w.group(1))
            if r in loaded:
                del loaded[r]
            if load and load.match(code) and int(load.match(code).group(1)) == r:
                loaded[r] = k
            elif ptr:
                continue
            elif r == 4:
                this4 = False
            elif r in copies and k in copies[r] and this4 and writes.get(r) == [k] and k in straight:
                saved[r] = k
            elif r in saved:
                del saved[r]
    lines[start:end] = body


def draft(out, ptrs=()):
    import json
    classes = {}
    for fn in sorted(glob.glob(os.path.join(SRC, '*.cpp'))):
        lines = open(fn, encoding='utf-8').read().split('\n')
        starts = routines(lines)
        for i, (k, m) in enumerate(starts):
            end = starts[i + 1][0] if i + 1 < len(starts) else len(lines)
            for p in ptrs:
                rewrite(lines, k, end, p, {}, None, {'field': 0, 'cast': 0, 'raw': 0}, classes.setdefault(p, {}),
                        m.group(1), ptr=p)
            if ptrs or not m.group(2) or not m.group(3)[:int(m.group(2))].isidentifier():
                continue
            cls = m.group(3)[:int(m.group(2))]
            seen = classes.setdefault(cls, {})
            rewrite(lines, k, end, cls, {}, None, {'field': 0, 'cast': 0, 'raw': 0}, seen, m.group(1))
    os.makedirs(out, exist_ok=True)
    for cls, seen in sorted(classes.items()):
        fields, end = [], 0
        for o in sorted(seen):
            w, who = seen[o]
            if o < end or o % w:
                continue
            fields.append([o, {1: 'byte', 2: 'half', 4: 'word', 8: 'dword'}[w] + '%02X' % o, w,
                           'used by ' + ', '.join(sorted(who))])
            end = o + w
        if fields:
            json.dump({'record': cls, 'type': cls, 'size': end, 'comment': f'{cls}: a typed view.', 'fields': fields,
                       'instances': []}, open(os.path.join(out, cls + '.json'), 'w'), indent=1)
            print(cls, len(fields), 'members', sum(len(v[1]) for v in seen.values()))


def main(args):
    if args[0] == '--draft':
        return draft(args[1], [a[4:] for a in args[2:] if a.startswith('ptr:')])
    pairs = dict(a.split('=') for a in args if '=' in a and not a.startswith('ptr:'))
    ptrs = dict(a[4:].split('=') for a in args if a.startswith('ptr:'))
    types = layouts()
    for T in list(pairs.values()) + list(ptrs.values()):
        assert T in types, f'{T}: no such struct in records.h'
    counts = {'field': 0, 'cast': 0, 'raw': 0}
    changed = {}
    for fn in sorted(glob.glob(os.path.join(SRC, '*.cpp'))):
        text = open(fn, encoding='utf-8').read()
        lines = text.split('\n')
        starts = routines(lines)
        for i, (k, m) in enumerate(starts):
            end = starts[i + 1][0] if i + 1 < len(starts) else len(lines)
            for p, T in ptrs.items():
                rewrite(lines, k, end, T, types[T][1], types[T][0], counts, ptr=p)
            if not m.group(2) or not m.group(3)[:int(m.group(2))].isidentifier():
                continue
            cls = m.group(3)[:int(m.group(2))]
            if cls not in pairs:
                continue
            T = pairs[cls]
            rewrite(lines, k, end, T, types[T][1], types[T][0], counts)
        new = '\n'.join(lines)
        if new != text:
            if '"dc/decomp/records.h"' not in new:
                new, n = re.subn(r'(#include "dc/decomp/routine\.h"\n)', r'\1#include "dc/decomp/records.h"\n', new, count=1)
                assert n == 1, fn
            changed[fn] = new
    for fn, new in changed.items():
        print(os.path.basename(fn))
        if '--write' in args:
            open(fn, 'w', encoding='utf-8', newline='\n').write(new)
    print(f'{counts["field"]} accesses name a member, {counts["cast"]} cast, {counts["raw"]} left as they were')


if __name__ == '__main__':
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    main(sys.argv[1:])
