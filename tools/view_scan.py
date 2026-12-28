#!/usr/bin/env python3
"""List member reads through record views whose x64 layout differs from the record they point to.

Each host unit is preprocessed as the Aurora x64 build does, every member read in a function body gets a
gcc type probe, and the probe object's DWARF gives the record the read goes through (the view) and its x64
offsets. A second compile of the unit at native width (-m32, game SDK) gives the same view's native offsets.

Rows are (unit, file, function, view) with the members read and where the view's pointer came from:
- a record source (cast or implicit conversion from another record): each member's native offset is mapped
  into the source record, and the row is wrong when the source member sits at another x64 offset
- an untyped source (void *, a byte pointer, an integer, a parameter, a pointer member of another view):
  the row is listed when the view is private to a source file, holds a padding array before a member it
  reads, or its own native and x64 offsets differ

The x64 offsets are the port's real ones: the port is built with msvc, which starts a derived class after the whole base
(tail padding included) where the gcc dump the scanner reads starts it inside the base's padding, so the host record trees
lay every class out again by msvc's rules (Types.record_layout, checked against cl /d1reportAllClassLayout). A mimic that
read a window class at gcc's offsets looked right and was not.

Objects: a unit that declares a global as a record of its own, or as bytes, while another unit defines it as something
else (a string table read as a record of vectors) gets an "(object)" row when the sizes differ on either width or when
one side holds pointers and the other does not.

Bases: a view whose pointer starts at a global (base_scan.py follows casts, locals, parameters and return values) is laid
over that object's own compiled layouts, the generated game data included. A read that leaves the object, as the constants
behind a pointer table do, or lands on another member gets an "(at <object>)" row, also when the view's own row is allowed.

--check fails on a row missing from tools/view_allow.tsv, on an allow row that no longer matches, and on an allow row whose
scanner verdict or reads changed since it was triaged (the allow row keeps both in its scan and reads columns, so a record
change that turns a reviewed right row into a wrong one is reported).
"""

import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import base_scan
from port_offsets import (AURORA, CONTROL, CPP, NUMBER, POINTERS, RECORDS, ROOT, TYPE_WRAPPERS,
                          WORD, Dwarf, Source, command, flags)
from unit_paths import game_sources

OUT = Path("build/view_scan")
# the game heap allocators (arena.h) and the c++ and c library ones
ALLOCATORS = {"__nw__FUl", "__nwa__FUl", "malloc", "calloc", "ArenaAllocPlain", "ArenaAllocForFile", "ArenaAlloc"}
COPIERS = {"memset", "memcpy", "memmove", "MemFillWords", "bzero", "DCFlushRange", "DCStoreRange", "DCInvalidateRange"}
# the name registry returns whatever was registered under a name
REGISTRY = {"IdentFind2", "IdentFind"}
FREES = {"ArenaFree", "__dl__FPv", "__dla__FPv", "free"}
ALLOW = Path("tools/view_allow.tsv")
PREFIX = "__vs_"
PROBE = re.compile(PREFIX + r"([absdz])_(\d+)$")
CASTS = {"reinterpret_cast", "static_cast", "const_cast", "dynamic_cast"}
UNARY = {"&", "*", "-", "+", "!", "~", "++", "--"}
STATEMENT = {"return", "case", "else", "do"}
OFFSETOF = {"__builtin_offsetof", "offsetof", "PORT_OFFSET", "PORT_OFFSET_IDX", "sizeof", "__typeof__",
            "typeof", "decltype", "__alignof__", "alignof"}
BYTE_TYPES = {"u8", "s8", "char", "unsigned char", "signed char", "uint8_t", "int8_t", "_Bool", "bool"}
CANONICAL = re.compile(r"^[A-Za-z]+[89][0-9A-Fa-f]{7}[A-Za-z]*$")
PLACEHOLDER = re.compile(r"_[89][0-9A-Fa-f]{7}$|__\d+(?:_|$)")
PAD_NAME = re.compile(r"(?i)^_*(?:pad|unk|gap|skip|res|fill|dummy|x[\da-f]+$|f[\da-f]+$|b[\da-f]+$|_)")
COLUMNS = ("unit", "file", "function", "view", "kind", "source", "real record", "verdict", "reads", "evidence")
ALLOW_COLUMNS = ("file", "function", "view", "real record", "verdict", "scan", "reads", "reason")
VERDICTS = {"right", "host-unused", "wrong", "native-only"}
# what the scanner said about a row when it was triaged (rows it calls right are not listed)
SCANNED = {"wrong", "unresolved", "host-unused"}
DIAG = re.compile(r"^([^\n:]+):(\d+):(\d+): (warning|error|note): (.*)$", re.M)
CONVERSIONS = (
  re.compile(r"request for implicit conversion from '([^']+)' to '([^']+)'"),
  re.compile(r"invalid conversion from '([^']+)' to '([^']+)'"),
)
ASSIGNED = re.compile(r"(?:initialization of|assignment to) '([^']+)'(?: \{aka '[^']+'\})? from "
                      r"(?:incompatible pointer type )?'([^']+)'")
RETURNED = re.compile(r"returning '([^']+)'(?: \{aka '[^']+'\})? from a function with incompatible return type '([^']+)'")
EXPECTED = re.compile(r"expected '([^']+)'(?: \{aka '[^']+'\})? but argument is of type '([^']+)'")
PASSING = re.compile(r"passing argument \d+ of '[^']+' (?:makes pointer from integer|from incompatible pointer type)")


# --- source scanning -------------------------------------------------------------------------------------

def unary_end(S, i):
  """index after the unary expression that starts at token i, or None"""
  V = S.values
  if i >= len(V):
    return None
  if V[i] in UNARY:
    return unary_end(S, i + 1)
  if V[i] == "(" and i in S.close:
    CLOSE = S.close[i]
    if S.cast(i, CLOSE + 1) and CLOSE + 1 < len(V) and V[CLOSE + 1] not in (")", ";", ",", "]"):
      return unary_end(S, CLOSE + 1)
    j = CLOSE + 1
  elif V[i] in CASTS and V[i + 1:i + 2] == ["<"]:
    GT = template_end(S, i + 1)
    if GT is None or V[GT + 1:GT + 2] != ["("]:
      return None
    j = S.close[GT + 1] + 1
  elif WORD.fullmatch(V[i]) or NUMBER.fullmatch(V[i]) or V[i].startswith(('"', "'")):
    j = i + 1
    while V[j:j + 1] == ["::"] and j + 1 < len(V):
      j += 2
  else:
    return None
  while j < len(V):
    if V[j] in ("(", "[") and j in S.close:
      j = S.close[j] + 1
    elif V[j] in (".", "->") and j + 1 < len(V):
      j += 2
    elif V[j] in ("++", "--"):
      j += 1
    else:
      break
  return j


def template_end(S, LT):
  DEPTH, j = 0, LT
  while j < len(S.values):
    T = S.values[j]
    if T == "<":
      DEPTH += 1
    elif T == ">":
      DEPTH -= 1
      if not DEPTH:
        return j
    elif T == ">>":
      DEPTH -= 2
      if DEPTH <= 0:
        return None
    elif T in ("(", "["):
      j = S.close.get(j, j)
    elif T in (";", "{", "}"):
      return None
    j += 1
  return None


def inside_offsetof(S, i):
  PARENT = S.parent.get(i)
  while PARENT is not None:
    if PARENT > 0 and S.values[PARENT] == "(" and S.values[PARENT - 1] in OFFSETOF:
      return True
    PARENT = S.parent.get(PARENT)
  return False


def record_definitions(S):
  """record and typedef names defined in project files, with the defining file, and typedef aliases"""
  OUT = {}
  ALIAS = {}
  V = S.values
  for i, T in enumerate(V):
    if T not in ("struct", "union", "class"):
      continue
    j, NAME = i + 1, ""
    if j < len(V) and WORD.fullmatch(V[j]):
      NAME, j = V[j], j + 1
    k = j
    while k < len(V) and V[k] not in ("{", ";", "(", ")", ",", "=", "*"):
      k += 1
    if k >= len(V) or V[k] != "{" or k not in S.close:
      continue
    FILE = S.tokens[i].file
    if NAME:
      OUT.setdefault(NAME, FILE)
    if i and V[i - 1] == "typedef":
      m = S.close[k] + 1
      while m < len(V) and V[m] != ";":
        if WORD.fullmatch(V[m]) and V[m + 1:m + 2] in ([";"], [","]):
          OUT.setdefault(V[m], FILE)
        m = S.close.get(m, m) + 1
  # typedef aliases of a record defined in the project: typedef [struct] NAME ALIAS;
  for i, T in enumerate(V):
    if T != "typedef":
      continue
    j = i + 1
    if j < len(V) and V[j] in ("struct", "union", "class"):
      j += 1
    if j + 2 < len(V) and WORD.fullmatch(V[j]) and WORD.fullmatch(V[j + 1]) and V[j + 2] == ";" and V[j] in OUT:
      OUT.setdefault(V[j + 1], OUT[V[j]])
      ALIAS.setdefault(V[j + 1], V[j])
  return OUT, ALIAS


def accesses(S):
  """member reads in function bodies: index of the -> or . token, its base span, parent access, subscript"""
  V = S.values
  OUT = {}
  for i, T in enumerate(V):
    if T not in ("->", ".") or i + 1 >= len(V) or not WORD.fullmatch(V[i + 1]) or not S.functions[i]:
      continue
    PREV = V[i - 1]
    if not (WORD.fullmatch(PREV) and PREV not in CONTROL or PREV in (")", "]")):
      continue
    if PREV == "this" and T == ".":
      continue
    if inside_offsetof(S, i):
      continue
    A = S.operand_start(i)
    BA, BB = S.unwrap(A, i)
    PARENT, SUB = None, False
    if BB - BA >= 3 and WORD.fullmatch(V[BB - 1]) and V[BB - 2] in (".", "->") and (BB - 2) in OUT:
      PARENT = BB - 2
    elif V[BB - 1] == "]" and (BB - 1) in S.open:
      OPEN = S.open[BB - 1]
      PA, PB = S.unwrap(BA, OPEN)
      if PB - PA >= 3 and WORD.fullmatch(V[PB - 1]) and V[PB - 2] in (".", "->") and (PB - 2) in OUT:
        PARENT, SUB = PB - 2, True
    OUT[i] = {"op": T, "field": V[i + 1], "base": (A, i), "parent": PARENT, "sub": SUB}
  return OUT


def casts(S):
  """explicit pointer casts in function bodies: (start of cast, target text, operand span)"""
  V = S.values
  OUT = []
  for i, T in enumerate(V):
    if not S.functions[i]:
      continue
    if T == "(" and i in S.close:
      CLOSE = S.close[i]
      TYPE = S.cast(i, CLOSE + 1)
      if "*" not in TYPE or "(" in TYPE:
        continue
      PREV = V[i - 1] if i else ";"
      if (WORD.fullmatch(PREV) and PREV not in STATEMENT) or PREV in (")", "]") or inside_offsetof(S, i):
        continue
      END = unary_end(S, CLOSE + 1)
      if END is None or END == CLOSE + 1:
        continue
      OUT.append((i, TYPE, (CLOSE + 1, END)))
    elif T in CASTS and V[i + 1:i + 2] == ["<"]:
      GT = template_end(S, i + 1)
      if GT is None or V[GT + 1:GT + 2] != ["("] or (GT + 1) not in S.close:
        continue
      TYPE = " ".join(V[i + 2:GT])
      if "*" not in TYPE or "(" in TYPE:
        continue
      OUT.append((i, TYPE, (GT + 2, S.close[GT + 1])))
  return OUT


def calls(S):
  """direct calls in function bodies: (index of the callee name, callee, argument spans)"""
  V = S.values
  OUT = []
  for i, T in enumerate(V):
    if (not S.functions[i] or not WORD.fullmatch(T) or T in CONTROL or T in CASTS or T in STATEMENT
        or V[i + 1:i + 2] != ["("] or (i + 1) not in S.close):
      continue
    PREV = V[i - 1] if i else ";"
    if (WORD.fullmatch(PREV) and PREV not in STATEMENT) or PREV in ("*", "&", "::", ".", "->", "~", ">"):
      continue
    if inside_offsetof(S, i):
      continue
    PARENT = S.parent.get(i)
    if PARENT is not None and V[PARENT] == "(" and PARENT in S.close and S.cast(PARENT, S.close[PARENT] + 1):
      continue
    ARGS = [(A, B) for A, B in S.arguments(i + 2, S.close[i + 1])
            if any(WORD.fullmatch(X) or NUMBER.fullmatch(X) or X[0] in "\"'" for X in V[A:B])]
    OUT.append((i, T, ARGS))
  return OUT


def sizes(S):
  """sizeof uses in function bodies: (index of sizeof, operand span, enclosing call or '')"""
  V = S.values
  OUT = []
  for i, T in enumerate(V):
    if T != "sizeof" or not S.functions[i] or V[i + 1:i + 2] != ["("] or (i + 1) not in S.close:
      continue
    PARENT = S.parent.get(i)
    CALL = V[PARENT - 1] if PARENT and V[PARENT] == "(" and WORD.fullmatch(V[PARENT - 1]) else ""
    OUT.append((i, (i + 2, S.close[i + 1]), CALL))
  return OUT


def handlers(S):
  """functions a process script names as a word, they receive the process"""
  V = S.values
  OUT = set()
  for i in range(len(V) - 4):
    if V[i] == "(" and V[i + 1] == "ProcWord" and V[i + 2] == ")":
      j = i + 3 + (V[i + 3] == "&")
      if WORD.fullmatch(V[j]):
        OUT.add(V[j])
  return OUT


