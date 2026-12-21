"""Name the members a routine reaches through registers that point into a typed object (decomp/README.md, "Members
through registers"): memview.py's `this`, arguments and world pointers, followed through the routine.

  python decomp/tools/memflow.py [--ptrs <json>] [--pointees <json>] [--uses] [--write] [--misses <tsv>]
  python decomp/tools/memflow.py --infer <pointees.json>

In each routine a register's type is what the text makes certain, read from the top down:
- on entry, a method's `this` (r4) and its pointer and reference arguments to classes with a type (memview.params);
- a load of one of the world's pointer fields (memview's ptr: pairs, from `--ptrs <json>`: {field: Type});
- the fixed address of a view's object (`r[2].ud[0] = 0x1d900d0;`, or a named constant `kShopMenu`): that object's
  type, at the offset the address has inside it (in the overlays' shared range, where the dungeon's and the title's
  objects lie at the same addresses, the object whose accessor the routine's module uses elsewhere, if only one is);
- a copy of a typed register (`r[17] = r[16];`), and a typed register plus a constant (`sx(r[16].uw[0] + 0x40)`: the
  same object, 0x40 further on, while that stays inside it);
- an array object's address (a view with a count) plus an index the text shows to be a multiple of the element's size
  (a value shifted left by at least the size's power of two, or index terms of one value, times constants, adding up
  to a multiple of any size: `sx(0x1d56de8u + r[16].uw[0])`, r16 = i x 0x4c): an element, at the same offset inside
  it. In the overlays' shared range only an object the routine's module uses, or whose constant says `in the title
  overlay` (`dun`, `title`).
- a typed register (or a world pointer field ptrs types) plus index terms of several values (a row and a column): an
  element of the array of its type the access lands in, whose element size divides every term.
- what a routine RETURNS lists returns (CDungeonEventMan::SearchSlot: a CDungeonEvent or 0), in v0 after the call.
- after a `for (;;)` loop, what its breaks agree on; at its head, an induction register (the body only adds constants
  to it) a multiple of their gcd if it came in as one.
- at a loop of jumps' label (a jump from below reaches it, in no `for`): what the ways in agree on, for the registers
  the loop never writes, and a pointer's type when the loop only steps it by multiples of the type's size.
Anything else written to a register forgets its type; so does a label a jump from below reaches (a loop's: another
path joins there; a label only jumps from above reach keeps what they and the path falling in agree on) and,
for a register calls don't keep (all but s0-s8; a checkpoint keeps them all), a call (a resume label, which only the resume dispatch names, follows
its call: the registers there are the call's). An assignment inside an `if` block (a branch-likely's delay slot, run on one
path only) forgets the register's type too. `this` copied into a saved register before any branch or label, the
register written nowhere else, stays `this` to the end (memview's rule).

An access through a typed register at a member's offset gets the member's name: at the object's start,
`DC_FIELD(Type, member, call.ram, r[16].uw[0])` (memview's form); inside it, `DC_MEMBER(Type, member, call.ram,
r[16].uw[0] + 0x8)`: the address as the original forms it, named. The width rules are recview's. What the text
doesn't make certain stays as it was.
"""
import glob
import json
import math
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import memview  # noqa: E402

OVERLAY = (0x1DC4414, 0x1F06B00)  # the dungeon's and the title's overlays share these addresses
ASSIGN = re.compile(r'^\s*r\[(\d+)\](?:\.ud\[0\])? = (.*?);\s*$')
CONST = re.compile(r'^(?:sx\()?(0x[0-9a-f]+|k[A-Z]\w*)\)?(?:u)?$')


def instances(text):
    """[(base, count, size, Type, accessor)] of records.h's views (their constants, accessors and sizes)."""
    consts = {k: int(v, 16) for k, v in re.findall(r'constexpr uint32_t (k\w+) = 0x([0-9a-fA-F]+);', text)}
    sizes = {t: int(s, 16) for t, s in re.findall(r'static_assert\(sizeof\((\w+)\) == 0x([0-9A-Fa-f]+)\)', text)}
    real = {t: int(s, 16) for t, s in re.findall(r'struct (\w+)\n.*?the object is 0x([0-9A-Fa-f]+) bytes', text, re.S)}
    out = []
    for m in re.finditer(r'inline (\w+?)(?:Fields)? &?(\w+)\(uint8_t \*ram(, uint32_t i)?\)', text):
        t = m.group(1)
        rest = text[m.end():m.end() + 300]
        k = re.search(r'\b(k[A-Z]\w*)\b(?: \+ i \* 0x([0-9a-fA-F]+))?', rest)
        if not k or k.group(1) not in consts or t not in sizes:
            continue
        count = re.search(r'constexpr uint32_t %s = 0x[0-9a-fA-F]+; // (\d+) of them' % k.group(1), text)
        size = int(k.group(2), 16) if k.group(2) else real.get(t, sizes[t])
        out.append((consts[k.group(1)], int(count.group(1)) if count else 1, size, t, m.group(2)))
    return out, consts


def conditional(body, k):
    """Whether line k is inside an `if` / `else` block (run on one path only)."""
    ind = len(body[k]) - len(body[k].lstrip())
    for j in range(k - 1, -1, -1):
        code = body[j].split('//')[0]
        if not code.strip():
            continue
        i = len(code) - len(code.lstrip())
        if i < ind and code.strip() != '{':
            s = code.strip()
            return s.startswith(('if ', 'if(', 'else', '} else'))
        if i < ind and code.strip() == '{':
            # the opener of a plain block: what comes before it says (an `if (...)` line followed by `{`)
            for jj in range(j - 1, -1, -1):
                prev = body[jj].split('//')[0]
                if prev.strip():
                    return prev.strip().startswith(('if ', 'if(', 'else', '} else')) and \
                        len(prev) - len(prev.lstrip()) == i
            return False
    return False


JUMP = re.compile(r'^\s*(?:goto \w+|return|break|continue);\s*$')


def braceless(body, k):
    """Whether line k is the one statement of an `if` / `else` without braces (run on one path only)."""
    if body[k].strip() == '{':
        return False
    for j in range(k - 1, -1, -1):
        prev = body[j].split('//')[0].strip()
        if prev:
            return prev.startswith(('if ', 'if(', 'else', '} else'))
    return False


LAMBDA = re.compile(r'\bauto (\w+) = \[&\]')


def lambdas(body):
    """The routine's lambdas (`const auto entry = [&](int list) { ... };`, a hand-written routine's): {name: (first
    line, last line, the registers its body writes, whether it calls out, whether it stores to the stack)}."""
    out = {}
    for i, line in enumerate(body):
        m = LAMBDA.search(line.split('//')[0])
        if not m:
            continue
        depth, opened, j = 0, False, i
        for j in range(i, len(body)):
            c = body[j].split('//')[0]
            depth += c.count('{') - c.count('}')
            opened = opened or '{' in c
            if opened and depth <= 0:
                break
        inside = [b.split('//')[0] for b in body[i:j + 1]]
        out[m.group(1)] = (i, j, {int(w.group(1)) for b in inside for w in memview.WRITE.finditer(b)},
                           any('callGuest' in b or 'call.jump' in b for b in inside),
                           any(re.search(r'\(call, call\.sp\(\)', b) for b in inside))
    return out


def lambda_calls(code, lams, k):
    """The lambdas line k calls (not the line that defines one)."""
    return [v for n, v in lams.items() if not v[0] <= k <= v[1] and re.search(r'\b%s\(' % n, code)]


RAWACC = re.compile(r'\b(?:byte|half|word|dword|sbyte|shalf)\(call, |\*Ptr<u?int(?:8|16|32|64)_t>\{call\.ram, ')


def closing(code, i):
    """The index of the bracket that closes the argument starting at code[i]."""
    depth = 0
    for j in range(i, len(code)):
        if code[j] in '({[':
            depth += 1
        elif code[j] in ')}]':
            if depth == 0:
                return j
            depth -= 1
    return None


def terms(src):
    """An address the text forms inside an access, as ({register or ('load', text): coefficient}, constant): like
    linear, but a load, a named member or any other call in it (`word(call, r[4].uw[0] + 0x16a4)`) is one opaque
    term. None for what this can't read (the stack's addresses among them)."""
    toks, i, s = [], 0, src.strip()
    while i < len(s):
        c = s[i]
        if c == ' ':
            i += 1
            continue
        m = re.match(r'r\[(\d+)\]\.uw\[0\]', s[i:])
        if m:
            toks.append(('r', int(m.group(1))))
            i += m.end()
            continue
        m = re.match(r'(0x[0-9a-f]+|\d+)u?\b', s[i:])
        if m:
            toks.append(('k', int(m.group(1), 0)))
            i += m.end()
            continue
        if s.startswith('<<', i):
            toks.append(('<<', None))
            i += 2
            continue
        if c in '+-()':
            toks.append((c, None))
            i += 1
            continue
        if s.startswith('sx(', i):
            toks.append(('(', None))  # (a sign extension: the same 32-bit address)
            j = closing(s, i + 3)
            if j is None:
                return None
            s = s[:j] + ')' + s[j + 1:]
            i += 3
            continue
        m = re.match(r'[A-Za-z_*][\w:.]*(?:<[\w:<> ]*>)?', s[i:])
        if not m:
            return None
        j = i + m.end()
        while j < len(s) and s[j] in '({':
            e = closing(s, j + 1)
            if e is None:
                return None
            j = e + 1
            m2 = re.match(r'\.\w+', s[j:])
            if m2:
                j += m2.end()
        text = s[i:j]
        if 'call.sp()' in text or text in ('sx', 'call'):
            return None
        toks.append(('load', text))
        i = j
    pos = [0]

    def peek():
        return toks[pos[0]][0] if pos[0] < len(toks) else None

    def atom():
        t, v = toks[pos[0]] if pos[0] < len(toks) else (None, None)
        pos[0] += 1
        if t == '(':
            x = expr()
            if peek() != ')':
                raise ValueError
            pos[0] += 1
            return x
        if t == 'r':
            return ({v: 1}, 0)
        if t == 'load':
            return ({('load', v): 1}, 0)
        if t == 'k':
            return ({}, v)
        raise ValueError

    def shift():
        v = atom()
        while peek() == '<<':
            pos[0] += 1
            c = atom()
            if c[0]:
                raise ValueError
            v = ({r: k << c[1] for r, k in v[0].items()}, v[1] << c[1])
        return v

    def expr():
        v = shift()
        while peek() in ('+', '-'):
            op = peek()
            pos[0] += 1
            w = shift()
            sg = 1 if op == '+' else -1
            regs = dict(v[0])
            for r, k in w[0].items():
                regs[r] = regs.get(r, 0) + sg * k
            v = ({r: k for r, k in regs.items() if k}, v[1] + sg * w[1])
        return v

    try:
        v = expr()
    except (ValueError, IndexError):
        return None
    return v if pos[0] == len(toks) else None


DISPATCH = re.compile(r'^\s*switch \((?:call\.)?from\)\s*$')


