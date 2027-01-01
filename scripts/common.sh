# Sourced by the other scripts. Resolves the repo root and tool paths.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
export PATH="/c/msys64/ucrt64/bin:$HOME/.local/share/mise/shims:$PATH"

GAME_DIR="$ROOT/game"
ELF="$GAME_DIR/SCUS_971.11"
TOOLS_BUILD="${TOOLS_BUILD:-$ROOT/build/bozo-tools}"
GAME_BUILD="${GAME_BUILD:-$ROOT/build/bozo}"
# The PC is shared with other ports' builds: at most 8 jobs, below normal priority (what this shell starts inherits it).
JOBS="${JOBS:-6}"
[ -r "/proc/$$/winpid" ] && powershell.exe -NoProfile -Command \
    "(Get-Process -Id $(cat "/proc/$$/winpid")).PriorityClass='BelowNormal'" </dev/null >/dev/null 2>&1 || true

# Native executables carry .exe on Windows (MSYS2).
EXE=""
case "$(uname -s)" in MINGW*|MSYS*|CYGWIN*) EXE=".exe" ;; esac

# GCC needs a temporary folder; a shell started without TMP/TEMP sends it to C:\Windows (refused).
if [ -z "${TMP:-}" ] || [ -z "${TEMP:-}" ]; then
    mkdir -p "$ROOT/build/tmp"
    export TMP="$ROOT/build/tmp" TEMP="$ROOT/build/tmp"
fi

# BozoEngine: BOZO_ENGINE_DIR (a checkout, for engine work not released yet), else the release cmake/bozo_engine.json
# pins, fetched into BozoEngine/ (nothing is downloaded while BozoEngine/.release matches the pin).
ENGINE="${BOZO_ENGINE_DIR:-$ROOT/BozoEngine}"
fetch_engine() {
    [ -n "${BOZO_ENGINE_DIR:-}" ] || cmake -P "$ROOT/cmake/bozo_engine_fetch.cmake"
}

configure_game() {
    cmake -S "$ROOT" -B "$GAME_BUILD" -G Ninja -DCMAKE_BUILD_TYPE="${BUILD_TYPE:-Release}" "$@"
}