def instrument(S, PROBES, OMIT):
  """insert typedef probes; PROBES is a list of (kind, span, text, form)"""
  INSERTS = []
  for N, (KIND, (A, B), TYPE, FORM) in enumerate(PROBES):
    if N in OMIT or A >= B:
      continue
    CODE = TYPE if KIND == "z" else S.fragment((A, B))
    if KIND == "s":
      HEAD = (f"(({{ typedef __typeof__(({CODE})) {PREFIX}s_{N}; typedef {TYPE} {PREFIX}d_{N}; 0; }}), (")
      TAIL = "))"
    elif KIND == "z":
      HEAD = f"(({{ typedef __typeof__({CODE}) {PREFIX}z_{N}; 0; }}), "
      TAIL = ")"
    elif KIND == "a":
      HEAD = f"(({{ typedef __typeof__(({CODE})) {PREFIX}a_{N}; 0; }}), ("
      TAIL = "))"
    elif FORM == ".":
      HEAD = f"(*(({{ typedef __typeof__(({CODE})) {PREFIX}b_{N}; 0; }}), &("
      TAIL = ")))"
    else:
      HEAD = f"(({{ typedef __typeof__(({CODE})) {PREFIX}b_{N}; 0; }}), ("
      TAIL = "))"
    INSERTS.append((S.tokens[A].start, 0, -(B - A), HEAD))
    INSERTS.append((S.tokens[B - 1].end, 1, B - A, TAIL))
  INSERTS.sort(key=lambda X: (X[0], X[1], X[2]))
  OUT, POS = [], 0
  for AT, _, _, TEXT in INSERTS:
    OUT.append(S.text[POS:AT])
    OUT.append(TEXT)
    POS = AT
  OUT.append(S.text[POS:])
  return "".join(OUT)


# --- types -----------------------------------------------------------------------------------------------

class Types:
  """record layouts and probe results over one DWARF dump"""

  def __init__(SELF, TEXT, MSVC=False):
    SELF.dw = Dwarf(TEXT)
    SELF.probes = {}
    SELF.memo = {}
    # the x64 port is built with msvc, whose class layout differs from the gcc one the dump comes from (a derived
    # class starts after the whole base, tail padding included), so offsets and sizes are laid out again
    SELF.msvc = MSVC
    SELF.layouts = {}
    for REF, NODE in SELF.dw.nodes.items():
      if NODE.tag == "typedef":
        M = PROBE.fullmatch(SELF.dw.name(REF))
        if M:
          SELF.probes[(M[1], int(M[2]))] = SELF.dw.ref(REF)

  def name(SELF, REF):
    """the first name on a typedef chain"""
    while REF is not None:
      NAME = SELF.dw.name(REF)
      TAG = SELF.dw.tag(REF)
      if NAME and (TAG == "typedef" or TAG in RECORDS):
        return NAME
      if TAG not in TYPE_WRAPPERS:
        return NAME
      REF = SELF.dw.ref(REF)
    return ""

  def record(SELF, REF):
    REF = SELF.dw.strip(REF)
    return REF if SELF.dw.tag(REF) in RECORDS else None

  def target(SELF, REF):
    """(record, record name) a pointer type points to"""
    PLAIN = SELF.dw.strip(REF)
    if SELF.dw.tag(PLAIN) not in POINTERS:
      return None, ""
    INNER = SELF.dw.ref(PLAIN)
    REC = SELF.record(INNER)
    return REC, SELF.name(INNER) if REC is not None else ""

  def kind(SELF, REF):
    """what a source type is: record, void, bytes, integer or other"""
    PLAIN = SELF.dw.strip(REF)
    TAG = SELF.dw.tag(PLAIN)
    if TAG in POINTERS:
      INNER = SELF.dw.strip(SELF.dw.ref(PLAIN))
      if INNER is None:
        return "void"
      if SELF.dw.tag(INNER) in RECORDS:
        return "record"
      if SELF.dw.tag(INNER) == "base_type" and SELF.dw.size(INNER) == 1:
        return "bytes"
      if SELF.dw.tag(INNER) in POINTERS:
        return "pointer"
      return "scalar pointer"
    if TAG in ("base_type", "enumeration_type"):
      return "integer"
    return "other"

  def by_name(SELF, NAME, MEMBERS=None):
    for REF in SELF.dw.named_types.get(NAME, ()):
      REC = SELF.record(REF)
      if REC is None or SELF.dw.size(REC) is None:
        continue
      if MEMBERS is None or SELF.members(REC) == MEMBERS:
        return REC
    return None

  def members(SELF, REC):
    return tuple(SELF.dw.name(C) for C in SELF.dw.nodes[REC].children
                 if SELF.dw.tag(C) in ("member", "inheritance") and not SELF.dw.attrs(C).get("declaration"))

  def polymorphic(SELF, REC, DEPTH=0):
    if REC is None or DEPTH > 8:
      return False
    for C in SELF.dw.nodes[REC].children:
      if SELF.dw.tag(C) == "member" and SELF.dw.name(C).startswith("_vptr"):
        return True
      if SELF.dw.tag(C) == "inheritance" and SELF.polymorphic(SELF.record(SELF.dw.ref(C)), DEPTH + 1):
        return True
    return False

  # --- msvc x64 layout of what the gcc dump describes ------------------------------------------------------

  def type_layout(SELF, REF, DEPTH=0):
    """(size, alignment) of a type as msvc lays it out, None where the dump has nothing to go by"""
    P = SELF.dw.strip(REF)
    TAG = SELF.dw.tag(P)
    if P is None:
      return None
    if TAG in POINTERS:
      SIZE = SELF.dw.size(P) or 8
      return (SIZE, min(SIZE, 8))
    if TAG in RECORDS:
      L = SELF.record_layout(P, DEPTH + 1)
      return (L[0], L[1]) if L else None
    if TAG == "array_type":
      E = SELF.type_layout(SELF.dw.ref(P), DEPTH + 1)
      if E is None:
        return None
      COUNT = 1
      for N in SELF.dw.shape(P):
        COUNT = COUNT * N if N is not None and COUNT is not None else None
      return (E[0] * COUNT if COUNT is not None else 0, E[1])
    SIZE = SELF.dw.size(P)
    return (SIZE, min(SIZE, 8)) if SIZE else None

  def record_layout(SELF, P, DEPTH=0):
    """(size, alignment, {member DIE: offset}) of a record, or None when msvc's layout is not modelled for it (bit fields,
    virtual bases, a base that is neither first nor non-empty next to a polymorphic one): the gcc offsets stay then"""
    if P in SELF.layouts:
      return SELF.layouts[P]
    SELF.layouts[P] = None
    if DEPTH > 14:
      return None
    DW = SELF.dw
    UNION = DW.tag(P) == "union_type"
    OFFS = {}
    OFF, ALIGN = 0, 1
    BASES, MEMBERS, VPTR = [], [], False
    for C in DW.nodes[P].children:
      CT = DW.tag(C)
      if CT not in ("member", "inheritance") or DW.attrs(C).get("declaration"):
        continue
      if DW.integer(C, "bit_size") is not None or DW.integer(C, "data_bit_offset") is not None:
        return None
      if DW.integer(C, "data_member_location") is None and not UNION and CT == "inheritance":
        return None
      if CT == "inheritance":
        BASES.append(C)
      elif DW.name(C).startswith("_vptr"):
        VPTR = True
      else:
        MEMBERS.append(C)
    if VPTR:
      OFF, ALIGN = 8, 8
    for C in BASES:
      B = SELF.record_layout(SELF.dw.strip(SELF.dw.ref(C)), DEPTH + 1)
      if B is None:
        return None
      SIZE = B[0] if B[0] > 1 or B[3] else 0
      OFF = (OFF + B[1] - 1) // B[1] * B[1]
      OFFS[C] = OFF
      OFF += SIZE
      ALIGN = max(ALIGN, B[1])
    for C in MEMBERS:
      L = SELF.type_layout(SELF.dw.ref(C), DEPTH + 1)
      if L is None or not L[1]:
        return None
      if UNION:
        OFFS[C] = 0
        OFF = max(OFF, L[0])
      else:
        OFF = (OFF + L[1] - 1) // L[1] * L[1]
        OFFS[C] = OFF
        OFF += L[0]
      ALIGN = max(ALIGN, L[1])
    SIZE = (OFF + ALIGN - 1) // ALIGN * ALIGN
    # a plain record of unchanged members keeps what gcc made of it (packing and attributes show only there)
    GCC = DW.size(P)
    if not BASES and not VPTR and GCC == SIZE:
      GOFFS = {C: DW.integer(C, "data_member_location") for C in MEMBERS}
      if all(GOFFS[C] in (None, OFFS[C]) for C in MEMBERS):
        SELF.layouts[P] = (SIZE, ALIGN, {}, bool(MEMBERS or VPTR))
        return SELF.layouts[P]
    SELF.layouts[P] = (SIZE, ALIGN, OFFS, bool(MEMBERS or VPTR or BASES))
    return SELF.layouts[P]

  def tree(SELF, REF, DEPTH=0):
    """layout tree: ('rec', size, name, union, members), ('arr', size, count, elem), ('ptr', size, target),
    ('sc', size, what); a member is (name, offset, tree)"""
    KIND = SELF.dw.pointer_kind(REF) if REF is not None else ""
    if KIND == "32-bit game address slot":
      return ("sc", 4, "p32")
    if KIND == "pointer-width word":
      return ("sc", SELF.dw.size(REF), "word")
    P = SELF.dw.strip(REF)
    TAG = SELF.dw.tag(P)
    SIZE = SELF.dw.size(P) if P is not None else None
    if TAG in POINTERS:
      return ("ptr", SIZE, SELF.target(P)[1])
    if TAG in RECORDS:
      if P in SELF.memo:
        return SELF.memo[P]
      if DEPTH > 14:
        return ("sc", SIZE, "deep")
      SELF.memo[P] = ("sc", SIZE, "recursive")
      MEMBERS = []
      LAY = SELF.record_layout(P) if SELF.msvc else None
      if LAY:
        SIZE = LAY[0]
      for C in SELF.dw.nodes[P].children:
        CT = SELF.dw.tag(C)
        if CT not in ("member", "inheritance") or SELF.dw.attrs(C).get("declaration"):
          continue
        OFF = SELF.dw.integer(C, "data_member_location")
        if OFF is None:
          BIT = SELF.dw.integer(C, "data_bit_offset")
          OFF = BIT // 8 if BIT is not None else 0
        if LAY and C in LAY[2]:
          OFF = LAY[2][C]
        elif LAY and SELF.dw.name(C).startswith("_vptr"):
          OFF = 0
        NAME = SELF.dw.name(C)
        if CT == "inheritance":
          NAME = "::" + SELF.name(SELF.dw.ref(C))
        if SELF.dw.integer(C, "bit_size") is not None:
          SUB = ("sc", SELF.dw.integer(C, "byte_size") or 1, "bits")
        else:
          SUB = SELF.tree(SELF.dw.ref(C), DEPTH + 1)
        MEMBERS.append((NAME, OFF, SUB))
      NODE = ("rec", SIZE, SELF.name(P), TAG == "union_type", tuple(MEMBERS))
      SELF.memo[P] = NODE
      return NODE
    if TAG == "array_type":
      ELEM = SELF.tree(SELF.dw.ref(P), DEPTH + 1)
      COUNT = 1
      for N in SELF.dw.shape(P):
        COUNT = COUNT * N if N is not None and COUNT is not None else None
      if SELF.msvc and ELEM[1] and COUNT:
        SIZE = ELEM[1] * COUNT
      return ("arr", SIZE, COUNT, ELEM)
    return ("sc", SIZE, SELF.dw.describe(P) if P is not None else "void")


# --- layout trees ----------------------------------------------------------------------------------------

def find_member(NODE, NAME, DEPTH=0):
  if NODE[0] != "rec" or DEPTH > 8:
    return None
  for MNAME, OFF, SUB in NODE[4]:
    if MNAME == NAME:
      return OFF, SUB
  for MNAME, OFF, SUB in NODE[4]:
    if not MNAME or MNAME.startswith("::"):
      FOUND = find_member(SUB, NAME, DEPTH + 1)
      if FOUND:
        return OFF + FOUND[0], FOUND[1]
  return None


def resolve(NODE, PATH):
  OFF = 0
  for STEP in PATH:
    if STEP == "[]":
      if NODE[0] != "arr":
        return None
      NODE = NODE[3]
      continue
    FOUND = find_member(NODE, STEP)
    if FOUND is None:
      return None
    OFF += FOUND[0]
    NODE = FOUND[1]
  return OFF, NODE


def is_bytes(NODE):
  return NODE[0] == "sc" and NODE[1] == 1


