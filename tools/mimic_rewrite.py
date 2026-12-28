#!/usr/bin/env python3
"""Replace a mimic record by the real record it stands for.

A mimic is a private struct a unit declares to read another record by native offsets (`typedef struct { u8 pad[0x30];
void *f30; } Obj;`). Under mwcc it matches the real record, on x64 the real record has wider pointers, so every read
through the mimic lands on the wrong bytes. For a pair (mimic M, real record V) this tool

  1. lays both out at native width (the game's SDK and gcc -m32, the same dump view_scan.py reads),
  2. finds every direct member use of M (`p->f30`) by compiling the unit with M emptied, once as it is and once with the
     unit's own `#ifdef __MWERKS__` conditions swapped so the bodies only mwcc compiles are read too: each use is a
     "has no member named" error with its exact line and column, whatever the expression around it,
  3. maps each member to the member of V at the same native offset (a view such as a PROC_VIEW record gives `W.NAME`,
     anonymous unions and structs are looked through), and refuses when the member sits in a byte array or gap of V, in
     the process header of a view, spans two members, is an array of records, has another size or kind (pointer, float,
     integer, game address slot), points to or holds another record, or when sizeof(M) is used. A signedness difference
     is mapped (a `sign` line says which), the gate then decides, --strict-sign refuses it,
  4. renames M to V in the unit, rewrites the uses, drops `((V *)x)` casts of variables declared M in the same function,
     deletes the typedef of M and adds V's header when the unit has none that defines it.

usage:
  mimic_rewrite.py [-n] FILE M V [M V ...]    one or more pairs of one unit (-n previews, nothing is written)
  mimic_rewrite.py [-n] --pairs FILE.tsv      lines: unit, M, V and optionally `casts` (see --only-casts)
  mimic_rewrite.py --gate ...                 gate each pair after writing it (tools/unit_gate.py check, then a host survey
                                              in C and C++) and put the unit back when either fails
  mimic_rewrite.py --audit --pairs FILE.tsv   only list the host-run reads through each mimic that sit at another x64
                                              offset than the real record's (the bugs the rewrite would fix)
  --keep         write a pair even when the result does not compile and stop there (the errors are then fixed by hand)
  --only-casts   a pair whose mimic is also cast to other views is taken only when it has no direct member use
  FEPOR_CAP=<wrapper script>   runs the gate and the host surveys inside a cpu and memory cap
Refusals are printed with the reason and leave the pair untouched. Exit status 1 when a pair was refused.
tools/mimic_drop.py deletes a header mimic once nothing names it.
"""

import argparse
from collections import defaultdict
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
from unit_paths import game_headers

sys.path.insert(0, str(Path(__file__).resolve().parent))
import view_scan as VS
from port_offsets import AURORA, CPP, ROOT, command, flags

NO_MEMBER = re.compile(r"^([^\n:]+):(\d+):(\d+): error: (.*?)has no member named '(\w+)'", re.M)
IDENT = re.compile(r"[A-Za-z_]\w*")
# FEPOR_CAP names a wrapper that runs a command inside the cpu and memory cap
CAP = os.environ.get("FEPOR_CAP", "")


# --- text helpers ----------------------------------------------------------------------------------------

def mask(TEXT):
  """TEXT with comments, strings and character literals blanked (same length, newlines kept)"""
  OUT = list(TEXT)
  i, N = 0, len(TEXT)
  while i < N:
    C = TEXT[i]
    if C == "/" and TEXT[i:i + 2] == "//":
      j = TEXT.find("\n", i)
      j = N if j < 0 else j
      OUT[i:j] = " " * (j - i)
      i = j
    elif C == "/" and TEXT[i:i + 2] == "/*":
      j = TEXT.find("*/", i + 2)
      j = N if j < 0 else j + 2
      for k in range(i, j):
        if TEXT[k] != "\n":
          OUT[k] = " "
      i = j
    elif C in "\"'":
      j = i + 1
      while j < N and TEXT[j] != C and TEXT[j] != "\n":
        j += 2 if TEXT[j] == "\\" else 1
      for k in range(i + 1, min(j, N)):
        OUT[k] = " "
      i = j + 1
    else:
      i += 1
  return "".join(OUT)


def host_view(MASKED):
  """MASKED with the branches only mwcc compiles blanked (`#ifdef __MWERKS__` and `#ifndef` else branches), same length"""
  OUT, STACK = [], []
  for LINE in MASKED.split("\n"):
    M = re.match(r"\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b\s*(.*)", LINE)
    if M:
      KIND, ARG = M[1], M[2]
      if KIND in ("ifdef", "ifndef", "if"):
        NATIVE = bool(re.search(r"\b__MWERKS__\b", ARG)) and not re.search(r"&&|\|\|", ARG)
        NEGATED = KIND == "ifndef" or bool(re.match(r"!\s*defined", ARG))
        STACK.append(["M" if NATIVE else "O", NEGATED, True])
        STACK[-1][2] = (NEGATED if NATIVE else True)
      elif KIND == "else" and STACK:
        if STACK[-1][0] == "M":
          STACK[-1][2] = not STACK[-1][2]
      elif KIND == "elif" and STACK:
        STACK[-1][2] = True
      elif KIND == "endif" and STACK:
        STACK.pop()
      OUT.append(LINE)
    elif all(F[2] for F in STACK):
      OUT.append(LINE)
    else:
      OUT.append(" " * len(LINE))
  return "\n".join(OUT)


