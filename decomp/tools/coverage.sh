#!/usr/bin/env bash
# The coverage suite (decomp/README.md, "Verifying"): every scenario of decomp/tools/coverage (a cheat script warping
# from the reference state to a dungeon, a town, a chapter, the georama or the world map, then the same pad script,
# wander.pad, unless the scenario has its own: save.pad saves to the memory card from the town's menu) run to <frames>
# in none and in on mode (a <name>.frames holding another count runs that long: opening.frames). A scenario with a
# <name>.boot instead ("<scenario> <frames>": load.boot) boots from power-on with its pad script for that many frames,
# on the cards another scenario's none run left (made first: a save is game data, never in the repo), or on the
# reference cards ("-": newgame.boot). One line a scenario: the masked RAM hashes side by side (same or DIFF), the frame
# ends whose EE clock differs (their count, the first), and how each run ended.
#   decomp/tools/coverage.sh <dc-headless.exe> <tag> [frames (58200)] [jobs (8)] [scenario...]
set -u
exe=$1 tag=$2 frames=${3:-58200} jobs=${4:-8}; shift $(($# < 4 ? $# : 4))
here=$(cd "$(dirname "$0")" && pwd -W 2>/dev/null || pwd)
R=${DC_REF_DIR:-D:/DC_Recomp/build}
O=$R/tmp/decomp
names=("$@")
[ ${#names[@]} -eq 0 ] && for f in "$here"/coverage/*.cheat "$here"/coverage/*.boot; do
    names+=("$(basename "${f%.*}")")
done
# The cards a boot scenario starts from: its source scenario's none run, to frame 56,000, its cards kept.
for s in "${names[@]}"; do
    [ -f "$here/coverage/$s.boot" ] || continue
    read -r src _ < "$here/coverage/$s.boot"
    [ "$src" = - ] && continue
    DC_REF_KEEP_CARDS=1 DC_DECOMP=none DC_REF_PAD=$here/coverage/$src.pad bash "$here/ref.sh" "$exe" \
        "$tag-cards-$src" 56000 --cheat-script "$here/coverage/$src.cheat" > /dev/null
done
n=0
for s in "${names[@]}"; do
    for v in none on; do
        if [ -f "$here/coverage/$s.boot" ]; then
            read -r src boot < "$here/coverage/$s.boot"
            cards=$O/$tag-cards-$src-cards; [ "$src" = - ] && cards=$R/re/map/cards
            (DC_DECOMP=$v DC_REF_BOOT=1 DC_REF_CARDS=$cards bash "$here/ref.sh" "$exe" \
                "$tag-$v-$s" "$boot" --pad-script "$here/coverage/$s.pad" > "$O/$tag-$v-$s.line") &
        else
            pad=$here/coverage/$s.pad; [ -f "$pad" ] || pad=$here/coverage/wander.pad
            n_frames=$frames; [ -f "$here/coverage/$s.frames" ] && read -r n_frames < "$here/coverage/$s.frames"
            # A <name>.stub: the kernel's calls with no service stubbed (runtime/dc_coverage_stubs.cpp), for routines
            # the game never calls (libkern: ExecPS2, Exit, the cache's diagnostics).
            (if [ -f "$here/coverage/$s.stub" ]; then export DC_DECOMP_STUB_SYSCALLS=1; fi
             DC_DECOMP=$v DC_REF_PAD=$pad bash "$here/ref.sh" "$exe" "$tag-$v-$s" "$n_frames" \
                --cheat-script "$here/coverage/$s.cheat" > "$O/$tag-$v-$s.line") &
        fi
        n=$((n + 1)); [ $((n % jobs)) -eq 0 ] && wait
    done
done
wait
clocks() { grep -h "^\[dc\] frame=" "$1" | cut -d' ' -f2,4; }
ended() { grep -h "end=" "$1" | sed 's/.*end=//' | cut -c1-40; }
for s in "${names[@]}"; do
    a=$(cut -d' ' -f7 "$O/$tag-none-$s.line") b=$(cut -d' ' -f7 "$O/$tag-on-$s.line")
    [ "$a" = "$b" ] && m=same || m=DIFF
    clk=$(paste -d' ' <(clocks "$O/$tag-none-$s.log") <(clocks "$O/$tag-on-$s.log") |
          awk '$1 != $3 || $2 != $4 {n++; if (!f) f = $1} END {print n + 0, f}')
    printf '%-12s %s  none %s  on %s  clock-diffs %s | %s | %s\n' "$s" "$m" "$a" "$b" "$clk" \
        "$(ended "$O/$tag-none-$s.log")" "$(ended "$O/$tag-on-$s.log")"
done
