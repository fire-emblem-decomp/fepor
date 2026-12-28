#!/usr/bin/env bash
# build the pc port (port/CMakeLists.txt) on windows with msvc x64, from wsl through tools/win_msvc.sh.
# the working tree (include, src, port and extern/aurora when present) is copied to
# <windows user>\fepor-port\port\ first. fetchcontent keeps its downloads in fepor-port\fetch, so a clean
# build doesn't fetch dawn and sdl again
# usage: tools/port_build.sh [configure|build|linkreport|clean] [extra cmake args]   (default build, configures when needed)
#   linkreport reruns the fepor.exe link from build.ninja's link line with every game unit pulled in
#   (/WHOLEARCHIVE) and /FORCE, and keeps the linker's output in port\build\link_report.txt with fepor_report.exe
#   and .map next to it. main calls no game code yet, so the normal link leaves the game objects out
#   AURORA_DIR=<path> overrides aurora, default extern/aurora, else fepor-port\aurora
#   FEPOR_WIN_DIR / FEPOR_WIN_USER override the windows staging root, FEPOR_VS_DIR overrides the visual studio install
#   generate build/port_data with tools/port_data.py before configuring or building
#   FEPOR_COVERAGE_BUILD=1 builds in fepor-port\cov\ instead (never replaces the normal exe) and has the
#   linker write fepor.map, which tools/port_coverage.py reads to name each recorded function's unit
set -euo pipefail

HERE=$(cd "$(dirname "$0")" && pwd)
ROOT=$(dirname "$HERE")
JOBS=${FEPOR_JOBS:-12}
if [ -n "${FEPOR_JOBS_MAX:-}" ] && [ "$JOBS" -gt "$FEPOR_JOBS_MAX" ]; then JOBS=$FEPOR_JOBS_MAX; fi

resolve_win_root() {
  if [ -n "${FEPOR_WIN_DIR:-}" ]; then
    echo "$FEPOR_WIN_DIR"
    return
  fi
  if [ -n "${FEPOR_WIN_USER:-}" ]; then
    echo "/mnt/c/Users/$FEPOR_WIN_USER/fepor-port"
    return
  fi
  local PROFILE
  PROFILE=$(cmd.exe /c "echo %USERPROFILE%" < /dev/null 2>/dev/null | tr -d '\r\n' || true)
  if [ -n "$PROFILE" ] && [ "$PROFILE" != "%USERPROFILE%" ]; then
    echo "$(wslpath -u "$PROFILE")/fepor-port"
    return
  fi
  echo "/mnt/c/Users/${USER:-user}/fepor-port"
}