def match_brace(MASKED, OPEN):
  DEPTH = 0
  for i in range(OPEN, len(MASKED)):
    if MASKED[i] == "{":
      DEPTH += 1
    elif MASKED[i] == "}":
      DEPTH -= 1
      if DEPTH == 0:
        return i
  return -1


def find_definition(TEXT, MASKED, NAME):
  """(start, end) of `typedef struct [tag] { ... } NAME;` or `struct NAME { ... };`, plus the tag, or None"""
  for M in re.finditer(r"\btypedef\s+struct\s*(\w*)\s*\{", MASKED):
    CLOSE = match_brace(MASKED, M.end() - 1)
    if CLOSE < 0:
      continue
    TAIL = re.match(r"\s*(\w+)\s*;", MASKED[CLOSE + 1:])
    if TAIL and TAIL[1] == NAME:
      return M.start(), CLOSE + 1 + TAIL.end(), M[1]
  for M in re.finditer(r"\bstruct\s+" + re.escape(NAME) + r"\s*\{", MASKED):
    CLOSE = match_brace(MASKED, M.end() - 1)
    TAIL = re.match(r"\s*;", MASKED[CLOSE + 1:]) if CLOSE > 0 else None
    if TAIL:
      return M.start(), CLOSE + 1 + TAIL.end(), NAME
  return None


def function_regions(MASKED):
  """(start, body open, end) of every top-level function body"""
  OUT, DEPTH, START, LAST, WRAP = [], 0, 0, 0, 0
  i, N = 0, len(MASKED)
  while i < N:
    C = MASKED[i]
    if C == "#" and MASKED[MASKED.rfind("\n", 0, i) + 1:i].strip() == "":
      j = i
      while True:
        k = MASKED.find("\n", j)
        k = N if k < 0 else k
        if k > 0 and MASKED[k - 1] == "\\" and k < N:
          j = k + 1
          continue
        break
      i = k
      LAST = i
      if DEPTH == 0:
        START = i
      continue
    if C == "{":
      if DEPTH == 0:
        BEFORE = MASKED[START:i].rstrip()
        if re.search(r"(?:\bextern(?:\s*\"\s*\")?|\bnamespace(?:\s+\w+)?)$", BEFORE):
          WRAP += 1
          START = i + 1
          i += 1
          continue
        if BEFORE.endswith(")") or re.search(r"\)\s*(?:const|override)?\s*$", BEFORE):
          END = match_brace(MASKED, i)
          if END > 0:
            OUT.append((START, i, END))
            i = END + 1
            START = i
            LAST = i
            continue
      DEPTH += 1
    elif C == "}":
      if DEPTH == 0 and WRAP:
        WRAP -= 1
        START = i + 1
      else:
        DEPTH = max(0, DEPTH - 1)
        if DEPTH == 0:
          START = i + 1
    elif C == ";" and DEPTH == 0:
      START = i + 1
    if not C.isspace():
      LAST = i
    i += 1
  return OUT


# --- layouts ---------------------------------------------------------------------------------------------

def is_cpp(TEXT):
  return bool(CPP.search(TEXT))


def native_types(UNIT, TEXT, TMP):
  F, PP = VS.preprocess(UNIT, False, is_cpp(TEXT), TMP)
  if PP.returncode:
    raise SystemExit(f"native preprocess of {UNIT} failed: {VS.first_error(PP.stderr)}")
  EXTRA = ["-w"] + (["-femit-class-debug-always"] if is_cpp(TEXT) else [])
  DUMP, ERR = VS.compile_dwarf(F, PP.stdout, Path(TMP) / "native.o", EXTRA)
  if DUMP is None:
    raise SystemExit(f"native compile of {UNIT} failed: {VS.first_error(ERR)}")
  return VS.Types(DUMP)


def leaf_class(NODE):
  """(class, size) of a layout leaf: ptr, word, slot, f, s, u, rec, arr"""
  if NODE[0] == "ptr":
    return "ptr", NODE[1]
  if NODE[0] == "rec":
    return "rec", NODE[1]
  if NODE[0] == "arr":
    return "arr", NODE[1]
  WHAT = NODE[2]
  if WHAT == "word":
    return "word", NODE[1]
  if WHAT == "p32":
    return "slot", NODE[1]
  if WHAT in ("recursive", "deep", "bits"):
    return WHAT, NODE[1]
  if "float" in WHAT or "double" in WHAT:
    return "f", NODE[1]
  if "unsigned" in WHAT or WHAT == "_Bool" or WHAT == "bool":
    return "u", NODE[1]
  return "s", NODE[1]


def member_of(TREE, NAME):
  for MNAME, OFF, SUB in TREE[4]:
    if MNAME == NAME:
      return OFF, SUB
  return None


# the last sign-mapped members: "s8->u8" notes for the member map_member just returned
SIGNED = []