def map_tree(NT, HT, N, SIZE, HOFF=0, PATH=()):
  """where native bytes N..N+SIZE of a record sit on x64: (status, x64 offset, member path, native leaf,
  x64 leaf, x64 start of the leaf). status is ok, pointer (part of a pointer), storage (a byte array) or gap"""
  if NT[0] == "rec" and HT[0] == "rec" and N == 0 and (SIZE == NT[1] or SIZE is None) and PATH:
    return "ok", HOFF, PATH, NT, HT, HOFF
  if NT[0] == "rec" and HT[0] == "rec":
    HAVE = [(k, M) for k, M in enumerate(NT[4]) if M[1] <= N < M[1] + max(M[2][1] or 0, 1)]
    if not HAVE:
      return "gap", HOFF + N, PATH, NT, HT, HOFF
    def rank(KM):
      _, (NAME, OFF, SUB) = KM
      return (OFF != N, SIZE is not None and SUB[1] != SIZE, SUB[0] in ("rec", "arr"), SUB[0] == "arr" and is_bytes(SUB[3]))
    k, (NAME, OFF, SUB) = min(HAVE, key=rank)
    HM = next((M for M in HT[4] if M[0] == NAME), None) if NAME else None
    if HM is None and k < len(HT[4]) and HT[4][k][0] == NAME:
      HM = HT[4][k]
    if HM is None:
      return "gap", HOFF + N, PATH, NT, HT, HOFF
    return map_tree(SUB, HM[2], N - OFF, SIZE, HOFF + HM[1], PATH + (NAME or "<anon>",))
  if NT[0] == "arr" and HT[0] == "arr":
    E, HE = NT[3], HT[3]
    STEP = E[1] or 0
    if STEP <= 0:
      return "gap", HOFF + N, PATH, NT, HT, HOFF
    if is_bytes(E):
      return "storage", HOFF + N, PATH, NT, HT, HOFF
    INDEX = N // STEP
    LAST = f"{PATH[-1] if PATH else ''}[{INDEX}]"
    return map_tree(E, HE, N - INDEX * STEP, SIZE, HOFF + INDEX * (HE[1] or 0), PATH[:-1] + (LAST,))
  if NT[0] == "ptr" or (NT[0] == "sc" and NT[2] == "word"):
    if N == 0 and (SIZE is None or SIZE == NT[1]):
      return "ok", HOFF, PATH, NT, HT, HOFF
    return "pointer", HOFF + N, PATH, NT, HT, HOFF
  if NT[0] == "sc" and HT[0] == "sc":
    return "ok", HOFF + N, PATH, NT, HT, HOFF
  return "gap", HOFF + N, PATH, NT, HT, HOFF


def pointerish(NODE):
  return NODE[0] == "ptr" or (NODE[0] == "sc" and NODE[2] == "word")


def has_p32(NODE, DEPTH=0):
  if DEPTH > 6:
    return False
  if NODE[0] == "sc":
    return NODE[2] == "p32"
  if NODE[0] == "arr":
    return has_p32(NODE[3], DEPTH + 1)
  if NODE[0] == "rec":
    return any(has_p32(SUB, DEPTH + 1) for _, _, SUB in NODE[4])
  return False


def view_like(NAME, DEFINED, T):
  """a record that copies part of another: defined in a source file, named after the function that uses it
  (Obj__43_80079E60, Ent_8004141C, It__1) or starting with a padding array"""
  if DEFINED.endswith("?"):
    return False
  if DEFINED and not DEFINED.startswith("include/"):
    return True
  if PLACEHOLDER.search(NAME):
    return True
  return bool(T) and prefix_padded(T[1]) and not CANONICAL.match(NAME)


def flatten(NT, HT, NOFF=0, HOFF=0, OUT=None, DEPTH=0):
  """leaves of a record pair: native offset -> (native size, x64 offset, pointer)"""
  if OUT is None:
    OUT = {}
  if DEPTH > 10 or NOFF > 0x20000:
    return OUT
  if NT[0] == "rec" and HT[0] == "rec":
    HM = {M[0]: M for M in HT[4] if M[0]}
    for k, (NAME, OFF, SUB) in enumerate(NT[4]):
      H = HM.get(NAME) if NAME else (HT[4][k] if k < len(HT[4]) else None)
      if H is not None:
        flatten(SUB, H[2], NOFF + OFF, HOFF + H[1], OUT, DEPTH + 1)
  elif NT[0] == "arr" and HT[0] == "arr" and not is_bytes(NT[3]) and NT[3][1] and HT[3][1]:
    for i in range(min(NT[2] or 1, 16)):
      flatten(NT[3], HT[3], NOFF + i * NT[3][1], HOFF + i * HT[3][1], OUT, DEPTH + 1)
  elif NT[0] == "arr" and is_bytes(NT[3]) and NT[1]:
    # a byte array (padding or bytes nobody typed): any read inside it is a candidate that cannot confirm
    OUT.setdefault(("bytes", NOFF), (NT[1], HOFF, False))
  elif NT[0] != "arr":
    OUT.setdefault(NOFF, (NT[1], HOFF, pointerish(NT)))
  return OUT


def prefix_padded(NODE):
  """the record starts with a byte array named like padding, so it skips the start of a larger record"""
  if NODE[0] != "rec" or not NODE[4] or NODE[3]:
    return False
  NAME, OFF, SUB = min(NODE[4], key=lambda M: M[1])
  return OFF == 0 and SUB[0] == "arr" and is_bytes(SUB[3]) and bool(PAD_NAME.match(NAME or "_"))


def padded_before(NODE, LIMIT, OFF=0, DEPTH=0):
  """a byte array named like padding starts before LIMIT"""
  if NODE[0] != "rec" or DEPTH > 6:
    return False
  for NAME, MOFF, SUB in NODE[4]:
    if OFF + MOFF >= LIMIT:
      continue
    if SUB[0] == "arr" and is_bytes(SUB[3]) and PAD_NAME.match(NAME or "_"):
      return True
    if SUB[0] == "rec" and padded_before(SUB, LIMIT, OFF + MOFF, DEPTH + 1):
      return True
  return False


# --- per unit --------------------------------------------------------------------------------------------

def preprocess(UNIT, HOST, IS_CPP, TMP):
  F = flags(IS_CPP, HOST, AURORA, TMP)
  if not HOST:
    F = F + ["-malign-double"]
  PP = command(F + ["-E", UNIT])
  return F, PP


def compile_dwarf(F, TEXT, OBJ, EXTRA=()):
  C = command(F + ["-fpreprocessed", "-c", "-O0", "-g", "-gdwarf-4", "-fkeep-inline-functions",
                   "-fkeep-static-functions", "-fno-eliminate-unused-debug-types",
                   "-Wno-error=incompatible-pointer-types", "-Wno-error=int-conversion",
                   "-Wno-error=return-mismatch", *EXTRA, "-o", str(OBJ), "-"], TEXT)
  if C.returncode:
    return None, C.stderr
  D = command(["readelf", "--debug-dump=info", str(OBJ)])
  OBJ.unlink()
  return D.stdout, C.stderr


def first_error(TEXT):
  for LINE in (TEXT or "").splitlines():
    if "error" in LINE:
      return LINE.strip()[:300]
  return (TEXT or "").strip().split("\n")[0][:300]


def relative(NAME):
  P = Path(NAME)
  if P.is_absolute():
    try:
      return P.relative_to(Path.cwd()).as_posix()
    except ValueError:
      return NAME
  return NAME


def error_lines(TEXT):
  return {(relative(M[1]), int(M[2])) for M in DIAG.finditer(TEXT or "") if M[4] == "error"}


def implicit_conversions(STDERR, LINES):
  """(file, line, function, target text, source text) from conversion diagnostics in project files"""
  OUT = []
  MATCHES = list(DIAG.finditer(STDERR or ""))
  for n, M in enumerate(MATCHES):
    KEY = (relative(M[1]), int(M[2]))
    if KEY not in LINES or M[4] == "note":
      continue
    MSG = M[5]
    PAIR = None
    for R in CONVERSIONS:
      X = R.search(MSG)
      if X:
        PAIR = (X[2], X[1])
    X = ASSIGNED.search(MSG)
    if X:
      PAIR = (X[1], X[2])
    X = RETURNED.search(MSG)
    if X:
      PAIR = (X[2], X[1])
    if PASSING.search(MSG) and n + 1 < len(MATCHES) and MATCHES[n + 1][4] == "note":
      X = EXPECTED.search(MATCHES[n + 1][5])
      if X:
        PAIR = (X[1], X[2])
    if PAIR:
      OUT.append((KEY[0], KEY[1], LINES[KEY], PAIR[0], PAIR[1]))
  return OUT


def type_name(TEXT):
  """record name from a diagnostic type spelling such as 'struct Foo *' or 'const Bar*'"""
  if TEXT.count("*") != 1:
    return ""
  WORDS = [W for W in re.findall(r"[A-Za-z_]\w*", TEXT)
           if W not in ("const", "volatile", "struct", "union", "class", "restrict")]
  return WORDS[-1] if len(WORDS) == 1 else ""


def source_kind_text(TEXT):
  T = TEXT.replace(" ", "")
  if T in ("void*", "constvoid*"):
    return "void"
  if T.count("*") == 0:
    return "integer"
  BASE = T.rstrip("*").replace("const", "").replace("unsigned", "").replace("signed", "")
  if BASE in ("u8", "s8", "char") and T.count("*") == 1:
    return "bytes"
  return "record" if type_name(TEXT) else "other"


def provenance(S, CHAIN, VIEW, SPAN):
  """where an operand comes from: call:fn, member:View.path, name:word or ''"""
  V = S.values
  A, B = S.unwrap(*SPAN)
  for _ in range(4):
    if A in S.close and S.close[A] < B - 1 and S.cast(A, S.close[A] + 1):
      A, B = S.unwrap(S.close[A] + 1, B)
    elif V[A] in CASTS and V[A + 1:A + 2] == ["<"]:
      GT = template_end(S, A + 1)
      if GT is None or (GT + 1) not in S.close or S.close[GT + 1] != B - 1:
        break
      A, B = S.unwrap(GT + 2, B - 1)
    else:
      break
  if B - A >= 2 and V[A] == "&" and WORD.fullmatch(V[A + 1]) and (B - A == 2 or V[A + 2] == "["):
    return f"object:{V[A + 1]}"
  if B - A >= 3 and WORD.fullmatch(V[A]) and V[A + 1] == "(" and S.close.get(A + 1) == B - 1:
    for j in range(A + 2, B - 1):
      if V[j] == "sizeof" and V[j + 1:j + 2] == ["("] and (j + 1) in S.close:
        INNER = [X for X in V[j + 2:S.close[j + 1]] if WORD.fullmatch(X) and X not in ("struct", "union", "class", "const")]
        if len(INNER) == 1:
          return f"alloc:{INNER[0]}"
    return f"call:{V[A]}"
  if B - A >= 3 and V[B - 2] in (".", "->") and (B - 2) in CHAIN:
    ROOT, PATH = CHAIN[B - 2]
    if not isinstance(ROOT, tuple) and ROOT in VIEW:
      return f"member:{VIEW[ROOT][1]}.{'.'.join(PATH)}"
  if B - A == 1 and WORD.fullmatch(V[A]):
    return f"name:{V[A]}"
  return ""


def scan_unit(UNIT, TMP, CATALOG):
  TMP.mkdir(parents=True, exist_ok=True)
  IS_CPP = bool(CPP.search(Path(UNIT).read_text(errors="replace")))
  F, PP = preprocess(UNIT, True, IS_CPP, TMP)
  if PP.returncode:
    return {"unit": UNIT, "error": "host preprocess: " + first_error(PP.stderr)}
  S = Source(PP.stdout, UNIT)
  ACC = accesses(S)
  ROOTS = [i for i, A in ACC.items() if A["parent"] is None]
  PROBES = [("b", ACC[i]["base"], "", ACC[i]["op"]) for i in ROOTS]
  ROOT_PROBE = {i: n for n, i in enumerate(ROOTS)}
  CAST_PROBE = []
  for START, TYPE, SPAN in casts(S):
    if SPAN[1] - SPAN[0] == 1 and NUMBER.fullmatch(S.values[SPAN[0]]):
      continue
    CAST_PROBE.append((len(PROBES), START, TYPE, SPAN))
    PROBES.append(("s", SPAN, TYPE, ""))
  CALL_PROBE = []
  for i, NAME, ARGS in calls(S):
    for k, (A, B) in enumerate(ARGS):
      A2, B2 = S.unwrap(A, B)
      if A2 >= B2 or (B2 - A2 == 1 and (NUMBER.fullmatch(S.values[A2]) or S.values[A2][0] in "\"'")):
        continue
      if S.values[A2] == "{":
        continue
      CALL_PROBE.append((len(PROBES), i, NAME, k, (A, B)))
      PROBES.append(("a", (A, B), "", ""))
  SIZE_PROBE = []
  for i, SPAN, CALL in sizes(S):
    SIZE_PROBE.append((len(PROBES), i, SPAN, CALL))
    PROBES.append(("z", (i, S.close[i + 1] + 1), S.fragment(SPAN), ""))
  EXTRA = ["-femit-class-debug-always"] if IS_CPP else ["-Wc++-compat"]
  OMIT = set()
  HOST_TEXT = STDERR = None
  for _ in range(5):
    HOST_TEXT, STDERR = compile_dwarf(F, instrument(S, PROBES, OMIT), TMP / "host.o", EXTRA)
    if HOST_TEXT is not None:
      break
    BAD = error_lines(STDERR)
    NEW = {n for n, (_, (A, B), _, _) in enumerate(PROBES)
           if any((S.tokens[k].file, S.tokens[k].line) in BAD for k in range(A, B))} - OMIT
    if not NEW:
      NEW = {n for n, P in enumerate(PROBES) if P[0] == "a"} - OMIT or set(range(len(PROBES))) - OMIT
      if not NEW:
        break
    OMIT |= NEW
  if HOST_TEXT is None:
    return {"unit": UNIT, "error": "host compile: " + first_error(STDERR)}
  HOST = Types(HOST_TEXT, MSVC=True)
  NF, NPP = preprocess(UNIT, False, IS_CPP, TMP)
  NATIVE, NATIVE_ERROR = None, ""
  if NPP.returncode == 0:
    NTEXT, NERR = compile_dwarf(NF, NPP.stdout, TMP / "native.o", ["-w"] + (["-femit-class-debug-always"] if IS_CPP else []))
    if NTEXT is not None:
      NATIVE = Types(NTEXT)
    else:
      NATIVE_ERROR = first_error(NERR)
  else:
    NATIVE_ERROR = first_error(NPP.stderr)
  DEFS, ALIAS = record_definitions(S)
  LINES = {}
  for k, TOK in enumerate(S.tokens):
    if S.functions[k]:
      LINES.setdefault((TOK.file, TOK.line), S.functions[k])
  RESULT = collect(UNIT, S, ACC, ROOT_PROBE, CAST_PROBE, CALL_PROBE, HOST, NATIVE, DEFS, LINES, STDERR, OMIT, CATALOG,
                   SIZE_PROBE, ALIAS)
  RESULT["native_error"] = NATIVE_ERROR
  RESULT["omitted"] = len(OMIT)
  shutil.rmtree(TMP, ignore_errors=True)
  return RESULT


