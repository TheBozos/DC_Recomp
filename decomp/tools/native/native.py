#!/usr/bin/env python3
"""Routines in the register form (DC_ROUTINE) rewritten in the native one (DC_FUNCTION: decomp/README.md, "The native form").

  native.py <build>/dc_gen --signatures          the functions' signatures, from their names and every call:
                                                 decomp/include/dc/decomp/functions.h
  native.py <build>/dc_gen --write [file.cpp...] the files' routines rewritten; --only a,b keeps those named, --show
                                                 prints them instead, --report counts what is left and why
"""
import argparse
import glob
import json
import os
import re
import sys
import time
import traceback
from concurrent.futures import ProcessPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.dont_write_bytecode = True
sys.setrecursionlimit(20000)
from cparse import Parser, Unsupported, find_brace
from emit import KEYWORDS, Emit
from pointed import param_names
from flow import CLOBBER, FLT_ARGS, INT_ARGS, Graph, Webs, exprs, locs, texprs, walk
from image import Image
from layout import SIZE, Types
from lower import idioms, prune,  Lower, conv, helpers
from shape import loops, shape

ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
OUT = os.path.join(ROOT, 'src')
SRC = os.environ.get('NATIVE_FROM', OUT)  # the register form the text is made from
INC = os.environ.get('NATIVE_INCLUDE') or os.path.join(ROOT, 'include', 'dc', 'decomp')
HEADERS = os.environ.get('NATIVE_HEADERS', INC)  # as they were before their members had kinds (kinds.py)
CACHE = os.path.join(ROOT, '..', 'build', 'pending', 'native-signatures.json')
ROUTINE = re.compile(r'DC_(OVERLAY_)?ROUTINE\((?:(\w+),\s*)?(0x[0-9a-f]+),\s*"([^"]+)",\s*(\w+),\s*(\w+)\)\s*\n?\s*(?=\{)')
NATIVE = re.compile(r'DC_(OVERLAY_)?FUNCTION\((?:(\w+),\s*)?(0x[0-9a-f]+),\s*"([^"]+)",\s*([\w:<> ]+),')
# 64-bit results and arguments (the soft doubles): name -> (parameters, result)
DOUBLES = {'fptodp': ('f', 'l'), 'litodp': ('i', 'l'), 'ultodp': ('i', 'l'), 'dptofp': ('l', 'f'), 'dptoli': ('l', 'i'), 'dptoul': ('l', 'i'),
           'dpadd': ('ll', 'l'), 'dpsub': ('ll', 'l'), 'dpmul': ('ll', 'l'), 'dpdiv': ('ll', 'l'), 'dpcmp': ('ll', 'i'),
           '_fcmp': ('ff', 'i')}
# The SDK's C functions with an argument wider than a word, or on the stack.
SDK = {'sceGifPkAddGsAD': 'iil', 'sceVif1PkAddGsAD': 'iil', 'sceGifPkAddGsData': 'il', 'sceVif1PkAddGsData': 'il', 'sceGifPkOpenGifTag': 'iq',
       'sceVif1PkOpenGifTag': 'iq', 'sceGifPkRefLoadImage': 'i' * 10, 'sceVif1PkRefLoadImage': 'i' * 10, 'tanf': 'f'}
DOUBLE_ONE = 'sin cos tan asin acos atan sqrt floor ceil fabs exp log log10 sinh cosh tanh'.split()
VARARGS = {'printf', 'sprintf', 'scePrintf', 'sscanf', 'fprintf', 'vsprintf', 'sceSprintf'}
# Names the C++ side has already.
RESERVED = {'main', 'exit', 'abort', 'signal', 'time', 'read', 'write', 'open', 'close', 'errno', 'free', 'malloc', 'assert', 'std', 'functions', 'world'}


WHOLE = {}


def hands():
    """The routines written by hand: symbol -> (result, parameters, body), from blocks begun `//@ symbol result (parameters)`."""
    out = {}
    for p in glob.glob(os.path.join(ROOT, '..', 'build', 'pending', 'hand', '*.cpp')):
        for b in re.split(r'^//= ', read(p), flags=re.M)[1:]:  # written whole, what goes with it too (`//~`: its comment's place)
            h, _, body = b.partition('\n')
            WHOLE[h] = body.strip('\n')
        for b in re.split(r'^//@ ', read(p), flags=re.M)[1:]:
            h, _, body = b.partition('\n')
            m = re.match(r'(\S+) (\w+) \((.*)\)$', h)
            out[m[1]] = m[2], m[3], body.strip('\n')
    return out


def read(p):
    s = open(p, encoding='utf-8', errors='surrogateescape', newline='').read().replace('\r\n', '\n')
    if os.path.dirname(os.path.abspath(p)) == os.path.abspath(SRC):
        for f, where, old, new in FIXES:
            if f == os.path.basename(p):
                i = s.index(old, s.index(where))
                s = s[:i] + new + s[i + len(old):]
        n = 1
        while n:  # a long name written in pieces
            s, n = re.subn(r'(DC_(?:OVERLAY_)?ROUTINE\([^")]*"[^"]*)"\s*\n\s*"', r'\1', s)
    return s


FIXES = {}
if os.path.exists(os.path.join(ROOT, '..', 'build', 'pending', 'hand', 'fixes.py')):
    exec(open(os.path.join(ROOT, '..', 'build', 'pending', 'hand', 'fixes.py'), encoding='utf-8').read(), FIXES)
NO_RESULT = FIXES.get('NO_RESULT', ())
FIXES = FIXES.get('FIXES', ())


HAND = hands()


def demangle(sym):
    """(name, parameters 'i' 'p' 'f' 'l', method, varargs) of a symbol; the parameters None for a C one."""
    m = re.match(r'(__\w\w(?=__)|__\w\w\w?(?=__)|\w+?)__(C?)(Q\d)?(\d+|(?=F))', sym)
    if not m or 'F' not in sym[m.end():] and m[4]:
        return sym, None, False, False
    i, cls = m.end(), ''
    if m[3]:
        n = int(m[3][1:])
        i = m.end(3)
        parts = []
        for _ in range(n):
            d = re.match(r'\d+', sym[i:])[0]
            parts.append(sym[i + len(d):i + len(d) + int(d)])
            i += len(d) + int(d)
        cls = parts[-1]
    elif m[4]:
        cls = sym[i:i + int(m[4])]
        i += int(m[4])
    if sym[i:i + 1] == 'C':
        i += 1
    if sym[i:i + 1] != 'F':
        return sym, None, False, False
    s, i, ps, va = sym[i + 1:], 0, [], False
    while i < len(s):
        ptr = False
        while i < len(s) and s[i] in 'CUSV':
            i += 1
        while i < len(s) and s[i] in 'PR':
            ptr = True
            i += 1
            while i < len(s) and s[i] in 'CUSV':
                i += 1
        if i >= len(s) or s[i] == '_':
            break
        c = s[i]
        if c == 'A' and re.match(r'A\d+_', s[i:]):
            i += re.match(r'A\d+_', s[i:]).end()
            while re.match(r'A\d+_', s[i:]):
                i += re.match(r'A\d+_', s[i:]).end()
            c = s[i]
        if c == 'F':  # a function: its parameters, then its result
            d, i = 1, i + 1
            while i < len(s) and s[i] != '_':
                d = re.match(r'\d+', s[i:])  # (a class's name may hold a _)
                i += len(d[0]) + int(d[0]) if d and i + len(d[0]) + int(d[0]) <= len(s) else 1
            i += 1
            while i < len(s) and s[i] in 'PCU':
                i += 1
            d = re.match(r'\d+', s[i:])
            i += len(d[0]) + int(d[0]) if d else 1
        elif c.isdigit():
            d = re.match(r'\d+', s[i:])[0]
            if d == '1' or i + len(d) + int(d) > len(s):  # 1: the 128-bit type (no class has a name of one letter)
                i += 1
                c = 'q'
            else:
                i += len(d) + int(d)
        elif c == 'Q':
            n, i = int(s[i + 1]), i + 2
            for _ in range(n):
                d = re.match(r'\d+', s[i:])[0]
                i += len(d) + int(d)
        else:
            i += 1
        if ptr:
            ps.append('p')
        elif c == 'v':
            pass
        elif c == 'e':
            va = True
        elif c == 'f':
            ps.append('f')
        elif c == 'q':
            ps.append('q')
        elif c in 'dxl':
            ps.append('l')
        elif c.isdigit() or c == 'Q':
            ps.append('l' if d == '12' and s[:i].endswith('12RS_STACKDATA') else 'p')  # (a script's value: two words, in one register)
        else:
            ps.append('i')
    n = m[1]
    n = {'__ct': 'construct', '__dt': 'destroy', '__as': 'assign', '__cl': 'call', '__vc': 'index', '__nw': 'operator_new', '__dl': 'operator_delete',
         '__nwa': 'operator_new_array', '__dla': 'operator_delete_array'}.get(n, n)
    cls = re.sub(r'\W+', '_', cls).strip('_')
    return (cls + '_' + n if cls else n), (['p'] if cls else []) + ps, bool(cls), va