def join_labels(body):
    """The labels a jump reaches, where another path's state comes in: every `goto`'s but the resume dispatch's
    (`switch (call.from)`, a hand-written routine's `switch (from)`): a label only it names follows a call and is reached
    from it alone (falling through, or resuming), with the registers the call left. A jump table's cases
    (`switch (target)`) are jumps like any other."""
    joins, depth, inside = set(), 0, False
    for k, line in enumerate(body):
        code = line.split('//')[0]
        if DISPATCH.match(code):
            inside, depth = True, 0
            continue
        if inside:
            depth += code.count('{') - code.count('}')
            if depth <= 0 and '}' in code:
                inside = False
            continue
        joins.update(re.findall(r'goto (\w+);', code))
    return joins


GOTO_LINE = re.compile(r'^\s*(?:(?:else )?if \(.*\)\s*|else\s+|case [^:]+:\s*|default:\s*)?goto (\w+);\s*$')


def forward_joins(body, joins):
    """The join labels every jump to which comes from above, by a line that only jumps (`goto L;`, `if (...) goto L;`,
    a jump table's `case ...: goto L;`): {label: (its line, the jumps' lines)}. At such a label the state is what the
    path falling into it (if any) and every jump agree on; a label a jump reaches from below (a loop's) knows nothing."""
    at, srcs, bad = {}, {}, set()
    disp, depth, inside = set(), 0, False
    for k, line in enumerate(body):
        code = line.split('//')[0]
        if DISPATCH.match(code):
            inside, depth = True, 0
            continue
        if inside:
            depth += code.count('{') - code.count('}')
            if depth <= 0 and '}' in code:
                inside = False
            continue
        m = memview.LABEL.match(code)
        if m:
            at[code.strip()[:-1]] = k
            continue
        for lab in re.findall(r'goto (\w+);', code):
            g = GOTO_LINE.match(code)
            if not g or g.group(1) != lab:
                bad.add(lab)
            srcs.setdefault(lab, []).append(k)
    out = {}
    for lab in joins:
        if lab in at and lab not in bad and all(k < at[lab] for k in srcs.get(lab, ())):
            out[lab] = (at[lab], set(srcs.get(lab, ())))
    return out


def jumps(body):
    """Every jump outside the resume dispatch: [(its line, its label, whether the line only jumps)], and {label: line}."""
    out, at, depth, inside = [], {}, 0, False
    for k, line in enumerate(body):
        code = line.split('//')[0]
        if DISPATCH.match(code):
            inside, depth = True, 0
            continue
        if inside:
            depth += code.count('{') - code.count('}')
            if depth <= 0 and '}' in code:
                inside = False
            continue
        if memview.LABEL.match(code):
            at[code.strip()[:-1]] = k
            continue
        g = GOTO_LINE.match(code)
        for lab in re.findall(r'goto (\w+);', code):
            out.append((k, lab, bool(g) and g.group(1) == lab))
    return out, at


def loop_breaks(body):
    """Each `for (;;)` loop's breaks: {its for line: [the lines that break out of it]}; a loop with a break that
    can't be told apart (in a lambda) is left out."""
    out, bad, stack = {}, set(), []
    for k, line in enumerate(body):
        code = line.split('//')[0].strip()
        if re.search(r'\bbreak;', code):
            for kind, at in reversed(stack):
                if kind == 'lambda':
                    break
                if kind == 'switch':
                    at = None
                    break
                if kind == 'for':
                    out.setdefault(at, []).append(k)
                    break
        for ch in code:
            if ch == '{':
                prev = body[k - 1].split('//')[0].strip() if code == '{' and k else ''
                if code != '{' and re.search(r'\]\s*\(.*\)\s*(?:->.*)?\{$|\]\s*\{$', code):
                    stack.append(('lambda', k))
                elif code == '{' and prev == 'for (;;)':
                    stack.append(('for', k - 1))
                elif code == '{' and prev.startswith('switch'):
                    stack.append(('switch', k))
                else:
                    stack.append(('block', k))
            elif ch == '}' and stack:
                stack.pop()
    return {f: v for f, v in out.items() if f not in bad}


def meet(a, b):
    """What two states (tuples of {register: value}) agree on."""
    return tuple({r: v for r, v in x.items() if y.get(r) == v} for x, y in zip(a, b))


def linear(src):
    """An expression of registers, constants, +, - and << (`sx(((r[2].uw[0] << 2) + r[2].uw[0]) << 4) + r[17].uw[0])`)
    as ({register: coefficient}, constant), or None for anything else."""
    s = src.strip()
    if s.startswith('sx(') and s.endswith(')'):
        s = s[3:-1]
    toks = re.findall(r'r\[\d+\]\.uw\[0\]|0x[0-9a-f]+u?|\d+u?|<<|[-+()*]|\S', s)
    pos = [0]

    def peek():
        return toks[pos[0]] if pos[0] < len(toks) else None

    def atom():
        t = peek()
        pos[0] += 1
        if t == '(':
            v = expr()
            if peek() != ')':
                raise ValueError
            pos[0] += 1
            return v
        if t and t.startswith('r['):
            return ({int(t[2:t.index(']')]): 1}, 0)
        if t and re.match(r'^(0x[0-9a-f]+|\d+)u?$', t):
            return ({}, int(t.rstrip('u'), 0))
        raise ValueError

    def mul():
        # (a product with a constant: `r[2].uw[0] * 0x34u`)
        v = atom()
        while peek() == '*':
            pos[0] += 1
            c = atom()
            if c[0] and v[0]:
                raise ValueError
            if c[0]:
                v, c = c, v
            v = ({r: k * c[1] for r, k in v[0].items()}, v[1] * c[1])
        return v

    def shift():
        v = mul()
        while peek() == '<<':
            pos[0] += 1
            c = mul()
            if c[0]:
                raise ValueError
            v = ({r: k << c[1] for r, k in v[0].items()}, v[1] << c[1])
        return v

    def expr():
        v = shift()
        while peek() in ('+', '-'):
            op = peek()
            pos[0] += 1
            w = shift()
            sg = 1 if op == '+' else -1
            regs = dict(v[0])
            for r, k in w[0].items():
                regs[r] = regs.get(r, 0) + sg * k
            v = ({r: k for r, k in regs.items() if k}, v[1] + sg * w[1])
        return v

    try:
        v = expr()
    except (ValueError, IndexError):
        return None
    return v if pos[0] == len(toks) else None


MISSES = {}  # (Type, offset) -> {access: [where]}: accesses through a typed register at no member's offset
WHERE = ['']


def chased(region, wr):
    """The registers a loop's region only sets to a word loaded from themselves (`r[19] = next`: a list's walk), directly
    or through another register loaded from them after their last write: {register: the offsets (or (type, member))
    they are loaded from}. wr: {register: the region's lines writing it}."""
    chase, last = {}, {}
    for n_, b in enumerate(region):
        a_ = re.match(r'^\s*r\[(\d+)\](?:\.ud\[0\])? = (.*);\s*$', b)
        if not a_:
            continue
        x, v_ = int(a_.group(1)), a_.group(2)
        cp = re.fullmatch(r'r\[(\d+)\](?:\.ud\[0\])?', v_)
        src_ = last.get(int(cp.group(1))) if cp else (n_, v_)
        ld = src_ and re.fullmatch(r'sx\((?:word\(call, r\[(\d+)\]\.uw\[0\](?: \+ (0x[0-9a-f]+))?\)|'
                                   r'DC_FIELD\((\w+), (\w+), call\.ram, r\[(\d+)\]\.uw\[0\]\))\)', src_[1])
        if x in wr and chase.get(x, ()) is not None:
            if ld and int(ld.group(1) or ld.group(5)) == x and (not cp or src_[0] > last.get(x, (-1,))[0]):
                chase.setdefault(x, set()).add(int(ld.group(2), 16) if ld.group(2) else
                                               ((ld.group(3), ld.group(4)) if ld.group(3) else 0))
            else:
                chase[x] = None
        last[x] = (n_, v_)
    return {x: ks for x, ks in chase.items() if ks and len(wr[x]) == sum(1 for b in region if re.match(
        r'^\s*r\[%d\](?:\.ud\[0\])? = ' % x, b))}


def chases(v, ks, types, pointees):
    """Whether a register of type v (at its start) loaded from these offsets of itself stays one: each one's member's
    pointee is v's type."""
    names = [k_ if isinstance(k_, tuple) else (v[0], (types.get(v[0], (0, {}))[1].get(k_) or ('',))[0]) for k_ in ks]
    return not v[1] and all(t_ == v[0] and n_ and pointees.get(f'{t_}.{n_}') == v[0] for t_, n_ in names)


NESTED = re.compile(r'\b(byte|half|word|dword)\(call, (DC_FIELD\((\w+), (\w+), call\.ram, r\[\d+\]\.uw\[0\]'
                    r'(?: [-+] 0x[0-9a-f]+)?\))(?: \+ (0x[0-9a-f]+))?\)')


def nested(text, types, pointees, counts):
    """An access whose address loads a pointer member itself (`word(call, DC_FIELD(CRunScript, pc, ...) + 0x4)`):
    the member's pointee's member at that offset, of the access's width (`pc->operand`)."""
    def sub(m):
        t = pointees.get(f'{m.group(3)}.{m.group(4)}')
        hit = t in types and types[t][1].get(int(m.group(5) or '0', 16))
        if not hit or hit[1] != memview.W[m.group(1)]:
            return m.group(0)
        counts['field'] += 1
        return f'DC_FIELD({t}, {hit[0]}, call.ram, {m.group(2)})'
    return NESTED.sub(sub, text)


