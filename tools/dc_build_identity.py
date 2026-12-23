#!/usr/bin/env python3
"""The build's identity for online co-op (NetplayOptions::buildHash): the same for every player's build of one release.

Each player's launcher compiles the game on their own PC, so the programs' bytes differ (their folders and the link's time
are in them) and cannot be compared. What makes two builds run alike is: the port's sources, the compiler and the kind of
build. (The engine's version, the port's and the platform are compared by the session itself; the disc's program by the
build, which takes only one.)

    dc_build_identity.py <source folder> <out header> <compiler and build type, any text>
"""
import hashlib
import os
import sys

FOLDERS = ('runtime', 'decomp/core', 'decomp/include', 'decomp/src', 'recomp')
FILES = ('CMakeLists.txt', 'VERSION', 'cmake/bozo_engine.json')


def sources(root):
    for folder in FOLDERS:
        for path, folders, names in os.walk(os.path.join(root, folder)):
            for name in names:
                yield os.path.relpath(os.path.join(path, name), root).replace(os.sep, '/')
    for name in os.listdir(os.path.join(root, 'tools')):
        if name.startswith('dc_') and name.endswith('.py'):  # the code's generators
            yield 'tools/' + name
    yield from FILES


def identity(root, build):
    digest = hashlib.sha256(build.encode('utf-8'))
    for name in sorted(sources(root)):
        with open(os.path.join(root, name), 'rb') as f:
            data = f.read().replace(b'\r\n', b'\n')  # a checkout's line ends, a release's
        digest.update(b'\0%s\0%d\0' % (name.encode('utf-8'), len(data)))
        digest.update(data)
    return digest.hexdigest()[:16]


def main():
    root, out, build = sys.argv[1:4]
    text = '#pragma once\n// tools/dc_build_identity.py: %s\n#define DC_BUILD_IDENTITY 0x%sull\n' % (build, identity(root, build))
    try:
        with open(out, encoding='utf-8') as f:
            if f.read() == text:
                return  # unchanged: nothing is compiled again
    except OSError:
        pass
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        f.write(text)


if __name__ == '__main__':
    main()