class Files:
    def __init__(self, gen):
        self.T = Types()
        for p in sorted(glob.glob(HEADERS + '/*.h')):
            self.T.read(read(p))
        self.records = {n: dict(f) for n, f in self.T.structs.items()}
        self.rsizes, self.roffsets = dict(self.T.sizes), dict(self.T.offsets)
        self.shared = Types()  # the headers' own, whatever a source calls by the same names
        self.shared.__dict__.update(structs=dict(self.records), sizes=self.rsizes, offsets=self.roffsets, consts=dict(self.T.consts), views=dict(self.T.views),
                                    unions=set(self.T.unions), records=frozenset(self.records))
        for p in sorted(glob.glob(SRC + '/*.h')):
            self.T.read(read(p), True)
        self.hh = ''.join(read(p) for p in sorted(glob.glob(SRC + '/*.h')))
        self.img = {m: Image(f'{gen}/{m}.elf') for m in ('dc', 'title', 'dun')}

    def of(self, text):
        F = Types()
        F.__dict__.update(structs=dict(self.T.structs), sizes=dict(self.T.sizes), offsets=dict(self.T.offsets), views=dict(self.T.views),
                          consts=dict(self.T.consts), unions=set(self.T.unions), records=frozenset(self.records))
        F.read(text, True)
        # a source's own type of a name records.h has too: DC_FIELD and the views name records.h's
        for n in self.records:
            if self.records[n] != F.structs.get(n):
                F.structs['decomp::' + n] = self.records[n]
                F.sizes['decomp::' + n] = self.rsizes.get(n)
                for (a, f), o in list(self.roffsets.items()):
                    if a == n:
                        F.offsets['decomp::' + n, f] = o
        over = {n for n in self.records if 'decomp::' + n in F.structs}
        for n, ms in list(F.structs.items()) if over else ():  # (a record's members are records)
            if (n.startswith('decomp::') or n in self.records and n not in over) and any(t in over for t, _ in ms.values()):
                F.structs[n] = {f: ('decomp::' + t if t in over else t, d) for f, (t, d) in ms.items()}
        F._laid = {}
        return F


def key(a, module):
    return f'{module}:{a:#x}' if module else f'{a:#x}'


from kinds import field  # noqa: E402


def float_fields(g, T, out):
    """The fields read into a float register or written from one's arithmetic."""
    F = ('f+', 'f-', 'f*', 'f/', 'fcmp', 'f2i', 'fneg')

    def see(e):
        if e[0] in F:
            for x in e[2:]:
                if isinstance(x, tuple) and x[0] == 'mem' and x[2][1] == 'u32':
                    f = field(x[2], T)
                    if f:
                        out.add(f)
    for b in g.b.values():
        for s in b.s:
            for e in exprs(s):
                walk(e, see)
            if s[0] == 'set' and s[1][0] == 'f' and s[2][0] == 'mem' and s[2][2][1] == 'u32':
                f = field(s[2][2], T)
                if f:
                    out.add(f)
            if s[0] == 'store' and s[1][1] == 'u32' and (s[2][0] in F or s[2][0] == 'i2f' or s[2][0] == 'loc' and s[2][2][0] == 'f'):
                f = field(s[1], T)
                if f:
                    out.add(f)


class Signatures:
    def __init__(self, table):
        self.t = table

    def find(self, a, module):
        for m in ([module] if module else []) + ['', 'dun', 'title']:
            s = self.t.get(key(a, m))
            if s:
                return s
        return None

    def clobbers(self, a, module):
        """The caller-saved registers a routine changes, itself or by its calls; None: any of them."""
        s = self.find(a, module)
        c = s and s.get('clob')
        return None if c is None else {(x[0], x[1]) if len(x) > 1 else (x[0],) for x in c}


def tables(g, image):
    """The jump tables' switches: the case numbers from the table's words."""
    for b in g.b.values():
        t = b.t
        if t[0] != 'switch' or not t[2] or all(0 <= v < 0x100000 for v, _ in t[2]):
            continue
        by, e = dict(t[2]), t[1]
        at = len(b.s)  # each value as it was where it's read

        def before(l, at):
            return next(((j, b.s[j]) for j in range(at - 1, -1, -1) if b.s[j][0] == 'set' and b.s[j][1] == l), (0, None))
        # the target was read into a register or a local just before
        for _ in range(8):
            if e[0] in ('cv', 'sx', 'zx'):
                e = e[2]
            elif e[0] == 'loc':
                j, d = before(e[2], at)
                if d is None:
                    break
                at, e = j, d[2]
            else:
                break
        if e[0] != 'mem' or e[2][2][0] != 'at':
            raise Unsupported('jump table read')
        a = e[2][2][2]
        base, idx = 0, None
        todo = [(a, at)]
        for _ in range(12):
            if not todo:
                break
            x, at = todo.pop()
            if x[0] in ('cv', 'sx', 'zx'):
                todo.append((x[2], at))
            elif x[0] == '+':
                todo += [(x[2], at), (x[3], at)]
            elif x[0] == 'k':
                base += x[2]
            elif x[0] == '<<' and x[3][0] == 'k' and x[3][2] == 2:
                idx, read = x[2], at
            elif x[0] == 'loc':
                j, d = before(x[2], at)
                if d is None:
                    raise Unsupported('jump table index')
                todo.append((d[2], j))
            else:
                raise Unsupported('jump table address')
        if idx is None:
            raise Unsupported('jump table index')
        cases = []
        for i in range(4096):
            w = image.word((base & 0xffffffff) + 4 * i)
            if w not in by:
                if t[3] is not None and min(by) - 0x400 < w < max(by) + 0x400:  # (the source's default: the way out)
                    continue
                break
            cases.append((i, by[w]))
        if not cases:
            raise Unsupported('jump table words')
        # the registers the index was read from may be written again before the jump: keep it
        ls = locs(idx)
        v = ('v', -len(b.s) - 1000 * b.n - 1)
        at = 0
        for j, s in enumerate(b.s[:read]):  # (up to the table's read: the target may take the index's own register)
            if s[0] == 'set' and s[1] in ls:
                at = j + 1
        b.s.insert(at, ('set', v, conv(idx, 'i32')))
        b.keep = v
        dead = g.dead = getattr(g, 'dead', None) or type(b)(max(g.b) + 1)
        dead.t = ('ret',)
        b.t = ('switch', ('loc', 'i32', v), cases, cases[-1][1])
        yield v


def frames(body):
    """The stack pointer moved in the open, as call.open and call.close."""
    def move(m):
        n = sum(int(x.rstrip('ul'), 16) for x in m.groups() if x) & 0xffffffff
        return f'call.open({0x100000000 - n:#x}, {{}});' if n >> 31 else f'call.close({n:#x}, {{}});'
    body = re.sub(r'r\[1\]\.ud\[0\] = (0x\w+);\s*(?:r\[1\]\.ud\[0\] = r\[1\]\.ud\[0\] \| (0x\w+);\s*)?r\[29\]\.ud\[0\] = sx\(call\.sp\(\) \+ r\[1\]\.uw\[0\]\);', move, body)
    return re.sub(r'r\[29\]\.ud\[0\] = sx\(call\.sp\(\) \+ (0x\w+)\);', move, body)


def stacked(target, sigs, module):
    """The words of the frame's bottom a call to a function of more than eight arguments passes."""
    s = sigs.find(target[2], module) if target[0] == 'k' else None
    n = sum(t != 'f' for t in s['params'] or []) if s else 0
    return tuple(('mem', 'u64', ('lv', 'u64', ('at', 'u64', ('sp', 'u32', 8 * i)), ())) for i in range(max(0, n - 8)))