def flow(body, typed0, pinned, types, ptrs, objects, consts, counts, pointees=None, acc=None, module=None, used=None,
         byuse=None, inner=None):
    """Rewrite one routine's lines (body) in place."""
    byuse = byuse or {}
    inner = inner or {}
    # a typed register plus an index times k (`this + i * 0x3510`): the register points into an array member of k-byte
    # elements, at an element the text doesn't show (stride: register -> k); an untyped register that holds some value
    # times k (mults), and one holding a known constant (kvals: `bozo::mult`'s other operand)
    stride, mults, kvals = {}, {}, {}
    def fits(T, strides):
        # whether T has an array of the largest stride's elements, their type one of the next's, and so on
        cur = [T]
        for i_, s_ in enumerate(sorted(strides, reverse=True)):
            nxt = [E for t in cur for _, es, _, E, _ in inner.get(t, ()) if es == s_]
            if not nxt or (i_ < len(strides) - 1 and all(E.startswith('uint') for E in nxt)):
                return False
            cur = [E for E in nxt if not E.startswith('uint')] or nxt
        return True

    # an index times k is (k, its origin): the index register and the line that last wrote it, so the terms of one
    # index add up (i << 2, then + i: i * 5)
    wver = {}

    def scaled(x):
        return mults.get(x) or (1, (x, wver.get(x)))
    # the stack's words that hold a typed register's value (a spill, a local): offset -> (Type, offset). A routine
    # that passes a stack address on (`sx(call.sp() + 0x40)`) may have a callee write there: its words forget at calls
    slots = {}
    taken = any(re.search(r'(?<!word\(call, )(?<!half\(call, )(?<!byte\(call, )(?<!dword\(call, )call\.sp\(\)', line.split('//')[0])
                and not re.search(r'callGuest|checkpoint', line) for line in body)
    typed = dict(typed0)  # register -> (Type, offset into it)
    shifted = {}  # register -> k: it holds some value << k
    arrays = {}  # register -> element size: typed from an array object's address (its elements one after the other)
    # the labels some path jumps to: a label only the resume dispatch names (`case 0x...: goto L...;`) follows a call
    # and is reached from it alone (falling through, or resuming), with the registers the call left
    joins = join_labels(body)
    fwd = forward_joins(body, joins)
    fwd_src = {}  # a jump's line -> its label, for the labels fwd merges
    for lab, (_, ks) in fwd.items():
        for k_ in ks:
            fwd_src[k_] = lab
    incoming = {}  # a label -> what the jumps to it so far agree on
    jl, jat = jumps(body)
    snap = {}  # a plain jump's line -> the state there
    snap_at = {k_ for k_, _, plain in jl if plain}
    # the loops (`for (;;)` and its block, structure.py's): their head is reached from before the loop and from the
    # body's end, so a register the body writes (or, when the body calls out, one calls don't keep) has no type there;
    # what follows the loop is reached from its `break`s, with no more than the head's types
    # a lambda's body runs where it's called, not where it's defined: walked from nothing known, the state after its
    # definition the state before it; a call to it writes what its body writes
    lams = lambdas(body)
    lam_start = {v[0]: v[1] for v in lams.values()}
    lam_restore = {}
    loops = {}  # the for line -> (its block's closing line, the registers the body writes, whether it calls, stores)
    brk = loop_breaks(body)  # the for line -> its breaks' lines
    brk_line = {b_ for v in brk.values() for b_ in v}
    brk_snap = {}  # a break's line -> the state there
    for k, line in enumerate(body):
        if line.split('//')[0].strip() == 'for (;;)' and k + 1 < len(body) and body[k + 1].strip() == '{':
            depth, e = 0, None
            for j in range(k + 1, len(body)):
                c = body[j].split('//')[0].strip()
                depth += c.count('{') - c.count('}')
                if depth == 0:
                    e = j
                    break
            if e is None:
                continue
            inside = [b.split('//')[0] for b in body[k + 1:e]]
            hits = [v for i_, b in enumerate(inside) for v in lambda_calls(b, lams, k + 1 + i_)]
            loops[k] = (e, {int(w.group(1)) for b in inside for w in memview.WRITE.finditer(b)} |
                        {r for v in hits for r in v[2]},
                        any('callGuest' in b or 'call.jump' in b for b in inside) or
                        any(v[3] for v in hits),
                        any(re.search(r'\(call, call\.sp\(\)', b) for b in inside) or any(v[4] for v in hits))
    # a loop entered by a jump into its body from above: its head is reached from there too (the next time round), so
    # it knows only what that jump and the path into the `for` agree on; a jump into it from below, nothing
    entries = {}  # the for line -> the lines of the jumps into its body from outside it (None: one from below / not plain)
    for k_, (e_, *_r) in loops.items():
        srcs = []
        for src, lab, plain in jl:
            if lab in jat and k_ < jat[lab] < e_ and not k_ <= src <= e_:
                if src > e_ or not plain:
                    srcs = None
                    break
                srcs.append(src)
        entries[k_] = srcs
    heads = {}  # the for line -> its head's state
    # a label a jump from below reaches inside a loop (the loop's `continue`): every state inside the loop knows no
    # more than its head, so the head, the jumps from above and the path falling in agree there
    any_write = re.compile(r'\br\[(\d+)\](?:\.\w+\[\d\])? *(?:[-+*/|&^]|<<|>>)?= (?!=)|&r\[(\d+)\]')
    back = {}  # a label -> the for line of the innermost loop holding it and every jump to it from below
    for lab, at_ in jat.items():
        if lab not in joins or lab in fwd:
            continue
        srcs = [(src, plain) for src, l_, plain in jl if l_ == lab]
        if any(src < at_ and not plain for src, plain in srcs):
            continue
        below = [src for src, _ in srcs if src >= at_]
        best = None
        for k_, (e_, *_r) in loops.items():
            if k_ < at_ < e_ and all(k_ < src < e_ for src in below) and (best is None or k_ > best):
                best = k_
        if best is not None:
            # (a list walked to the label from below: the region from it to its last jump from below, entered only by it)
            e_ = max(below) if below else at_
            region = [b.split('//')[0] for b in body[at_ + 1:e_ + 1]]
            ch = {}
            if below and all(at_ <= src <= e_ for src, l_, _ in jl if l_ in jat and at_ < jat[l_] <= e_):
                wr = {}
                for b in region:
                    for w in any_write.finditer(b):
                        wr.setdefault(int(w.group(1) or w.group(2)), []).append(b)
                calls_ = any('callGuest' in b or 'call.jump' in b for b in region)
                ch = {x: ks for x, ks in chased(region, wr).items() if not calls_ or x in memview.CALLEE_SAVED}
            back[lab] = (best, [src for src, _ in srcs if src < at_], ch)
    # a loop of jumps (`record: ... if (...) goto record;` from below, in no `for` that takes it): its label is reached
    # from above (the path falling in, the plain jumps into the loop) and from the loop's own end. A register the loop
    # never writes keeps what the ways in agree on (one calls don't keep, only when it makes none); one it only steps
    # by constants (`r[17] = r[17] + 0xc0`) keeps a type whose size divides them (a pointer walking an array of it)
    gloops = {}  # a label -> (the jumps into the loop from above, the registers it writes, it calls, it stores, steps)
    for lab, at_ in jat.items():
        if lab not in joins or lab in fwd or lab in back:
            continue
        below = [src for src, l_, _ in jl if l_ == lab and src >= at_]
        if not below:
            continue
        e_ = max(below)
        ins = []
        for src, l_, plain in jl:
            if l_ in jat and at_ <= jat[l_] <= e_ and not at_ <= src <= e_:
                if src > e_ or not plain:
                    ins = None
                    break
                ins.append(src)
        region = [b.split('//')[0] for b in body[at_ + 1:e_ + 1]]
        if ins is None or any(v[0] <= e_ and v[1] >= at_ for v in lams.values()) or \
                any(lambda_calls(b, lams, at_ + 1 + i_) for i_, b in enumerate(region)):
            continue
        wr = {}
        for b in region:
            for w in any_write.finditer(b):
                wr.setdefault(int(w.group(1) or w.group(2)), []).append(b)
        calls_ = any('callGuest' in b or 'call.jump' in b for b in region)
        steps = {}
        for x, bs in wr.items():
            ms = [re.match(r'^\s*r\[%d\]\.ud\[0\] = sx\(r\[%d\]\.uw\[0\] \+ (0x[0-9a-f]+|\d+)\);\s*$' % (x, x), b) for b in bs]
            if all(ms) and (x in memview.CALLEE_SAVED or not calls_):
                steps[x] = math.gcd(*[int(m_.group(1), 0) for m_ in ms])
        chase = chased(region, wr)
        gloops[lab] = (ins, set(wr), calls_, any(re.search(r'\(call, call\.sp\(\)', b) for b in region), steps, chase)
    # an `if` / `else` block: the code after it is reached through it and around it, so a register keeps a type there
    # only when both paths give it the same one (the block's end and its start agree)
    blocks = {}  # a block's opening line -> its closing line
    for k, line in enumerate(body):
        if line.strip() == '{' and k:
            prev = next((b.split('//')[0].strip() for b in reversed(body[:k]) if b.split('//')[0].strip()), '')
            if prev.startswith(('if ', 'if(', 'else', '} else')):
                depth = 0
                for j in range(k, len(body)):
                    c = body[j].split('//')[0].strip()
                    depth += c.count('{') - c.count('}')
                    if depth == 0:
                        blocks[k] = j
                        break
    before = {}  # a block's closing line -> the state at its start
    # an `else` block's closing line -> ('else' or 'elif', the state its `if` block's path left, None when that path
    # ended in a jump): a plain `else` is reached only from the two branches, an `else if` also by skipping both
    else_after = {}

    def next_code(j):
        return next((i for i in range(j + 1, len(body)) if body[i].split('//')[0].strip()), None)
    dead = False  # past a jump that ends the path
    after = {}  # a loop's closing line -> the state at its head
    for k, line in enumerate(body):
        code, sep, comment = line.partition('//')
        if k in lam_restore:
            typed, shifted, arrays, stride, mults, kvals, slots = lam_restore.pop(k)
        if k in lam_start:
            lam_restore[lam_start[k] + 1] = (typed, shifted, arrays, stride, mults, kvals, slots)
            typed, shifted, arrays, stride, mults, kvals, slots = {}, {}, {}, {}, {}, {}, {}
        if k in loops:
            # (a loop entered by a jump to its test, `goto` just before it: its head is reached from its body's end,
            # with what was known before it but the body's writes)
            ent = entries.get(k, [])
            if ent is not None and any(src not in snap for src in ent):
                ent = None
            if ent is None:
                typed = {r: v for r, v in typed.items() if r in pinned and k > pinned[r]}
                shifted, arrays, slots, stride, mults, kvals = {}, {}, {}, {}, {}, {}
            else:
                got = None if dead else (typed, shifted, arrays, stride, mults, kvals, slots)
                for src in ent:
                    got = snap[src] if got is None else meet(got, snap[src])
                if got is None:
                    got = ({}, {}, {}, {}, {}, {}, {})
                keep = {r: v for r, v in typed.items() if r in pinned and k > pinned[r]}
                typed, shifted, arrays, stride, mults, kvals, slots = (dict(d) for d in got)
                typed.update(keep)
            dead = False
            e, writes, calls, stores = loops[k]
            gone = set(writes)
            if calls:
                gone |= {r for r in range(32) if r not in memview.CALLEE_SAVED}
            # an induction register: one the body only steps by constants (r[x] = x + K), and a multiple of their gcd
            # g on the way in, is one at the head every time round
            ind = {}
            for x in gone:
                steps = [re.match(r'^\s*r\[%d\]\.ud\[0\] = sx\(r\[%d\]\.uw\[0\] \+ (0x[0-9a-f]+|\d+)\);\s*$' % (x, x),
                                  b.split('//')[0]) for b in body[k + 1:e]
                         if any(int(w.group(1)) == x for w in memview.WRITE.finditer(b.split('//')[0]))]
                if steps and all(steps) and (x in memview.CALLEE_SAVED or not calls):
                    g = math.gcd(*[int(m_.group(1), 0) for m_ in steps])
                    if g > 1 and ((x in kvals and kvals[x] % g == 0) or (x in mults and mults[x][0] % g == 0)):
                        ind[x] = (g, ('ind', k, x))
            # a list walked by the body (`r[x] = next`, the member's pointee x's own type) keeps x's type at the head,
            # when nothing jumps into the body from outside it
            if pointees and all(k < src < e for src, l_, _ in jl if l_ in jat and k < jat[l_] < e):
                region = [b.split('//')[0] for b in body[k + 1:e]]
                wr = {}
                for b in region:
                    for w in any_write.finditer(b):
                        wr.setdefault(int(w.group(1) or w.group(2)), []).append(b)
                for x, ks in chased(region, wr).items():
                    if x in typed and (not calls or x in memview.CALLEE_SAVED) and chases(typed[x], ks, types, pointees):
                        gone.discard(x)
            typed = {r: v for r, v in typed.items() if r not in gone}
            shifted = {r: v for r, v in shifted.items() if r not in gone}
            arrays = {r: v for r, v in arrays.items() if r not in gone}
            stride = {r: v for r, v in stride.items() if r not in gone}
            mults = {r: v for r, v in mults.items() if r not in gone}
            kvals = {r: v for r, v in kvals.items() if r not in gone}
            mults.update(ind)
            if stores or (calls and taken):
                slots = {}
            after[e] = (dict(typed), dict(shifted), dict(arrays), dict(stride), dict(mults), dict(kvals), dict(slots))
            heads[k] = after[e]
        if k in blocks:
            before[blocks[k]] = (dict(typed), dict(shifted), dict(arrays), dict(stride), dict(mults), dict(kvals),
                                 dict(slots))
        if k in before:
            b = before.pop(k)
            then_ = None if dead else tuple(dict(d) for d in (typed, shifted, arrays, stride, mults, kvals, slots))
            if dead:
                # the block's path ended in a jump: after it, only the path around it
                typed, shifted, arrays, stride, mults, kvals, slots = (dict(d) for d in b)
                dead = False
            else:
                typed, shifted, arrays, stride, mults, kvals, slots = (
                    {r: v for r, v in d.items() if b[i].get(r) == v}
                    for i, d in enumerate((typed, shifted, arrays, stride, mults, kvals, slots)))
            chained = k in else_after  # this block is itself an `else` (its `if`'s path merged in below)
            if k in else_after:
                # an `else` block's end: its `if` block's path joins here too (a plain `else`: not the path around)
                kind_, a_ = else_after.pop(k)
                if kind_ == 'else':
                    paths = [p for p in (a_, then_) if p is not None]
                    if not paths:
                        dead = True
                    else:
                        got = paths[0] if len(paths) == 1 else meet(paths[0], paths[1])
                        typed, shifted, arrays, stride, mults, kvals, slots = (dict(d) for d in got)
                elif a_ is not None:
                    typed, shifted, arrays, stride, mults, kvals, slots = meet(
                        (typed, shifted, arrays, stride, mults, kvals, slots), a_)
            j_ = next_code(k)
            if j_ is not None and re.match(r'^else(?: if \(.*\))?$', body[j_].split('//')[0].strip()):
                o_ = next_code(j_)
                if o_ in blocks:
                    # the `else` block starts from the state before this block, not from what this path left
                    plain = body[j_].split('//')[0].strip() == 'else'
                    left = None if dead else tuple(dict(d) for d in (typed, shifted, arrays, stride, mults, kvals,
                                                                     slots))
                    # (after an `else if` block, what all the paths so far left: the earlier branches' too)
                    else_after[blocks[o_]] = ('else' if plain else 'elif', then_ if plain and not chained else left)
                    typed, shifted, arrays, stride, mults, kvals, slots = (dict(d) for d in b)
                    dead = False
        if k in after:
            body[k] = line
            typed, shifted, arrays, stride, mults, kvals, slots = after.pop(k)
            # out of a loop only by its breaks: what they all agree on
            lp = next((f_ for f_, (e_, *_) in loops.items() if e_ == k), None)
            if lp in brk and brk[lp] and all(b_ in brk_snap for b_ in brk[lp]):
                got = brk_snap[brk[lp][0]]
                for b_ in brk[lp][1:]:
                    got = meet(got, brk_snap[b_])
                keep = {r: v for r, v in typed.items() if r in pinned and k > pinned[r]}
                typed, shifted, arrays, stride, mults, kvals, slots = (dict(d) for d in got)
                typed.update(keep)
            dead = False
            continue
        if k in brk_line and not dead:
            brk_snap[k] = tuple(dict(d) for d in (typed, shifted, arrays, stride, mults, kvals, slots))
        if k in snap_at:
            snap[k] = tuple(dict(d) for d in (typed, shifted, arrays, stride, mults, kvals, slots))
        if k in fwd_src:
            # (a jump to a label below: what reaches it from here)
            now = (typed, shifted, arrays, stride, mults, kvals, slots)
            lab = fwd_src[k]
            incoming[lab] = meet(incoming[lab], now) if lab in incoming else tuple(dict(d) for d in now)
        if memview.LABEL.match(code):
            lab = code.strip()[:-1]
            if lab in fwd and lab in incoming:
                # reached by jumps from above (and, unless the path ended, by falling in): what they all agree on
                got = incoming.pop(lab)
                if not dead:
                    got = meet(got, (typed, shifted, arrays, stride, mults, kvals, slots))
                keep = {r: v for r, v in typed.items() if r in pinned and k > pinned[r]}
                typed, shifted, arrays, stride, mults, kvals, slots = (dict(d) for d in got)
                typed.update(keep)
                dead = False
            elif lab in back and back[lab][0] in heads and all(src in snap for src in back[lab][1]):
                # inside a loop, reached from below only from inside it: its head, the jumps from above, the path in
                got = heads[back[lab][0]]
                ways = [snap[src] for src in back[lab][1]] + ([] if dead else [(typed,)])
                for src in back[lab][1]:
                    got = meet(got, snap[src])
                if not dead:
                    got = meet(got, (typed, shifted, arrays, stride, mults, kvals, slots))
                keep = {r: v for r, v in typed.items() if r in pinned and k > pinned[r]}
                # (a list walked from below keeps the type every way from above gives it)
                for x, ks in back[lab][2].items():
                    vs = {w_[0].get(x) for w_ in ways}
                    v = vs.pop() if len(vs) == 1 else None
                    if v and pointees and chases(v, ks, types, pointees):
                        keep[x] = v
                typed, shifted, arrays, stride, mults, kvals, slots = (dict(d) for d in got)
                typed.update(keep)
                dead = False
            elif lab in gloops and all(src in snap for src in gloops[lab][0]) and (gloops[lab][0] or not dead):
                ins, wr, calls_, stores_, steps, chase = gloops[lab]
                now = (typed, shifted, arrays, stride, mults, kvals, slots)
                got = None if dead else tuple(dict(d) for d in now)
                for src in ins:
                    got = snap[src] if got is None else meet(got, snap[src])
                keep = {r: v for r, v in typed.items() if r in pinned and k > pinned[r]}
                lost = wr | (set(range(32)) - memview.CALLEE_SAVED if calls_ else set())
                walk = {x: v for x, v in got[0].items() if x in steps and types.get(v[0], (0,))[0] and
                        steps[x] % types[v[0]][0] == 0 and v[1] < types[v[0]][0]}
                typed, shifted, arrays, stride, mults, kvals = (
                    {r: v for r, v in d.items() if r not in lost} for d in got[:6])
                slots = {} if stores_ or (calls_ and taken) else dict(got[6])
                typed.update(walk)
                # (a list walked through a member whose pointee is the list's own type: the register stays one)
                for x, ks in chase.items():
                    v = got[0].get(x)
                    if v and pointees and (not calls_ or x in memview.CALLEE_SAVED) and chases(v, ks, types, pointees):
                        typed[x] = v
                typed.update(keep)
                dead = False
            elif lab in joins or dead:
                # (a label after a path's end is reached only from elsewhere: the resume dispatch, a jump)
                typed = {r: v for r, v in typed.items() if r in pinned and k > pinned[r]}
                shifted, arrays, slots = {}, {}, {}
                stride, mults, kvals = {}, {}, {}
                dead = False
            continue
        if JUMP.match(code) and not braceless(body, k):
            dead = True  # until a label or the block's end: not reached from here
            continue
        # (a checkpoint keeps every register: the thread leaves with its context and comes back to it)
        if 'callGuest' in code:
            typed = {r: v for r, v in typed.items() if r in memview.CALLEE_SAVED}
            shifted = {r: v for r, v in shifted.items() if r in memview.CALLEE_SAVED}
            arrays = {r: v for r, v in arrays.items() if r in memview.CALLEE_SAVED}
            stride = {r: v for r, v in stride.items() if r in memview.CALLEE_SAVED}
            mults = {r: v for r, v in mults.items() if r in memview.CALLEE_SAVED}
            kvals = {r: v for r, v in kvals.items() if r in memview.CALLEE_SAVED}
            g_ = re.search(r'callGuest\(\d+, (0x[0-9a-f]+),', code)
            if g_ and int(g_.group(1), 16) in RETURNS_AT and RETURNS_AT[int(g_.group(1), 16)] in types:
                typed[2] = (RETURNS_AT[int(g_.group(1), 16)], 0)
            if taken:
                slots = {}

        def rep(m):
            g = next(n for n in '123' if m.group('r' + n) or m.group('a' + n))
            r = 4 + int(m.group('a' + g)) if m.group('a' + g) else int(m.group('r' + g))
            if r not in typed:
                return m.group(0)
            T, off = typed[r]
            size, fields = types[T]
            element = None
            o = (int(m.group('o' + g), 16) if m.group('o' + g) else int(m.group('d' + g) or '0')) * \
                (-1 if m.group('s' + g) == '-' else 1)
            at = off + o
            if r in stride:
                # an element of an array member with k-byte elements, at an index the text doesn't show: the member
                # of the element's type at the access's offset inside it (an element of an array inside that element,
                # for a second index: the larger stride the outer array's)
                levels = sorted(stride[r], reverse=True)
                for i_, s_ in enumerate(levels):
                    el = [(st, es, n_, E, nm) for st, es, n_, E, nm in inner.get(T, ())
                          if (es == s_ or (s_ < 0 and -s_ % es == 0)) and st <= at < st + es * n_]
                    while not el and s_ < 0:
                        # (index terms of several arrays, one inside another's elements: a character's weapon, g the
                        # weapons' size; the outer array's elements a multiple of g: inside one of them, look again)
                        out_ = [(st, es, E) for st, es, n_, E, _ in inner.get(T, ())
                                if es % -s_ == 0 and not E.startswith('uint') and st <= at < st + es * n_]
                        if len(out_) != 1:
                            break
                        st, es, T = out_[0]
                        at = (at - st) % es
                        el = [(st, es, n_, E, nm) for st, es, n_, E, nm in inner.get(T, ())
                              if (es == s_ or -s_ % es == 0) and st <= at < st + es * n_]
                    if len(el) != 1:
                        counts['raw'] += 1
                        if not el:
                            # (indexed by s_ where no array of the type lies: a miss of its own kind)
                            a_ = m.group('acc') or (f"{m.group('u') or ''}{m.group('bits')}" if m.group('bits')
                                                    else m.group('sx'))
                            MISSES.setdefault((f'{T}[x{s_:#x}]', at), {}).setdefault(a_, []).append(WHERE[0])
                        return m.group(0)
                    st, es, n_, E, nm = el[0]
                    if E.startswith('uint'):
                        # an array of words: the element itself, when the access is at an element's start
                        if (at - st) % es or i_ != len(levels) - 1:
                            counts['raw'] += 1
                            return m.group(0)
                        size, fields, at = None, {0: (nm, es)}, 0
                        element = T
                    else:
                        T, off, at = E, None, (at - st) % es
                        size, fields = types[T]
            hit = fields.get(at)
            if hit is None or (size and at >= size):
                counts['raw'] += 1
                if not (size and at >= size):
                    a_ = m.group('acc') or (f"{m.group('u') or ''}{m.group('bits')}" if m.group('bits') else m.group('sx'))
                    MISSES.setdefault((T, at), {}).setdefault(a_, []).append(WHERE[0])
                return m.group(0)
            if m.group('acc'):
                w, signed = memview.W[m.group('acc')], False
            elif m.group('bits'):
                w, signed = int(m.group('bits')) // 8, m.group('u') != 'u'
            else:
                w, signed = {'sbyte': 1, 'shalf': 2}[m.group('sx')], 'widen'
            reg = f'call.arg({m.group("a" + g)})' if m.group('a' + g) else f'r[{r}].uw[0]'
            f, fw = hit
            if element:
                ref = f'DC_ELEMENT({element}, {f}, call.ram, {reg}{(" + 0x%x" % o if o > 0 else " - 0x%x" % -o) if o else ""})'
            elif off == 0 and r not in stride:
                ref = f'DC_FIELD({T}, {f}, call.ram, {reg})'
            else:
                ref = f'DC_MEMBER({T}, {f}, call.ram, {reg}{(" + 0x%x" % o if o > 0 else " - 0x%x" % -o) if o else ""})'
            after = code[m.end():].lstrip()
            write = (after.startswith('=') and not after.startswith('==')) or re.match(r'[-+*/&|^]=|\+\+|--', after)
            plain = after.startswith('=') and not after.startswith('==')
            if signed == 'widen':
                if w > fw:
                    counts['raw'] += 1
                    return m.group(0)
                counts['cast'] += 1
                return f'static_cast<uint64_t>(static_cast<int64_t>(static_cast<int{8 * w}_t>({ref})))'
            if w == fw and (not signed or plain):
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

        code = memview.ACC.sub(rep, code)
        # an address the access forms itself (`half(call, ((DC_FIELD(ClsMes, winTblCount, ...) << 3) + r[4].uw[0])
        # + 0xc4)`): a typed register plus an index times k and a constant, named as rep names a register's, the
        # address kept as the text forms it
        for _ in range(4):
            done = False
            for mo in RAWACC.finditer(code):
                i0, e0 = mo.end(), closing(code, mo.end())
                if e0 is None or re.fullmatch(memview.BASE.format(9), code[i0:e0]):
                    continue
                arg = code[i0:e0]
                tv = terms(arg)
                if not tv:
                    continue
                regs, c0 = dict(tv[0]), tv[1]
                for x in [x for x in regs if isinstance(x, int) and x in kvals and x not in typed]:
                    c0 += regs.pop(x) * kvals[x]
                t_ = [x for x in regs if isinstance(x, int) and x in typed]
                idx = [x for x in regs if x not in t_]
                fixed = not t_ and idx and c0 >= 0x100000
                if not fixed and (len(t_) != 1 or regs[t_[0]] != 1 or not idx):
                    continue
                parts = [scaled(x) if isinstance(x, int) else (1, x) for x in idx]
                kk = sum(regs[x] * pk for x, (pk, _) in zip(idx, parts))
                if len({po for _, po in parts}) != 1 or kk <= 1:
                    continue
                if fixed:
                    # (a fixed object's address plus an index: `*Ptr<uint8_t>{call.ram, 0x1de1b30 + r[3].uw[0]}`, the
                    # index a multiple of one of its arrays' element size, or of its own size in an array of them)
                    hits = [(base, count, size, T, a_) for base, count, size, T, a_ in objects
                            if base <= c0 < base + count * size]
                    if OVERLAY[0] <= c0 < OVERLAY[1]:
                        hits = [h for h in hits if module in used.get(h[4], ())]
                    if len(hits) != 1:
                        continue
                    base, count, size, T, _ = hits[0]
                    off = (c0 - base) % size
                    ar = [es for st_, es, n_, _, _ in inner.get(T, ()) if st_ <= off < st_ + es * n_ and es == kk]
                    if ar:
                        strides = (kk,)
                    elif kk == size and count > 1:
                        strides = ()
                    else:
                        continue
                    c0 = 0
                else:
                    T, off = typed[t_[0]]
                    st = stride.get(t_[0], ())
                    if st:
                        strides = st + (kk,) if fits(T, st + (kk,)) else None
                    elif any(es == kk for _, es, _, _, _ in inner.get(T, ())):
                        strides = (kk,)
                    elif kk == types[T][0]:
                        strides = ()
                    else:
                        strides = None
                if strides is None:
                    continue
                ph = 'r[99].uw[0]' + ((' + 0x%x' % c0 if c0 > 0 else ' - 0x%x' % -c0) if c0 else '')
                trial = code[:i0] + ph + code[e0:]
                m9 = memview.ACC.match(trial, mo.start())
                if not m9:
                    continue
                typed[99] = (T, off)
                if strides:
                    stride[99] = strides
                saved, code = code, trial
                out = rep(m9)
                typed.pop(99, None)
                stride.pop(99, None)
                if out == m9.group(0) or 'r[99].uw[0]' not in out:
                    code = saved
                    continue
                out = re.sub(r'DC_FIELD\((\w+), ([\w.\[\]]+), call\.ram, r\[99\]\.uw\[0\]\)',
                             r'DC_MEMBER(\1, \2, call.ram, r[99].uw[0])', out)
                out = out.replace(ph, arg) if ph in out else out.replace('r[99].uw[0]', arg)
                code = trial[:m9.start()] + out + trial[m9.end():]
                counts['inline'] = counts.get('inline', 0) + 1
                done = True
                break
            if not done:
                break
        body[k] = code + sep + comment
        # what this line writes: a typed value, or the register forgets its type
        a = ASSIGN.match(code)
        new = None
        newshift = newarray = None
        newstride = newmult = newk = newstride_copy = None
        if a:
            dst, src = int(a.group(1)), a.group(2).strip()
            sh = re.match(r'^sx\(r\[(\d+)\]\.uw\[0\] << (\d+)\)$', src)
            ix = re.match(r'^sx\(r\[(\d+)\]\.uw\[0\] \+ r\[(\d+)\]\.uw\[0\]\)$', src)
            if sh:
                newshift = int(sh.group(2))
            elif ix:
                # an array object's element: its address plus an index some multiple of the element's size (a value
                # shifted left by at least the size's power of two)
                for base, other in ((int(ix.group(1)), int(ix.group(2))), (int(ix.group(2)), int(ix.group(1)))):
                    if base in arrays and other in shifted and base in typed:
                        size = arrays[base]
                        if size & (size - 1) == 0 and (1 << shifted[other]) % size == 0:
                            new, newarray = typed[base], size
                            break
            # an array object's element by its fixed address plus an index some multiple of the element's size
            kx = re.match(r'^sx\((?:(0x[0-9a-f]+)u? \+ r\[(\d+)\]\.uw\[0\]|r\[(\d+)\]\.uw\[0\] \+ (0x[0-9a-f]+)u?)\)$', src)
            if kx and new is None:
                x = int(kx.group(1) or kx.group(4), 16)
                other = int(kx.group(2) or kx.group(3))
                if x >= 0x100000 and other in shifted and other not in typed:
                    hits = [(base, cnt, size, T, a_) for base, cnt, size, T, a_ in objects
                            if cnt > 1 and base <= x < base + size and size & (size - 1) == 0]
                    if OVERLAY[0] <= x < OVERLAY[1]:
                        hits = [h for h in hits if module in used.get(h[4], ())]
                    if len(hits) == 1 and (1 << shifted[other]) % hits[0][2] == 0:
                        base, cnt, size, T, _ = hits[0]
                        new, newarray = (T, x - base), size
            if new is None and src.startswith('sx(') and src.endswith(')') and re.search(r'0x[0-9a-f]{6,}', src):
                # any element size: a fixed address inside an array object's first element plus index terms of one
                # origin that add up to a multiple of the element's size (`sx(0x1d56de8u + r[16].uw[0])`, r16 = i x 0x4c)
                tv = terms(src[3:-1])
                if tv and tv[0] and all(isinstance(x_, int) for x_ in tv[0]):
                    regs, x = dict(tv[0]), tv[1]
                    for x_ in [x_ for x_ in regs if x_ in kvals]:
                        x += regs.pop(x_) * kvals[x_]
                    parts = {x_: scaled(x_) for x_ in regs}
                    if regs and not any(x_ in typed for x_ in regs):
                        # (each index term a multiple of the size: element-aligned, one index or a row and a column)
                        ms = [regs[x_] * parts[x_][0] for x_ in regs]
                        kk = sum(ms) if len({o_ for _, o_ in parts.values()}) == 1 else min(abs(m_) for m_ in ms)
                        hits = [(base, cnt, size, T, a_) for base, cnt, size, T, a_ in objects
                                if cnt > 1 and base <= x < base + size]
                        if OVERLAY[0] <= x < OVERLAY[1]:
                            hits = [h for h in hits if module in used.get(h[4], ())]
                        if len(hits) == 1 and kk > 0 and all(m_ % hits[0][2] == 0 for m_ in ms + [kk]):
                            base, cnt, size, T, _ = hits[0]
                            new = (T, x - base)
                            if size & (size - 1) == 0:
                                newarray = size
            c = re.match(r'^r\[(\d+)\]$', src)
            p = re.match(r'^sx\(r\[(\d+)\]\.uw\[0\] \+ (0x[0-9a-f]+|\d+)u?\)$', src)  # (decimal: hand-written)
            w = re.match(r'^(?:sx\(|get\()?(?:world\(\)|w)\.(\w+)\)?$', src)
            k2 = CONST.match(src)
            if c and int(c.group(1)) in typed:
                new = typed[int(c.group(1))]
                newstride_copy = stride.get(int(c.group(1)))
            elif p and int(p.group(1)) in stride:
                T, off = typed[int(p.group(1))]
                new, newstride_copy = (T, off + int(p.group(2), 0)), stride[int(p.group(1))]
            elif p and int(p.group(1)) in typed:
                T, off = typed[int(p.group(1))]
                at = off + int(p.group(2), 0)
                if types[T][0] and (at < types[T][0] or (p.group(0).endswith('u)') and at - 0x8000 < types[T][0])):
                    new = (T, at)
            elif w and w.group(1) in ptrs:
                new = (ptrs[w.group(1)], 0)
            elif re.match(r'^sx\(word\(call, call\.sp\(\)(?: \+ 0x[0-9a-f]+)?\)\)$', src):
                new = slots.get(int((re.search(r'0x([0-9a-f]+)', src) or [0, '0'])[1], 16))
            elif pointees:
                for rx, f in LOAD_KEY:
                    lm = rx.match(src)
                    if lm:
                        c = pointees.get(f(lm, acc) or '')
                        if c in types:
                            new = (c, 0)
                        break
            elif k2:
                x = int(k2.group(1), 16) if k2.group(1).startswith('0x') else consts.get(k2.group(1))
                if x is not None and x >= 0x100000:
                    hits = [(base, size, T, a) for base, count, size, T, a in objects if base <= x < base + count * size]
                    if OVERLAY[0] <= x < OVERLAY[1]:
                        # the dungeon's and the title's objects share these addresses: the one this routine's module
                        # names elsewhere (its accessor used in the module's routines), when only one is
                        hits = [h for h in hits if module in used.get(h[3], ())]
                    if len(hits) == 1:
                        base, size, T, _ = hits[0]
                        new = (T, (x - base) % size)
                        count = next(c for b, c, s_, t_, a_ in objects if b == base and t_ == T)
                        newarray = size if count > 1 else None
            newstride = newmult = newk = None
            mm = re.match(r'^bozo::mult\(call\.ctx->hi1?, call\.ctx->lo1?, r\[(\d+)\]\.uw\[0\], r\[(\d+)\]\.uw\[0\]\)$', src)
            kv = re.match(r'^(?:sx\()?(0x[0-9a-f]+|\d+)u?\)?$', src)
            # a hand-written `mult` (the opening's lambda over bozo::mult) by a constant
            lm = re.match(r'^mult\(r\[(\d+)\]\.uw\[0\], (0x[0-9a-f]+|\d+)u?\)$', src)
            ko = re.match(r'^r\[(\d+)\]\.ud\[0\] \| (0x[0-9a-f]+|\d+)$', src)  # lui then ori: a constant
            if kv:
                newk = int(kv.group(1), 0)
            elif src == '{}':
                newk = 0
            elif ko and int(ko.group(1)) in kvals:
                newk = kvals[int(ko.group(1))] | int(ko.group(2), 0)
            elif lm and int(lm.group(1)) not in typed:
                newmult = (int(lm.group(2), 0) * scaled(int(lm.group(1)))[0], scaled(int(lm.group(1)))[1])
            elif mm:
                x, y = int(mm.group(1)), int(mm.group(2))
                for p_, q_ in ((x, y), (y, x)):
                    if p_ in kvals and q_ not in typed:
                        newmult = (kvals[p_] * scaled(q_)[0], scaled(q_)[1])
                        break
            elif new is None:
                # a world pointer field (ptrs) in the sum is a typed term, as a register would be
                typed_, src_ = typed, src
                for j_, fm in enumerate(re.finditer(r'\b(?:world\(\)|w)\.(\w+)\b', src)):
                    if fm.group(1) in ptrs:
                        typed_ = typed_ if typed_ is not typed else dict(typed)
                        typed_[100 + j_] = (ptrs[fm.group(1)], 0)
                        src_ = src_.replace(fm.group(0), f'r[{100 + j_}].uw[0]', 1)
                lin = linear(src_)
                if lin:
                    regs, c0 = lin
                    # a register holding a known constant (and no type) is that constant
                    for x in [x for x in regs if x in kvals and x not in typed_]:
                        c0 += regs.pop(x) * kvals[x]
                    t_ = [x for x in regs if x in typed_]
                    idx = [x for x in regs if x not in typed_]
                    origins = {scaled(x)[1] for x in idx}
                    kk = sum(regs[x] * scaled(x)[0] for x in idx)
                    if not t_ and idx and len(origins) == 1 and c0 == 0 and kk > 1:
                        newmult = (kk, origins.pop())
                    elif not t_ and len(idx) > 1 and c0 == 0 and math.gcd(*(regs[x] * scaled(x)[0] for x in idx)) > 1:
                        # index terms of several values (a row and a column): a multiple of their multipliers' gcd, an
                        # index of its own (its origin this line)
                        newmult = (math.gcd(*(regs[x] * scaled(x)[0] for x in idx)), ('mix', k))
                    elif not t_ and idx and c0 >= 0x100000 and kk > 1:
                        # a fixed object's array member: its address plus an index times its elements' size (or index
                        # terms each a multiple of it: a row and a column)
                        hits = [(base, size, T, a_) for base, count, size, T, a_ in objects
                                if base <= c0 < base + count * size]
                        if OVERLAY[0] <= c0 < OVERLAY[1]:
                            hits = [h for h in hits if module in used.get(h[3], ())]
                        if len(hits) == 1:
                            base, size, T, _ = hits[0]
                            off = (c0 - base) % size
                            ms = [regs[x] * scaled(x)[0] for x in idx]
                            one = len(origins) == 1
                            for st, es, n_, _, _ in inner.get(T, ()):
                                if st <= off < st + es * n_ and ((one and es == kk) or
                                                                 (not one and all(m_ % es == 0 for m_ in ms))):
                                    new, newstride = (T, off), (es,)
                                    break
                    elif len(t_) == 1 and regs[t_[0]] == 1 and idx and len(origins) == 1 and kk > 0:
                        T, off = typed_[t_[0]]
                        if t_[0] in stride:
                            if fits(T, stride[t_[0]] + (kk,)):
                                new, newstride = (T, off + c0), stride[t_[0]] + (kk,)
                        elif any(es == kk for _, es, _, _, _ in inner.get(T, ())):
                            new, newstride = (T, off + c0), (kk,)
                        elif kk == types[T][0] and 0 <= off + c0 < kk:
                            # whole objects further on: an array of T, another of its elements
                            new = (T, off + c0)
                    elif len(t_) == 1 and regs[t_[0]] == 1 and not idx and t_[0] in stride:
                        T, off = typed_[t_[0]]
                        new, newstride = (T, off + c0), stride[t_[0]]
                    elif len(t_) == 1 and regs[t_[0]] == 1 and not idx:
                        # a typed_ register plus a constant another register held: the same object further on
                        T, off = typed_[t_[0]]
                        if types[T][0] and (0 <= off + c0 < types[T][0] or
                                            (src.endswith('u)') and 0 <= off + c0 - 0x8000 < types[T][0])):
                            new = (T, off + c0)
                    if (new is None and len(t_) == 1 and regs[t_[0]] == 1 and idx
                            and all(regs[x] * scaled(x)[0] > 0 for x in idx)):
                        # a typed_ register plus index terms no one array takes whole (a row and a column: dungeon x
                        # 25 + floor; a row of 200 bytes): an element of the array of its type the access lands in,
                        # whose element size divides every term (their gcd g, kept as the stride -g); one indexed so
                        # already takes the terms into g
                        T, off = typed_[t_[0]]
                        g = math.gcd(*[regs[x] * scaled(x)[0] for x in idx])
                        if t_[0] in stride and len(stride[t_[0]]) == 1 and stride[t_[0]][0] < 0:
                            new, newstride = (T, off + c0), (-math.gcd(g, -stride[t_[0]][0]),)
                        elif t_[0] not in stride and any(g % es == 0 for _, es, _, _, _ in inner.get(T, ())):
                            new, newstride = (T, off + c0), (-g,)
            if new is None and k in byuse:
                new = (byuse[k], 0)
            if new is not None and braceless(body, k):
                new = None
        # a store to the stack: a typed register's word keeps its type there; any other store forgets what it overwrites
        st = re.match(r'^\s*(byte|half|word|dword)\(call, call\.sp\(\)(?: \+ 0x([0-9a-f]+))?\) = (.*);\s*$', code)
        if st:
            o = int(st.group(2) or '0', 16)
            w = {'byte': 1, 'half': 2, 'word': 4, 'dword': 8}[st.group(1)]
            for x in [x for x in slots if x < o + w and o < x + 4]:
                del slots[x]
            v = re.match(r'^r\[(\d+)\]\.uw\[0\]$', st.group(3))
            if w == 4 and v and int(v.group(1)) in typed and not braceless(body, k):
                slots[o] = typed[int(v.group(1))]
        for v in lambda_calls(code, lams, k):
            gone = set(v[2]) | ({r for r in range(32) if r not in memview.CALLEE_SAVED} if v[3] else set())
            for d in (typed, shifted, arrays, stride, mults, kvals):
                for r in gone:
                    d.pop(r, None)
            for r in gone:
                wver[r] = k
                pinned.pop(r, None)
            if v[3] or v[4]:
                slots = {}
        for wr in memview.WRITE.finditer(code):
            r = int(wr.group(1))
            typed.pop(r, None)
            shifted.pop(r, None)
            arrays.pop(r, None)
            stride.pop(r, None)
            mults.pop(r, None)
            kvals.pop(r, None)
            wver[r] = k
            if r in pinned and k != pinned[r]:
                del pinned[r]
        if a and new is not None:
            typed[int(a.group(1))] = new
            if newarray:
                arrays[int(a.group(1))] = newarray
            if (newstride or newstride_copy) and not braceless(body, k):
                stride[int(a.group(1))] = newstride or newstride_copy
            elif newstride or newstride_copy:
                del typed[int(a.group(1))]
        if a and new is None and not braceless(body, k):
            if newmult:
                mults[int(a.group(1))] = newmult
            if newk is not None:
                kvals[int(a.group(1))] = newk
        if a and newshift is not None and not braceless(body, k):
            shifted[int(a.group(1))] = newshift


