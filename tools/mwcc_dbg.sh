#!/bin/bash
# compile one candidate file with the locally instrumented mweppc build of GC/2.7 and print its dumps
# usage: tools/mwcc_dbg.sh [-d letters] [-f substr] [-x "cflags"] [-O outdir] [--build] <file.c>
#   -d  channels, default vgc (all = everything)
#       v vreg numbering and fe-temp range, p pcode listing after each phase,
#       g interference graph, simplify pushes, spill picks, colour choices,
#       c coalescing decisions, o copy propagation and value numbering,
#       s scheduler (input order, ready lists, picks), d every pcode delete or insert with its reason
#         and whether it dirties a scheduled block, e peephole attempts
#   -f  only functions whose name contains this text
#   -x  extra compiler flags
#   -O  directory for the object file (default: a temp dir that is removed)
#   --build  build the instrumented compiler (needs ref/ext/mweppc, uv and an LLVM toolchain)
# the compiler source is not licensed, so the checkout and the instrumentation stay local and untracked
# see docs/mwcc-internals.md for how to read the output
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
MW="$ROOT/ref/ext/mweppc"
BIN="${MWCC_DBG_BIN:-$MW/build/GC_2_7/native/mwcceppc}"

die() { echo "mwcc_dbg: $*" >&2; exit 2; }

llvm_bin() {
  if command -v clang >/dev/null 2>&1 && command -v ld.lld >/dev/null 2>&1; then
    return 0
  fi
  local D
  for D in "$ROOT"/build/mweppc/LLVM-*/bin; do
    if [ -x "$D/clang" ]; then
      export PATH="$D:$PATH"
      return 0
    fi
  done
  return 1
}

build() {
  [ -d "$MW" ] || die "ref/ext/mweppc is missing. clone github.com/doldecomp/mweppc there (local use only, it has no licence) and re-apply the local instrumentation"
  command -v uv >/dev/null 2>&1 || export PATH="$HOME/.local/bin:$PATH"
  command -v uv >/dev/null 2>&1 || die "uv not found"
  llvm_bin || die "no clang and ld.lld. put an LLVM 16+ release in build/mweppc/ or install clang and lld"
  (cd "$MW" && uv sync -q && export PATH="$MW/.venv/bin:$PATH" && python configure.py --version GC_2_7 >/dev/null &&
    ninja build/GC_2_7/native/mwcceppc) || die "build failed"
}

DUMPS=vgc
FN=
EXTRA=
OUT=
SRC=
while [ $# -gt 0 ]; do
  case "$1" in
    -d) DUMPS="$2"; shift 2 ;;
    -f) FN="$2"; shift 2 ;;
    -x) EXTRA="$2"; shift 2 ;;
    -O) OUT="$2"; shift 2 ;;
    --build) build; exit $? ;;
    -h|--help) sed -n '2,17p' "$0"; exit 0 ;;
    *) SRC="$1"; shift ;;
  esac
done

[ -n "$SRC" ] || die "no source file given (see -h)"
[ -f "$SRC" ] || die "no such file: $SRC"
[ -d "$MW" ] || die "ref/ext/mweppc is missing, so the instrumented compiler cannot be used. use tools/regalloc_sim.py (cadmic debugger) instead, or clone github.com/doldecomp/mweppc into ref/ext/ and run tools/mwcc_dbg.sh --build"
[ -x "$BIN" ] || die "instrumented compiler not built ($BIN). run tools/mwcc_dbg.sh --build"
grep -aq 'MWDBG' "$BIN" || die "$BIN has no MWDBG hooks. it is the stock build, re-apply the local instrumentation and rebuild"

SRCDIR="$(cd "$(dirname "$SRC")" && pwd)"
TMP=
if [ -z "$OUT" ]; then
  TMP="$(mktemp -d)"
  OUT="$TMP"
fi
mkdir -p "$OUT"
cd "$ROOT" || exit 2
# same flags as tools/try_func.py plus the candidate's directory
MWDBG="$DUMPS" MWDBG_FN="$FN" MWCC_SJIS=1 "$BIN" -nodefaults -proc gekko -align powerpc -enum int -fp hardware \
  -Cpp_exceptions off -RTTI off -str reuse -maxerrors 1 -nosyspath -i include -i "$SRCDIR" -fp_contract on \
  -O4,p -inline auto $EXTRA -c "$(realpath "$SRC")" -o "$OUT" 2>&1
RC=$?
[ -n "$TMP" ] && rm -rf "$TMP"
exit $RC