# (mimic record, real record) pairs a refused member needs first: its pointer or record type is a mimic of another real one
NEEDS = []


def map_array(VT, OFF, SUB):
  """the array member of V at OFF with the same element type and count as the mimic's array SUB"""
  ELEM = SUB[3]
  if not ELEM[1] or not SUB[2] or ELEM[0] in ("arr", "rec"):
    return None, "an array of records or arrays"
  STATUS, X64, PATH, NLEAF, _, START = VS.map_tree(VT, VT, OFF, ELEM[1])
  if STATUS == "storage":
    # a byte array of the real record that starts here and has the mimic array's size and element size is the same member
    if X64 == START and PATH and PATH[0] != "HDR" and NLEAF[0] == "arr" and NLEAF[1] == SUB[1] and NLEAF[2] == SUB[2] \
        and (NLEAF[3][1] or 0) == ELEM[1]:
      return ".".join(PATH), None
    return None, "lies in a byte array of the real record"
  if STATUS != "ok" or not PATH or not PATH[-1].endswith("[0]") or START != OFF:
    return None, "no array of the real record starts at that offset"
  if PATH[0] == "HDR":
    return None, "lies in the process header of the view (HDR)"
  NAMES = PATH[:-1] + (PATH[-1][:-3],)
  FOUND = VS.resolve(VT, NAMES)
  if FOUND is None or FOUND[1][0] != "arr":
    return None, f"{'.'.join(NAMES)} is not an array"
  REAL = FOUND[1]
  if REAL[1] != SUB[1] or REAL[2] != SUB[2] or leaf_class(REAL[3]) != leaf_class(ELEM):
    return None, f"{'.'.join(NAMES)} has {REAL[2]} x {REAL[3][1]} bytes, the mimic array {SUB[2]} x {ELEM[1]}"
  if leaf_class(ELEM)[0] == "ptr" and (REAL[3][2] or "") != (ELEM[2] or ""):
    NEEDS.append((ELEM[2], REAL[3][2]))
    return None, f"{'.'.join(NAMES)} points to another type"
  return ".".join(NAMES), None


def leaves_at(NODE, N, PATH=()):
  """every scalar leaf of a native record tree that starts at byte N (all alternatives of a union): (path, leaf)"""
  OUT = []
  if NODE[0] == "rec":
    for NAME, OFF, SUB in NODE[4]:
      if OFF <= N < OFF + max(SUB[1] or 0, 1):
        OUT += leaves_at(SUB, N - OFF, PATH + ((NAME,) if NAME else ()))
  elif NODE[0] == "arr":
    E = NODE[3]
    STEP = E[1] or 0
    if STEP > 0 and not is_byte_elem(E):
      I = N // STEP
      OUT += leaves_at(E, N - I * STEP, PATH[:-1] + (f"{PATH[-1] if PATH else ''}[{I}]",))
  elif N == 0:
    OUT.append((PATH, NODE))
  return OUT


def is_byte_elem(E):
  return E[0] == "sc" and E[1] == 1


def map_member(VT, OFF, SUB, LENIENT):
  """(path, None) for the member of V at native offset OFF with the type SUB, or (None, reason)"""
  SIZE = SUB[1]
  CLASS = leaf_class(SUB)[0]
  if CLASS == "arr":
    return map_array(VT, OFF, SUB)
  STATUS, _, PATH, NLEAF, _, START = VS.map_tree(VT, VT, OFF, SIZE)
  if STATUS == "storage":
    return None, "lies in a byte array of the real record"
  if STATUS == "pointer":
    return None, "lies inside a pointer member of the real record"
  if STATUS != "ok" or not PATH:
    return None, "no member of the real record at that offset"
  if PATH[0] == "HDR":
    return None, "lies in the process header of the view (HDR)"
  if START != OFF:
    return None, f"starts inside {'.'.join(PATH)}"
  # an anonymous union or struct at that offset: take the member that has the mimic member's type
  while PATH[-1] == "<anon>" and NLEAF[0] == "rec":
    PICK = [(N, O_, S_) for N, O_, S_ in NLEAF[4] if O_ == 0 and S_[1] == SIZE and leaf_class(S_)[0] == CLASS
            and (CLASS != "rec" or (S_[2] or "") == (SUB[2] or ""))]
    if not PICK:
      break
    PATH, NLEAF = PATH[:-1] + ((PICK[0][0],) if PICK[0][0] else ()), PICK[0][2]
  PATH = tuple(STEP for STEP in PATH if STEP != "<anon>")
  RCLASS, RSIZE = leaf_class(NLEAF)
  if RSIZE != SIZE:
    return None, f"{'.'.join(PATH)} has {RSIZE} bytes, the mimic member {SIZE}"
  if RCLASS != CLASS:
    if LENIENT and {RCLASS, CLASS} <= {"s", "u"}:
      # another alternative of a union at that offset may have the mimic member's sign
      for ALT, LEAF in leaves_at(VT, OFF):
        if ALT and leaf_class(LEAF) == (CLASS, SIZE) and not ALT[0] == "HDR":
          return ".".join(ALT), None
      SIGNED.append(f"{CLASS}{SIZE * 8}->{RCLASS}{SIZE * 8}")
      return ".".join(PATH), None
    return None, f"{'.'.join(PATH)} is {RCLASS}, the mimic member {CLASS}"
  # a void pointer on one side is left to the compile and the gate (a typed pointer converts to void, not back, in C++)
  if CLASS in ("ptr", "rec") and (SUB[2] or "") != (NLEAF[2] or "") and (CLASS == "rec" or (SUB[2] and NLEAF[2])):
    NEEDS.append((SUB[2], NLEAF[2]))
    return None, f"{'.'.join(PATH)} is {RCLASS} {NLEAF[2] or 'void'}, the mimic member {SUB[2] or 'void'}"
  return ".".join(PATH), None


