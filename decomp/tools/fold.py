"""Fold the decompiled routines' temporaries into the one place that uses them.

  python decomp/tools/fold.py [--write] [--out <dir>] [files...]

A routine written from the generated code computes through registers: `r[3].ud[0] = sx(view(call.ram).x);` then
`other(call.ram).y = r[3].uw[0];`. Where the register is written again before anything can see it, the first write
is the value's only life, and the use can say the value itself: `other(call.ram).y = view(call.ram).x;`.

Every register is compared at a routine's return and stands at each checkpoint as the original's, so only a write
that dies inside one stretch of plain statements goes: from the write to its register's next full write (its low 64
bits, or all of it) the write is a statement of its own (not a braceless `if`'s body) and there is no call, checkpoint, label, brace, jump, return, `call.ctx` access, store through a
register's address (`lq`/`sq`) or `call.arg`. In that stretch:
- the register is read exactly once, on the right of an assignment, as `.uw[0]` (its low word) or `.ud[0]`;
- nothing writes a register the value reads, and when it reads memory (a load, a view's member, the world), no
  statement stores between the write and the use;
- the value is evaluated where it is used, with the same type: `sx(X)`'s low word is `uint32_t(X)`, so X goes in
  as it is where its type is `uint32_t` (a register's `.uw[0]`, `word`, `call.sp()`, a `uint32_t` member, their sums,
  differences, products, masks and shifts), or where the use is a store of the whole word to a 32-bit integer (its
  conversion is the same either way), or behind `static_cast<uint16_t>`/`<uint8_t>`; a literal goes in with `u` (as
  it is in such a store); an
  `.ud[0]` use takes a `uint64_t` value (`sx`, `sh`, `dword`, another `.ud[0]`) as it is. Anything else stays.

Folds repeat down each stretch, so a chain of temporaries becomes one expression (up to 140 columns). The rewrite
changes no statement's effect: the build's hashes are the proof (tools/verify.sh).
"""
import glob
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
SRC = os.path.join(ROOT, 'src')
INC = os.path.join(ROOT, 'include', 'dc', 'decomp')
WIDTH = 140

DEF = re.compile(r'^(\s*)r\[(\d+)\]\.ud\[0\] = (.*);$')
FDEF = re.compile(r'^(\s*)f\[(\d+)\] = (.*);$')
FULL = re.compile(r'^\s*r\[(\d+)\](?:\.ud\[0\])? = ')
INTEGRAL = {'uint32_t', 'int32_t', 'uint16_t', 'int16_t', 'uint8_t', 'int8_t', 'uint64_t', 'int64_t', 'u32', 'lit'}
HELPERS = {
    'uint64_t sx(uint32_t v)', 'uint32_t &word(const Call &call, uint32_t a)',
}


def structs():
    """Every struct's members' types in records.h and world.h: {Struct: {member: type}} (arrays left out)."""
    out = {}
    for fn in ('records.h', 'world.h'):
        text = open(os.path.join(INC, fn), encoding='utf-8').read()
        for m in re.finditer(r'\bstruct (\w+)\s*\{', text):
            depth, i, body = 1, m.end(), []
            while depth and i < len(text):
                depth += text[i] == '{'
                depth -= text[i] == '}'
                i += 1
            fields = {}
            d = 0
            for line in text[m.end():i - 1].split('\n'):
                code = line.split('//')[0]
                if d == 0:
                    f = re.match(r'^\s*((?:u?int(?:8|16|32|64)_t)|float)\s+(\w+)\s*(=[^;]*)?;', code)
                    if f:
                        fields[f.group(2)] = f.group(1)
                d += code.count('{') - code.count('}')
            out.setdefault(m.group(1), {}).update(fields)
    return out


def accessors():
    text = open(os.path.join(INC, 'records.h'), encoding='utf-8').read()
    return {a: t for t, a in re.findall(r'inline (\w+) &(\w+)\(uint8_t \*ram', text)}


LIMIT = None  # --limit K: fold the first K only (to find a fold that changes something)
TYPES = None
ACC = None


