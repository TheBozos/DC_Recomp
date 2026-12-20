"""Rename a view's member: records.h's declaration and asserts, and every use in src, through nested paths too.

python -I tools/rename.py <records.h> <src dir> T old new ["new description"]

A use is a DC_FIELD / DC_MEMBER / DC_ELEMENT whose member path passes through T's member `old` (`DC_FIELD(T, old, ...)`,
`DC_MEMBER(CDngStatusData, charaWeapons[1].weapons[2].old, ...)` where weapons are T's). With a description, the
member's comment becomes `+ 0xNN: <description>`.
"""
import glob
import os
import re
import sys

MACRO = re.compile(r'DC_(FIELD|MEMBER|ELEMENT)\((\w+), ([\w.\[\]]+)')


def structs(text):
    """{struct: {member: type}} from records.h's views."""
    out = {}
    for m in re.finditer(r'\n    struct (\w+)\n    \{\n(.*?)\n    \};', text, re.S):
        out[m.group(1)] = {f.group(2): f.group(1) for f in
                           re.finditer(r'^\s+(\w+) (\w+)(?:\[\d+\])*;', m.group(2), re.M)}
    return out


def main(records, src, T, old, new, desc=None):
    text = open(records, encoding='utf-8').read()
    views = structs(text)
    if old not in views.get(T, {}):
        sys.exit(f'{T} has no member {old}')
    if new in views[T]:
        sys.exit(f'{T} already has a member {new}')
    # the declaration and the asserts
    body = re.search(r'\n    struct %s\n    \{\n(.*?)\n    \};' % T, text, re.S)
    decl = re.compile(r'^(\s+\w+ )%s((?:\[\d+\])*; // \+ 0x[0-9A-Fa-f]+)(:[^\n]*)?$' % re.escape(old), re.M)
    part, n = decl.subn(lambda m: m.group(1) + new + m.group(2) + (': ' + desc if desc else (m.group(3) or '')),
                        body.group(1))
    assert n == 1, (T, old, n)
    text = text[:body.start(1)] + part + text[body.end(1):]
    text = re.sub(r'offsetof\(%s, %s\)' % (T, re.escape(old)), f'offsetof({T}, {new})', text)
    open(records, 'w', encoding='utf-8', newline='\n').write(text)

    def fix(m):
        t, path = m.group(2), m.group(3)
        parts = path.split('.')
        cur = t
        for i, p in enumerate(parts):
            name = re.match(r'\w+', p).group(0)
            if cur == T and name == old:
                parts[i] = new + p[len(name):]
            cur = views.get(cur, {}).get(name)
            if cur is None:
                break
        return f'DC_{m.group(1)}({t}, {".".join(parts)}'

    count = 0
    for f in sorted(glob.glob(os.path.join(src, '*.cpp'))):
        s = open(f, encoding='utf-8').read()
        s2 = MACRO.sub(fix, s)
        if s2 != s:
            count += sum(a != b for a, b in zip(MACRO.findall(s), MACRO.findall(s2)))
            open(f, 'w', encoding='utf-8', newline='\n').write(s2)
    print(f'{T}::{old} -> {new}: {count} uses')


if __name__ == '__main__':
    main(*sys.argv[1:])