# --- one pair --------------------------------------------------------------------------------------------

def swap_native(TEXT):
  """TEXT with `#ifdef __MWERKS__` and `#ifndef __MWERKS__` exchanged, so a host compile reads the mwcc branches"""
  def flip(M):
    return M[1] + ("ifndef" if M[2] == "ifdef" else "ifdef") + M[3]
  return re.sub(r"(?m)^(\s*#\s*)(ifdef|ifndef)(\s+__MWERKS__\b)", flip, TEXT)


def host_errors(UNIT, TEXT, NAME):
  """[(line, column, member)] of every use of a member of NAME in TEXT, found by emptying NAME and compiling"""
  MASKED = mask(TEXT)
  DEF = find_definition(TEXT, MASKED, NAME)
  WHAT, SHIFT, FIRST = NAME, 0, 0
  if DEF is not None:
    EMPTY = TEXT[:DEF[0]] + "typedef struct { } " + NAME + ";" + "\n" * TEXT[DEF[0]:DEF[1]].count("\n") + TEXT[DEF[1]:]
  else:
    # a record from a header: from the last include on, the name means an empty record
    WHAT = NAME + "_mv2e"
    LAST = [M_ for M_ in re.finditer(r"(?m)^\s*#\s*include\b.*\n", TEXT)]
    if not LAST:
      return [], ""
    AT = LAST[-1].end()
    FIRST = TEXT.count("\n", 0, AT)
    INSERT = f"#define {NAME} {WHAT}\ntypedef struct {WHAT} {{ }} {WHAT};\n"
    SHIFT = INSERT.count("\n")
    EMPTY = TEXT[:AT] + INSERT + TEXT[AT:]
  PATH = Path(UNIT).parent / f"__mimic_tmp_{os.getpid()}{Path(UNIT).suffix}"
  HITS, ERR = {}, ""
  try:
    # the second pass swaps the unit's own `#ifdef __MWERKS__` conditions so the branches only mwcc compiles are read too
    # (the other errors in them are ignored)
    for SWAP in (False, True):
      PATH.write_text(swap_native(EMPTY) if SWAP else EMPTY)
      with tempfile.TemporaryDirectory() as TMP:
        F = flags(is_cpp(TEXT), True, AURORA, TMP)
        R = command(F + ["-fsyntax-only", "-fmax-errors=0", "-Wno-error", str(PATH)])
      ERR += R.stderr
      for M in NO_MEMBER.finditer(R.stderr):
        if Path(M[1]).name == PATH.name and re.search(r"\b" + re.escape(WHAT) + r"\b", M[4]):
          LINE = int(M[2])
          if SHIFT and LINE > FIRST:
            LINE -= SHIFT
          KEY = (LINE, int(M[3]))
          # the third field is true for a use the host build reads, the fourth for one mwcc compiles (a use found by both
          # passes is in code both compile, one found only without the swap is in a host-only body)
          OLD = HITS.get(KEY)
          HITS[KEY] = (M[5], M[4], (OLD[2] if OLD else False) or not SWAP, (OLD[3] if OLD else False) or SWAP)
  finally:
    PATH.unlink()
  return [(L, C, N, W, H, X) for (L, C), (N, W, H, X) in sorted(HITS.items())], ERR


def line_starts(TEXT):
  OUT, POS = [0], 0
  for L in TEXT.split("\n"):
    POS += len(L) + 1
    OUT.append(POS)
  return OUT


def host_types(UNIT, TEXT):
  """the unit's x64 layouts (msvc rules), the dump view_scan.py reads"""
  with tempfile.TemporaryDirectory() as TMP:
    F, PP = VS.preprocess(UNIT, True, is_cpp(TEXT), TMP)
    if PP.returncode:
      return None
    EXTRA = ["-femit-class-debug-always"] if is_cpp(TEXT) else ["-Wc++-compat"]
    DUMP, _ = VS.compile_dwarf(F, PP.stdout, Path(TMP) / "host.o", EXTRA)
  return VS.Types(DUMP, MSVC=True) if DUMP else None