# A class's base, where the code shows one (its members first in the derived class's layout, the derived class's
# objects passed to the base's methods).
BASES = {'CFrameVu1': 'CFrame', 'CCamera': 'CFrame', 'CCameraFollow': 'CCamera', 'CMainChara': 'CCharacter',
         'CNPCharacter': 'CCharacter', 'CCharacter': 'CObject', 'CObjectFrame': 'CObject', 'CVisualVu1': 'CVisual',
         'CVisualMDTVu1': 'CVisualVu1', 'CVisualShadow': 'CVisualMDTVu1', 'CCollisionMDT': 'CCollision'}

def balanced(text):
    """Whether an address expression's parentheses pair up (it is the whole argument, not the start of a longer one)."""
    depth = 0
    for ch in text:
        depth += {'(': 1, ')': -1}.get(ch, 0)
        if depth < 0:
            return False
    return depth == 0


LOAD_KEY = [
    # a pointer loaded from a member (an array's element too: the array's pointee is its elements')
    (re.compile(r'^sx\(DC_(?:FIELD|MEMBER|ELEMENT)\((\w+), (\w+)(?:\[\d+\])?, call\.ram, (.*)\)\)$'),
     lambda m, acc: f'{m.group(1)}.{m.group(2)}' if balanced(m.group(3)) else None),
    (re.compile(r'^sx\((\w+)\(call\.ram(?:, \d+)?\)\.(\w+)\)$'),
     lambda m, acc: f'{acc[m.group(1)]}.{m.group(2)}' if m.group(1) in acc else None),
    (re.compile(r'^(?:sx\(|get\()?(?:world\(\)|w)\.(\w+)\)?$'), lambda m, acc: f'world.{m.group(1)}'),
]


