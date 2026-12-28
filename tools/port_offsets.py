#!/usr/bin/env python3
"""Inventory byte-offset accesses in the hosted game and gate their counts."""

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict, deque
from concurrent.futures import ThreadPoolExecutor
import csv
from dataclasses import dataclass, field
import os
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

from game_symbols import CONFIG, game_functions, symbol_rows
from host_survey import AURORA_DEFS, DEFS, INC
from libsync.elfdol import read_splits
from port_data import host_text
from unit_paths import game_sources


ROOT = Path(__file__).resolve().parents[1]
OUTPUT = Path("build/offsets")
SCRATCH = Path("build/offsets/scratch")
AURORA = Path("ref/ext/portres/aurora")
POOL_SECTIONS = {".rodata", ".data", ".sdata", ".sdata2"}
POOL_DEFINITION = re.compile(
  r'^ *(?:PORT_SECTION\([^\n]+?\)\s*)?(?:const\s+)?char\s+([A-Za-z_]\w*)'
  r'\s*\[(?:PORT_NOTERM\()?\s*(0[xX][\da-fA-F]+|\d+)\s*\)?\]\s*=', re.M)
RISKS = ("widened", "pointer", "untyped")
CLASSES = (*RISKS, "safe", "bytes")
COLUMNS = ("unit", "file", "function", "line", "column", "form", "base expression",
           "base type", "offset", "host offset", "access type", "class", "evidence")
FIELD = "__port_offsets_field"
PREFIX = "__port_offsets_"
LINE_MARK = re.compile(r'^# (\d+) "([^"]+)"')
TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|'
                   r'(?:\d+\.\d*|\.\d+)(?:[eE][+-]?\d+)?[fFlL]?|\d+[eE][+-]?\d+[fFlL]?|'
                   r'0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*|[a-zA-Z_]\w*|'
                   r'->|::|<<|>>|\+\+|--|\|\||&&|==|!=|<=|>=|\S')
WORD = re.compile(r"^[a-zA-Z_]\w*$")
NUMBER = re.compile(r"^(?:0[xX][\da-fA-F]+|\d+)[uUlL]*$")
CPP = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+cplusplus[ \t]+on", re.M)
BYTE = {"u8", "s8", "char", "unsigned char", "signed char", "uint8_t", "int8_t"}
ENDIAN_READS = {"port_get_be16": "16", "port_get_be32": "32"}
STRING_RESULTS = {"strchr", "strrchr", "strstr", "getenv"}
BYTE_RULE = re.compile(r"^\s*// rule: bytes (.+?)\s*$")
STRING_ARGS = {
  "strlen": {0}, "strcmp": {0, 1}, "strncmp": {0, 1}, "strchr": {0},
  "strrchr": {0}, "strstr": {0, 1}, "Str": {0}, "port_texdb_value": {1},
  0x800056CC: {0}, 0x8000BDCC: {0}, 0x8000E20C: {0}, 0x80013C08: {0},
}
ALLOCATORS = {"__nw__FUl", "__nwa__FUl", "malloc", "calloc"}
ADDRESS = BYTE | {"uptr", "sptr", "uintptr_t", "intptr_t", "void"}
QUALIFIERS = {"const", "volatile", "restrict", "__restrict", "__restrict__"}
CONTROL = {"if", "while", "switch", "for", "catch", "sizeof", "alignof",
           "__alignof__", "__typeof__", "return", "case", "else", "decltype"}
RECORDS = {"structure_type", "class_type", "union_type"}
TYPE_WRAPPERS = {"typedef", "const_type", "volatile_type", "restrict_type",
                 "reference_type", "rvalue_reference_type"}
POINTERS = {"pointer_type", "ptr_to_member_type"}
DIE_HEADER = re.compile(r"^\s*<(\d+)><([a-fA-F\d]+)>: Abbrev Number: \d+(?: \(DW_TAG_(\w+)\))?")
DIE_ATTR = re.compile(r"^\s*<[a-fA-F\d]+>\s+DW_AT_(\w+)\s*:\s*(.*)$")
DIE_REF = re.compile(r"<0x([a-fA-F\d]+)>")
MARKER = re.compile(PREFIX + r"(base|access|offset|stored)_(\d+)$")
HOST_FUNCTION = re.compile(r"\b(?:port|fepor)_\w+\b")
FUNCTIONS = {}
POOLS = {}
GLOBALS = set()
PROC_START = re.compile(r"proc start frame \d+ ([A-Za-z_]\w*)")
PROC_DEF = re.compile(r'\bProcWord ([A-Za-z_]\w*)\s*\[[^\]]*\]\s*=\s*\{([^}]+)\}')
SOURCE_DIRS = ("src/game/", "include/game/")


@dataclass(frozen=True)
class Token:
  value: str
  start: int
  end: int
  file: str
  line: int
  column: int


@dataclass
class Site:
  token: Token
  function: str
  form: str
  base: tuple
  offset: tuple
  access: str = ""
  wrapper: tuple = ()
  byte_scaled: bool = False
  explicit: bool = False
  conversion: str = ""
  expression: tuple = ()
  stored: tuple = ()
  indexed: bool = False
  base_text: str = ""
  offset_text: str = ""
  byte_evidence: str = ""
  byte_rule: str = ""
  endian: str = ""
  address_span: tuple = ()
  probe_code: str = ""


@dataclass
class Die:
  tag: str
  parent: int | None
  attrs: dict = field(default_factory=dict)
  children: list = field(default_factory=list)


def command(ARGS, SOURCE=None):
  return subprocess.run(ARGS, input=SOURCE, capture_output=True, text=True,
                        encoding="utf-8", errors="replace", env={**os.environ, "LC_ALL": "C"})


def flags(IS_CPP, HOST, SDK, TMP):
  CC = ["g++", "-x", "c++", "-std=gnu++17" if HOST else "-std=gnu++98",
        "-fpermissive"] if IS_CPP else ["gcc", "-x", "c", "-std=gnu11"]
  if HOST:
    INCLUDES = [SDK / "include", "include", "src", SDK / "include/dolphin",
                "libs/musyx/include", "libs/musyx/src/musyx/runtime"]
    DEFINES = DEFS + AURORA_DEFS + ["FEPOR_RUNTIME", "_WIN32=1", "_WIN64=1",
                                  "MUSY_TARGET=MUSY_TARGET_PC", "MUSY_VERSION_PATCH=3"]
  else:
    CC.append("-nostdinc")
    INCLUDES = INC
    DEFINES = DEFS
  return (CC + ["-m64" if HOST else "-m32", "-Wno-unknown-pragmas", "-I" + str(TMP)]
          + ["-I" + str(INCLUDE) for INCLUDE in INCLUDES]
          + ["-D" + DEFINITION for DEFINITION in DEFINES])


def project_file(NAME, UNIT):
  PATH = Path(NAME)
  if PATH.is_absolute() and PATH.is_relative_to(ROOT):
    PATH = PATH.relative_to(ROOT)
  NAME = PATH.as_posix()
  return NAME if NAME == UNIT or NAME.startswith(SOURCE_DIRS) else ""


def tokenize(SOURCE, UNIT):
  FILE, LINE, POS = "", 0, 0
  TOKENS = []
  SOURCE_LINES = defaultdict(list)
  for TEXT in SOURCE.splitlines(keepends=True):
    MATCH = LINE_MARK.match(TEXT)
    if MATCH:
      FILE = project_file(MATCH[2], UNIT)
      LINE = int(MATCH[1])
    else:
      if FILE and not TEXT.lstrip().startswith("#"):
        SOURCE_LINES[FILE].append(TEXT)
        TOKENS.extend(Token(M[0], POS + M.start(), POS + M.end(), FILE, LINE, M.start() + 1)
                      for M in TOKEN.finditer(TEXT))
      LINE += 1
    POS += len(TEXT)
  return TOKENS, SOURCE_LINES


def byte_rules(PATH):
  RULES = {}
  BLOCK = PENDING = ""
  for i, LINE in enumerate(PATH.read_text(errors="replace").splitlines(), 1):
    RULE = BYTE_RULE.fullmatch(LINE)
    if RULE:
      REASON = RULE[1]
      if REASON == "end":
        BLOCK = PENDING = ""
      elif REASON.startswith("begin "):
        BLOCK = REASON[6:]
      else:
        PENDING = REASON
    elif LINE.strip():
      if PENDING or BLOCK:
        RULES[i] = PENDING or BLOCK
      PENDING = ""
  return RULES