def split_top(x, ops):
    """x's top-level binary operators among ops: [(pos, op)] (outside brackets and template arguments)."""
    out, depth, tmpl, i = [], 0, 0, 0
    while i < len(x):
        ch = x[i]
        if ch == '<' and re.search(r'(static_cast|reinterpret_cast|Ptr|decltype)$', x[:i]):
            tmpl += 1
        elif ch == '>' and tmpl and x[i - 1] != '-':
            tmpl -= 1
        elif ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
        elif depth == 0 and tmpl == 0 and x[i - 1:i + 1] != '->' and x[i:i + 2] != '->':
            for op in sorted(ops, key=len, reverse=True):
                if x.startswith(op, i) and i > 0:
                    out.append((i, op))
                    i += len(op) - 1
                    break
        i += 1
    return out


def balanced_call(x, name):
    """x is the one call `name(...)` (its parentheses pair at its end)."""
    if not x.startswith(name + '(') or not x.endswith(')'):
        return None
    depth = 0
    for i, ch in enumerate(x[len(name):]):
        depth += ch == '('
        depth -= ch == ')'
        if depth == 0 and i != len(x) - len(name) - 1:
            return None
    return x[len(name) + 1:-1]


def typeof(x):
    """The C++ type of expression x where the text shows it, else None."""
    x = x.strip()
    if re.fullmatch(r'(0x[0-9a-fA-F]+|\d+)', x):
        return 'lit'
    if re.fullmatch(r'r\[\d+\]\.uw\[0\]|f\[\d+\]', x) or x in ('call.sp()',):
        return 'uint32_t'
    if re.fullmatch(r'r\[\d+\]\.ud\[0\]', x):
        return 'uint64_t'
    for name, t in (('bozo::fadd', 'uint32_t'), ('bozo::fsub', 'uint32_t'), ('bozo::fmul', 'uint32_t'),
                    ('bozo::fdiv', 'uint32_t'), ('bozo::fmadd', 'uint32_t'), ('bozo::fmsub', 'uint32_t'),
                    ('bozo::fsqrt', 'uint32_t'), ('bozo::ps2f::fromInt', 'uint32_t'), ('word', 'uint32_t'), ('gpWord', 'uint32_t'), ('half', 'uint16_t'), ('byte', 'uint8_t'),
                    ('dword', 'uint64_t'), ('sx', 'uint64_t'), ('sh', 'uint64_t'), ('call.gpRelative', 'uint32_t')):
        if balanced_call(x, name) is not None:
            return t
    c = re.fullmatch(r'static_cast<(u?int(?:8|16|32|64)_t)>\((.*)\)', x)
    if c and balanced_call(x, f'static_cast<{c.group(1)}>') is not None:
        return c.group(1)
    p = re.fullmatch(r'\*Ptr<(u?int(?:8|16|32|64)_t)>\{[^{}]*\}', x)
    if p:
        return p.group(1)
    v = re.fullmatch(r'(\w+)\(call\.ram(?:, [^()]*)?\)\.(\w+)', x)
    if v and v.group(1) in ACC:
        return TYPES.get(ACC[v.group(1)], {}).get(v.group(2))
    v = re.fullmatch(r'(?:w|world\(\))\.(\w+)', x)
    if v:
        return TYPES.get('World', {}).get(v.group(1))
    v = re.fullmatch(r'DC_(?:FIELD|MEMBER)\((\w+), (\w+), call\.ram, [^()]*(?:\([^()]*\))?[^()]*\)', x)
    if v:
        return TYPES.get(v.group(1), {}).get(v.group(2))
    if x.startswith('(') and balanced_call('x' + x, 'x') is not None:
        return typeof(x[1:-1])
    ops = split_top(x, ['+', '-', '*', '&', '|', '^', '<<', '>>'])
    if ops and all(o in ('+', '-', '*', '&', '|', '^') for _, o in ops):
        parts, last = [], 0
        for i, o in ops:
            parts.append(x[last:i])
            last = i + len(o)
        parts.append(x[last:])
        ts = [typeof(p) for p in parts]
        if all(t in ('uint32_t', 'lit') for t in ts) and 'uint32_t' in ts:
            return 'uint32_t'
        if all(t in ('uint64_t', 'lit') for t in ts) and 'uint64_t' in ts:
            return 'uint64_t'
        return None
    if len(ops) == 1 and ops[0][1] in ('<<', '>>'):
        i, o = ops[0]
        lt, rt = typeof(x[:i]), typeof(x[i + 2:])
        if lt in ('uint32_t', 'uint64_t') and rt in INTEGRAL:
            return lt
    return None


