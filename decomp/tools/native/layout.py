"""The C++ types the sources use: records.h's structs (members, arrays, sizes), the views, the world's fields."""
import re

INT = {'uint8_t': 'u8', 'int8_t': 'i8', 'char': 'i8', 'uint16_t': 'u16', 'int16_t': 'i16', 'uint32_t': 'u32', 'int32_t': 'i32',
       'int': 'i32', 'unsigned': 'u32', 'uint64_t': 'u64', 'int64_t': 'i64', 'bool': 'b', 'float': 'f32', 'size_t': 'u64'}
SIZE = {'u8': 1, 'i8': 1, 'b': 1, 'u16': 2, 'i16': 2, 'u32': 4, 'i32': 4, 'f32': 4, 'u64': 8, 'i64': 8, 'q': 16}


class Types:
    def __init__(self):
        self.structs = {'Vec4': {'x': ('f32', []), 'y': ('f32', []), 'z': ('f32', []), 'w': ('f32', [])},
                        'Mat4': {'row': ('Vec4', [4])}}
        self.sizes = {'Vec4': 16, 'Mat4': 64}
        self.offsets = {}
        self.views = {}
        self.consts = {}
        self._laid = {}
        self.unions = set()
        self.records = frozenset()

    def read(self, text, own=False):
        """own: a source's, whose types replace the headers' of the same names."""
        mine = set()
        text = re.sub(r'//[^\n]*', '', text)
        self._laid = {}
        self.unions.update(re.findall(r'\bunion\s+(\w+)\s*\{', text))
        for m in re.finditer(r'\n\s*(?:struct|class|union)\s+(?:alignas\(\d+\)\s+)?(\w+)\s*(?:final\s*)?\{', text):
            i, d = m.end(), 1
            while d:
                d += {'{': 1, '}': -1}.get(text[i], 0)
                i += 1
            body = text[m.end():i - 1]
            flat, d = '', 0  # its own members only
            for ch in body:
                if ch == '{':
                    d += 1
                elif ch == '}':
                    d -= 1
                    flat += '='
                elif d == 0:
                    flat += ch
            if own and m[1] in self.structs and m[1] not in mine:
                self.structs[m[1]] = {}
                self.offsets = {q: o for q, o in self.offsets.items() if q[0] != m[1]}
                self.sizes.pop(m[1], None)
                mine.add(m[1])
            f = self.structs.setdefault(m[1], {})
            for s in flat.split(';'):
                q = re.match(r'\s*(?:mutable\s+|const\s+)*([A-Za-z_][\w:]*)\s*(&?)\s+?(&?)\s*(\w+(?:\s*\[[^\]]*\])*(?:\s*=[^,;]*)?(?:\s*,\s*\w+(?:\s*\[[^\]]*\])*(?:\s*=[^,;]*)?)*)\s*=?\s*$', s)
                if not q or q[1] in ('return', 'using', 'static', 'constexpr', 'struct', 'typedef'):
                    continue
                for one in q[4].split(','):
                    n = re.match(r'\s*(\w+)((?:\s*\[[^\]]*\])*)', one)
                    dims = [self.const(x) for x in re.findall(r'\[([^\]]*)\]', n[2])]
                    f[n[1]] = (INT.get(q[1], q[1]), dims)
        for m in re.finditer(r'static_assert\(sizeof\((\w+)\) == (0x[0-9A-Fa-f]+|\d+)', text):
            self.sizes[m[1]] = int(m[2], 0)
        for m in re.finditer(r'static_assert\(offsetof\((\w+), (\w+)\) == (0x[0-9A-Fa-f]+|\d+)', text):
            self.offsets[m[1], m[2]] = int(m[3], 0)
        for T in mine:
            for at, f, *_ in self.laid(T) or ():
                self.offsets.setdefault((T, f), at)
            if self._laid[T]:
                self.sizes.setdefault(T, self._laid[T][1])
        for m in re.finditer(r'inline (\w+?)(Fields)? (&?)(\w+)\(uint8_t \*ram(?: = g_machine\.ram)?(, uint32_t \w+)?\)', text):
            self.views[m[4]] = (INT.get(m[1], m[1]), bool(m[5]))
        for m in re.finditer(r'constexpr (?:uint32_t|int32_t|int|int16_t|uint16_t|uint8_t|uint64_t|int64_t) ([^;(){]*);', text):
            for one in m[1].split(','):
                n = re.match(r'\s*(\w+)\s*=\s*(.*)$', one, re.S)
                if n:
                    v = self.const(n[2])
                    if v is not None:
                        self.consts[n[1]] = v
        for m in re.finditer(r'enum(?:\s+class)?(?:\s+(\w+))?(?:\s*:\s*\w+)?\s*\{([^}]*)\}', text):
            v = -1
            for one in m[2].split(','):
                n = re.match(r'\s*(\w+)\s*(?:=\s*(.*))?$', one, re.S)
                if n:
                    v = self.const(n[2]) if n[2] else (v + 1 if v is not None else None)
                    if v is not None:
                        self.consts[n[1]] = self.consts[f'{m[1]}::{n[1]}'] = v  # (two enums may share a name)

    def const(self, t):
        t = re.sub(r'\b(0x[0-9a-fA-F]+|\d+)[uUlL]+\b', r'\1', t.strip())
        t = re.sub(r'\b([A-Za-z_]\w*)\b(?!\')', lambda m: str(self.consts.get(m[1], m[1])) if not m[1].startswith('0x') else m[1], t)
        if re.fullmatch(r'[-+*/()0-9a-fA-Fx\s|&<>~]+', t):
            try:
                return int(eval(t.replace('/', '//')))
            except Exception:
                return None
        return None

    def member(self, T, f):
        s = self.structs.get(T)
        return s.get(f) if s else None

    def laid(self, T):
        """A struct's members where the compiler puts them: [(offset, name, type, dims, the type's size)], or None when that is
        not what its asserts say."""
        if T not in self._laid:
            self._laid[T] = None  # (while it is worked out)
            self._laid[T] = self._lay(T)
        return self._laid[T] and self._laid[T][0]

    def _lay(self, T):
        s = self.structs.get(T)
        if not s or T in self.unions:
            return None
        out, at, most = [], 0, 1
        for f, (t, dims) in s.items():
            if t in SIZE:
                n = al = SIZE[t]
            elif self.laid(t) is None:
                return None
            else:
                n, al = self._laid[t][1:]
            if (T, f) in self.offsets:
                if self.offsets[T, f] < at:
                    return None
                at = self.offsets[T, f]
            at = (at + al - 1) // al * al
            out.append((at, f, t, dims, n))
            many = 1
            for d in dims:
                if d is None:
                    return None
                many *= d
            at += n * many
            most = max(most, al)
        size = (at + most - 1) // most * most
        if T in self.sizes:
            if self.sizes[T] < at:
                return None
            size = self.sizes[T]
            if T in ('Vec4', 'Mat4'):
                most = 16
        return out, size, most

    def size(self, T):
        return SIZE.get(T) or self.sizes.get(T)
