# all.sh <log> [exe]: signatures, kinds, write, compile, link
export TMPDIR=D:/DC_Recomp/build/tmp TMP=D:/DC_Recomp/build/tmp TEMP=D:/DC_Recomp/build/tmp NATIVE_FROM=$PWD/build/pending/src0 NATIVE_HEADERS=$PWD/build/pending/inc0
P=/c/Users/thoma/AppData/Local/Python/pythoncore-3.14-64/python.exe
$P -I decomp/tools/native/native.py build/coop/dc_gen --signatures < /dev/null 2>&1 | grep -E "PY |Error|virtual"
$P -I decomp/tools/native/native.py build/coop/dc_gen --kinds < /dev/null 2>&1 | grep -E "fields used|Error"
bash build/pending/read/wo.sh kinds
bash build/pending/read/cc.sh "$@"