class Source:
  def __init__(SELF, TEXT, UNIT):
    SELF.text = TEXT
    SELF.tokens, SELF.lines = tokenize(TEXT, UNIT)
    SELF.values = [T.value for T in SELF.tokens]
    SELF.close, SELF.open, SELF.parent = {}, {}, {}
    STACK = []
    for i, VALUE in enumerate(SELF.values):
      if STACK:
        SELF.parent[i] = STACK[-1]
      if VALUE in ("(", "[", "{"):
        STACK.append(i)
      elif VALUE in (")", "]", "}") and STACK and SELF.values[STACK[-1]] == {")": "(", "]": "[", "}": "{"}[VALUE]:
        START = STACK.pop()
        SELF.close[START] = i
        SELF.open[i] = START
    SELF.functions, SELF.calls = SELF.function_context()

  def function_context(SELF):
    SCOPES = []
    NAMES, CALLS = [], defaultdict(set)
    for i, VALUE in enumerate(SELF.values):
      if VALUE == "{":
        NAME = SCOPES[-1] if SCOPES else ""
        if not NAME:
          END = i - 1
          while END >= 0 and SELF.values[END] in ("const", "volatile", "noexcept", "override", "final"):
            END -= 1
          if END in SELF.open and SELF.values[END] == ")":
            START = SELF.open[END]
            if START and WORD.fullmatch(SELF.values[START - 1]) and SELF.values[START - 1] not in CONTROL:
              NAME = SELF.values[START - 1]
        SCOPES.append(NAME)
      NAME = SCOPES[-1] if SCOPES else ""
      NAMES.append(NAME)
      if NAME and VALUE != NAME and (VALUE in FUNCTIONS or HOST_FUNCTION.fullmatch(VALUE)) and SELF.values[i + 1:i + 2] == ["("]:
        CALLS[NAME].add(VALUE)
      if VALUE == "}" and SCOPES:
        SCOPES.pop()
    return NAMES, CALLS

  def fragment(SELF, SPAN):
    A, B = SPAN
    return SELF.text[SELF.tokens[A].start:SELF.tokens[B - 1].end]

  def expr(SELF, SPAN):
    return SELF.code(SPAN).replace(FIELD, "M2C_FIELD")

  def code(SELF, SPAN):
    return " ".join(SELF.values[slice(*SPAN)])

  def unwrap(SELF, A, B):
    while SELF.close.get(A) == B - 1 and SELF.values[A] == "(":
      A, B = A + 1, B - 1
    return A, B

  def arguments(SELF, START, END):
    SPANS = []
    A = i = START
    while i < END:
      if SELF.values[i] == ",":
        SPANS.append((A, i))
        A = i + 1
      i = SELF.close.get(i, i) + 1
    return SPANS + ([(A, END)] if A < END else [])

  def enclosing_argument(SELF, A, B):
    while A > 0 and SELF.values[A - 1] == "(" and SELF.close.get(A - 1) == B:
      if A > 1 and WORD.fullmatch(SELF.values[A - 2]):
        break
      A, B = A - 1, B + 1
    PARENT = SELF.parent.get(A)
    if PARENT is None or not PARENT or SELF.values[PARENT] != "(":
      return "", -1, (A, B)
    NAME = SELF.values[PARENT - 1]
    for i, ARG in enumerate(SELF.arguments(PARENT + 1, SELF.close[PARENT])):
      if ARG == (A, B):
        return NAME, i, (PARENT - 1, SELF.close[PARENT] + 1)
    return "", -1, (A, B)

  def byte_initializers(SELF):
    ARRAYS = defaultdict(list)
    for i, NAME in enumerate(SELF.values):
      END = SELF.close.get(i + 1)
      if END is None or SELF.values[i + 1] != "[":
        continue
      START = i - 1
      while START >= 0 and WORD.fullmatch(SELF.values[START]):
        START -= 1
      DECL = SELF.values[START + 1:i]
      if not DECL or not set(DECL) & BYTE:
        continue
      if SELF.values[END + 1:END + 2] != ["="]:
        ARRAYS[SELF.functions[i], NAME].append((i, ""))
        continue
      INIT = END + 2
      INIT_END = SELF.close.get(INIT, INIT)
      VALUES = SELF.values[INIT + 1:INIT_END]
      if SELF.values[INIT].startswith('"'):
        KIND = "character array initialized with a string"
      elif SELF.values[INIT] == "{" and "const" in DECL and VALUES and all(
          V == "," or V.startswith("'") or NUMBER.fullmatch(V) and 0 <= literal(V) <= 255 for V in VALUES):
        KIND = "const byte array initialized with byte literals"
      else:
        KIND = ""
      ARRAYS[SELF.functions[i], NAME].append((i, KIND))
    return ARRAYS

  def byte_context(SELF, SITE, ARRAYS):
    A, B = SITE.expression
    NAME, INDEX, CALL = SELF.enclosing_argument(*(SITE.address_span or (A, B)))
    if SITE.form == "byte arithmetic" and not SITE.access and INDEX == 0 and NAME in ENDIAN_READS:
      SITE.endian = ENDIAN_READS[NAME]
      SITE.byte_evidence = f"{NAME} reads the serialized value one byte at a time"
      SITE.expression = CALL
      SITE.conversion = SELF.conversion(*CALL)
      return
    if SITE.form == "byte arithmetic" and not SITE.access:
      BASE = SELF.values[slice(*SELF.unwrap(*SITE.base))]
      CONSUMER = NAME
      CALL_START = CALL[0]
      if CALL_START and SELF.values[CALL_START - 1] == "Str":
        CONSUMER = "Str"
      if len(BASE) == 1 and BASE[0] in POOLS:
        if INDEX in STRING_ARGS.get(FUNCTIONS.get(CONSUMER, (CONSUMER,))[0], ()):
          SITE.byte_evidence = f"argument {INDEX + 1} of {CONSUMER} consumes a string"
        elif FUNCTIONS.get(NAME, (0,))[0] == 0x800CC170 and INDEX == (1 if len(SELF.arguments(
            CALL_START + 2, CALL[1] - 1)) == 2 else 2):
          SITE.byte_evidence = f"path argument of {NAME} consumes a string"
      return
    if SITE.form != "subscript" or SITE.access:
      return
    BASE = SELF.values[slice(*SELF.unwrap(*SITE.base))]
    if len(BASE) == 1 and BASE[0].startswith('"'):
      SITE.byte_evidence = "string literal indexed by character"
    elif len(BASE) > 2 and BASE[0] in STRING_RESULTS and BASE[1] == "(":
      SITE.byte_evidence = f"string returned by {BASE[0]} indexed by character"
    elif len(BASE) == 1:
      LOCAL = [(i, KIND) for i, KIND in ARRAYS.get((SITE.function, BASE[0]), ())
               if i < A < SELF.close.get(SELF.parent.get(i), A)]
      GLOBAL = ARRAYS.get(("", BASE[0]), ())
      PROOFS = LOCAL or GLOBAL
      if len(PROOFS) == 1 and PROOFS[0][0] < SITE.base[0]:
        SITE.byte_evidence = PROOFS[0][1]

  def boundary_context(SELF, SITE):
    if SITE.form != "byte arithmetic" or SITE.indexed:
      return
    A, B = SITE.address_span
    TAIL = SELF.values[B:B + 7]
    if TAIL[:1] == [")"]:
      TAIL = TAIL[1:]
    if (SITE.offset_text == "3" and SELF.values[A:A + 3] == ["(", "uptr", ")"]
        and (TAIL[:3] == ["&", "~", "3"] or TAIL[:6] == ["&", "~", "(", "uptr", ")", "3"])):
      SITE.byte_rule = "rounds a byte cursor up to a four-byte boundary"
    elif SITE.offset_text in {"BLK8032AB88_HEADER", "-BLK8032AB88_HEADER"}:
      SITE.byte_rule = "moves between the aligned heap header and payload"

  def apply_byte_rules(SELF, SITES):
    RULES = {}
    for SITE in SITES:
      TOKEN = SITE.token
      if TOKEN.file not in RULES:
        RULES[TOKEN.file] = byte_rules(Path(TOKEN.file))
      RULE = RULES[TOKEN.file].get(TOKEN.line)
      if RULE:
        SITE.byte_rule = RULE

  def cast(SELF, START, END):
    if START < 0 or SELF.values[START] != "(" or SELF.close.get(START) != END - 1:
      return ""
    PARTS = SELF.values[START + 1:END - 1]
    if not PARTS or PARTS[0] in CONTROL:
      return ""
    if all(WORD.fullmatch(P) or P in ("*", "::", "&", "(", ")", "[", "]", ",")
           or NUMBER.fullmatch(P) for P in PARTS):
      if "*" in PARTS and (PARTS[-1] in QUALIFIERS | {"*", ")", "]"}):
        return " ".join(PARTS)
      if all(WORD.fullmatch(P) for P in PARTS) and (
          PARTS[-1] in ADDRESS or re.fullmatch(r"(?:[usf](?:8|16|32|64)|int|long|short)", PARTS[-1])):
        return " ".join(PARTS)
    return ""

  def cast_before(SELF, INDEX):
    START = SELF.open.get(INDEX - 1, -1)
    return SELF.cast(START, INDEX), START

  def enclosing_cast(SELF, A, B):
    while A > 0 and SELF.close.get(A - 1) == B and SELF.values[A - 1] == "(":
      A, B = A - 1, B + 1
    TYPE, START = SELF.cast_before(A)
    if "*" in TYPE:
      return TYPE, START
    if A and SELF.values[A - 1] == ">":
      START = A - 2
      while START > 0 and (WORD.fullmatch(SELF.values[START]) or SELF.values[START] in ("*", "::")):
        START -= 1
      if SELF.values[max(0, START - 1):START + 1] in (["reinterpret_cast", "<"],
                                                        ["static_cast", "<"],
                                                        ["const_cast", "<"]):
        return " ".join(SELF.values[START + 1:A - 1]), START - 1
    return "", A

  def operand_start(SELF, END):
    if END <= 0:
      return END
    i = END - 1
    VALUE = SELF.values[i]
    if VALUE in (")", "]") and i in SELF.open:
      START = SELF.open[i]
      if START > 0 and SELF.values[START - 1] not in CONTROL:
        BEFORE = SELF.values[START - 1]
        if WORD.fullmatch(BEFORE) or BEFORE in (")", "]"):
          if VALUE == "]" or not SELF.cast(START, END):
            return SELF.operand_start(START)
      return START
    if i >= 2 and SELF.values[i - 1] in (".", "->", "::"):
      return SELF.operand_start(i - 1)
    return i

  def left_base(SELF, A, B):
    A, B = SELF.unwrap(A, B)
    CAST = SELF.cast(A, SELF.close.get(A, A) + 1)
    REST = [S for S in CAST.split() if S not in QUALIFIERS and S != "*"]
    if " ".join(REST) in ADDRESS and ("*" in CAST or REST[-1] not in BYTE):
      return (SELF.close[A] + 1, B), CAST
    if A > 0 and SELF.values[A - 1] == "&":
      A -= 1
    return (A, B), ""

  def conversion(SELF, BEGIN, END):
    A, B = BEGIN, END
    for _ in range(3):
      TYPE, START = SELF.enclosing_cast(A, B)
      if TYPE:
        return TYPE
      TYPE, START = SELF.cast_before(A)
      if not TYPE or "*" in TYPE:
        break
      A = START
    CONTAINER = SELF.parent.get(BEGIN)
    if CONTAINER is not None and SELF.values[CONTAINER] == "(":
      CLOSE = SELF.close.get(CONTAINER)
      if CLOSE is not None and END <= CLOSE and (
          (BEGIN > CONTAINER + 1 and SELF.values[BEGIN - 1] in ("+", "-"))
          or (END < CLOSE and SELF.values[END] in ("+", "-"))):
        TYPE, _ = SELF.cast_before(CONTAINER)
        if "*" in TYPE:
          return TYPE
    return ""

  def index_constant(SELF, A, B):
    A, B = SELF.unwrap(A, B)
    if B == A + 1 and NUMBER.fullmatch(SELF.values[A]):
      return A, False
    i = A
    while i < B:
      if NUMBER.fullmatch(SELF.values[i]) and (
          i == A and i + 1 < B and SELF.values[i + 1] == "+"
          or i == B - 1 and i > A and SELF.values[i - 1] == "+"):
        return i, True
      i = SELF.close.get(i, i) + 1
    return None, False

  def left_index(SELF, START):
    A = START
    while A > 1 and SELF.values[A - 1] in ("*", "<<") and SELF.values[A - 2] not in ("(", "[", ",", "="):
      A = SELF.operand_start(A - 1)
    if A > 1 and SELF.values[A - 1] == "+":
      return SELF.operand_start(A - 1), True
    return START, False

  def find(SELF):
    SITES = []
    MACRO_PARTS = set()
    for i, VALUE in enumerate(SELF.values):
      if VALUE != FIELD or i + 1 not in SELF.close:
        continue
      END = SELF.close[i + 1]
      ARGS = SELF.arguments(i + 2, END)
      if len(ARGS) != 3:
        raise ValueError(f"malformed offset marker at {SELF.tokens[i]}")
      BASE, ACCESS, OFFSET = (SELF.unwrap(*ARG) for ARG in ARGS)
      MACRO_PARTS.update(range(ACCESS[0], END))
      SITES.append(Site(SELF.tokens[i], SELF.functions[i], "M2C_FIELD", BASE, OFFSET,
                        SELF.expr(ACCESS), (i, END + 1), True, True,
                        SELF.conversion(i, END + 1), (i, END + 1)))
    for i, VALUE in enumerate(SELF.values):
      if i < 1 or i + 1 >= len(SELF.values) or i in MACRO_PARTS:
        continue
      if VALUE == "[" and i in SELF.close:
        END = SELF.close[i]
        A, INDEXED = SELF.index_constant(i + 1, END)
        if A is None:
          continue
        FORM, RIGHT, OFF = "subscript", END + 1, (A, A + 1)
      elif VALUE in ("+", "-"):
        A, B = SELF.unwrap(i + 1, SELF.close.get(i + 1, i + 1) + 1)
        if B - A != 1 or not (NUMBER.fullmatch(SELF.values[A])
                              or re.fullmatch(r"[A-Z_][A-Z_0-9]*", SELF.values[A])):
          continue
        if B < len(SELF.values) and SELF.values[B] in ("*", "/", "%", ".", "->", "[", "("):
          continue
        FORM, RIGHT, OFF = "byte arithmetic", SELF.close.get(i + 1, i + 1) + 1, (A, B)
        INDEXED = False
        if RIGHT + 2 < len(SELF.values) and SELF.values[RIGHT] == "+" and SELF.values[RIGHT + 2] in ("*", "<<"):
          RIGHT = SELF.close.get(RIGHT + 3, RIGHT + 3) + 1
          INDEXED = True
      else:
        continue
      if not (WORD.fullmatch(SELF.values[i - 1]) or NUMBER.fullmatch(SELF.values[i - 1])
              or FORM == "subscript" and SELF.values[i - 1].startswith('"')
              or SELF.values[i - 1] in (")", "]")):
        continue
      CONTAINER = SELF.parent.get(i)
      if CONTAINER is not None and CONTAINER > 0 and SELF.values[CONTAINER - 1] in {
          "sizeof", "__sizeof__", "__typeof__", "__builtin_offsetof", "__alignof__"}:
        continue
      START = SELF.operand_start(i)
      BASE_END = i
      if FORM != "subscript":
        LEFT, HAS_INDEX = SELF.left_index(START)
        if HAS_INDEX:
          INDEXED = True
          BASE_END = LEFT + 1
          while BASE_END < i and SELF.values[BASE_END] != "+":
            BASE_END = SELF.close.get(BASE_END, BASE_END) + 1
          START = LEFT
      CAST, CAST_AT = SELF.cast_before(START)
      if FORM != "subscript" and CAST and set(CAST.replace("*", "").split()) - QUALIFIERS <= ADDRESS:
        START = CAST_AT
      if FORM == "subscript" and SELF.close.get(START) != BASE_END - 1:
        BASE, BYTE_CAST = (START, BASE_END), ""
      else:
        BASE, BYTE_CAST = SELF.left_base(START, BASE_END)
      if FORM == "subscript" and not BYTE_CAST:
        FIRST = SELF.close.get(BASE[0], BASE[0]) + 1
        if FIRST < BASE[1] and SELF.cast(BASE[0], FIRST):
          BASE = (FIRST, BASE[1])
      OUTER, OUTER_AT = SELF.enclosing_cast(START, RIGHT)
      EXPLICIT = bool(BYTE_CAST) or "*" in OUTER
      if BASE[0] >= BASE[1] or SELF.values[BASE[0]] in CONTROL or SELF.values[BASE[0]] == FIELD:
        continue
      if FORM != "subscript" and not EXPLICIT and (
          not NUMBER.fullmatch(SELF.values[A]) or literal(SELF.values[A]) < 4):
        HELPER, INDEX, _ = SELF.enclosing_argument(START, RIGHT)
        BASE_TOKENS = SELF.values[slice(*SELF.unwrap(*BASE))]
        POOL = len(BASE_TOKENS) == 1 and BASE_TOKENS[0] in POOLS
        if not POOL and (HELPER not in ENDIAN_READS or INDEX != 0):
          continue
      if not SELF.functions[i] and not EXPLICIT:
        continue
      if FORM == "subscript" and not EXPLICIT and WORD.fullmatch(SELF.values[START]):
        PREVIOUS = START - 1
        while PREVIOUS >= 0 and SELF.values[PREVIOUS] in {"*", "&"}:
          PREVIOUS -= 1
        if PREVIOUS >= 0 and WORD.fullmatch(SELF.values[PREVIOUS]) and SELF.values[PREVIOUS] not in CONTROL:
          continue
      BEGIN, END = START, RIGHT
      while BEGIN > 0 and SELF.close.get(BEGIN - 1) == END:
        BEGIN, END = BEGIN - 1, END + 1
      if OUTER:
        BEGIN = OUTER_AT
      if BEGIN > 0 and SELF.values[BEGIN - 1] == "*":
        BEGIN -= 1
      CONVERSION = SELF.conversion(BEGIN, END) if FORM == "subscript" or OUTER else ""
      ACCESS = (OUTER if FORM != "subscript" else "") or (BYTE_CAST if "*" in BYTE_CAST else "")
      SITES.append(Site(SELF.tokens[i], SELF.functions[i], FORM, BASE, OFF,
                        ACCESS, (), bool(BYTE_CAST), EXPLICIT,
                        CONVERSION, (BEGIN, END), indexed=INDEXED, address_span=(START, RIGHT)))
      if VALUE == "-":
        SITES[-1].offset_text = "-" + SELF.values[A]

    SITES.sort(key=lambda S: S.token.start)
    ARRAYS = SELF.byte_initializers()
    for SITE in SITES:
      SITE.base_text = SELF.expr(SITE.base)
      SITE.offset_text = SITE.offset_text or SELF.expr(SITE.offset)
      SELF.byte_context(SITE, ARRAYS)
      SELF.boundary_context(SITE)
    SELF.apply_byte_rules(SITES)
    SELF.word_flows(SITES)
    return SITES

  def word_flows(SELF, SITES):
    USES = defaultdict(list)
    for i, VALUE in enumerate(SELF.values):
      if SELF.functions[i] and WORD.fullmatch(VALUE):
        if SELF.conversion(i, i + 1):
          USES[(SELF.functions[i], VALUE)].append(i)
    for SITE in SITES:
      A, B = SITE.expression
      while A > 0 and SELF.values[A - 1] == "(" and SELF.close.get(A - 1) == B:
        A, B = A - 1, B + 1
      if not SITE.conversion and A >= 2 and SELF.values[A - 1] == "=" and WORD.fullmatch(SELF.values[A - 2]):
        NAME = SELF.values[A - 2]
        for USE in USES[SITE.function, NAME]:
          if USE > B and not any(SELF.values[j:j + 2] == [NAME, "="] for j in range(B, USE)):
            SITE.conversion = f"local {NAME} is cast to a pointer"
            break
      if B < len(SELF.values) and SELF.values[B] == "=":
        i = B + 1
        while i in SELF.close and SELF.cast(i, SELF.close[i] + 1):
          i = SELF.close[i] + 1
        if i > B + 1:
          END = i
          while END < len(SELF.values) and SELF.values[END] not in {";", ",", ")", "}", "]"}:
            END = SELF.close.get(END, END) + 1
          if i < END:
            SITE.stored = (i, END)

  def suggestion_probes(SELF, PARAMETERS, GLOBALS, LOCALS):
    OUT = []
    DECLARED = set()
    for i, NAME in enumerate(SELF.values):
      FN = SELF.functions[i]
      if not FN and NAME in PARAMETERS and SELF.values[i + 1:i + 2] == ["("]:
        END = SELF.close[i + 1]
        if SELF.values[END + 1:END + 2] == ["{"]:
          for j, (A, B) in enumerate(SELF.arguments(i + 2, END)):
            if B > A and SELF.values[B - 1] in PARAMETERS[NAME]:
              PARAMETERS[NAME][SELF.values[B - 1]].add(j)
      if not FN:
        if NAME in GLOBALS and NAME not in DECLARED and SELF.values[i + 1:i + 2] in ([";"], ["["], ["="]):
          OUT.append((("global", NAME), SELF.tokens[i], "", (i, i + 1), ""))
          DECLARED.add(NAME)
        continue
      PREVIOUS = SELF.values[i - 1] if i else ""
      if (NAME in PARAMETERS and SELF.values[i + 1:i + 2] == ["("]
          and (not WORD.fullmatch(PREVIOUS) or PREVIOUS in CONTROL)):
        END = SELF.close[i + 1]
        ARGS = SELF.arguments(i + 2, END)
        for j, SPAN in enumerate(ARGS):
          OUT.append((("caller", NAME, j), SELF.tokens[i], FN, SPAN, ""))
        if ARGS:
          OWNER = SELF.allocation_owner(i, ARGS[0], END)
          if OWNER:
            OUT.append((("caller", NAME, 0), SELF.tokens[i], FN, ARGS[0], OWNER))
      if NAME not in LOCALS.get(FN, ()) and NAME not in GLOBALS:
        continue
      if SELF.values[i + 1:i + 2] == ["="] and SELF.values[i - 1] not in {".", "->"}:
        A = B = i + 2
        while B < len(SELF.values) and SELF.values[B] not in {";", ",", ")", "}", "]"}:
          B = SELF.close.get(B, B) + 1
        if A == B:
          continue
        EXPR = ""
        START, END = SELF.unwrap(A, B)
        if SELF.values[START] in ALLOCATORS and SELF.values[START + 1:START + 3] == ["(", "sizeof"]:
          SIZEOF = START + 3
          TYPE_END = SELF.close.get(SIZEOF, SIZEOF)
          TYPE_WORDS = SELF.values[SIZEOF + 1:TYPE_END]
          if TYPE_WORDS and all(WORD.fullmatch(W) for W in TYPE_WORDS):
            EXPR = "((%s *)0)" % " ".join(TYPE_WORDS)
        KEY = ("global", NAME) if NAME in GLOBALS else ("local", FN, NAME)
        OUT.append((KEY, SELF.tokens[i], FN, (A, B), EXPR))
    return OUT

  def allocation_owner(SELF, CALL, ARG, END):
    A, B = SELF.unwrap(*ARG)
    if B != A + 1 or not WORD.fullmatch(SELF.values[A]):
      return ""
    STORAGE = SELF.values[A]
    if SELF.values[CALL - 2:CALL] != [STORAGE, "="]:
      return ""
    START = CALL - 2
    while START > 0 and SELF.values[START - 1] not in {";", "{", "}"}:
      START -= 1
    PREFIX_WORDS = SELF.values[START:CALL - 2]
    if len(PREFIX_WORDS) < 5 or PREFIX_WORDS[1:3] != ["=", "("]:
      return ""
    DEST = PREFIX_WORDS[0]
    if not WORD.fullmatch(DEST) or DEST == STORAGE:
      return ""
    ALLOCATED = any(VALUE in ALLOCATORS and PREFIX_WORDS[j - 2:j] == [STORAGE, "="]
                    for j, VALUE in enumerate(PREFIX_WORDS[2:], 2))
    if not ALLOCATED:
      return ""
    STOP = END + 1
    while STOP < len(SELF.values) and SELF.values[STOP] not in {";", "}"}:
      STOP += 1
    TAIL = SELF.values[END + 1:STOP]
    if not re.search(r": \( void \) 0 , " + re.escape(STORAGE) + r" \)", " ".join(TAIL)):
      return ""
    return DEST

  def evidence_probes(SELF, PARAMETERS, GLOBALS, LOCALS):
    EVIDENCE = defaultdict(set)
    PROBES = {}
    for KEY, TOKEN, FN, SPAN, EXPR in SELF.suggestion_probes(PARAMETERS, GLOBALS, LOCALS):
      A, B = SELF.unwrap(*SPAN)
      while A in SELF.close and SELF.close[A] < B - 1:
        CAST_END = SELF.close[A] + 1
        TYPE = SELF.cast(A, CAST_END)
        if " ".join(W for W in TYPE.replace("*", "").split() if W not in QUALIFIERS) not in ADDRESS:
          break
        A, B = SELF.unwrap(CAST_END, B)
      if A >= B:
        continue
      SPAN = (A, B)
      if KEY[0] == "caller" and EXPR:
        LABEL = f"caller allocation assigned to {EXPR} via {SELF.expr(SPAN)}"
      elif EXPR or SELF.values[A] in ALLOCATORS:
        LABEL = f"allocation {SELF.expr(SPAN)}"
      else:
        LABEL = f"{KEY[0]} {SELF.expr(SPAN)}"
      PROBES[SPAN, EXPR] = Site(TOKEN, FN, "provenance", SPAN, (A, A + 1), probe_code=EXPR or SELF.code(SPAN))
      EVIDENCE[SPAN, EXPR].add((KEY, f"{TOKEN.file}:{TOKEN.line} {FN}: {LABEL}"))
    return [(PROBE, EVIDENCE[KEY]) for KEY, PROBE in PROBES.items()]

  def instrument(SELF, SITES, OMIT):
    CHANGES = []
    GLOBALS = []
    RANGES = []
    for i, SITE in enumerate(SITES):
      BASE = SITE.base
      OFFSET = "0" if SITE.probe_code else SELF.code(SITE.offset)
      if SITE.offset_text.startswith("-"):
        OFFSET = "-" + OFFSET
      TYPE = SITE.access
      DYNAMIC = f"__builtin_constant_p({OFFSET}) ? (long long)({OFFSET}) : -2147483647"
      PROBE = (f"typedef __typeof__(({SITE.probe_code or SELF.code(BASE)})) {PREFIX}base_{i}; "
               + (f"typedef __typeof__(( {TYPE} )0) {PREFIX}access_{i}; " if TYPE else "")
               + (f"typedef __typeof__(({SELF.code(SITE.stored)})) {PREFIX}stored_{i}; " if SITE.stored else "")
               + f"enum {{ {PREFIX}offset_{i} = ({DYNAMIC}) }}; ")
      if i in OMIT:
        PROBE = ""
      if SITE.wrapper:
        A, B = SITE.wrapper
        START, END = SELF.tokens[A].start, SELF.tokens[B - 1].end
        HEAD = f"(*({TYPE})((s8 *)("
        TAIL = f") + ({SELF.fragment(SITE.offset)})))"
      elif PROBE:
        START, END = SELF.tokens[BASE[0]].start, SELF.tokens[BASE[1] - 1].end
        HEAD, TAIL = "", ""
      else:
        continue
      LEFT, RIGHT = SELF.tokens[BASE[0]].start, SELF.tokens[BASE[1] - 1].end
      if PROBE and SITE.function:
        HEAD += "(({ " + PROBE + "0; }), ("
        TAIL = "))" + TAIL
      elif PROBE:
        GLOBALS.append((i, PROBE))
      if HEAD or TAIL:
        RANGES.append((START, END, LEFT, RIGHT, HEAD, TAIL))
    # the record type of a nested macro depends on the uninstrumented inner expression
    def expand(TEXT):
      while (MATCH := re.search(r"\b" + FIELD + r"\s*\((?!.*\b" + FIELD + r"\s*\()", TEXT)) is not None:
        START = MATCH.start()
        DEPTH, POS, ARGS, A = 0, MATCH.end(), [], MATCH.end()
        for M in TOKEN.finditer(TEXT, POS):
          T = M[0]
          if T in ("(", "[", "{"):
            DEPTH += 1
          if T in (")", "]", "}"):
            if DEPTH == 0:
              ARGS.append(TEXT[A:M.start()])
              POS = M.end()
              break
            DEPTH -= 1
          if T == "," and DEPTH == 0:
            ARGS.append(TEXT[A:M.start()])
            A = M.end()
        if len(ARGS) != 3:
          break
        BASE, TYPE, OFF = (A.strip()[1:-1] for A in ARGS)
        TEXT = TEXT[:START] + f"(*({TYPE})((s8 *)({BASE}) + ({OFF})))" + TEXT[POS:]
      return TEXT

    for START, END, LEFT, RIGHT, HEAD, TAIL in sorted(RANGES, key=lambda R: (R[0], -R[1])):
      if START < LEFT:
        HEAD += "\n" * SELF.text[START:LEFT].count("\n")
      if RIGHT < END:
        TAIL += "\n" * max(0, SELF.text[RIGHT:END].count("\n") - TAIL.count("\n"))
      CHANGES.append((START, LEFT, expand(HEAD), -(END - START)))
      CHANGES.append((RIGHT, END, TAIL, END - START))
    RESULT = []
    POS = 0
    for START, END, REPLACEMENT, ORDER in sorted(CHANGES, key=lambda C: (C[0], C[3])):
      if START < POS:
        continue
      RESULT.extend((SELF.text[POS:START], REPLACEMENT))
      POS = END
    RESULT.extend((SELF.text[POS:], "\n"))
    for INDEX, PROBE in GLOBALS:
      RESULT.append(f'# {INDEX + 1} "<port-offset-global>"\n{expand(PROBE)}\n')
    return "".join(RESULT)


