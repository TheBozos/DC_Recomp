# jk.sh <tag> <seconds> <scenario...>: on mode twice, with two junk words, against rd0's none (real differences only)
export TMPDIR=D:/DC_Recomp/build/tmp TMP=D:/DC_Recomp/build/tmp TEMP=D:/DC_Recomp/build/tmp PATH=/c/msys64/ucrt64/bin:$PATH
t=$1 s=$2; shift 2
(sleep $s; bash build/pending/read/stop.sh) > /dev/null 2>&1 & k=$!
for j in a:00000000 b:41235a71; do
  DC_STACK_JUNK=${j#*:} DC_COVERAGE_NONE=rd0 bash decomp/tools/coverage.sh ${EXE:-build/coop/dc-headless-t.exe} $t${j%%:*} 58200 6 "$@" > build/pending/read/$t${j%%:*}.out 2>&1 &
  w="$w $!"
done
wait $w; kill $k 2>/dev/null
for x in "$@"; do
  echo "$x: $(grep -h "^$x " build/pending/read/${t}a.out build/pending/read/${t}b.out | grep -o "clock-diffs [0-9 ]*" | tr '\n' ' ')$(/c/Users/thoma/AppData/Local/Python/pythoncore-3.14-64/python.exe -I decomp/tools/junk.py rd0-none-$x ${t}a-on-$x ${t}b-on-$x ${LINES_:-8} < /dev/null)"
done
