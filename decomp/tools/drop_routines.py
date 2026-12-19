"""Removes DC's own routines that BozoEngine's shared library now answers (decomp/README.md, "Shared library routines").

Reads the DC_SHARED lines of decomp/src/shared.cpp and deletes, from the given sources, each listed address's
DC_ROUTINE block: the comment lines right before it, the routine itself (to its closing brace at the macro's indent,
or its own line when it is one) and the DC_RESUMES / DC_WAITS / DC_REPLACED lines that follow it for that address.

    python -I decomp/tools/drop_routines.py decomp/src/shared.cpp decomp/src/clib.cpp decomp/src/syslib.cpp ...

Prints what it removed per file, and every listed address it found in none of them.
"""
import pathlib
import re
import sys

shared = pathlib.Path(sys.argv[1]).read_text(encoding="utf-8")
want = {int(a, 16) for a in re.findall(r"^DC_SHARED\((0x[0-9a-f]+),", shared, re.M)}
found = set()
start = re.compile(r"^(\s*)DC_ROUTINE\((0x[0-9a-fA-F]+),")
after = re.compile(r"^\s*DC_(RESUMES|WAITS|REPLACED)\((0x[0-9a-fA-F]+)\b")

for name in sys.argv[2:]:
    path = pathlib.Path(name)
    raw = path.read_bytes().decode("utf-8")
    nl = "\r\n" if "\r\n" in raw else "\n"
    lines = raw.split(nl)
    out, i, removed = [], 0, 0
    while i < len(lines):
        m = start.match(lines[i])
        if not m or int(m.group(2), 16) not in want:
            out.append(lines[i])
            i += 1
            continue
        indent, address = m.group(1), int(m.group(2), 16)
        found.add(address)
        removed += 1
        while out and out[-1].strip().startswith("//") and out[-1].startswith(indent + "//"):
            out.pop()  # its comment
        j = i + 1
        if "{" in lines[i] and lines[i].count("{") == lines[i].count("}"):
            pass  # a one-line routine: `DC_ROUTINE(...) { ... }`
        else:
            while j < len(lines) and lines[j] != indent + "}":
                j += 1
            if j == len(lines):
                sys.exit(f"{name}: no closing brace for 0x{address:06x}")
            j += 1
        while j < len(lines):
            a = after.match(lines[j])
            if not a or int(a.group(2), 16) != address:
                break
            while not lines[j].rstrip().endswith(";"):  # a DC_RESUMES over several lines
                j += 1
            j += 1
        if j < len(lines) and not lines[j].strip() and out and not out[-1].strip():
            j += 1  # one blank line between neighbours, not two
        i = j
    path.write_bytes(nl.join(out).encode("utf-8"))
    print(f"{name}: {removed} routines removed")

missing = sorted(want - found)
if missing:
    print(f"{len(missing)} listed addresses in none of the files: " + " ".join(f"0x{a:06x}" for a in missing))