def routine(F, T, consts, funcs, text, m, sigs, collect=None, floats=None, handed=None):
    """One routine converted: (signature, body lines); with collect, its calls' facts only."""
    module = m[2] or ''
    a = int(m[3], 16)
    e = find_brace(text, m.end())
    img = F.img[module or 'dc']
    own = text[m.end():e]
    if 'struct ' in own:  # its own table types
        funcs = {**funcs, '#structs': {**funcs['#structs'], **helpers(own, T)['#structs']}}
    L = Lower(T, consts, funcs, img, module)
    L.cur = L.block()
    L.body(prune(Parser(idioms(frames(text[m.end() + 1:e - 1]))).statements()))
    g = Graph(L.blocks)
    for v in tables(g, img):
        L.vtype[v[1]] = 'i32'
    g.clean()
    if any(s[0] == 'site' for b in g.b.values() for s in b.s):
        raise Unsupported('a call written out')
    own = sigs.find(a, module)
    ret = own['ret']
    r = {'i': conv(('loc', 'u64', ('r', 2)), 'i32'), 'l': ('loc', 'u64', ('r', 2)), 'f': ('loc', 'u32', ('f', 0))}.get(ret)
    for b in g.b.values():
        if b.t[0] == 'ret' and r:
            b.t = ('ret', r)
    g.split_exits()
    ps, i, f = {}, 0, 0
    for t in own['params'] or []:
        if t == 'f':
            ps[FLT_ARGS[f]] = 'f'
            f += 1
        else:
            ps[INT_ARGS[i] if i < 8 else ('sa', i)] = t
            i += 1

    def sig_of(target):
        return own
    for b in g.b.values():
        b.s = [s if s[0] != 'call' else ('call', s[1], () if s[2:] and type(s[2]) is tuple else stacked(s[1], sigs, module), {'port': s[2][1], 'out': Lower.PORT[s[2][1]][1]} if s[2:] and type(s[2]) is tuple else {'from': s[2]} if s[2:] and s[2] and s[2] != 'tail' else None) for s in b.s]
    W = Webs(g, sig_of, ps, L)
    W.pool = getattr(F, 'pool', None)
    W.clob = lambda t: sigs.clobbers(t[2], module) if t[0] == 'k' else None
    W.handed = handed
    W.slots()
    W.reach()
    W.constants()
    facts = []

    def count(live):
        n = 0
        while n < 8 and W.valid(live, INT_ARGS[n], ps if own['params'] is not None else dict.fromkeys(INT_ARGS)):
            n += 1
        q = 0
        while q < 8 and W.valid(live, FLT_ARGS[q], ps if own['params'] is not None else dict.fromkeys(FLT_ARGS)):
            q += 1
        return n, q
    at = {}

    def visit(n, i, s, live):
        if s[0] == 'call' and not (s[3] and 'port' in s[3]):
            at[n, i] = count(live)
    for n in g.b:
        W.through(g.b[n], W.ins[n], visit)
    if collect is not None:
        if floats is not None:
            float_fields(g, T, floats)
        used, livein = {}, set()

        def see(n, i, s, live):
            for x in exprs(s):
                for l in locs(x):
                    mark(l, live)

        passed = {}

        def mark(l, live, back=False):
            for d in W.of(live, l):
                _, bn, bi = W.defs[d]
                if bi == 'entry':
                    if not back:
                        livein.add(l)
                elif g.b[bn].s[bi][0] == 'call':
                    (passed if back else used).setdefault((bn, bi), set()).add(l)
        for n in g.b:
            live = W.through(g.b[n], W.ins[n], see)
            if g.b[n].t[0] == 'ret':  # what it hands on, whether it is a result or only left there
                mark(('r', 2), live, True)
                mark(('f', 0), live, True)
                continue
            for x in texprs(g.b[n].t):
                for l in locs(x):
                    mark(l, live)
        for (n, i), (p, q) in at.items():
            t = g.b[n].s[i][1]
            u = used.get((n, i), set())
            back = passed.get((n, i), set())
            collect.append((key(t[2], '') if t[0] == 'k' else None, p, q, 'f' if ('f', 0) in u else 'i' if ('r', 2) in u else '',
                            module, m[4], key(a, module), ('i' if ('r', 2) in back else '') + ('f' if ('f', 0) in back else '')))
        gives = [[False, [], True], [False, [], True]]
        for n in g.b:
            if g.b[n].t[0] == 'ret':
                live = W.through(g.b[n], W.ins[n])
                for q, l in enumerate((('r', 2), ('f', 0))):
                    for d in W.of(live, l):
                        _, bn, bi = W.defs[d]
                        if bi == 'entry':
                            gives[q][2] = False
                            continue
                        x = g.b[bn].s[bi]
                        if x[0] == 'call' and x[1][0] == 'k':
                            gives[q][1].append((key(x[1][2], ''), module))
                        else:
                            gives[q][0] = True
        ints = max([n + 1 for n in range(8) if INT_ARGS[n] in livein] or [0])
        flts = max([n + 1 for n in range(8) if FLT_ARGS[n] in livein] or [0])
        return ints, flts, sorted(str(l) for l in livein if l not in INT_ARGS + FLT_ARGS + [('r', 2), ('f', 0)]), gives
    # the calls' arguments
    for b in g.b.values():
        for i, s in enumerate(b.s):
            if s[0] != 'call':
                continue
            if s[3] and 'port' in s[3]:
                regs, out, ret, _ = Lower.PORT[s[3]['port']]
                b.s[i] = ('call', s[1], s[2], {'addr': s[3]['port'], 'port': s[3]['port'], 'out': out, 'ret': ret,
                                               'params': ['i'] * len(regs), 'name': 'portSite', 'regs': regs})
                continue
            p, q = at[b.n, i]
            sig = sigs.find(s[1][2], module) if s[1][0] == 'k' else None
            if sig and not sig.get('varargs'):
                sig = dict(sig, addr=s[1][2])
            else:
                u = 'v'
                sig = {'addr': s[1][2] if s[1][0] == 'k' else None, 'params': (sig['params'] if sig else []) + ['i'] * (p - sum(t != 'f' for t in (sig or {'params': []})['params'])) +
                       ['f'] * (q if not sig else 0), 'ret': sig['ret'] if sig else None, 'varargs': True, 'name': sig['name'] if sig else None}
            if s[3] and s[3]['from']:  # (told: what the port's hook takes from the caller, its last arguments here)
                told = Lower.ASKED[s[3]['from']]
                sig = dict(sig, **{'from': s[3]['from'], 'told': told, 'params': list(sig['params']) + ['i'] * len(told)})
            b.s[i] = ('call', s[1], s[2], sig)
    # an unknown callee's result, by what is read after it
    used = {}

    def see2(n, i, s, live):
        for x in exprs(s):
            for l in locs(x):
                for d in W.of(live, l):
                    used.setdefault(W.defs[d][1:], set()).add(l)
    for n in g.b:
        live = W.through(g.b[n], W.ins[n], see2)
        for x in texprs(g.b[n].t):
            for l in locs(x):
                for d in W.of(live, l):
                    used.setdefault(W.defs[d][1:], set()).add(l)
    for b in g.b.values():
        for i, s in enumerate(b.s):
            if s[0] == 'call' and s[3]['ret'] is None:
                u = used.get((b.n, i), set())
                s[3]['ret'] = 'f' if ('f', 0) in u else 'i' if ('r', 2) in u else 'v'
    W.sig_of = None
    for b in g.b.values():
        out = []
        for s in b.s:
            if s[0] == 'call' and 'port' in s[3]:
                out.append(('call', s[1], tuple(conv(('loc', 'u64', ('r', x)), 'i32') if type(x) is int else conv(('sp', 'u32', x[2]), 'i32')
                                                for x in s[3]['regs']), s[3]))
                continue
            if s[0] == 'call':
                args, i, f = [], 0, 0
                told = s[3].get('told', [])
                for t in s[3]['params'][:len(s[3]['params']) - len(told)]:
                    if t == 'f':
                        args.append(('loc', 'u32', FLT_ARGS[f]))
                        f += 1
                    else:
                        if i >= 8:  # as its slot of the frame held it
                            args.append(conv(s[2][i - 8], 'u64' if t == 'l' else 'i32'))
                            i += 1
                            continue
                        args.append(conv(('loc', 'u64', INT_ARGS[i]), 'u64' if t == 'l' else 'q' if t == 'q' else 'i32') if t != 'q' else ('loc', 'q', INT_ARGS[i]))
                        i += 1
                args += [conv(('loc', 'u64', ('r', x)), 'i32') for x in told]
                s = ('call', s[1], tuple(args), s[3])
            out.append(s)
        b.s = out
    W.reach()
    W.constants()
    W.build()
    W.saves()
    W.types()
    W.fold()
    if W.pool:
        W.constant_pool()
    W.methods(sigs.t.get('methods', {}))
    W.booleans()
    W.thread()
    W.fold()
    W.conditions()
    W.fold()
    W.booleans()
    if re.search(r'__FP12RS_STACKDATA', m[4]) and ('r', 4) in W.params:
        W.rows = {W.params['r', 4]}
    W.apart()
    if W.addresses():
        W.fold()
    W.methods(sigs.t.get('methods', {}))
    W.fold()
    W.unset()
    from shape import asked_again, outer_turns, tidy
    from copies import copies
    from cases import cases
    body = shape(g)
    for _ in range(4):
        new = tidy(cases(body))
        if new == body:
            break
        body = new
    body = tidy(asked_again(body))
    body, _ = copies(loops(outer_turns(body)))
    from steps import steps
    body = steps(body, W.vt, set(W.params.values()))
    return own, W, L, body


