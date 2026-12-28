#!/usr/bin/env python3
"""List native vtable slots that the host class standing for the table does not override.

The DOL has about 530 tables of the form two zero words, then function pointers (`__vt__*` and `lbl_802*` objects of
`build/GFEP01/asm`, and for the units the build compiles from source the same objects read from the original DOL with the
symbols list). A game class is an MSVC class on the host, so its table is whatever the host class declares.
A native slot function that the host never names runs the base class's (often empty) body on the host, which is a
window that draws nothing or a menu that ignores a button, and no name-based comparison (cl33 to cl35) sees it
because the function has no host counterpart to compare.

How a row is made
- every host unit (src/game C++ units and port/src host files gcc can parse) is preprocessed as the Aurora x64 build
  does and compiled with `-fdump-lang-class`, which lists every class's MSVC vtable entry by entry (`Class::method`)
- a native table is bound to a host class by name (`__vt__9V802A0384` is `V802A0384`, `lbl_8029BC58` is the class whose
  name ends in 8029BC58) and its native base is the table of the host class's nearest bound base
- native slot N is host slot `VN` of a window class, slot 0 is the destructor and the other families line up by order
  (`HOST_ONLY` lists the host-only slots that are skipped)

Verdicts (tools/slot_allow.tsv): wrong (a player sees or hears the difference), right (the host base body is what the
native slot does, or the native function is empty), host-unused (nothing the host runs reaches the class),
native-only (the body is not compiled for the host) and open.

Rows
- missing: the native slot holds a function other than the base class's and the host class has no override
- extra: the host class overrides a slot whose native function is the base's
- no-class: a native table with no host class at all, with the native functions that construct it and whether the host
  reaches one of them

Reachability comes from tools/view_scan.py's last run (build/view_scan/results.pickle), so run that first.

--check fails on a row missing from tools/slot_allow.tsv, on a changed row (the scanner's reachability differs from the
reviewed one) and on a stale allow row. slots.tsv (in --out) has every row.
"""

import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
import glob
import json
import os
from pathlib import Path
import pickle
import re
import shutil
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import view_scan as VS
from port_offsets import CPP, command, flags, AURORA
from unit_paths import game_sources, spans

ASM = Path("build/GFEP01/asm")
DOL = Path("orig/GFEP01/sys/main.dol")
SYMBOLS = Path("config/GFEP01/symbols.txt")
CACHE = Path("build/slot_scan")
ALLOW = Path("tools/slot_allow.tsv")
CLASSES = Path("tools/slot_class.tsv")
OUT_DEFAULT = Path("build/slot_scan/slots.tsv")
COLUMNS = ("table", "class", "slot", "kind", "native function", "native base function", "host function", "reachable",
           "scan", "verdict", "what the player sees")
ALLOW_COLUMNS = ("table", "slot", "kind", "scan", "verdict", "reason")
VERDICTS = {"right", "wrong", "host-unused", "native-only", "open"}
# windows that cannot be compiled by gcc (windows or SDL headers), no game class is declared in them
UNSCANNED = {"port/src/host/port_capture.cpp", "port/src/host/port_runtime.cpp", "port/src/host/port_symbolize.cpp",
             "port/src/host/sdk_thread.cpp", "port/src/host/port_options.cpp", "port/src/host/port_fixture.cpp",
             "port/src/host/port_state.cpp", "port/src/host/port_state_draw.cpp", "port/src/host/port_state_map.cpp",
             "port/src/host/port_state_menus.cpp", "port/src/host/port_state_options.cpp",
             "port/src/host/port_state_trace.cpp", "port/src/host/port_state_units.cpp",
             "port/src/host/port_options_ui.cpp",
             "port/src/host/port_controls.cpp", "port/src/host/port_textures.cpp", "port/src/host/port_page.cpp",
             "port/src/host/port_interp.cpp",
             # sd1: aurora's private headers, no game class
             "port/src/aurora/port_gx_record.cpp", "port/src/aurora/port_shader_list.cpp",
             # pf2: the profiler includes windows.h and fills no native table
             "port/src/host/port_perf.cpp",
             # ui1: SDL and windows.h, no game class
             "port/src/host/port_window.cpp",
             # ic1: SDL and aurora's input headers, no game class
             "port/src/host/port_button_icons.cpp",
             # ct2: the same headers, no game class
             "port/src/host/port_pad.cpp", "port/src/host/port_pad_bench.cpp", "port/src/host/port_rumble.cpp",
             # mo1: /proc and windows.h, SDL and the disc library, no game class
             "port/src/host/port_mem.cpp", "port/src/host/port_disc_direct.cpp",
             # sdl file dialog and message box, no game class
             "port/src/host/port_disc_select.cpp",
             # c++17 filesystem and mprotect runtime dol loader, no game class
             "port/src/host/port_dol_data.cpp"}