def atomic(x):
    return not split_top(x, ['+', '-', '*', '/', '%', '&', '|', '^', '<<', '>>', '==', '!=', '<=', '>=', '<', '>',
                             '&&', '||', '?', ':']) and not x.startswith(('-', '~', '!'))


def assignment(code):
    """(lhs, op, rhs) of a statement `lhs op rhs;` at the top level, else None."""
    s = code.strip()
    if not s.endswith(';'):
        return None
    s = s[:-1]
    depth = 0
    for i, ch in enumerate(s):
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
        elif depth == 0 and ch == '=' and s[i + 1:i + 2] != '=' and s[i - 1:i] not in ('=', '!', '<', '>') or \
                depth == 0 and ch == '=' and s[i - 1:i] in ('<', '>') and s[i - 2:i] in ('<<', '>>'):
            j = i
            while j > 0 and s[j - 1] in '+-*/%&|^<>':
                j -= 1
            return s[:j].strip(), s[j:i + 1], s[i + 1:].strip()
    return None


FLOAT_OPS = re.compile(r'\bbozo::(fadd|fsub|fmul|fdiv|fmadd|fmsub|fsqrt)\(call\.ctx, ')
FORBID = re.compile(r'call\.(?!ram\b|sp\(\)|gpRelative\()|&r\[|&f\[|\blq\(|\bsq\(|\bctx\b|\+\+|--|\breturn\b|\bgoto\b')
KEYWORD = re.compile(r'^\s*(if|else|for|while|do|switch|case|default|break|continue|return|goto)\b')


def plain(line):
    code = line.split('//')[0]
    if not code.strip():
        return True
    if KEYWORD.match(code) or re.match(r'^\s*\w+:\s*$', code) or '{' in code or '}' in code or \
            FORBID.search(FLOAT_OPS.sub('bozo::fop(', code)):
        return False
    return assignment(code) is not None


def alone(lines, i):
    """Whether line i is a statement of its own, not the body of an `if`, `else` or loop without braces (a write
    there runs on one path only)."""
    for k in range(i - 1, -1, -1):
        s = lines[k].split('//')[0].strip()
        if s:
            return s.endswith((';', '{', '}', ':'))
    return True


def writes(lhs):
    m = re.fullmatch(r'([rf])\[(\d+)\](?:\.\w+\[\d\])?', lhs)
    return (m.group(1), int(m.group(2))) if m else None


MEMORY = re.compile(r'\b(word|half|byte|dword|sbyte|shalf|gpWord|local|world)\(|Ptr<|\(call\.ram|\bw\.|DC_FIELD|DC_MEMBER|'
                    r'call\.gpRelative')


def fold_value(E, lane, context_store, sink_type):
    """The text the use `r[N].<lane>[0]` becomes, or None."""
    if lane == 'uw':
        inner = balanced_call(E, 'sx')
        if inner is not None:
            t = typeof(inner)
            if t == 'uint32_t':
                return inner
            if t == 'lit':
                return inner if context_store else lit(inner)
            if context_store and t in INTEGRAL:
                return inner
            return None
        if re.fullmatch(r'(0x[0-9a-fA-F]+|\d+)', E) and int(E, 0) < 0x80000000:
            return E if context_store else lit(E)
        return None
    if lane == 'f':
        # an FPU register holds a float's bits (ctx->fu: uint32_t)
        t = typeof(E)
        if t == 'uint32_t':
            return E
        if t == 'lit':
            return E if context_store else lit(E)
        if context_store and t in INTEGRAL:
            return E
        return None
    if lane == 'ud':
        t = typeof(E)
        if t == 'uint64_t':
            return E
    return None


def lit(x):
    return x if x.endswith('u') else x + 'u'


