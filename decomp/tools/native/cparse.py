"""The decompiled sources' C++ subset, read into tuples (native.py's front end).

Expressions: ('n', value, text) ('s', text) ('id', name) ('call', f, [args]) ('.', obj, name) ('[]', a, i) ('u', op, a)
('b', op, a, b) ('?', c, a, b) ('=', op, l, r) ('cast', type, e) ('{}', type or None, [args]) (',', [..]) ('lambda',).
Statements: ('x', e) ('if', c, s, else) ('for', init, c, step, s) ('while', c, s) ('do', s, c) ('switch', e, s)
('case', e) ('default',) ('goto', l) ('label', l) ('ret', e) ('break',) ('cont',) ('{}', [..]) ('decl', type, name, init)
"""
import re

TOK = re.compile(r'''\s+|//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|0x[0-9a-fA-F]+[uUlL]*|
  (?:\d+\.\d*|\.\d+)(?:[eE][-+]?\d+)?[fF]?|\d+[uUlL]*|[A-Za-z_]\w*|<<=|>>=|->|::|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||
  [-+*/%&|^]=|[-+*/%&|^~!<>=?:;,.(){}\[\]]''', re.X | re.S)


class Unsupported(Exception):
    pass


def tokens(text):
    out, i = [], 0
    while i < len(text):
        m = TOK.match(text, i)
        if not m:
            raise Unsupported('token ' + text[i:i + 20])
        t = m[0]
        if t.startswith('//'):
            line = text.rfind('\n', 0, i) + 1
            if not text[line:i].strip() and not re.search(r'\b(r\d+|f\d+|[atsv]\d|sp|ra|gp|frame|fcr31|label|resume|register|registers|stop|checkpoint)\b', t):
                out.append(('#', t[2:].strip()))
        elif not t[0].isspace() and not t.startswith('/*'):
            out.append((t, None))
        i = m.end()
    return out


BIN = {'||': 1, '&&': 2, '|': 3, '^': 4, '&': 5, '==': 6, '!=': 6, '<': 7, '>': 7, '<=': 7, '>=': 7, '<<': 8, '>>': 8,
       '+': 9, '-': 9, '*': 10, '/': 10, '%': 10}
ASSIGN = {'=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='}
TYPES = {'uint32_t', 'int32_t', 'uint64_t', 'int64_t', 'uint16_t', 'int16_t', 'uint8_t', 'int8_t', 'float', 'bool', 'int',
         'auto', 'World', 'double', 'size_t', 'char', 'unsigned', 'Vec4', 'Mat4', 'void'}