def trees(HOST, NATIVE, NAME, HREC):
  """(native tree, x64 tree) of a record, the native one found by name and member names"""
  if HREC is None or NATIVE is None:
    return None
  NREC = NATIVE.by_name(NAME, HOST.members(HREC)) or NATIVE.by_name(NAME)
  if NREC is None:
    return None
  return NATIVE.tree(NREC), HOST.tree(HREC)


def shape_of(T, REF, DEPTH=0):
  """what a declared type is, for comparing two declarations of one object: (kind, name, size, count, holds pointers)"""
  if REF is None:
    return ("void", "", None, None, False)
  P = T.dw.strip(REF)
  TAG = T.dw.tag(P)
  SIZE = T.dw.size(P) if P is not None else None
  if TAG in POINTERS:
    return ("ptr", "", SIZE, None, True)
  if TAG in RECORDS:
    TREE = T.tree(P)
    return ("rec", T.name(P) or T.dw.name(P), TREE[1], None, has_pointer(TREE))
  if TAG == "array_type" and DEPTH < 4:
    ELEM = shape_of(T, T.dw.ref(P), DEPTH + 1)
    COUNT = 1
    for N in T.dw.shape(P):
      COUNT = COUNT * N if N is not None and COUNT is not None else None
    return ("arr", ELEM, ELEM[2] * COUNT if ELEM[2] and COUNT else None, COUNT, ELEM[4])
  return ("sc", "", SIZE, None, False)


def globals_of(HOST, NATIVE):
  """every object with external linkage a unit declares or defines: name -> (defined, x64 shape, native shape)"""
  def walk(T):
    OUT = {}
    if T is None:
      return OUT
    for REF, NODE in T.dw.nodes.items():
      if NODE.tag != "variable" or NODE.parent is None or T.dw.tag(NODE.parent) != "compile_unit":
        continue
      SPEC = T.dw.ref(REF, "specification")
      NAME = T.dw.name(REF) or T.dw.name(SPEC)
      if not NAME or NAME.startswith(PREFIX):
        continue
      if "external" not in NODE.attrs and "external" not in T.dw.attrs(SPEC):
        continue
      TYPE = T.dw.ref(REF) if "type" in NODE.attrs else T.dw.ref(SPEC)
      OUT[NAME] = ("location" in NODE.attrs, shape_of(T, TYPE))
    return OUT
  H, N = walk(HOST), walk(NATIVE)
  return {K: (V[0], V[1], N[K][1] if K in N else None) for K, V in H.items()}


def show_shape(SH):
  if SH is None:
    return "?"
  if SH[0] == "rec":
    return f"{SH[1] or 'record'} ({SH[2]} bytes)"
  if SH[0] == "arr":
    return f"{show_shape(SH[1])}[{'' if SH[3] is None else SH[3]}]"
  return {"ptr": "pointer", "sc": "scalar", "void": "void"}[SH[0]] + (f" ({SH[2]} bytes)" if SH[2] else "")


def same_shape(A, B):
  """two declarations of one object agree: the same size where both have one, and pointers on both sides or on neither
  (a record read as a record, bytes read as bytes, but not a table of pointers read as integers or as a smaller record)"""
  if A is None or B is None:
    return True
  # a record the unit never defines (forward declared) says nothing about the object
  if (A[0] == "rec" and not A[2]) or (B[0] == "rec" and not B[2]):
    return True
  if A[2] and B[2] and A[2] != B[2]:
    return False
  return A[4] == B[4]


def object_rows(RESULTS):
  """an object declared with a type that its definition (or another declaration) does not have, as the host sees it:
  the unit reads the object as a record it is not (a private record that mimics it, another record, pointers read as
  integers). (unit, name, declared, defined)"""
  DECLS = defaultdict(list)
  for R in RESULTS:
    for NAME, (DEFINED, HOST, NATIVE) in R.get("objects", {}).items():
      DECLS[NAME].append((R["unit"], DEFINED, HOST, NATIVE))
  ROWS = []
  for NAME, LIST in sorted(DECLS.items()):
    DEFS = [D for D in LIST if D[1]]
    if len(DEFS) > 1 or not DEFS:
      continue
    UNIT_D, _, HOST_D, NATIVE_D = DEFS[0]
    for UNIT, DEFINED, HOST, NATIVE in LIST:
      if DEFINED:
        continue
      if not same_shape(HOST, HOST_D) or not same_shape(NATIVE, NATIVE_D):
        ROWS.append((UNIT, NAME, HOST, HOST_D, UNIT_D))
  return ROWS


def collect(UNIT, S, ACC, ROOT_PROBE, CAST_PROBE, CALL_PROBE, HOST, NATIVE, DEFS, LINES, STDERR, OMIT, CATALOG,
            SIZE_PROBE=(), ALIAS=None):
  def key(NAME):
    # a record with no definition in the project files is only known to this unit
    return (NAME, DEFS.get(NAME) or f"{UNIT}?")

  def remember(NAME, REC):
    K = key(NAME)
    if K not in CATALOG:
      T = trees(HOST, NATIVE, NAME, REC) if REC is not None else None
      # an alias is as much a view as the record it names
      BASE = NAME
      while ALIAS and BASE in ALIAS and ALIAS[BASE] != BASE:
        BASE = ALIAS[BASE]
      CATALOG.setdefault(K, {"trees": T, "like": view_like(BASE, DEFS.get(BASE) or K[1], T), "host_only": T is None and REC is not None
                             and NATIVE is not None and NAME not in NATIVE.dw.named_types,
                             "polymorphic": REC is not None and HOST.polymorphic(REC)})
    return K

  CHAIN = {}
  for i in sorted(ACC):
    A = ACC[i]
    if A["parent"] is None:
      CHAIN[i] = (i, (A["field"],))
      continue
    ROOT, PATH = CHAIN.get(A["parent"], (None, ()))
    if ROOT is None:
      continue
    PATH = PATH + (("[]",) if A["sub"] else ())
    CHAIN[i] = (ROOT, PATH + (A["field"],)) if A["op"] == "." else (("via", ROOT, PATH), (A["field"],))
  VIEW = {}
  VALUE = set()
  for i, n in ROOT_PROBE.items():
    if ACC[i]["op"] == ".":
      BA, BB = S.unwrap(*ACC[i]["base"])
      if BB - BA == 1 or (WORD.fullmatch(S.values[BA]) and S.values[BA + 1] == "(" and S.close.get(BA + 1) == BB - 1):
        VALUE.add(i)
    REF = HOST.probes.get(("b", n)) if n not in OMIT else None
    if REF is None:
      continue
    if ACC[i]["op"] == "->":
      REC, NAME = HOST.target(REF)
    else:
      REC = HOST.record(REF)
      NAME = HOST.name(REF) if REC is not None else ""
    if REC is not None and NAME:
      VIEW[i] = (REC, NAME)

  def via_view(VKEY):
    _, ROOT, PATH = VKEY
    BASE = via_view(ROOT)[0] if isinstance(ROOT, tuple) else VIEW.get(ROOT)
    if not BASE:
      return None, None
    FOUND = resolve(HOST.tree(BASE[0]), PATH)
    if not FOUND or FOUND[1][0] != "ptr" or not FOUND[1][2]:
      return None, None
    REC = HOST.by_name(FOUND[1][2])
    return ((REC, FOUND[1][2]) if REC is not None else None), BASE

  VIEWS = {}
  SOURCES = []
  COPIES = []
  for i, (ROOT, PATH) in CHAIN.items():
    FUNC = S.functions[i]
    if isinstance(ROOT, tuple):
      V, BASE = via_view(ROOT)
      if V:
        SOURCES.append((remember(V[1], V[0]), FUNC, "via", "member", remember(BASE[1], BASE[0]),
                        ".".join(ROOT[2]), 0))
    else:
      V = VIEW.get(ROOT)
      if ROOT in VALUE:
        continue
    if not V:
      continue
    K = remember(V[1], V[0])
    ENTRY = VIEWS.setdefault(K, {"reads": defaultdict(set), "files": defaultdict(set)})
    ENTRY["reads"][FUNC].add(PATH)
    ENTRY["files"][FUNC].add(S.tokens[i].file)

  def operand(REF, SPAN):
    KIND = HOST.kind(REF) if REF is not None else "other"
    ORIGIN = provenance(S, CHAIN, VIEW, SPAN) if SPAN else ""
    if KIND == "record":
      REC, SNAME = HOST.target(REF)
      return KIND, remember(SNAME, REC), ORIGIN if ORIGIN.startswith(("object:", "alloc:")) else ""
    return KIND, None, ORIGIN

  for n, START, TYPE, SPAN in CAST_PROBE:
    if n in OMIT:
      continue
    SRC, DST = HOST.probes.get(("s", n)), HOST.probes.get(("d", n))
    if DST is None:
      continue
    REC, NAME = HOST.target(DST)
    if REC is None or not NAME:
      continue
    K = remember(NAME, REC)
    KIND, SKEY, ORIGIN = operand(SRC, SPAN)
    if SKEY == K:
      continue
    SOURCES.append((K, S.functions[START], "cast", KIND, SKEY, ORIGIN, S.tokens[START].line))
    if START and S.values[START - 1] == "*" and (START < 2 or not (WORD.fullmatch(S.values[START - 2]) or S.values[START - 2] in (")", "]"))):
      COPIES.append((K, S.functions[START], S.tokens[START].file, "copied whole through *(T *)"))
  for FILE, LINE, FUNC, TARGET, SOURCE in implicit_conversions(STDERR, LINES):
    NAME = type_name(TARGET)
    REC = HOST.by_name(NAME) if NAME else None
    if REC is None:
      continue
    KIND = source_kind_text(SOURCE)
    SKEY = None
    if KIND == "record":
      SNAME = type_name(SOURCE)
      SKEY = remember(SNAME, HOST.by_name(SNAME))
    ORIGIN = ""
    for k, TOK in enumerate(S.tokens):
      if TOK.file == FILE and TOK.line == LINE and S.values[k] in ("=", "return") and k + 2 < len(S.values) \
          and WORD.fullmatch(S.values[k + 1]) and S.values[k + 2] == "(" and (k + 2) in S.close:
        ORIGIN = provenance(S, CHAIN, VIEW, (k + 1, S.close[k + 2] + 1))
        break
    SOURCES.append((remember(NAME, REC), FUNC, "implicit", KIND, SKEY, ORIGIN, LINE))
  CALLS = []
  for n, i, NAME, k, SPAN in CALL_PROBE:
    REF = HOST.probes.get(("a", n)) if n not in OMIT else None
    if REF is None:
      continue
    KIND, SKEY, ORIGIN = operand(REF, SPAN)
    if KIND in ("integer", "other", "scalar pointer", "pointer") and not ORIGIN:
      continue
    CALLS.append((NAME, k, S.functions[i], KIND, SKEY, ORIGIN, S.tokens[i].line))
  PARAMS, PROVIDERS = {}, {}
  for REF, NODE in HOST.dw.nodes.items():
    if NODE.tag != "subprogram" or "low_pc" not in NODE.attrs:
      continue
    SPEC = HOST.dw.ref(REF, "specification")
    FNAME = HOST.dw.name(REF) or HOST.dw.name(SPEC)
    if not FNAME:
      continue
    EXTERNAL = "external" in NODE.attrs or "external" in HOST.dw.attrs(SPEC)
    METHOD = SPEC is not None and HOST.dw.tag(HOST.dw.nodes[SPEC].parent) in RECORDS if SPEC in HOST.dw.nodes else False
    RTYPE = HOST.dw.ref(REF) if "type" in NODE.attrs else HOST.dw.ref(SPEC)
    if RTYPE is not None and not METHOD:
      REC, RNAME = HOST.target(RTYPE)
      if REC is not None and RNAME:
        PROVIDERS[(FNAME, UNIT)] = remember(RNAME, REC)
    PLIST = []
    for C in NODE.children:
      if HOST.dw.tag(C) != "formal_parameter" or HOST.dw.attrs(C).get("artificial"):
        continue
      PREC, PNAME = HOST.target(HOST.dw.ref(C))
      PLIST.append((HOST.dw.name(C), remember(PNAME, PREC) if PREC is not None and PNAME else None))
    if not METHOD:
      PARAMS[(FNAME, UNIT)] = (EXTERNAL, PLIST)
  BASED = based(UNIT, S, ACC, CHAIN, VIEW, CALL_PROBE, PARAMS, HOST, NATIVE, remember)
  WHOLE = list(COPIES)
  for n, i, SPAN, CALL in SIZE_PROBE:
    REF = HOST.probes.get(("z", n)) if n not in OMIT else None
    REC = HOST.record(REF) if REF is not None else None
    if REC is None:
      continue
    if not CALL or CALL in CONTROL or CALL.startswith(("port_", "PORT_")):
      continue
    WHOLE.append((remember(HOST.name(REF), REC), S.functions[i], S.tokens[i].file, f"sizeof in {CALL}"))
  for REF, NODE in HOST.dw.nodes.items():
    if NODE.tag != "subprogram" or "low_pc" not in NODE.attrs:
      continue
    FNAME = HOST.dw.name(REF) or HOST.dw.name(HOST.dw.ref(REF, "specification"))
    for C in NODE.children:
      if HOST.dw.tag(C) != "formal_parameter":
        continue
      PT = HOST.dw.ref(C)
      REC = HOST.record(PT)
      if REC is not None and HOST.dw.tag(HOST.dw.strip(PT)) in RECORDS and FNAME and has_pointer(HOST.tree(REC)):
        FILE = next((S.tokens[k].file for k, F in enumerate(S.functions) if F == FNAME), UNIT)
        WHOLE.append((remember(HOST.name(PT), REC), FNAME, FILE, f"parameter {HOST.dw.name(C)} by value"))
  GLOBALS = {}
  for REF, NODE in HOST.dw.nodes.items():
    if NODE.tag != "variable" or NODE.parent is None or HOST.dw.tag(NODE.parent) != "compile_unit":
      continue
    VT = HOST.dw.strip(HOST.dw.ref(REF))
    while HOST.dw.tag(VT) == "array_type":
      VT = HOST.dw.strip(HOST.dw.ref(VT))
    if HOST.dw.tag(VT) in RECORDS:
      GNAME = HOST.dw.name(REF) or HOST.dw.name(HOST.dw.ref(REF, "specification"))
      VNAME = HOST.name(HOST.dw.ref(REF))
      while VNAME == "" and VT is not None:
        break
      K = remember(HOST.name(VT) or VNAME, VT)
      if GNAME:
        GLOBALS.setdefault(K, GNAME)
  REFS = defaultdict(set)
  VAL = S.values
  DATA = ""
  DATA_PARENT = None
  for k, TOK in enumerate(VAL):
    if not S.functions[k]:
      # file scope (also inside extern "C" blocks): an initializer belongs to the object it defines, so a table is
      # reached only through its name
      if TOK == "=" and not DATA and k and VAL[k - 1] != "operator" and (S.parent.get(k) is None or VAL[S.parent[k]] == "{"):
        j = k - 1
        while j >= 0 and VAL[j] == "]":
          j = S.open.get(j, j) - 1
        DATA = VAL[j] if j >= 0 and WORD.fullmatch(VAL[j]) else ""
        DATA_PARENT = S.parent.get(k)
        continue
      # a declaration ends at ; or , on its own level (enumerators, several declarators) or where its scope closes
      if (TOK in (";", ",") and S.parent.get(k) == DATA_PARENT) or (DATA_PARENT is not None and k == S.close.get(DATA_PARENT)):
        DATA = ""
        DATA_PARENT = None
        continue
      if DATA and WORD.fullmatch(TOK) and TOK not in CONTROL:
        REFS[DATA].add(TOK)
      continue
    if WORD.fullmatch(TOK) and TOK not in CONTROL:
      # a local prototype (a type name before NAME ( ...) names a function without using it
      PREV = VAL[k - 1] if k else ";"
      if VAL[k + 1:k + 2] == ["("] and ((WORD.fullmatch(PREV) and PREV not in STATEMENT and PREV not in CONTROL)
                                         or (PREV == "*" and k > 1 and WORD.fullmatch(VAL[k - 2]) and VAL[k - 2] not in CONTROL)):
        continue
      REFS[S.functions[k]].add(TOK)
  VIEWS_OUT = {K: {"reads": {F: sorted(P) for F, P in E["reads"].items()},
                   "files": {F: sorted(X) for F, X in E["files"].items()}} for K, E in VIEWS.items()}
  return {"unit": UNIT, "error": "", "objects": globals_of(HOST, NATIVE), "views": VIEWS_OUT, "sources": SOURCES, "calls": CALLS,
          "params": PARAMS, "providers": PROVIDERS, "handlers": handlers(S), "globals": GLOBALS, "whole": WHOLE, "based": BASED,
          "refs": {F: sorted(N) for F, N in REFS.items()}}


