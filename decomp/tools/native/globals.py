"""The game's data by the names its symbols give it (globals.h): GamePad, not 0x1cbc540; and the compiler's own constants (the
literal pool no symbol names) by their values."""
import bisect
import re
import struct

from layout import SIZE

GP = 0x2a97f0
C = {'u8': 'uint8_t', 'i8': 'int8_t', 'u16': 'uint16_t', 'i16': 'int16_t', 'u32': 'uint32_t', 'i32': 'int32_t', 'f32': 'float', 'u64': 'uint64_t',
     'i64': 'int64_t', 'q': 'Quad', 'b': 'bool'}


class Elf:
    def __init__(self, path):
        self.d = d = open(path, 'rb').read()
        sh = struct.unpack_from('<I', d, 32)[0]
        n = struct.unpack_from('<H', d, 48)[0]
        S = [struct.unpack_from('<10I', d, sh + 40 * i) for i in range(n)]
        ph, m = struct.unpack_from('<I', d, 28)[0], struct.unpack_from('<H', d, 44)[0]
        P = [struct.unpack_from('<5I', d, ph + 32 * i) for i in range(m)]
        self.load = [(p[2], p[1], p[4]) for p in P if p[0] == 1 and p[4]]
        self.data = {}  # address -> (name, size)
        code = []
        text = lambda st, a: d[st[4] + a:d.index(b'\0', st[4] + a)].decode('latin1')
        for s in S:
            if s[1] == 2:
                for o in range(s[4], s[4] + s[5], 16):
                    a, v, z, i, _, _ = struct.unpack_from('<IIIBBH', d, o)
                    if i & 15 == 2:
                        code.append((v, z))
                    elif v and i & 15 in (0, 1):
                        name = text(S[s[6]], a)
                        old = self.data.get(v)
                        if name and (not old or old[0].startswith('@') or z > old[1]):
                            self.data[v] = (name, z)
        self.code = code

    def word(self, a, n=4):
        for v, o, z in self.load:
            if v <= a and a + n <= v + z:
                return int.from_bytes(self.d[o + a - v:o + a - v + n], 'little')
        return None

    def string(self, a):
        for v, o, z in self.load:
            if v <= a < v + z:
                i = o + a - v
                j = self.d.find(b'\0', i, i + 64)
                s = self.d[i:j] if j > i else b''
                if 1 <= len(s) <= 48 and all(32 <= c < 127 or c == 10 for c in s):
                    return s.decode('ascii').replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n')
        return None

    def written(self):
        """The addresses a store reaches from gp."""
        out = set()
        for v, z in self.code:
            for a in range(v, v + z, 4):
                w = self.word(a)
                if w and w >> 21 & 31 == 28 and w >> 26 in (0x28, 0x29, 0x2b, 0x3f, 0x1f, 0x39, 0x2a, 0x2e, 0x2c, 0x2d):
                    out.add(GP + ((w & 0xffff) ^ 0x8000) - 0x8000)
        return out


def literals(elf):
    """{address: bytes' reader} of the pool gp reaches first: read by name of nobody, written by nothing."""
    names = sorted(a for a in elf.data if a >= GP - 0x8000)
    end = names[0]
    bad = elf.written()
    return {a for a in range(GP - 0x8000, end, 4) if a not in bad}


RESERVED = {'main', 'near', 'far', 'small', 'errno', 'stdin', 'stdout', 'stderr', 'environ', 'min', 'max', 'signal', 'i', 'w', 'self', 'frame'}