def literal(TEXT):
  N = TEXT.rstrip("uUlL")
  return int(N, 16 if N.lower().startswith("0x") else 10)


class Dwarf:
  def __init__(SELF, TEXT):
    SELF.nodes = {}
    SELF.sites = defaultdict(dict)
    SELF.named_types = defaultdict(list)
    STACK = {}
    NODE = None
    for LINE in TEXT.splitlines():
      MATCH = DIE_HEADER.match(LINE)
      if MATCH:
        DEPTH, REF = int(MATCH[1]), int(MATCH[2], 16)
        NODE = None
        if MATCH[3]:
          PARENT = STACK.get(DEPTH - 1)
          NODE = SELF.nodes[REF] = Die(MATCH[3], PARENT)
          STACK[DEPTH] = REF
          if PARENT is not None:
            SELF.nodes[PARENT].children.append(REF)
        continue
      MATCH = DIE_ATTR.match(LINE)
      if MATCH and NODE is not None:
        NODE.attrs[MATCH[1]] = MATCH[2]
    for REF, NODE in SELF.nodes.items():
      NAME = SELF.name(REF)
      MATCH = MARKER.fullmatch(NAME)
      if MATCH:
        DICT = SELF.sites[int(MATCH[2])]
        DICT[MATCH[1]] = (SELF.integer(REF, "const_value") if MATCH[1] == "offset"
                          else SELF.ref(REF))
        if MATCH[1] == "base":
          DICT["function"] = SELF.function(REF)
      elif NAME and NODE.tag in RECORDS | {"typedef"}:
        SELF.named_types[NAME].append(REF)

  def ref(SELF, REF, ATTR="type"):
    MATCH = DIE_REF.search(SELF.attrs(REF).get(ATTR, ""))
    return int(MATCH[1], 16) if MATCH else None

  def attrs(SELF, REF):
    return SELF.nodes[REF].attrs if REF in SELF.nodes else {}

  def name(SELF, REF):
    NAME = SELF.attrs(REF).get("name", "")
    return NAME.rsplit("): ", 1)[-1]

  def tag(SELF, REF):
    return SELF.nodes[REF].tag if REF in SELF.nodes else ""

  def integer(SELF, REF, ATTR):
    VALUE = SELF.attrs(REF).get(ATTR, "")
    try:
      return int(VALUE, 0)
    except ValueError:
      return None

  def function(SELF, REF):
    while REF is not None:
      if SELF.tag(REF) == "subprogram":
        return SELF.name(REF) or SELF.name(SELF.ref(REF, "specification"))
      REF = SELF.nodes[REF].parent
    return ""

  def strip(SELF, REF):
    while SELF.tag(REF) in TYPE_WRAPPERS:
      REF = SELF.ref(REF)
    return REF

  def pointee(SELF, REF):
    PLAIN = SELF.strip(REF)
    return SELF.ref(PLAIN) if SELF.tag(PLAIN) in POINTERS | {"array_type"} else PLAIN

  def describe(SELF, REF):
    if REF is None:
      return "void"
    TAG, NAME = SELF.tag(REF), SELF.name(REF)
    if TAG in POINTERS:
      return SELF.describe(SELF.ref(REF)) + " *"
    if TAG == "array_type":
      return SELF.describe(SELF.ref(REF)) + "".join(f"[{N if N is not None else ''}]" for N in SELF.shape(REF))
    if TAG in ("const_type", "volatile_type", "restrict_type"):
      return TAG.removesuffix("_type") + " " + SELF.describe(SELF.ref(REF))
    return NAME or (f"<anonymous {TAG.removesuffix('_type')}>" if TAG else "<unknown>")

  def shape(SELF, REF):
    RANGES = [CHILD for CHILD in SELF.nodes[REF].children if SELF.tag(CHILD) == "subrange_type"]
    OUT = []
    for CHILD in RANGES:
      BOUND = SELF.integer(CHILD, "upper_bound")
      COUNT = SELF.integer(CHILD, "count")
      OUT.append(BOUND + 1 if BOUND is not None else COUNT)
    return OUT

  def size(SELF, REF):
    REF = SELF.strip(REF)
    SIZE = SELF.integer(REF, "byte_size")
    if SIZE is None and SELF.tag(REF) == "array_type":
      SIZE = SELF.size(SELF.ref(REF))
      for COUNT in SELF.shape(REF):
        if SIZE is None or COUNT is None:
          return None
        SIZE *= COUNT
    return SIZE

  def pointer_kind(SELF, REF):
    if REF is None:
      return ""
    NAME, TAG = SELF.name(REF), SELF.tag(REF)
    if NAME.startswith(("PortP32_", "PortBP32_")):
      return "32-bit game address slot"
    if NAME in {"uptr", "sptr", "uintptr_t", "intptr_t", "ProcWord"}:
      return "pointer-width word"
    if TAG in TYPE_WRAPPERS | {"array_type"}:
      return SELF.pointer_kind(SELF.ref(REF))
    if TAG in POINTERS:
      return "pointer"
    return ""

  def layout(SELF, REF, LIMIT, START=0, PATH="", DEPTH=0):
    REF0, REF = REF, SELF.strip(REF)
    SIZE, TAG = SELF.size(REF), SELF.tag(REF)
    if START >= LIMIT or DEPTH >= 20:
      return []
    KIND = SELF.pointer_kind(REF0)
    if TAG in RECORDS and not KIND:
      MEMBERS = []
      for CHILD in SELF.nodes[REF].children:
        CHILD_TAG = SELF.tag(CHILD)
        if CHILD_TAG not in {"member", "inheritance"} or SELF.attrs(CHILD).get("declaration"):
          continue
        LOCATION = SELF.integer(CHILD, "data_member_location")
        BIT = SELF.integer(CHILD, "data_bit_offset")
        IF_UNION = 0 if TAG == "union_type" else None
        OFFSET = LOCATION if LOCATION is not None else BIT // 8 if BIT is not None else IF_UNION
        NAME = SELF.name(CHILD) or SELF.name(SELF.ref(CHILD)) if CHILD_TAG == "inheritance" else SELF.name(CHILD)
        SUBPATH = ".".join(P for P in (PATH, NAME) if P)
        if OFFSET is None:
          MEMBERS.append((START, None, SUBPATH, "unknown member offset"))
        elif SELF.integer(CHILD, "bit_size") is not None:
          WIDTH = SELF.integer(CHILD, "bit_size")
          OLD = SELF.integer(CHILD, "bit_offset")
          BIT_POS = BIT if BIT is not None else OFFSET * 8 + (OLD or 0)
          if START + OFFSET < LIMIT:
            MEMBERS.append((START + OFFSET, 0, SUBPATH, f"bit {BIT_POS} width {WIDTH}"))
        else:
          MEMBERS.extend(SELF.layout(SELF.ref(CHILD), LIMIT, START + OFFSET, SUBPATH, DEPTH + 1))
      if MEMBERS or SIZE is not None:
        return MEMBERS
    if TAG == "array_type" and SELF.tag(SELF.strip(SELF.ref(REF))) in RECORDS and not KIND:
      CHILD = SELF.ref(REF)
      STEP = SELF.size(CHILD)
      if STEP and SIZE is not None:
        return [M for i in range(min(SIZE // STEP, (LIMIT - START + STEP - 1) // STEP))
                for M in SELF.layout(CHILD, LIMIT, START + i * STEP, f"{PATH}[{i}]", DEPTH + 1)]
    return [(START, SIZE, PATH, KIND or SELF.describe(REF))]


def diagnostic(TEXT):
  for LINE in TEXT.splitlines():
    if "error:" in LINE:
      return LINE.strip()
  return TEXT.strip().split("\n")[0]


def compile_unit(FLAGS, UNIT, TMP, HOST, SCAN, SITES):
  if not SITES:
    return Dwarf(""), ""
  OMIT = set()
  OBJ = TMP / ("host.o" if HOST else "native.o")
  LAST_ERROR = ""
  for _ in range(3):
    TEXT = SCAN.instrument(SITES, OMIT)
    WARN = ["-Wno-error=incompatible-pointer-types", "-Wno-error=int-conversion"] if FLAGS[0] == "gcc" else []
    C = command(FLAGS + WARN + ["-fpreprocessed", "-w", "-c", "-O0",
                         "-g", "-gdwarf-4", "-fno-eliminate-unused-debug-types",
                         "-fkeep-inline-functions", "-fkeep-static-functions", "-o", str(OBJ), "-"], TEXT)
    if C.returncode == 0:
      DUMP = command(["readelf", "--debug-dump=info", str(OBJ)])
      OBJ.unlink()
      if DUMP.returncode:
        raise ValueError(diagnostic(DUMP.stderr))
      return Dwarf(DUMP.stdout), LAST_ERROR
    LAST_ERROR = diagnostic(C.stderr)
    ERRORS = {(M[1], int(M[2])) for M in re.finditer(r"^([^\n]+?):(\d+):\d+: error:", C.stderr, re.M)}
    BAD = {i for i, SITE in enumerate(SITES) if (SITE.token.file, SITE.token.line) in ERRORS}
    BAD.update(LINE - 1 for FILE, LINE in ERRORS if FILE == "<port-offset-global>")
    if not BAD - OMIT:
      break
    OMIT.update(BAD)
  if OBJ.exists():
    OBJ.unlink()
  return Dwarf(""), LAST_ERROR


def scan_unit(UNIT, HOST, SDK, TMP, IS_CPP):
  FLAGS = flags(IS_CPP, HOST, SDK, TMP.parent)
  PP = command(FLAGS + ["-E", UNIT])
  if PP.returncode:
    return None, [], Dwarf(""), diagnostic(PP.stderr)
  SCAN = Source(PP.stdout, UNIT)
  SITES = SCAN.find()
  VIEW, ERROR = compile_unit(FLAGS, UNIT, TMP, HOST, SCAN, SITES)
  return SCAN, SITES, VIEW, ERROR


def named_native(NATIVE, NAME):
  TYPES = {NATIVE.strip(REF) for REF in NATIVE.named_types.get(NAME, ())}
  COMPLETE = {REF for REF in TYPES if NATIVE.size(REF) is not None}
  return next(iter(COMPLETE)) if len(COMPLETE) == 1 else None


def compare_layout(HOST, BASE, NATIVE, REF, OFFSET, WIDTH, NATIVE_OFFSET, NATIVE_WIDTH):
  HS, NS = HOST.size(BASE), NATIVE.size(REF)
  SIZES = f"gcc m32/m64 record sizes {NS}/{HS}"
  if OFFSET is None or WIDTH is None or NATIVE_OFFSET is None or NATIVE_WIDTH is None:
    return "untyped", f"{SIZES}, access range is unproved"
  if OFFSET != NATIVE_OFFSET or WIDTH != NATIVE_WIDTH:
    return "widened", (f"{SIZES}, byte range m32 {NATIVE_OFFSET:#x}+{NATIVE_WIDTH} "
                        f"and m64 {OFFSET:#x}+{WIDTH}")
  if OFFSET < 0 or HS is None or NS is None or OFFSET + WIDTH > min(HS, NS):
    if OFFSET >= 0 and HS is not None and NS is not None and HS != NS:
      return "widened", f"{SIZES}, access at {OFFSET:#x}+{WIDTH} exceeds the smaller layout"
    return "untyped", f"{SIZES}, access at {OFFSET:#x}+{WIDTH} lacks a proven object range"
  LIMIT = OFFSET + WIDTH
  NL, HL = NATIVE.layout(REF, LIMIT), HOST.layout(BASE, LIMIT)
  for LAYOUT in (NL, HL):
    if any(SIZE is None for _, SIZE, _, _ in LAYOUT):
      return "untyped", f"{SIZES}, incomplete member layout through {LIMIT:#x}"
  for START, SIZE, NAME, TYPE in HL:
    if TYPE in {"32-bit game address slot", "pointer-width word", "pointer"} and START <= OFFSET:
      if TYPE == "32-bit game address slot" or (START, SIZE, NAME, TYPE) not in NL:
        return "widened", f"{SIZES}, {NAME or '<element>'} is a {TYPE} at host {START:#x}+{SIZE}"
  # the compared prefix includes member boundaries, but native and aurora scalar spellings can differ
  def positions(LAYOUT):
    return {(POS, SIZE, NAME, TYPE if TYPE.startswith("bit ") else "")
            for POS, SIZE, NAME, TYPE in LAYOUT}
  BEFORE, AFTER = positions(NL), positions(HL)
  if BEFORE != AFTER:
    OLD = sorted(BEFORE - AFTER)
    NEW = sorted(AFTER - BEFORE)
    def describe(MEMBERS):
      return ", ".join(f"{NAME or '<element>'}@{POS:#x}+{SIZE}" for POS, SIZE, NAME, _ in MEMBERS[:2]) or "none"
    return "widened", f"{SIZES}, first differing members m32 {describe(OLD)} and m64 {describe(NEW)}"
  if any(OFFSET <= POS < LIMIT and TYPE.startswith("bit ") for POS, _, _, TYPE in HL):
    return "untyped", f"{SIZES}, the access overlaps endian-dependent bit fields"
  return "safe", f"{SIZES}, identical member ranges through byte {LIMIT - 1:#x}"


def site_key(SITE):
  return SITE.token.file, SITE.token.line, SITE.form, SITE.base_text, SITE.offset_text


def pool_extents(INVENTORY, SKIP):
  RANGES = defaultdict(list)
  for UNIT, SECTIONS in read_splits(CONFIG / "splits.txt").items():
    for SECTION, (START, END) in SECTIONS.items():
      if SECTION in POOL_SECTIONS:
        RANGES[SECTION].append((START, END, UNIT))
  for ITEMS in RANGES.values():
    ITEMS.sort()
  GENERATED = {}
  if INVENTORY.exists():
    with INVENTORY.open(encoding="utf-8", newline="") as FILE:
      GENERATED = {R["symbol"]: R for R in csv.DictReader(FILE, delimiter="\t")}
  DEFINED = defaultdict(set)
  for PATH in map(Path, game_sources()):
    if PATH.as_posix() in SKIP:
      continue
    SOURCE = PATH.read_text(errors="replace")
    if POOL_DEFINITION.search(SOURCE):
      for NAME, SIZE in POOL_DEFINITION.findall(host_text(SOURCE, bool(CPP.search(SOURCE)))):
        DEFINED[NAME].add((int(SIZE, 0), PATH.as_posix()))
  EXTENTS = {}
  for NAME, (SECTION, ADDRESS, SIZE) in POOLS.items():
    RANGES_IN_SECTION = RANGES[SECTION]
    PREV = bisect_right(RANGES_IN_SECTION, (ADDRESS, sys.maxsize, "")) - 1
    OWNER = None
    if PREV >= 0 and ADDRESS < RANGES_IN_SECTION[PREV][1]:
      _, END, OWNER = RANGES_IN_SECTION[PREV]
      SIZE = min(SIZE, END - ADDRESS)
    PROP = GENERATED.get(NAME)
    if len(DEFINED[NAME]) == 1:
      LENGTH, SOURCE = next(iter(DEFINED[NAME]))
      EXTENTS[NAME] = (LENGTH, f"source array {NAME} in {SOURCE}")
    elif PROP and PROP["section"] == SECTION and (OWNER is None or PROP["dtk unit"] == OWNER):
      EXTENTS[NAME] = (min(SIZE, int(PROP["size"], 0)), f"dtk object {NAME} in {PROP['dtk unit']}")
    elif SIZE:
      EXTENTS[NAME] = (SIZE, f"dtk object {NAME}" + (f" in {OWNER}" if OWNER else ""))
  return EXTENTS


def classify(HOST, P, NATIVE, N, SITE, ERROR, POOLS):
  BASE_TYPE, ACCESS_CAST = P.get("base"), P.get("access")
  if BASE_TYPE is None:
    if not SITE.explicit and SITE.form != "M2C_FIELD":
      return None
    CLASS = "pointer" if SITE.access.count("*") >= 2 else "untyped"
    return "<unresolved>", SITE.access, SITE.offset_text, SITE.offset_text, CLASS, (
      f"gcc host expression probe unavailable ({ERROR or 'no debug type'})")
  BASE = HOST.pointee(BASE_TYPE)
  BASE_TAG = HOST.tag(HOST.strip(BASE_TYPE))
  if BASE_TAG not in POINTERS | {"array_type"} and not SITE.explicit:
    return None
  BASE_NAME = HOST.describe(BASE_TYPE)
  ACCESS_TYPE = HOST.pointee(ACCESS_CAST) if ACCESS_CAST is not None else BASE
  ACCESS_NAME = HOST.describe(ACCESS_TYPE)
  KIND = HOST.pointer_kind(ACCESS_TYPE)
  BYTE_BASE = HOST.describe(HOST.strip(BASE)) in BYTE or HOST.describe(BASE) in BYTE
  RAW_WORD = bool(SITE.conversion) and HOST.size(BASE) == 4 and not HOST.pointer_kind(BASE)
  INTEGER_ADDRESS = BASE_TAG == "base_type" and bool(SITE.access)
  if not (SITE.byte_scaled or BYTE_BASE or RAW_WORD or INTEGER_ADDRESS):
    return None
  NUM = P.get("offset")
  if NUM == -2147483647:
    NUM = None
    if SITE.form != "M2C_FIELD":
      return None
  if NUM is None and NUMBER.fullmatch(SITE.offset_text):
    NUM = literal(SITE.offset_text)
  NATIVE_NUM = N.get("offset", NUM)
  if NATIVE_NUM == -2147483647:
    NATIVE_NUM = None
  NATIVE_BASE = NATIVE.pointee(N.get("base"))
  if NATIVE_BASE is None or HOST.describe(BASE) != NATIVE.describe(NATIVE_BASE):
    NATIVE_BASE = named_native(NATIVE, HOST.describe(BASE))
  if BASE_TAG == "array_type":
    BASE = HOST.strip(BASE_TYPE)
    if NATIVE.tag(NATIVE.strip(N.get("base"))) == "array_type":
      NATIVE_BASE = NATIVE.strip(N.get("base"))
  NATIVE_ACCESS = NATIVE.pointee(N.get("access", N.get("base")))
  WIDTH = HOST.size(ACCESS_TYPE)
  NATIVE_WIDTH = NATIVE.size(NATIVE_ACCESS)
  if NATIVE_WIDTH is None and WIDTH is not None and not KIND and ACCESS_NAME not in {"long int", "long unsigned int"}:
    NATIVE_WIDTH = WIDTH
  STEP = 1 if SITE.byte_scaled or INTEGER_ADDRESS else HOST.size(HOST.pointee(BASE_TYPE))
  NATIVE_STEP = 1 if SITE.byte_scaled or INTEGER_ADDRESS else NATIVE.size(NATIVE.pointee(N.get("base")))
  HOFF = NUM * STEP if NUM is not None and STEP is not None else None
  NOFF = NATIVE_NUM * NATIVE_STEP if NATIVE_NUM is not None and NATIVE_STEP is not None else None
  if HOFF is not None and NOFF is None and (SITE.byte_scaled or INTEGER_ADDRESS):
    NOFF = HOFF

  STORED = "stores a pointer through an integer cast" if HOST.tag(HOST.strip(P.get("stored"))) in POINTERS else ""
  POINTER = KIND or ((SITE.conversion or STORED) if WIDTH in (4, 8) or SITE.endian else "")
  if BYTE_BASE and SITE.form == "byte arithmetic" and not SITE.endian and (
      SITE.base_text in POOLS):
    LENGTH, PROOF = POOLS.get(SITE.base_text, (0, ""))
    HOST_SIZE = HOST.size(BASE) if BASE_TAG == "array_type" else None
    if HOST_SIZE is not None:
      LENGTH = min(LENGTH, HOST_SIZE)
    OFFSET = hex(NOFF) if NOFF is not None else SITE.offset_text
    HOST_OFFSET = hex(HOFF) if HOFF is not None else SITE.offset_text
    if HOFF is None or not 0 <= HOFF < LENGTH:
      EVIDENCE = (f"offset {HOST_OFFSET} outside {PROOF} ({LENGTH:#x} bytes)" if PROOF
                  else f"no dtk object extent for {SITE.base_text}")
      return BASE_NAME, ACCESS_NAME, OFFSET, HOST_OFFSET, "pointer", EVIDENCE
    if WIDTH == 1 and not POINTER:
      USE = f"{SITE.byte_evidence}. " if SITE.byte_evidence else ""
      return (BASE_NAME, ACCESS_NAME, OFFSET, HOST_OFFSET, "bytes",
              f"{USE}offset {HOST_OFFSET} inside {PROOF} ({LENGTH:#x} bytes)")
  if BYTE_BASE and WIDTH == 1 and not POINTER and SITE.byte_evidence and (
      SITE.endian or SITE.form == "subscript" or BASE_TAG == "array_type"):
    OFFSET = hex(NOFF) if NOFF is not None else SITE.offset_text
    HOST_OFFSET = hex(HOFF) if HOFF is not None else SITE.offset_text
    ACCESS_NAME = f"be{SITE.endian} from bytes" if SITE.endian else ACCESS_NAME
    return BASE_NAME, ACCESS_NAME, OFFSET, HOST_OFFSET, "bytes", SITE.byte_evidence
  if BASE_TAG == "array_type" or HOST.tag(HOST.strip(BASE)) in RECORDS:
    CLASS, EVIDENCE = compare_layout(HOST, BASE, NATIVE, NATIVE_BASE, HOFF, WIDTH, NOFF, NATIVE_WIDTH)
    if SITE.indexed and (SITE.form != "subscript" or BASE_TAG != "array_type" or SITE.explicit):
      if CLASS == "safe":
        CLASS = "untyped"
      EVIDENCE = "indexed access, constant component only, " + EVIDENCE
    if CLASS == "widened" or CLASS == "safe" and not POINTER:
      return BASE_NAME, ACCESS_NAME, hex(NOFF) if NOFF is not None else SITE.offset_text, (
        hex(HOFF) if HOFF is not None else SITE.offset_text), CLASS, EVIDENCE
  else:
    EVIDENCE = "base expression does not name an object record"
  if SITE.byte_rule and not POINTER:
    CLASS, EVIDENCE = "bytes", SITE.byte_rule
  else:
    CLASS = "pointer" if POINTER else "untyped"
  return (BASE_NAME, ACCESS_NAME, hex(NOFF) if NOFF is not None else SITE.offset_text,
          hex(HOFF) if HOFF is not None else SITE.offset_text, CLASS,
          str(POINTER) if POINTER else EVIDENCE)


def unit_inventory(UNIT, SDK, JOBS_TMP, POOLS):
  CPP_MODE = bool(CPP.search(Path(UNIT).read_text(errors="replace")))
  with TemporaryDirectory(prefix="unit-", dir=JOBS_TMP) as NAME:
    TMP = Path(NAME)
    SCAN, SITES, HOST, ERROR = scan_unit(UNIT, True, SDK, TMP, CPP_MODE)
    if SCAN is None:
      raise ValueError(f"{UNIT}: Aurora preprocessing failed: {ERROR}")
    if SITES:
      _, NSITES, NATIVE, NERROR = scan_unit(UNIT, False, SDK, TMP, CPP_MODE)
    else:
      NSITES, NATIVE, NERROR = [], Dwarf(""), ""
    BINS = defaultdict(deque)
    for i, SITE in enumerate(NSITES):
      BINS[site_key(SITE)].append(NATIVE.sites.get(i, {}))
    ROWS = []
    for i, SITE in enumerate(SITES):
      P = HOST.sites.get(i, {})
      MATCHES = BINS[site_key(SITE)]
      INFO = classify(HOST, P, NATIVE, MATCHES.popleft() if MATCHES else {}, SITE, ERROR, POOLS)
      if INFO is None:
        continue
      BASE, ACCESS, OFF, HOFF, CLASS, EVIDENCE = INFO
      T = SITE.token
      ROWS.append((UNIT, T.file, P.get("function") or SITE.function or "<file scope>", T.line, T.column,
                   SITE.form, SITE.base_text, BASE, OFF, HOFF, ACCESS, CLASS, EVIDENCE))
    PROCS = {}
    for LINES in SCAN.lines.values():
      for MATCH in PROC_DEF.finditer("".join(LINES)):
        LABEL = re.search(r'"([^"]+)"', MATCH[2])
        PROCS[MATCH[1]] = (LABEL[1] if LABEL else MATCH[1], {N for N in re.findall(r"\b[A-Za-z_]\w*\b", MATCH[2])
                           if N in FUNCTIONS or HOST_FUNCTION.fullmatch(N)})
    return ROWS, SCAN.calls, PROCS, bool(ERROR), bool(NERROR)


def unit_suggestions(UNIT, SDK, JOBS_TMP, PARAMETERS, GLOBALS, LOCALS):
  TEXT = Path(UNIT).read_text(errors="replace")
  if not LOCALS and not (set(re.findall(r"\b[A-Za-z_]\w*\b", TEXT)) & (PARAMETERS.keys() | GLOBALS)):
    return {}, {}
  PARAMETERS = {FN: {NAME: set() for NAME in NAMES} for FN, NAMES in PARAMETERS.items()}
  with TemporaryDirectory(prefix="suggest-", dir=JOBS_TMP) as NAME:
    TMP = Path(NAME)
    FLAGS = flags(bool(CPP.search(TEXT)), True, SDK, TMP.parent)
    PP = command(FLAGS + ["-E", UNIT])
    if PP.returncode:
      return {}, {}
    SCAN = Source(PP.stdout, UNIT)
    PROBES = SCAN.evidence_probes(PARAMETERS, GLOBALS, LOCALS)
    SITES = SCAN.find()
    VIEW, _ = compile_unit(FLAGS, UNIT, TMP, True, SCAN, SITES + [SITE for SITE, _ in PROBES])
    FOUND = defaultdict(set)
    for i, (_, LABELS) in enumerate(PROBES, len(SITES)):
      TYPE = VIEW.sites.get(i, {}).get("base")
      RECORD = VIEW.pointee(TYPE)
      RECORD_NAME = ""
      if VIEW.tag(VIEW.strip(RECORD)) in RECORDS:
        while VIEW.tag(RECORD) in {"const_type", "volatile_type", "restrict_type"}:
          RECORD = VIEW.ref(RECORD)
        RECORD_NAME = VIEW.describe(RECORD)
      for KEY, LABEL in LABELS:
        if RECORD_NAME or KEY[0] == "caller":
          FOUND[KEY].add((RECORD_NAME, LABEL))
    return PARAMETERS, FOUND


def suggest(ROWS, UNITS, SDK, TMP, POOL, PROCS):
  def needs_record(ROW):
    BASE = ROW[7].split("[", 1)[0].rstrip(" *")
    BASE = " ".join(W for W in BASE.split() if W not in QUALIFIERS)
    return ROW[11] == "untyped" or (ROW[11] in RISKS and BASE in ADDRESS)

  GROUPS = Counter((ROW[0], ROW[2], ROW[6], ROW[7]) for ROW in ROWS if needs_record(ROW))
  PARAMETERS, GLOBAL_BASES, LOCALS = defaultdict(set), set(), defaultdict(lambda: defaultdict(set))

  def base_identifier(BASE):
    MATCH = re.fullmatch(r"(?:\( (?:(?:const|volatile) )?[A-Za-z_]\w* \* \) )?([A-Za-z_]\w*)", BASE)
    return MATCH[1] if MATCH else ""

  for UNIT, FN, BASE, _ in GROUPS:
    NAME = base_identifier(BASE)
    if NAME in GLOBALS:
      GLOBAL_BASES.add(NAME)
    elif NAME:
      LOCALS[UNIT][FN].add(NAME)
      PARAMETERS[FN].add(NAME)
  OWNERS, FOUND = defaultdict(set), defaultdict(set)
  for PARAMS, EVIDENCE in POOL.map(
      lambda U: unit_suggestions(U, SDK, TMP, PARAMETERS, GLOBAL_BASES, LOCALS.get(U, {})), UNITS):
    for FN, NAMES in PARAMS.items():
      for NAME, INDICES in NAMES.items():
        OWNERS[FN, NAME].update(INDICES)
    for KEY, ITEMS in EVIDENCE.items():
      FOUND[KEY].update(ITEMS)
  SCRIPTS = defaultdict(set)
  for SCRIPT, (NAME, FUNCTIONS) in PROCS.items():
    for FN in FUNCTIONS:
      SCRIPTS[FN].add(f"{NAME} ({SCRIPT})")
  RESULT = []
  for (UNIT, FN, BASE, STATIC), COUNT in GROUPS.most_common():
    NAME = base_identifier(BASE)
    OPTIONS = FOUND["global", NAME] | FOUND["local", FN, NAME]
    for INDEX in OWNERS[FN, NAME]:
      OPTIONS |= FOUND["caller", FN, INDEX]
    RECORDS_FOUND = sorted({RECORD for RECORD, _ in OPTIONS if RECORD})
    DETAILS = sorted({LABEL for _, LABEL in OPTIONS})
    if SCRIPTS[FN]:
      DETAILS.append("process callback for " + ", ".join(sorted(SCRIPTS[FN])))
    RESULT.append((COUNT, UNIT, FN, BASE, STATIC, ", ".join(RECORDS_FOUND),
                   " | ".join(DETAILS) or "no typed source expression found"))
  return RESULT


def read_trace(PATH):
  if not PATH.is_file():
    return set()
  with PATH.open(errors="replace") as INPUT:
    return {MATCH[1] for LINE in INPUT if (MATCH := PROC_START.search(LINE))}


def rank(ROWS, CALLS, PROCS, TRACE):
  RULES = (
    (re.compile("report|save|card|mc(load|write|read|create)|suspend", re.I), 0, "chapter report or save"),
    (re.compile("battle|combat|berserk|attack|btl", re.I), 1, "battle and combat"),
    (re.compile("map|phase|(?:^|_)ai|mu(move|wait)|unit|itemdrop", re.I), 1, "chapter 1 or 2 map"),
    (re.compile("bases|base|prepar|deploy|sortie", re.I), 2, "base or preparation"),
  )
  BEST = {}
  QUEUE = deque()
  for SCRIPT, (NAME, FUNCS) in sorted(PROCS.items()):
    MATCH = next(((LEVEL, GROUP) for PATTERN, LEVEL, GROUP in RULES if PATTERN.search(NAME)), None)
    if SCRIPT in TRACE or MATCH:
      LEVEL, GROUP = MATCH or (3, "other observed process")
      SOURCE = f"{GROUP}, {NAME} ({SCRIPT}, {'observed' if SCRIPT in TRACE else 'source'})"
      for FN in sorted(FUNCS):
        QUEUE.append((FN, 0, LEVEL, SOURCE, FN))
  while QUEUE:
    FN, DEPTH, LEVEL, REASON, ROOT_FN = QUEUE.popleft()
    KEY = (LEVEL + DEPTH, DEPTH, LEVEL, REASON, ROOT_FN)
    if FN in BEST and BEST[FN] <= KEY:
      continue
    BEST[FN] = KEY
    if DEPTH < 4:
      for CALLEE in sorted(CALLS.get(FN, ())):
        QUEUE.append((CALLEE, DEPTH + 1, LEVEL, REASON, ROOT_FN))
  PRIORITY = {"widened": 0, "pointer": 1, "untyped": 2}
  RANKED = []
  for ROW in ROWS:
    CLASS, FN = ROW[11], ROW[2]
    if CLASS not in RISKS:
      continue
    SCORE, DEPTH, LEVEL, CAUSE, ROOT_FN = BEST.get(
      FN, (20, 0, 20, "no short direct call path from a chapter process", ""))
    REASON = (f"{CAUSE}, callback {ROOT_FN}, {DEPTH} direct call edges" if ROOT_FN else CAUSE)
    RANKED.append(((SCORE, DEPTH, PRIORITY[CLASS], ROW[0], ROW[3], ROW[4]), REASON, ROW))
  return [(i, REASON, *ROW) for i, (_, REASON, ROW) in enumerate(sorted(RANKED), 1)]


def write_tsv(PATH, HEADER, ROWS):
  with PATH.open("w", encoding="utf-8", newline="") as FILE:
    TSV = csv.writer(FILE, delimiter="\t", lineterminator="\n")
    TSV.writerow(HEADER)
    TSV.writerows(ROWS)


def main():
  P = argparse.ArgumentParser(description=__doc__)
  P.add_argument("--check", action="store_true", help="compare risk counts to baseline.tsv without writing reports")
  P.add_argument("--suggest", action="store_true", help="write candidate record types and their source evidence")
  P.add_argument("--out", type=Path, default=OUTPUT)
  P.add_argument("--scratch", type=Path, default=SCRATCH)
  P.add_argument("--aurora", type=Path, default=AURORA)
  P.add_argument("--jobs", type=int, default=min(12, os.process_cpu_count() or 1))
  P.add_argument("--trace", type=Path, default=Path("build/offsets/play.log"))
  P.add_argument("units", nargs="*", help="only inventory these source files")
  O = P.parse_args()
  CALLS, PROCS = defaultdict(set), {}
  ROWS = []
  os.chdir(ROOT)
  if O.jobs < 1:
    P.error("--jobs must be positive")
  if O.suggest and O.check:
    P.error("--suggest and --check cannot be combined")
  if not (O.aurora / "include/dolphin/types.h").is_file():
    P.error(f"Aurora headers are missing at {O.aurora}")
  SKIP = {P for P in Path("port/skip_units.txt").read_text().splitlines() if P.startswith("src/")}
  FUNCTIONS.update(game_functions())
  for NAME, SECTION, ADDRESS, ATTRS in symbol_rows():
    if "type:object" not in ATTRS:
      continue
    GLOBALS.add(NAME)
    SIZE = re.search(r"\bsize:0x([\da-fA-F]+)", ATTRS)
    if SECTION in POOL_SECTIONS and SIZE:
      POOLS[NAME] = SECTION, ADDRESS, int(SIZE[1], 16)
  EXTENTS = pool_extents(Path("build/port_data/inventory.tsv"), SKIP)
  UNITS = [U for U in O.units or game_sources() if U not in SKIP]
  O.scratch.mkdir(parents=True, exist_ok=True)
  HOST_ERRORS = NATIVE_ERRORS = 0
  with TemporaryDirectory(prefix="offsets-", dir=O.scratch) as NAME:
    TMP = Path(NAME)
    HEADER = TMP / "m2c/m2c_macros.h"
    HEADER.parent.mkdir()
    HEADER.write_text('#include_next "m2c/m2c_macros.h"\n#undef M2C_FIELD\n'
                      f'#define M2C_FIELD(E, T, O) {FIELD}((E), (T), (O))\n')
    with ThreadPoolExecutor(O.jobs) as POOL:
      for RESULTS in POOL.map(lambda U: unit_inventory(U, O.aurora, TMP, EXTENTS), UNITS):
        SITES, EDGES, PROC, HOST_ERROR, NATIVE_ERROR = RESULTS
        ROWS.extend(SITES)
        for FUNCTION_NAME, CALLEES in EDGES.items():
          CALLS[FUNCTION_NAME].update(CALLEES)
        PROCS.update(PROC)
        HOST_ERRORS += HOST_ERROR
        NATIVE_ERRORS += NATIVE_ERROR
      if O.suggest:
        SUGGESTIONS = suggest(ROWS, UNITS, O.aurora, TMP, POOL, PROCS)
  COUNTS = Counter(ROW[11] for ROW in ROWS)
  print(f"{len(UNITS)} units, {len(ROWS)} sites, " + ", ".join(f"{K} {COUNTS[K]}" for K in CLASSES))
  if HOST_ERRORS or NATIVE_ERRORS:
    print(f"probe diagnostics in {HOST_ERRORS} Aurora units and {NATIVE_ERRORS} native-width units")
  if O.check:
    with (O.out / "baseline.tsv").open(encoding="utf-8", newline="") as FILE:
      BASELINE = {R["class"]: int(R["count"]) for R in csv.DictReader(FILE, delimiter="\t")}
    BAD = [C for C in RISKS if COUNTS[C] > BASELINE[C]]
    for CLASS in BAD:
      print(f"{CLASS}: {COUNTS[CLASS]} exceeds baseline {BASELINE[CLASS]}", file=sys.stderr)
    return bool(BAD)
  O.out.mkdir(parents=True, exist_ok=True)
  write_tsv(O.out / "sites.tsv", COLUMNS, ROWS)
  write_tsv(O.out / "summary.tsv", ("class", "count"), ((C, COUNTS[C]) for C in CLASSES))
  write_tsv(O.out / "ranked.tsv", ("rank", "reason", *COLUMNS), rank(ROWS, CALLS, PROCS, read_trace(O.trace)))
  if O.suggest:
    write_tsv(O.out / "suggestions.tsv", ("sites", "unit", "function", "base expression", "base type",
                                         "candidate records", "evidence"), SUGGESTIONS)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