# host-only virtual slots, they have no native counterpart and are not counted when native slots are lined up
HOST_ONLY = {"input_with_flags", "input_with_context"}
NUMBERED = re.compile(r"^[Vv](\d+)(?:_\w+)?$")
ADDRESS = re.compile(r"([89][0-9A-Fa-f]{7})")
ENTRY = re.compile(r"^\d+\s+\(int \(\*\)\(\.\.\.\)\)(.*)$")
TABLE_NAME = re.compile(r"^__vt__(\d+)(.*)$")


SYMBOL = re.compile(r"^(\S+) = \.(\w+):0x([0-9A-Fa-f]{8}); // type:(\w+)(?: size:0x([0-9A-Fa-f]+))?")


def game_functions():
  """the names of the game's functions, by address or by a name of their own. the game's code is one block of .text"""
  FOUND = []
  for L in SYMBOLS.read_text().splitlines():
    M = SYMBOL.match(L)
    if M and M[4] == "function" and M[2] == "text":
      FOUND.append((int(M[3], 16), M[1]))
  CODE = list(spans().values())
  return {NAME for ADDR, NAME in FOUND if CODE and CODE[0][0] <= ADDR < CODE[-1][1] and (NAME.startswith("fn_") or "__" not in NAME)}


GAME_FUNCTIONS = game_functions() if SYMBOLS.is_file() else set()


# --- native tables ----------------------------------------------------------------------------------------

def native_tables():
  """table name -> function names per slot (0 is the destructor), a zero word is None"""
  OUT = {}
  for F in sorted(ASM.glob("*.s")):
    TEXT = F.read_text(errors="replace")
    for M in re.finditer(r"^\.obj (\S+), (?:global|local|weak)\n(.*?)^\.endobj \1", TEXT, re.M | re.S):
      NAME, BODY = M.groups()
      WORDS = re.findall(r"^\t\.4byte (\S+)", BODY, re.M)
      if len(WORDS) < 4 or WORDS[0] != "0x00000000" or WORDS[1] != "0x00000000":
        continue
      if not all(W in GAME_FUNCTIONS or W.startswith(("fn_", "0x00000000", "__", "lbl_")) for W in WORDS):
        continue
      SLOTS = primary([None if W == "0x00000000" else W for W in WORDS[2:]])
      if any(S and (S in GAME_FUNCTIONS or S.startswith("fn_")) for S in SLOTS):
        OUT[NAME] = SLOTS
  return OUT


def primary(SLOTS):
  """the slots of the table's own class. A class with a second base keeps that base's table in the same object, after
  a pair of zero words with a function on each side (the header of the next table). Those slots belong to the second
  base class and are not compared with the host class (MSVC keeps each base's table apart too)"""
  for i in range(1, len(SLOTS) - 2):
    if SLOTS[i] is None and SLOTS[i + 1] is None and SLOTS[i - 1] is not None and SLOTS[i + 2] is not None:
      SLOTS = SLOTS[:i]
      break
  while SLOTS and SLOTS[-1] is None:
    SLOTS.pop()
  return SLOTS