WIN=$(resolve_win_root)
WIN_BACK=$(wslpath -w "$WIN")
WIN_FWD=${WIN_BACK//\\//}
DST=$WIN/port
WINDST="$WIN_BACK\\port"
DST_FWD="$WIN_FWD/port"
COVERAGE_ARGS=()
if [ "${FEPOR_COVERAGE_BUILD:-0}" = 1 ]; then
  DST=$WIN/cov/port
  WINDST="$WIN_BACK\\cov\\port"
  DST_FWD="$WIN_FWD/cov/port"
  COVERAGE_ARGS=(-DFEPOR_COVERAGE_MAP=ON)
fi
FETCH="$WIN_FWD/fetch"
CMD=${1:-build}
[ $# -gt 0 ] && shift

sync_tree() {
  DATA=$ROOT/build/port_data
  python3 "$HERE/port_data.py" --out "$DATA"
  local GAME_CHANGED=0 SYNCED
  mkdir -p "$DST"
  for D in include src port; do
    SYNCED=$(rsync -rc --delete --no-perms --omit-dir-times --exclude 'build/' \
      --out-format='%n' "$ROOT/$D/" "$DST/$D/")
    if [ "$D" = src ] && printf '%s\n' "$SYNCED" | grep -qE '^game/.+\.c$'; then
      GAME_CHANGED=1
    fi
  done
  if [ "$GAME_CHANGED" = 1 ]; then
    # cmake picks the language from the pragma in each game source
    touch "$DST/port/CMakeLists.txt"
  fi
  # the order of the game units
  mkdir -p "$DST/config/GFEP01"
  rsync -c --no-perms --omit-dir-times "$ROOT/config/GFEP01/splits.txt" "$DST/config/GFEP01/"
  mkdir -p "$DST/libs/musyx" "$DST/build/port_data"
  rsync -rc --no-perms --omit-dir-times "$ROOT/libs/musyx/" "$DST/libs/musyx/"
  python3 "$HERE/port_sync_data.py" "$DATA" "$DST/build/port_data/"
  if [ -f "$ROOT/extern/aurora/CMakeLists.txt" ]; then
    mkdir -p "$DST/extern"
    rsync -rt --delete --no-perms --omit-dir-times --exclude '.git' --exclude 'build/' "$ROOT/extern/aurora/" "$DST/extern/aurora/"
  fi
}

aurora_dir() {
  if [ -n "${AURORA_DIR:-}" ]; then
    case "$AURORA_DIR" in
      /*) wslpath -m "$AURORA_DIR" ;;
      *) echo "$AURORA_DIR" ;;
    esac
  elif [ -f "$ROOT/extern/aurora/CMakeLists.txt" ]; then
    echo "$DST_FWD/extern/aurora"
  elif [ -f "$WIN/aurora/CMakeLists.txt" ]; then
    echo "$WIN_FWD/aurora"
  else
    echo "fepor: no aurora checkout found. Clone https://github.com/encounter/aurora into extern/aurora or set AURORA_DIR" >&2
    return 1
  fi
}

configure() {
  local AURORA FETCH_ARGS=()
  AURORA=$(aurora_dir)
  if [ -d "$WIN/fetch" ] && [ -n "$(ls -A "$WIN/fetch" 2>/dev/null)" ]; then
    FETCH_ARGS=(-DFETCHCONTENT_UPDATES_DISCONNECTED=ON)
  fi
  "$HERE/win_msvc.sh" -d "$WINDST" "cmake -S port -B port\\build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo" \
    "-DCMAKE_C_COMPILER=cl -DCMAKE_CXX_COMPILER=cl -DCMAKE_MSVC_DEBUG_INFORMATION_FORMAT=Embedded" \
    "-DAURORA_DIR=$AURORA" \
    "-DFETCHCONTENT_BASE_DIR=$FETCH" ${FETCH_ARGS[@]+"${FETCH_ARGS[@]}"} \
    "-DFEPOR_VERSION=$(git -C "$ROOT" log -1 --format=%cs-%h 2> /dev/null || true)" ${COVERAGE_ARGS[@]+"${COVERAGE_ARGS[@]}"} "$@"
}

case $CMD in
  configure)
    sync_tree
    configure "$@"
    ;;
  build)
    sync_tree
    configure "$@"
    # -k 0 keeps going past failing units so one run lists them all, FEPOR_JOBS caps the windows compile jobs
    BUILD=("$HERE/win_msvc.sh" -d "$WINDST" "cmake --build port\\build -j $JOBS -- -k 0")
    LOG=$(mktemp)
    trap 'rm -f "$LOG"' EXIT
    if ! "${BUILD[@]}" 2>&1 | tee "$LOG"; then
      # the linker crashes now and then on the state it keeps between incremental links. without that file it links in full
      # a debug file that has seen every unit under two names can reach the linker's limit (LNK1140), it starts anew too
      grep -qE 'LNK1000.*IncrBuildImage|LNK1140' "$LOG" || exit 1
      rm -f "$DST/port/build/fepor.ilk" "$DST/port/build/fepor.pdb"
      echo "port_build: the incremental link failed, linking in full"
      "${BUILD[@]}"
    fi
    ;;
  linkreport)
    BD=$DST/port/build
    # the response file is $in plus LINK_PATH and LINK_LIBRARIES of the fepor.exe build statement
    python3 - "$BD" <<'PY'
import sys, re
BD = sys.argv[1]
T = open(BD + '/build.ninja', errors='replace').read()
M = re.search(r'^build fepor\.exe: \S+ ([^|\n]*)\|[^\n]*\n((?:  [^\n]*\n)*)', T, re.M)
V = dict(re.findall(r'^  (\w+) = (.*)$', M.group(2), re.M))
RSP = M.group(1).strip() + ' ' + V.get('LINK_PATH', '') + ' ' + V.get('LINK_LIBRARIES', '')
open(BD + '/link_report.rsp', 'w').write(RSP)
FLAGS = V['LINK_FLAGS'].replace('/INCREMENTAL', '/INCREMENTAL:NO')
open(BD + '/link_report.flags', 'w').write(FLAGS + ' /WHOLEARCHIVE:fepor_game.lib /FORCE:UNRESOLVED /FORCE:MULTIPLE')
PY
    "$HERE/win_msvc.sh" -d "$WINDST\\port\\build" "link /nologo @link_report.rsp $(cat "$BD/link_report.flags") /out:fepor_report.exe /pdb:fepor_report.pdb /map:fepor_report.map > link_report.txt 2>&1"
    grep -c 'LNK20[01][19]' "$BD/link_report.txt" || true
    ;;
  clean)
    rm -rf "$DST/port/build"
    ;;
  *)
    echo "usage: port_build.sh [configure|build|linkreport|clean] [cmake args]" >&2
    exit 2
    ;;
esac