def docs(text, at):
    """The parameters' names the comment above the routine gives, by its signature there."""
    lines = text[:at].rstrip(' ').rstrip('\n').split('\n')
    c = []
    while lines and lines[-1].strip().startswith('//'):
        c.insert(0, lines.pop().strip()[2:].strip())
    m = re.match(r'(?:[\w:<>*&]+[ *&]+)+?~?(?:\w+::)?~?(\w+)\(([^()]*)\)', ' '.join(c))
    if not m:
        return None
    out = []
    for p in m[2].split(','):
        q = re.match(r'\s*(?:const\s+)?[\w:<>]+(?:\s+(?:int|char|short|long))?[\s*&]+(\w+)(?:\[\w*\])*\s*$', p)
        out.append(q[1] if q and q[1] not in ('int', 'char', 'long', 'short') else None)
    return [] if m[2].strip() in ('', 'void') else out


CALL = re.compile(r'if \(call\.callGuest\(8, 0x\w+, 0x\w+\)\)(?:[ \t]*//[^\n]*)?\s*return;')


def unread(body, i):
    """Whether what a call left in v0 and f0 is plainly not looked at: both set, or another call made, straight after."""
    left = {'r[2]', 'f[0]'}
    for s in re.split(r'[;{}\n]', re.sub(r'//[^\n]*|^\s*\w+:', '', body[i:i + 4000], flags=re.M)):
        s = s.strip()
        if not s:
            continue
        if re.match(r'if \(call\.(callGuest|checkpoint)\(', s) and ('callGuest' in s) and not any(x in s for x in left):
            return True
        if re.match(r'(goto|break|continue|return|case|default|for|while|switch|do|else)\b', s):
            return False
        t, eq, v = s.partition(' = ')
        w = next((x for x in left if t in (x, x + '.ud[0]')), None) if eq else None
        if any(x in (v if w else s) for x in left) or 'fu[0]' in s:
            return False
        if w:
            left.discard(w)
            if not left:
                return True
    return False


def names_called(text, m, consts):
    """(address, module) of what a routine that can't be read may call: every address it writes or names."""
    body = text[m.end():find_brace(text, m.end())]
    body = CALL.sub(lambda c: '' if unread(body, c.end()) else c[0], body)
    out = {int(x, 16) for x in re.findall(r'\b0x[0-9a-f]{6,7}\b', body)}
    out |= {consts[x] for x in re.findall(r'\bk[A-Z]\w*', body) if x in consts}
    return {(x, m[2] or '') for x in out}


def collect_file(args):
    gen, path, table = args
    F = Files(gen)
    text = read(path)
    T = F.of(text)
    funcs = helpers(F.hh + text, T)
    sigs = Signatures(table)
    calls, live, bad, fl, blind = [], {}, [], set(), set()
    consts_of = dict(F.T.consts, **T.consts)
    for m in ROUTINE.finditer(text):
        try:
            live[key(int(m[3], 16), m[2])] = routine(F, T, T.consts, funcs, text, m, sigs, calls, fl)
        except Unsupported as x:
            blind |= names_called(text, m, consts_of)
            bad.append((os.path.basename(path), m[4], str(x)))
        except Exception as x:
            blind |= names_called(text, m, consts_of)
            f = traceback.extract_tb(x.__traceback__)[-1]
            bad.append((os.path.basename(path), m[4], f'PY {type(x).__name__} {x} {os.path.basename(f.filename)}:{f.lineno}'))
    return calls, live, bad, fl, blind


def names_table():
    """Every routine's symbol, module and result as the sources have them."""
    t = {}
    for p in sorted(glob.glob(SRC + '/*.cpp')):
        text = read(p)
        for m in ROUTINE.finditer(text):
            t[key(int(m[3], 16), m[2])] = {'sym': m[4], 'module': m[2] or '', 'ret': {'v0': 'i', 'f0': 'f', 'none': 'v'}[m[6]], 'ours': True,
                                           'pn': docs(text, text.rindex('\n', 0, m.start()) + 1)}
        for m in NATIVE.finditer(text):
            r = m[5].strip()
            t[key(int(m[3], 16), m[2])] = {'sym': m[4], 'module': m[2] or '', 'ours': True,
                                           'ret': 'v' if r == 'void' else 'f' if r == 'Float' else 'l' if r in ('uint64_t', 'int64_t') else 'i'}
        for m in re.finditer(r'DC_SHARED\((0x[0-9a-f]+),\s*"([^"]+)"', text):
            t[key(int(m[1], 16), '')] = {'sym': m[2], 'module': '', 'ret': None, 'ours': False}
    for s in t.values():
        s['name'], ps, s['method'], va = demangle(s['sym'])
        if s['sym'] == 'pop__10CRunScriptFv':  # its result's place first
            ps = ['p'] + ps
        if ps is not None and s['sym'].startswith('__dt__'):  # a destructor is told whether to free its object too
            ps = ps + ['i']
        s['params'] = ps
        s['mangled'] = ps is not None
        if s['sym'] in SDK:
            s['params'] = list(SDK[s['sym']])
        if va or s['sym'] in VARARGS:
            s['varargs'] = True
        if s['sym'] in DOUBLES:
            ps, s['ret'] = DOUBLES[s['sym']]
            s['params'] = list(ps)
        elif re.fullmatch(r'_?dpf(eq|ne|lt|le|gt|ge)', s['sym']):
            s['params'], s['ret'] = ['l', 'l'], 'i'
        elif s['sym'] == 'atof':
            s['params'], s['ret'] = ['i'], 'l'
        elif s['sym'] in DOUBLE_ONE:
            s['params'], s['ret'] = ['l'], 'l'
        elif s['sym'] in ('pow', 'atan2', 'fmod'):
            s['params'], s['ret'] = ['l', 'l'], 'l'
    return t


def run(gen, files, fn, extra, jobs=8):
    with ProcessPoolExecutor(jobs) as ex:
        return list(ex.map(fn, [(gen, p) + extra for p in files], chunksize=1))


# The C functions' arguments that are addresses, counted without the floats (sceVu0...: all but what is said here).
POINTERS = {'strcpy': (0, 1), 'strcat': (0, 1), 'strcmp': (0, 1), 'strncmp': (0, 1), 'strncpy': (0, 1), 'strcasecmp': (0, 1), 'strlen': (0,),
            'strchr': (0,), 'strtok': (0, 1), 'memcpy': (0, 1), 'memmove': (0, 1), 'memset': (0,), 'memcmp': (0, 1), 'atoi': (0,), 'atof': (0,),
            '__construct_array': (0,), 'sceMcSync': (1, 2), 'sceMcOpen': (2,), 'sceMcGetInfo': (2, 3, 4), 'sceMcGetDir': (2, 5),
            'sceMSIn_PutHsMsg': (0, 2), 'sceMSIn_PutMsg': (0,), 'sceGsExecStoreImage': (0, 1), 'sceGsExecLoadImage': (0, 1),
            'sceGsSetDefLoadImage': (0,), 'sceGsSetDefStoreImage': (0,), 'sceGsSwapDBuff': (0,), 'sceGsSetHalfOffset': (0,), 'scePadRead': (2,),
            'sceVu0RotTransPers': (0, 1, 2), 'sceVu0RotTransPersN': (0, 1, 2), 'sceVu0DropShadowMatrix': (0, 1)}