class Parser:
    def __init__(self, text):
        self.t, self.notes = [], {}
        for tok, note in tokens(text):
            if tok == '#':
                self.notes.setdefault(len(self.t), []).append(note)
            else:
                self.t.append(tok)
        self.i = 0

    def peek(self, k=0):
        return self.t[self.i + k] if self.i + k < len(self.t) else ''

    def next(self):
        self.i += 1
        return self.t[self.i - 1]

    def need(self, tok):
        if self.peek() != tok:
            raise Unsupported(f'expected {tok}: ' + ' '.join(self.t[max(0, self.i - 6):self.i + 6]))
        self.i += 1

    # -- types: `const uint32_t`, `Ptr<uint32_t>`, `R5900Context *`...
    def type(self):
        start = self.i
        words = []
        while self.peek() in ('const', 'static', 'constexpr', 'volatile'):
            self.next()
        while self.peek() == '::':
            self.next()
        while re.match(r'[A-Za-z_]', self.peek() or '0'):
            words.append(self.next())
            if self.peek() == '<' and words[-1] in ('Ptr', 'Pointer', 'initializer_list', 'pair'):
                self.next()
                words[-1] += '<' + self.type() + '>'
                while self.peek() == ',':  # (a pair's second)
                    self.next()
                    self.type()
                self.need('>')
            if self.peek() == '::':
                self.next()
                words[-1] += '::'
                continue
            break
        t = ''.join(words)
        while self.peek() in ('*', '&', 'const'):
            t += self.next()
        if not t:
            self.i = start
            raise Unsupported('type')
        return t

    def is_decl(self):
        i = self.i
        try:
            while self.peek() in ('const', 'static', 'constexpr'):
                self.next()
                if self.peek() in ('const', 'static', 'constexpr') or True:
                    pass
            if self.i > i:
                return True
            if not re.match(r'[A-Za-z_]', self.peek() or '0'):
                return False
            self.type()
            return bool(re.match(r'[A-Za-z_]', self.peek() or '0')) and self.peek(1) in ('=', ';', '{', '[', '(', ',')
        except Unsupported:
            return False
        finally:
            self.i = i

    # -- expressions
    def expr(self):
        e = self.assign()
        if self.peek() == ',':
            parts = [e]
            while self.peek() == ',':
                self.next()
                parts.append(self.assign())
            return (',', parts)
        return e

    def assign(self):
        l = self.ternary()
        if self.peek() in ASSIGN:
            op = self.next()
            return ('=', op, l, self.assign())
        return l

    def ternary(self):
        c = self.binary(1)
        if self.peek() == '?':
            self.next()
            a = self.assign()
            self.need(':')
            return ('?', c, a, self.assign())
        return c

    def binary(self, level):
        a = self.unary()
        while True:
            op = self.peek()
            p = BIN.get(op, 0)
            if p < level or p == 0:
                return a
            self.next()
            a = ('b', op, a, self.binary(p + 1))

    def unary(self):
        t = self.peek()
        if t in ('-', '~', '!', '*', '&', '+'):
            self.next()
            return ('u', t, self.unary())
        if t in ('++', '--'):
            self.next()
            return ('u', t, self.unary())
        return self.postfix(self.primary())

    def args(self, end):
        out = []
        while self.peek() != end:
            out.append(self.assign())
            if self.peek() == ',':
                self.next()
        self.need(end)
        return out

    def postfix(self, e):
        while True:
            t = self.peek()
            if t == '(':
                self.next()
                e = ('call', e, self.args(')'))
            elif t == '[':
                self.next()
                i = self.expr()
                self.need(']')
                e = ('[]', e, i)
            elif t in ('.', '->'):
                self.next()
                if self.peek() == '*':  # object.*member
                    self.next()
                    e = ('.*', e, self.postfix(self.primary()))
                    continue
                n = self.next()
                if n == 'ptr' and self.peek() == '<':  # call.ptr<T>(i)
                    self.next()
                    n = ('ptr', self.type())
                    self.need('>')
                e = ('.', e, n)
            elif t in ('++', '--'):
                self.next()
                e = ('post', t, e)
            else:
                return e

    def primary(self):
        t = self.peek()
        if t == '(':
            self.next()
            e = self.expr()
            self.need(')')
            return e
        if t == '{':
            self.next()
            return ('{}', None, self.args('}'))
        if t == '[':  # a lambda: (parameters, body); it captures by reference
            while self.peek() != ']':
                self.next()
            self.next()
            params = []
            if self.peek() == '(':
                self.next()
                while self.peek() != ')':
                    while self.peek() in ('const',):
                        self.next()
                    ty = self.type()
                    if self.peek() == '(':  # (&name)[N]
                        self.next()
                        self.need('&')
                        params.append((ty + '[]', self.next(), None))
                        self.need(')')
                        self.need('[')
                        while self.next() != ']':
                            pass
                    else:
                        n, dflt = self.next(), None
                        if self.peek() == '=':
                            self.next()
                            dflt = ('ast', self.assign())
                        params.append((ty, n, dflt))
                    if self.peek() == ',':
                        self.next()
                self.next()
            if self.peek() == '->':
                self.next()
                self.type()
            self.need('{')
            body = self.statements('}')
            self.need('}')
            return ('lambda', params, body)
        if t[:1] == '"':
            self.next()
            return ('s', t)
        if t[:1] == "'":
            self.next()
            return ('n', ord(t[1:-1].encode().decode('unicode_escape')), t)
        if re.match(r'0x|\d|\.\d', t):
            self.next()
            if re.search(r'^\d*\.|\d[eE]', t) and not t.startswith('0x'):
                return ('fl', float(t.rstrip('fF')), t)
            return ('n', int(t.rstrip('uUlL'), 0), t)
        if t in ('static_cast', 'reinterpret_cast', 'const_cast'):
            self.next()
            self.need('<')
            ty = self.type()
            self.need('>')
            self.need('(')
            e = self.expr()
            self.need(')')
            return ('cast', ty, e)
        if re.match(r'[A-Za-z_]', t) or t == '::':
            i = self.i
            if t in ('Ptr', 'Pointer'):
                ty = self.type()
                self.need('{')
                return ('{}', ty, self.args('}'))
            name = ''
            while re.match(r'[A-Za-z_]', self.peek() or '0') or self.peek() == '::':
                tok = self.next()
                name += tok
                if tok != '::' and self.peek() != '::':
                    break
            if name in ('std::pair', 'std::tuple') and self.peek() == '<':
                while self.next() != '>':
                    pass
            if self.peek() == '{' and name not in ('else',):
                self.next()
                return ('{}', name, self.args('}'))
            return ('id', name)
        raise Unsupported('expression at ' + ' '.join(self.t[self.i:self.i + 6]))

    # -- statements; each carries the comments before it and on its line: (kind, ..., notes)
    def statements(self, end=None):
        out = []
        while self.i < len(self.t) and self.peek() != end:
            at = self.i
            s = self.statement()
            if at in self.notes:
                out.append(('note', self.notes[at]))
            out.extend(s if isinstance(s, list) else [s])
        return out

    def statement(self):
        t = self.peek()
        if t == '{':
            self.next()
            b = self.statements('}')
            self.need('}')
            return ('{}', b)
        if t == ';':
            self.next()
            return ('{}', [])
        if t == 'if':
            self.next()
            if self.peek() == 'constexpr':
                raise Unsupported('if constexpr')
            self.need('(')
            if self.is_decl():
                raise Unsupported('declaration in a condition')
            c = self.expr()
            self.need(')')
            a = self.statement()
            b = None
            if self.peek() == 'else':
                self.next()
                b = self.statement()
            return ('if', c, a, b)
        if t == 'for':
            self.next()
            self.need('(')
            init = None
            at = self.i
            try:  # for (const T x : values)
                while self.peek() == 'const':
                    self.next()
                ty, name = self.type(), self.next()
                if name == '[':  # auto [a, b]
                    name = ()
                    while self.peek() != ']':
                        name += (self.next(),)
                        if self.peek() == ',':
                            self.next()
                    self.next()
                if self.peek() != ':':
                    raise Unsupported('')
                self.next()
                seq = self.expr()
                self.need(')')
                return ('for', ('range', ty, name, seq), None, None, self.statement())
            except Unsupported:
                self.i = at
            if self.peek() != ';':
                init = self.declaration() if self.is_decl() else ('x', self.expr())
            if self.t[self.i - 1] != ';' or init is None:
                if self.peek() == ':':
                    raise Unsupported('range for')
                self.need(';')
            c = None if self.peek() == ';' else self.expr()
            self.need(';')
            step = None if self.peek() == ')' else self.expr()
            self.need(')')
            return ('for', init, c, step, self.statement())
        if t == 'while':
            self.next()
            self.need('(')
            c = self.expr()
            self.need(')')
            return ('while', c, self.statement())
        if t == 'do':
            self.next()
            s = self.statement()
            self.need('while')
            self.need('(')
            c = self.expr()
            self.need(')')
            self.need(';')
            return ('do', s, c)
        if t == 'switch':
            self.next()
            self.need('(')
            c = self.expr()
            self.need(')')
            return ('switch', c, self.statement())
        if t == 'case':
            self.next()
            e = self.ternary()
            self.need(':')
            return ('case', e)
        if t == 'default':
            self.next()
            self.need(':')
            return ('default',)
        if t == 'goto':
            self.next()
            l = self.next()
            self.need(';')
            return ('goto', l)
        if t == 'return':
            self.next()
            e = None if self.peek() == ';' else self.expr()
            self.need(';')
            return ('ret', e)
        if t in ('break', 'continue'):
            self.next()
            self.need(';')
            return ('break',) if t == 'break' else ('cont',)
        if re.match(r'[A-Za-z_]\w*$', t) and self.peek(1) == ':':
            self.next()
            self.next()
            return ('label', t)
        if t == 'struct' and self.peek(2) == '{':  # read by lower.helpers
            while self.next() != '}':
                pass
            self.need(';')
            return ('{}', [])
        if self.is_decl():
            return self.declaration()
        e = self.expr()
        self.need(';')
        return ('x', e)

    def declaration(self):
        const = False
        while self.peek() in ('const', 'static', 'constexpr'):
            const |= self.peek() in ('const', 'constexpr')
            self.next()
        ty = self.type()
        out = []
        while True:
            name = self.next()
            arr = ''
            while self.peek() == '[':
                self.next()
                while self.peek() != ']':
                    self.next()
                self.next()
                arr += '[]'
            if self.peek() == '=':
                self.next()
                init = self.assign()
            elif self.peek() == '{':
                init = self.primary()
            elif self.peek() in (';', ','):
                init = None
            else:
                raise Unsupported('declaration of ' + name)
            out.append(('decl', ty + arr, name, init, const))
            if self.peek() != ',':
                break
            self.next()
        self.need(';')
        return out if len(out) > 1 else out[0]


def find_brace(text, i):
    """The index past the brace that closes the one at i (strings and comments skipped)."""
    d = 0
    for m in re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//[^\n]*|[{}]').finditer(text, i):
        if m[0] == '{':
            d += 1
        elif m[0] == '}':
            d -= 1
            if d == 0:
                return m.end()
    raise Unsupported('brace')
