# wo.sh [kinds]: write every source again (no compile), and count what is still raw
export TMPDIR=D:/DC_Recomp/build/tmp TMP=D:/DC_Recomp/build/tmp TEMP=D:/DC_Recomp/build/tmp NATIVE_FROM=$PWD/build/pending/src0 NATIVE_HEADERS=$PWD/build/pending/inc0
P=/c/Users/thoma/AppData/Local/Python/pythoncore-3.14-64/python.exe
[ "$1" = kinds ] && $P -I decomp/tools/native/native.py build/coop/dc_gen --kinds < /dev/null 2>&1 | cut -c1-200
$P -I decomp/tools/native/native.py build/coop/dc_gen --write < /dev/null > build/pending/read/wo.rep 2>&1; head -12 build/pending/read/wo.rep | cut -c1-160
$P -I build/pending/read/pr.py -w < /dev/null | tail -1; $P -I build/pending/read/post.py < /dev/null | tail -1
for p in 'Pointer<[A-Za-z0-9_]*>\(' 'uint32_t>\(' '\.as<' 'self\.as<' 'int\(' '(Member|Element)\('; do echo "$p: $(grep -E -h -o -- "$p" decomp/src/*.cpp | wc -l)"; done
