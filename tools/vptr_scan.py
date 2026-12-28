#!/usr/bin/env python3
"""List virtual calls whose table pointer can sit in the wrong place on x64.

CodeWarrior puts the vtable pointer of a class where its first virtual function is declared, MSVC (and gcc)
always put it at offset 0. A class that is a hand written view of an object (VSlots*, a class nothing ever
constructs) reads offset 0 of whatever record it is cast from, so a call through it takes the first word of
the object as a table. A C record that keeps a native table (STATIC_VTABLE, VTABLE_ADDRESS_*, a `VTBL` member)
has no MSVC table at all.

Each host unit (src/game and port/src/host/*.cpp) is preprocessed as the Aurora x64 build does and compiled
with gcc to DWARF, with a type probe on every receiver of a call to a name some class declares virtual, on
every operand of `delete` and on every pointer cast. The probe types give the receiver class. A row is written
for every call, delete and destructor call through a class that is
- pad: a data member is declared before its first virtual function (CodeWarrior's table pointer sits after it),
- base: a non-polymorphic base comes before the class that adds the first virtual function,
- multi: more than one base, a later one polymorphic,
- mimic: no object of the class (or of a class derived from it) is created anywhere (no `new`, object
  declaration, global, constructor definition, or host definition in port/src or the generated data), so every
  object behind it was made as another type.
A cast row is written for a cast into a polymorphic class from a record that is not polymorphic, a byte pointer or
an integer (void * sources are only counted in the class summary).

Verdicts (tools/vptr_allow.tsv): right (traced: the object is an instance of a real class and the slot lands on
the same method), wrong (the object's first word is not the table), host-unused (nothing the host runs names the
function), native-only (the body is not compiled for the host). The scanner calls a row host-unused itself when
the reachability pass (same as view_scan's) never reaches it, every other row is "unproven" until the allow file
names it. A site the scanner could not probe is a row with class `?`, never "right".

--check fails on a row missing from tools/vptr_allow.tsv, on an allow row that no longer matches a row, and on an
allow row whose scanner verdict changed since it was reviewed (a function that became reachable).
--stored lists the C records that keep a native table (macro stores) and every read of those fields.
"""

import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
import hashlib
import os
from pathlib import Path
import pickle
import re
import shutil
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parent))
import port_data_check
from port_offsets import CONTROL, CPP, NUMBER, RECORDS, ROOT, WORD, Source
import view_scan as VS
from unit_paths import game_headers, game_sources

OUT = Path("build/vptr_scan")
ALLOW = Path("tools/vptr_allow.tsv")
COLUMNS = ("unit", "file", "function", "line", "class", "flags", "form", "method", "slot", "receiver", "source",
           "casts into class", "scan", "verdict", "evidence")