def object_trees(HOST, NATIVE, NAMES=None):
  """name -> (defined here, native tree, x64 tree) of a unit's file scope variables"""
  def walk(T):
    OUT = {}
    if T is None:
      return OUT
    for REF, NODE in T.dw.nodes.items():
      if NODE.tag != "variable" or NODE.parent is None or T.dw.tag(NODE.parent) not in ("compile_unit", "namespace"):
        continue
      SPEC = T.dw.ref(REF, "specification")
      NAME = T.dw.name(REF) or T.dw.name(SPEC)
      if not NAME or NAME.startswith(PREFIX) or (NAMES is not None and NAME not in NAMES):
        continue
      TYPE = T.dw.ref(REF) if "type" in NODE.attrs else T.dw.ref(SPEC)
      DEFINED = "location" in NODE.attrs
      if TYPE is not None and (NAME not in OUT or DEFINED):
        OUT[NAME] = (DEFINED, T.tree(TYPE), "external" in NODE.attrs or "external" in T.dw.attrs(SPEC))
    return OUT
  H, N = walk(HOST), walk(NATIVE)
  return {K: (V[0], N[K][1] if K in N else None, V[1], V[2]) for K, V in H.items()}


def based(UNIT, S, ACC, CHAIN, VIEW, CALL_PROBE, PARAMS, HOST, NATIVE, remember):
  """the globals behind the pointer of every member read, call argument and return value (base_scan.py)"""
  NAMES = {}
  for (FNAME, _), (_, PLIST) in PARAMS.items():
    NAMES[FNAME] = [N for N, _ in PLIST]
  GLOBALS = {HOST.dw.name(REF) or HOST.dw.name(HOST.dw.ref(REF, "specification")) for REF, NODE in HOST.dw.nodes.items()
             if NODE.tag == "variable" and NODE.parent is not None and HOST.dw.tag(NODE.parent) in ("compile_unit", "namespace")}
  TYPES = {}
  for REF, NODE in HOST.dw.nodes.items():
    if NODE.tag in ("variable", "formal_parameter") and "type" in NODE.attrs:
      UP = NODE.parent
      while UP is not None and HOST.dw.tag(UP) == "lexical_block":
        UP = HOST.dw.nodes[UP].parent
      if UP is not None and HOST.dw.tag(UP) == "subprogram":
        FNAME = HOST.dw.name(UP) or HOST.dw.name(HOST.dw.ref(UP, "specification"))
        REC, NAME = HOST.target(HOST.dw.ref(REF))
        if REC is not None and NAME:
          TYPES[(FNAME, HOST.dw.name(REF))] = NAME
          remember(NAME, REC)
  # an overloaded name says nothing about which body a call reaches
  BODIES = defaultdict(int)
  for REF, NODE in HOST.dw.nodes.items():
    if NODE.tag == "subprogram" and "low_pc" in NODE.attrs:
      BODIES[HOST.dw.name(REF) or HOST.dw.name(HOST.dw.ref(REF, "specification"))] += 1
  for FNAME, N in BODIES.items():
    if N > 1:
      NAMES.pop(FNAME, None)

  def field(i):
    if i not in CHAIN:
      return ""
    ROOT, PATH = CHAIN[i]
    if isinstance(ROOT, tuple) or ROOT not in VIEW:
      return ""
    return VIEW[ROOT][1] + "." + ".".join(X for X in PATH if X != "[]")

  B = base_scan.Bases(S, UNIT, GLOBALS, NAMES, TYPES, field)
  B.index()
  READS, SEEN = [], {}
  for i, (ROOT, PATH) in CHAIN.items():
    if isinstance(ROOT, tuple) or ROOT not in VIEW:
      continue
    if ROOT not in SEEN:
      SPAN = ACC[ROOT]["base"]
      SEEN[ROOT] = [X[:4] for X in (B.find(*SPAN) if ACC[ROOT]["op"] == "->" else B.place(*SPAN, 0))]
    REC, NAME = VIEW[ROOT]
    for X in SEEN[ROOT]:
      READS.append((remember(NAME, REC), S.functions[i], S.tokens[i].file, S.tokens[i].line, PATH, X))
  ARGS = []
  for n, i, NAME, k, SPAN in CALL_PROBE:
    for X in B.find(*SPAN):
      ARGS.append((NAME, k, S.functions[i], X[:4]))
  # memset, memcpy and the like with a size that can be read: the bytes it covers from each pointer argument
  SPANS = []
  for i, NAME, CARGS in calls(S):
    if NAME not in COPIERS or len(CARGS) < 2:
      continue
    A, B_ = S.unwrap(*CARGS[-1])
    BYTES, TYPE = None, ""
    if B_ - A == 1 and NUMBER.fullmatch(S.values[A]):
      BYTES = int(S.values[A].rstrip("uUlL"), 0)
    elif S.values[A] == "sizeof" and S.values[A + 1:A + 2] == ["("] and S.close.get(A + 1) == B_ - 1:
      TYPE = " ".join(X for X in S.values[A + 2:B_ - 1] if X not in ("struct", "const"))
      REC = HOST.by_name(TYPE)
      BYTES = HOST.tree(REC)[1] if REC is not None else None
    if not BYTES:
      continue
    for SPAN in CARGS[:2]:
      for X in B.find(*SPAN):
        SPANS.append((S.functions[i], S.tokens[i].file, NAME, BYTES, TYPE, X[:4]))
  RETURNS = [(F, X[:4]) for F, SPANS in list(B.returned.items()) for SPAN in SPANS for X in B.find(*SPAN)]
  STORES = [(KEY, X[:4]) for KEY, *SPAN in B.stored for X in B.find(*SPAN)]
  USED = {X[1] for *_, X in READS + ARGS + RETURNS + STORES + SPANS if X[0] == "object"}
  return {"reads": READS, "args": ARGS, "returns": RETURNS, "spans": SPANS, "stores": STORES, "objects": object_trees(HOST, NATIVE, USED)}


def data_objects(UNIT, TMP):
  """the objects a generated data file or a host source defines"""
  TMP.mkdir(parents=True, exist_ok=True)
  IS_CPP = UNIT.endswith(".cpp") or bool(CPP.search(Path(UNIT).read_text(errors="replace")))
  OUT = []
  for HOSTED in (True, False):
    F, PP = preprocess(UNIT, HOSTED, IS_CPP, TMP)
    TEXT = None
    if PP.returncode == 0:
      TEXT, _ = compile_dwarf(F, PP.stdout, TMP / "data.o", ["-w"])
    OUT.append(Types(TEXT, MSVC=HOSTED) if TEXT is not None else None)
  shutil.rmtree(TMP, ignore_errors=True)
  if OUT[0] is None:
    return UNIT, None
  return UNIT, {K: X for K, X in object_trees(*OUT).items() if X[0]}


def native_sizes():
  return {M[1]: int(M[2], 16) for M in re.finditer(r"^(\S+) = \.\w+:0x[0-9A-F]+; // type:object size:0x([0-9A-F]+)",
          Path("config/GFEP01/symbols.txt").read_text(), re.M)}


