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
# DC_COVERAGE_ARGS="--language fr" runs every scenario with those dc-headless arguments too.
# DC_COVERAGE_SIDE=check runs every scenario in check mode in place of on, its checks and failures, its first mismatches
# and any fault under each line. The hashes and clocks then say nothing (a checked routine makes no stop, so events land
# elsewhere: a run may part from none): what counts is no failure and the last frame reached.
# DC_COVERAGE_NONE=<tag>: the none side taken from that earlier suite's runs (their lines and logs) instead of run again:
# none mode runs none of decomp/src, so its runs only change with the engine or the generated code (run the whole suite
# again after a bump). The runs start longest first (by that tag's logs) and a run starts as soon as one ends.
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
# DC_COVERAGE_ARGS: more dc-headless arguments for every scenario run ("--language fr": a boot scenario in French).
extra=(${DC_COVERAGE_ARGS:-})
base=${DC_COVERAGE_NONE:-}
side=${DC_COVERAGE_SIDE:-on}
modes=(none $side); [ -n "$base" ] && modes=($side)
# Longest first: the earlier suite's run times (its log's last write less its creation), so the long runs don't end last.
if [ -n "$base" ]; then
    mapfile -t names < <(for s in "${names[@]}"; do
        l=$O/$base-none-$s.log
        echo "$(( $(stat -c %Y "$l" 2>/dev/null || echo 0) - $(stat -c %W "$l" 2>/dev/null || echo 0) )) $s"
    done | sort -rn | cut -d' ' -f2)
fi
for s in "${names[@]}"; do
    for v in "${modes[@]}"; do
        while [ "$(jobs -rp | wc -l)" -ge "$jobs" ]; do wait -n; done
        if [ -f "$here/coverage/$s.boot" ]; then
            read -r src boot < "$here/coverage/$s.boot"
            cards=$O/$tag-cards-$src-cards; [ "$src" = - ] && cards=$R/re/map/cards
            (DC_DECOMP=$v DC_REF_BOOT=1 DC_REF_CARDS=$cards bash "$here/ref.sh" "$exe" \
                "$tag-$v-$s" "$boot" --pad-script "$here/coverage/$s.pad" "${extra[@]}" > "$O/$tag-$v-$s.line") &
        else
            pad=$here/coverage/$s.pad; [ -f "$pad" ] || pad=$here/coverage/wander.pad
            n_frames=$frames; [ -f "$here/coverage/$s.frames" ] && read -r n_frames < "$here/coverage/$s.frames"
            # A <name>.stub: the kernel's calls with no service stubbed (runtime/dc_coverage_stubs.cpp), for routines
            # the game never calls (libkern: ExecPS2, Exit, the cache's diagnostics).
            (if [ -f "$here/coverage/$s.stub" ]; then export DC_DECOMP_STUB_SYSCALLS=1; fi
             DC_DECOMP=$v DC_REF_PAD=$pad bash "$here/ref.sh" "$exe" "$tag-$v-$s" "$n_frames" \
                --cheat-script "$here/coverage/$s.cheat" "${extra[@]}" > "$O/$tag-$v-$s.line") &
        fi
    done
done
wait
clocks() { grep -h "^\[dc\] frame=" "$1" | cut -d' ' -f2,4; }
ended() { grep -h "end=" "$1" | sed 's/.*end=//' | cut -c1-40; }
none=$tag; [ -n "$base" ] && none=$base
for s in "${names[@]}"; do
    a=$(cut -d' ' -f7 "$O/$none-none-$s.line") b=$(cut -d' ' -f7 "$O/$tag-$side-$s.line")
    [ "$a" = "$b" ] && m=same || m=DIFF
    clk=$(paste -d' ' <(clocks "$O/$none-none-$s.log") <(clocks "$O/$tag-$side-$s.log") |
          awk '$1 != $3 || $2 != $4 {n++; if (!f) f = $1} END {print n + 0, f}')
    printf '%-12s %s  none %s  '$side' %s  clock-diffs %s | %s | %s\n' "$s" "$m" "$a" "$b" "$clk" \
        "$(ended "$O/$none-none-$s.log")" "$(ended "$O/$tag-$side-$s.log")"
    if [ "$side" = check ]; then
        grep -h "\] check:" "$O/$tag-check-$s.log" | sed 's/.*called, /             /; s/, [0-9]* with VU0.*//'
        grep -hE "MISMATCH|two minutes|\] a game frame ended|\[dc:crash\]|unseen" "$O/$tag-check-$s.log" | head -5 | cut -c1-200
    fi
done