def x64_offset(TREE, PATH):
  """x64 offset of a member path such as W.LIST.END or W.TABLE[2]"""
  OFF, NODE = 0, TREE
  for STEP in PATH.split("."):
    M = re.fullmatch(r"(.*?)\[(\d+)\]", STEP)
    NAME, INDEX = (M[1], int(M[2])) if M else (STEP, None)
    FOUND = VS.find_member(NODE, NAME)
    if FOUND is None:
      return None
    OFF += FOUND[0]
    NODE = FOUND[1]
    if INDEX is not None:
      if NODE[0] != "arr" or not NODE[3][1]:
        return None
      OFF += INDEX * NODE[3][1]
      NODE = NODE[3]
  return OFF


def function_at(TEXT, REGIONS, POS):
  for START, OPEN, END in REGIONS:
    if START <= POS <= END:
      NAMES = [N for N in re.findall(r"([A-Za-z_]\w*)\s*\(", TEXT[START:OPEN]) if not N.startswith(("PORT_", "__attribute"))]
      if NAMES:
        return NAMES[0]
  # a body the region scan missed: the closest definition line above
  for L in reversed(TEXT[:POS].split("\n")):
    M = re.match(r"[A-Za-z_][^;=]*?\b([A-Za-z_]\w*)\s*\([^;]*$", L)
    if M and not L.startswith(("#", "//", "/*")):
      return M[1]
  return "?"


def x64_report(UNIT, TEXT, M, V, MAP, USED):
  """lines for the members whose x64 offset in the mimic differs from the real record's (reads that were wrong)"""
  TYPES = host_types(UNIT, TEXT)
  if TYPES is None:
    return []
  MREC, VREC = TYPES.by_name(M), TYPES.by_name(V)
  if MREC is None or VREC is None:
    return []
  MT, VT = TYPES.tree(MREC), TYPES.tree(VREC)
  REGIONS = function_regions(host_view(mask(TEXT)))
  STARTS = line_starts(TEXT)
  OUT = []
  for NAME, PATH in sorted(MAP.items()):
    FOUND = member_of(MT, NAME)
    A = FOUND[0] if FOUND else None
    B = x64_offset(VT, PATH)
    if A is None or B is None or A == B:
      continue
    FUNCS = set()
    for LINE, COL in USED[NAME]:
      POS = STARTS[LINE - 1] + COL - 1
      FUNCS.add(function_at(TEXT, REGIONS, POS))
    OUT.append(f"x64 {M}.{NAME} read at {A:#x}, the real {V}.{PATH} is at {B:#x} ({len(USED[NAME])} uses in {', '.join(sorted(FUNCS))})")
  return OUT


def audit_pair(UNIT, TEXT, M, V, NATIVE):
  """lines for the host-run reads through the mimic M of members that sit at another x64 offset than in the real record V,
  whether or not the pair can be rewritten"""
  HITS, _ = host_errors(UNIT, TEXT, M)
  USED = defaultdict(list)
  for LINE, COL, NAME, _, HOST, _ in HITS:
    if HOST:
      USED[NAME].append((LINE, COL))
  if not USED:
    return []
  HOSTT = host_types(UNIT, TEXT)
  MREC, VREC = NATIVE.by_name(M), NATIVE.by_name(V)
  HMREC, HVREC = HOSTT.by_name(M) if HOSTT else None, HOSTT.by_name(V) if HOSTT else None
  if None in (MREC, VREC, HMREC, HVREC):
    return [f"audit {M} -> {V}: not in both dumps"]
  MN, VN = NATIVE.tree(MREC), NATIVE.tree(VREC)
  MH, VH = HOSTT.tree(HMREC), HOSTT.tree(HVREC)
  REGIONS = function_regions(host_view(mask(TEXT)))
  STARTS = line_starts(TEXT)
  OUT = []
  for NAME, PLACES in sorted(USED.items()):
    A = member_of(MN, NAME)
    B = member_of(MH, NAME)
    if A is None or B is None:
      continue
    R = VS.map_tree(VN, VH, A[0], A[1][1])
    if R[0] in ("ok", "storage", "gap", "pointer"):
      REAL = R[1]
    else:
      REAL = None
    if REAL is None or REAL == B[0]:
      continue
    FUNCS = sorted({function_at(TEXT, REGIONS, STARTS[L - 1] + C - 1) for L, C in PLACES})
    OUT.append(f"BUG {M}.{NAME} (native {A[0]:#x}) is read at x64 {B[0]:#x}, the real {V} has it at {REAL:#x} "
               f"({len(PLACES)} uses in {', '.join(FUNCS)})")
  return OUT