def chain(c):
    """A class and its bases, the class first."""
    out = [c]
    while out[-1] in BASES:
        out.append(BASES[out[-1]])
    return out


def agree(cs):
    """The type a value has when calls name these classes for it: the one class, or the base when they name one class
    and its bases (the object is the derived one: its base's members are certain); None when they disagree."""
    cs = list(cs)
    if len(cs) == 1:
        return cs[0]
    common = [c for c in chain(cs[0]) if all(c in chain(x) for x in cs)]
    if common and common[0] in cs:
        return common[0]
    return None


def routine_names():
    """Each decompiled routine's address -> its mangled name."""
    names = {}
    for fn in glob.glob(os.path.join(memview.SRC, '*.cpp')):
        for a, n in re.findall(r'DC_(?:OVERLAY_)?ROUTINE\(\s*(?:\w+,\s*)?0x([0-9a-f]+),\s*"([^"]+)"',
                               open(fn, encoding='utf-8').read()):
            names[int(a, 16)] = n
    return names


# what a routine returns in v0 (r2), by its mangled name, when the text shows it (a pointer into its object, or 0)
RETURNS = {
    'SearchSlot__16CDungeonEventManFv': 'CDungeonEvent',  # a free event (this + i x 0x40), else 0
    'SearchPartsID__16CDungeonEventManFii': 'CDungeonEvent',  # the event of that part, else 0
    'SearchDataSlot__16CDungeonEventManFv': 'CDungeonEventData',  # a free slot (this + 0x1000 + i x 0x40), else 0
    'SearchDataSlotPos__16CDungeonEventManFPf': 'CDungeonEventData',  # the slot within reach, else 0
    'SearchDataSlotPos2__16CDungeonEventManFPf': 'CDungeonEventData',  # the switched-on slot nearest, within reach, else 0
    'GetReadBGFile__Fi': 'ReadBGRequest',  # the background read of that number
    'GetScene__Fi': 'CCharacter',  # the town's scene model (SceneData, 0x1D48FB0)
    'GetChara__Fi': 'CCharacter',  # -1 the player, else a villager (a CNPCharacter starts with its CCharacter), or 0
    'GetNPC__Fi': 'CNPCharacter',  # a villager, or 0
    'GetTexture__15CTextureManagerFi': 'CTexture',  # this + 0x10F8 + i x 0x50 (the first out of range)
    'GetTexture__15CTextureManagerFPci': 'CTexture',  # by name, or 0
    'SearchTexture__15CTextureManagerFPc': 'CTexture',  # by name, or 0
    'GetSprite__Fi': 'EdSprite',  # one of the town event script's 16 sprites, or 0
    'SetObject__4CMapFiP9CFrameVu1ii': 'CMapObject',  # the object it set up (this + i x 0xF0 + 0x180), or 0
    'GetItemData__Fi': 'UseItemData',  # a usable item's entry (0x27D0A0 + i x 0x14), or 0
    'GetPartsInfo__14CEditPartsInfoFi': 'EditPartRecord',  # this + 0x64 + i x 0xE8, or 0
    'GetNextSeq__10CActionSeqFv': 'ActSeq',  # a free entry of the pool, or 0
    'NextMoveSeq__10CActionSeqFv': 'ActSeq',  # GetNextSeq's, put at the move list's end, or 0
    'NextMotionSeq__10CActionSeqFv': 'ActSeq',  # the same for the motion list
    'NextAnimeSeq__10CActionSeqFv': 'ActSeq',  # the same for the anime list
    'GetDngStatus__9CSaveDataFv': 'CDngStatusData',  # this + 0x540C
    'GetMidiState__6CSoundFv': 'MidiState',  # 0x1CE8240
    'NewTexAnimeGroupData__13CTextureAnimeFi': 'CTexAnimeData',  # a free pool entry, chained at its group's end, or 0
    'GetNext__12CSpriteTableFv': 'SpriteTableEntry',  # the next free entry of the pool, or 0
    'GetNewEventPoint__FP14ED_EVENT_POINTi': 'EdEventPoint',  # the first free one of the n (+ i x 0x90), or 0
    'GetObjHandle__Fi': 'ObjectHandle',  # the i-th of the 32 (0x1D3D620 + i x 0x38), or 0 out of range
    'SearchPTS__FPUiPc': 'PtsPart',  # the archive plus the named part's offset, or 0
    'SearchPTS__FPUii': 'PtsPart',  # the archive plus the i-th part's offset, or 0
    'GetMotionParam__10CCharacterFiPiPiPiPi': 'MotionSlot',  # the slot whose frame window holds the frame (motionTypes[i]), or 0
    'GetMenuIconInfo__Fi': 'MenuIconInfo',  # the icon's entry in its language's table
    'GetWeaponData__Fi': 'WeaponData',  # the weapon's entry in the table at 0x27A6C0, or 0
    'GetMotionInfo__10CCharacterFi': 'MotionInfo',  # the motion's MotionInfo (its slot's motionInfo + 16 x its index), or 0
    'GetConfigData__9CSaveDataFv': 'CSaveData',  # the record itself (its config is its first member)
    'GetCommonItemInfo__Fi': 'ItemInfo',  # the item's entry in the table at 0x27DE50, or 0
    'GetObjHDL__Fi': 'BtObjHandle',  # the dungeon script's handle i (32 at 0x1D56800), or 0
    'SearchFrame__6CFrameFPc': 'CFrame',  # the frame of that name under this one, or 0
    'GetMenuCursor__9CSaveDataFv': 'CMenuCursor',  # the record's + 0x650
    'SetObject__4CMapFP9CFrameVu1ii': 'CMapObject',  # the object it set up in the first free slot, or 0
    'GetObject__4CMapFi': 'CMapObject',  # its object i (0..9), or 0
    'GetVisual__9CFrameVu1Fv': 'CVisualVu1',  # its visual (+ 0x260)
    'GetMenuWeaponModelInfo__Fi': 'MenuWeaponModelRef',  # the weapon menu's model reference i (12 at 0x1D9EE80)
    'GetNowSelectWeapon__Fv': 'WeaponHave',  # the weapon selected now
    'GetEditPartsInfo__9CSaveDataFii': 'SavePartInfo',  # a town's part's saved info (grounds[town].parts[part])
    'GetGrdData__9CSaveDataFi': 'SaveGround',  # grounds[town]
    'GetGrdNPCData__9CSaveDataFii': 'SaveGrdNpc',  # a villager's saved data
    'GetElemData__9CSaveDataFi': 'SaveElemData',  # elems[element]
    'GetFishingRank__9CSaveDataFi': 'SaveFishRank',  # fishRanks[fish]
    'GetFishingRankData__Fi': 'SaveFishRank',  # GetFishingRank's, through the save data
    'GetVelocity__7CObjectFv': 'FVector',  # the object's velocity
    'GetAcceleration__7CObjectFv': 'FVector',  # the object's acceleration
    'GetGravity__7CObjectFv': 'FVector',  # the object's gravity
    'GetMoment__7CObjectFv': 'FVector',  # the object's moment
    'GetRotation__7CObjectFv': 'FVector',  # the object's rotation
    'GetRotVelocity__7CObjectFv': 'FVector',  # the object's rotation velocity
    'GetRotAcceleration__7CObjectFv': 'FVector',  # the object's rotation acceleration
    'GetStockItem__9CSaveDataFv': 'CStockItem',  # stock (+ 0xE0A8)
    'GetNowSeq__12CNPCharacterFv': 'NpcSeq',  # seqs[seqNow]
    'GetNextSeq__12CNPCharacterFv': 'NpcSeq',  # seqs[seqNext]
    'GetParts__11CEditGroundFfff': 'CMapParts',  # parts[GetPartsID(x, y, z)] (0 none)
    'GetPartsObject__11CEditGroundFi': 'CMapParts',  # the part in use whose partsNo is id (0 none)
    'GetCharaName__9CSaveDataFi': 'SaveCharaName',  # charaNames[chara] (0 out of range)
    'get_sound_src__Fi': 'SoundSrc',  # a sound's source, or a free one (4 at 0x1D19720), or 0
    'GetNewEventPoint__FP9CMapPartsP16EPARTS_FUNC_DATAP14ED_EVENT_POINTi': 'EdEventPoint',  # that one, set up from the function, or 0
    'GetObjAnime__Fi': 'ObjAnimeSeq',  # the town event's object animation i (16 at 0x1D3E5A0), or 0
    'GetWeaponDataInfo__Fi': 'WeaponData',  # the weapon's entry in the table at 0x27A6C0 (0 for a negative number)
    'SearchAtoraInfo__Fi': 'EditPartRecord',  # the part of the town's parts info holding that Atla, or 0
    'GetSPInfo__Fi': 'SeTableEntry',  # entry i of the table at 0x2665B0 (64), or 0
    'GetExchangeItemList__Fi': 'FishExchangeItem',  # the fishing points' item i (the table at 0x2929D0)
    'GetMenuWeaponModelData__Fi': 'MenuWeaponModelSlot',  # slot i of the 42 at 0x1D9EDD0
    'GetMes__Fi': 'ClsMes',  # the town event's message window i (EdEventInfo mesWin[i]; 0 out of range)
}
# the same by address (main fills it from the routines' names)
RETURNS_AT = {}