def dol_tables(KNOWN):
  """tables of units the build compiles from source: their data is no longer in build/GFEP01/asm, so the words come from
  the original DOL and the symbols list (an object word names the function at that address)"""
  if not DOL.is_file() or not SYMBOLS.is_file():
    return {}
  RAW = DOL.read_bytes()
  HEAD = struct.unpack(">18I18I18I", RAW[:216])
  SECTIONS = [(HEAD[18 + i], HEAD[36 + i], HEAD[i]) for i in range(18) if HEAD[36 + i]]
  OBJECTS = []
  FUNCTIONS = {}
  for L in SYMBOLS.read_text().splitlines():
    M = SYMBOL.match(L)
    if not M:
      continue
    NAME, SEC, ADDR, KIND, SIZE = M[1], M[2], int(M[3], 16), M[4], int(M[5] or "0", 16)
    if KIND == "function":
      FUNCTIONS[ADDR] = NAME
    elif KIND == "object" and SEC in ("data", "rodata") and SIZE >= 16 and SIZE % 4 == 0 and NAME not in KNOWN:
      OBJECTS.append((NAME, ADDR, SIZE))
  OUT = {}
  for NAME, ADDR, SIZE in OBJECTS:
    for START, LENGTH, OFFSET in SECTIONS:
      if START <= ADDR and ADDR + SIZE <= START + LENGTH:
        WORDS = struct.unpack(f">{SIZE // 4}I", RAW[OFFSET + ADDR - START:OFFSET + ADDR - START + SIZE])
        break
    else:
      continue
    if WORDS[0] or WORDS[1] or not all(W == 0 or (W in FUNCTIONS and FUNCTIONS[W] in GAME_FUNCTIONS) for W in WORDS[2:]):
      continue
    SLOTS = primary([FUNCTIONS[W] if W else None for W in WORDS[2:]])
    if any(SLOTS):
      OUT[NAME] = SLOTS
  return OUT


def table_class(NAME):
  """the class name a native table is named after (`__vt__9V802A0384`), the address for an unnamed `lbl_` table"""
  M = TABLE_NAME.match(NAME)
  if M:
    return M[2][:int(M[1])]
  return None


# --- function bodies --------------------------------------------------------------------------------------

TOKEN = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|#[^\n]*|::|[{}();:=~]|[A-Za-z_]\w*', re.S)
QUALIFIERS = {"const", "override", "noexcept", "final", "volatile"}


def index_text(TEXT, OUT):
  """(class, name) -> list of bodies (token lists, None for `= default` and `= 0`) for method definitions, in class
  and out of class, and ("", name) for plain functions. Both branches of an #ifdef are indexed"""
  TOKS = [M.group(0) for M in TOKEN.finditer(TEXT) if not M.group(0).startswith(("//", "/*", "#"))]
  STACK = []
  i, N = 0, len(TOKS)
  CAND = None
  while i < N:
    T = TOKS[i]
    if T in ("struct", "class") and i + 1 < N and re.match(r"[A-Za-z_]", TOKS[i + 1]):
      j = i + 2
      while j < N and TOKS[j] not in ("{", ";"):
        j += 1
      if j < N and TOKS[j] == "{":
        STACK.append(("class", TOKS[i + 1]))
        i = j + 1
        CAND = None
        continue
    if T == "{":
      STACK.append(("extern" if TOKS[max(i - 2, 0):i] == ["extern", '"C"'] or (i and TOKS[i - 1] == "namespace") else "block", ""))
      i += 1
      continue
    if T == "}":
      if STACK:
        STACK.pop()
      i += 1
      continue
    if T == ";":
      CAND = None
      i += 1
      continue
    if re.match(r"[A-Za-z_~]", T) and T not in ("if", "while", "for", "switch", "return", "sizeof") and i + 1 < N \
       and TOKS[i + 1] == "(" and (not STACK or STACK[-1][0] == "class" or all(S[0] == "extern" for S in STACK)):
      NAME = T
      QUAL = ""
      if i >= 2 and TOKS[i - 1] == "::":
        QUAL = TOKS[i - 2]
      elif i >= 1 and TOKS[i - 1] == "~":
        NAME = "~" + T
      if STACK and STACK[-1][0] == "class" and not QUAL:
        QUAL = STACK[-1][1]
      # parameter list
      DEPTH, j = 0, i + 1
      while j < N:
        if TOKS[j] == "(":
          DEPTH += 1
        elif TOKS[j] == ")":
          DEPTH -= 1
          if not DEPTH:
            break
        j += 1
      # after the parameters: qualifiers, an initializer list, then `{`, `;` or `= default`
      j += 1
      DEPTH = 0
      END = None
      while j < N:
        X = TOKS[j]
        if X == "(":
          DEPTH += 1
        elif X == ")":
          DEPTH -= 1
        elif DEPTH == 0 and X == "{":
          END = "{"
          break
        elif DEPTH == 0 and X in (";", "}"):
          break
        elif DEPTH == 0 and X == "=":
          END = "="
          break
        j += 1
      if END == "{" and (QUAL or all(S[0] == "extern" for S in STACK)):
        # a function body: match its braces
        DEPTH, k = 0, j
        while k < N:
          if TOKS[k] == "{":
            DEPTH += 1
          elif TOKS[k] == "}":
            DEPTH -= 1
            if not DEPTH:
              break
          k += 1
        OUT[(QUAL, NAME)].append(TOKS[j + 1:k])
        i = k + 1
        continue
      if END == "=" and QUAL:
        OUT[(QUAL, NAME)].append(None)
    i += 1