def choose(votes, T, elfs, taken, known):
    """{module: {address: [name, type, size]}}: the symbols' names, each the type its uses give it."""
    seen = {}
    for v, (t, _) in T.views.items():
        a = T.consts.get('k' + v[0].upper() + v[1:])
        if a and t:
            seen[a] = t
    out, given = {}, set(taken)
    for m in ('dc', 'dun', 'title'):
        d = out[m if m != 'dc' else ''] = {}
        every = sorted(elfs[m].data)
        for i, a in enumerate(every):
            name, size = elfs[m].data[a]
            vt = re.match(r'__vt__(\d+)(\w+)$', name)
            if name[0] in '@.$*' or not 0x240000 <= a < 0x2000000 or name[0] == '_' and not vt and not size:
                continue  # (the compiler's own, the linker's)
            n = re.sub(r'\W', '_', re.sub(r'\$\d+$', '', name))
            if vt:
                n = vt[2][:int(vt[1])] + 'Vtable'
            elif not re.match(r'[A-Za-z]', n):
                n = 'g' + n if n.startswith('_') else 'g_' + n
            v = {x.replace('decomp::', ''): c for x, c in votes.get(f'&{m if m != "dc" else ""}:{a:#x}', {}).items()}
            v = {x: c for x, c in v.items() if x in SIZE or x in known}
            if vt:
                v = {vt[2][:int(vt[1])] + 'Vtbl': 1} if vt[2][:int(vt[1])] + 'Vtbl' in known else {'u32': 1}
                size = max(size, T.size(next(iter(v))) or 0)
            if size:  # (a record the table is only a part of)
                v = {x: c for x, c in v.items() if (T.size(x) or 0) <= size}
            t = seen.get(a) if T.size(seen.get(a) or '') and (not size or T.size(seen[a]) <= size) else None
            if v and not t:
                t = max(v, key=lambda x: (v[x] * (1 if x in SIZE else 3), x))
            t = t or {1: 'u8', 2: 'i16', 4: 'u32', 8: 'u64', 16: 'q'}.get(size, 'u8')
            if size and (T.size(t) or 0) > size:
                t = {1: 'u8', 2: 'i16', 4: 'u32', 8: 'u64', 16: 'q'}.get(size, 'u8')
            if n in given or n in RESERVED or n in T.structs:
                k = 2
                b = n = 'g_' + n if n in taken or n in RESERVED or n in T.structs else {'dc': '', 'dun': 'dun', 'title': 'title'}[m] + (n[0].upper() + n[1:] if m != 'dc' else n)
                while n in given:
                    n, k = f'{b}_{k}', k + 1
            given.add(n)
            d[a] = [n, t, size or (every[i + 1] - a if i + 1 < len(every) else 4)]
    return out


class Globals:
    def __init__(self, table, module, elfs, pool):
        self.at = {}
        for m in ('', 'title', 'dun') if module != 'title' else ('', 'dun', 'title'):
            if module and m and m != module:
                continue  # (the two overlays share their addresses)
            self.at.update({int(a): v for a, v in table.get(m, {}).items()})
        self.starts = sorted(self.at)
        self.elf, self.over, self.pool = elfs['dc'], elfs.get(module), pool
        self.used = set()

    def find(self, a):
        """(start, name, type, size) of what holds an address."""
        i = bisect.bisect(self.starts, a) - 1
        if i < 0:
            return None
        s = self.starts[i]
        n, t, z = self.at[s]
        return (s, n, t, z) if a < s + z else None

    def after(self, a, far):
        """What starts next after an address, within so many bytes."""
        i = bisect.bisect(self.starts, a)
        if i < len(self.starts) and self.starts[i] - a <= far:
            return (self.starts[i],) + tuple(self.at[self.starts[i]])
        return None

    def exact(self, a):
        v = self.at.get(a)
        return v and (a,) + tuple(v)

    def string(self, a):
        s = self.elf.string(a)
        return s if s is not None or not self.over else self.over.string(a)

    def literal(self, a, n):
        """The value of a word of the literal pool."""
        if a in self.pool and (n == 4 or a + 4 in self.pool):
            return self.elf.word(a, n)
        return None


TEMPORARIES = '''
    // An object made for a call alone, handed over by its address: set2DSprite(packet, texture, Rect(0, 0, 62, 35), ...).
    using Rect = Temporary<IntRect>;
    using Vector = Temporary<FVector>;
'''


def header(table, used):
    out = ['// Dark Cloud decompilation: the game\'s data, by its symbols\' names, each a pointer to it where the game has it.',
           '// Generated by decomp/tools/native/native.py, those the sources mention.', '#pragma once', '', '#include "dc/decomp/records.h"', '',
           'namespace dc::game::data', '{', '    using namespace decomp;', TEMPORARIES]
    for m in ('', 'title', 'dun'):
        for a in sorted(table.get(m, {}), key=int):
            n, t, z = table[m][a]
            if n in used:
                out.append(f'    inline constexpr Pointer<{C.get(t, t)}> {n}{{{int(a):#x}}};' + (f' // the {m} overlay\'s' if m else ''))
    out += ['}', 'namespace dc::game', '{', '    using namespace data;', '}', '']
    return '\n'.join(out)