def call_args(code, names, kconst):
    """The classes a call on this line takes in its registers ({4: 'CFrame', 5: 'CTexture'}), from its target's
    mangled name; None for no call, or one to an address the text doesn't give."""
    g = re.search(r'callGuest\(\d+, (0x[0-9a-f]+|k[A-Z]\w*),', code)
    if not g:
        return None
    target = int(g.group(1), 16) if g.group(1).startswith('0x') else kconst.get(g.group(1))
    name = names.get(target)
    if not name:
        return {}
    typed = {r: c for r, c in (memview.params(name) or []) if c.isidentifier()}
    mm = memview.METHOD.match(name)
    if mm:
        typed[4] = mm.group(3)[:int(mm.group(2))]
    return {r: memview.ALIAS.get(c, c) for r, c in typed.items()}


def usetypes(body, names, kconst, types):
    """The assignments whose value a later call takes as a typed argument: {line: Type}. From each unconditional
    assignment, the value is followed forward through copies (one not in an `if` block) to the calls that take it, until
    a label a jump reaches (where another path's value may come in), its last holder's write, or a call that doesn't
    keep it. Every call that takes it must agree."""
    joins = join_labels(body)
    out = {}
    lams = lambdas(body)
    for j, line in enumerate(body):
        a = ASSIGN.match(line.split('//')[0])
        if not a or conditional(body, j) or any(v[0] <= j <= v[1] for v in lams.values()):
            continue
        holders = {int(a.group(1))}
        seen = set()
        depth, skip = 0, None  # (blocks opened since the assignment; a block whose path ended in a jump)
        for k in range(j + 1, len(body)):
            code = body[k].split('//')[0]
            depth += code.count('{') - code.count('}')
            if skip is not None:
                if depth >= skip:
                    continue
                skip = None
            if memview.LABEL.match(code):
                if code.strip()[:-1] in joins:
                    break
                continue
            args = call_args(code, names, kconst)
            if args is not None:
                for r in holders:
                    if r in args:
                        seen.add(args[r])
                holders = {r for r in holders if r in memview.CALLEE_SAVED}
            if JUMP.match(code) and not braceless(body, k):
                if depth <= 0:
                    break  # the path ends: what follows isn't reached from here
                skip = depth  # only this block's: on after its end
                continue
            if any(v[0] <= k <= v[1] for v in lams.values()):
                continue  # a lambda's definition: not run here
            for v in lambda_calls(code, lams, k):
                holders -= v[2]
                if v[3]:
                    holders = {r for r in holders if r in memview.CALLEE_SAVED}
            c = re.match(r'^\s*r\[(\d+)\] = r\[(\d+)\];', code)
            for wr in memview.WRITE.finditer(code):
                holders.discard(int(wr.group(1)))
            if c and int(c.group(2)) in holders and not conditional(body, k):
                holders.add(int(c.group(1)))
            if not holders:
                break
        t = agree(seen) if seen else None
        if t in types:
            out[j] = t
    return out