def said():
    """The names the sources' comments give the library's functions: callGuest(8, 0x105058, 0x233a10)) // sprintf."""
    out = {}
    for p in glob.glob(SRC + '/*.cpp'):
        for m in re.finditer(r'call(?:Guest|Site)\(8, (0x\w+), 0x\w+\)\)[ \t]*// ([A-Za-z_]\w*)$', read(p), re.M):
            out.setdefault(int(m[1], 16), {}).setdefault(m[2], 0)
            out[int(m[1], 16)][m[2]] += 1
    return {a: max(n, key=n.get) for a, n in out.items()}


def addresses(gen):
    """The values that may be a function's address handed about: the images' words, the sources' constants."""
    out = set()
    for m in ('dc', 'title', 'dun'):
        i = Image(f'{gen}/{m}.elf')
        for s in i.seg:  # what is loaded: not the symbols
            if s[0] == 1:
                out.update(memoryview(i.d[s[1]:s[1] + (s[4] & ~3)]).cast('I'))
    for p in glob.glob(SRC + '/*.cpp'):
        t = re.sub(r'DC_\w*(?:ROUTINE|FUNCTION|RESUMES|WAITS|WAITS_FOR|REPLACED|SHARED)\([^)]*|(?:callGuest|callSite)\(8, 0x\w+|tailCall\(0x\w+|//[^\n]*|constexpr Function<0x\w+', '', read(p))
        out.update(int(x, 16) for x in re.findall(r'\b0x[0-9a-f]+\b', t))
    return out


def arguments(gen, t):
    """The argument registers each routine reads, itself or by a call it ends in, from the game's own code."""
    imgs = {m or '': Image(f'{gen}/{m or "dc"}.elf') for m in ('', 'title', 'dun')}
    reads, wants = {}, {}
    sg = Signatures(t)

    def key_of(m, c):
        return (m if m and imgs[m].word(c) is not None else '', c)
    todo = [(m, int(a, 16)) for m, a in (kk.split(':') if ':' in kk else ('', kk) for kk in t)]
    now = set(todo)
    while now:
        x = now.pop()
        m, a = x

        def known(c, tail):
            y = key_of(m, c)
            wants.setdefault(y, set()).add(x)
            if y not in reads:
                reads[y] = frozenset()
                now.add(y)
            ch = sg.clobbers(c, m)
            s = sg.find(c, m)
            most = ALL
            if s and s['params'] is not None and (s['ours'] or s['mangled'] or s.get('varargs')):  # as it is declared
                n = sum(x != 'f' for x in s['params'])
                most = frozenset(INT_ARGS[:n] + FLT_ARGS[:len(s['params']) - n])
            return reads[y] & most, ALL if ch is None else frozenset(ch)
        got = imgs[m].arguments(a, known)
        if got != reads.get(x):
            reads[x] = got
            now |= wants.get(x, set())
    of = lambda kk: (kk.split(':')[0] if ':' in kk else '', int(kk.split(':')[-1], 16))
    return {kk: reads[of(kk)] for kk in t}, {kk: imgs[of(kk)[0]].stacked.get(of(kk)[1], 0) for kk in t}


ALL = frozenset(INT_ARGS + FLT_ARGS)


def clobbers(gen, t):
    """The caller-saved registers each routine changes, itself or by its calls, from the game's own code: its compiler
    keeps values in those a function it knows leaves alone."""
    imgs = {m or '': Image(f'{gen}/{m or "dc"}.elf') for m in ('', 'title', 'dun')}
    keep = set(CLOBBER)
    own, todo = {}, [tuple(kk.split(':')) if ':' in kk else ('', kk) for kk in t]
    todo = [(m, int(a, 16)) for m, a in todo]
    while todo:
        x = todo.pop()
        if x in own:
            continue
        m, a = x
        regs, calls = imgs[m].changes(a)
        cs = [None if c is None else (m if m and imgs[m].word(c) is not None else '', c) for c in calls]
        own[x] = (regs & keep, cs)
        todo += [c for c in cs if c]
    now = {x: set(r) for x, (r, c) in own.items()}
    full = set()
    change = True
    while change:
        change = False
        for x, (r, cs) in own.items():
            if x in full:
                continue
            if any(c is None or c in full for c in cs):
                full.add(x)
                change = True
                continue
            for c in cs:
                if not now[c] <= now[x]:
                    now[x] |= now[c]
                    change = True
    for kk, s in t.items():
        m, a = kk.split(':') if ':' in kk else ('', kk)
        x = (m, int(a, 16))
        s['clob'] = None if x in full else sorted(now[x])
    print(sum(s['clob'] is not None for s in t.values()), 'whose changed registers are known')


