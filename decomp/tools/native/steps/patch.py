def one(path, *ps):
    t = open(path, encoding='utf-8', newline='').read()
    r = '\r\n' in t
    t = t.replace('\r\n', '\n')
    for a, b, *n in ps:
        assert t.count(a) == (n[0] if n else 1), (t.count(a), a[:80])
        t = t.replace(a, b)
    open(path, 'w', encoding='utf-8', newline='').write(t.replace('\n', '\r\n') if r else t)


def save(p, text):
    import time
    for i in range(40):  # (git or an editor may hold it a moment)
        try:
            with open(p, 'w', encoding='utf-8', errors='surrogateescape', newline='\n') as f:
                f.write(text)
            return
        except OSError:
            time.sleep(0.2)
    raise OSError(p)