ALLOW_COLUMNS = ("file", "function", "class", "slot", "scan", "verdict", "reason")
VERDICTS = {"right", "host-unused", "wrong", "native-only", "open"}
ROW_KINDS = ("call", "delete", "dtor", "cast", "missing")
# host units gcc cannot compile (windows or SDL headers), read by hand: none of the four first ones calls a game class,
# port_state_menus.cpp calls v21 and v22 of MenuWork.MODEL (typed Menu8028E500, same as menu.c) and non-virtual accessors,
# port_options.cpp and port_options_ui.cpp (ImGui, which gcc has no headers for) touch no game class
UNSCANNED = {"port/src/host/port_capture.cpp", "port/src/host/port_runtime.cpp", "port/src/host/port_symbolize.cpp",
             "port/src/host/sdk_thread.cpp", "port/src/host/port_options.cpp", "port/src/host/port_fixture.cpp",
             "port/src/host/port_state.cpp", "port/src/host/port_state_draw.cpp", "port/src/host/port_state_map.cpp",
             "port/src/host/port_state_menus.cpp", "port/src/host/port_state_options.cpp",
             "port/src/host/port_state_trace.cpp", "port/src/host/port_state_units.cpp",
             "port/src/host/port_options_ui.cpp",
             "port/src/host/port_controls.cpp", "port/src/host/port_textures.cpp", "port/src/host/port_page.cpp",
             "port/src/host/port_interp.cpp",
             # pf2: the profiler includes windows.h and calls no game class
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


# --- source scanning ---------------------------------------------------------------------------------------

def virtual_names(S):
  """names declared virtual in the unit: `virtual ... NAME (`"""
  V = S.values
  OUT = set()
  for i, T in enumerate(V):
    if T != "virtual":
      continue
    j = i + 1
    while j < len(V) and V[j] not in ("(", ";", "{", "}"):
      j += 1
    if j < len(V) and V[j] == "(" and j > i + 1:
      NAME = V[j - 1]
      if NAME == "operator" or (j > i + 2 and V[j - 2] == "operator"):
        continue
      if WORD.fullmatch(NAME):
        OUT.add(NAME)
  return OUT


def receiver_span(S, i):
  """span of the expression a `->` or `.` at token i applies to, a named cast in front of its operand included"""
  V = S.values
  A = S.operand_start(i)
  if A > 0 and V[A] == "(" and V[A - 1] == ">":
    # static_cast<T *>(x) : operand_start stops at the parenthesis
    DEPTH, j = 0, A - 1
    while j >= 0:
      if V[j] == ">":
        DEPTH += 1
      elif V[j] == "<":
        DEPTH -= 1
        if DEPTH == 0:
          break
      j -= 1
    if j > 0 and V[j - 1] in VS.CASTS:
      return j - 1, i
  return S.unwrap(A, i)


def member_calls(S, NAMES):
  """(index of the name, op, span of the receiver) for `E -> NAME (` and `E . NAME (` in function bodies"""
  V = S.values
  OUT = []
  for i, T in enumerate(V):
    if T not in ("->", ".") or i + 2 >= len(V) or not S.functions[i]:
      continue
    NAME = V[i + 1]
    if NAME not in NAMES or V[i + 2] != "(":
      continue
    PREV = V[i - 1]
    if not (WORD.fullmatch(PREV) and PREV not in CONTROL or PREV in (")", "]")):
      continue
    BA, BB = receiver_span(S, i)
    if BA >= BB:
      continue
    OUT.append((i + 1, T, (BA, BB)))
  return OUT


def pointer_member_calls(S):
  """(index of ->*, span of the receiver) for `(E ->* F) (...)`"""
  V = S.values
  OUT = []
  for i, T in enumerate(V):
    if T in ("->", ".") and V[i + 1:i + 2] == ["*"] and S.functions[i]:
      A = S.operand_start(i)
      BA, BB = S.unwrap(A, i)
      if BA < BB:
        OUT.append((i + 1, (BA, BB)))
  return OUT


def delete_sites(S):
  """(index of delete, span of the operand)"""
  V = S.values
  OUT = []
  for i, T in enumerate(V):
    if T != "delete" or not S.functions[i]:
      continue
    j = i + 1
    if V[j:j + 2] == ["[", "]"]:
      j += 2
    END = VS.unary_end(S, j)
    if END is None or END == j:
      continue
    OUT.append((i, (j, END)))
  return OUT


def destructor_calls(S):
  """(index of ~, op, span of the receiver) for `E -> ~NAME (`"""
  V = S.values
  OUT = []
  for i, T in enumerate(V):
    if T in ("->", ".") and V[i + 1:i + 2] == ["~"] and S.functions[i] and i + 3 < len(V) and V[i + 3] == "(":
      BA, BB = receiver_span(S, i)
      if BA < BB:
        OUT.append((i + 2, T, (BA, BB)))
  return OUT


def references(S):
  """function (or data object) name -> names its body or initializer mentions, as view_scan.reachable wants them"""
  REFS = defaultdict(set)
  VAL = S.values
  DATA = ""
  DATA_PARENT = None
  for k, TOK in enumerate(VAL):
    if not S.functions[k]:
      if TOK == "=" and not DATA and k and VAL[k - 1] != "operator" and (S.parent.get(k) is None or VAL[S.parent[k]] == "{"):
        j = k - 1
        while j >= 0 and VAL[j] == "]":
          j = S.open.get(j, j) - 1
        DATA = VAL[j] if j >= 0 and WORD.fullmatch(VAL[j]) else ""
        DATA_PARENT = S.parent.get(k)
        continue
      if (TOK in (";", ",") and S.parent.get(k) == DATA_PARENT) or (DATA_PARENT is not None and k == S.close.get(DATA_PARENT)):
        DATA = ""
        DATA_PARENT = None
        continue
      if DATA and WORD.fullmatch(TOK) and TOK not in CONTROL:
        REFS[DATA].add(TOK)
      continue
    if WORD.fullmatch(TOK) and TOK not in CONTROL:
      PREV = VAL[k - 1] if k else ";"
      if VAL[k + 1:k + 2] == ["("] and ((WORD.fullmatch(PREV) and PREV not in VS.STATEMENT and PREV not in CONTROL)
                                         or (PREV == "*" and k > 1 and WORD.fullmatch(VAL[k - 2]) and VAL[k - 2] not in CONTROL)):
        continue
      REFS[S.functions[k]].add(TOK)
  return {F: sorted(N) for F, N in REFS.items()}


def static_names(S):
  """names of file-scope functions declared static in the unit text (every other name is one node tree-wide)"""
  V = S.values
  OUT = set()
  for i, T in enumerate(V):
    if T == "static" and not S.functions[i]:
      j = i + 1
      while j < len(V) and V[j] not in ("(", ";", "=", "{"):
        j += 1
      if j < len(V) and V[j] == "(" and WORD.fullmatch(V[j - 1]) and (j in S.close):
        END = S.close[j] + 1
        if END < len(V) and V[END] in ("{", "const", "noexcept"):
          OUT.add(V[j - 1])
  return OUT


def object_evidence(S, DEFINED):
  """class names the unit instantiates: `new NAME`, `NAME ident (;|(|=|[)` anywhere, `NAME ident` at file scope"""
  V = S.values
  OUT = defaultdict(set)
  for i, T in enumerate(V):
    if T == "new" and i + 1 < len(V):
      j = i + 1
      if V[j] == "(":
        j = S.close.get(j, j) + 1
      while j < len(V) and V[j] in ("struct", "class", "const"):
        j += 1
      if j < len(V) and V[j] in DEFINED:
        OUT[V[j]].add("new")
    elif T in DEFINED:
      PREV = V[i - 1] if i else ";"
      if PREV in ("*", "&", "->", ".", "::", "~", "sizeof", "class", "struct", "public", "private", ":", "typedef"):
        continue
      NEXT = V[i + 1:i + 3]
      if len(NEXT) == 2 and WORD.fullmatch(NEXT[0]) and NEXT[0] not in CONTROL and NEXT[1] in (";", "(", "=", "[", ","):
        OUT[T].add("object")
  return OUT


# --- classes -----------------------------------------------------------------------------------------------

def position(D, REF):
  A = D.attrs(REF)
  try:
    return (int(A.get("decl_line", "0")), int(A.get("decl_column", "0")))
  except ValueError:
    return (0, 0)


def type_kind(T, REF):
  """a coarse description of a parameter or return type"""
  D = T.dw
  if REF is None:
    return "void"
  PLAIN = D.strip(REF)
  TAG = D.tag(PLAIN)
  if TAG in ("pointer_type", "reference_type"):
    return "ptr"
  if TAG == "base_type":
    NAME = D.name(PLAIN)
    if "float" in NAME or "double" in NAME:
      return NAME
    return "int%s" % (D.size(PLAIN) or "")
  if TAG == "enumeration_type":
    return "int%s" % (D.size(PLAIN) or 4)
  if TAG in RECORDS:
    return "record"
  return TAG or "?"


def read_classes(T, DEFINED):
  """class name -> info over one DWARF dump, members in declaration order"""
  D = T.dw
  OUT = {}
  for REF, N in D.nodes.items():
    if N.tag not in ("class_type", "structure_type") or D.attrs(REF).get("declaration"):
      continue
    NAME = D.name(REF)
    if not NAME or NAME not in DEFINED:
      continue
    BASES, DATA, VIRTUALS, DEFINED_HERE = [], [], [], []
    OWN_VPTR = False
    for C in N.children:
      TAG = D.tag(C)
      if TAG == "inheritance":
        BREF = T.record(D.ref(C))
        BASES.append((T.name(D.ref(C)), BREF, "virtuality" in D.attrs(C)))
      elif TAG == "member":
        if D.name(C).startswith("_vptr"):
          OWN_VPTR = True
        elif "data_member_location" in D.attrs(C) or "data_bit_offset" in D.attrs(C):
          DATA.append((position(D, C), D.name(C)))
      elif TAG == "subprogram":
        A = D.attrs(C)
        NM = D.name(C)
        if "virtuality" in A:
          PARAMS = [type_kind(T, D.ref(X)) for X in D.nodes[C].children
                    if D.tag(X) == "formal_parameter" and not D.attrs(X).get("artificial")]
          VIRTUALS.append({"pos": position(D, C), "name": NM, "gcc": D.integer(C, "vtable_elem_location"),
                           "dtor": NM.startswith("~"), "ret": type_kind(T, D.ref(C)) if "type" in A else "void",
                           "params": PARAMS})
    OUT[NAME] = {"bases": BASES, "data": sorted(DATA), "virtuals": sorted(VIRTUALS, key=lambda X: X["pos"]),
                 "own_vptr": OWN_VPTR, "size": D.size(REF), "line": position(D, REF)[0]}
  return OUT


def defined_members(T, NAMES):
  """class name -> member names defined (a concrete subprogram naming a member as its specification) in this unit"""
  D = T.dw
  OUT = defaultdict(set)
  for REF, N in D.nodes.items():
    if N.tag != "subprogram" or "specification" not in N.attrs:
      continue
    SPEC = D.ref(REF, "specification")
    if SPEC is None or SPEC not in D.nodes:
      continue
    PARENT = D.nodes[SPEC].parent
    if PARENT is None or D.tag(PARENT) not in RECORDS:
      continue
    CLS = D.name(PARENT)
    if CLS in NAMES:
      OUT[CLS].add(D.name(SPEC))
  return OUT


def global_objects(T, NAMES):
  """class names with a file-scope variable (or array of them) of that class type"""
  D = T.dw
  OUT = set()
  for REF, N in D.nodes.items():
    if N.tag != "variable" or N.parent is None or D.tag(N.parent) not in ("compile_unit", "namespace"):
      continue
    VT = D.strip(D.ref(REF))
    while D.tag(VT) == "array_type":
      VT = D.strip(D.ref(VT))
    if D.tag(VT) in RECORDS and T.name(VT) in NAMES:
      OUT.add(T.name(VT))
  return OUT


# --- per unit ----------------------------------------------------------------------------------------------

def scan_unit(UNIT, TMP):
  TMP.mkdir(parents=True, exist_ok=True)
  IS_CPP = UNIT.endswith(".cpp") or bool(CPP.search(Path(UNIT).read_text(errors="replace")))
  F, PP = VS.preprocess(UNIT, True, IS_CPP, TMP)
  if PP.returncode:
    return {"unit": UNIT, "error": "host preprocess: " + VS.first_error(PP.stderr)}
  S = Source(PP.stdout, UNIT)
  RESULT = {"unit": UNIT, "cpp": IS_CPP, "refs": references(S), "static": sorted(static_names(S)), "classes": {},
            "sites": [], "casts": [], "created": {}, "omitted": 0}
  if not IS_CPP:
    shutil.rmtree(TMP, ignore_errors=True)
    return RESULT
  DEFS, ALIAS = VS.record_definitions(S)
  DEFINED = set(DEFS)
  NAMES = virtual_names(S)
  PROBES = []
  SITE_PROBE, DELETE_PROBE, CAST_PROBE, PTM_PROBE = [], [], [], []
  for IDX, OP, SPAN in member_calls(S, NAMES) + destructor_calls(S):
    SITE_PROBE.append((len(PROBES), IDX, OP, SPAN))
    PROBES.append(("b", SPAN, "", OP))
  for IDX, SPAN in delete_sites(S):
    DELETE_PROBE.append((len(PROBES), IDX, SPAN))
    PROBES.append(("b", SPAN, "", "->"))
  for IDX, SPAN in pointer_member_calls(S):
    PTM_PROBE.append((len(PROBES), IDX, SPAN))
    PROBES.append(("b", SPAN, "", "->"))
  for START, TYPE, SPAN in VS.casts(S):
    if SPAN[1] - SPAN[0] == 1 and NUMBER.fullmatch(S.values[SPAN[0]]):
      continue
    CAST_PROBE.append((len(PROBES), START, TYPE, SPAN))
    PROBES.append(("s", SPAN, TYPE, ""))
  OMIT = set()
  TEXT = STDERR = None
  for _ in range(6):
    TEXT, STDERR = VS.compile_dwarf(F, VS.instrument(S, PROBES, OMIT), TMP / "host.o", ["-femit-class-debug-always"])
    if TEXT is not None:
      break
    BAD = VS.error_lines(STDERR)
    NEW = {n for n, (_, (A, B), _, _) in enumerate(PROBES)
           if any((S.tokens[k].file, S.tokens[k].line) in BAD for k in range(A, B))} - OMIT
    if not NEW:
      NEW = set(range(len(PROBES))) - OMIT
      if not NEW:
        break
    OMIT |= NEW
  if TEXT is None:
    return {"unit": UNIT, "error": "host compile: " + VS.first_error(STDERR)}
  T = VS.Types(TEXT)
  CLASSES = read_classes(T, DEFINED)
  for K, C in CLASSES.items():
    C["file"] = DEFS.get(K, "")
    C["polymorphic"] = polymorphic(CLASSES, K, T)
  DEFD = defined_members(T, set(CLASSES))
  GLOBALS = global_objects(T, set(CLASSES))
  D = T.dw

  def probe(KEY):
    """(class name, pointer or object, spelled type) of a probed expression"""
    REF = T.probes.get(KEY)
    if REF is None:
      return "", "", ""
    PLAIN = D.strip(REF)
    KIND = "object"
    if D.tag(PLAIN) in ("pointer_type", "reference_type"):
      PLAIN = D.strip(D.ref(PLAIN))
      KIND = "pointer"
    NAME = T.name(PLAIN) if PLAIN is not None and D.tag(PLAIN) in RECORDS else ""
    return NAME, KIND, T.name(REF)

  def site(KIND, N, IDX, OP, SPAN, METHOD):
    BASE = {"kind": KIND, "function": S.functions[IDX], "file": S.tokens[IDX].file, "line": S.tokens[IDX].line,
            "method": METHOD, "form": OP, "recv": S.code(SPAN)[:120], "prov": VS.provenance(S, {}, {}, SPAN)}
    if N in OMIT:
      return dict(BASE, **{"class": "?", "ptr": "", "note": "probe omitted: the expression did not compile"})
    CLS, PTR, TNAME = probe(("b", N))
    return dict(BASE, **{"class": CLS, "ptr": PTR, "type": TNAME})

  for N, IDX, OP, SPAN in SITE_PROBE:
    RESULT["sites"].append(site("dtor" if S.values[IDX - 1] == "~" or S.values[IDX] == "~" else "call", N, IDX, OP, SPAN,
                                S.values[IDX]))
  for N, IDX, SPAN in DELETE_PROBE:
    RESULT["sites"].append(site("delete", N, IDX, "delete", SPAN, "~"))
  for N, IDX, SPAN in PTM_PROBE:
    RESULT["sites"].append(site("call", N, IDX, "->*", SPAN, "->*"))
  for N, START, TYPE, SPAN in CAST_PROBE:
    if N in OMIT:
      continue
    SREF = T.probes.get(("s", N))
    DREF = T.probes.get(("d", N))
    if DREF is None:
      continue
    TREC, TCLS = T.target(DREF)
    if not TCLS or TCLS not in CLASSES:
      continue
    SRC, SCLS, SPOLY = "", "", False
    if SREF is not None:
      SREC, SCLS = T.target(SREF)
      SRC = T.kind(SREF)
      SPOLY = SREC is not None and T.polymorphic(SREC)
    RESULT["casts"].append({"function": S.functions[START], "file": S.tokens[START].file, "line": S.tokens[START].line,
                            "target": TCLS, "source": SCLS, "source kind": SRC, "source poly": SPOLY,
                            "expr": S.code(SPAN)[:100]})
  LINES = {}
  for k, TOK in enumerate(S.tokens):
    if S.functions[k]:
      LINES.setdefault((TOK.file, TOK.line), S.functions[k])
  for FILE_, LINE_, FUNC, TARGET, SOURCE in VS.implicit_conversions(STDERR, LINES):
    TN = VS.type_name(TARGET)
    if TN in CLASSES:
      RESULT["casts"].append({"function": FUNC, "file": FILE_, "line": LINE_, "target": TN, "source": VS.type_name(SOURCE),
                              "source kind": VS.source_kind_text(SOURCE), "source poly": False, "expr": "(implicit)"})
  CREATED = {K: sorted(V) for K, V in object_evidence(S, DEFINED).items()}
  for K, V in DEFD.items():
    CREATED[K] = sorted(set(CREATED.get(K, [])) | {"defined:" + X for X in V})
  for K in GLOBALS:
    CREATED[K] = sorted(set(CREATED.get(K, [])) | {"global"})
  RESULT.update({"classes": CLASSES_OUT(CLASSES), "created": CREATED, "omitted": len(OMIT), "names": sorted(NAMES)})
  shutil.rmtree(TMP, ignore_errors=True)
  return RESULT


def CLASSES_OUT(CLASSES):
  OUT = {}
  for K, C in CLASSES.items():
    C = dict(C)
    C["bases"] = [(B[0], B[2]) for B in C["bases"]]
    OUT[K] = C
  return OUT


def polymorphic(CLASSES, K, T, DEPTH=0):
  C = CLASSES.get(K)
  if C is None or DEPTH > 8:
    return False
  if C["own_vptr"]:
    return True
  return any(B[1] is not None and T.polymorphic(B[1]) for B in C["bases"])


# --- tree-wide judgement -----------------------------------------------------------------------------------

def host_words():
  """identifiers in the host sources that are not game units: port/src and the generated data"""
  WORDS = set()
  for PATTERN in ("port/src/**/*.cpp", "port/src/**/*.c", "port/src/**/*.h"):
    for PATH in Path(".").glob(PATTERN):
      try:
        WORDS.update(re.findall(r"[A-Za-z_]\w*", PATH.read_text(errors="replace")))
      except OSError:
        pass
  # the generated tables name their functions only with the values of the dol
  WORDS.update(re.findall(r"[A-Za-z_]\w*", port_data_check.native_text()))
  return WORDS


class Tree:
  """class table over every unit, keyed (name, defining file)"""

  def __init__(SELF, RESULTS):
    SELF.classes = {}
    SELF.unit_classes = {}
    SELF.created = defaultdict(set)
    for R in RESULTS:
      if R.get("error"):
        continue
      SELF.unit_classes[R["unit"]] = R.get("classes", {})
      for K, C in R.get("classes", {}).items():
        SELF.classes.setdefault((K, C["file"]), C)
    for R in RESULTS:
      for K, EV in R.get("created", {}).items():
        C = SELF.unit_classes.get(R["unit"], {}).get(K)
        if C:
          SELF.created[(K, C["file"])].update(EV)
    SELF.derived = defaultdict(set)
    for KEY, C in SELF.classes.items():
      for B, _ in C["bases"]:
        for R in RESULTS:
          BC = SELF.unit_classes.get(R["unit"], {}).get(B)
          if BC and (B, BC["file"]) in SELF.classes:
            SELF.derived[(B, BC["file"])].add(KEY)
    SELF.words = host_words()
    SELF._real = {}

  def key(SELF, UNIT, NAME):
    C = SELF.unit_classes.get(UNIT, {}).get(NAME)
    return (NAME, C["file"]) if C else None

  def evidence(SELF, KEY):
    """how an object of this class (or a derived class) is made"""
    EV = {E for E in SELF.created.get(KEY, ()) if E in ("new", "object", "global") or E == "defined:" + KEY[0]}
    if EV:
      return sorted(EV)
    # a private view named like the unit it lives in is never found in port/src, a shared class name may be
    if not KEY[1].startswith("src/") and KEY[0] in SELF.words:
      return ["host:" + KEY[0]]
    return []

  def real(SELF, KEY, SEEN=None):
    if KEY in SELF._real:
      return SELF._real[KEY]
    SEEN = SEEN or set()
    if KEY in SEEN:
      return []
    SEEN.add(KEY)
    EV = SELF.evidence(KEY)
    if not EV:
      for D in SELF.derived.get(KEY, ()):
        EV = SELF.real(D, SEEN)
        if EV:
          EV = ["derived " + D[0] + ": " + EV[0]]
          break
    SELF._real[KEY] = EV
    return EV

  def flags(SELF, KEY, SEEN=None):
    C = SELF.classes.get(KEY)
    if C is None or not C["polymorphic"]:
      return set()
    OUT = set()
    if C["own_vptr"]:
      FIRST = C["virtuals"][0]["pos"] if C["virtuals"] else None
      if FIRST and any(P < FIRST for P, _ in C["data"]):
        OUT.add("pad")
      if C["bases"]:
        OUT.add("base")
    if len(C["bases"]) > 1:
      OUT.add("multi")
    SEEN = SEEN or set()
    for B, _ in C["bases"]:
      for U, UC in SELF.unit_classes.items():
        BC = UC.get(B)
        if BC and (B, BC["file"]) in SELF.classes and (B, BC["file"]) not in SEEN:
          SEEN.add((B, BC["file"]))
          OUT |= SELF.flags((B, BC["file"]), SEEN)
          break
    return OUT

  def slot(SELF, KEY, METHOD):
    """(msvc slot, signature text) of a virtual member: its index in the class's table"""
    for I, X in enumerate(vtable(SELF, KEY)):
      if X["name"] == METHOD or (X["dtor"] and METHOD.startswith("~")):
        return I, X["sig"]
    return None, ""


def vtable(TREE, KEY, DEPTH=0):
  """the MSVC vtable of a class: a list of {name, sig, owner}. a base's slots come first, a member with the same name
  and parameter count overrides its slot, a destructor overrides a destructor, anything else adds a slot"""
  C = TREE.classes.get(KEY)
  if C is None or DEPTH > 8:
    return []
  TABLE = []
  for B, _ in C["bases"]:
    for U, UC in TREE.unit_classes.items():
      BC = UC.get(B)
      if BC and (B, BC["file"]) in TREE.classes:
        if TREE.classes[(B, BC["file"])]["polymorphic"] and not TABLE:
          TABLE = [dict(X) for X in vtable(TREE, (B, BC["file"]), DEPTH + 1)]
        break
  for V in C["virtuals"]:
    SIG = f"{V['ret']}({','.join(V['params'])})"
    for SLOT in TABLE:
      if (V["dtor"] and SLOT["dtor"]) or (not V["dtor"] and not SLOT["dtor"] and SLOT["name"] == V["name"]
                                          and len(SLOT["params"]) == len(V["params"])):
        SLOT.update({"name": V["name"], "sig": SIG, "ret": V["ret"], "params": V["params"], "owner": KEY[0]})
        break
    else:
      TABLE.append({"name": V["name"], "sig": SIG, "ret": V["ret"], "params": V["params"], "dtor": V["dtor"], "owner": KEY[0]})
  return TABLE


def compare_tables(TREE, MIMIC, REAL):
  """slots of a mimic class against a real class: (slot, mimic name, mimic sig, real name, real sig, ok)"""
  M, R = vtable(TREE, MIMIC), vtable(TREE, REAL)
  OUT = []
  for I, X in enumerate(M):
    Y = R[I] if I < len(R) else None
    OK = Y is not None and X["ret"] == Y["ret"] and X["params"] == Y["params"]
    OUT.append((I, X["name"], X["sig"], Y["name"] if Y else "-", Y["sig"] if Y else "-", OK))
  return OUT


def reached_set(RESULTS):
  RES = []
  for R in RESULTS:
    if R.get("error"):
      continue
    RES.append({"unit": R["unit"], "refs": R.get("refs", {}), "params": {(F, R["unit"]): (False, []) for F in R.get("static", [])}})
  return VS.reachable(RES)


def build_rows(RESULTS, FULL):
  TREE = Tree(RESULTS)
  REACHED = reached_set(RESULTS) if FULL else None
  ROWS, SEEN = [], set()
  CASTS_INTO = defaultdict(lambda: defaultdict(int))
  for R in RESULTS:
    for C in R.get("casts", []):
      K = TREE.key(R["unit"], C["target"])
      if K in TREE.classes and TREE.classes[K]["polymorphic"] and not C["source poly"]:
        CASTS_INTO[K][C["source"] or C["source kind"]] += 1

  def node(R, FUNC):
    return (R["unit"], FUNC) if FUNC in R.get("static", []) else FUNC

  def casts_text(K):
    D = CASTS_INTO.get(K, {})
    return "; ".join(f"{S or '?'}x{N}" for S, N in sorted(D.items(), key=lambda X: -X[1])[:6])

  for R in RESULTS:
    if R.get("error"):
      continue
    for S in R.get("sites", []):
      FUNC = S["function"]
      K = TREE.key(R["unit"], S["class"]) if S["class"] and S["class"] != "?" else None
      if S["class"] == "?" or S["class"] == "":
        FLAGS, EV = {"missing"}, []
      elif K is None or K not in TREE.classes or not TREE.classes[K]["polymorphic"]:
        continue
      else:
        EV = TREE.real(K)
        FLAGS = TREE.flags(K) | (set() if EV else {"mimic"})
        if not FLAGS:
          continue
      SLOT, SIG = (TREE.slot(K, S["method"].lstrip("~")) if K and S["method"] != "->*" else (None, ""))
      if S["kind"] in ("delete", "dtor") and K:
        SLOT, SIG = 0, "dtor"
      ROWKEY = (S["file"], FUNC, K[0] if K else "?", S["method"], S["line"])
      if ROWKEY in SEEN:
        continue
      SEEN.add(ROWKEY)
      REACH = REACHED is None or node(R, FUNC) in REACHED
      ROWS.append({"unit": R["unit"], "file": S["file"], "function": FUNC, "line": S["line"],
                   "class": K[0] if K else "?", "flags": ",".join(sorted(FLAGS)), "form": S["kind"] + S["form"],
                   "method": S["method"], "slot": "" if SLOT is None else str(SLOT), "receiver": S["recv"],
                   "source": S["prov"] or "", "casts into class": casts_text(K) if K else "", "sig": SIG,
                   "defined in": K[1] if K else "", "real": ", ".join(EV[:2]),
                   "scan": "unproven" if REACH else "host-unused",
                   "evidence": ("probe omitted: " + S.get("note", "")) if FLAGS == {"missing"} else ""})
    for C in R.get("casts", []):
      K = TREE.key(R["unit"], C["target"])
      if K is None or K not in TREE.classes or not TREE.classes[K]["polymorphic"] or C["source poly"]:
        continue
      if C["source kind"] in ("void", "scalar pointer", "pointer", ""):
        continue
      EV = TREE.real(K)
      FLAGS = TREE.flags(K) | (set() if EV else {"mimic"})
      FUNC = C["function"]
      ROWKEY = (C["file"], FUNC, K[0], "cast", C["line"], C["source"])
      if ROWKEY in SEEN:
        continue
      SEEN.add(ROWKEY)
      REACH = REACHED is None or node(R, FUNC) in REACHED
      ROWS.append({"unit": R["unit"], "file": C["file"], "function": FUNC, "line": C["line"], "class": K[0],
                   "flags": ",".join(sorted(FLAGS)) or "real", "form": "cast", "method": "", "slot": "",
                   "receiver": C["expr"], "source": f"{C['source'] or C['source kind']}", "casts into class": casts_text(K),
                   "sig": "", "defined in": K[1], "real": ", ".join(EV[:2]),
                   "scan": "info", "evidence": ""})
  ROWS.sort(key=lambda X: (X["scan"], X["file"], X["function"], X["line"]))
  return ROWS, TREE


TABLE_MACRO = r"(?:STATIC_VTABLE|VTABLE_ADDRESS[A-Za-z_0-9]*|MENU_VTABLE[A-Za-z_0-9]*|VISITOR_TABLE|STATIC_VISITOR_TABLE)"
TABLE_STORE = re.compile(r"(?:\.|->)\)?([A-Za-z_]\w*)\)?\s*=\s*[^;=]*" + TABLE_MACRO + r"\(")


def stored_tables():
  """members that receive a native table through the store macros, with every use of the same member name in the same
  file that is not a store: (file, member, stores, [(line, text)]). a use that indexes the table or calls a slot by a fixed
  byte offset is a row for task 2, an embedded object whose slot is called (`P->m6c.v2()`) is a call row above"""
  OUT = []
  for PATH in [Path(P) for P in game_headers() + game_sources()]:
    TEXT = PATH.read_text(errors="replace")
    LINES = TEXT.splitlines()
    MEMBERS = defaultdict(int)
    for M in TABLE_STORE.finditer(TEXT):
      MEMBERS[M[1]] += 1
    for NAME, STORES in sorted(MEMBERS.items()):
      USES = []
      for M in re.finditer(r"(?:\.|->)" + re.escape(NAME) + r"\b(?!\s*=[^=])", TEXT):
        LINE = TEXT.count("\n", 0, M.start()) + 1
        USES.append((LINE, LINES[LINE - 1].strip()[:110]))
      OUT.append((PATH.as_posix(), NAME, STORES, USES))
  return OUT


def read_allow(PATH):
  ALLOWED, BAD = {}, []
  if not PATH.is_file():
    return ALLOWED, BAD
  with PATH.open(encoding="utf-8", newline="") as F:
    for N, ROW in enumerate(csv.reader(F, delimiter="\t"), 1):
      if not ROW or ROW[0].startswith("#"):
        continue
      if ROW == list(ALLOW_COLUMNS):
        continue
      if len(ROW) != len(ALLOW_COLUMNS):
        BAD.append(f"{PATH}:{N}: expected {len(ALLOW_COLUMNS)} columns, found {len(ROW)}")
        continue
      D = dict(zip(ALLOW_COLUMNS, ROW))
      if D["verdict"] not in VERDICTS:
        BAD.append(f"{PATH}:{N}: verdict {D['verdict']!r} is not one of {sorted(VERDICTS)}")
        continue
      if not D["reason"].strip() or D["reason"].strip().lower() in ("missing", "unknown", "?"):
        BAD.append(f"{PATH}:{N}: reason is {D['reason']!r}, a row without traced evidence is not right")
        continue
      ALLOWED[(D["file"], D["function"], D["class"], D["slot"])] = D
  return ALLOWED, BAD


def row_key(R):
  # a function with several calls through one class and slot is one row
  return (R["file"], R["function"], R["class"], R["slot"] if R["slot"] else (R["form"] if R["form"] == "cast" else R["method"]))


def main():
  P = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  P.add_argument("--check", action="store_true", help="fail on rows missing from the allow file and on stale allow rows")
  P.add_argument("--allow", type=Path, default=ALLOW)
  P.add_argument("--out", type=Path, default=OUT)
  P.add_argument("--jobs", type=int, default=4)
  P.add_argument("--root", type=Path, default=ROOT, help="tree to scan (default this checkout)")
  P.add_argument("--reuse", action="store_true", help="judge the last full scan again without compiling")
  P.add_argument("--stored", action="store_true", help="list the C records that keep a native table")
  P.add_argument("units", nargs="*", help="scan only these source files")
  O = P.parse_args()
  OUTDIR = O.out if O.out.is_absolute() else (ROOT / O.out)
  ALLOWFILE = O.allow if O.allow.is_absolute() else (ROOT / O.allow)
  UNITS_ARG = [U if (O.root / U).exists() else str(Path(U).resolve()) for U in O.units]
  os.chdir(O.root)
  if O.stored:
    for FILE, NAME, STORES, USES in stored_tables():
      print(f"{FILE}\t{NAME}\tstores {STORES}\tuses {len(USES)}")
      for LINE, TEXT in USES:
        print(f"    {LINE}: {TEXT}")
    return 0
  SKIP = {L for L in Path("port/skip_units.txt").read_text().splitlines() if L.startswith("src/")}
  UNITS = [VS.relative(U) for U in UNITS_ARG] or (
    [U for U in game_sources() if U not in SKIP]
    + sorted(set(X.as_posix() for X in Path("port/src/host").glob("*.cpp")) - UNSCANNED))
  TMP = OUTDIR / "tmp"
  shutil.rmtree(TMP, ignore_errors=True)
  TMP.mkdir(parents=True, exist_ok=True)

  def job(UNIT):
    KEY = hashlib.sha1(UNIT.encode()).hexdigest()[:12]
    try:
      return scan_unit(UNIT, TMP / KEY)
    except Exception as E:
      import traceback
      return {"unit": UNIT, "error": f"scanner: {type(E).__name__}: {E} {traceback.format_exc()[-600:]}"}

  START = time.time()
  CACHE = OUTDIR / "results.pickle"
  if O.reuse and CACHE.is_file():
    # the pickle is this scanner's own output from the last full run in this tree
    RESULTS = pickle.loads(CACHE.read_bytes())
  else:
    with ThreadPoolExecutor(O.jobs) as POOL:
      RESULTS = list(POOL.map(job, UNITS))
    OUTDIR.mkdir(parents=True, exist_ok=True)
    if not O.units:
      CACHE.write_bytes(pickle.dumps(RESULTS))
  print(f"scanned in {time.time() - START:.0f}s", file=sys.stderr)
  shutil.rmtree(TMP, ignore_errors=True)
  ROWS, TREE = build_rows(RESULTS, not O.units)
  OUTDIR.mkdir(parents=True, exist_ok=True)
  with (OUTDIR / "rows.tsv").open("w", encoding="utf-8", newline="") as F:
    W = csv.DictWriter(F, COLUMNS + ("sig", "defined in", "real"), delimiter="\t", lineterminator="\n", extrasaction="ignore")
    W.writeheader()
    ALLOWED, BAD = read_allow(ALLOWFILE)
    for R in ROWS:
      A = ALLOWED.get(row_key(R))
      R["verdict"] = A["verdict"] if A else ("host-unused" if R["scan"] == "host-unused" else "")
      W.writerow(R)
  ERRORS = [R for R in RESULTS if R.get("error")]
  with (OUTDIR / "errors.tsv").open("w", encoding="utf-8") as F:
    for R in ERRORS:
      F.write(f"{R['unit']}\t{R['error']}\n")
    for R in RESULTS:
      if R.get("omitted"):
        F.write(f"{R['unit']}\tomitted {R['omitted']} probes\n")
  COUNTS = defaultdict(int)
  for R in ROWS:
    COUNTS[R["scan"]] += 1
  print(f"{len(UNITS)} units, {len(ROWS)} rows ({', '.join(f'{K} {V}' for K, V in sorted(COUNTS.items()))}), "
        f"{len(ERRORS)} unit errors")
  if not O.check:
    return 0
  FAILED = list(BAD)
  FAILED += [f"{R['unit']}: {R['error']}" for R in ERRORS]
  STORED_ALLOWED = set()
  STORED_FILE = ALLOWFILE.with_name("vptr_stored_allow.tsv")
  if STORED_FILE.is_file():
    for LINE in STORED_FILE.read_text().splitlines():
      if LINE and not LINE.startswith("#"):
        COLS = LINE.split("\t")
        STORED_ALLOWED.add((COLS[0], COLS[1], COLS[2]))
  STORED_USED = set()
  for FILE, NAME, STORES, USES in stored_tables():
    for LINE, TEXT in USES:
      KEY = (FILE, NAME, TEXT)
      if KEY in STORED_ALLOWED:
        STORED_USED.add(KEY)
      else:
        FAILED.append("unreviewed stored table use\t" + "\t".join((FILE, NAME, str(LINE), TEXT)))
  if not O.units:
    for KEY in sorted(STORED_ALLOWED - STORED_USED):
      FAILED.append("stale stored allow row\t" + "\t".join(KEY))
  USED = set()
  GROUPS = {}
  for R in ROWS:
    GROUPS.setdefault(row_key(R), []).append(R)
  for KEY, RS in GROUPS.items():
    if all(R["scan"] == "info" for R in RS):
      continue
    SCANS = {R["scan"] for R in RS}
    SCAN = "unproven" if "unproven" in SCANS else "host-unused"
    A = ALLOWED.get(KEY)
    if A is None:
      if SCAN == "host-unused":
        continue
      FAILED.append("unreviewed row\t" + "\t".join(RS[0][C] for C in ("file", "function", "class", "slot", "flags", "form", "receiver", "source")))
      continue
    USED.add(KEY)
    if A["scan"] != SCAN:
      FAILED.append("changed row\t" + "\t".join(KEY) + f"\tscanner said {A['scan']}, now {SCAN}")
  if not O.units:
    for KEY in sorted(set(ALLOWED) - USED):
      FAILED.append("stale allow row\t" + "\t".join(KEY))
  for LINE in FAILED:
    print(LINE)
  print(f"vptr_scan --check: {len(FAILED)} findings", file=sys.stderr)
  return 1 if FAILED else 0


if __name__ == "__main__":
  raise SystemExit(main())