def body_index():
  """(class, name) -> bodies over every game and host source, cached with the file list"""
  OUT = defaultdict(list)
  FILES = [Path(P) for P in game_sources(".c", ".cpp")] + \
          sorted(Path("include/game").rglob("*.h")) + sorted(Path("port/src").rglob("*.cpp")) + \
          sorted(Path("port/src").rglob("*.h")) + sorted(Path("port/src").rglob("*.inc")) + \
          [Path(P) for P in game_sources(".inc")]
  for F in FILES:
    index_text(F.read_text(errors="replace"), OUT)
  return OUT


# --- host classes -----------------------------------------------------------------------------------------

def host_units():
  UNITS = []
  UNITS += game_sources(".c", ".cpp")
  for P in sorted(Path("port/src").rglob("*.cpp")):
    if P.as_posix() not in UNSCANNED:
      UNITS.append(P.as_posix())
  return UNITS


def parse_dump(TEXT):
  """class name -> {"table": [entry names], "bases": [primary base chain]}"""
  OUT = {}
  LINES = TEXT.splitlines()
  i = 0
  while i < len(LINES):
    L = LINES[i]
    if L.startswith("Vtable for "):
      NAME = L[len("Vtable for "):].strip()
      ENTRIES = []
      i += 2
      while i < len(LINES) and LINES[i].strip():
        M = ENTRY.match(LINES[i])
        if M:
          ENTRIES.append(M[1].strip())
        i += 1
      OUT.setdefault(NAME, {})["table"] = ENTRIES[2:]
    elif L.startswith("Class "):
      NAME = L[len("Class "):].strip()
      i += 1
      CHAIN = []
      while i < len(LINES) and LINES[i].strip():
        M = re.match(r"^(\S+) \(0x0x[0-9a-f]+\) \d+", LINES[i])
        if M and LINES[i].startswith(M[1]):
          CHAIN.append(M[1])
        i += 1
      OUT.setdefault(NAME, {})["bases"] = CHAIN[1:] if CHAIN and CHAIN[0] == NAME else CHAIN
    else:
      i += 1
  return OUT


def definitions(PP):
  """class name -> file that defines it, from the line markers of the preprocessed text"""
  OUT = {}
  FILE = ""
  for L in PP.splitlines():
    M = re.match(r'^# \d+ "([^"]*)"', L)
    if M:
      FILE = VS.relative(M[1])
      continue
    M = re.match(r"^\s*(?:struct|class)\s+(\w+)\s*(?::[^;{]*)?\{", L)
    if M and M[1] not in OUT:
      OUT[M[1]] = FILE
  return OUT


def scan_unit(UNIT, TMP):
  IS_CPP = UNIT.endswith(".cpp") or bool(CPP.search(Path(UNIT).read_text(errors="replace")))
  if not IS_CPP:
    return {"unit": UNIT, "classes": {}}
  TMP.mkdir(parents=True, exist_ok=True)
  F, PP = VS.preprocess(UNIT, True, True, TMP)
  if PP.returncode:
    shutil.rmtree(TMP, ignore_errors=True)
    return {"unit": UNIT, "error": "host preprocess: " + VS.first_error(PP.stderr)}
  C = command(F + ["-fpreprocessed", "-fsyntax-only", "-fdump-lang-class", "-dumpdir", str(TMP) + "/",
                   "-dumpbase", "x", "-w", "-"], PP.stdout)
  DUMPS = glob.glob(str(TMP) + "/x.*.class")
  if C.returncode and not DUMPS:
    shutil.rmtree(TMP, ignore_errors=True)
    return {"unit": UNIT, "error": "host compile: " + VS.first_error(C.stderr)}
  CLASSES = parse_dump(Path(DUMPS[0]).read_text(errors="replace")) if DUMPS else {}
  FILES = definitions(PP.stdout)
  for K, V in CLASSES.items():
    V["file"] = FILES.get(K, "")
  # the references a unit makes, for reachability by name
  shutil.rmtree(TMP, ignore_errors=True)
  return {"unit": UNIT, "classes": {K: V for K, V in CLASSES.items() if "table" in V}}