def base_rows(RESULTS, CATALOG, DATA, JOIN, REACHED):
  """member reads through a view whose pointer starts at a global, laid over that object: (row list, counts)"""
  NATIVE = native_sizes()
  DEFINED, DECLARED = {}, defaultdict(list)
  for UNIT, OBJECTS in DATA:
    for NAME, X in (OBJECTS or {}).items():
      DEFINED.setdefault((NAME, ""), (X[1], X[2]))
  for R in RESULTS:
    for NAME, (DEF, NT, HT, EXTERNAL) in R.get("based", {}).get("objects", {}).items():
      if DEF:
        DEFINED[(NAME, "" if EXTERNAL else R["unit"])] = (NT, HT)
      else:
        DECLARED[NAME].append((NT, HT))
  ARGS, RETURNS, STORES = defaultdict(list), defaultdict(list), defaultdict(list)
  for R in RESULTS:
    for NAME, k, FUNC, X in R.get("based", {}).get("args", ()):
      # a free takes the address of a global only behind a flag that is never set for one
      if NAME in FREES:
        continue
      DU = JOIN.bind(NAME, R["unit"])
      if DU is not None:
        ARGS[(NAME, DU, k)].append((R["unit"], FUNC, X))
    for FUNC, X in R.get("based", {}).get("returns", ()):
      RETURNS[(FUNC, R["unit"])].append(X)
    for KEY, X in R.get("based", {}).get("stores", ()):
      STORES[KEY].append((R["unit"], X))
  ALL_SIZES = defaultdict(dict)
  for K, C in CATALOG.items():
    if C.get("trees"):
      ALL_SIZES[K[0]][K[1]] = (C["trees"][0][1], C["trees"][1][1])

  def SIZES(NAME, UNIT):
    HAVE = ALL_SIZES.get(NAME, {})
    if UNIT in HAVE:
      return HAVE[UNIT]
    return next(iter(HAVE.values())) if len(set(HAVE.values())) == 1 else None

  MEMO = {}

  def roots(UNIT, X, DEPTH=0):
    """(unit, object, steps) a symbolic base reaches through callers and return values"""
    KIND, NAME, INDEX, STEPS = X
    if KIND == "object":
      return {(UNIT, NAME, STEPS)}
    if DEPTH > 5:
      return set()
    KEY = ("" if KIND == "slot" else UNIT, KIND, NAME, INDEX)
    if KEY not in MEMO:
      MEMO[KEY] = set()
      OUT = set()
      if KIND == "param":
        for CU, CF, Y in ARGS.get((NAME, UNIT, INDEX), ()):
          OUT |= roots(CU, Y, DEPTH + 1)
      elif KIND == "slot":
        for SU, Y in STORES.get(NAME, ()):
          OUT |= roots(SU, Y, DEPTH + 1)
      elif NAME not in REGISTRY:
        DU = JOIN.bind(NAME, UNIT)
        for Y in RETURNS.get((NAME, DU), ()):
          OUT |= roots(DU, Y, DEPTH + 1)
      MEMO[KEY] = OUT
    return {(U, N, S + STEPS) for U, N, S in MEMO[KEY]}

  def definition(UNIT, NAME):
    X = DEFINED.get((NAME, UNIT)) or DEFINED.get((NAME, ""))
    if X:
      NT, HT = X
      # a definition only the host compiles takes the layout the original's side declares, when that covers the object
      if NT is None or (NATIVE.get(NAME) and NT[1] != NATIVE[NAME]):
        FIT = [D[0] for D in DECLARED.get(NAME, ()) if D[0] is not None and D[0][1] == NATIVE.get(NAME)]
        NT = FIT[0] if FIT else NT if NATIVE.get(NAME) is None else None
      return NT, HT, NATIVE.get(NAME) or (NT[1] if NT else None)
    return None

  FOUND, COUNTS = defaultdict(lambda: [set(), set(), set()]), defaultdict(int)
  for R in RESULTS:
    UNIT = R["unit"]
    for K, FUNC, FILE, LINE, PATH, X in R.get("based", {}).get("reads", ()):
      NODE = (UNIT, FUNC) if (FUNC, UNIT) in R.get("params", {}) and not R["params"][(FUNC, UNIT)][0] else FUNC
      if REACHED is not None and NODE not in REACHED:
        continue
      T = CATALOG.get(K, {}).get("trees")
      if T is None:
        COUNTS["host-only view"] += 1
        continue
      PN, PH = resolve(T[0], PATH), resolve(T[1], PATH)
      if PH is None:
        continue
      for U, NAME, STEPS in roots(UNIT, X):
        DEF = definition(U, NAME)
        if DEF is None:
          COUNTS["object without a definition"] += 1
          FOUND[("undefined", NAME)][0].add(FUNC)
          continue
        if DEF[1][1] is None or T[1][1] is None:
          continue
        AT = base_scan.walk(DEF[0] or DEF[1], DEF[1], STEPS, SIZES)
        if AT == "loaded":
          continue
        if AT is None:
          COUNTS["steps not followed"] += 1
          continue
        BAD = base_scan.judge(PN if DEF[0] is not None else None, PH, AT[:2], DEF, (T[0][1], T[1][1]), AT[2])
        COUNTS["wrong" if BAD else "right"] += 1
        E = FOUND[(FILE, FUNC, K[0], NAME)]
        E[0].add(".".join(PATH))
        if BAD:
          E[1].add(f"{'.'.join(PATH)} {BAD}")
        else:
          E[2].add(".".join(PATH))
    for FUNC, FILE, CALL, BYTES, TYPE, X in R.get("based", {}).get("spans", ()):
      NODE = (UNIT, FUNC) if (FUNC, UNIT) in R.get("params", {}) and not R["params"][(FUNC, UNIT)][0] else FUNC
      if REACHED is not None and NODE not in REACHED:
        continue
      for U, NAME, STEPS in roots(UNIT, X):
        DEF = definition(U, NAME)
        if DEF is None or DEF[1][1] is None:
          continue
        AT = base_scan.walk(DEF[0] or DEF[1], DEF[1], STEPS, SIZES)
        if AT is None or AT == "loaded" or AT[2]:
          continue
        E = FOUND[(FILE, FUNC, f"{CALL} {TYPE or hex(BYTES)}", NAME)]
        E[0].add(f"{BYTES:#x} bytes")
        if AT[1] + BYTES > DEF[1][1]:
          E[1].add(f"{CALL} covers x64 {AT[1]:#x} to {AT[1] + BYTES:#x}, the object has {DEF[1][1]:#x} bytes")
        elif not TYPE and DEF[2] and AT[0] == 0 and BYTES == DEF[2] and DEF[1][1] != BYTES:
          E[1].add(f"{CALL} covers the native {BYTES:#x} bytes, the object has {DEF[1][1]:#x} on x64")
        else:
          E[2].add(f"{BYTES:#x} bytes")
        COUNTS["sizes"] += 1
  return FOUND, COUNTS


# --- verdicts --------------------------------------------------------------------------------------------

def read_layout(T, PATH):
  N, H = resolve(T[0], PATH), resolve(T[1], PATH)
  if N is None or H is None:
    return None
  return N[0], N[1], H[0], H[1]


def compare(T, READS, ST, SNAME, SHARED_PAIR):
  """check each read of a view against a source record: (wrong list, right count, unknown list)"""
  WRONG, RIGHT, UNKNOWN = [], 0, []
  for PATH in READS:
    L = read_layout(T, PATH)
    if L is None:
      continue
    NOFF, NNODE, HOFF, HNODE = L
    if NNODE[1] is None:
      continue
    # a member that is itself a record or array is checked where it starts, its own members are reads of their own
    WHOLE = NNODE[0] in ("rec", "arr")
    STATUS, MOFF, MPATH, MN, MH, MSTART = map_tree(ST[0], ST[1], NOFF, None if WHOLE else NNODE[1])
    WHERE = f"{SNAME}.{'.'.join(MPATH) or '<start>'}"
    if WHOLE and STATUS in ("ok", "storage", "pointer") and MOFF == HOFF:
      RIGHT += 1
      continue
    TEXT = ".".join(PATH)
    if STATUS == "pointer":
      WRONG.append(f"{TEXT} (native {NOFF:#x}) reads part of the pointer {WHERE}")
    elif STATUS == "ok":
      if MOFF != HOFF:
        WRONG.append(f"{TEXT} reads x64 {HOFF:#x}, {WHERE} is at {MOFF:#x}")
      elif pointerish(MN) != pointerish(NNODE) and (MH[1] or 0) != (HNODE[1] or 0):
        WRONG.append(f"{TEXT} reads {HNODE[1]} bytes, {WHERE} is {MH[1]} bytes on x64")
      else:
        RIGHT += 1
    elif STATUS == "storage":
      INSIDE = MSTART <= HOFF and HOFF + (HNODE[1] or 1) <= MSTART + (MH[1] or 0)
      if MOFF == HOFF or (SHARED_PAIR and INSIDE):
        RIGHT += 1
      elif INSIDE:
        UNKNOWN.append(f"{TEXT} lands in the byte array {WHERE}")
      else:
        WRONG.append(f"{TEXT} reads x64 {HOFF:#x}, outside {WHERE} at {MSTART:#x}")
    else:
      UNKNOWN.append(f"{TEXT} lands outside {SNAME}'s members")
  return WRONG, RIGHT, UNKNOWN


class Join:
  """tree-wide sources of each view: conversions, call arguments, script handler processes, other readers"""

  def __init__(SELF, RESULTS, CATALOG):
    SELF.catalog = CATALOG
    SELF.sources = defaultdict(set)
    SELF.providers = {}
    SELF.defs = defaultdict(list)
    SELF.calls = defaultdict(list)
    SELF.by_name = defaultdict(set)
    for K in CATALOG:
      SELF.by_name[K[0]].add(K)
    HANDLER_NAMES = []
    RAW_CALLS = []
    for R in RESULTS:
      SELF.providers.update(R.get("providers", {}))
      for (FNAME, UNIT), (EXTERNAL, PLIST) in R.get("params", {}).items():
        SELF.defs[FNAME].append((UNIT, EXTERNAL, PLIST))
      HANDLER_NAMES += [(H, R["unit"]) for H in R.get("handlers", ())]
      for X in R.get("sources", ()):
        SELF.sources[X[0]].add((R["unit"],) + X[1:])
      RAW_CALLS += [(R["unit"],) + X for X in R.get("calls", ())]
    for CU, FNAME, k, CFUNC, KIND, SKEY, ORIGIN, LINE in RAW_CALLS:
      DU = SELF.bind(FNAME, CU)
      if DU is not None:
        SELF.calls[(FNAME, DU)].append((CU, k, CFUNC, KIND, SKEY, ORIGIN, LINE))
    SELF.handlers = {(H, SELF.bind(H, U)) for H, U in HANDLER_NAMES}
    SELF.process = next(iter(SELF.by_name.get("Proc802B0BB8", ())), None)
    GLOBAL_TYPES = set()
    for R in RESULTS:
      GLOBAL_TYPES |= set(R.get("globals", {}))
    # an address named record that starts with padding and types no global copies part of another record
    for K, C in CATALOG.items():
      if not C["like"] and C["trees"] and prefix_padded(C["trees"][1]) and K not in GLOBAL_TYPES:
        C["like"] = True
    SELF.param_index = defaultdict(list)
    for FNAME, DEFS in SELF.defs.items():
      for UNIT, EXTERNAL, PLIST in DEFS:
        for INDEX, (PNAME, PKEY) in enumerate(PLIST):
          if PKEY is not None:
            SELF.param_index[PKEY].append((FNAME, UNIT, INDEX))
    # other readers: canonical records each untyped origin is converted to somewhere in the tree
    SELF.origin_targets = defaultdict(set)
    for K, ROWS in SELF.sources.items():
      if not CATALOG.get(K, {}).get("trees"):
        continue
      for SU, FUNC, FORM, KIND, SKEY, ORIGIN, LINE in ROWS:
        if KIND != "record" and ORIGIN and not ORIGIN.startswith("name:"):
          SELF.origin_targets[SELF.norm(SU, ORIGIN)].add(K)
    SELF.cache = {}
    SELF.record_cache = {}

  def bind(SELF, FNAME, CU):
    """unit whose definition a call in unit CU reaches"""
    DEFS = SELF.defs.get(FNAME, ())
    for UNIT, EXTERNAL, PLIST in DEFS:
      if UNIT == CU:
        return UNIT
    OUTSIDE = [D for D in DEFS if D[1]]
    if len({tuple(K for _, K in D[2]) for D in OUTSIDE}) == 1:
      return OUTSIDE[0][0]
    return None

  def norm(SELF, UNIT, ORIGIN):
    if ORIGIN.startswith("call:"):
      return f"call:{ORIGIN[5:]}@{SELF.bind(ORIGIN[5:], UNIT)}"
    return ORIGIN

  def plist(SELF, FNAME, UNIT):
    for U, EXTERNAL, PLIST in SELF.defs.get(FNAME, ()):
      if U == UNIT:
        return PLIST
    return []

  def view_sources(SELF, K):
    """every way a pointer becomes this view: (unit, function, form, kind, source key, origin, line)"""
    if K in SELF.cache:
      return SELF.cache[K]
    OUT = set(SELF.sources.get(K, ()))
    for FNAME, DU, INDEX in SELF.param_index.get(K, ()):
      for CU, k, CFUNC, KIND, SKEY, ORIGIN, LINE in SELF.calls.get((FNAME, DU), ()):
        if k != INDEX:
          continue
        if SKEY == K:
          if ORIGIN.startswith(("object:", "alloc:")):
            OUT.add((CU, CFUNC, "self", "record", K, ORIGIN, LINE))
          continue
        OUT.add((CU, CFUNC, "argument", KIND, SKEY, ORIGIN or f"argument {INDEX + 1} of {FNAME}", LINE))
      if INDEX == 0 and (FNAME, DU) in SELF.handlers and SELF.process and SELF.process != K:
        OUT.add((DU, FNAME, "handler", "record", SELF.process, f"{FNAME} is a script handler", 0))
    SELF.cache[K] = OUT
    return OUT

  def resolve_origin(SELF, UNIT, FUNC, ORIGIN, DEPTH=0):
    """source keys an untyped origin resolves to, MEM1 for a converted 32-bit game address"""
    if re.match(r"call:port_[bv]?ptr32", ORIGIN) or ORIGIN.startswith("call:PORT_GADDR"):
      return [("MEM1", f"game address from {ORIGIN[5:]}")]
    OUT = []
    if ORIGIN.startswith("call:"):
      DU = SELF.bind(ORIGIN[5:], UNIT)
      K = SELF.providers.get((ORIGIN[5:], DU))
      if K:
        OUT.append((K, f"returned by {ORIGIN[5:]}"))
    elif ORIGIN.startswith("member:"):
      NAME, _, PATH = ORIGIN[7:].partition(".")
      for K in SELF.by_name.get(NAME, ()):
        INFO = SELF.catalog.get(K)
        if not INFO or not INFO["trees"] or INFO["like"]:
          continue
        FOUND = resolve(INFO["trees"][1], tuple(PATH.split(".")))
        if FOUND and FOUND[1][0] == "ptr" and FOUND[1][2]:
          TARGETS = SELF.by_name.get(FOUND[1][2], ())
          if len(TARGETS) == 1:
            OUT.append((next(iter(TARGETS)), f"member {NAME}.{PATH}"))
    elif ORIGIN.startswith("name:") and DEPTH == 0:
      for INDEX, (PNAME, PKEY) in enumerate(SELF.plist(FUNC, UNIT)):
        if PNAME != ORIGIN[5:]:
          continue
        for CU, k, CFUNC, KIND, SKEY, O2, LINE in SELF.calls.get((FUNC, UNIT), ()):
          if k != INDEX:
            continue
          if KIND == "record" and SKEY:
            OUT.append((SKEY, f"argument {INDEX + 1} of {FUNC} from {CFUNC}"))
          elif O2:
            OUT += SELF.resolve_origin(CU, CFUNC, O2, DEPTH + 1)
        if INDEX == 0 and (FUNC, UNIT) in SELF.handlers and SELF.process:
          OUT.append((SELF.process, f"{FUNC} is a script handler"))
        break
    if not OUT and ORIGIN and not ORIGIN.startswith("name:"):
      # one record every other conversion of this origin agrees on, and not a view (an allocator returns many)
      OTHERS = SELF.origin_targets.get(SELF.norm(UNIT, ORIGIN), set())
      CANON = [K for K in OTHERS if not SELF.catalog.get(K, {}).get("like")]
      if len(CANON) == 1 and ORIGIN[5:] not in ALLOCATORS:
        OUT.append((CANON[0], f"other readers convert {ORIGIN} to it"))
    return OUT

  def records_of(SELF, K, DEPTH=0):
    """canonical records a view is converted from, for following its pointer members"""
    if K in SELF.record_cache or DEPTH > 3:
      return SELF.record_cache.get(K, set())
    SELF.record_cache[K] = set()
    OUT = set()
    for SU, FUNC, FORM, KIND, SKEY, ORIGIN, LINE in SELF.view_sources(K):
      if KIND == "record" and SKEY and not SELF.catalog.get(SKEY, {}).get("like"):
        OUT.add(SKEY)
      elif KIND != "record" and FORM != "via":
        OUT |= {RK for RK, _ in SELF.resolve_origin(SU, FUNC, ORIGIN) if RK != "MEM1"}
    SELF.record_cache[K] = OUT
    return OUT

  def follow(SELF, CKEY, PATH):
    """records a pointer member of a view points to, through the records the view maps onto"""
    CI = SELF.catalog.get(CKEY, {})
    if not CI.get("trees"):
      return []
    L = read_layout(CI["trees"], tuple(PATH.split(".")))
    if L is None:
      return []
    OUT = []
    for RK in SELF.records_of(CKEY):
      RI = SELF.catalog.get(RK, {})
      if not RI.get("trees"):
        continue
      STATUS, MOFF, MPATH, MN, MH, MSTART = map_tree(RI["trees"][0], RI["trees"][1], L[0], L[1][1] or 4)
      if STATUS == "ok" and MN[0] == "ptr" and MN[2]:
        TARGETS = SELF.by_name.get(MN[2], ())
        if len(TARGETS) == 1:
          OUT.append((next(iter(TARGETS)), f"member {CKEY[0]}.{PATH}, which is {RK[0]}.{'.'.join(MPATH)}"))
    return OUT


