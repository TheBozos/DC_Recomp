#!/usr/bin/env bash
# All the references at once (decomp/README.md, "Verifying"): r3, r2, the town walk and boot, each with the routines on and
# in check mode. Prints each run's hash line, each check's summary and its first mismatches; the expected hashes are
# in the README.
#   decomp/tools/verify.sh <dc-headless.exe> [tag prefix]      (DC_VERIFY_MODES="off on check": which modes; default on check)
set -u
exe=$1 p=${2:-v}
here=$(dirname "$0")
R=${DC_REF_DIR:-D:/DC_Recomp/build}
town="--cheat-script $R/re/decomp/town.cheat"
run() { # tag frames env...
    local tag=$1 frames=$2; shift 2
    if [ "${tag#*-t}" != "$tag" ]; then env "$@" DC_REF_PAD=$R/re/decomp/town.pad bash "$here/ref.sh" "$exe" "$tag" "$frames" $town
    else env "$@" bash "$here/ref.sh" "$exe" "$tag" "$frames"; fi
}
modes=${DC_VERIFY_MODES:-on check}
for v in $modes; do
    run $p-$v-r3 54600 DC_DECOMP=$v > "$R/tmp/decomp/$p-$v-r3.line" &
    run $p-$v-r2 54062 DC_DECOMP=$v > "$R/tmp/decomp/$p-$v-r2.line" &
    run $p-$v-t 57400 DC_DECOMP=$v > "$R/tmp/decomp/$p-$v-t.line" &
    run $p-$v-b 3000 DC_DECOMP=$v DC_REF_BOOT=1 > "$R/tmp/decomp/$p-$v-b.line" &
done
wait
for v in $modes; do for r in r3 r2 t b; do cat "$R/tmp/decomp/$p-$v-$r.line"; done; done
case " $modes " in *" check "*) ;; *) exit 0;; esac
for r in r3 r2 t b; do
    grep -h "\] check:" "$R/tmp/decomp/$p-check-$r.log" | sed "s/^/$r /"
    grep -h MISMATCH "$R/tmp/decomp/$p-check-$r.log" | head -5
done