def signatures(gen):
    t = names_table()
    probe = {k: dict(s, params=s['params'], ret=s['ret'] or 'v') for k, s in t.items()}
    files = sorted(glob.glob(SRC + '/*.cpp'), key=lambda p: -os.path.getsize(p))
    clobbers(gen, probe)
    for kk, s in probe.items():
        t[kk]['clob'] = s['clob']
    res = run(gen, files, collect_file, (probe,))
    lo, rets, bad, odd, hands = {}, {}, [], [], {}
    sg = Signatures(t)
    flo, blind = set(), set()
    for calls, live, b, fl, bl in res:
        blind |= bl
        bad += b
        for kk, (i, f, other, gives) in live.items():
            s = t[kk]
            s['gives'] = gives
            if s['params'] is None:
                s['live'] = (i, f)
            if other:
                odd.append((s['sym'], other))
        flo.update(fl)
        for a, p, q, u, module, by, at, back in calls:
            if a is None:
                continue
            s = sg.find(int(a, 16), module)
            if s is None:
                s = t[a] = {'sym': 'at_' + a[2:], 'name': 'at_' + a[2:], 'module': '', 'ret': None, 'ours': False, 'params': None, 'mangled': False, 'method': False}
            kk = key(int(a, 16), s['module'])
            s['called'] = True
            x = lo.setdefault(kk, [8, 8])
            x[0], x[1] = min(x[0], p), min(x[1], q)
            if u:
                rets.setdefault(kk, set()).add(u)
            for x in back:
                hands.setdefault((at, x), set()).add(kk)
    # the library's functions (their symbols give no types): what they read
    imgs = {m: Image(f'{gen}/{m or "dc"}.elf') for m in ('', 'title', 'dun')}
    names = said()
    for kk, s in t.items():
        if s['ours'] or s['params'] is not None:
            continue
        a = int(kk.split(':')[-1], 16)
        if s['sym'] == 'at_' + kk.split(':')[-1][2:] and a in names:
            s['name'] = names[a]
        if imgs[s['module']].variadic(a):
            s['varargs'] = True
            s['params'] = ['i'] * min(lo.get(kk, (0, 0))[0], 8)
    reads, more = arguments(gen, t)
    for kk, s in t.items():
        if s['params'] is None and not s['ours']:
            s['live'] = tuple(max([n + 1 for n, l in enumerate(ls) if l in reads[kk]] or [0]) for ls in (INT_ARGS, FLT_ARGS))
            if s['live'][0] == 8:
                s['live'] = (8 + more[kk], s['live'][1])
        elif s['params'] is not None and more[kk] and sum(x != 'f' for x in s['params']) != 8 + more[kk]:
            odd.append((s['sym'], 'on the stack', more[kk], 'declared', s['params']))
    # what a routine leaves in v0 or f0 is a result when it sets it, or a call of its own that gives one does
    given = [{kk for kk, s in t.items() if not s.get('gives') or s['gives'][q][0]} for q in (0, 1)]
    for q in (0, 1):
        change = True
        while change:
            change = False
            for kk, s in t.items():
                if kk not in given[q]:
                    for a, module in s['gives'][q][1]:
                        c = sg.find(int(a, 16), module)
                        if c is None or key(int(a, 16), c['module']) in given[q]:
                            given[q].add(kk)
                            change = True
                            break
    taken = addresses(gen)
    # one leaves a result on every way out, unless it leaves what its caller, or a call that gives none, had there
    every = [{kk for kk, s in t.items() if s['ret'] not in (('v', 'f') if q == 0 else ('v', 'l')) and (not s.get('gives') or s['gives'][q][2])} & given[q] for q in (0, 1)]
    for kk, s in t.items():
        if s['sym'] in NO_RESULT:
            rets.pop(kk, None)
            for q in (0, 1):
                given[q].discard(kk), every[q].discard(kk)
    for q in (0, 1):
        change = True
        while change:
            change = False
            for kk in list(every[q]):
                for a, module in (t[kk].get('gives') or ((), ()))[q][1] if t[kk].get('gives') else ():
                    c = sg.find(int(a, 16), module)
                    if c is not None and key(int(a, 16), c['module']) not in every[q]:
                        every[q].discard(kk)
                        change = True
                        break
    base = {kk: set(u) for kk, u in rets.items()}
    # a result is read by what a caller does with it, or handed on by one whose own is read
    marks = {'i': 'i', 'f': 'f', 'l': 'i'}
    todo = [(kk, x) for kk, u in rets.items() for x in u]
    todo += [(kk, marks[s['ret']]) for kk, s in t.items() if s['ours'] and s['ret'] in marks and int(kk.split(':')[-1], 16) in taken
             and kk in every[s['ret'] == 'f']]
    # and by a routine this can't read, for all it knows, when it is set on every way out
    for a, module in blind:
        s = sg.find(a, module)
        if s and s['ours'] and s['ret'] in marks and key(a, s['module']) in every[s['ret'] == 'f']:
            todo.append((key(a, s['module']), marks[s['ret']]))
    seen2 = set()
    while todo:
        kk, x = todo.pop()
        if (kk, x) in seen2 or kk not in given[x == 'f'] or kk not in every[x == 'f'] and x not in base.get(kk, ()):
            continue
        seen2.add((kk, x))
        rets.setdefault(kk, set()).add(x)
        todo += [(c, x) for c in hands.get((kk, x), ())]
    for kk, s in t.items():
        p, q = lo.get(kk, (0, 0))
        if s['params'] is None:
            i, f = s.get('live', (p, q))
            s['params'] = ['i'] * i + ['f'] * f
            if s.get('live') and kk in lo and (i > p or f > q):
                odd.append((s['sym'], 'live in', (i, f), 'passed', (p, q)))
        elif s['ours'] or s['mangled']:
            i, f = sum(x != 'f' for x in s['params']), s['params'].count('f')
            if kk in lo and (min(i, 8) > p or f > q):
                odd.append((s['sym'], 'named', (i, f), 'passed', (p, q)))
        u = rets.get(kk, set())
        a = int(kk.split(':')[-1], 16)
        s.pop('gives', None)
        u = {x for x in u if kk in given[x == 'f']}
        if s['ours'] and s['ret'] in ('i', 'f') and not u:
            s['ret'] = 'v'  # nothing reads what it leaves there
        if s['ret'] == 'i' and 'f' in u and kk in given[1]:
            s['ret'] = 'f'
        elif s['ret'] == 'f' and base.get(kk) == {'i'} and kk in given[0]:
            s['ret'] = 'i'  # (its header said f0)
        if s['ret'] in (None, 'v') and u:
            u2 = {x for x in base.get(kk, ()) if kk in given[x == 'f']} or {x for x in u if kk in given[x == 'f']}
            s['ret'] = ('f' if 'f' in u2 and not s['ours'] else 'i' if 'i' in u2 else 'f') if u2 else 'v'
        s['ret'] = s['ret'] or 'v'
        if u and s['ret'] != 'l' and u != {s['ret']}:
            odd.append((s['sym'], 'returns', s['ret'], 'read as', sorted(u)))
    # what a C function takes by its address
    for s in t.values():
        if not s['mangled'] and s['params']:
            n = s['name']
            q = POINTERS.get(n, range(8) if n.startswith('sceVu0') else ())
            at = [i for i, x in enumerate(s['params']) if x == 'i']
            for i in q:
                if i < len(at):
                    s['params'][at[i]] = 'p'
    # one C++ name each
    types = set(Files(gen).T.structs)
    seen = {}
    for kk in sorted(t):
        s = t[kk]
        n = re.sub(r'\W', '_', s['name'])
        if n in types:
            n = 'Do' + n
        if n in RESERVED or n.startswith('_') and not s['ours']:
            n = 'game_' + n.lstrip('_')
        seen.setdefault(n, []).append(kk)
    given = set()
    for n, ks in sorted(seen.items(), key=lambda x: (x[0][-1:].isdigit(), x[0])):
        for i, kk in enumerate(sorted(ks, key=lambda x: (t[x]['module'] != '', len(t[x]['params']), x))):
            m, j = n if i == 0 else f'{n}_{t[kk]["module"]}' if t[kk]['module'] else f'{n}2', 3
            while m in given:
                m, j = f'{n}{j}', j + 1
            given.add(m)
            t[kk]['name'] = m
    methods = virtuals(gen, t, imgs)
    header(t)
    json.dump(dict(t, floats=sorted(flo), methods=methods), open(CACHE, 'w'), indent=0)
    return t, bad, odd


def virtuals(gen, t, imgs):
    """What each virtual method takes: {'CObjectFrameVtbl.step': its signature}, from the class's own table in the game."""
    import globals as data
    T, sg, out = Files(gen).T, Signatures(t), {}
    tables = {}
    for m in ('dc', 'dun', 'title'):
        for a, (name, _) in data.Elf(f'{gen}/{m}.elf').data.items():
            v = re.match(r'__vt__(\d+)(\w+)$', name)
            if v:
                tables.setdefault(v[2][:int(v[1])] + 'Vtbl', (m if m != 'dc' else '', a))
    for S, (m, a) in tables.items():
        for at, f, kind, dims, _ in T.laid(S) or ():
            if dims:
                continue
            to = imgs[m].word(a + at)
            s = to and sg.find(to, m)
            if s and s['params'] is not None and not s.get('varargs'):
                out[f'{S}.{f}'] = {k: s.get(k) for k in ('sym', 'name', 'params', 'ret', 'method', 'pn', 'named')}
    print(len(out), 'virtual methods')
    return out


def shared():
    """The records every source sees: {name as the sources write it: its namespace}."""
    out = {}
    for p, space in [(os.path.join(HEADERS, 'records.h'), 'decomp')] + [(p, 'game') for p in sorted(glob.glob(SRC + '/*.h'))]:
        for n in re.findall(r'^    struct (?:alignas\(\w+\) )?(\w+)[^;\n]*\n    \{', read(p), re.M):
            if space == 'decomp':
                out['decomp::' + n] = 'decomp'
            out[n] = space
    return out


def header(t):
    c = {'i': 'int', 'p': 'Address', 'f': 'Float', 'l': 'uint64_t', 'q': 'Quad', 'v': 'void'}
    where, ahead = shared(), []
    used = {s['answers'].lstrip('*') for s in t.values() if s.get('answers')}
    for space in ('decomp', 'game'):
        names = sorted({x.split('::')[-1] for x in used if where.get(x) == space})
        ahead += ['namespace dc::' + space, '{'] + [f'    struct {x};' for x in names] + ['}', ''] if names else []
    out = ['// Dark Cloud decompilation: the game\'s functions, to call (game.h, Function): `CObject_SetPosition(object, x, y, z);`.',
           '// Generated by decomp/tools/native/native.py --signatures, from the symbols\' names and every call in the sources.', '#pragma once', '',
           '#include "dc/decomp/game.h"', '', *ahead, 'namespace dc::game::functions', '{', '    using namespace decomp;', '']
    for kk in sorted(t, key=lambda x: (t[x]['module'], int(x.split(':')[-1], 16))):
        s = t[kk]
        if not s.get('called') and not s['ours']:
            continue
        a = kk.split(':')[-1]
        ns = param_names(s) or s.get('named') or []
        ns = [n if n and not re.fullmatch(r'a\d+', n) else '' for n in ns] if len(ns) == len(s['params']) else [''] * len(s['params'])
        ns = [n if n not in ns[:i] else '' for i, n in enumerate(ns)]
        ps = ', '.join(c[p] + (' ' + n if n and n not in RESERVED | KEYWORDS else '') for p, n in zip(s['params'], ns))
        kind = 'Variadic' if s.get('varargs') else 'Function'
        T = s.get('answers')
        r = c[s['ret']]
        if T:
            q = T.lstrip('*')
            n = 1 + len(T) - len(q)
            r = 'Pointer<' * n + {'i32': 'int', 'u32': 'uint32_t', 'f32': 'Float', 'i8': 'char', 'u8': 'uint8_t', 'i16': 'int16_t', 'u16': 'uint16_t', 'u64': 'uint64_t', 'i64': 'int64_t', 'q': 'Quad'}.get(q, q) + '>' * n
        out.append(f'    inline constexpr {kind}<{a}, {r}({ps})> {s["name"]}{{}}; // {s["sym"]}')
    out += ['}', 'namespace dc::game', '{', '    using namespace functions;', '}', '']
    open(os.path.join(INC, 'functions.h'), 'w', newline='\n', encoding='utf-8').write('\n'.join(out))