def scan_all(JOBS, UNITS):
  CACHE.mkdir(parents=True, exist_ok=True)
  RESULTS = []

  def one(U):
    return scan_unit(U, CACHE / "tmp" / re.sub(r"\W", "_", U))

  with ThreadPoolExecutor(max_workers=JOBS) as POOL:
    for R in POOL.map(one, UNITS):
      RESULTS.append(R)
  return RESULTS


# --- tree -------------------------------------------------------------------------------------------------

def entry_name(E):
  """(class, method) of a dump entry like `V8029C298::V4`, or (None, text)"""
  if E.startswith("(&") or E.startswith("0") and not E.startswith("0x"):
    return None, E
  if "::" not in E:
    return None, E
  K, _, N = E.rpartition("::")
  return K, N


def collapse(ENTRIES):
  """the MSVC table: a destructor is one slot (gcc lists the complete and the deleting destructor)"""
  OUT = []
  for E in ENTRIES:
    K, N = entry_name(E)
    if N.startswith("~") and OUT and entry_name(OUT[-1])[1].startswith("~") and entry_name(OUT[-1])[0] == K:
      continue
    OUT.append(E)
  return OUT


class Tree:
  def __init__(SELF, RESULTS):
    SELF.classes = {}
    SELF.variants = defaultdict(set)
    SELF.units = defaultdict(set)
    for R in RESULTS:
      for K, C in R.get("classes", {}).items():
        TABLE = tuple(collapse(C["table"]))
        SELF.variants[K].add(TABLE)
        SELF.units[K].add(R["unit"])
        if K not in SELF.classes or (C["file"] and not SELF.classes[K]["file"]):
          SELF.classes[K] = {"table": list(TABLE), "bases": C.get("bases", []), "file": C["file"]}

  def base(SELF, K):
    for B in SELF.classes.get(K, {}).get("bases", []):
      if B in SELF.classes:
        return B
    return None

  def native_index(SELF, K):
    """host table entry index -> native slot (None for a host-only slot)"""
    OUT = {}
    N = 0
    for J, E in enumerate(SELF.classes[K]["table"]):
      Q, M = entry_name(E)
      if M in HOST_ONLY:
        OUT[J] = None
        continue
      NUM = NUMBERED.match(M)
      if NUM and J > 0:
        N = int(NUM[1])
      OUT[J] = N
      N += 1
    return OUT

  def host_entry(SELF, K, SLOT):
    """the host table entry (class, method) for native slot SLOT of class K. Native slot 7 is V7 or, where the native
    function takes flags or a context, the host's input_with_flags and input_with_context, so an override of any of
    them is the host's version of that slot"""
    MAP = SELF.native_index(K)
    FOUND = []
    for J, N in MAP.items():
      if N == SLOT:
        FOUND.append(entry_name(SELF.classes[K]["table"][J]))
    if SLOT == 7:
      for E in SELF.classes[K]["table"]:
        Q, M = entry_name(E)
        if M in HOST_ONLY and Q == K:
          return Q, M
    return FOUND[0] if FOUND else (None, None)


def read_classes(PATH):
  """tools/slot_class.tsv: tables of a descriptively named host class (`ForgeItemWindow`), which no address in a name
  binds. Columns are the table, the class and what proves it (the native constructor that stores the table)"""
  OUT = {}
  if PATH.is_file():
    for L in PATH.read_text().splitlines():
      F = L.split("\t")
      if len(F) >= 3 and not L.startswith("#") and F[2].strip():
        OUT[F[0]] = F[1]
  return OUT