def plan_pair(UNIT, TEXT, M, V, TYPES, LENIENT, ONLY_CASTS=False):
  """the edits for one pair: (ok, report lines, new text, where the definition stood)"""
  REPORT = []
  MASKED = mask(TEXT)
  DEF = find_definition(TEXT, MASKED, M)
  if DEF is None and not re.search(r"\b" + re.escape(M) + r"\b", MASKED):
    return False, [f"{M}: not used in the unit"], TEXT, 0
  if DEF is not None and DEF[2] and DEF[2] != M and re.search(r"\bstruct\s+" + re.escape(DEF[2]) + r"\b", MASKED[:DEF[0]] + MASKED[DEF[1]:]):
    return False, [f"{M}: its tag {DEF[2]} is used elsewhere"], TEXT, 0
  if re.search(r"\bsizeof\s*\(\s*(?:struct\s+)?" + re.escape(M) + r"\s*\)", MASKED):
    return False, [f"{M}: sizeof({M}) is used, the view has another size"], TEXT, 0
  MREC = TYPES.by_name(M)
  VREC = TYPES.by_name(V)
  if MREC is None or VREC is None:
    return False, [f"{M if MREC is None else V}: not in the native dump of the unit"], TEXT, 0
  MT, VT = TYPES.tree(MREC), TYPES.tree(VREC)
  HITS, _ = host_errors(UNIT, TEXT, M)
  USED, HOSTUSED = defaultdict(list), defaultdict(list)
  HOSTONLY = defaultdict(int)
  for LINE, COL, NAME, _, HOST, NATIVE in HITS:
    USED[NAME].append((LINE, COL))
    if HOST:
      HOSTUSED[NAME].append((LINE, COL))
      if not NATIVE:
        HOSTONLY[NAME] += 1
  MAP, REFUSED, SIGNMAP = {}, {}, {}
  if ONLY_CASTS and USED:
    return False, [f"{M} -> {V}: the mimic is cast to other views as well and has direct member uses ({', '.join(sorted(USED))})"], TEXT, 0
  for NAME in sorted(USED):
    FOUND = member_of(MT, NAME)
    if FOUND is None:
      REFUSED[NAME] = "not a member of the mimic (an error of another kind)"
      continue
    SIGNED.clear()
    PATH, WHY = map_member(VT, FOUND[0], FOUND[1], LENIENT)
    if PATH is None:
      REFUSED[NAME] = f"at {FOUND[0]:#x}: {WHY}"
    else:
      MAP[NAME] = PATH
      if SIGNED:
        SIGNMAP[NAME] = SIGNED[0]
  for NAME, WHY in sorted(REFUSED.items()):
    REPORT.append(f"{M} -> {V}: refuses {NAME} ({len(USED[NAME])} uses) {WHY}")
  if REFUSED:
    return False, REPORT, TEXT, 0
  # edits at the member tokens, from the end so offsets stay valid
  STARTS = line_starts(TEXT)
  EDITS = []
  for NAME, PLACES in USED.items():
    for LINE, COL in PLACES:
      POS = STARTS[LINE - 1] + COL - 1
      # gcc points at the member, or at the `.` or `->` before it
      FOUND = re.compile(r"(?:->|\.)?\s*" + re.escape(NAME) + r"\b").match(TEXT, POS)
      if not FOUND:
        return False, REPORT + [f"{M}: member {NAME} not at {LINE}:{COL} (macro use?)"], TEXT, 0
      EDITS.append((FOUND.end() - len(NAME), FOUND.end(), MAP[NAME]))
  EDITS.sort(reverse=True)
  # the compile can report one place twice
  SEEN, UNIQUE = set(), []
  for E in EDITS:
    if E[0] not in SEEN:
      SEEN.add(E[0])
      UNIQUE.append(E)
  NEW = TEXT
  for A, B, REPL in UNIQUE:
    NEW = NEW[:A] + REPL + NEW[B:]
  for L in x64_report(UNIT, TEXT, M, V, MAP, HOSTUSED):
    REPORT.append(L)
  for NAME, NOTE in sorted(SIGNMAP.items()):
    REPORT.append(f"sign {M}.{NAME} {NOTE} ({len(HOSTUSED[NAME])} host uses, {HOSTONLY[NAME]} of them only in host bodies, {len(USED[NAME])} in all)")
  REPORT.append(f"{M} -> {V}: {len(UNIQUE)} member uses rewritten ({', '.join(f'{N}={P}' for N, P in sorted(MAP.items())) or 'none'})")
  # a forward declaration of the mimic (`struct M;`) would turn into a bare `V;`
  NEW = re.sub(r"(?m)^[ \t]*struct[ \t]+" + re.escape(M) + r"[ \t]*;[ \t]*\n", "", NEW)
  NEW, CHECKS = drop_layout_checks(NEW, M)
  if CHECKS:
    REPORT.append(f"{M} -> {V}: {CHECKS} layout checks of the mimic dropped")
  # drop the definition, rename the type, remove casts of variables declared M
  MASKED2 = mask(NEW)
  DEF2 = find_definition(NEW, MASKED2, M)
  if DEF2 is not None:
    A, B = DEF2[0], DEF2[1]
    while A > 0 and NEW[A - 1] in " \t":
      A -= 1
    if NEW[B:B + 1] == "\n":
      B += 1
    NEW = NEW[:A] + NEW[B:]
    if A > 1 and NEW[A - 2:A] == "\n\n" and NEW[A:A + 1] == "\n":
      NEW = NEW[:A] + NEW[A + 1:]
  else:
    INCS = list(re.finditer(r"(?m)^\s*#\s*include\b.*\n", NEW))
    A = INCS[-1].end() if INCS else 0
  NEW, CASTS = drop_casts(NEW, M, V)
  NEW = re.sub(r"\bstruct\s+" + re.escape(M) + r"\b", V, NEW)
  NEW = re.sub(r"\b" + re.escape(M) + r"\b", V, NEW)

  REPORT.append(f"{M} -> {V}: {CASTS} casts dropped")
  return True, REPORT, NEW, A


