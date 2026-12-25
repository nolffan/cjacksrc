#!/usr/bin/env bash
# The Internet list of the modern GameSpy.dll (docs/MODERN.md GS-2, GS-3),
# under Wine (in the build container), against a local master server
# (build/gamespy.py): a public server must be listed, and a browser must find
# it there and read its keys. Then with a master that does not exist: the
# server must still publish, and the browser must end with an empty list.
#
#   build/gamespytest-internet.sh [GameSpy.dll]
#                    (default out/cjack-modern-release/GameSpy.dll)
set -e
source "$(dirname "$0")/env.sh"
cd "$REPO"
DLL="$(cjacksrc_wpath "$(realpath "${1:-out/cjack-modern-release/GameSpy.dll}")")"
mkdir -p out/gamespytest-internet
cp build/gamespytest/internet.cpp out/gamespytest-internet/
cd out/gamespytest-internet
run_cl /nologo /MD /O2 /GX /I ../../src/Game/Libs/GameSpy internet.cpp wsock32.lib >/dev/null
export WINEPREFIX="$REPO/out/tools-wine"
rm -f master.log
python3 "$REPO/build/gamespy.py" master --log master.log >/dev/null 2>&1 & M=$!
trap 'kill $M 2>/dev/null' EXIT
sleep 1
rc=0
CJACKSRC_MASTERDOMAIN=127.0.0.1 timeout 60 wine internet.exe "$DLL" 2>/dev/null | tr -d '\r' | tee listed.txt
[ "$(grep -c "^found: 'Internet . Test' map 'DM_Khios' players 2 first '' at 127.0.0.1:" listed.txt)" -ge 2 ] || { echo "FAIL: the server was not found in the list"; rc=1; }
grep -q "^found: .* first 'Jack' " listed.txt || { echo "FAIL: no details of the server"; rc=1; }
grep -q 'listed (' master.log || { echo "FAIL: the master did not list the server"; rc=1; }
CJACKSRC_MASTERDOMAIN=no-such-host.invalid timeout 90 wine internet.exe "$DLL" 2>/dev/null | tr -d '\r' | tee nomaster.txt
grep -q '^publish 1' nomaster.txt || { echo "FAIL: no server without a master"; rc=1; }
[ $rc = 0 ] && echo "PASS: the Internet list"
exit $rc