def bind(TABLES, TREE):
  """native table name -> host class name. A table may be named after one class (`__vt__9V8029BDD0`) while the host
  models it with another that has the same address in its name (`Menu8029BDD0`), the one with the most slots wins.
  tools/slot_class.tsv binds the tables of classes with a descriptive name"""
  OUT = {}
  BY_ADDRESS = defaultdict(list)
  for K in TREE.classes:
    for A in ADDRESS.findall(K):
      BY_ADDRESS[A.upper()].append(K)
  NAMED = {M[1]: M[2] for M in re.finditer(r"^(\w+) = \.data:0x([0-9A-F]{8});", SYMBOLS.read_text(), re.M)}
  for T in TABLES:
    CANDS = []
    K = table_class(T)
    if K and K in TREE.classes:
      CANDS.append(K)
    ADDR = re.match(r"^lbl_([89][0-9A-F]{7})$", T)
    if ADDR:
      A = ADDR[1]
    else:
      # a table with a name of its own (SALLY_MENU_VTABLE) is found by its address
      FOUND = ADDRESS.findall(K or "")
      A = FOUND[-1].upper() if FOUND else NAMED.get(T)
    if A:
      CANDS += [C for C in BY_ADDRESS.get(A, []) if C.upper().endswith(A) or re.search(A + r"(?:_|$)", C.upper())]
    if CANDS:
      OUT[T] = max(CANDS, key=lambda C: (len(TREE.classes[C]["table"]), C == K))
  for T, K in read_classes(CLASSES).items():
    if T in TABLES and K in TREE.classes:
      OUT[T] = K
  return OUT


def references():
  """view_scan's last per unit results (the names every function body mentions), for reachability by name. This is
  the tool's own cache under build/, written by tools/view_scan.py"""
  P = Path("build/view_scan/results.pickle")
  if not P.is_file():
    return None
  VR, *_ = pickle.loads(P.read_bytes())
  return VR


def reached(VR):
  if VR is None:
    return None, {}
  RES = [R for R in VR if not R.get("error")]
  SEEN = VS.reachable(RES)
  USERS = defaultdict(set)
  for R in RES:
    for F, NAMES in R.get("refs", {}).items():
      for N in NAMES:
        USERS[N].add(F)
  return SEEN, USERS


def build_rows(TABLES, TREE, BOUND, SEEN, USERS, BODIES):
  ROWS = []
  BYCLASS = {K: T for T, K in BOUND.items()}

  def class_reached(K):
    if SEEN is None:
      return "?"
    return "yes" if K in SEEN else "no"

  def bodies(Q, M):
    return BODIES.get((Q, M), [])

  def mentions(Q, M, F):
    return any(B is not None and F in B for B in bodies(Q, M))

  def empty_native(F):
    B = bodies("", F)
    return bool(B) and all(X is not None and not X for X in B)

  def empty_host(Q, M):
    B = bodies(Q, M)
    return bool(B) and all(X is not None and not X for X in B)

  for T, SLOTS in sorted(TABLES.items()):
    K = BOUND.get(T)
    if K is None:
      CONSTRUCTORS = sorted(F for F in USERS.get(T, ()) if F in GAME_FUNCTIONS or F.startswith(("fn_", "__ct__")))
      LIVE = [F for F in CONSTRUCTORS if SEEN is not None and F in SEEN]
      ROWS.append({"table": T, "class": "-", "slot": "-", "kind": "no-class", "native": ",".join(CONSTRUCTORS[:4]),
                   "base": "-", "host": "-", "reached": ("yes" if LIVE else "no") if SEEN is not None else "?",
                   "scan": "native-only" if not LIVE else "unproven"})
      continue
    BASE = TREE.base(K)
    BT = BYCLASS.get(BASE) if BASE else None
    BSLOTS = TABLES.get(BT, []) if BT else []
    for I, F in enumerate(SLOTS):
      if F is None or I == 0:
        continue
      BF = BSLOTS[I] if I < len(BSLOTS) else None
      Q, M = TREE.host_entry(K, I)
      ROW = {"table": T, "class": K, "slot": I, "native": F, "base": BF or "-", "host": "-",
             "reached": class_reached(K), "scan": "unproven"}
      if M is None:
        # the host class has no slot at all for a function the native one runs
        if not empty_native(F):
          ROWS.append(dict(ROW, kind="no-slot"))
        continue
      ROW["host"] = f"{Q}::{M}"
      if Q == K:
        if BF == F and BT is not None:
          ROWS.append(dict(ROW, kind="extra"))
        elif empty_host(Q, M) and not empty_native(F):
          ROWS.append(dict(ROW, kind="empty-override"))
        continue
      QT = BYCLASS.get(Q)
      QF = TABLES.get(QT, [])[I] if QT and I < len(TABLES.get(QT, [])) else None
      if QT is not None and QF == F:
        continue
      if QF is not None and empty_native(F) and empty_native(QF):
        continue
      if QT is None and mentions(Q, M, F):
        continue
      if empty_native(F) and (empty_host(Q, M) or not bodies(Q, M)):
        continue
      ROWS.append(dict(ROW, kind="missing", base=QF or "-"))
  for R in ROWS:
    if R["reached"] == "no" and R["scan"] == "unproven":
      R["scan"] = "host-unused"
  return ROWS