def drop_layout_checks(TEXT, M):
  """remove `PORT_DISC_CHECK(...)` and `PORT_LAYOUT(...)` statements that compare members of M (they prove the mimic matches
  a record, which is moot once it is that record)"""
  MASKED = mask(TEXT)
  OUT, COUNT = TEXT, 0
  for X in reversed(list(re.finditer(r"\bPORT_(?:DISC_CHECK|LAYOUT)\s*\(", MASKED))):
    OPEN = X.end() - 1
    DEPTH = 0
    for i in range(OPEN, len(MASKED)):
      DEPTH += MASKED[i] == "("
      DEPTH -= MASKED[i] == ")"
      if DEPTH == 0:
        break
    BODY = MASKED[OPEN:i + 1]
    if re.search(r"\b(?:PORT_OFFSET|PORT_OFFSET_IDX|sizeof)\s*\(\s*" + re.escape(M) + r"\b", BODY):
      END = i + 1
      while END < len(OUT) and OUT[END] in " \t":
        END += 1
      if OUT[END:END + 1] == "\n":
        END += 1
      OUT = OUT[:X.start()] + OUT[END:]
      COUNT += 1
  return OUT, COUNT


def header_of(V):
  """the include/game header that defines V"""
  for H in [ROOT / P for P in game_headers(ROOT=ROOT)]:
    T = H.read_text(errors="replace")
    if re.search(r"PROC_VIEW\(\s*" + re.escape(V) + r"\s*,", T) or re.search(r"\}\s*" + re.escape(V) + r"\s*;", T) \
        or re.search(r"\b(?:struct|class)\s+" + re.escape(V) + r"\s*[:{]", T):
      return H.relative_to(ROOT / "include/game").as_posix()
  return None


def add_include(TEXT, NAME, POS):
  """include NAME where the mimic stood, and not again further down"""
  LINE = f'#include "game/{NAME}"'
  TEXT = re.sub(r"(?m)^" + re.escape(LINE) + r"\n", "", TEXT, count=1) if LINE in TEXT else TEXT
  POS = min(POS, len(TEXT))
  return TEXT[:POS] + LINE + "\n" + TEXT[POS:]


def drop_casts(TEXT, M, V):
  """remove `((V *)x)` and `(V *)x` for names x declared as M * in the same function"""
  MASKED = host_view(mask(TEXT))
  EDITS, COUNT = [], 0
  for START, OPEN, END in function_regions(MASKED):
    REGION = MASKED[START:END + 1]
    NAMES = set(re.findall(r"\b(?:struct\s+)?" + re.escape(M) + r"\s*\*+\s*(\w+)", REGION))
    NAMES |= set(re.findall(r"\b(?:struct\s+)?" + re.escape(M) + r"\s+(\w+)\s*[;=,)]", REGION))
    for NAME in NAMES:
      DECLS = re.findall(r"(?<![\w>.])((?:(?:const|struct|unsigned|signed|volatile|static)\s+)*[A-Za-z_]\w*)\s*\*+\s*"
                         + re.escape(NAME) + r"\s*(?=[;=,)\[])", REGION)
      if any(D.split()[-1] != M for D in DECLS):
        continue
      CAST = re.compile(r"\(\s*\(\s*(?:struct\s+)?" + re.escape(V) + r"\s*\*\s*\)\s*" + re.escape(NAME) + r"\s*\)")
      for X in CAST.finditer(MASKED, START, END + 1):
        BEFORE = MASKED[START:X.start()].rstrip()
        if BEFORE and (BEFORE[-1].isalnum() or BEFORE[-1] in "_)]"):
          # the outer parentheses belong to a call or a macro, only the cast goes
          INNER = MASKED.index("(", X.start() + 1)
          EDITS.append((INNER, X.end() - 1, NAME))
        else:
          EDITS.append((X.start(), X.end(), NAME))
      PLAIN = re.compile(r"(?<!\()\(\s*(?:struct\s+)?" + re.escape(V) + r"\s*\*\s*\)\s*" + re.escape(NAME) + r"\b(?!\s*(?:->|\.|\[|\())")
      for X in PLAIN.finditer(MASKED, START, END + 1):
        if not any(A <= X.start() < B for A, B, _ in EDITS):
          EDITS.append((X.start(), X.end(), NAME))
  OUT = TEXT
  for A, B, NAME in sorted(EDITS, reverse=True):
    OUT = OUT[:A] + NAME + OUT[B:]
    COUNT += 1
  return OUT, COUNT


# --- gate ------------------------------------------------------------------------------------------------