def save(path, text):
    for i in range(20):  # (an editor or git looking at the file holds it for a moment)
        try:
            with open(path, 'w', newline='\n', encoding='utf-8', errors='surrogateescape') as f:
                f.write(text)
            return
        except OSError:
            if i == 19:
                raise
            time.sleep(0.2)


def virtual_calls(text, methods):
    """callAt<void>(chara->vtable->initialize, chara) -> chara->vtable->initialize(chara), in what is written by hand."""
    count, void = {}, {k.split('.')[1] for k, s in methods.items() if s['ret'] == 'v'}
    for k, s in methods.items():
        count.setdefault(k.split('.')[1], set()).add(len(s['params']))
    out, at = [], 0
    for m in re.finditer(r'callAt<(\w+)>\(((?:[^(),]|\([^()]*\))*vtable->(\w+)), ', text):
        i, d, n = m.end(), 1, 1
        while d:
            d += {'(': 1, ')': -1}.get(text[i], 0)
            n += d == 1 and text[i] == ','
            i += 1
        if count.get(m[3]) == {n} and (m[1] == 'void' or m[3] not in void):
            out += [text[at:m.start()], m[2], '(']
            at = m.end()
    return ''.join(out) + text[at:]


def convert_file(args):
    gen, path, table, only, write = args
    F = Files(gen)
    text = read(path)
    T = F.of(text)
    funcs = helpers(F.hh + text, T)
    sigs = Signatures(table)
    ids = set(re.findall(r'\b[A-Za-z_]\w*\b', re.sub(r'//[^\n]*|"[^"\n]*"', '', text)))
    done, bad, edits = [], [], []
    import kinds
    import globals as data
    elfs = {x: data.Elf(f'{gen}/{x}.elf') for x in ('dc', 'dun', 'title')}
    pool, used = data.literals(elfs['dc']), set()
    elfs[''] = None
    F.pool = data.Globals({}, '', elfs, pool)
    kind, whole, mine = dict(table.get('kinds', {})), text, {}
    if table.get('own', {}).get(os.path.basename(path)):  # the source's own structs
        mine = kinds.decide(table['own'][os.path.basename(path)], T)
        whole, got = kinds.declare(text, mine, T, '%')
        kind.update(got)
        kind.update({k[1:]: v for k, v in got.items() if k[1:].split('.')[0] not in F.records})
    fnames = {s['name'] for s in table.values() if isinstance(s, dict) and 'name' in s}
    floats = {tuple(x) for x in table.get('floats', [])}
    strings = {}
    for x in re.finditer(r'(0x2[0-9a-f]{5}|0x1[def][0-9a-f]{5})\b[^;\n]*;[ \t]*// ("(?:[^"\\\n]|\\.)*")', text):
        strings[int(x[1], 16)] = x[2]
    views = set(T.views)
    gnames = {v[0] for x in table.get('globals', {}).values() for v in x.values()}
    for m in ROUTINE.finditer(text):
        if only and not any(o == m[4] or o == m[3] or o.endswith('*') and m[4].startswith(o[:-1]) for o in only):
            continue
        if m[4] in WHOLE:
            end = find_brace(text, m.end())
            r = re.compile(r'\s*DC_(?:OVERLAY_)?RESUMES\((?:\w+, )?' + m[3] + r',[^)]*\);').match(text, end)
            at = text.rindex('\n', 0, m.start()) + 1
            while re.match(r' *//', text[text.rindex('\n', 0, at - 1) + 1:at]):
                at = text.rindex('\n', 0, at - 1) + 1
            comment = text[at:text.rindex('\n', 0, m.start()) + 1]
            edits.append((at, r.end() if r else end, WHOLE[m[4]].replace('    //~\n', comment)))
            done.append((os.path.basename(path), m[4], WHOLE[m[4]].count('\n') + 1, 0))
            continue
        hand = HAND.get(f"{m[4]}@{m[3]}") or HAND.get(m[4])
        if hand:
            own = sigs.find(int(m[3], 16), m[2] or '')
            rt, ps, body = hand
            new = f'DC_{m[1] or ""}FUNCTION({m[2] + ", " if m[2] else ""}{m[3]}, "{m[4]}", {rt}, {own["name"]}, ({ps}))\n    {{\n{body}\n    }}'
            end = find_brace(text, m.end())
            r = re.compile(r'\s*DC_(?:OVERLAY_)?RESUMES\((?:\w+, )?' + m[3] + r',[^)]*\);').match(text, end)
            edits.append((m.start(), r.end() if r else end, new))
            done.append((os.path.basename(path), m[4], body.count('\n') + 1, 0))
            continue
        try:
            Lower.last = None
            own, W, L, body = got = routine(F, T, T.consts, funcs, text, m, sigs)
            pn = param_names(own)
            if pn and W.memframe:  # (frame is the stack's)
                pn = ['cframe' if n == 'frame' else n for n in pn]

            def callee(a):
                s = sigs.find(a, m[2] or '')
                return (s['name'], s) if s else (None, None)
            hidden = set()

            def emit(W, body):
                E = Emit(W, own, pn, callee, fnames | views | {'frame'} | {n for n in gnames if len(n) > 4} | hidden, strings, floats)
                E.kinds = kind
                E.names = data.Globals(table.get('globals', {}), m[2] or '', elfs, pool) if table.get('globals') else None
                return E, E.run(body, 2)
            E, lines = emit(W, body)
            both = lambda E: E.names and E.names.used & ({*E.name.values()} | {n for _, n in E.framed.values()} | {n for _, _, n in E.plist})
            if both(E):  # (a variable may have the name of data the routine doesn't mention)
                hidden |= both(E)
                E, lines = emit(W, body)
            if W.memframe:  # the words apart from the objects handed out: variables too
                try:
                    _, W2, L2, body2 = routine(F, T, T.consts, funcs, text, m, sigs, handed=E.handed(E.body))
                    if W2.late:
                        E, lines = emit(W2, body2)
                        if both(E):
                            hidden |= both(E)
                            E, lines = emit(W2, body2)
                        W, L = W2, L2
                except Unsupported as x:
                    if os.environ.get('LATE'):
                        print('kept in the frame:', m[4], x)
            out = '\n'.join(lines)
            if E.used_world > 1:
                out = '        World &w = world();\n' + out.replace('@W', 'w') if 'w' not in E.name.values() else out.replace('@W', 'world()')
            else:
                out = out.replace('@W', 'world()')
            out = ''.join(f'        Pointer<{t}> {n}(frame + {max(o, ~o):#x});\n' for o, (t, n) in sorted(E.framed.items(), key=lambda x: max(x[0], ~x[0])) if re.search(rf'\b{n}\b', out)) + out
            if getattr(W, 'memframe', False) and 'frame + ' in out or re.search(r'\bframe\b', out) and W.memframe:
                out = f'        Frame<{L.frame:#x}> frame;\n' + out
            ct = lambda t: f'Pointer<{E.ptype(t[1:])}>' if t[0] == '*' else {'F': 'Float', 'u64': 'uint64_t', 'i32': 'int', 'q': 'Quad'}.get(t, t)
            ps = ', '.join(f'{ct(t)} {n}' for t, _, n in E.plist)
            rt = f"Pointer<{E.ptype(own['answers'])}>" if own.get('answers') else {'v': 'void', 'i': 'int', 'l': 'uint64_t', 'f': 'Float'}[own['ret']]
            head = f'DC_{m[1] or ""}FUNCTION({m[2] + ", " if m[2] else ""}{m[3]}, "{m[4]}", {rt}, {own["name"]}, ({ps}))'
            new = head + '\n    {\n' + out + '\n    }'
            end = find_brace(text, m.end())
            r = re.compile(r'\s*DC_(?:OVERLAY_)?RESUMES\((?:\w+, )?' + m[3] + r',[^)]*\);').match(text, end)
            edits.append((m.start(), r.end() if r else end, new))
            done.append((os.path.basename(path), m[4], len(lines), out.count('goto ')))
            used |= E.names.used if E.names else set()
        except Unsupported as x:
            bad.append((os.path.basename(path), m[4], str(x), str(Lower.last)[:260]))
        except Exception as x:
            f = traceback.extract_tb(x.__traceback__)[-1]; os.environ.get("TB") and traceback.print_exc()
            bad.append((os.path.basename(path), m[4], f'PY {type(x).__name__} {x} {os.path.basename(f.filename)}:{f.lineno}', str(Lower.last)[:260]))
    shown = [e[2] for e in edits]
    taken = [e[:2] for e in edits]
    for m in ROUTINE.finditer(text):  # those kept in the register form: a result nobody reads is none
        s = sigs.find(int(m[3], 16), m[2] or '')
        if not any(a <= m.start() < b for a, b in taken) and s and s['ret'] == 'v' and m[6] in ('v0', 'f0'):
            edits.append((m.start(6), m.end(6), 'none'))
    edits.sort()
    if write and edits:
        for a, b, new in reversed(edits):
            text = text[:a] + new + text[b:]
        if mine:
            text = kinds.declare(text, mine, T, '%')[0]
        if 'dc/decomp/globals.h' not in text and 'dc/decomp/functions.h' in text:
            text = text.replace('#include "dc/decomp/functions.h"\n', '#include "dc/decomp/functions.h"\n#include "dc/decomp/globals.h"\n', 1)
        if 'dc/decomp/functions.h' not in text:
            text = re.sub(r'#include "dc/decomp/routine.h"\n', '#include "dc/decomp/functions.h"\n#include "dc/decomp/globals.h"\n#include "dc/decomp/routine.h"\n', text, count=1)
        save(os.path.join(OUT, os.path.basename(path)), virtual_calls(text, table.get('methods', {})))
    return done, bad, shown if not write else [], used


