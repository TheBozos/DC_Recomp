#!/usr/bin/env bash
# The co-op suite (runtime/dc_coop.cpp): every scenario of decomp/tools/coop (a cheat script, <name>.cheat, and a pad
# script for each player, <name>.2.pad to <name>.4.pad: without one, that player is not there) run with DC_COOP=1 from the
# reference state in none mode (the original code) and in on mode (the decompiled one). One line a scenario: the masked
# RAM hashes side by side, the players' own memory (past the console's 32 MB) with them, the frame ends whose EE clock
# differs, how many of the players joined, and how each run ended.
#   decomp/tools/coop.sh <dc-headless.exe> <tag> [frames (55600)] [jobs (6)] [scenario...]
set -u
exe=$1 tag=$2 frames=${3:-55600} jobs=${4:-6}; shift $(($# < 4 ? $# : 4))
here=$(cd "$(dirname "$0")" && pwd -W 2>/dev/null || pwd)
O=${DC_REF_DIR:-D:/DC_Recomp/build}/tmp/decomp
names=("$@")
[ ${#names[@]} -eq 0 ] && for f in "$here"/coop/*.cheat; do names+=("$(basename "${f%.*}")"); done
for s in "${names[@]}"; do
    pads=()
    for n in 2 3 4; do [ -f "$here/coop/$s.$n.pad" ] && pads+=(--pad-script "$n=$here/coop/$s.$n.pad"); done
    for v in none on; do
        while [ "$(jobs -rp | wc -l)" -ge "$jobs" ]; do wait -n; done
        (DC_COOP=1 DC_DECOMP=$v bash "$here/ref.sh" "$exe" "$tag-$v-$s" "$frames" --cheat-script "$here/coop/$s.cheat" \
            "${pads[@]}" > "$O/$tag-$v-$s.line") &
    done
done
wait
clocks() { grep -h "^\[dc\] frame=" "$1" | cut -d' ' -f2,4; }
ended() { grep -h "end=" "$1" | sed 's/.*end=//' | cut -c1-40; }
for s in "${names[@]}"; do
    a=$(cut -d' ' -f7,9 "$O/$tag-none-$s.line") b=$(cut -d' ' -f7,9 "$O/$tag-on-$s.line")
    [ -n "$a" ] && [ "$a" = "$b" ] && m=same || m=DIFF
    clk=$(paste -d' ' <(clocks "$O/$tag-none-$s.log") <(clocks "$O/$tag-on-$s.log") |
          awk '$1 != $3 || $2 != $4 {n++; if (!f) f = $1} END {print n + 0, f}')
    printf '%-10s %s  none %s  on %s  clock-diffs %s | %s | %s | %s\n' "$s" "$m" "$a" "$b" "$clk" \
        "$(cut -d' ' -f10- "$O/$tag-on-$s.line")" "$(ended "$O/$tag-none-$s.log")" "$(ended "$O/$tag-on-$s.log")"
done