def gate(UNIT):
  R = subprocess.run((["bash", CAP] if CAP else []) + ["python3", "tools/unit_gate.py", "check", UNIT], cwd=ROOT, capture_output=True, text=True)
  if not R.stdout.startswith("OK"):
    return False, "gate: " + " ".join(R.stdout.split())[:300]
  for MODE in ("", "--cxx"):
    with tempfile.TemporaryDirectory() as TMP:
      ARGS = ["python3", "tools/host_survey.py", "--bits", "64"] + ([MODE] if MODE else []) + [
              "--aurora", "ref/ext/portres/aurora", "--jobs", "2", "--out", TMP, UNIT]
      R = subprocess.run((["bash", CAP] if CAP else []) + ARGS, cwd=ROOT, capture_output=True, text=True)
      LAST = R.stdout.strip().splitlines()[-1:] or [""]
      if " 0 fail" not in LAST[0]:
        return False, f"host survey {MODE or 'c'}: " + " ".join(R.stdout.split())[-300:]
  return True, "gate and host surveys (c, c++) ok"


def main():
  P = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  P.add_argument("-n", action="store_true", help="preview, write nothing")
  P.add_argument("--gate", action="store_true", help="gate the unit after writing, restore it on failure")
  P.add_argument("--strict-sign", action="store_true", help="refuse members that differ only in signedness (the default maps them, the gate decides)")
  P.add_argument("--keep", action="store_true", help="leave the rewrite in place when it does not compile (one pair, for a hand fix-up)")
  P.add_argument("--pairs", type=Path)
  P.add_argument("--audit", action="store_true", help="only list the host-run reads through each mimic that sit at another x64 offset than the real record's")
  P.add_argument("--only-casts", action="store_true", help="refuse a pair whose mimic has direct member uses (used when the mimic is also cast to other views)")
  P.add_argument("args", nargs="*")
  O = P.parse_args()
  os.chdir(ROOT)
  WORK = defaultdict(list)
  if O.pairs:
    for L in O.pairs.read_text().splitlines():
      C = L.split("\t") if "\t" in L else L.split()
      if len(C) >= 3 and not L.startswith("#"):
        WORK[C[0]].append((C[1], C[2], len(C) > 3 and C[3] == "casts"))
  elif O.args:
    UNIT, REST = O.args[0], O.args[1:]
    if len(REST) % 2:
      P.error("pairs of M V expected")
    WORK[UNIT] = [(M, V, O.only_casts) for M, V in zip(REST[0::2], REST[1::2])]
  FAILED = 0
  for UNIT, PAIRS in WORK.items():
    TEXT0 = Path(UNIT).read_text()
    TEXT = TEXT0
    try:
      FAILED += run_unit(UNIT, PAIRS, O)
    except SystemExit as E:
      print(f"{UNIT}: skipped: {E}")
      FAILED += 1
    finally:
      if O.n:
        Path(UNIT).write_text(TEXT0)
  return 1 if FAILED else 0


def run_unit(UNIT, PAIRS, O):
  FAILED = 0
  TEXT = Path(UNIT).read_text()
  with tempfile.TemporaryDirectory() as TMP:
    if O.audit:
      for M, V, _ in PAIRS:
        for L in audit_pair(UNIT, TEXT, M, V, native_types(UNIT, TEXT, TMP)):
          print(f"{UNIT}: {L}")
      return 0
    QUEUE = list(PAIRS)
    TRIED = set()
    while QUEUE:
      M, V, ONLY = QUEUE.pop(0)
      TYPES = native_types(UNIT, TEXT, TMP)
      NEEDS.clear()
      OK, REPORT, NEW, POS = plan_pair(UNIT, TEXT, M, V, TYPES, not O.strict_sign, ONLY)
      if not OK and NEEDS and (M, V) not in TRIED:
        # a pointer or record member names another mimic: rewrite that one first, then this pair again
        WANT = [(A, B, False) for A, B in dict.fromkeys(NEEDS) if A and B and (A, B) not in TRIED
                and find_definition(TEXT, mask(TEXT), A) is not None]
        if WANT:
          TRIED.add((M, V))
          TRIED.update((A, B) for A, B, _ in WANT)
          QUEUE = WANT + [(M, V, ONLY)] + QUEUE
          continue
      for L in REPORT:
        print(f"{UNIT}: {L}")
      if not OK:
        FAILED += 1
        continue
      Path(UNIT).write_text(NEW)
      try:
        try:
          native_types(UNIT, NEW, TMP)
        except SystemExit as E:
          HEADER = header_of(V)
          if not re.search(r"\b" + re.escape(V) + r"\b", str(E)) or not HEADER:
            raise
          NEW = add_include(NEW, HEADER, POS)
          print(f"{UNIT}: {M} -> {V}: includes game/{HEADER}")
          Path(UNIT).write_text(NEW)
          native_types(UNIT, NEW, TMP)
      except SystemExit as E:
        print(f"{UNIT}: {M} -> {V}: refused, the result does not compile: {E}")
        if O.keep and not O.n:
          print(f"{UNIT}: {M} -> {V}: kept for a hand fix-up (--keep)")
          return FAILED + 1
        Path(UNIT).write_text(TEXT)
        FAILED += 1
        continue
      if O.gate and not O.n:
        GOOD, WHY = gate(UNIT)
        print(f"{UNIT}: {M} -> {V}: {WHY}")
        if not GOOD:
          Path(UNIT).write_text(TEXT)
          FAILED += 1
          continue
      TEXT = NEW
  return FAILED


if __name__ == "__main__":
  raise SystemExit(main())