def infer(out):
    """Which type a pointer member (or a world or view field) points to, from the calls the code passes its value to:
    a routine's mangled name types its arguments (`r[4]` of a CFrame method is a CFrame; `P6CFrame` in r5 too). A
    member every such call agrees on is written to <out> ({"CCharacter.rootFrame": "CFrame"}), with its evidence."""
    text = open(memview.RECORDS, encoding='utf-8').read()
    acc = {a: t for t, a in re.findall(r'inline (\w+?)(?:Fields)? &?(\w+)\(uint8_t \*ram', text)}
    names = routine_names()
    RETURNS_AT.update({a: RETURNS[n_] for a, n_ in names.items() if n_ in RETURNS})
    files = sorted(glob.glob(os.path.join(memview.SRC, '*.cpp')))
    evidence = {}
    for fn in files:
        src = open(fn, encoding='utf-8').read()
        kconst = {k: int(v, 16) for k, v in re.findall(r'\b(k[A-Z]\w*) = (0x[0-9a-fA-F]+)\b', src)}
        lines = src.split('\n')
        starts = memview.routines(lines)
        for i, (k, m) in enumerate(starts):
            end = starts[i + 1][0] if i + 1 < len(starts) else len(lines)
            body = lines[k:end]
            joins = join_labels(body)
            keyed = {}
            for j, line in enumerate(body):
                code = line.split('//')[0]
                if memview.LABEL.match(code):
                    if code.strip()[:-1] in joins:
                        keyed = {}
                    continue
                typed = call_args(code, names, kconst)
                if typed is not None:
                    for reg, key in keyed.items():
                        if reg in typed:
                            evidence.setdefault(key, {}).setdefault(typed[reg], set()).add(code.strip())
                    keyed = {r: v for r, v in keyed.items() if r in memview.CALLEE_SAVED}
                    continue
                a = ASSIGN.match(code)
                key = None
                if a:
                    src_ = a.group(2).strip()
                    c = re.match(r'^r\[(\d+)\]$', src_)
                    if c:
                        key = keyed.get(int(c.group(1)))
                    else:
                        for rx, f in LOAD_KEY:
                            lm = rx.match(src_)
                            if lm:
                                key = f(lm, acc)
                                break
                for wr in memview.WRITE.finditer(code):
                    keyed.pop(int(wr.group(1)), None)
                if a and key and not conditional(body, j):
                    keyed[int(a.group(1))] = key
    types = memview.layouts()
    agreed = {k: agree(v) for k, v in evidence.items() if agree(v)}
    json.dump({'pointees': dict(sorted(agreed.items())),
               'disagree': {k: {c: sorted(n)[:3] for c, n in v.items()} for k, v in sorted(evidence.items())
                            if k not in agreed}},
              open(out, 'w'), indent=1)
    print(f'{len(agreed)} agreed ({sum(1 for c in agreed.values() if c in types)} to a type records.h has), '
          f'{len(evidence) - len(agreed)} disagree')