def read_allow(PATH):
  ALLOW_ROWS = {}
  if not PATH.is_file():
    return ALLOW_ROWS
  for L in PATH.read_text().splitlines():
    if not L.strip() or L.startswith("#"):
      continue
    C = L.split("\t")
    if C[0] == "table":
      continue
    C += [""] * (len(ALLOW_COLUMNS) - len(C))
    ALLOW_ROWS[(C[0], C[1], C[2])] = dict(zip(ALLOW_COLUMNS, C))
  return ALLOW_ROWS


def row_key(R):
  return (R["table"], str(R["slot"]), R["kind"])


def main():
  P = argparse.ArgumentParser(description=__doc__.split("\n")[0])
  P.add_argument("--check", action="store_true", help="fail on a row missing from tools/slot_allow.tsv")
  P.add_argument("--reuse", action="store_true", help="judge the last scan again without compiling")
  P.add_argument("--jobs", type=int, default=4)
  P.add_argument("--out", default=str(OUT_DEFAULT))
  P.add_argument("--units", nargs="*", help="scan only these units (no check)")
  P.add_argument("--dump-classes", action="store_true", help="print every host class table and exit")
  O = P.parse_args()
  PICKLE = CACHE / "results.pickle"
  if O.reuse and PICKLE.is_file():
    # the scan's own cache under build/
    RESULTS = pickle.loads(PICKLE.read_bytes())
  else:
    RESULTS = scan_all(O.jobs, O.units or host_units())
    if not O.units:
      PICKLE.write_bytes(pickle.dumps(RESULTS))
  ERRORS = [R for R in RESULTS if R.get("error")]
  TREE = Tree(RESULTS)
  TABLES = native_tables()
  TABLES.update(dol_tables(TABLES))
  BOUND = bind(TABLES, TREE)
  if O.dump_classes:
    for K, C in sorted(TREE.classes.items()):
      print(K, "<-", ",".join(C["bases"][:2]), "|", C["file"], "|", " ".join(entry_name(E)[0] + "::" + entry_name(E)[1] if entry_name(E)[0] else E
                                                                          for E in C["table"]))
    return 0
  VR = references()
  if VR is None:
    print("build/view_scan/results.pickle is missing, run tools/view_scan.py first (its reachability is used)")
    return 2
  SEEN, USERS = reached(VR)
  ROWS = build_rows(TABLES, TREE, BOUND, SEEN, USERS, body_index())
  ALLOWED = read_allow(ALLOW)
  OUT = Path(O.out)
  OUT.parent.mkdir(parents=True, exist_ok=True)
  with OUT.open("w") as W:
    W.write("\t".join(COLUMNS) + "\n")
    for R in ROWS:
      A = ALLOWED.get(row_key(R), {})
      W.write("\t".join(str(X) for X in (R["table"], R["class"], R["slot"], R["kind"], R["native"], R["base"], R["host"],
                                           R["reached"], R["scan"], A.get("verdict", "unreviewed"), A.get("reason", ""))) + "\n")
  print(f"{len(TABLES)} native tables, {len(BOUND)} bound to a host class, {len(ROWS)} rows, {len(ERRORS)} units did not compile")
  if not O.check:
    return 0
  FAIL = []
  KEYS = {row_key(R): R for R in ROWS}
  for K, R in KEYS.items():
    A = ALLOWED.get(K)
    if A is None:
      FAIL.append(f"new row {K} {R['native']} host {R['host']} ({R['scan']})")
    elif A["scan"] != R["scan"]:
      FAIL.append(f"changed row {K}: reviewed as scan {A['scan']}, now {R['scan']}")
    elif A["verdict"] not in VERDICTS or not A["reason"].strip():
      FAIL.append(f"row {K} has verdict {A['verdict']!r} and reason {A['reason']!r}")
  for K in ALLOWED:
    if K not in KEYS:
      FAIL.append(f"stale allow row {K}")
  for R in ERRORS:
    FAIL.append(f"unit does not compile: {R['unit']}: {R['error']}")
  for L in FAIL:
    print(L)
  print(f"{len(FAIL)} findings")
  return 1 if FAIL else 0


if __name__ == "__main__":
  sys.exit(main())