def judge(UNIT, K, READS_BY_FUNC, JOIN):
  """verdict of one view in one unit: (verdict, real record, evidence)"""
  INFO = JOIN.catalog.get(K, {})
  T = INFO.get("trees")
  NAME = K[0]
  LIKE = INFO.get("like")
  if T is None:
    if INFO.get("host_only"):
      return "right", NAME, "host-only record, no native layout"
    return "unresolved", "", "no native layout for the view"
  if LIKE and has_p32(T[1]):
    return "right", NAME, "file or MEM1 record with PORT_P32 slots"
  ALL_READS = sorted({P for PATHS in READS_BY_FUNC.values() for P in PATHS})
  RECORDS_ = {}
  UNTYPED = []
  MEM1 = []
  SELFS = []

  def add(SKEY, HOW, READS):
    if SKEY == "MEM1":
      MEM1.append(HOW)
      return True
    SI = JOIN.catalog.get(SKEY, {})
    if not SI.get("trees") or SKEY == K:
      return False
    if SI["trees"] == T:
      SELFS.append(f"{SKEY[0]} is the same record")
      return True
    if SI.get("like") and not LIKE:
      return True
    if SI.get("polymorphic") and not LIKE:
      return True
    RECORDS_.setdefault(SKEY, [SI["trees"], HOW, set()])[2].update(READS)
    return True

  for SU, FUNC, FORM, KIND, SKEY, ORIGIN, LINE in JOIN.view_sources(K):
    if FORM == "self" or ORIGIN == f"alloc:{NAME}":
      SELFS.append(f"{ORIGIN[ORIGIN.index(':') + 1:]} in {FUNC}" + (" (allocated)" if ORIGIN.startswith("alloc:") else ""))
      continue
    LOCAL = SU == UNIT and FUNC in READS_BY_FUNC
    if not LIKE and not LOCAL:
      continue
    READS = ALL_READS if LIKE else sorted(READS_BY_FUNC.get(FUNC, ()))
    if KIND == "record" and SKEY:
      add(SKEY, f"{FORM} in {FUNC}" if FORM != "handler" else ORIGIN, READS)
      continue
    if FORM == "via" and SKEY:
      SI = JOIN.catalog.get(SKEY, {})
      if SI.get("like"):
        DONE = False
        for RK, HOW in JOIN.follow(SKEY, ORIGIN):
          DONE = add(RK, HOW, READS) or DONE
        if DONE:
          continue
      if SI.get("trees") and not SI.get("like"):
        FOUND = resolve(SI["trees"][1], tuple(ORIGIN.split(".")))
        TARGETS = JOIN.by_name.get(FOUND[1][2], ()) if FOUND and FOUND[1][0] == "ptr" and FOUND[1][2] else ()
        if len(TARGETS) == 1 and add(next(iter(TARGETS)), f"member {SKEY[0]}.{ORIGIN}", READS):
          continue
        if not LIKE:
          continue
    DONE = False
    for RK, HOW in JOIN.resolve_origin(SU, FUNC, ORIGIN):
      DONE = add(RK, HOW, READS) or DONE
    if not DONE and LIKE:
      UNTYPED.append(f"{FORM}:{KIND}" + (f" {ORIGIN}" if ORIGIN else "") + (f" {SKEY[0]}" if SKEY and FORM == "via" else ""))
  WRONG, RIGHT, UNKNOWN = [], [], []
  for SKEY, (ST, HOW, READS) in sorted(RECORDS_.items()):
    SHARED_PAIR = not LIKE and not JOIN.catalog[SKEY]["like"]
    W, R, U = compare(T, sorted(READS), ST, SKEY[0], SHARED_PAIR)
    WRONG += [f"{X} ({HOW})" for X in W]
    if R and not W:
      RIGHT.append(f"{SKEY[0]} ({HOW})")
    UNKNOWN += [f"{X} ({HOW})" for X in U]
  REAL = ", ".join(sorted({SK[0] for SK in RECORDS_}))
  if WRONG:
    return "wrong", REAL, "; ".join(WRONG[:6])
  if RIGHT and not UNKNOWN and not UNTYPED:
    return "right", REAL, "members map to the same x64 offsets in " + ", ".join(RIGHT[:4])
  if not LIKE and not UNKNOWN:
    return "right", NAME, "shared record, no source record to compare"
  if SELFS and not RECORDS_ and not UNTYPED and not UNKNOWN:
    return "right", NAME, "the objects are this record: " + ", ".join(sorted(set(SELFS))[:3])
  if MEM1 and not UNTYPED and not UNKNOWN:
    return "right", NAME, "MEM1 record read at native offsets: " + ", ".join(sorted(set(MEM1))[:2])

  DRIFT = any((L := read_layout(T, P)) and L[0] != L[2] for P in ALL_READS)
  WHY = [f"view ({K[1] or '?'})"]
  if RIGHT:
    WHY.append("maps onto " + ", ".join(RIGHT[:3]) + " but other sources are unresolved")
  if padded_before(T[1], 1 << 20):
    WHY.append("padding array")
  if DRIFT:
    WHY.append("native and x64 offsets differ")
  if UNTYPED:
    WHY.append("sources " + ", ".join(sorted(set(UNTYPED))[:4]))
  else:
    WHY.append("no source found")
  if UNKNOWN:
    WHY.append("; ".join(UNKNOWN[:3]))
  return "unresolved", REAL, "; ".join(WHY)


def whole(K, HOW, JOIN):
  """a view used whole (sizeof, by value): its x64 size against the records it is converted from"""
  T = JOIN.catalog[K]["trees"]
  NS, HS = T[0][1], T[1][1]
  RECS = sorted(RK for RK in JOIN.records_of(K) if JOIN.catalog.get(RK, {}).get("trees"))
  if not RECS:
    if NS == HS and not has_pointer(T[1]):
      return "unresolved", "", f"no source record found, the view holds no pointers ({NS:#x} bytes on both)"
    return "unresolved", "", f"no source record found, native {NS:#x} x64 {HS:#x}"
  BAD = []
  for RK in RECS:
    RT = JOIN.catalog[RK]["trees"]
    if RT[0][1] == NS and RT[1][1] != HS:
      BAD.append(f"{RK[0]} is {RT[1][1]:#x} bytes on x64, the view {HS:#x}")
  if BAD:
    return "wrong", ", ".join(R[0] for R in RECS), "; ".join(BAD)
  return "right", ", ".join(R[0] for R in RECS), "x64 sizes agree or the view is a part of the record"


def has_pointer(NODE, DEPTH=0):
  if DEPTH > 8:
    return False
  if pointerish(NODE):
    return True
  if NODE[0] == "arr":
    return has_pointer(NODE[3], DEPTH + 1)
  if NODE[0] == "rec":
    return any(has_pointer(SUB, DEPTH + 1) for _, _, SUB in NODE[4])
  return False