def fold_routine(lines, counts):
    i = 0
    while i < len(lines):
        if LIMIT is not None and counts[0] >= LIMIT:
            return lines
        m = DEF.match(lines[i]) or FDEF.match(lines[i])
        if not m or '//' in lines[i] or (m.re is DEF and m.group(2) == '0') or not plain(lines[i]) or \
                not alone(lines, i):
            i += 1
            continue
        kind = 'r' if m.re is DEF else 'f'
        n, E = int(m.group(2)), m.group(3)
        reads_r = {int(x) for x in re.findall(r'\br\[(\d+)\]', E)}
        reads_f = {int(x) for x in re.findall(r'\bf\[(\d+)\]', E)}
        mem = bool(MEMORY.search(E))
        tok = re.compile(r'\b' + kind + r'\[' + str(n) + r'\](\.(\w+)\[(\d)\])?')
        use, stored, ok = None, False, False
        for j in range(i + 1, len(lines)):
            code = lines[j].split('//')[0]
            if not code.strip():
                continue
            if not plain(lines[j]):
                break
            lhs, op, rhs = assignment(code)
            w = writes(lhs)
            if w == (kind, n) and op != '=':
                break
            # the reads of the register here: on the right, and in a store's address on the left
            found = [('r', f) for f in tok.finditer(rhs)] + ([('l', f) for f in tok.finditer(lhs)] if not w else [])
            if found:
                if use is not None or len(found) != 1:
                    break
                side, f = found[0]
                if (kind == 'r' and (f.group(2) not in ('uw', 'ud') or f.group(3) != '0')) or \
                        (kind == 'f' and f.group(1)) or (stored and mem):
                    break
                use = (j, side, f)
            elif use is None:
                if w and ((w[0] == 'r' and w[1] in reads_r) or (w[0] == 'f' and w[1] in reads_f)):
                    break
                if not w:
                    stored = True
            if w == (kind, n) and (kind == 'f' or FULL.match(code)):
                ok = use is not None
                break
        if not ok:
            i += 1
            continue
        j, side, f = use
        code, sep, comment = lines[j].partition('//')
        lhs, op, rhs = assignment(code)
        whole = side == 'r' and rhs == f.group(0)
        cast = side == 'r' and re.fullmatch(r'static_cast<u?int(8|16)_t>\([rf]\[\d+\](\.uw\[0\])?\)', rhs)
        sink = (whole and op == '=' and (typeof(lhs) in INTEGRAL - {'lit'} or re.fullmatch(r'f\[\d+\]', lhs))) or \
            bool(cast and op == '=')
        v = fold_value(E, f.group(2) if kind == 'r' else 'f', sink, None)
        if v is None:
            i += 1
            continue
        text = rhs if side == 'r' else lhs
        argument = re.search(r'(\(|, )$', text[:f.start()]) and re.match(r'(\)|,)', text[f.end():])
        if not (whole or argument or atomic(v)):
            v = f'({v})'
        ind = code[:len(code) - len(code.lstrip())]
        if side == 'r':
            stmt = f'{lhs} {op} {rhs[:f.start()]}{v}{rhs[f.end():]};'
        else:
            stmt = f'{lhs[:f.start()]}{v}{lhs[f.end():]} {op} {rhs};'
        new = ind + stmt
        if len(new) > WIDTH or assignment(new) is None:
            i += 1
            continue
        lines[j] = new + (' ' + sep + comment.rstrip() if sep else '')
        del lines[i]
        counts[0] += 1
    return lines


def main(args):
    global TYPES, ACC, LIMIT
    TYPES, ACC = structs(), accessors()
    LIMIT = int(args[args.index('--limit') + 1]) if '--limit' in args else None
    out = args[args.index('--out') + 1] if '--out' in args else None
    files = [a for i, a in enumerate(args) if not a.startswith('--') and (i == 0 or args[i - 1] not in ('--out', '--limit'))] or \
        sorted(glob.glob(os.path.join(SRC, '*.cpp')))
    total = [0]
    for fn in files:
        src = open(fn, encoding='utf-8').read()
        if not all(h in src for h in HELPERS) or 'auto &f = call.ctx->f;' in src:
            continue
        lines = src.split('\n')
        fold_routine(lines, total)
        new = '\n'.join(lines)
        if new != src:
            if '--write' in args:
                open(fn, 'w', encoding='utf-8', newline='\n').write(new)
            if out:
                open(os.path.join(out, os.path.basename(fn)), 'w', encoding='utf-8', newline='\n').write(new)
    print(f'{total[0]} temporaries folded')


if __name__ == '__main__':
    main(sys.argv[1:])
