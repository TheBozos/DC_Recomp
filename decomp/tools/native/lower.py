"""A register-form routine lowered to a flow graph of typed expressions.

An expression is a tuple (op, type, ...). Types: i8..u64, b, f32 (a host float), q (128 bits); a float register's or a
float word's value is its bits, u32. Operations: ('k', t, v[, name]), ('loc', t, l), ('cv', t, e), ('sx'|'zx', t64, e),
arithmetic (op, t, a, b), comparisons ('cmp', 'b', op, a, b), ('?', t, c, a, b), ('mem', t, lvalue), PS2 floats
('f+' '-' '*' '/', 'u32', a, b), ('fcmp', 'b', op, a, b), ('i2f' 'f2i' 'fneg' 'fabs' 'fsqrt', ...), ('asf', 'f32', bits)
and ('bits', 'u32', f32), ('sp', 'u32', k): the frame's base + k. An lvalue: ('lv', type, base, path), the base ('world',),
('view', name, [args]), ('at', T, address), ('mb'|'el', T, f, address: DC_MEMBER, DC_ELEMENT), the path of ('.', f), ('[', e).
Locations: ('r', n) ('f', n) ('hi',) ('lo',) ('acc',) ('s', offset, type) and ('v', id).
"""
import re
from cparse import Parser, Unsupported, find_brace
from layout import INT, SIZE

M64 = (1 << 64) - 1
SIGNED = {'i8', 'i16', 'i32', 'i64'}
CMP = {'==', '!=', '<', '>', '<=', '>='}


def wrap(v, t):
    if t == 'b':
        return int(bool(v))
    n = SIZE[t] * 8
    v &= (1 << n) - 1
    return v - (1 << n) if t in SIGNED and v >> (n - 1) else v


def k(t, v, name=None):
    return ('k', t, wrap(v, t), name) if name else ('k', t, wrap(v, t))


def is_k(e, v=None):
    return e[0] == 'k' and (v is None or e[2] == v)


def conv(e, t):
    """e converted to type t as C++ does."""
    s = e[1]
    if s == t:
        return e
    if t == 'q' or s == 'q':
        if e[0] == 'k':
            return ('k', 'q', e[2] & M64) if t == 'q' else k(t, e[2])
        if t == 'q':
            return ('cv', 'q', e)
        return conv(('cv', 'u64', e), t)
    if e[0] == 'k':
        if s == 'f32' or t == 'f32':
            raise Unsupported('float constant conversion')
        return ('k', t, wrap(e[2], t)) + (e[3:] if wrap(e[2], t) == e[2] else ())
    if t == 'b':
        return ('cmp', 'b', '!=', e, k(s, 0))
    if s == 'f32' or t == 'f32':
        raise Unsupported(f'conversion {s} to {t}')
    if s == 'b':
        return ('cv', t, e)
    if SIZE[t] == 8:
        if SIZE[s] == 8:
            return (e[0], t) + e[2:] if e[0] in ('sx', 'zx') else ('cv', t, e[2] if e[0] == 'cv' and e[2][1] == t else e)
        return ('sx' if s in SIGNED else 'zx', t, e)
    if SIZE[s] == 8:  # truncated
        if e[0] in ('sx', 'zx'):
            return conv(e[2], t)
        if e[0] == 'cv' and e[2][1] != 'q':
            return conv(e[2], t)
        t32 = 'i32' if t in SIGNED else 'u32'
        if e[0] in ('+', '-', '*', '&', '|', '^'):
            return conv((e[0], t32, conv(e[2], t32), conv(e[3], t32)), t)
        if e[0] == '<<' and is_k(e[3]) and e[3][2] < 32:
            return conv(('<<', t32, conv(e[2], t32), e[3]), t)
        if e[0] == '?':
            return conv(('?', t32, e[2], conv(e[3], t32), conv(e[4], t32)), t)
        if e[0] == '~':
            return conv(('~', t32, conv(e[2], t32)), t)
        return ('cv', t, e)
    if e[0] == 'cv' and SIZE.get(e[2][1], 16) <= 4 and SIZE[s] == 4 and SIZE[t] == 4:
        i = e[2]
        if i[1] == t:
            return i
        if SIZE[i[1]] < 4 and (i[1] not in SIGNED or t in SIGNED):
            return ('cv', t, i)
    return ('cv', t, e)


def rank(t):
    return 'i32' if t in ('b', 'i8', 'u8', 'i16', 'u16', 'i32') else t


def common(a, b):
    a, b = rank(a), rank(b)
    if a == b:
        return a
    if 'f32' in (a, b):
        raise Unsupported('mixed host floats')
    for t in ('u64', 'i64', 'u32'):
        if t in (a, b):
            return t
    return 'i32'