def reachable(RESULTS):
  """functions the host can reach: from the port's own sources, main and the generated game data, through every
  name a reachable body or table uses. a static function is a node of its own unit, anything else is one node per
  name, so an overload or a method of the same name in another class counts as reached too"""
  EDGES = defaultdict(set)
  ROOTS = {"main"}
  for R in RESULTS:
    U = R["unit"]
    # operator functions share the name "operator" in every unit, so they are nodes of their own unit
    STATIC = {F for (F, UNIT), (EXTERNAL, _) in R.get("params", {}).items() if not EXTERNAL} | {"operator"}
    def node(N):
      return (U, N) if N in STATIC else N
    for F, NAMES in R.get("refs", {}).items():
      EDGES[node(F)].update(node(N) for N in NAMES)
  for PATTERN in ("port/src/**/*.c", "port/src/**/*.cpp"):
    for PATH in Path(".").glob(PATTERN):
      ROOTS.update(re.findall(r"[A-Za-z_]\w*", PATH.read_text(errors="replace")))
  for PATH in Path("build/port_data").glob("*.c"):
    if PATH.name == "data_registry.c":
      continue
    for M in re.finditer(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*=\s*(\{.*?\});", PATH.read_text(errors="replace"), re.S):
      EDGES[M[1]].update(re.findall(r"[A-Za-z_]\w*", M[2]))
  # runtime dol loader keeps static data out of data_*.c; trace pointer edges from local main.dol when present
  DOL_PATH = Path("orig/GFEP01/sys/main.dol")
  REG_PATH = Path("build/port_data/data_registry.c")
  if DOL_PATH.is_file() and REG_PATH.is_file():
    from libsync.elfdol import Dol
    DOL = Dol(DOL_PATH)
    ADDR_TO_NAME = {}
    for M in re.finditer(r"\{\s*(0x[0-9a-fA-F]+)U,\s*\(void \*\)(?:\(uintptr_t\))?&?([A-Za-z_]\w*)\s*\}", REG_PATH.read_text(errors="replace")):
      ADDR_TO_NAME[int(M[1], 16)] = M[2]
    OBJ_RANGES = []
    for PATH in Path("build/port_data").glob("data_*.c"):
      if PATH.name == "data_registry.c":
        continue
      for M in re.finditer(r'\{\s*"(\w+)",\s*\(void \*\)[^,]+,\s*(0x[0-9a-fA-F]+)U,\s*(0x[0-9a-fA-F]+)U,\s*[^,]+,\s*[^,]+,\s*\w+,\s*(\d+)U\s*\}', PATH.read_text(errors="replace")):
        NAME, ADDR, SIZE, FCNT = M[1], int(M[2], 16), int(M[3], 16), int(M[4])
        ADDR_TO_NAME[ADDR] = NAME
        if FCNT:
          OBJ_RANGES.append((NAME, ADDR, SIZE))
    for NAME, ADDR, SIZE in OBJ_RANGES:
      for OFF in range(0, SIZE - 3, 4):
        W = DOL.word(ADDR + OFF)
        if W in ADDR_TO_NAME:
          EDGES[NAME].add(ADDR_TO_NAME[W])
  ROOTS.discard("operator")
  SEEN = set(ROOTS)
  TODO = [N for N in ROOTS if N in EDGES]
  while TODO:
    N = TODO.pop()
    for M in EDGES.get(N, ()):
      if M not in SEEN:
        SEEN.add(M)
        TODO.append(M)
  return SEEN


def signature(T, READS_BY_FUNC, SIGS):
  """canonical records with a member at every native offset the view reads, and whether x64 agrees"""
  WANT = []
  for PATH in sorted({P for PS in READS_BY_FUNC.values() for P in PS}):
    L = read_layout(T, PATH)
    if L and L[1][1]:
      WANT.append((L[0], L[1][1], L[2], pointerish(L[1])))
  if not WANT:
    return "no layout"
  HITS = []
  for NAME, LEAVES in SIGS.items():
    BYTES = [(K[1], V[0]) for K, V in LEAVES.items() if isinstance(K, tuple)]
    EXACT = all(N in LEAVES and LEAVES[N][0] == S and LEAVES[N][2] == PTR for N, S, _, PTR in WANT)
    INSIDE = all((N in LEAVES and LEAVES[N][0] == S and LEAVES[N][2] == PTR)
                 or any(B <= N and N + S <= B + L for B, L in BYTES) for N, S, _, PTR in WANT)
    if EXACT:
      SAME = all(LEAVES[N][1] == H for N, _, H, _ in WANT)
      HITS.append((not SAME, NAME))
    elif INSIDE:
      # the record has bytes nobody typed where the view reads, so it may be the real record and nothing proves x64
      HITS.append((True, NAME + " (untyped bytes)"))
  if not HITS:
    return "no canonical record has members at these offsets"
  AGREE = sum(1 for D, _ in HITS if not D)
  NAMES = ", ".join(f"{N}{'' if not D else ' (x64 differs)'}" for D, N in sorted(HITS)[:3])
  return f"layout matches {len(HITS)} records, x64 agrees for {AGREE}: {NAMES}"


def read_text(T, READS):
  OUT = []
  for PATH in READS[:16]:
    L = read_layout(T, PATH) if T else None
    OUT.append(f"{'.'.join(PATH)}@{L[0]:#x}/{L[2]:#x}" if L else ".".join(PATH))
  return ", ".join(OUT)


# --- driver ----------------------------------------------------------------------------------------------

def read_allow(PATH):
  ROWS, BAD = {}, []
  if not PATH.is_file():
    return ROWS, BAD
  with PATH.open(encoding="utf-8", newline="") as F:
    for R in csv.DictReader((L for L in F if not L.startswith("#")), delimiter="\t"):
      KEY = (R["file"], R["function"], R["view"])
      if (R.get("verdict") not in VERDICTS or R.get("scan") not in SCANNED or not (R.get("reads") or "").strip()
          or not (R.get("reason") or "").strip() or KEY in ROWS):
        BAD.append(f"invalid allow row {KEY}")
        continue
      ROWS[KEY] = R
  return ROWS, BAD


def main():
  P = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  P.add_argument("--check", action="store_true", help="fail on rows missing from the allow file and on stale allow rows")
  P.add_argument("--allow", type=Path, default=ALLOW)
  P.add_argument("--out", type=Path, default=OUT)
  P.add_argument("--jobs", type=int, default=4)
  P.add_argument("--root", type=Path, default=ROOT, help="tree to scan (default this checkout)")
  P.add_argument("--reuse", action="store_true", help="judge the last full scan again without compiling")
  P.add_argument("units", nargs="*", help="scan only these source files (paths may be outside src/game)")
  O = P.parse_args()
  OUTDIR = O.out if O.out.is_absolute() else (ROOT / O.out)
  ALLOWFILE = O.allow if O.allow.is_absolute() else (ROOT / O.allow)
  UNITS_ARG = [U if (O.root / U).exists() else str(Path(U).resolve()) for U in O.units]
  os.chdir(O.root)
  SKIP = {L for L in Path("port/skip_units.txt").read_text().splitlines() if L.startswith("src/")}
  UNITS = [relative(U) for U in UNITS_ARG] or [U for U in game_sources() if U not in SKIP]
  DATA_UNITS = sorted(X.as_posix() for P_ in ("build/port_data/data_*.c", "port/src/host/*.c", "port/src/host/*.cpp") for X in Path(".").glob(P_))
  TMP = OUTDIR / "tmp"
  shutil.rmtree(TMP, ignore_errors=True)
  TMP.mkdir(parents=True, exist_ok=True)
  CATALOG = {}

  def job(UNIT):
    KEY = hashlib.sha1(UNIT.encode()).hexdigest()[:12]
    try:
      return scan_unit(UNIT, TMP / KEY, CATALOG)
    except Exception as E:
      import traceback
      return {"unit": UNIT, "error": f"scanner: {type(E).__name__}: {E} {traceback.format_exc()[-600:]}"}

  import pickle
  import time
  START = time.time()
  CACHE = OUTDIR / "results.pickle"
  if O.reuse and CACHE.is_file():
    RESULTS, CATALOG, DATA = pickle.loads(CACHE.read_bytes())
  else:
    with ThreadPoolExecutor(O.jobs) as POOL:
      RESULTS = list(POOL.map(job, UNITS))
      DATA = list(POOL.map(lambda U: data_objects(U, TMP / hashlib.sha1(U.encode()).hexdigest()[:12]), DATA_UNITS))
    if not O.units:
      CACHE.write_bytes(pickle.dumps((RESULTS, CATALOG, DATA)))
  print(f"scanned in {time.time() - START:.0f}s", file=sys.stderr)
  shutil.rmtree(TMP, ignore_errors=True)
  JOIN = Join(RESULTS, CATALOG)
  # reachability needs every unit, a partial scan treats every function as reached
  REACHED = None if O.units else reachable(RESULTS)
  SIGS = {K[0]: flatten(*C["trees"]) for K, C in CATALOG.items()
          if C.get("trees") and not C.get("like") and not C.get("polymorphic")}
  ROWS, SEEN = [], set()
  for R in RESULTS:
    for K, INFO in R.get("views", {}).items():
      CI = CATALOG.get(K, {})
      if CI.get("polymorphic") and not CI.get("like"):
        continue
      TREES = CI.get("trees")
      if TREES:
        READS_ = {F: [P_ for P_ in PS if read_layout(TREES, P_)] for F, PS in INFO["reads"].items()}
        INFO = dict(INFO, reads={F: PS for F, PS in READS_.items() if PS})
        if not INFO["reads"]:
          continue
      if CI.get("like"):
        VERDICT, REAL, EVIDENCE = judge(R["unit"], K, INFO["reads"], JOIN)
        if VERDICT == "unresolved" and TREES:
          EVIDENCE += "; " + signature(TREES, INFO["reads"], SIGS)
        BY_FUNC = {F: (VERDICT, REAL, EVIDENCE) for F in INFO["reads"]}
      else:
        # a shared record is compared only with the conversions in the function that reads it
        BY_FUNC = {F: judge(R["unit"], K, {F: PS}, JOIN) for F, PS in INFO["reads"].items()}
      for FUNC, PATHS in INFO["reads"].items():
        VERDICT, REAL, EVIDENCE = BY_FUNC[FUNC]
        NODE = (R["unit"], FUNC) if (FUNC, R["unit"]) in R.get("params", {}) and not R["params"][(FUNC, R["unit"])][0] \
          else FUNC
        if VERDICT != "right" and REACHED is not None and NODE not in REACHED:
          VERDICT, EVIDENCE = "host-unused", f"nothing the host runs names {FUNC}; " + EVIDENCE
        if VERDICT == "right" and EVIDENCE == "shared record, no source record to compare":
          continue
        FILE = INFO["files"][FUNC][0]
        ROWKEY = (FILE, FUNC, K[0])
        if ROWKEY in SEEN:
          continue
        SEEN.add(ROWKEY)
        SOURCES = sorted({f"{F}:{KI}" + (f" {SK[0]}" if SK else "") + (f" {O_}" if O_ else "")
                          for SU, FN, F, KI, SK, O_, _ in JOIN.view_sources(K)
                          if SU == R["unit"] and FN == FUNC}) or ["typed"]
        ROWS.append({"unit": R["unit"], "file": FILE, "function": FUNC, "view": K[0],
                     "kind": "view" if CI.get("like") else "shared", "source": "; ".join(SOURCES)[:400],
                     "real record": REAL, "verdict": VERDICT, "reads": read_text(CI.get("trees"), sorted(PATHS)),
                     "evidence": EVIDENCE[:700]})
  COPIED = {K for R in RESULTS for K, _, _, HOW in R.get("whole", ()) if HOW.startswith("copied")}
  for R in RESULTS:
    for K, FUNC, FILE, HOW in R.get("whole", ()):
      CI = CATALOG.get(K, {})
      if not CI.get("like") or not CI.get("trees"):
        continue
      ROWKEY = (FILE, FUNC, K[0] + " (whole)")
      if ROWKEY in SEEN:
        continue
      SEEN.add(ROWKEY)
      VERDICT, REAL, EVIDENCE = whole(K, HOW, JOIN)
      if VERDICT == "unresolved" and HOW.endswith("by value") and K not in COPIED:
        VERDICT, EVIDENCE = "right", "a value record its callers build, nothing copies another record into it through *(T *)"
      elif VERDICT == "unresolved" and HOW.split()[-1] in ALLOCATORS:
        VERDICT, EVIDENCE = "right", f"allocated as this record ({HOW})"
      ROWS.append({"unit": R["unit"], "file": FILE, "function": FUNC, "view": K[0] + " (whole)", "kind": "view",
                   "source": HOW, "real record": REAL, "verdict": VERDICT,
                   "reads": f"size {CI['trees'][0][1]:#x}/{CI['trees'][1][1]:#x}", "evidence": EVIDENCE})
  BY_UNIT = {R["unit"]: R for R in RESULTS}
  for UNIT, NAME, HOST_S, HOST_D, UNIT_D in object_rows(RESULTS):
    R = BY_UNIT[UNIT]
    FUNCS = [F for F, NAMES in R.get("refs", {}).items() if NAME in NAMES]
    NODES = [(UNIT, F) if (F, UNIT) in R.get("params", {}) and not R["params"][(F, UNIT)][0] else F for F in FUNCS]
    LIVE = REACHED is None or any(N in REACHED for N in NODES)
    ROWS.append({"unit": UNIT, "file": UNIT, "function": "(object)", "view": NAME + " (object)", "kind": "object",
                 "source": f"declared in {UNIT}", "real record": show_shape(HOST_D),
                 "verdict": "unresolved" if LIVE else "host-unused",
                 "reads": f"declared {show_shape(HOST_S)}, defined {show_shape(HOST_D)}",
                 "evidence": f"defined in {UNIT_D}; read by {', '.join(sorted(F if isinstance(F, str) else F[1] for F in NODES)[:4]) or 'nothing'}"})
  # the view against the global object its pointer starts at. a row for each read that leaves the object or lands on another
  # member, whatever the rows above say about the view
  BASED, BASE_COUNTS = base_rows(RESULTS, CATALOG, DATA, JOIN, REACHED)
  for KEY, (PATHS, BAD, _) in sorted(BASED.items()):
    if KEY[0] == "undefined" or not BAD:
      continue
    FILE, FUNC, VIEW_, NAME = KEY
    ROWS.append({"unit": FILE, "file": FILE, "function": FUNC, "view": f"{VIEW_} (at {NAME})", "kind": "base",
                 "source": f"starts at {NAME}", "real record": NAME, "verdict": "wrong", "reads": ", ".join(sorted(PATHS)[:16]),
                 "evidence": "; ".join(sorted(BAD))[:700]})
  print(f"bases: {sum(K[0] != 'undefined' for K in BASED)} views start at a global, {sum(bool(E[1]) for K, E in BASED.items() if K[0] != 'undefined')} "
        f"read past it or on another member", file=sys.stderr)
  # a record the port byte-swaps in place (port_swap_<record>) is a disc record, its offsets are the file's
  SWAPPED = {R["view"] for R in ROWS if R["function"].startswith("port_swap_")}
  for R in ROWS:
    if R["view"] in SWAPPED and R["verdict"] in ("unresolved", "host-unused"):
      R["verdict"] = "right"
      R["evidence"] = "disc record the port swaps in place (port_swap_), the native offsets are the file's; " + R["evidence"]
  ROWS.sort(key=lambda R: ({"wrong": 0, "unresolved": 1}.get(R["verdict"], 2), R["file"], R["function"], R["view"]))
  ERRORS = [R for R in RESULTS if R.get("error")]
  NATIVE_ERRORS = [R for R in RESULTS if R.get("native_error")]
  OUTDIR.mkdir(parents=True, exist_ok=True)
  with (OUTDIR / "rows.tsv").open("w", encoding="utf-8", newline="") as F:
    W = csv.DictWriter(F, COLUMNS, delimiter="\t", lineterminator="\n")
    W.writeheader()
    W.writerows(ROWS)
  with (OUTDIR / "errors.tsv").open("w", encoding="utf-8") as F:
    for R in ERRORS:
      F.write(f"{R['unit']}\t{R['error']}\n")
    for R in NATIVE_ERRORS:
      F.write(f"{R['unit']}\tnative: {R['native_error']}\n")
    for R in RESULTS:
      if R.get("omitted"):
        F.write(f"{R['unit']}\tomitted {R['omitted']} probes\n")
  COUNTS = defaultdict(int)
  for ROW in ROWS:
    COUNTS[ROW["verdict"]] += 1
  print(f"{len(UNITS)} units, {len(ROWS)} rows ({', '.join(f'{K} {V}' for K, V in sorted(COUNTS.items()))}), "
        f"{len(ERRORS)} unit errors, {len(NATIVE_ERRORS)} native-width errors")
  if not O.check:
    return 0
  ALLOWED, BAD = read_allow(ALLOWFILE)
  FAILED = list(BAD)
  FAILED += [f"{R['unit']}: {R.get('error') or R.get('native_error')}" for R in ERRORS + NATIVE_ERRORS]
  USED = set()
  for ROW in ROWS:
    if ROW["verdict"] == "right":
      continue
    KEY = (ROW["file"], ROW["function"], ROW["view"])
    if KEY in ALLOWED:
      USED.add(KEY)
      WAS = ALLOWED[KEY]
      if WAS["scan"] != ROW["verdict"] or WAS["reads"] != ROW["reads"]:
        FAILED.append("changed row\t" + "\t".join(KEY) + f"\tscanner said {WAS['scan']} ({WAS['reads']}), now {ROW['verdict']} ({ROW['reads']})"
                      f"\tallowed as {WAS['verdict']}: {WAS['reason'][:120]}")
      continue
    FAILED.append("\t".join(ROW[C] for C in ("file", "function", "view", "verdict", "real record", "evidence", "reads")))
  if not O.units:
    for KEY in sorted(set(ALLOWED) - USED):
      FAILED.append("stale allow row\t" + "\t".join(KEY))
  for LINE in FAILED:
    print(LINE)
  print(f"view_scan --check: {len(FAILED)} findings", file=sys.stderr)
  return 1 if FAILED else 0


if __name__ == "__main__":
  raise SystemExit(main())