def summary(bad, n=45):
    c = {}
    for _, s, w, *_ in bad:
        c.setdefault(re.sub(r'0x\w+|\b\d+\b', '#', w)[:90], []).append(s)
    for w, ss in sorted(c.items(), key=lambda x: -len(x[1]))[:n]:
        print(f'{len(ss):5} {w}   {ss[0]}')


def votes_file(args):
    """What one source's routines take each field for (kinds.py)."""
    gen, path, table = args
    import kinds
    F = Files(gen)
    text = read(path)
    T = F.of(text)
    funcs = helpers(F.hh + text, T)
    sigs = Signatures(table)
    out, names = {}, {}
    for m in ROUTINE.finditer(text):
        try:
            own, W, L, body = routine(F, T, T.consts, funcs, text, m, sigs)

            def callee(a):
                s = sigs.find(a, m[2] or '')
                return (s['name'], s) if s else (None, None)
            E = Emit(W, own, param_names(own), callee, set(), {}, set())
            E.run(body, 2)
            names[key(int(m[3], 16), m[2])] = [n for _, _, n in E.plist]
            for n, c in E.passes(E.body).items():
                for i, d in c.items():
                    p = names.setdefault('>' + n, {}).setdefault(i, {})
                    for x, k in d.items():
                        p[x] = p.get(x, 0) + k
            V = kinds.Votes(E, out)
            V.module = m[2] or ''
            V.body(E.body)
        except Exception as x:
            pass
    mine = {k if k[0] == '%' else '%' + k: v for k, v in out.items() if k[0] != '&' and (k[0] == '%' or k.split('.')[0] not in F.records)}
    out = {k: v for k, v in out.items() if k not in mine and '%' + k not in mine}
    return path, {k: v for k, v in out.items() if k not in mine}, mine, names


def field_kinds(gen):
    """Each field's kind, over every source; the headers' members declared so."""
    import kinds
    table = json.load(open(CACHE))
    files = sorted(glob.glob(SRC + '/*.cpp'), key=lambda p: -os.path.getsize(p))
    votes, mine, passed = {}, {}, {}
    for path, v, own, names in run(gen, files, votes_file, (table,)):
        for kk, ns in names.items():
            if kk[0] == '>':
                for i, d in ns.items():
                    p = passed.setdefault(kk[1:], {}).setdefault(i, {})
                    for x, k in d.items():
                        p[x] = p.get(x, 0) + k
            elif kk in table:
                table[kk]['named'] = ns
        for f, c in v.items():
            d = votes.setdefault(f, {})
            for x, n in c.items():
                d[x] = d.get(x, 0) + n
        if own:
            mine[os.path.basename(path)] = own
    seen = shared()
    for s in table.values():
        if isinstance(s, dict) and s.get('name') in passed:
            d = passed[s['name']].pop('=', {})
            T = max(sorted(d), key=d.get, default='-')
            s.pop('answers', None)
            if s['ret'] == 'i' and not s.get('varargs') and not re.search(r'operator_new|new_array|[Mm]alloc', s['name']) and T != '-' and d[T] * 3 >= 2 * sum(d.values()):
                q = T.lstrip('*')
                if q in SIZE or q in seen:
                    s['answers'] = T[1:]
            best = {i: max(sorted(d), key=d.get) for i, d in passed[s['name']].items()}
            s['passed'] = {i: x for i, x in best.items() if passed[s['name']][i][x] * 5 >= 2 * sum(passed[s['name']][i].values())}
    F = Files(gen)
    T = F.shared
    kind = kinds.decide(votes, T, F.records)
    done = {}
    for h in ('records.h', 'world.h'):
        text, got = kinds.declare(read(os.path.join(HEADERS, h)), kind, T)
        text = kinds.virtuals(text, table.get('methods', {}))
        done.update(got)
        ahead = sorted({k[1:].replace('decomp::', '') for k in got.values() if k[0] == '*' and k[1:] not in kinds.ELEMENT})
        text = re.sub(r'(\nnamespace dc::(?:decomp|game)\n\{\n)', lambda m: m[1] + ''.join(f'    struct {x};\n' for x in ahead) + '\n', text, count=1)
        save(os.path.join(INC, h), text)
    table['kinds'], table['own'], table['votes'] = done, mine, votes
    import globals as data
    elfs = {m: data.Elf(f'{gen}/{m}.elf') for m in ('dc', 'dun', 'title')}
    taken = {s['name'] for s in table.values() if isinstance(s, dict) and 'name' in s} | set(T.structs) | set(T.views) | set(T.consts)
    for p in glob.glob(SRC + '/*.*'):  # (the sources' own types)
        taken.update(re.findall(r'\b(?:struct|class|union|enum|enum class|using)\s+(\w+)', read(p)))
    table['globals'] = data.choose(votes, T, elfs, taken, F.records)
    json.dump(table, open(CACHE, 'w'), indent=0)
    header({k: s for k, s in table.items() if isinstance(s, dict) and 'sym' in s})
    n = lambda c: sum(k[0] == c for k in done.values())
    print(len(votes), 'fields used;', n('F'), 'floats,', n('*'), 'pointers,', n('S'), 'signed;', len(kind) - len(done), 'not declared so')
    print(sorted(set(kind) - set(done))[:40])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('gen')
    ap.add_argument('files', nargs='*')
    ap.add_argument('--signatures', action='store_true')
    ap.add_argument('--kinds', action='store_true')
    ap.add_argument('--write', action='store_true')
    ap.add_argument('--show', action='store_true')
    ap.add_argument('--report', action='store_true')
    ap.add_argument('--only', default='')
    ap.add_argument('--why', default='', help='a file for the routines left, each with the statement it fails on')
    a = ap.parse_args()
    if a.signatures:
        t, bad, odd = signatures(a.gen)
        print(len(t), 'functions;', len(bad), 'routines not read')
        summary(bad)
        print(len(odd), 'odd')
        for o in [x for x in odd if len(x) > 2][:200]:
            print('  ', *o)
        return
    if a.kinds:
        return field_kinds(a.gen)
    table = json.load(open(CACHE))
    files = [os.path.join(SRC, os.path.basename(f)) for f in a.files] or sorted(glob.glob(SRC + '/*.cpp'))
    files.sort(key=lambda p: -os.path.getsize(p))
    only = [x for x in a.only.split(',') if x]
    args = (table, only, a.write)
    res = run(a.gen, files, convert_file, args) if len(files) > 1 else [convert_file((a.gen, files[0]) + args)]
    done = [d for r in res for d in r[0]]
    bad = [b for r in res for b in r[1]]
    if a.show:
        for r in res:
            for s in r[2]:
                print(s + '\n')
    if a.write and not only and not a.files and table.get('globals'):
        import globals as data
        save(os.path.join(INC, 'globals.h'), data.header(table['globals'], set().union(*(r[3] for r in res))))
    print(len(done), 'converted,', sum(d[2] for d in done), 'lines,', sum(d[3] for d in done), 'gotos in', sum(1 for d in done if d[3]), 'routines;', len(bad), 'left')
    summary(bad)
    if a.why:
        with open(a.why, 'w', encoding='utf-8') as f:
            f.writelines(f'{b[2][:60]:60} {b[1][:44]:44} {b[0]} {b[3] if len(b) > 3 else ""}\n' for b in sorted(bad, key=lambda b: b[2]))


if __name__ == '__main__':
    main()