def cdiv(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


FOLD = {'+': lambda a, b: a + b, '-': lambda a, b: a - b, '*': lambda a, b: a * b, '&': lambda a, b: a & b,
        '|': lambda a, b: a | b, '^': lambda a, b: a ^ b, '<<': lambda a, b: a << (b & 63), '>>': lambda a, b: a >> (b & 63),
        '/': cdiv, '%': lambda a, b: a - cdiv(a, b) * b}
FCMP = {'==': lambda a, b: a == b, '!=': lambda a, b: a != b, '<': lambda a, b: a < b, '>': lambda a, b: a > b,
        '<=': lambda a, b: a <= b, '>=': lambda a, b: a >= b}
NOT = {'==': '!=', '!=': '==', '<': '>=', '>': '<=', '<=': '>', '>=': '<'}


def arith(op, a, b):
    if a[0] == 'sp' or b[0] == 'sp':
        if op in '+-' and a[0] == 'sp' and is_k(b):
            return ('sp', 'u32', a[2] + (1 if op == '+' else -1) * wrap(b[2], 'i32'))
        if op == '+' and is_k(a):
            return ('sp', 'u32', b[2] + wrap(a[2], 'i32'))
    if op in ('<<', '>>'):
        t = rank(a[1])
        a = conv(a, t)
        if is_k(b, 0):
            return a
    else:
        t = common(a[1], b[1])
        a, b = conv(a, t), conv(b, t)
    if a[0] == 'k' and b[0] == 'k' and not (op in '/%' and b[2] == 0):
        return k(t, FOLD[op](a[2], b[2]))
    if is_k(b, 0) and op in ('+', '-', '|', '^'):
        return a
    if is_k(a, 0) and op in ('+', '|', '^'):
        return b
    if op == '+' and a[0] == 'k':
        a, b = b, a
    if op in ('+', '-') and b[0] == 'k' and a[0] in ('+', '-') and a[3][0] == 'k':  # (x + a) + b
        v = (a[3][2] if a[0] == '+' else -a[3][2]) + (b[2] if op == '+' else -b[2])
        v = wrap(v, 'i64' if SIZE[t] == 8 else 'i32')
        return arith('+' if v >= 0 else '-', a[2], k(t, abs(v)))
    if op in ('+', '-') and b[0] == 'k' and SIZE[t] == 4 and wrap(b[2], 'i32') < 0 and wrap(b[2], 'i32') != -(1 << 31):
        return ('-' if op == '+' else '+', t, a, k(t, -wrap(b[2], 'i32')))
    return (op, t, a, b)


def compare(op, a, b):
    t = common(a[1], b[1]) if 'f32' not in (a[1], b[1]) else 'f32'
    if t == 'f32':
        return ('fcmp', 'b', op, bits(a), bits(b))
    a, b = conv(a, t), conv(b, t)
    if a[0] == 'k' and b[0] == 'k':
        return k('b', FCMP[op](a[2], b[2]))
    if a[0] == 'k':
        a, b, op = b, a, {'<': '>', '>': '<', '<=': '>=', '>=': '<='}.get(op, op)
    if b[0] == 'k' and op in ('==', '!='):
        x = a
        while x[0] in ('cv', 'sx', 'zx') and x[1] != 'b':
            x = x[2]
        if x[1] == 'b' and b[2] in (0, 1):  # (c ? 1 : 0) != 0
            return x if (b[2] == 1) == (op == '==') else negate(x)
        if x[0] == '?' and x[3][0] == 'k' and x[4][0] == 'k':
            p, q = FCMP[op](wrap(x[3][2], t), b[2]), FCMP[op](wrap(x[4][2], t), b[2])
            return k('b', p) if p == q else x[2] if p else negate(x[2])
    return ('cmp', 'b', op, a, b)


def negate(e):
    if e[0] == 'cmp':
        return ('cmp', 'b', NOT[e[2]], e[3], e[4])
    if e[0] == 'k':
        return k('b', not e[2])
    if e[0] == '!':
        return e[2]
    if e[0] in ('&&', '||'):
        return ('||' if e[0] == '&&' else '&&', 'b', negate(e[2]), negate(e[3]))
    if e[0] == 'fcmp' and e[2] in ('==', '!='):
        return ('fcmp', 'b', NOT[e[2]], e[3], e[4])
    if e[0] == 'fcmp':  # (no NaN on the PS2: the order is total)
        return ('fcmp', 'b', NOT[e[2]], e[3], e[4])
    return ('!', 'b', e)


def bits(e):
    if e[1] != 'f32':
        raise Unsupported('float bits of ' + e[1])
    if e[0] == 'asf':
        return e[2]
    if e[0] == 'mem':
        return ('mem', 'u32', ('lv', 'u32') + e[2][2:]) if False else ('bits', 'u32', e)
    return ('bits', 'u32', e)


def asf(e):
    if e[1] == 'f32':
        return e
    e = conv(e, 'u32')
    return e[2] if e[0] == 'bits' else ('asf', 'f32', e)


def fk(v):
    import struct
    return ('k', 'u32', struct.unpack('<I', struct.pack('<f', v))[0])


class Block:
    def __init__(self, n):
        self.n, self.s, self.t = n, [], None  # statements, terminator

    def succ(self):
        t = self.t
        return [t[1]] if t[0] == 'goto' else [t[2], t[3]] if t[0] == 'if' else list(dict.fromkeys([x for _, x in t[2]] + [t[3]])) \
            if t[0] == 'switch' else []


class NonConst(Unsupported):
    pass


FROM = ('.', ('id', 'call'), 'from')


def prune(s):
    """A statement (or a list) without the ways into a routine at a return address: it is entered at its head only."""
    if isinstance(s, list):
        return [y for y in (prune(x) for x in s) if y is not None]
    if s[0] == '{}':
        b = prune(s[1])
        return (s[0], b) + s[2:] if b or not s[1] else None
    if s[0] == 'if':
        c = false(s[1])
        yes, no = prune(s[2]), prune(s[3]) if s[3] else None
        if c is False:
            return no
        return ('if', s[1], yes or ('{}', []), no) + s[4:]
    if s[0] == 'for' and s[1:2] and not (s[1] and s[1][0] == 'range'):
        b = prune(s[4])
        return s[:4] + (b,) + s[5:] if b is not None else None
    if s[0] in ('while', 'do', 'switch'):
        return tuple(prune(x) or ('{}', []) if isinstance(x, tuple) and x and x[0] in ('{}', 'if', 'for', 'while', 'do', 'switch') else x for x in s)
    return s


def false(c):
    """False for a condition that asks for a return address, else None."""
    if c[0] == 'b' and c[1] == '==' and FROM in (c[2], c[3]):
        return False
    if c[0] == 'b' and c[1] == '&&' and (false(c[2]) is False or false(c[3]) is False):
        return False
    if c[0] == 'b' and c[1] == '||' and false(c[2]) is False and false(c[3]) is False:
        return False
    return None


def idioms(s):
    """The few ways of writing the sources have that the parser is spared."""
    R = r'(?:call\.ctx->)?r\[(\w+)\]\.uw\[i\]'
    s = re.sub(r'for \(uint32_t i = 0; i < 4; \+\+i\)\s*' + R + r' = word\(call, ([^;]*?) \+ i \* 4\);', r'load128(call, \1, \2);', s)
    s = re.sub(r'for \(uint32_t i = 0; i < 4; \+\+i\)\s*word\(call, ([^;]*?) \+ i \* 4\) = ' + R + ';', r'store128(call, \1, \2);', s)
    s = s.replace('[[fallthrough]];', '')
    s = re.sub(r'using bozo::vu0::bc;', '', s)
    s = s.replace('sites = kScreen3, ', '')  # (return addresses)
    s = re.sub(r'using ps2::\w+(?:, ps2::\w+)*;', '', s)
    s = re.sub(r'\bnB\(call, ([\w().]+)\)', r'\1', s)
    s = re.sub(r'bozo::fcompare\(call\.ctx, ([^;]*)\);(\s*)([^;{}]*)bozo::fcond\(call\.ctx\)', r'\2\3\1', s)
    # two arrays in one declaration
    return re.sub(r'(static constexpr \w+ )(\w+\[\w*\] = \{[^{}]*\}), (\w+\[\w*\] = \{[^{}]*\});', r'\1\2; \1\3;', s)


def helpers(text, types):
    """The file's own functions (not routines), for inlining: name -> (parameters, body text)."""
    out = {}
    for m in re.finditer(r'^( {4,8})((?:(?:inline|constexpr|static)\s+)*)((?:const )?[A-Za-z_][\w:<>]*(?: ?[&*])?) ?(\w+)\(((?:[^()]|\(&\s*\w+\))*(?:\{\}[^()]*)?)\)\s*(?:const\s*)?\{', text, re.M):
        if m[3] in ('return', 'else', 'if', 'switch', 'namespace', 'struct') or m[4] in ('if', 'for', 'switch', 'while') or m[4].startswith('DC_'):
            continue
        try:
            e = find_brace(text, m.end() - 1)
        except Unsupported:
            continue
        ps = []
        for p in split(m[5]):
            p = re.sub(r'\[\[\w+\]\]', '', p).strip()
            if p:
                q = re.match(r'(?:const\s+)?\w+\s+(\w+)::\*\s*(\w+)()$', p)
                if q:
                    ps.append(('mptr', q[2], None))
                    continue
                q = re.match(r'(?:const\s+)?([\w:<>]+)\s*\(&\s*(\w+)\)\[\w*\]()$', p) or re.match(r'(?:const\s+)?std::initializer_list<([\w:]+)>\s*&?\s*(\w+)()$', p)
                if q:
                    ps.append((q[1] + '[]', q[2], None))
                    continue
                q = re.match(r'(?:const\s+)?([\w:<>]+(?:\s*[&*])*)\s*(\w+)?(?:\s*=\s*(.*))?$', p)
                ps.append((q[1].replace(' ', ''), q[2] or '_', q[3]) if q else None)
        out[m[4]] = (m[3].replace('const ', '').replace(' ', ''), ps, idioms(text[m.end():e - 1]))
    # the constant tables a helper is given: {type: [(field, default)]}, {name: (type, text)}
    out['#structs'] = st = {}
    bare = re.sub(r'//[^\n]*', '', text)
    for m in re.finditer(r'^ {4,}struct (\w+)\s*\{([^{}()]*)\};', bare, re.M):
        fs = []
        for d in m[2].split(';'):
            q = re.match(r'(?:const\s+)?(?:unsigned\s+)?[\w:<>]+(?:\s+\w+::)?\s*\*?\s*(\w+(?:\s*=[^,]*)?(?:\s*,\s*\w+(?:\s*=[^,]*)?)*)$', d.strip())
            if not d.strip():
                continue
            if not q:
                fs = None
                break
            for n in q[1].split(','):
                n, _, v = n.partition('=')
                fs.append((n.strip(), v.strip() or None))
        if fs:
            st[m[1]] = fs
    out['#consts'] = cs = {}
    for m in re.finditer(r'constexpr (\w+) (\w+)\s*=?\s*\{([^;]*)\};', bare):
        if m[1] in st:
            cs[m[2]] = (m[1], m[3])
    out['#arrays'] = {m[2]: (m[1], m[3]) for m in re.finditer(r'constexpr ([\w:]+) (\w+)\[\w*\](?:\[\d+\])?\s*=?\s*\{([^;]*)\};', bare)}
    out['#counts'] = {m[1]: m[2] for m in re.finditer(r'constexpr \w+ (\w+) = (sizeof[^;]*);', bare)}
    return out


def split(s):
    out, d, cur = [], 0, ''
    for c in s:
        d += {'(': 1, '<': 1, '{': 1, ')': -1, '>': -1, '}': -1}.get(c, 0)
        if c == ',' and d == 0:
            out.append(cur)
            cur = ''
        else:
            cur += c
    return out + [cur]


class Lower:
    last = None

    def __init__(self, types, consts, funcs, image, module):
        self.T, self.consts, self.funcs, self.image, self.module = types, consts, funcs, image, module
        self.blocks, self.cur = [], None
        self.env = [{}]
        self.labels, self.nv = {}, 0
        self.frame, self.spd = 0, None
        self.frames = set()
        self.vtype = {}
        self.inlining = []
        self.notes = None
        self.sw, self.brk, self.cont = [], [], []
        self.waits = False
        self.quiet = False

    # -- the graph
    def block(self):
        b = Block(len(self.blocks))
        self.blocks.append(b)
        return b

    def go(self, b):
        if self.cur is not None and self.cur.t is None:
            self.cur.t = ('goto', b.n)
        self.cur = b

    def end(self, t):
        if self.cur.t is None:
            self.cur.t = t
        self.cur = self.block()

    def label(self, name):
        key = (len(self.inlining) and self.inlining[-1][0], name)
        if key not in self.labels:
            self.labels[key] = self.block()
        return self.labels[key]

    def put(self, *s):
        self.cur.s.append(s)

    def fresh(self, t):
        self.nv += 1
        self.vtype[self.nv] = t
        return ('v', self.nv)

    def look(self, name):
        for d in reversed(self.env):
            if name in d:
                return d[name]
        return None

    # -- lvalues: ('loc', l, part, type) or ('lv', ...)
    def reg(self, a):
        """r[n], f[n] of an AST index, or None."""
        if a[0] != '[]':
            return None
        b = a[1]
        if b[0] == 'id':
            v = self.look(b[1])
            if v and v[0] == 'regs':
                n = self.ev(a[2])
                if n[0] != 'k':
                    raise NonConst('register index')
                return (v[1], n[2])
            return None
        if b[0] == '.' and b[2] in ('r', 'fu', 'f') and b[1] == ('.', ('id', 'call'), 'ctx'):
            n = self.ev(a[2])
            if n[0] != 'k':
                raise NonConst('register index')
            return ({'r': 'r', 'fu': 'f', 'f': 'fh'}[b[2]], n[2])
        return None

    def table(self, T, args):
        """A constant struct written out, by its fields."""
        fs = self.funcs['#structs'][T]
        if len(args) > len(fs):
            raise Unsupported('fields of ' + T)
        return ('table', 'table', {n: self.ev(args[i]) if i < len(args) else self.ev(Parser(v).expr()) if v else k('i32', 0)
                                   for i, (n, v) in enumerate(fs)})

    def constant(self, a):
        """The table, or the field of one, that a names, or None."""
        if a[0] == 'id':
            v = self.look(a[1])
            if v:
                return v[1] if v[0] == 'const' and v[1][0] == 'table' else None
            if a[1] in self.funcs['#consts']:
                T, text = self.funcs['#consts'][a[1]]
                return self.table(T, Parser(text + '}').args('}'))
        if a[0] == '.':
            v = self.constant(a[1])
            if v and v[0] == 'table':
                return v[2].get(a[2])
        return None

    def array(self, a):
        """The constant array a names: (its name, items, their type), or None."""
        if a[0] != 'id':
            return None
        v = self.look(a[1])
        if v:
            return (v[3] if len(v) > 3 else a[1],) + v[1:3] if v[0] == 'array' else None
        if a[1] in self.funcs['#arrays']:
            T, text = self.funcs['#arrays'][a[1]]
            return a[1], Parser(text + '}').args('}'), T
        return None

    def indexed(self, a):
        """An element of a constant array (or a field of one): its value, or the array with an index only known as it
        runs, ('tab', type, 'name|C++ type|what each holds|how', the indices)."""
        path = []
        while True:
            if a[0] == 'id' and self.look(a[1]) and self.look(a[1])[0] == 'alias':
                a = self.look(a[1])[1]
            elif a[0] in ('.', '[]'):
                path.insert(0, a[2])
                a = a[1]
            else:
                break
        t = self.array(a)
        if not t or not path or isinstance(path[0], str) or len(path) > 2:
            return None
        name, items, T = t
        i = self.ev(path[0])
        S = self.funcs['#structs'].get(T)

        def item(x):
            if len(path) == 1:
                if x[0] == '{}':
                    raise Unsupported('use of ' + name)
                return self.ev(x)
            if isinstance(path[1], str):
                if not S or x[0] != '{}':
                    raise Unsupported('use of ' + name)
                return self.table(T, x[2])[2][path[1]]
            j = self.ev(path[1])
            if j[0] != 'k' or x[0] != '{}':
                raise Unsupported('use of ' + name)
            return self.ev(x[2][j[2]]) if j[2] < len(x[2]) else k('i32', 0)
        if i[0] == 'k':
            return item(items[i[2]])
        vs = [item(x) for x in items]
        ty = INT.get(T) if not S else None
        if ty is None:
            ty = 'i32' if all(v[0] == 'k' and v[1] == 'i32' for v in vs) else 'u32'
        if any(v[0] != 'k' for v in vs) or ty not in ('i32', 'u32', 'i8', 'u8', 'i16', 'u16'):
            raise Unsupported('use of ' + name)
        vs = [conv(v, ty) for v in vs]
        n = name + (path[1][:1].upper() + path[1][1:] if len(path) == 2 and isinstance(path[1], str) else str(self.ev(path[1])[2]) if len(path) == 2 else '')
        return ('tab', ty, n + '|' + ty + '|' + ', '.join(str(v[2]) if -10 < v[2] < 256 else hex(v[2]) for v in vs), conv(i, 'i32'))

    def lval(self, a):
        op = a[0]
        if op == '?':
            c = self.ev(a[1])
            if c[0] != 'k':
                raise Unsupported('conditional lvalue')
            return self.lval(a[2] if c[2] else a[3])
        if op == 'u' and a[1] == '*' and a[2][0] == 'id' and (self.look(a[2][1]) or ('',))[0] == 'at':
            return self.look(a[2][1])[1]
        if op == '.*':
            m = self.ev(a[2])
            if m[0] == 'k' and not m[2]:  # (none: in a branch never taken)
                m = ('mptr', 'mptr', 'shopItemFlags')
            if m[0] != 'mptr':
                raise Unsupported('member pointer')
            b = self.lval(a[1])
            t = self.T.member(b[1], m[2])
            if b[0] != 'lv' or not t:
                raise Unsupported('member pointer')
            return ('lv', t[0] if not t[1] else ('arr', t[0], tuple(t[1])), b[2], b[3] + (('.', m[2]),))
        if op == 'call' and a[1][0] == '.' and a[1][2] == 'get' and not a[2]:
            return self.lval(a[1][1])
        if op == 'id':
            v = self.look(a[1])
            if v is None:
                raise Unsupported('name ' + a[1])
            if v[0] == 'var':
                return ('loc', v[1], None, self.vtype[v[1][1]])
            if v[0] == 'ref':
                return v[1]
            if v[0] == 'fvar':
                return ('loc', v[1], 'fv', 'f32')
            raise Unsupported('use of ' + a[1])
        if op == '.':
            if a[1] == ('.', ('id', 'call'), 'ctx'):
                if a[2] in ('hi', 'lo', 'hi1', 'lo1'):
                    return ('loc', (a[2][:2],) if a[2][-1] != '1' else (a[2],), None, 'u64')
                if a[2] in ('pc', 'fcr31'):  # (the sticky flags nobody reads; (a division by zero's break says where it is)
                    return ('loc', ('pc',), None, 'u32')
                if a[2] == 'facc':
                    return ('loc', ('acc',), None, 'u32')
                raise Unsupported('ctx->' + a[2])
            r = self.reg(a[1])
            if r:
                raise Unsupported('register part')
            b = self.lval(a[1])
            if b[0] != 'lv':
                raise Unsupported('member of a local')
            T = b[1]
            m = self.T.member(T, a[2])
            if not m and b[2][0] == 'at' and not b[3] and self.T.member('decomp::' + T, a[2]):  # the record's, by the name both have
                T = 'decomp::' + T
                b, m = ('lv', T, ('at', T) + b[2][2:], b[3]), self.T.member(T, a[2])
            if not m:
                raise Unsupported(f'member {T}.{a[2]}')
            t = m[0] if not m[1] else ('arr', m[0], tuple(m[1]))
            return ('lv', t, b[2], b[3] + (('.', a[2]),))
        if op == '[]':
            r = self.reg(a)
            if r:
                if r[0] == 'r':
                    return ('loc', ('r', r[1]), 'q', 'q')
                return ('loc', ('f', r[1]), 'fh' if r[0] == 'fh' else None, 'f32' if r[0] == 'fh' else 'u32')
            if a[1][0] == '.':
                r = self.reg(a[1][1])
                if r and r[0] == 'r':
                    i = self.ev(a[2])
                    if i[0] != 'k':
                        raise NonConst('register part')
                    t = {'ud': 'u64', 'sd': 'i64', 'uw': 'u32', 'sw': 'i32'}.get(a[1][2])
                    if t == 'u64' and i[2] == 1:  # (v0 cleared whole)
                        return ('loc', ('r', r[1]), 'ud1', 'u64')
                    if t in ('u32', 'i32') and 0 < i[2] < 4 and a[1][2] in ('uw', 'sw'):
                        return ('part', r[1], i[2], t)
                    if not t or i[2] != 0:
                        raise Unsupported('register part ' + a[1][2] + str(i[2]))
                    return ('loc', ('r', r[1]), t, t)
            b = self.lval(a[1])
            if b[0] == 'lv' and isinstance(b[1], tuple):
                _, t, dims = b[1]
                t2 = t if len(dims) == 1 else ('arr', t, dims[1:])
                return ('lv', t2, b[2], b[3] + (('[', self.ev(a[2])),))
            if b[0] == 'lv' and b[1] in ('Vec4', 'FVector'):
                i = self.ev(a[2])
                if i[0] == 'k' and b[1] == 'Vec4':
                    return ('lv', 'f32', b[2], b[3] + (('.', 'xyzw'[i[2]]),))
            raise Unsupported('index')
        if op == 'u' and a[1] == '*':
            i = a[2]
            if i[0] == '{}' and i[1]:
                m = re.match(r'(?:decomp::)?(?:Ptr|Pointer)<(.*)>$', i[1])
                if m:
                    T = INT.get(m[1], m[1])
                    return self.at(T, conv(self.ev(i[2][1]), 'u32'))
            if i[0] == 'call' and i[1] == ('id', 'at') and len(i[2]) == 3:
                n = self.ev(i[2][2])[2]
                return self.at({1: 'u8', 2: 'u16', 4: 'u32', 8: 'u64', 16: 'q'}[n], conv(self.ev(i[2][1]), 'u32'))
            if i[0] == 'call' and i[1][0] == '.' and i[1][2][0] == 'ptr':
                return self.lval(i)
            if i[0] == 'id' and self.look(i[1]) and self.look(i[1])[0] == 'ref' and len(self.look(i[1])) > 2:
                return self.look(i[1])[1]
            raise Unsupported('dereference')
        if op == '{}' and a[1] and re.match(r'(?:decomp::)?Ptr<', a[1]):  # Ptr<T>{...}->
            return self.lval(('u', '*', a))
        if op == 'call' and a[1][0] == '.' and a[1][1] == ('id', 'call') and a[1][2][0] == 'ptr':
            T = a[1][2][1]
            return self.at(INT.get(T, T), self.call(('.', ('id', 'call'), 'arg'), a[2]))
        if op == 'call' and a[1][0] == 'id':
            f, args = a[1][1], a[2]
            if f == 'world':
                return ('lv', 'World', ('world',), ())
            if f in self.T.views and self.look(f) is None:
                T, idx = self.T.views[f]
                T = self.rec(T)
                return ('lv', T, ('view', f, tuple(self.ev(x) for x in args[1:])), ())
            if f in ('DC_FIELD', 'DC_MEMBER', 'DC_ELEMENT'):
                T, addr = self.rec(args[0][1]), conv(self.ev(args[3]), 'u32')
                path, x = [], args[1]
                while x[0] != 'id':
                    path.append(('.', x[2]) if x[0] == '.' else ('[', self.ev(x[2])))
                    x = x[1]
                path = [('.', x[1])] + path[::-1]
                t = T
                for p in path:
                    if p[0] == '.':
                        m = self.T.member(t, p[1])
                        if not m:
                            raise Unsupported(f'member {t}.{p[1]}')
                        t = m[0] if not m[1] else ('arr', m[0], tuple(m[1]))
                    else:
                        t = t[1] if len(t[2]) == 1 else ('arr', t[1], t[2][1:])
                if f == 'DC_FIELD':
                    if addr[0] == 'sp' and (T, path[0][1]) in self.T.offsets and len(path) == 1:
                        self.frames.add((T, addr[2]))
                    return ('lv', t, ('at', T, addr), tuple(path))
                if f == 'DC_ELEMENT':
                    t = t[1] if len(t[2]) == 1 else ('arr', t[1], t[2][1:])
                return ('lv', t, ('mb' if f == 'DC_MEMBER' else 'el', T, tuple(path), addr), ())
            h = self.look(f) or self.funcs.get(f)
            if h:
                v = self.inline(f, h, args, True)
                if v and v[0] in ('lv', 'loc') and len(v) == 4 and v[0] == 'lv':
                    return v
                raise Unsupported('reference from ' + f)
        if op == '?':
            raise Unsupported('conditional lvalue')
        raise Unsupported('lvalue ' + op)

    def rec(self, T):
        return 'decomp::' + T if 'decomp::' + T in self.T.structs else T

    def at(self, T, addr):
        return ('lv', T, ('at', T, addr), ())

    def load(self, l):
        if l[0] == 'loc':
            _, loc, part, t = l
            if loc[0] == 'pc':
                return k('u32', 0)
            if part == 'ud1':
                raise Unsupported('high half read')
            if part == 'q':
                return self.zero(loc, 'q')
            if part in ('fh', 'fv'):
                return asf(('loc', 'u32', loc))
            if part:
                return conv(self.zero(loc, 'u64'), t)
            return ('loc', t, loc)
        t = l[1]
        if t not in SIZE:
            raise Unsupported('value of a ' + str(t))
        if t == 'f32':
            return ('asf', 'f32', ('mem', 'u32', ('lv', 'f32') + l[2:]))
        return ('mem', t, l)

    def zero(self, loc, t):
        if loc == ('r', 0):
            return k(t, 0) if t != 'q' else ('k', 'q', 0)
        if loc == ('r', 29):
            if self.spd is None:  # a leaf's: the caller's frame, or below it
                if self.frame:
                    raise Unsupported('sp')
                self.spd = 0
            return conv(('sp', 'u32', self.spd), 'i32') if False else ('sx', 'u64', ('sp', 'u32', self.spd))
        if loc == ('r', 28):
            return k('u64', self.image.gp)
        return ('loc', 'q' if t == 'q' else 'u64', loc)

    def store(self, l, e):
        if l[0] == 'loc':
            _, loc, part, t = l
            if loc[0] == 'pc' or part == 'ud1':
                return
            if loc[0] == 'r':
                if loc[1] in (28, 29):
                    if loc[1] == 29:
                        raise Unsupported('sp written')
                    return
                if part == 'q':
                    self.put('set', loc, e if e[1] == 'q' else conv(e, 'q'))
                elif part == 'ud' or t in ('u64', 'i64'):
                    self.put('set', loc, conv(e, 'u64'))
                else:
                    raise Unsupported('half register written')
            elif part in ('fh', 'fv'):
                self.put('set', loc, bits(e))
            elif loc[0] == 'f' or t == 'u32' and loc[0] == 'acc':
                self.put('set', loc, conv(e, 'u32'))
            else:
                self.put('set', loc, e if t == e[1] else conv(e, t))
            return
        t = l[1]
        if t not in SIZE:
            raise Unsupported('store of a ' + str(t))
        if t == 'f32':
            if e[1] == 'i32' and e[0] == 'k' and e[2] == 0:
                e = asf(k('u32', 0))
            self.put('store', ('lv', 'f32') + l[2:], bits(e))
        else:
            self.put('store', l, conv(e, t))

    # -- expressions
    def ev(self, a):
        op = a[0]
        if op in ('id', '.'):
            v = self.constant(a)
            if v:
                return v
        if op in ('.', '[]'):
            v = self.indexed(a)
            if v:
                return v
        if op == 'id' and self.look(a[1]) is None and a[1] in self.funcs['#counts']:
            return self.ev(Parser(self.funcs['#counts'][a[1]]).expr())
        if op == 'b' and a[1] == '/' and a[2][0] == 'call' and a[2][1] == ('id', 'sizeof') and self.array(a[2][2][0]):
            return k('i32', len(self.array(a[2][2][0])[1]))
        if op == '.*':
            return self.load(self.lval(a))
        if op == '{}' and a[1] in self.funcs['#structs']:
            return self.table(a[1], a[2])
        if op == 'u' and a[1] == '&' and a[2][0] == 'id' and '::' in a[2][1]:
            T, _, f = a[2][1].rpartition('::')
            T = T if self.T.structs.get(T) else 'decomp::' + T
            if self.T.member(T, f):
                return ('mptr', 'mptr', f)
        if op == 'n':
            t, v = a[2].lower(), a[1]
            ty = 'u64' if 'u' in t and 'l' in t or v >= 1 << 63 else 'i64' if 'l' in t else 'u32' if 'u' in t and v < 1 << 32 else \
                'i32' if v < 1 << 31 else 'u32' if t.startswith('0x') and v < 1 << 32 else 'i64'
            return k(ty, v)
        if op == 'fl':
            return asf(fk(a[1]))
        if op == 's':
            return ('str', 'str', a[1])
        if op == 'id':
            n = a[1]
            if n in ('true', 'false'):
                return k('b', n == 'true')
            if n == 'nullptr':
                return k('i32', 0)
            v = self.look(n)
            if v:
                if v[0] == 'const':
                    return v[1]
                return self.load(self.lval(a))
            if n.endswith('ps2f::kFlagDivZeroSeen'):
                return k('u32', 0)
            v = None
            for q in ('::'.join(n.split('::')[-2:]), n.split('::')[-1]):
                for c in (self.consts, self.T.consts):
                    if v is None:
                        v = c.get(q)
            if v is None:
                raise Unsupported('name ' + n)
            return k('i32' if -(1 << 31) <= v < 1 << 31 else 'u32' if v < 1 << 32 else 'i64', v, n if not self.look(n) else None)
        if op == 'cast':
            t = INT.get(a[1])
            if a[1] == 'void':
                self.ev(a[2])
                return k('i32', 0)
            if not t:
                raise Unsupported('cast to ' + a[1])
            e = self.ev(a[2])
            if t == 'f32' and e[1] != 'f32':
                raise Unsupported('host float conversion')
            if e[1] == 'f32' and t != 'f32':
                raise Unsupported('host float conversion')
            return e if t == e[1] else conv(e, t)
        if op == '{}':
            if a[1] is None:
                return ('k', 'q', 0)
            raise Unsupported('object ' + str(a[1]))
        if op in ('.', '[]'):
            if op == '.' and a[1] == ('id', 'call') and a[2] == 'from':
                return k('u32', 0)
            return self.load(self.lval(a))
        if op == 'u':
            if a[1] == '*':
                return self.load(self.lval(a))
            if a[1] in ('++', '--'):
                l = self.lval(a[2])
                self.store(l, arith(a[1][0], self.load(l), k('i32', 1)))
                return self.load(l)
            if a[1] == '&':
                r = self.reg(a[2])
                if r:
                    return ('regptr', 'ptr', r)
                if a[2][0] == 'id' and 'aves' in a[2][1]:
                    return ('str', 'str', '')
                raise Unsupported('address')
            e = self.ev(a[2])
            if a[1] == '!':
                return negate(conv(e, 'b'))
            if a[1] == '-':
                if e[1] == 'f32':
                    return asf(('fneg', 'u32', bits(e)))
                return arith('-', k(rank(e[1]), 0), e)
            if a[1] == '~':
                e = conv(e, rank(e[1]))
                return k(e[1], ~e[2]) if e[0] == 'k' else ('~', e[1], e)
            return e
        if op == 'post':
            l = self.lval(a[2])
            v = self.fresh(self.load(l)[1])
            self.put('set', v, self.load(l))
            self.store(l, arith(a[1][0], self.load(l), k('i32', 1)))
            return ('loc', self.vtype[v[1]], v)
        if op == 'b':
            o = a[1]
            if o in ('&&', '||'):
                x = conv(self.ev(a[2]), 'b')
                if x[0] == 'k':
                    return conv(self.ev(a[3]), 'b') if bool(x[2]) == (o == '&&') else x
                n = len(self.cur.s), self.cur
                y = conv(self.ev(a[3]), 'b')
                if (len(self.cur.s), self.cur) != n:  # what the second does belongs to it alone
                    head = n[1]
                    del head.s[n[0]:]
                    v, more, out = self.fresh('b'), self.block(), self.block()
                    head.s.append(('set', v, x))
                    head.t = ('if', x, more.n, out.n) if o == '&&' else ('if', x, out.n, more.n)
                    self.cur = more
                    self.put('set', v, conv(self.ev(a[3]), 'b'))
                    self.go(out)
                    return ('loc', 'b', v)
                return (o, 'b', x, y) if y[0] != 'k' else (x if bool(y[2]) == (o == '&&') else y)
            x, y = self.ev(a[2]), self.ev(a[3])
            if o in CMP:
                return compare(o, x, y)
            if x[1] == 'f32' or y[1] == 'f32':
                raise Unsupported('host float arithmetic')
            return arith(o, x, y)
        if op == '?':
            c = conv(self.ev(a[1]), 'b')
            if c[0] == 'k':
                return self.ev(a[2] if c[2] else a[3])
            n, head = len(self.cur.s), self.cur
            x, y = self.ev(a[2]), self.ev(a[3])
            if (len(self.cur.s), self.cur) != (n, head):  # what either side does belongs to it alone
                del head.s[n:]
                yes, no, out = self.block(), self.block(), self.block()
                head.t = ('if', c, yes.n, no.n)
                ends = []
                for b, e in ((yes, a[2]), (no, a[3])):
                    self.cur = b
                    v = self.ev(e)
                    ends.append((self.cur, v))
                    self.cur.t = ('goto', out.n)
                t = ends[0][1][1] if ends[0][1][1] == ends[1][1][1] else common(ends[0][1][1], ends[1][1][1])
                v = self.fresh('u32' if t == 'f32' else t)
                for b, e in ends:
                    b.s.append(('set', v, bits(e) if t == 'f32' else e if e[1] == t else conv(e, t)))
                self.cur = out
                return asf(('loc', 'u32', v)) if t == 'f32' else ('loc', t, v)
            t = 'f32' if x[1] == y[1] == 'f32' else common(x[1], y[1])
            if t == 'f32':
                return asf(('?', 'u32', c, bits(x), bits(y)))
            return ('?', t, c, conv(x, t), conv(y, t))
        if op in ('[]', '.') and self.vector(a):
            text, es = self.vtext(a)
            return ('vu', 'u32', text) + tuple(es)
        if op == '=':
            if self.vector(a[2]):
                if a[1] != '=':
                    raise Unsupported('a vector register changed')
                (l, x), (e, y) = self.vtext(a[2]), self.vtext(a[3])
                self.put('do', f'{l} = {e};', tuple(x + y))
                return k('b', 0)
            if a[2][0] == 'call' and a[2][1] in (('id', 'world'),):
                raise Unsupported('world assigned')
            e = self.ev(a[3])
            if a[1] != '=':
                l = self.lval(a[2])
                e = arith(a[1][:-1], self.load(l), e)
            else:
                l = self.lval(a[2])
            self.store(l, e)
            return e if e[0] == 'k' else self.load(l) if l[0] == 'lv' or l[2] != 'q' else e
        if op == ',':
            for x in a[1]:
                e = self.ev(x)
            return e
        if op == 'call':
            return self.call(a[1], a[2])
        if op == 'lambda':
            return ('fn', 'fn', a)
        raise Unsupported('expression ' + op)

    def vector(self, a):
        """An expression of the vector unit's registers."""
        while a[0] in ('[]', '.'):
            if a[0] == '.' and a[2].startswith('vu0_') and a[1] in (('id', 'ctx'), ('.', ('id', 'call'), 'ctx')):
                return True
            a = a[1]
        if a[0] != 'id':
            return False
        v = self.look(a[1])
        return bool(v) and v[0] == 'vu'

    def vtext(self, a):
        """(its text, the values it holds) of an operation or operand of the vector unit's."""
        if a in (('id', 'ctx'), ('.', ('id', 'call'), 'ctx')):
            return 'ctx', []
        if a == ('.', ('id', 'call'), 'rt'):
            return 'g_machine.rt', []
        if a[0] == 'id':
            v = self.look(a[1])
            if v and v[0] == 'vu':
                return v[1], []
        if a[0] == '[]' and self.vector(a):
            t, es = self.vtext(a[1])
            i = self.ev(a[2])
            if i[0] == 'k':
                return f'{t}[{i[2]}]', es
            return f'{t}[{{}}]', es + [conv(i, 'i32')]
        if a[0] == '.' and self.vector(a):
            t, es = self.vtext(a[1])
            return f'{t}.{a[2]}'.replace('ctx.', 'ctx->'), es
        if a[0] == 'call' and a[1][0] == 'id' and (a[1][1].startswith('bozo::vu0::') or a[1][1] == 'bc'):
            ts, es = [], []
            for x in a[2]:
                t, e = self.vtext(x)
                ts.append(t)
                es += e
            return f"vu0::{a[1][1].split('::')[-1]}({', '.join(ts)})", es
        e = self.ev(a)
        if e[0] == 'k':
            return str(e[2]), []
        return '{}', [conv(e, 'u32')]

    def target(self, a):
        e = conv(self.ev(a), 'u32')
        return e

    # The calls the port's hooks know by their return address (runtime/dc_caller.h): what they are told of the caller.
    ASKED = {0x1dae9c: [17], 0x1db390: [22], 0x1dc484: [21, 19]}
    ASKED |= dict.fromkeys([0x2403fc, 0x24044c, 0x1db0348, 0x1dbb0e0, 0x1c2708, 0x1db829c, 0x16a9c0, 0x1db159c, 0x1db39f4, 0x1db3ea0,
                            0x1db5c10, 0x1db8a1c, 0x1db913c, 0x1db91fc, 0x1f6598, 0x1f6640, 0x1db9bc4, 0x1dae1f4, 0x1db4ca0,
                            # the HUD's pieces that go to the picture's sides, by their place in it
                            0x1db019c, 0x1db01f0, 0x1db0270, 0x1db02c0] + [0x1b11e0, 0x1b1248, 0x1b12d4, 0x1b1340, 0x1b139c, 0x1b13f4, 0x1b1448, 0x1b149c, 0x1b151c, 0x1b15cc, 0x1b1648, 0x1b169c, 0x1b16e4, 0x1b1730, 0x1b177c, 0x1b17e0, 0x1b1834, 0x1b18e8], [])

    # The port's sites inside a routine (runtime/dc_port.cpp, dc_sound.cpp, dc_native.cpp, dc_cheats.cpp): the registers it
    # takes there, the one it answers in and how wide; whether it takes the place of the instruction that follows it.
    PORT = {0x1df2a0: ([7, 19], 7, 'i', False), 0x1dc3f4: ([2, 20], 20, 'i', False),
            0x129ab4: ([], 2, 'i', True), 0x129ae4: ([], 2, 'i', True), 0x12c510: ([], 6, 'l', True), 0x12c57c: ([], 4, 'l', True),
            0x12c19c: ([], 2, 'i', True), 0x15434c: ([], 2, 'i', True),
            0x13dfa8: ([21, 2], 0, 'v', True), 0x13dff0: ([2, 22, 16], 0, 'v', True), 0x13e314: ([17, 18, 19], 0, 'v', True),
            0x13e420: ([], 0, 'v', True), 0x1ab290: ([19, 5, ('sp', 3, 0x70)], 0, 'v', True), # (the vertex, in its frame)
            0x14797c: ([], 2, 'i', True), 0x147998: ([4, 5], 2, 'i', True), 0x147a70: ([4, 5, 6, 7, 8, 9, 10], 2, 'i', True),
            0x147ab4: ([4, 5, 6, 7, 8, 9, 10], 2, 'i', True), 0x147b10: ([], 0, 'v', True), 0x147b24: ([4, 5], 2, 'i', True),
            0x147b48: ([], 2, 'i', True)}

    def site(self, a):
        s = self.ev(a) if a[0] in ('n', 'id') else None
        return s[2] if s and s[0] == 'k' and s[2] in self.ASKED else 0

    def call(self, f, args):
        if f[0] == '.' and f[1] == ('id', 'call'):
            m = f[2]
            if m == 'callGuest':
                self.need(args[0], 8)
                self.put('call', self.target(args[1]), self.site(args[2]))
                return k('b', 0)
            if m == 'tailCall':
                self.put('call', self.target(args[0]), 'tail')
                return k('b', 0)
            if m == 'checkpoint':
                n = self.ev(args[0])
                self.put({32: 'turn', 8: 'jt'}[n[2]])
                return k('b', 0)
            if m == 'callSite':
                t = self.target(args[1])
                self.put('site', t)
                self.at_site = self.cur, t
                return k('b', 0)
            if m in ('jump', 'left', 'recursedReturn', 'recursionReturned'):
                return k('b', 0)
            if m == 'open':
                if self.spd is not None and self.spd != self.frame:
                    raise Unsupported('second frame')
                n = self.ev(args[0])[2]
                self.frame = max(self.frame, n)
                if self.frame != n:
                    raise Unsupported('frames of two sizes')
                self.spd = 0
                return k('b', 0)
            if m == 'close':
                return k('b', 0)
            if m == 'sp':
                return self.zero(('r', 29), 'u64') and ('sp', 'u32', self.spd)
            if m == 'gpRelative':
                e = self.ev(args[0])
                return k('u32', self.image.gp + wrap(e[2], 'i16')) if e[0] == 'k' else conv(arith('+', conv(e, 'u32'), k('u32', self.image.gp)), 'u32')
            if m == 'arg':
                i = self.ev(args[0])[2]
                return conv(('loc', 'u64', ('r', (4 if i < 4 else 8) + (i & 3))), 'u32')
            if m == 'farg' or m == 'fargBits':
                e = ('loc', 'u32', ('f', 12 + self.ev(args[0])[2]))
                return asf(e) if m == 'farg' else e
            if m in ('leaveCondition',):
                return k('b', 0)
            if m in ('ret', 'leave', 'leave64'):
                r = 2 if m == 'ret' else self.ev(args[0])[2]
                e = self.ev(args[-1])
                self.store(('loc', ('r', r), 'ud', 'u64'), conv(e, 'u64') if m == 'leave64' else conv(conv(conv(e, 'u32'), 'i32'), 'u64'))
                return k('b', 0)
            if m == 'leaveCopy':
                self.put('set', ('r', self.ev(args[0])[2]), self.zero(('r', self.ev(args[1])[2]), 'q'))
                return k('b', 0)
            if m in ('leaveF', 'leaveFBits', 'retFloat', 'retBits'):
                e = self.ev(args[-1])
                self.put('set', ('f', 0 if m.startswith('ret') else self.ev(args[0])[2]), bits(e) if e[1] == 'f32' else conv(e, 'u32'))
                return k('b', 0)
            raise Unsupported('call.' + m)
        if f[0] != 'id':
            raise Unsupported('call of ' + str(f)[:30])
        n = f[1]
        s = n.split('::')[-1]
        if n == 'enableInterrupts':
            self.put('do', 'enableInterrupts();', ())
            return k('b', 0)
        if n == 'bozo_native_instruction':
            at = self.ev(args[3])[2]
            self.put('call', k('u32', at), ('port', at))
            return k('b', self.PORT[at][3])
        h = self.look(n)
        if h is None and n in self.funcs:
            h = self.funcs[n]
        if n in ('load128', 'store128'):  # a register's 16 bytes, word by word
            r = self.ev(args[1 if n == 'load128' else 2])
            if r[0] != 'k':
                raise Unsupported(n)
            r, l = ('r', r[2]), self.at('q', conv(self.ev(args[2 if n == 'load128' else 1]), 'u32'))
            if n == 'load128':
                self.put('set', r, ('mem', 'q', l))
            else:
                self.put('store', l, self.zero(r, 'q'))
            return k('b', 0)
        std = {'sx', 'sd', 'word', 'half', 'byte', 'dword', 'gpWord'}
        if n == 'void':
            self.ev(args[0])
            return k('b', 0)
        if n in ('bozo::fcompare', 'static_assert'):
            return k('b', 0)
        if n == 'std::memcpy':
            return self.memcpy(args)
        if h and (n not in std or h[0] == 'fn' and self.look(n)):
            v = self.inline(n, h, args, False)
            return v if v else k('b', 0)
        if n == 'sx':
            return conv(conv(conv(self.ev(args[0]), 'u32'), 'i32'), 'u64')
        if n == 'sd':
            return conv(self.ev(args[0]), 'i64')
        if n in ('word', 'half', 'byte', 'dword'):
            return self.load(self.raw(n, args))
        if n == 'gpWord':
            return self.load(self.raw(n, args))
        if n in ('lq', 'sq'):
            if args[2][0] == 'u' and args[2][1] == '&' and self.vector(args[2][2]):
                (r, x), a = self.vtext(args[2][2]), conv(self.ev(args[1]), 'u32')
                self.put('do', f"{'load' if n == 'lq' else 'store'}Vector({r}, {{}});", tuple(x) + (a,))
                return k('b', 0)
            p = self.ev(args[2])
            if p[0] != 'regptr' or p[2][0] != 'r':
                raise Unsupported('quad to memory')
            l = self.at('q', conv(self.ev(args[1]), 'u32'))
            if p[2] == ('r', 31) and l[2][2][0] == 'sp':  # ra kept in the frame
                return k('b', 0)
            if n == 'lq':
                self.put('set', p[2], ('mem', 'q', l))
            else:
                self.put('store', l, self.zero(p[2], 'q'))
            return k('b', 0)
        if n.startswith('bozo::vu0::'):
            text, es = self.vtext(('call', f, args))
            if s == 'readControl':
                return ('vu', 'u32', text) + tuple(es)
            self.put('do', text + ';', tuple(es))
            return k('b', 0)
        if n.startswith('bozo::vu0') or n.startswith('bozo::mmi') and s != 'paddub':
            raise Unsupported(n)
        F2 = {'fadd': 'f+', 'fsub': 'f-', 'fmul': 'f*', 'fdiv': 'f/'}
        if n.startswith('bozo::') and s in F2:
            return (F2[s], 'u32', conv(self.ev(args[1]), 'u32'), conv(self.ev(args[2]), 'u32'))
        if s in ('fmadd', 'fmsub'):
            acc, x, y = (conv(self.ev(z), 'u32') for z in args[1:4])
            return ('f+' if s == 'fmadd' else 'f-', 'u32', acc, ('f*', 'u32', x, y))
        if n in ('bozo::fsqrt', 'bozo::sqrt'):
            return ('fsqrt', 'u32', conv(self.ev(args[1]), 'u32'))
        P2 = {'add': 'f+', 'sub': 'f-', 'mul': 'f*', 'div': 'f/'}
        if n.startswith('ps2::') and s in P2:
            return asf((P2[s], 'u32', bits(self.ev(args[0])), bits(self.ev(args[1]))))
        if n.endswith('ps2::value'):
            return asf(self.ev(args[0]))
        if n.endswith('ps2::bits'):
            return bits(self.ev(args[0]))
        if n in ('bozo::ps2f::lt', 'bozo::ps2f::le', 'bozo::ps2f::eq', 'ps2::less', 'ps2::lessEqual', 'ps2::equal'):
            x, y = self.ev(args[0]), self.ev(args[1])
            x, y = (bits(z) if z[1] == 'f32' else conv(z, 'u32') for z in (x, y))
            return ('fcmp', 'b', {'lt': '<', 'le': '<=', 'eq': '==', 'less': '<', 'lessEqual': '<=', 'equal': '=='}[s], x, y)
        if s == 'isZero':
            e = self.ev(args[0])
            return ('fcmp', 'b', '==', bits(e) if e[1] == 'f32' else conv(e, 'u32'), k('u32', 0))
        if s == 'fromInt':
            e = ('i2f', 'u32', conv(self.ev(args[0]), 'i32'))
            return asf(e) if n == 'ps2::fromInt' else e
        if s == 'toInt':
            e = self.ev(args[0])
            return conv(('f2i', 'i32', bits(e) if e[1] == 'f32' else e), 'u32')
        if n in ('bozo::mult', 'bozo::div', 'bozo::multu', 'bozo::divu'):
            hi, lo = self.lval(args[0])[1], self.lval(args[1])[1]
            t = 'u32' if n.endswith('u') else 'i32'
            x, y = conv(self.ev(args[2]), t), conv(self.ev(args[3]), t)
            if 'mult' in n:
                self.put('set', hi, conv(conv(('mulh', t, x, y), 'i32'), 'u64'))
                e = conv(conv(arith('*', x, y), 'i32'), 'u64')
                self.put('set', lo, e)
                return e
            hv, lv = self.fresh(t), self.fresh(t)
            self.put('set', hv, arith('%', x, y))
            self.put('set', lv, arith('/', x, y))
            self.put('set', hi, conv(conv(('loc', t, hv), 'i32'), 'u64'))
            self.put('set', lo, conv(conv(('loc', t, lv), 'i32'), 'u64'))
            return k('b', 0)
        if n == 'bozo_break':
            return k('b', 0)
        if n == 'offsetof':
            v = self.T.offsets.get((args[0][1], args[1][1]))
            if v is None:
                raise Unsupported('offsetof')
            return k('u32', v)
        if n == 'sizeof':
            v = self.T.size(INT.get(args[0][1], args[0][1])) if args[0][0] == 'id' else None
            if v is None:
                raise Unsupported('sizeof')
            return k('u32', v)
        if n == 'bozo::mmi::paddub' and args[0] == args[1] == ('[]', ('id', 'r'), ('n', 0, '0')):
            return ('k', 'q', 0)
        if n in self.T.views or n in ('DC_FIELD', 'DC_MEMBER', 'DC_ELEMENT', 'world'):
            return self.load(self.lval(('call', f, args)))
        raise Unsupported('call ' + n)

    def memcpy(self, args):
        """One value between a register (or a local) and memory."""
        n = self.ev(args[2])
        T = {16: 'q', 8: 'u64', 4: 'u32'}.get(n[2]) if n[0] == 'k' else None
        if not T:
            raise Unsupported('memcpy')
        ls = []
        for a in args[:2]:
            if a[0] == 'u' and a[1] == '&':
                l = self.lval(a[2])
                if l[0] == 'lv' or {'q': 16, 'ud': 8, 'u64': 8}.get(l[2], SIZE.get(l[3])) != n[2]:
                    raise Unsupported('memcpy')
            elif a[0] == 'call' and a[1][1] == 'at':
                p = a[2][1]
                if n[2] == 16 and p[0] == 'b' and p[1] == '&' and p[3] == ('u', '~', p[3][2]) and p[3][2][1] == 15:
                    p = p[2]
                l = self.at(T, conv(self.ev(p), 'u32'))
            else:
                raise Unsupported('memcpy')
            ls.append(l)
        self.store(ls[0], self.load(ls[1]))
        return k('b', 0)

    def raw(self, n, args):
        if n == 'gpWord':
            e = self.ev(args[1])
            if e[0] != 'k':
                raise NonConst('gp word')
            return self.at('u32', k('u32', self.image.gp + wrap(e[2], 'i16')))
        return self.at({'word': 'u32', 'half': 'u16', 'byte': 'u8', 'dword': 'u64'}[n], conv(self.ev(args[1]), 'u32'))

    def need(self, a, v):
        if self.ev(a)[2] != v:
            raise Unsupported('cycles')

    def inline(self, name, h, args, ref):
        if len(self.inlining) > 6 or any(x[1] == name for x in self.inlining):
            raise Unsupported('recursive helper ' + name)
        quiet, self.quiet = self.quiet, True
        if h[0] == 'fn':  # a lambda: params, body statements, its environment depth
            params, body, env = h[1], h[2], h[3]
            env = list(env)
        else:
            params, body, env = h[1], h[2], [{}]
            if None in params:
                raise Unsupported('helper ' + name)
            P = Parser(body)
            body = P.statements()
        scope = {}
        for i, p in enumerate(params):
            t, n, dflt = p
            if i >= len(args):
                if dflt is None:
                    raise Unsupported('helper arguments ' + name)
                a = dflt[1] if isinstance(dflt, tuple) else Parser(dflt).expr()
            else:
                a = args[i]
            if t.replace('decomp::', '') in ('Call', 'Call&', 'uint8_t*', 'R5900Context*'):
                continue
            if t.endswith('[]'):
                v = ('_', a[2], t[:-2]) if a[0] == '{}' else self.array(a)
                if not v:
                    raise Unsupported('helper array ' + name)
                scope[n] = ('array',) + v[1:] + (v[0],)
                continue
            if t.rstrip('&') in self.funcs['#structs']:
                T = t.rstrip('&')
                v = self.table(T, a[2]) if a[0] == '{}' else self.constant(a)
                if not v or v[0] != 'table':
                    raise Unsupported('helper table ' + name)
                scope[n] = ('const', v)
                continue
            if t.endswith('&'):
                scope[n] = ('ref', self.lval(a))
                continue
            e = self.ev(a)
            if e[0] == 'fn':
                scope[n] = e[2]
                continue
            if e[0] == 'mptr':
                scope[n] = ('const', e)
                continue
            if t != 'auto':
                if t not in INT:
                    raise Unsupported('helper parameter ' + t)
                e = asf(e) if INT[t] == 'f32' and e[1] == 'f32' else conv(e, INT[t]) if INT[t] != 'f32' else e
            changed = {repr(('u', o, ('id', n))) for o in ('++', '--')} | {repr(('post', o, ('id', n))) for o in ('++', '--')}
            if e[0] in ('k', 'sp') and not any(c in repr(body) for c in changed):
                scope[n] = ('const', e)
            else:
                v = self.fresh(e[1])
                self.put('set', v, e)
                scope[n] = ('var', v)
        saved, self.env = self.env, env + [scope]
        out = self.block()
        self.nv += 1
        self.inlining.append((self.nv, name, out, [], ref))
        depth = self.brk, self.cont
        self.brk, self.cont = [], []
        self.body(body)
        if self.cur.t is None:
            self.cur.t = ('goto', out.n)
        self.brk, self.cont = depth
        self.quiet = quiet
        _, _, _, rets, _ = self.inlining.pop()
        self.cur, self.env = out, saved
        if not rets:
            return None
        if all(v == rets[0][1] for _, v in rets) and (len(rets) == 1 or rets[0][1][0] == 'k'):
            v = rets[0][1]
            return v
        if ref:
            raise Unsupported('reference returned twice')
        t = rets[0][1][1]
        for _, v in rets[1:]:
            t = t if t == v[1] else common(t, v[1])
        v = self.fresh(t)
        for b, e in rets:
            b.s.append(('set', v, e if e[1] == t else conv(e, t)))
        return ('loc', t, v)

    # -- statements
    def body(self, ss):
        skip = False
        for s in ss:
            if skip:
                if s[0] == 'note':
                    continue
                skip = False
                if s[0] == 'x' and s[1][0] == 'call' and s[1][1] == ('.', ('id', 'call'), 'ret'):  # its result
                    x = s[1][2][0]
                    while x[0] == 'cast':
                        x = x[2]
                    s = ('x', x) if x[0] == 'call' and x[1][0] == 'id' and x[1][1] in self.funcs else s
                if s[0] == 'x' and s[1][0] == 'call' and s[1][1][0] == 'id' and s[1][1][1] in self.funcs and self.look(s[1][1][1]) is None:
                    b, t = self.at_site
                    b.s[b.s.index(('site', t))] = ('call', t)  # the function called, not its text
                    continue
            self.stmt(s)
            if s[0] == 'if' and s[1][0] == 'call' and s[1][1] == ('.', ('id', 'call'), 'callSite'):
                skip = True

    def cond(self, c, yes, no):
        """A branch on the AST condition c."""
        if c[0] == 'b' and c[1] in ('&&', '||'):
            mid = self.block()
            self.cond(c[2], *((mid, no) if c[1] == '&&' else (yes, mid)))
            self.cur = mid
            return self.cond(c[3], yes, no)
        if c[0] == 'u' and c[1] == '!':
            return self.cond(c[2], no, yes)
        e = conv(self.ev(c), 'b')
        if e[0] == 'cmp' and e[2] in ('==', '!=') and (e[3][0] == 'k' and e[4][0] == 'tab' or e[4][0] == 'k' and e[3][0] == 'tab'):
            t, x = (e[4], e[3]) if e[3][0] == 'k' else (e[3], e[4])
            if x[2] not in [int(v, 0) for v in t[2].split('|')[2].split(', ')]:
                e = k('b', e[2] == '!=')  # (none of the table's)
        if e[0] == 'k':
            self.cur.t = ('goto', (yes if e[2] else no).n)
        else:
            self.cur.t = ('if', e, yes.n, no.n)

    def stmt(self, s):
        op = s[0]
        if op not in ('{}', 'if', 'for', 'while', 'do', 'switch', 'note'):
            Lower.last = s  # (what a refusal is about, for --report)
        if op == 'note':
            if not self.quiet:
                self.put('note', s[1])
        elif op == 'x':
            self.ev(s[1])
        elif op == '{}':
            self.env.append({})
            self.body(s[1])
            self.env.pop()
        elif op == 'if':
            yes, no, out = self.block(), self.block() if s[3] else None, self.block()
            self.cond(s[1], yes, no or out)
            for b, x in ((yes, s[2]), (no, s[3])):
                if b:
                    self.cur = b
                    self.env.append({})
                    self.stmt(x)
                    self.env.pop()
                    if self.cur.t is None:
                        self.cur.t = ('goto', out.n)
            self.cur = out
        elif op == 'for' and s[1] and s[1][0] == 'range':
            return self.range_for(s)
        elif op in ('for', 'while', 'do'):
            if op == 'for' and self.unroll(s):
                return
            self.env.append({})
            if op == 'for' and s[1]:
                self.stmt(s[1])
            head, body, step, out = self.block(), self.block(), self.block(), self.block()
            c = s[2] if op in ('for', 'do') else s[1]
            self.go(body if op == 'do' else head)
            self.brk.append(out)
            self.cont.append(head if op == 'do' else step)
            if op != 'do':
                if c:
                    self.cond(c, body, out)
                else:
                    self.cur.t = ('goto', body.n)
                self.cur = body
            self.stmt(s[4] if op == 'for' else s[2] if op == 'while' else s[1])
            self.go(head if op == 'do' else step)
            if op == 'do':
                self.cond(c, body, out)
            else:
                if op == 'for' and s[3]:
                    self.ev(s[3])
                self.cur.t = ('goto', head.n)
            self.cur = out
            self.brk.pop()
            self.cont.pop()
            self.env.pop()
        elif op == 'switch':
            self.switch(s)
        elif op == 'goto':
            self.end(('goto', self.label(s[1]).n))
        elif op == 'label':
            self.go(self.label(s[1]))
        elif op == 'ret':
            self.ret(s[1])
        elif op == 'break':
            self.end(('goto', self.brk[-1].n))
        elif op == 'cont':
            self.end(('goto', self.cont[-1].n))
        elif op == 'decl':
            self.decl(s)
        elif op in ('case', 'default'):
            sw = self.sw[-1]
            b = self.block()
            self.go(b)
            if op == 'default':
                sw[1] = b.n
            else:
                sw[0].append((self.ev(s[1])[2], b.n))
        else:
            raise Unsupported('statement ' + op)

    def ret(self, a):
        if self.inlining:
            top = self.inlining[-1]
            if a is not None:
                if top[4]:
                    v = self.lval(a)
                else:
                    v = self.ev(a)
                if v is not None:
                    top[3].append((self.cur, v))
            self.end(('goto', top[2].n))
            return
        if a is not None:
            self.ev(a)
        self.end(('ret',))

    def switch(self, s):
        e = self.ev(s[1])
        if e[0] == 'k':  # call.from: the routine's own start
            has = [x for x in self.flat(s[2]) if x[0] == 'case' and self.ev(x[1])[2] == e[2]]
            if not has:
                d = [x for x in self.flat(s[2]) if x[0] == 'default']
                if d:  # default: break, or its statements
                    i = s[2][1].index(('default',))
                    rest = s[2][1][i + 1:]
                    out = self.block()
                    self.brk.append(out)
                    self.body(rest)
                    self.brk.pop()
                    self.go(out)
                return
            # straight to the case: the statements before it are nobody's
            out = self.block()
            i = s[2][1].index(has[0])
            self.brk.append(out)
            way = []
            for x in s[2][1][i + 1:]:
                if x[0] not in ('case', 'default'):
                    way.append(x)
                if x[0] in ('ret', 'break', 'goto'):  # (the next cases are another way)
                    break
            self.body(way)
            self.brk.pop()
            self.go(out)
            return
        out = self.block()
        head = self.cur
        self.sw.append([[], None])
        self.brk.append(out)
        self.cur = self.block()
        self.stmt(s[2])
        self.go(out)
        self.brk.pop()
        cases, dflt = self.sw.pop()
        if dflt is None:
            dflt = out.n
        while e[0] in ('cv', 'sx', 'zx') and SIZE.get(e[2][1], 0) >= 4:
            e = e[2]
        head.t = ('switch', e, cases, dflt)

    def flat(self, s):
        return s[1] if s[0] == '{}' else [s]

    def unroll(self, s):
        """A for over register numbers, by its constant bounds."""
        if not (s[1] and s[1][0] == 'decl' and s[1][3] and s[2]) or not self.indexes(s[4], s[1][2]):
            return False
        self.env.append({})
        t = INT.get(s[1][1])
        v = conv(self.ev(s[1][3]), t) if t else None
        if not v or v[0] != 'k':
            raise Unsupported('loop over registers')
        out = self.block()
        for _ in range(64):
            self.env[-1][s[1][2]] = ('const', v)
            c = self.ev(s[2])
            if c[0] != 'k':
                raise Unsupported('loop over registers')
            if not c[2]:
                self.env.pop()
                self.go(out)
                return True
            self.turn_of(s[4], out)
            st = s[3]
            if st[0] in ('u', 'post') and st[1] in ('++', '--'):
                v = arith(st[1][0], v, k('i32', 1))
            elif st[0] == '=' and st[1] in ('+=', '-='):
                v = arith(st[1][0], v, self.ev(st[3]))
            else:
                raise Unsupported('loop step')
            v = conv(v, t)
        raise Unsupported('long loop')

    def indexes(self, s, name):
        """Whether the statement indexes registers (or a helper does) by name."""
        found, by = [], {name}

        def walk(x, inreg):
            if isinstance(x, tuple):
                if x[:1] == ('id',) and x[1] in by and inreg:
                    found.append(1)
                if x[:1] == ('decl',) and len(x) > 3 and isinstance(x[2], str) and any(repr(('id', n)) in repr(x[3]) for n in by):
                    by.add(x[2])
                r = inreg or (x[:1] == ('[]',) and (x[1] in (('id', 'r'), ('id', 'f'), ('id', 'fu')) or x[1][:1] == ('.',) and x[1][2] in ('r', 'fu', 'f', 'uw', 'sw', 'ud', 'sd')))
                for y in x:
                    walk(y, r)
            elif isinstance(x, list):
                for y in x:
                    walk(y, inreg)
        walk(s, False)
        return bool(found)

    def range_for(self, s):
        _, (_, ty, name, seq), _, _, body = s
        if seq[0] == '{}':
            items, of = seq[2], None
        elif seq[0] == 'id' and self.look(seq[1]) and self.look(seq[1])[0] == 'array':
            items, of = self.look(seq[1])[1:]
        else:
            raise Unsupported('range for')
        out = self.block()
        for x in items:
            self.env.append({})
            if x[0] == '{}':
                of = x[1] or of or ty.rstrip('&')
            if isinstance(name, tuple):
                if x[0] != '{}' or len(x[2]) != len(name):
                    raise Unsupported('range for values')
                for n, y in zip(name, x[2]):
                    e = self.ev(y)
                    if e[0] not in ('k', 'sp', 'mptr'):
                        v = self.fresh(e[1])
                        self.put('set', v, e)
                        self.env[-1][n] = ('var', v)
                    else:
                        self.env[-1][n] = ('const', e)
                self.turn_of(body, out)
                self.env.pop()
                continue
            if ty.endswith('*') and x[0] == 'u' and x[1] == '&':
                self.env[-1][name] = ('at', self.lval(x[2]))
                self.turn_of(body, out)
                self.env.pop()
                continue
            e = self.table(of, x[2]) if x[0] == '{}' and of in self.funcs['#structs'] else self.ev(x)
            if INT.get(ty):
                e = conv(e, INT[ty])
            if e[0] not in ('k', 'table'):
                raise Unsupported('range for values')
            self.env[-1][name] = ('const', e)
            self.turn_of(body, out)
            self.env.pop()
        self.go(out)

    def turn_of(self, body, out):
        """One turn of a loop unrolled: its continue goes past the body, its break to out."""
        end = self.block()
        self.brk.append(out)
        self.cont.append(end)
        self.stmt(body)
        self.brk.pop()
        self.cont.pop()
        self.go(end)

    def decl(self, s):
        _, ty, name, init, fixed = s
        env = self.env[-1]
        if 'initializer_list' in ty or name == 'saves':
            return
        if init and init[0] == 'lambda':
            env[name] = ('fn', init[1], init[2], self.env)
            return
        if ty == 'auto&' and init[0] == '.' and init[2] in ('r', 'fu', 'f'):
            env[name] = ('regs', {'r': 'r', 'fu': 'f', 'f': 'fh'}[init[2]])
            return
        if ty == 'auto&' and self.vector(init):
            env[name] = ('vu', self.vtext(init)[0].replace('ctx->vu0_', ''))
            return
        if ty.endswith('[]'):
            if init[0] != '{}':
                raise Unsupported('array')
            env[name] = ('array', init[2], ty[:-2])
            return
        if ty.endswith('&') and init[0] == '[]' and self.array(init[1]):
            i = self.ev(init[2])
            n = name + '#'
            if i[0] == 'k':
                env[n] = ('const', i)
            else:
                env[n] = ('var', self.fresh('i32'))
                self.put('set', env[n][1], conv(i, 'i32'))
            env[name] = ('alias', ('[]', init[1], ('id', n)))
            return
        if ty.endswith('*') and init and self.array(init):
            env[name] = ('array',) + self.array(init)[1:] + (init[1],)
            return
        if ty.endswith('&'):
            l = self.lval(init)
            if l[0] == 'lv':
                l = self.pin(l)
            env[name] = ('ref', l)
            return
        if ty.endswith('*') and init and init[0] == 'call' and init[1][0] == '.' and init[1][2][0] == 'ptr':
            env[name] = ('ref', self.pin(self.lval(init)), 'pointer')
            return
        t = INT.get(ty)
        if init is None and t == 'f32':
            env[name] = ('fvar', self.fresh('u32'))
            return
        if init is None:
            if not t:
                raise Unsupported('declaration of a ' + ty)
            env[name] = ('var', self.fresh(t))
            return
        e = self.ev(init)
        if e[0] == 'fn':
            env[name] = ('fn', init[1], init[2], self.env)
            return
        if not t:
            if ty != 'auto':
                raise Unsupported('declaration of a ' + ty)
            t = e[1]
        if t == 'f32':
            e = asf(e)
        else:
            e = conv(e, t) if e[1] != t else e
        if e[0] in ('k', 'sp') and fixed:
            env[name] = ('const', e)
            return
        v = self.fresh('u32' if t == 'f32' else t)
        self.put('set', v, bits(e) if t == 'f32' else e)
        env[name] = ('fvar' if t == 'f32' else 'var', v)

    def pin(self, l):
        """The reference's address, taken now."""
        def fix(e):
            if e[0] in ('k', 'sp'):
                return e
            v = self.fresh(e[1])
            self.put('set', v, e)
            return ('loc', e[1], v)
        _, t, b, p = l
        if b[0] == 'at':
            b = ('at', b[1], fix(b[2]))
        elif b[0] in ('mb', 'el'):
            b = b[:3] + (fix(b[3]),)
        elif b[0] == 'view':
            b = ('view', b[1], tuple(fix(x) for x in b[2]))
        return ('lv', t, b, tuple(x if x[0] == '.' else ('[', fix(x[1])) for x in p))
