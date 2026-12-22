#!/usr/bin/env bash
# The deterministic reference run (decomp/README.md, "Verifying"): dc-headless from a save state with a pad script (or
# from boot),
# PS2X_DETERMINISTIC=1, the RAM dumped after <frames> frames. Prints the RAM hash, and the same hash with the main
# thread's stack masked (the dead frames below sp, which a decompiled routine does not reproduce).
#   decomp/tools/ref.sh <dc-headless.exe> <tag> <frames> [extra dc-headless args]
# Local inputs (not in the repo): DC_REF_DIR (default D:/DC_Recomp/build) holding re/map/dun.state, re/map/cards and
# tmp/np/walk.pad. Output in $DC_REF_DIR/tmp/decomp/<tag> (ram.bin, the log).
set -u
exe=$1 tag=$2 frames=$3; shift 3
R=${DC_REF_DIR:-D:/DC_Recomp/build}
export TMP=$R/tmp TEMP=$R/tmp PS2X_DETERMINISTIC=1
# DC_REF_CARDS=<dir>: other memory cards to start from (a copy; the default re/map/cards).
O=$R/tmp/decomp/$tag; rm -rf "$O" "$O-cards"; mkdir -p "$O"; cp -r "${DC_REF_CARDS:-$R/re/map/cards}" "$O-cards"
# DC_REF_BOOT=1: from power-on with no pad (InitCDFile, the sound's set-up and the opening run there); a pad script
# then goes with the extra arguments (--pad-script FILE).
from=(--load-state "$R/re/map/dun.state" --pad-script "${DC_REF_PAD:-$R/tmp/np/walk.pad}")
[ -n "${DC_REF_BOOT:-}" ] && from=()
"$exe" --frames "$frames" --card-dir "$O-cards" "${from[@]}" --dump-ram "$O/ram.bin" "$@" > "$O.log" 2>&1
code=$?
# DC_REF_KEEP_CARDS=1: the cards kept as the run left them, in <tag>-cards (a save's files to compare).
[ -n "${DC_REF_KEEP_CARDS:-}" ] || rm -rf "$O-cards"
py=${DC_PYTHON:-/c/Users/thoma/AppData/Local/Python/pythoncore-3.14-64/python.exe}
echo "$tag exit $code $("$py" -I "$(dirname "$0")/ramhash.py" "$O/ram.bin")"
