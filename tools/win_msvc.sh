#!/usr/bin/env bash
# run a command on windows inside the msvc developer environment, from wsl. used by tools/host_survey_msvc.py
# usage: win_msvc.sh [-a x64|x86] [-d DIR] [--] COMMAND...
#   -a  vcvars architecture, default x64
#   -d  working directory (wsl /mnt/c path or windows path), default <windows user>\fepor-port
#   FEPOR_WIN_DIR / FEPOR_WIN_USER override the windows staging root, FEPOR_VS_DIR overrides the visual studio install
#   COMMAND is joined with spaces into a batch line, so write it as cmd would see it
#   and double any % sign
# output streams back and the command's exit code is returned
set -u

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

resolve_vs_dir() {
  if [ -n "${FEPOR_VS_DIR:-}" ]; then
    echo "$FEPOR_VS_DIR"
    return
  fi
  local VSWHERE='/mnt/c/Program Files (x86)/Microsoft Visual Studio/Installer/vswhere.exe'
  if [ -x "$VSWHERE" ]; then
    local FOUND
    FOUND=$("$VSWHERE" -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 \
      -property installationPath 2>/dev/null | tr -d '\r\n' || true)
    if [ -n "$FOUND" ]; then
      echo "$FOUND"
      return
    fi
  fi
  echo "win_msvc.sh: visual studio with c++ tools not found; install build tools or set FEPOR_VS_DIR" >&2
  return 1
}

ROOT_WSL=$(resolve_win_root)
VS=$(resolve_vs_dir) || exit 1
ARCH=x64
DIR=$ROOT_WSL

while getopts "a:d:" OPT; do
  case $OPT in
    a) ARCH=$OPTARG ;;
    d) DIR=$OPTARG ;;
    *) exit 2 ;;
  esac
done
shift $((OPTIND - 1))
[ "${1:-}" = "--" ] && shift
[ $# -gt 0 ] || { echo "usage: win_msvc.sh [-a x64|x86] [-d DIR] [--] COMMAND..." >&2; exit 2; }

case $ARCH in
  x64) VCVARS=vcvars64.bat ;;
  x86) VCVARS=vcvars32.bat ;;
  *) echo "win_msvc.sh: unknown arch $ARCH" >&2; exit 2 ;;
esac

case $DIR in
  /*) WDIR=$(wslpath -w "$DIR") ;;
  *) WDIR=$DIR ;;
esac
case $WDIR in
  \\\\*) echo "win_msvc.sh: $DIR is not on a windows drive" >&2; exit 2 ;;
esac

mkdir -p "$ROOT_WSL/tmp"
BAT_WSL=$(mktemp "$ROOT_WSL/tmp/run_XXXXXX.bat")
BAT_WIN=$(wslpath -w "$BAT_WSL")
trap 'rm -f "$BAT_WSL"' EXIT

# the cmake and ninja that ship with the build tools come first on path
{
  printf '@echo off\r\n'
  printf 'call "%s\\VC\\Auxiliary\\Build\\%s" >nul || exit /b 199\r\n' "$VS" "$VCVARS"
  printf 'set "PATH=%s\\Common7\\IDE\\CommonExtensions\\Microsoft\\CMake\\CMake\\bin;%s\\Common7\\IDE\\CommonExtensions\\Microsoft\\CMake\\Ninja;%%PATH%%"\r\n' "$VS" "$VS"
  printf 'cd /d "%s" || exit /b 198\r\n' "$WDIR"
  printf '%s\r\n' "$*"
  printf 'exit /b %%ERRORLEVEL%%\r\n'
} > "$BAT_WSL"

# cmd.exe refuses a unc working directory, so start it from the windows tree
cd "$ROOT_WSL" || exit 1
PAYLOAD=$(iconv -f UTF-8 -t UTF-16LE <<'PS' | base64 -w0
$ErrorActionPreference = 'Stop'
# below normal priority keeps the desktop responsive, cmd and the compilers inherit it
[Diagnostics.Process]::GetCurrentProcess().PriorityClass = [Diagnostics.ProcessPriorityClass]::BelowNormal
$Info = [Diagnostics.ProcessStartInfo]::new($env:ComSpec, ('/d /s /c ""' + $env:FEPOR_WIN_BATCH + '""'))
$Info.UseShellExecute = $false
$Info.CreateNoWindow = $true
$Info.RedirectStandardOutput = $true
$Info.RedirectStandardError = $true
$Process = [Diagnostics.Process]::Start($Info)
try {
  $Copies = @(
    $Process.StandardOutput.BaseStream.CopyToAsync([Console]::OpenStandardOutput()),
    $Process.StandardError.BaseStream.CopyToAsync([Console]::OpenStandardError())
  )
  $Process.WaitForExit()
  [Threading.Tasks.Task]::WaitAll([Threading.Tasks.Task[]]$Copies)
  exit $Process.ExitCode
} finally {
  $Process.Dispose()
}
PS
)
FEPOR_WIN_BATCH="$BAT_WIN" WSLENV="${WSLENV:+$WSLENV:}FEPOR_WIN_BATCH" \
  powershell.exe -NoProfile -NonInteractive -WindowStyle Hidden -EncodedCommand "$PAYLOAD" < /dev/null
