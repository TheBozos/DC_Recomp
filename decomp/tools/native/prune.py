"""What a source keeps beside its routines and nothing uses any more: the register form's helpers, tables and types."""
import re

TOKEN = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)+\'|[A-Za-z_]\w*|\d[\w\'.]*|(?m:^[ \t]*#)(?:[^\n\\]|\\.)*|\s+?(?=\n[ \t]*#)|\s+|.', re.S)


def items(text, a, b):
    """The declarations between two places of one namespace: (start, end, kind) with their comments; a namespace gives its own."""
    out, at, start = [], a, None
    depth, brace, head = 0, None, a
    for m in TOKEN.finditer(text, a, b):
        t = m[0]
        if t.isspace():
            if start is None and t.count('\n') > 1:
                head = m.end()  # a comment on its own is nobody's
            continue
        if t.startswith(('//', '/*')) and start is None:
            continue
        if t.lstrip().startswith('#'):
            if start is None:
                head = m.end()
            continue
        if start is None:
            start, depth, brace = m.start(), 0, None
        if t in '([{':
            if t == '{' and depth == 0:
                brace = m.start()
                if re.match(r'(?:inline )?namespace\b', text[start:brace]):
                    j, d = m.end(), 1
                    for n in TOKEN.finditer(text, m.end(), b):
                        d += {'{': 1, '}': -1}.get(n[0], 0)
                        if d == 0:
                            j = n.start()
                            break
                    out.append((start, j + 1, ('namespace', brace + 1, j)))
                    return out + items(text, j + 1, b)
            depth += 1
        elif t in ')]}':
            depth -= 1
            if t == '}' and depth == 0 and brace is not None:
                h = text[start:brace]
                if re.search(r'\)\s*(?:const|noexcept)?\s*(?:->[^{;]*)?$', re.sub(r'//[^\n]*', '', h)) or h.startswith('DC_'):  # a function's end
                    out.append((head, m.end(), text[start:m.end()]))
                    start, head = None, m.end()
        elif t == ';' and depth == 0:
            out.append((head, m.end(), text[start:m.end()]))
            start, head = None, m.end()
        elif depth == 0 and t not in ('=', ',') and False:
            pass
    return out


def plain(t):
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:[^"\\\n]|\\.)*"', '', t, flags=re.S)


def names(t):
    """What a declaration names, or None for one that stays whatever uses it."""
    t = plain(t).strip()
    if t.startswith(('DC_', 'static_assert', 'using namespace', 'extern', 'friend')):
        return None
    m = re.match(r'(?:template\s*<.*?>\s*)?(?:struct|class|union)\s+(?:alignas\(\w+\)\s+)?(\w+)\s*(?:final\s*)?(?::[^{]*)?\{', t, re.S)
    if m:
        after = t[t.rindex('}') + 1:]
        return {m[1]} | set(re.findall(r'\b[A-Za-z_]\w*\b(?=\s*[\[,;={])', after))
    m = re.match(r'enum(?:\s+(?:class|struct))?(?:\s+(\w+))?(?:\s*:\s*\w+)?\s*\{(.*)\}', t, re.S)
    if m:
        if m[1] and re.match(r'enum\s+(?:class|struct)', t):
            return {m[1]}
        return ({m[1]} if m[1] else set()) | set(re.findall(r'(?:^|,)\s*(\w+)', m[2]))
    m = re.match(r'using\s+(\w+)\s*=', t)
    if m:
        return {m[1]}
    h = re.sub(r'<[^<>]*>', '', re.sub(r'<[^<>]*>', '', t))
    m = re.match(r'(?:template\s+)?[\w:&*\s\[\]]*?[&*\s](\w+)\s*\(', h)
    k = re.search(r'[=({;]', h)
    if m and k and h[k.start()] == '(' and 'operator' not in h[:k.start()]:
        return {m[1]}
    if re.match(r'(?:(?:static|inline|constexpr|const|constinit)\s+)+', h):  # variables: a, b = 1, c[] = {...};
        out, d = set(), 0
        for x in TOKEN.finditer(h):
            if x[0] in '([{':
                d += 1
            elif x[0] in ')]}':
                d -= 1
            elif d == 0 and re.match(r'[A-Za-z_]\w*$', x[0]) and re.match(r'\s*(?:[=,;{]|\[)', h[x.end():]):
                out.add(x[0])
        return out or None
    return None


def prune(text, elsewhere=frozenset()):
    """The text without what nothing it keeps mentions; `elsewhere`: the names other files mention."""
    flat = []

    private = set()

    def gather(its, hidden=False):
        for a, b, t in its:
            if type(t) is tuple:
                gather(items(text, t[1], t[2]), hidden or re.match(r'namespace\s*\{', text[a:t[1]]) is not None)
            else:
                if hidden:
                    private.add(len(flat))
                flat.append((a, b, t, names(t)))
    gather(items(text, 0, len(text)))
    funcs = {x for _, _, t, n in flat for x in n or () if re.search(rf'\b{x}\s*\([^=]*$', plain(t)[:plain(t).find('{')] if '{' in t else '')}

    def mentions(t):
        t, routine = plain(t), t.startswith(('DC_FUNCTION', 'DC_OVERLAY_FUNCTION'))
        w = set(re.findall(r'(?<![.>])\b[A-Za-z_]\w*\b', re.sub(r'->', '>>', t)))
        if re.match(r'(?:struct|class|union)\b', t.strip()):  # (its members' names)
            w -= {x for x in w & funcs if not re.search(rf'(?<![.>:])\b{x}\s*\(', t)}
        if routine:  # (a local of its own may have a helper's name: those are called)
            w -= {x for x in w & funcs if not re.search(rf'(?<![.>:])\b{x}\s*(?:\(|<[\w:, ]+>\s*\()', t)}
            w -= {x for x in w & funcs if re.search(rf'\bauto {x} = \[', t)}
        return w
    words = [mentions(t) for _, _, t, _ in flat]
    by = {}
    for i, (_, _, _, n) in enumerate(flat):
        for x in n or ():
            by.setdefault(x, []).append(i)
    asserts = {i for i, (_, _, t, n) in enumerate(flat) if n is None and t.startswith('static_assert')}
    live = {i for i, (_, _, t, n) in enumerate(flat) if n is None and i not in asserts or n and n & elsewhere and i not in private}
    todo = list(live)
    for m in re.finditer(r'\n[ \t]*#(?:[^\n\\]|\\.|\\\n)*', text):  # what the macros mention
        todo += [i for x in re.findall(r'\b[A-Za-z_]\w*\b', m[0]) for i in by.get(x, ()) if i not in live and not live.add(i)]
    while todo:
        i = todo.pop()
        for x in words[i]:
            for j in by.get(x, ()):
                if j not in live:
                    live.add(j)
                    todo.append(j)
    known = {x for i, (_, _, _, n) in enumerate(flat) if i not in live for x in n or ()} - {x for i in live for x in flat[i][3] or ()}
    drop = [flat[i] for i in range(len(flat)) if i not in live and (i not in asserts or words[i] & known)]
    for a, b, t, n in sorted(drop, reverse=True):
        while text[a:a + 1] in ' \t':
            a += 1
        text = text[:a].rstrip(' ') + text[b:]
    text = re.sub(r'\n[ \t]*namespace\s*(?:\w+\s*)?\{\s*\}(?:[ \t]*//[^\n]*)?', '', text)
    text = re.sub(r'\{\n\s*\n', '{\n', re.sub(r'\n(?:[ \t]*\n){2,}', '\n\n', text))
    return text, len(drop)
