# cc.sh <log> [exe]: compile the sources as they are; with a name, link and copy the exe
export TMPDIR=D:/DC_Recomp/build/tmp TMP=D:/DC_Recomp/build/tmp TEMP=D:/DC_Recomp/build/tmp PATH=/c/msys64/ucrt64/bin:$PATH
cmake --build build/coop --target dc_decomp -j 12 -- -k 0 > build/pending/read/$1.log 2>&1 < /dev/null; grep -cE "error:" build/pending/read/$1.log
grep -E "error:" build/pending/read/$1.log | sort -u | sed -E 's/^.*decomp-a3a358.//; s/dc::decomp:://g' | awk -F: '{print $1}' | sort | uniq -c | sort -nr | head -20
grep -E "error:" build/pending/read/$1.log | sort -u | sed -E 's/^.*decomp-a3a358.//; s/dc::decomp:://g' | awk -F'error:' '!s[$2]++' | cut -c1-230 | head -${ERRS:-60}
grep -q "error:" build/pending/read/$1.log && exit 1
[ -n "$2" ] || exit 0
cmake --build build/coop --target dc-headless -j 12 > build/pending/read/$1.link 2>&1 < /dev/null || { grep -hE "error|undefined" build/pending/read/$1.link | cut -c1-230 | head -20; echo "BUILD FAILED: no new exe"; exit 1; }
cp build/coop/dc-headless.exe build/coop/$2.exe && echo "built $1: $(sha256sum < build/coop/dc-headless.exe | cut -c1-12)"
