#!/usr/bin/env bash
# Online co-op on one PC (BozoEngine's lockstep, --net-host / --net-join): <players> copies of dc-headless on loopback, from
# the reference state, each with its own pad script and cards. Good: every copy ends on the same RAM (all 64 MB), 0 desyncs.
#   decomp/tools/coop_net.sh <dc-headless.exe> <tag> <players 2-4> <scenario of tools/coop> [frames (55600)] [port (7777)]
#                            [extra dc-headless arguments: --net-loss 5]
# DC_NET_LATE=<seconds>: the guests start from power-on, that long before the host, and run on until it takes them in, as
# players' games do (the host's state then replaces a game that was elsewhere).
set -u
late=${DC_NET_LATE:-}
exe=$1 tag=$2 players=$3 s=$4 frames=${5:-55600} port=${6:-7777}; shift $(($# < 6 ? $# : 6))
here=$(cd "$(dirname "$0")" && pwd -W 2>/dev/null || pwd)
R=${DC_REF_DIR:-D:/DC_Recomp/build}
O=$R/tmp/decomp/$tag; rm -rf "$O"; mkdir -p "$O"
export TMP=$R/tmp TEMP=$R/tmp PS2X_PAD_NO_HOST=1
for n in $(if [ -n "$late" ]; then seq 2 "$players"; echo 1; else seq 1 "$players"; fi); do
    mkdir -p "$O/user$n"; cp -r "$R/re/map/cards" "$O/cards$n"
    pad=$here/coop/$s.$n.pad; [ "$n" = 1 ] && pad=$R/tmp/np/walk.pad
    args=(--pad-script "$pad"); [ -f "$pad" ] || args=()
    if [ "$n" = 1 ]; then args+=(--net-host "$port" --net-players "$players"); else args+=(--net-join "127.0.0.1:$port"); fi
    if [ -z "$late" ] || [ "$n" = 1 ]; then args+=(--load-state "$R/re/map/dun.state" --net-hold); fi
    [ -n "$late" ] && [ "$n" = 1 ] && sleep "$late"
    PS2X_USER_DIR=$O/user$n "$exe" --frames "$frames" --card-dir "$O/cards$n" \
        --cheat-script "$here/coop/$s.cheat" --dump-ram "$O/ram$n.bin" "${args[@]}" "$@" > "$O/$n.log" 2>&1 &
    [ -n "$late" ] || sleep 1.5 # each joins in turn: its pad slot
done
wait
hashes=$(for n in $(seq 1 "$players"); do sha256sum < "$O/ram$n.bin" | cut -c1-16; done)
[ "$(echo "$hashes" | sort -u | wc -l)" = 1 ] && m=same || m=DIFF
echo "$tag $players players, $s: $m" $hashes
grep -hE "desyncs|dc:crash" "$O"/*.log | sed 's/^/    /' | cut -c1-190