def main(args):
    if args and args[0] == '--infer':
        return infer(args[1])
    text = open(memview.RECORDS, encoding='utf-8').read()
    types = memview.layouts()
    inner = memview.arrays(types)
    objects, consts = instances(text)
    ptrs = json.load(open(args[args.index('--ptrs') + 1])) if '--ptrs' in args else {}
    ptrs = {f: memview.ALIAS.get(t, t) for f, t in ptrs.items() if memview.ALIAS.get(t, t) in types}
    pointees = json.load(open(args[args.index('--pointees') + 1]))['pointees'] if '--pointees' in args else {}
    acc = {a: t for t, a in re.findall(r'inline (\w+?)(?:Fields)? &?(\w+)\(uint8_t \*ram', text)}
    # the modules whose routines use each view accessor (main: DC_ROUTINE; else DC_OVERLAY_ROUTINE's first argument)
    used = {}
    for fn in glob.glob(os.path.join(memview.SRC, '*.cpp')):
        module = None
        for line in open(fn, encoding='utf-8'):
            mod = re.match(r'\s*DC_(OVERLAY_)?ROUTINE\(\s*(\w+)?', line)
            if mod:
                module = 'main' if not mod.group(1) else mod.group(2)
            for a in re.findall(r'\b(\w+)\(call\.ram[,)]', line.split('//')[0]):
                if a in acc and module:
                    used.setdefault(a, set()).add(module)
    # a view's object in an overlay says so on its constant (`// 128 of them, in the title overlay`): its module's
    for k_, mod_ in re.findall(r'constexpr uint32_t (k\w+) = 0x[0-9a-fA-F]+; // [^\n]*\bin the (\w+) overlay', text):
        for a_ in re.findall(r'inline \w+ &(\w+)\(uint8_t \*ram[^)]*\) \{ return \*Ptr<\w+>\{ram, %s\b' % k_, text):
            used.setdefault(a_, set()).add(mod_)
    counts = {'field': 0, 'cast': 0, 'raw': 0}
    names = routine_names()
    RETURNS_AT.update({a: RETURNS[n_] for a, n_ in names.items() if n_ in RETURNS})
    changed = {}
    for fn in sorted(glob.glob(os.path.join(memview.SRC, '*.cpp'))):
        src = open(fn, encoding='utf-8').read()
        kconst = {k: int(v, 16) for k, v in re.findall(r'\b(k[A-Z]\w*) = (0x[0-9a-fA-F]+)\b', src)}
        lines = src.split('\n')
        starts = memview.routines(lines)
        for i, (k, m) in enumerate(starts):
            end = starts[i + 1][0] if i + 1 < len(starts) else len(lines)
            body = lines[k:end]
            typed0, pinned = {}, {}
            cls = m.group(3)[:int(m.group(2))] if m.group(2) else None
            if cls and memview.ALIAS.get(cls, cls) in types:
                typed0[4] = (memview.ALIAS.get(cls, cls), 0)
            for reg, c in memview.params(m.group(0)) or []:
                if memview.ALIAS.get(c, c) in types and reg not in typed0:
                    typed0[reg] = (memview.ALIAS.get(c, c), 0)
            # memview's pinned copies: an entry register copied into a saved register in the straight prefix,
            # written nowhere else
            writes = {}
            for j, line in enumerate(body):
                for w in memview.WRITE.finditer(line.split('//')[0]):
                    writes.setdefault(int(w.group(1)), []).append(j)
            for j, line in enumerate(body):
                code = line.split('//')[0]
                if 'goto ' in code or memview.LABEL.match(code) or ('return' in code and 'call.' not in code):
                    if not code.strip().startswith(('case ', 'switch')) and 'call.from' not in code:
                        break
                c = re.match(r'\s*r\[(\d+)\] = r\[(\d+)\];', code)
                if c and int(c.group(2)) in typed0 and int(c.group(1)) in memview.CALLEE_SAVED \
                        and writes.get(int(c.group(1))) == [j] and all(x > j for x in writes.get(int(c.group(2)), [])):
                    pinned[int(c.group(1))] = j  # the source still holds its entry value here
            mod = re.match(r'\s*DC_(OVERLAY_)?ROUTINE\(\s*(\w+)?', lines[k])
            module = 'main' if not mod.group(1) else mod.group(2)
            byuse = usetypes(body, names, kconst, types) if '--uses' in args else {}
            WHERE[0] = f'{os.path.basename(fn)}:{m.group(0)[:80]}'
            # a hand-written routine's `local(0x..)` (its lambda over `word(call, call.sp() + off)`) is that stack slot:
            # read as one, written back as it was (a line that also names a slot directly is left as it is)
            locals_ = set()
            if any(re.search(r'\blocal = \[&\]\(uint32_t off\) -> uint32_t & \{ return word\(call, call\.sp\(\) \+ off\); \}', b)
                   for b in body):
                for j, b in enumerate(body):
                    if re.search(r'\blocal\(0x[0-9a-f]+\)', b) and 'call.sp()' not in b:
                        body[j] = re.sub(r'\blocal\((0x[0-9a-f]+)\)', r'word(call, call.sp() + \1)', b)
                        locals_.add(j)
            flow(body, typed0, pinned, types, ptrs, objects, consts, counts, pointees, acc, module, used, byuse, inner)
            for j in locals_:
                body[j] = re.sub(r'\bword\(call, call\.sp\(\) \+ (0x[0-9a-f]+)\)', r'local(\1)', body[j])
            lines[k:end] = body
        new = nested('\n'.join(lines), types, pointees, counts)
        if new != src:
            if '"dc/decomp/records.h"' not in new:
                new, n = re.subn(r'(#include "dc/decomp/routine\.h"\n)', r'\1#include "dc/decomp/records.h"\n', new, count=1)
                assert n == 1, fn
            changed[fn] = new
    for fn, new in changed.items():
        if '--write' in args:
            open(fn, 'w', encoding='utf-8', newline='\n').write(new)
    if '--misses' in args:
        # the offsets of typed objects the code reaches where no member is named yet, the most reached first
        out = sorted(MISSES.items(), key=lambda kv: -sum(len(v) for v in kv[1].values()))
        with open(args[args.index('--misses') + 1], 'w', encoding='utf-8') as f:
            for (T, at), accs in out:
                where = sorted({w for v in accs.values() for w in v})
                f.write(f'{sum(len(v) for v in accs.values())}\t{T}\t0x{at:x}\t'
                        f'{",".join(f"{a}x{len(v)}" for a, v in accs.items())}\t{len(where)} routines\t{where[0]}\n')
    print(f'{len(changed)} files; {counts["field"]} accesses name a member, {counts["cast"]} cast, '
          f'{counts["raw"]} left as they were')


if __name__ == '__main__':
    main(sys.argv[1:])
