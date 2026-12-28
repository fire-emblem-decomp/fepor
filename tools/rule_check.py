#!/usr/bin/env python3
"""Check game sources against docs/code-rules.md and gate the [match] counts.

Each source is read in two views, the mwcc build (__MWERKS__ defined, as ninja
compiles it) and the host build (PORT_AURORA, __MWERKS__ undefined). The checker
is lexical: it reads sources and headers only, it never runs a compiler.

usage: tools/rule_check.py [--check | --update] [--root DIR] [--out DIR]
                           [--rows FILE] [--files PATH ...] [--no-cache]
                           [--scan FILE ...] [--list-asm]
"""

import argparse
import bisect
import csv
import hashlib
import os
import json
import re
import sys
import time
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

from unit_paths import is_merged, spans

ROOT = Path(__file__).resolve().parents[1]
OUTPUT = Path("build/rules")
CACHE = Path("build/rule_check/cache.json")
ROWS_FILE = Path("build/rule_check/findings.tsv")
VERSION = 6

MATCH_RULES = ("type-once", "global-once", "no-offsets", "no-steering", "no-asm")
ADVISORY_RULES = ("names", "local-extern", "two-bodies", "void-ptr", "pragma", "type-clash")
ALL_RULES = MATCH_RULES + ADVISORY_RULES
SCAN_DIRS = ("src/game", "include/game")
SCAN_SUFFIX = {".c", ".cpp", ".inc", ".h"}
EXEMPT_DIRS = ("libs/dolphin", "libs/musyx", "libs/PowerPC_EABI_Support", "libs/TRK_MINNOW_DOLPHIN")
VIEWS = {
  "mwcc": {"__MWERKS__": "1", "PORT_GAME_SDK": "1", "VERSION": "1", "BUILD_VERSION": "1", "VERSION_GFEP01": "1"},
  "host": {"PORT_AURORA": "1", "FEPOR_RUNTIME": "1", "_MSC_VER": "1900", "_WIN64": "1"},
}

TOKEN = re.compile(
  r'"[^"\n]*"|\'[^\'\n]*\'|0[xX][0-9a-fA-F]+[uUlL]*|(?:\d+\.\d*|\.\d+)(?:[eE][+-]?\d+)?[fFlL]?|'
  r'\d+[eE][+-]?\d+[fFlL]?|\d+[uUlL]*|[A-Za-z_]\w*|->|::|<<=|>>=|<<|>>|\+\+|--|\|\||&&|==|!=|<=|>=|'
  r'[-+*/%&|^]=|\S')
COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
WORD = re.compile(r'^[A-Za-z_]\w*$')
NUMBER = re.compile(r'^(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*$')
PLACEHOLDER_FN = re.compile(r'^fn_[0-9A-Fa-f]{8}$')
PLACEHOLDER_LBL = re.compile(r'^lbl_[0-9A-Fa-f]{8}$')
PLACEHOLDER_MEMBER = re.compile(r'^(?:f[0-9A-Fa-f]{1,4}|unk_?[0-9A-Fa-f]*|field_0x[0-9A-Fa-f]+)$')
PLACEHOLDER_LOCAL = re.compile(r'^(?:arg\d+|var_\w+|temp_\w+|sp[0-9A-Fa-f]+|unk_?\w*)$', re.I)
DUMMY_LOCAL = re.compile(r'^(?:DUMMY|PAD|PADDING|UNUSED|FILLER|SINK|SCRATCH)\w*$', re.I)
PAD_FUNC = re.compile(r'(?:^|_)pad\d*$|^pad_|_pad_|_strings\d*$|^SEED_|_SEED_')
BYTE_WORDS = {"const", "volatile", "unsigned", "signed", "u8", "s8", "char", "uint8_t", "int8_t"}
BYTE_TYPES = {"u8", "s8", "char", "uint8_t", "int8_t"}
BYTE_LOCAL_TYPES = {"u8", "s8", "uint8_t", "int8_t"}
CONTROL = {"if", "while", "switch", "for", "catch", "sizeof", "return", "case", "else", "do", "defined"}
STMT_KW = CONTROL | {"goto", "break", "continue", "default", "typedef", "new", "delete", "throw", "asm"}
TYPE_KW = {"struct", "union", "enum", "class"}
DECL_SKIP = {"extern", "typedef"}
PRAGMA_STEER = re.compile(
  r'^(?:opt_\w+|global_optimizer|scheduling|peephole|fp_contract|optimization_level|optimize_for_size|'
  r'inline_depth|dont_inline|auto_inline|ppc_unroll\w*|pool_strings|pool_data|readonly_strings|'
  r'defer_codegen|inline_max\w*|ppc_lsm_blockinsts|opt_lifetimes|opt_propagation)$')
MARKER = re.compile(r'//\s*rule:\s*(bytes|hardware)(-file|\s+begin|\s+end)?\s*(.*)$')
OPERAND_END = {")", "]"}
NOT_OPERAND = set("+-*/%&|^<>=!~?:,;({[}") | {"<<", ">>", "==", "!=", "<=", ">=", "&&", "||", "return", "case"}
FORM_OFFSET = {"M2C_FIELD", "M2C_FIELD:ptr", "byte-arith", "byte-index", "byte-local"}


def number(TEXT):
  TEXT = TEXT.rstrip("uUlL")
  try:
    return int(TEXT, 16) if TEXT[:2] in ("0x", "0X") else int(TEXT, 10)
  except ValueError:
    return None


def strip_source(TEXT):
  """Blank comments, mask string and character literals, keep every newline and offset."""
  def mask(M):
    S = M.group(0)
    if S[0] in "/":
      return re.sub(r"[^\n]", " ", S)
    return S[0] + "_" * (len(S) - 2) + S[-1]
  return COMMENT.sub(mask, TEXT)


def evaluate(EXPR, DEFS):
  """Evaluate a preprocessor condition, an unknown macro is 0 and a failure is false."""
  E = re.sub(r"defined\s*\(\s*(\w+)\s*\)|defined\s+(\w+)",
             lambda M: "1" if (M.group(1) or M.group(2)) in DEFS else "0", EXPR)
  E = re.sub(r"\b[A-Za-z_]\w*\s*\([^()]*\)", "0", E)
  def name(M):
    T = M.group(0)
    if NUMBER.match(T):
      return str(number(T))
    V = DEFS.get(T)
    return str(number(V)) if V is not None and number(V) is not None else ("1" if V else "0")
  TOKENS = [name(M) if WORD.match(M.group(0)) or NUMBER.match(M.group(0)) else M.group(0)
            for M in re.finditer(r"[A-Za-z_]\w*|0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*|&&|\|\||==|!=|<=|>=|\S", E)]
  try:
    VALUE, POS = parse_or(TOKENS, 0)
    return bool(VALUE)
  except (IndexError, ValueError, ZeroDivisionError):
    return False


def parse_or(T, I):
  A, I = parse_and(T, I)
  while I < len(T) and T[I] == "||":
    B, I = parse_and(T, I + 1)
    A = int(bool(A) or bool(B))
  return A, I


def parse_and(T, I):
  A, I = parse_cmp(T, I)
  while I < len(T) and T[I] == "&&":
    B, I = parse_cmp(T, I + 1)
    A = int(bool(A) and bool(B))
  return A, I


def parse_cmp(T, I):
  A, I = parse_sum(T, I)
  while I < len(T) and T[I] in ("==", "!=", "<", ">", "<=", ">="):
    OP = T[I]
    B, I = parse_sum(T, I + 1)
    A = int({"==": A == B, "!=": A != B, "<": A < B, ">": A > B, "<=": A <= B, ">=": A >= B}[OP])
  return A, I


def parse_sum(T, I):
  A, I = parse_unary(T, I)
  while I < len(T) and T[I] in ("+", "-", "*", "/", "%"):
    OP = T[I]
    B, I = parse_unary(T, I + 1)
    A = {"+": lambda: A + B, "-": lambda: A - B, "*": lambda: A * B,
         "/": lambda: A // B, "%": lambda: A % B}[OP]()
  return A, I


def parse_unary(T, I):
  if T[I] == "!":
    A, I = parse_unary(T, I + 1)
    return int(not A), I
  if T[I] == "-":
    A, I = parse_unary(T, I + 1)
    return -A, I
  if T[I] == "(":
    A, I = parse_or(T, I + 1)
    if T[I] != ")":
      raise ValueError
    return A, I + 1
  return int(T[I]), I + 1


def preprocess(STRIPPED, VIEW_DEFS):
  """Return the active text (inactive and directive lines blanked), pragmas, macro definitions."""
  LINES = STRIPPED.split("\n")
  DEFS = dict(VIEW_DEFS)
  OUT = []
  PRAGMAS, MACROS = [], []
  STACK = []
  ACTIVE = True
  I = 0
  while I < len(LINES):
    LINE = LINES[I]
    S = LINE.lstrip()
    if not S.startswith("#"):
      OUT.append(LINE if ACTIVE else "")
      I += 1
      continue
    START = I
    TEXT = S
    BODY_LINES = [LINE]
    while TEXT.rstrip().endswith("\\") and I + 1 < len(LINES):
      I += 1
      TEXT = TEXT.rstrip()[:-1] + " " + LINES[I].strip()
      BODY_LINES.append(LINES[I])
    M = re.match(r"#\s*(\w+)\s*(.*)", TEXT)
    DIR, REST = (M.group(1), M.group(2).strip()) if M else ("", "")
    KEEP = None
    if DIR in ("ifdef", "ifndef", "if"):
      if DIR == "ifdef":
        COND = REST.split()[0] in DEFS if REST else False
      elif DIR == "ifndef":
        COND = (REST.split()[0] not in DEFS) if REST else True
      else:
        COND = evaluate(REST, DEFS) if ACTIVE else False
      STACK.append((ACTIVE, COND and ACTIVE, COND and ACTIVE))
      ACTIVE = ACTIVE and COND
    elif DIR == "elif":
      if STACK:
        PARENT, TAKEN, _ = STACK[-1]
        COND = (not TAKEN) and PARENT and evaluate(REST, DEFS)
        STACK[-1] = (PARENT, TAKEN or COND, COND)
        ACTIVE = bool(COND)
    elif DIR == "else":
      if STACK:
        PARENT, TAKEN, _ = STACK[-1]
        STACK[-1] = (PARENT, True, (not TAKEN) and PARENT)
        ACTIVE = (not TAKEN) and PARENT
    elif DIR == "endif":
      if STACK:
        PARENT, _, _ = STACK.pop()
        ACTIVE = PARENT
    elif ACTIVE and DIR == "define":
      D = re.match(r"(\w+)(\([^)]*\))?\s*(.*)", REST)
      if D:
        DEFS[D.group(1)] = D.group(3).strip() or "1"
        PARAMS = [P.strip() for P in D.group(2)[1:-1].split(",")] if D.group(2) else None
        MACROS.append((START + 1, D.group(1), PARAMS, D.group(3).strip()))
        # keep the body in the stream so offset and steering rules see macro text
        HEAD = re.match(r"\s*#\s*define\s+\w+(?:\([^)]*\))?", BODY_LINES[0])
        BODY_LINES[0] = " " * HEAD.end() + BODY_LINES[0][HEAD.end():] if HEAD else ""
        KEEP = [L.rstrip("\\") if L.rstrip().endswith("\\") else L for L in BODY_LINES]
        if D.group(3).strip():
          KEEP[-1] += " ;"
    elif ACTIVE and DIR == "undef":
      DEFS.pop(REST.split()[0] if REST else "", None)
    elif ACTIVE and DIR == "pragma":
      PRAGMAS.append((START + 1, REST))
    if KEEP:
      OUT.extend(KEEP)
    else:
      OUT.extend([""] * len(BODY_LINES))
    I += 1
  return "\n".join(OUT), PRAGMAS, MACROS


def matching(V):
  CLOSE, OPEN = {}, {}
  STACK = []
  PAIR = {")": "(", "]": "[", "}": "{"}
  for I, T in enumerate(V):
    if T in "([{" and len(T) == 1:
      STACK.append(I)
    elif T in PAIR and len(T) == 1 and STACK and V[STACK[-1]] == PAIR[T]:
      S = STACK.pop()
      CLOSE[S] = I
      OPEN[I] = S
  return CLOSE, OPEN


def _is_function_decl(SELF, K):
  """True when the extern declaration starting at token K is a prototype, not a variable."""
  V = SELF.v
  N = len(V) - 1
  while K < N and V[K] != ";":
    if V[K] == "(":
      if V[K + 1] == "*" and WORD.match(V[K + 2]):
        return False
      if WORD.match(V[K - 1]) and V[K - 1].isupper() and V[K - 1].startswith("PORT_"):
        K = SELF.close.get(K, K) + 1
        continue
      return True
    K += 1
  return False


def _parse_params(SELF, L, R):
  V = SELF.v
  OUT = []
  START = L + 1
  K = L + 1
  while K <= R:
    if K == R or V[K] == ",":
      SEG = V[START:K]
      if SEG and SEG != ["void"] and SEG != ["..."] and len(SEG) >= 2:
        J = len(SEG) - 1
        while J >= 0 and SEG[J] == "]":
          while J >= 0 and SEG[J] != "[":
            J -= 1
          J -= 1
        if J >= 0 and WORD.match(SEG[J]) and SEG[J] not in ("void", "const") and J >= 1:
          OUT.append((START + J, [T for T in SEG[:J]]))
      START = K + 1
      K += 1
    elif V[K] in ("(", "["):
      K = SELF.close.get(K, K) + 1
    else:
      K += 1
  return OUT


def _parse_locals(SELF, A, B):
  V = SELF.v
  OUT = []
  I = A
  while I < B:
    T = V[I]
    if T in ("(", "["):
      I = SELF.close.get(I, I) + 1
      continue
    if T == "{" and I in SELF.close and (V[I - 1] == "asm" or (I + 1 < B and SELF.kind[I + 1] == "type")):
      I = SELF.close[I] + 1
      continue
    if T in (";", "{", "}") and I + 1 < B:
      J = I + 1
      if V[J] in STMT_KW or not WORD.match(V[J]):
        I += 1
        continue
      WORDS = []
      K = J
      while K < B and (WORD.match(V[K]) or V[K] == "*"):
        WORDS.append(K)
        K += 1
      if len(WORDS) >= 2 and WORD.match(V[WORDS[-1]]) and K < B and V[K] in ("=", ";", ",", "["):
        TYPE_TOKENS = [V[W] for W in WORDS[:-1]]
        if not any(W in STMT_KW or W in DECL_SKIP for W in TYPE_TOKENS) and V[WORDS[-1]] not in STMT_KW:
          if any(WORD.match(V[W]) for W in WORDS[:-1]):
            OUT.append((WORDS[-1], TYPE_TOKENS))
            # further declarators after a comma
            M = K
            while M < B and V[M] != ";":
              if V[M] in ("(", "[", "{"):
                M = SELF.close.get(M, M) + 1
              elif V[M] == ",":
                P = M + 1
                STARS = []
                while P < B and V[P] == "*":
                  STARS.append("*")
                  P += 1
                if P < B and WORD.match(V[P]):
                  OUT.append((P, [T for T in TYPE_TOKENS if T != "*"] + STARS))
                M += 1
              else:
                M += 1
      I = K if K > I else I + 1
      continue
    I += 1
  return OUT


class View:
  """One source in one view: tokens, scopes, functions and the facts the rules need."""

  def __init__(SELF, PATH, TEXT_ACTIVE, PRAGMAS, MACROS):
    SELF.path = PATH
    SELF.local_keys = set()
    SELF.text = TEXT_ACTIVE
    SELF.pragmas = PRAGMAS
    SELF.macros = MACROS
    SELF.starts = [0]
    for M in re.finditer("\n", TEXT_ACTIVE):
      SELF.starts.append(M.end())
    SELF.v, SELF.pos = [], []
    for M in TOKEN.finditer(TEXT_ACTIVE):
      SELF.v.append(M.group(0))
      SELF.pos.append(M.start())
    SELF.v.append("")
    SELF.pos.append(len(TEXT_ACTIVE))
    SELF.close, SELF.open = matching(SELF.v)
    SELF.scopes()

  is_function_decl = _is_function_decl
  parse_params = _parse_params
  parse_locals = _parse_locals

  def line(SELF, I):
    return bisect.bisect_right(SELF.starts, SELF.pos[I])

  def snippet(SELF, A, B, LIMIT=90):
    S = " ".join(SELF.text[SELF.pos[A]:SELF.pos[min(B, len(SELF.pos) - 1)]].split())
    return S if len(S) <= LIMIT else S[:LIMIT - 3] + "..."

  def scopes(SELF):
    V, N = SELF.v, len(SELF.v) - 1
    SELF.funcs = []
    SELF.types = []
    SELF.kind = ["top"] * N
    SELF.owner = [-1] * N
    SELF.asm_funcs = []
    STACK = []
    for I in range(N):
      T = V[I]
      OUTER = STACK[-1][0] if STACK else "top"
      OWNER = STACK[-1][1] if STACK else -1
      SELF.kind[I] = OUTER
      SELF.owner[I] = OWNER
      if T == "{":
        NEW, NOWN, INFO = SELF.classify(I, OUTER, OWNER)
        STACK.append((NEW, NOWN, INFO))
      elif T == "}" and STACK:
        KIND, OWN, INFO = STACK.pop()
        if KIND == "func" and OWN >= 0:
          SELF.funcs[OWN]["close"] = I
        elif KIND == "type" and INFO:
          SELF.close_type(INFO, I, STACK[-1][0] if STACK else "top")
        SELF.kind[I] = STACK[-1][0] if STACK else "top"
        SELF.owner[I] = STACK[-1][1] if STACK else -1
        if KIND == "func":
          SELF.owner[I] = OWN

  def classify(SELF, I, OUTER, OWNER):
    V = SELF.v
    J = I - 1
    while J >= 0 and V[J] not in (";", "{", "}"):
      J -= 1
    HEAD = V[J + 1:I]
    if OUTER in ("func", "block"):
      if any(T in TYPE_KW for T in HEAD) and "(" not in HEAD and "=" not in HEAD:
        return "type", OWNER, None
      return "block", OWNER, None
    if HEAD and HEAD[0] == "extern" and len(HEAD) == 2 and HEAD[1].startswith('"'):
      return "top", -1, None
    if HEAD and HEAD[0] == "namespace":
      return "top", -1, None
    if "=" in HEAD and "(" not in HEAD[:HEAD.index("=")]:
      return "init", -1, None
    if any(T in TYPE_KW for T in HEAD) and "(" not in HEAD:
      return "type", -1, (J + 1, I, HEAD)
    if HEAD and HEAD[-1] in (")", "const", "volatile"):
      K = I - 1
      while K >= 0 and V[K] in ("const", "volatile", "noexcept", "override", "final"):
        K -= 1
      if K >= 0 and V[K] == ")" and K in SELF.open:
        L = SELF.open[K]
        NAME = V[L - 1] if L > 0 else ""
        # constructor initialiser lists: step back over name(args), name(args) to the colon
        while L >= 2 and V[L - 2] in (",", ":") and WORD.match(NAME):
          P = L - 2
          if V[P] == ":":
            P -= 1
            if P >= 0 and V[P] == ")" and P in SELF.open:
              L = SELF.open[P]
              NAME = V[L - 1]
            break
          P -= 1
          if P >= 0 and V[P] == ")" and P in SELF.open:
            L = SELF.open[P]
            NAME = V[L - 1]
          else:
            break
        if WORD.match(NAME) and NAME not in CONTROL:
          SELF.funcs.append({"name": NAME, "name_idx": L - 1, "lparen": L, "open": I, "close": I,
                             "rparen": SELF.close.get(L, K)})
          F = len(SELF.funcs) - 1
          SELF.note_asm(F, J + 1)
          return "func", F, None
    return "block", -1, None

  def note_asm(SELF, F, HEAD_START):
    V = SELF.v
    FN = SELF.funcs[F]
    if "asm" in V[HEAD_START:FN["name_idx"]]:
      SELF.asm_funcs.append(F)
      FN["asm"] = True

  def close_type(SELF, INFO, I, OUTER):
    START, OPEN, HEAD = INFO
    V = SELF.v
    if OUTER not in ("top",):
      return
    KW = next((T for T in HEAD if T in TYPE_KW), None)
    TAG = None
    if KW:
      K = HEAD.index(KW)
      if K + 1 < len(HEAD) and WORD.match(HEAD[K + 1]) and HEAD[K + 1] not in ("class", "struct"):
        TAG = HEAD[K + 1]
    ALIAS = []
    J = I + 1
    while J < len(V) - 1 and V[J] != ";":
      if WORD.match(V[J]) and V[J] not in ("const", "volatile"):
        ALIAS.append(V[J])
      elif V[J] == "{":
        break
      J += 1
    KEY = TAG or (ALIAS[0] if "typedef" in HEAD and ALIAS else None)
    if KEY:
      BODY = " ".join(V[OPEN + 1:I])
      SELF.types.append((KEY, KW or "", SELF.line(OPEN), hashlib.md5(BODY.encode()).hexdigest()[:10]))


def parse_marks(RAW_LINES):
  """Per line marker kinds from // rule: comments, plus markers that lack a reason."""
  MARKS = defaultdict(set)
  BAD = []
  BEGIN = {}
  N = len(RAW_LINES)
  for I, LINE in enumerate(RAW_LINES, 1):
    M = MARKER.search(LINE)
    if not M:
      continue
    KIND, MODE, REASON = M.group(1), (M.group(2) or "").strip(), M.group(3).strip()
    if MODE != "end" and not REASON:
      BAD.append((I, "marker without a reason"))
      continue
    if MODE == "-file":
      for L in range(1, N + 1):
        MARKS[L].add(KIND)
    elif MODE == "begin":
      BEGIN[KIND] = I
    elif MODE == "end":
      if KIND in BEGIN:
        for L in range(BEGIN.pop(KIND), I + 1):
          MARKS[L].add(KIND)
    else:
      MARKS[I].add(KIND)
      J = I + 1
      while J <= N and not RAW_LINES[J - 1].strip():
        J += 1
      MARKS[J].add(KIND)
  for KIND, L in BEGIN.items():
    BAD.append((L, "marker begin without end"))
  return MARKS, BAD


def literal_in(V, A, B, MIN=4):
  for K in range(A, B):
    if NUMBER.match(V[K]):
      X = number(V[K])
      if X is not None and X >= MIN:
        return True
  return False


def expr_end(VIEW, J):
  """End of an arithmetic term starting at token J, stopping at a closing bracket or operator of lower rank."""
  V = VIEW.v
  N = len(V) - 1
  while J < N:
    T = V[J]
    if T in ("(", "["):
      J = VIEW.close.get(J, J) + 1
      continue
    if T in (")", "]", "}", ",", ";", "?", ":", "==", "!=", "<=", ">=", "<", ">", "&&", "||", "=", "{"):
      break
    J += 1
  return J


def scan_view(VIEW, FILE):
  """Run every per-file rule over one view, return findings (rule, form, line, function, text)."""
  V, N = VIEW.v, len(VIEW.v) - 1
  OUT = []
  FUNCS = VIEW.funcs
  is_header = FILE.endswith(".h")

  def fname(I):
    O = VIEW.owner[I] if I < N else -1
    return FUNCS[O]["name"] if O >= 0 else "-"

  def add(RULE, FORM, I, TEXT=None, END=None):
    OUT.append((RULE, FORM, VIEW.line(I), fname(I), TEXT if TEXT is not None else VIEW.snippet(I, END or I + 6)))

  # per function name occurrences, used by the local rules
  OCC = defaultdict(list)
  for I in range(N):
    if WORD.match(V[I]):
      OCC[V[I]].append(I)

  # offsets, steering and misc token rules
  for I in range(N):
    T = V[I]
    NEXT = V[I + 1]
    if T == "M2C_FIELD" and NEXT == "(":
      END = VIEW.close.get(I + 1, I + 6)
      FORM = "M2C_FIELD"
      DEPTH, K, ARGS = 0, I + 2, []
      CUR = []
      while K < END:
        if V[K] in ("(", "["):
          K = VIEW.close.get(K, K) + 1
          continue
        if V[K] == ",":
          ARGS.append(CUR)
          CUR = []
        else:
          CUR.append(V[K])
        K += 1
      ARGS.append(CUR)
      if len(ARGS) >= 2 and (ARGS[1].count("*") >= 2 or ARGS[1][:1] in (["uptr"], ["sptr"])):
        FORM = "M2C_FIELD:ptr"
      add("no-offsets", FORM, I, VIEW.snippet(I, END + 1))
    elif T == "(" and I > 0 and I + 3 < N:
      # byte-pointer cast followed by arithmetic or a subscript
      C = VIEW.close.get(I)
      if C and C - I >= 3 and V[C - 1] == "*":
        INNER = V[I + 1:C - 1]
        if INNER and all(W in BYTE_WORDS for W in INNER) and any(W in BYTE_TYPES for W in INNER):
          PREV = V[I - 1]
          if not (WORD.match(PREV) and PREV not in ("return", "case")) and PREV not in OPERAND_END:
            J = C + 1
            while J < N and V[J] in ("&", "*", "-", "!", "~"):
              J += 1
            if J < N and V[J] == "(":
              J = VIEW.close.get(J, J) + 1
            elif J < N and (WORD.match(V[J]) or NUMBER.match(V[J])):
              J += 1
            while J < N:
              if V[J] in ("->", "."):
                J += 2
              elif V[J] in ("[", "("):
                J = VIEW.close.get(J, J) + 1
              else:
                break
            START_GROUP = V[I - 1] == "(" and VIEW.close.get(I - 1) == J
            if START_GROUP:
              A = J + 1
            else:
              A = J
            if A < N and V[A] in ("+", "-"):
              E = expr_end(VIEW, A + 1)
              if literal_in(V, A + 1, E):
                add("no-offsets", "byte-arith", I, VIEW.snippet(I, E))
            elif START_GROUP and A < N and V[A] == "[":
              E = VIEW.close.get(A, A + 1)
              if literal_in(V, A + 1, E):
                add("no-offsets", "byte-index", I, VIEW.snippet(I, E + 1))
    elif T in ("volatile", "PORT_VOLATILE") and VIEW.kind[I] in ("func", "block"):
      # a cast to a volatile type, allowed only on a literal hardware address
      J = I - 1
      while J >= 0 and V[J] not in ("(", ";", "{", "}"):
        J = VIEW.open[J] - 1 if V[J] in (")", "]") and J in VIEW.open else J - 1
      C = VIEW.close.get(J) if J >= 0 and V[J] == "(" else None
      if C and C > I and V[C - 1] == "*" and all(WORD.match(X) or X == "*" for X in V[J + 1:C]):
        if V[J - 1] != "sizeof" and not (C + 1 < N and NUMBER.match(V[C + 1])):
          add("no-steering", "volatile cast", I)
      else:
        S0 = I - 1
        while S0 >= 0 and V[S0] not in (";", "{", "}"):
          S0 -= 1
        E = I + 1
        while E < N and V[E] not in (";", "=", ",", "{"):
          E += 1
        DECL = V[S0 + 1:E]
        # volatile in front of the type and a * before the name is a pointer to volatile, the hardware idiom
        if DECL and "(" not in DECL and not (DECL.index(T) == 0 and "*" in DECL):
          add("no-steering", "volatile local", I)
    elif T in ("+", "-", "|", "^") and NEXT and NUMBER.match(NEXT) and number(NEXT) == 0 and I > 0:
      PREV = V[I - 1]
      AFTER = V[I + 2]
      if (WORD.match(PREV) and PREV not in ("return", "case") or NUMBER.match(PREV) or PREV in OPERAND_END) \
          and AFTER not in (".", "x") and VIEW.owner[I] >= 0:
        add("no-steering", "+ 0", I, VIEW.snippet(I - 1, I + 3))
    elif T in ("*", "/") and NEXT and NUMBER.match(NEXT) and number(NEXT) == 1 and I > 0 and VIEW.owner[I] >= 0:
      PREV = V[I - 1]
      AFTER = V[I + 2]
      if (WORD.match(PREV) and PREV not in ("return", "case") or NUMBER.match(PREV) or PREV in OPERAND_END) \
          and AFTER in (";", ")", ",", "]"):
        add("no-steering", "* 1", I, VIEW.snippet(I - 1, I + 3))
    elif T == "=" and VIEW.owner[I] >= 0 and I > 0:
      # self assignment: the statement text on both sides of = is the same
      S = I - 1
      while S >= 0 and V[S] not in (";", "{", "}"):
        S -= 1
      LEFT = V[S + 1:I]
      K = I + 1
      while K < N and V[K] != ";":
        if V[K] in ("(", "[", "{"):
          K = VIEW.close.get(K, K) + 1
        else:
          K += 1
      RIGHT = V[I + 1:K]
      if LEFT and LEFT == RIGHT and not (len(LEFT) == 1 and NUMBER.match(LEFT[0])):
        add("no-steering", "self-assign", I, VIEW.snippet(S + 1, K))
    elif T in ("{",) and NEXT == "}" and VIEW.owner[I] >= 0:
      PREV = V[I - 1]
      if PREV == "else":
        add("no-steering", "empty block", I)
      elif PREV == ")" and (I - 1) in VIEW.open and V[VIEW.open[I - 1] - 1] == "if":
        add("no-steering", "empty block", I)
      elif PREV in (";", "{", "}"):
        add("no-steering", "empty block", I)
    elif T == ";" and I > 0 and V[I - 1] == ")" and (I - 1) in VIEW.open and VIEW.owner[I] >= 0:
      if V[VIEW.open[I - 1] - 1] == "if":
        add("no-steering", "empty block", I)
    elif T == "asm" and VIEW.owner[I] >= 0 and V[I - 1] != "extern":
      add("no-asm", "inline", I)
    elif T == "extern" and not is_header:
      K = I + 1
      if V[K].startswith('"'):
        K += 1
        if V[K] == "{":
          continue
      F = "func" if "(" in V[K:K + 12] and not ("(" in V[K:K + 3] and V[K + 1] == "*") and \
          VIEW.is_function_decl(K) else "var"
      add("local-extern", F, I)

  # function level rules
  for F, FN in enumerate(FUNCS):
    NAME = FN["name"]
    A, B = FN["open"], FN["close"]
    NI = FN["name_idx"]
    if FN.get("asm") and not NAME.startswith("~"):
      OUT.append(("no-asm", "function", VIEW.line(NI), NAME, "asm function"))
    if PAD_FUNC.search(NAME):
      OUT.append(("no-steering", "seed function" if "SEED_" in NAME else "pad helper", VIEW.line(NI), NAME, NAME))
    elif any(V[K] == "strcpy" and V[K + 1] == "(" and V[K + 2] == "0" and V[K + 3] == "," for K in range(A, min(B, A + 12))):
      OUT.append(("no-steering", "pad helper", VIEW.line(NI), NAME, NAME))
    if PLACEHOLDER_FN.match(NAME) and VIEW.owner[NI] == -1 and not is_header:
      OUT.append(("names", "fn", VIEW.line(NI), NAME, NAME))
    # parameters and locals
    DECLS = []
    P = VIEW.parse_params(FN["lparen"], FN["rparen"])
    for NI2, TYPE in P:
      DECLS.append((NI2, TYPE, True))
    for NI2, TYPE in ([] if FN.get("asm") else VIEW.parse_locals(A, B)):
      DECLS.append((NI2, TYPE, False))
    BYTE_NAMES = set()
    SEEN_PLACEHOLDER = set()
    for DI, TYPE, IS_PARAM in DECLS:
      DNAME = V[DI]
      if PLACEHOLDER_LOCAL.match(DNAME) and DNAME not in SEEN_PLACEHOLDER:
        SEEN_PLACEHOLDER.add(DNAME)
        OUT.append(("names", "param" if IS_PARAM else "local", VIEW.line(DI), NAME, DNAME))
      if "*" in TYPE and TYPE[-1] == "*" and any(W in BYTE_LOCAL_TYPES for W in TYPE) \
          and "volatile" not in TYPE[:1]:
        BYTE_NAMES.add(DNAME)
      if "void" in TYPE and TYPE.count("*") >= 1 and TYPE[-1] == "*" or TYPE[-2:] == ["void", "*"]:
        OUT.append(("void-ptr", "param" if IS_PARAM else "local", VIEW.line(DI), NAME, " ".join(TYPE) + " " + DNAME))
      if not IS_PARAM:
        VIEW.local_keys.add((NAME, VIEW.line(DI), DNAME))
        if DUMMY_LOCAL.match(DNAME):
          OUT.append(("no-steering", "dummy local", VIEW.line(DI), NAME, " ".join(TYPE) + " " + DNAME))
        else:
          OC = OCC[DNAME]
          LO = bisect.bisect_left(OC, A)
          HI = bisect.bisect_right(OC, B)
          if HI - LO == 1:
            OUT.append(("no-steering", "unused local", VIEW.line(DI), NAME, " ".join(TYPE) + " " + DNAME))
    for BN in BYTE_NAMES:
      OC = OCC[BN]
      for K in OC[bisect.bisect_left(OC, A):bisect.bisect_right(OC, B)]:
        PREV = V[K - 1]
        if PREV in (".", "->", "&"):
          continue
        T1, T2, T3 = V[K + 1], V[K + 2], V[K + 3]
        if T1 in ("+", "-") and NUMBER.match(T2) and (number(T2) or 0) >= 4 and T3 not in ("*", "/", "<<", ">>", "%"):
          OUT.append(("no-offsets", "byte-local", VIEW.line(K), NAME, VIEW.snippet(K, K + 3)))
        elif T1 == "[" and NUMBER.match(T2) and (number(T2) or 0) >= 4 and T3 == "]":
          OUT.append(("no-offsets", "byte-local", VIEW.line(K), NAME, VIEW.snippet(K, K + 4)))

  # void * casts and placeholder globals and members
  for I in range(N):
    T = V[I]
    if T == "void" and V[I + 1] == "*" and I > 0 and V[I - 1] == "(" and VIEW.owner[I] >= 0:
      K = I + 1
      while V[K] == "*":
        K += 1
      if V[K] == ")":
        add("void-ptr", "cast", I, VIEW.snippet(I - 1, K + 1))
    elif VIEW.kind[I] == "type" and PLACEHOLDER_MEMBER.match(T) and V[I + 1] in (";", "[", ":", ",") \
        and (WORD.match(V[I - 1]) or V[I - 1] in ("*", "]")) and V[I - 1] not in ("return",):
      add("names", "member", I, T)
    elif T.startswith("lbl_") and PLACEHOLDER_LBL.match(T) and VIEW.kind[I] == "top" and not is_header \
        and V[I + 1] in ("[", "=", ";", ",") and (WORD.match(V[I - 1]) or V[I - 1] == "*") \
        and V[I - 1] not in ("return",):
      S = I - 1
      while S >= 0 and V[S] not in (";", "{", "}"):
        S -= 1
      if "extern" not in V[S + 1:I]:
        add("names", "lbl", I, T)

  for LINE, TEXT in VIEW.pragmas:
    W = TEXT.split()
    if W and PRAGMA_STEER.match(W[0]):
      OUT.append(("pragma", W[0], LINE, "-", "#pragma " + TEXT[:70]))

  # call-order macros: a function-like macro that only sequences its arguments
  for LINE, NAME, PARAMS, BODY in VIEW.macros:
    if PARAMS and len(PARAMS) >= 2 and BODY:
      B = re.sub(r"[()\s]", "", BODY)
      PARTS = B.split(",")
      if len(PARTS) >= 2 and all(P in PARAMS for P in PARTS):
        OUT.append(("no-steering", "call-order macro", LINE, "-", "#define %s(%s) %s" % (NAME, ", ".join(PARAMS), BODY[:50])))
  return OUT


def extern_decls(VIEW):
  """extern variable declarations, (name, type text, line, function)"""
  V, N = VIEW.v, len(VIEW.v) - 1
  OUT = []
  for I in range(N):
    if V[I] != "extern":
      continue
    K = I + 1
    if V[K].startswith('"'):
      K += 1
      if V[K] == "{":
        continue
    if VIEW.is_function_decl(K):
      continue
    E = K
    while E < N and V[E] != ";":
      if V[E] in ("(", "[", "{"):
        E = VIEW.close.get(E, E) + 1
      else:
        E += 1
    SEG = V[K:E]
    # split declarators at top level commas
    PARTS, CUR, DEPTH = [], [], 0
    for T in SEG:
      if T in ("(", "["):
        DEPTH += 1
      elif T in (")", "]"):
        DEPTH -= 1
      if T == "," and DEPTH == 0:
        PARTS.append(CUR)
        CUR = []
      else:
        CUR.append(T)
    PARTS.append(CUR)
    BASE = []
    for X, PART in enumerate(PARTS):
      J = 0
      WORDS = []
      while J < len(PART) and PART[J] not in ("[", "=", "("):
        WORDS.append(PART[J])
        J += 1
      # function pointer declarator: type (*NAME)(params)
      FP = None
      if J + 2 < len(PART) and PART[J] == "(" and PART[J + 1] == "*":
        P = J + 1
        while P < len(PART) and PART[P] == "*":
          P += 1
        if P + 1 < len(PART) and WORD.match(PART[P]) and PART[P + 1] == ")":
          FP = PART[P]
      if FP:
        if X == 0:
          BASE = [W for W in WORDS if W != "*"]
        OUT.append((FP, " ".join(BASE) + " (*)()", VIEW.line(I),
                    VIEW.funcs[VIEW.owner[I]]["name"] if VIEW.owner[I] >= 0 else "-"))
        continue
      if PART[:1] == ["("] and len(PART) > 3:
        WORDS = [PART[2]]
        DIMS = "()"
      else:
        DIMS = "[]" if "[" in PART else ""
      NAMES = [W for W in WORDS if WORD.match(W)]
      if not NAMES:
        continue
      NAME = NAMES[-1]
      if X == 0:
        BASE = [W for W in WORDS[:-1] if W != "*"]
      STARS = [W for W in WORDS if W == "*"]
      OUT.append((NAME, " ".join(BASE + STARS) + DIMS, VIEW.line(I),
                  VIEW.funcs[VIEW.owner[I]]["name"] if VIEW.owner[I] >= 0 else "-"))
  return OUT


def two_bodies(VIEWS_MAP):
  """Functions defined in both views whose active lines differ."""
  OUT = []
  M, H = VIEWS_MAP.get("mwcc"), VIEWS_MAP.get("host")
  if not M or not H:
    return OUT
  def spans(VIEW):
    LINES = VIEW.text.split("\n")
    R = {}
    for F in VIEW.funcs:
      if F["close"] <= F["open"]:
        continue
      A, B = VIEW.line(F["name_idx"]), VIEW.line(F["close"])
      R.setdefault(F["name"], (A, B, frozenset(L for L in range(A, B + 1) if LINES[L - 1].strip())))
    return R
  SM, SH = spans(M), spans(H)
  for NAME, (A, B, ACT) in SM.items():
    if NAME in SH and SH[NAME][2] != ACT:
      FORM = "function" if (A, B) != SH[NAME][:2] else "statement"
      OUT.append(("two-bodies", FORM, A, NAME, "mwcc lines %d-%d, host lines %d-%d" % (A, B, SH[NAME][0], SH[NAME][1])))
  return OUT


def scan_file(ARGS):
  """Worker: scan one source in both views."""
  ROOTDIR, REL = ARGS
  RAW = (Path(ROOTDIR) / REL).read_bytes().decode("utf-8", errors="replace")
  RAW_LINES = RAW.split("\n")
  STRIPPED = strip_source(RAW)
  MARKS, BAD = parse_marks(RAW_LINES)
  EXCEPTION = any("matching note:" in L for L in RAW_LINES)
  RESULT = {"rel": REL, "exception": EXCEPTION, "findings": [], "types": {}, "decls": {}, "funcs": {},
            "bad": BAD, "version": VERSION, "pointer_sites": {}}
  VMAP = {}
  UNUSED, LOCALS, FUNC_LINES = {}, {}, set()
  for VNAME, DEFS in VIEWS.items():
    TEXT, PRAGMAS, MACROS = preprocess(STRIPPED, DEFS)
    VIEW = View(REL, TEXT, PRAGMAS, MACROS)
    VMAP[VNAME] = VIEW
    FINDINGS = scan_view(VIEW, REL)
    LOCALS[VNAME] = VIEW.local_keys
    UNUSED[VNAME] = {(F[3], F[2], F[4].split()[-1]) for F in FINDINGS if F[1] == "unused local"}
    FUNC_LINES.update((VIEW.line(F["name_idx"]), F["name"]) for F in VIEW.funcs if F["close"] > F["open"])
    RESULT["findings"].extend((VNAME,) + F for F in FINDINGS)
    RESULT["types"][VNAME] = list({(K, KW): (L, H) for K, KW, L, H in VIEW.types}.items())
    RESULT["decls"][VNAME] = extern_decls(VIEW)
    RESULT["funcs"][VNAME] = sorted({F["name"] for F in VIEW.funcs if F["close"] > F["open"]})
  for F in two_bodies(VMAP):
    RESULT["findings"].append(("both",) + F)
  # a local that only the other view reads is not unused, it is a view difference
  KEPT = []
  for FIND in RESULT["findings"]:
    if FIND[2] == "unused local":
      OTHER = "host" if FIND[0] == "mwcc" else "mwcc"
      KEY = (FIND[4], FIND[3], FIND[5].split()[-1])
      if OTHER in LOCALS and KEY in LOCALS[OTHER] and KEY not in UNUSED[OTHER]:
        continue
    KEPT.append(FIND)
  RESULT["findings"] = KEPT
  # a matching note covers the whole source of a single function, and in a merged unit the functions in exceptions.tsv
  RESULT["exc_all"] = bool(re.match(r"fn_[0-9A-Fa-f]{8}\.\w+$", Path(REL).name)) or REL in spans() and not is_merged(REL)
  RESULT["onezero"] = sorted({K[0] for K in LOCALS.get("mwcc", set()) | LOCALS.get("host", set()) if K[2] in ("ONE", "ZERO")})
  # apply markers
  OUT = []
  for FIND in RESULT["findings"]:
    VNAME, RULE, FORM, LINE, FUNC, TEXT = FIND
    STATUS = ""
    K = MARKS.get(LINE, ())
    if RULE == "no-offsets" and ("bytes" in K or "hardware" in K):
      STATUS = "marked"
    elif RULE == "no-steering" and FORM.startswith("volatile") and "hardware" in K:
      STATUS = "marked"
    OUT.append(FIND + (STATUS,))
  RESULT["findings"] = OUT
  for LINE, MSG in BAD:
    RESULT["findings"].append(("both", "no-offsets", "bad marker", LINE, "-", MSG, "match"))
  return RESULT


def list_sources(ROOTDIR):
  OUT = []
  for D in SCAN_DIRS:
    for DIRPATH, _, NAMES in os.walk(Path(ROOTDIR) / D):
      for N in NAMES:
        if Path(N).suffix in SCAN_SUFFIX:
          OUT.append(os.path.relpath(os.path.join(DIRPATH, N), ROOTDIR))
  return sorted(OUT)


def load_exceptions(ROOTDIR):
  """unit file name -> set of function names the user approved ('@ONE_ZERO' marks functions with ONE or ZERO locals)"""
  OUT = defaultdict(set)
  P = Path(ROOTDIR) / OUTPUT / "exceptions.tsv"
  if P.exists():
    for ROW in csv.reader(P.read_text().splitlines(), delimiter="\t"):
      if len(ROW) >= 2 and ROW[0] != "unit":
        OUT[ROW[0]].add(ROW[1])
  return OUT


def exception_scope(R, EXC):
  """None for a whole source, else the set of function names that the exception covers"""
  if not R["exception"]:
    return set()
  if R["exc_all"]:
    return None
  NAMES = set(EXC.get(Path(R["rel"]).name, set()))
  if "@ONE_ZERO" in NAMES:
    NAMES |= set(R["onezero"])
  return NAMES


def load_allow(ROOTDIR):
  ALLOW = {}
  P = Path(ROOTDIR) / OUTPUT / "allow_asm.tsv"
  if P.exists():
    for ROW in csv.reader(P.read_text().splitlines(), delimiter="\t"):
      if len(ROW) >= 3 and not ROW[0].startswith("#") and ROW[0] != "unit":
        ALLOW[(ROW[0], ROW[1])] = ROW[2]
  return ALLOW


def cross_rules(RESULTS):
  """type-once and global-once, per view, over every scanned source."""
  FINDINGS = defaultdict(list)
  for VNAME in VIEWS:
    TYPES = defaultdict(list)
    DECLS = defaultdict(list)
    for R in RESULTS.values():
      for (KEY, KW), (LINE, H) in R["types"].get(VNAME, []):
        TYPES[KEY].append((R["rel"], LINE, KW, H))
      for NAME, TYPE, LINE, FUNC in R["decls"].get(VNAME, []):
        DECLS[NAME].append((R["rel"], LINE, TYPE, FUNC))
    def canon(ENTRIES):
      # a header first, else the unit that comes first in the binary, so a file's name decides nothing
      HEADERS = sorted(E for E in ENTRIES if E[0].endswith(".h"))
      return HEADERS[0] if HEADERS else min(ENTRIES, key=lambda E: (spans().get(E[0], (1 << 32,)), E))
    for KEY, E in TYPES.items():
      if len({X[0] for X in E}) > 1:
        C = canon(E)
        for X in E:
          if X[0] != C[0]:
            if X[3] == C[3]:
              FINDINGS[X[0]].append((VNAME, "type-once", X[2] or "type", X[1], "-",
                                     "%s also defined in %s" % (KEY, C[0]), ""))
            else:
              FINDINGS[X[0]].append((VNAME, "type-clash", X[2] or "type", X[1], "-",
                                     "%s has another body than in %s" % (KEY, C[0]), ""))
    for NAME, E in DECLS.items():
      if len({X[0] for X in E}) > 1:
        C = canon([(X[0], X[1], X[2]) for X in E])
        for X in E:
          if X[0] != C[0]:
            FORM = "type differs" if X[2] != C[2] else "repeated"
            FINDINGS[X[0]].append((VNAME, "global-once", FORM, X[1], X[3],
                                   "%s %s, also declared in %s" % (X[2], NAME, C[0]), ""))
  return FINDINGS


def thaw(R):
  """Undo json's tuple to list change in a cached result."""
  R["findings"] = [tuple(F) for F in R["findings"]]
  R["types"] = {V: [((K[0], K[1]), tuple(L)) for K, L in T] for V, T in R["types"].items()}
  R["decls"] = {V: [tuple(D) for D in L] for V, L in R["decls"].items()}
  return R


def collect(ROOTDIR, JOBS, USE_CACHE):
  SOURCES = list_sources(ROOTDIR)
  CHECK_ID = hashlib.sha1(Path(__file__).read_bytes()).hexdigest()
  CACHED = {}
  CACHE_PATH = Path(ROOTDIR) / CACHE
  if USE_CACHE and CACHE_PATH.exists():
    try:
      D = json.loads(CACHE_PATH.read_text())
      if D.get("id") == CHECK_ID:
        CACHED = {K: (tuple(V[0]), thaw(V[1])) for K, V in D["files"].items()}
    except (ValueError, KeyError, TypeError):
      CACHED = {}
  TODO, RESULTS = [], {}
  for REL in SOURCES:
    ST = (Path(ROOTDIR) / REL).stat()
    KEY = (ST.st_size, ST.st_mtime_ns)
    if REL in CACHED and CACHED[REL][0] == KEY:
      RESULTS[REL] = CACHED[REL][1]
    else:
      TODO.append((REL, KEY))
  if TODO:
    with ProcessPoolExecutor(max_workers=JOBS) as POOL:
      for (REL, KEY), R in zip(TODO, POOL.map(scan_file, [(str(ROOTDIR), T[0]) for T in TODO], chunksize=16)):
        RESULTS[REL] = R
        CACHED[REL] = (KEY, R)
  if USE_CACHE:
    CACHE_PATH.parent.mkdir(parents=True, exist_ok=True)
    CACHE_PATH.write_text(json.dumps({"id": CHECK_ID, "files": {R: CACHED[R] for R in SOURCES if R in CACHED}}))
  return SOURCES, RESULTS


def classify(RESULTS, ALLOW, ROOTDIR, EXC):
  """Return a flat list of rows (unit, function, line, view, rule, form, text, status)."""
  CROSS = cross_rules(RESULTS)
  ROWS = []
  for REL, R in RESULTS.items():
    SCOPE = exception_scope(R, EXC)
    ALL = list(R["findings"]) + CROSS.get(REL, [])
    for VNAME, RULE, FORM, LINE, FUNC, TEXT, STATUS in ALL:
      if RULE == "no-asm" and FORM in ("function", "inline") and (Path(REL).name, FUNC) in ALLOW:
        STATUS = "allowed"
      elif not STATUS:
        STATUS = "match" if RULE in MATCH_RULES else "advisory"
        if STATUS == "match" and SCOPE is None or (STATUS == "match" and SCOPE and FUNC in SCOPE):
          STATUS = "exception"
      ROWS.append((REL, FUNC, LINE, VNAME, RULE, FORM, TEXT, STATUS))
  ROWS.sort(key=lambda X: (X[0], X[2], X[3], X[4], X[5]))
  return ROWS


def count_rows(ROWS):
  """unit -> rule -> view -> count (match and exception rows count, marked and allowed rows do not)."""
  C = defaultdict(lambda: defaultdict(Counter))
  U = defaultdict(lambda: defaultdict(set))
  ORD = Counter()
  for UNIT, FUNC, LINE, VIEW_, RULE, FORM, TEXT, STATUS in ROWS:
    if STATUS in ("marked", "allowed"):
      continue
    if RULE in MATCH_RULES and STATUS not in ("match", "exception"):
      continue
    if RULE in ADVISORY_RULES and STATUS != "advisory":
      continue
    C[UNIT][RULE][VIEW_] += 1
    KEY = (UNIT, VIEW_, FUNC, LINE, RULE, FORM, TEXT)
    ORD[KEY] += 1
    U[UNIT][RULE].add((FUNC, LINE, FORM, TEXT, ORD[KEY]))
  OUT = {}
  for UNIT in C:
    OUT[UNIT] = {}
    for RULE in C[UNIT]:
      OUT[UNIT][RULE] = (C[UNIT][RULE]["mwcc"] + C[UNIT][RULE]["both"],
                         C[UNIT][RULE]["host"] + C[UNIT][RULE]["both"], len(U[UNIT][RULE]))
  return OUT


def read_baseline(PATH):
  B = {}
  if Path(PATH).exists():
    for ROW in csv.DictReader(Path(PATH).read_text().splitlines(), delimiter="\t"):
      B[(ROW["unit"], ROW["rule"])] = (int(ROW["mwcc"]), int(ROW["host"]), int(ROW["union"]))
  return B


def write_baseline(PATH, COUNTS):
  Path(PATH).parent.mkdir(parents=True, exist_ok=True)
  with open(PATH, "w", newline="") as F:
    W = csv.writer(F, delimiter="\t", lineterminator="\n")
    W.writerow(["unit", "rule", "class", "mwcc", "host", "union"])
    for UNIT in sorted(COUNTS):
      for RULE in ALL_RULES:
        if RULE in COUNTS[UNIT]:
          M, H, U = COUNTS[UNIT][RULE]
          W.writerow([UNIT, RULE, "match" if RULE in MATCH_RULES else "advisory", M, H, U])


def gate(COUNTS, BASELINE, SCOPE):
  """Fail on any [match] count above the baseline, for units in SCOPE."""
  BAD = []
  for UNIT in sorted(SCOPE):
    for RULE in MATCH_RULES:
      NOW = COUNTS.get(UNIT, {}).get(RULE, (0, 0, 0))
      OLD = BASELINE.get((UNIT, RULE), (0, 0, 0))
      for X, NAME in enumerate(("mwcc", "host", "union")):
        if NOW[X] > OLD[X]:
          BAD.append((UNIT, RULE, NAME, OLD[X], NOW[X]))
  return BAD


def gate_totals(COUNTS, BASELINE):
  """The tree total of each [match] rule may not rise, which also catches a finding that moves to another unit."""
  BAD = []
  for RULE in MATCH_RULES:
    for X, NAME in enumerate(("mwcc", "host", "union")):
      OLD = sum(V[X] for (U, R), V in BASELINE.items() if R == RULE)
      NOW = sum(C[RULE][X] for C in COUNTS.values() if RULE in C)
      if NOW > OLD:
        BAD.append(("<tree total>", RULE, NAME, OLD, NOW))
  return BAD


def parse_splits(ROOTDIR):
  SPLITS = Path(ROOTDIR) / "config/GFEP01/splits.txt"
  SYMS = Path(ROOTDIR) / "config/GFEP01/symbols.txt"
  if not SPLITS.exists() or not SYMS.exists():
    return None
  RANGES = []
  UNIT = None
  for LINE in SPLITS.read_text().splitlines():
    if LINE and not LINE[0].isspace() and LINE.endswith(":") and ":" not in LINE[:-1].split("/")[-1]:
      UNIT = LINE[:-1]
    else:
      M = re.match(r"\s+(\.text|\.init)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", LINE)
      if M and UNIT:
        RANGES.append((int(M.group(2), 16), int(M.group(3), 16), UNIT))
  RANGES.sort()
  FUNCS = []
  for LINE in SYMS.read_text().splitlines():
    M = re.match(r"(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // type:function", LINE)
    if M:
      FUNCS.append((int(M.group(3), 16), M.group(1)))
  return RANGES, FUNCS


def headline(ROOTDIR, ROWS, RESULTS, EXC):
  P = parse_splits(ROOTDIR)
  if not P:
    return None
  RANGES, FUNCS = P
  STARTS = [R[0] for R in RANGES]
  BAD_UNIT = {}
  BAD_FUNC = defaultdict(set)
  EXC_FUNCS = {U: exception_scope(R, EXC) for U, R in RESULTS.items() if R["exception"]}
  for UNIT, FUNC, LINE, VIEW_, RULE, FORM, TEXT, STATUS in ROWS:
    if RULE not in MATCH_RULES:
      continue
    if STATUS == "match":
      if FUNC != "-":
        BAD_FUNC[UNIT].add(FUNC)
      BAD_UNIT.setdefault(UNIT, set()).add(FUNC)
  GAME = {"total": 0, "clean": 0, "exception": 0, "findings": 0, "unit_level": 0}
  LIB = 0
  UNITS_OF = defaultdict(set)
  NAMES = set()
  for ADDR, NAME in FUNCS:
    K = bisect.bisect_right(STARTS, ADDR) - 1
    if K < 0 or ADDR >= RANGES[K][1]:
      continue
    UNIT = RANGES[K][2]
    if not UNIT.startswith("game/"):
      LIB += 1
      continue
    SRC = "src/" + UNIT
    GAME["total"] += 1
    NAMES.add(NAME)
    UNITS_OF[SRC].add(NAME)
  # symbols that came from a source function of the same name, a mangled c++ name
  # or an inline helper is attributed to its unit
  for SRC, SYMS in UNITS_OF.items():
    DEFINED = set()
    R = RESULTS.get(SRC)
    if R:
      for V in R["funcs"].values():
        DEFINED.update(V)
    for NAME in SYMS:
      if SRC in EXC_FUNCS and (EXC_FUNCS[SRC] is None or NAME in EXC_FUNCS[SRC]):
        GAME["exception"] += 1
        continue
      FAIL = False
      if SRC in BAD_UNIT:
        UNATTRIBUTED = {F for F in BAD_UNIT[SRC] if F == "-" or F not in SYMS}
        FAIL = NAME in BAD_FUNC[SRC] or bool(UNATTRIBUTED)
      if FAIL:
        GAME["findings"] += 1
      else:
        GAME["clean"] += 1
  TOTAL = GAME["total"] + LIB
  return {"total": TOTAL, "game": GAME["total"], "library": LIB, "clean": GAME["clean"],
          "exception": GAME["exception"], "findings": GAME["findings"]}


def library_census(ROOTDIR):
  """asm lines per exempt library dir, so the exemption stays visible."""
  OUT = []
  for D in EXEMPT_DIRS:
    N = FILES = 0
    for P in (Path(ROOTDIR) / D).rglob("*"):
      if P.suffix in (".c", ".cpp", ".h"):
        FILES += 1
        N += len(re.findall(r"^[ \t]*(?:static\s+|extern\s+)?(?:asm|ASM)\b", P.read_text(errors="replace"), re.M))
    OUT.append((D, FILES, N))
  return OUT


def read_coverage(ROOTDIR):
  NAMES = set()
  for P in sorted((Path(ROOTDIR) / "build/coverage").rglob("*.tsv")):
    if "cover" in P.name.lower():
      for M in re.finditer(r"\bfn_[0-9A-Fa-f]{8}\b", P.read_text(errors="replace")):
        NAMES.add(M.group(0))
  return NAMES


def write_outputs(ROOTDIR, OUTDIR, ROWS, COUNTS, RESULTS, HEAD, COVER):
  OUTDIR.mkdir(parents=True, exist_ok=True)
  # summary
  with open(OUTDIR / "summary.tsv", "w", newline="") as F:
    W = csv.writer(F, delimiter="\t", lineterminator="\n")
    W.writerow(["kind", "name", "view", "count", "units"])
    if HEAD:
      W.writerow(["headline", "functions", "all", HEAD["total"], ""])
      W.writerow(["headline", "matched by bytes", "all", HEAD["total"], ""])
      W.writerow(["headline", "matched under the rules, game", "all", HEAD["clean"], ""])
      W.writerow(["headline", "matched under the rules, library exempt", "all", HEAD["library"], ""])
      W.writerow(["headline", "game matching notes", "all", HEAD["exception"], ""])
      W.writerow(["headline", "game functions with [match] findings", "all", HEAD["findings"], ""])
    for RULE in ALL_RULES:
      for V, IDX in (("mwcc", 0), ("host", 1), ("union", 2)):
        TOT = sum(C[RULE][IDX] for C in COUNTS.values() if RULE in C)
        UNITS = sum(1 for C in COUNTS.values() if RULE in C and C[RULE][IDX])
        W.writerow(["rule", RULE, V, TOT, UNITS])
    FORMS = Counter()
    for UNIT, FUNC, LINE, VIEW_, RULE, FORM, TEXT, STATUS in ROWS:
      if STATUS in ("match", "exception", "advisory"):
        FORMS[(RULE, FORM, VIEW_)] += 1
    for (RULE, FORM, VIEW_), N in sorted(FORMS.items()):
      W.writerow(["form", RULE + "/" + FORM, VIEW_, N, ""])
    for D, FILES, N in library_census(ROOTDIR):
      W.writerow(["library", D, "files %d" % FILES, N, "exempt asm lines"])
    STAT = Counter(R[7] for R in ROWS)
    for S, N in sorted(STAT.items()):
      W.writerow(["status", S, "all", N, ""])
  # ranked
  POINTERS = Counter()
  for UNIT, FUNC, LINE, VIEW_, RULE, FORM, TEXT, STATUS in ROWS:
    if FORM == "M2C_FIELD:ptr" and STATUS in ("match", "exception") and VIEW_ in ("mwcc", "both"):
      POINTERS[UNIT] += 1
  RANK = []
  for UNIT, C in COUNTS.items():
    UNION = sum(C[R][2] for R in MATCH_RULES if R in C)
    if not UNION:
      continue
    TESTED = bool(COVER & set(RESULTS[UNIT]["funcs"].get("mwcc", []))) if UNIT in RESULTS else False
    RANK.append((UNIT, TESTED, UNION, POINTERS[UNIT], RESULTS[UNIT]["exception"], C))
  RANK.sort(key=lambda X: (not X[1], X[4], -X[2], X[0]))
  with open(OUTDIR / "ranked.tsv", "w", newline="") as F:
    W = csv.writer(F, delimiter="\t", lineterminator="\n")
    W.writerow(["rank", "unit", "port_tested", "exception", "match_union", "pointer_sites"]
               + [R for R in MATCH_RULES] + ["advisory_union"])
    for X, (UNIT, TESTED, UNION, PTR, EXC, C) in enumerate(RANK, 1):
      ADV = sum(C[R][2] for R in ADVISORY_RULES if R in C)
      W.writerow([X, UNIT, "yes" if TESTED else "no", "yes" if EXC else "no", UNION, PTR]
                 + [C.get(R, (0, 0, 0))[2] for R in MATCH_RULES] + [ADV])
  return RANK


def write_rows(PATH, ROWS):
  Path(PATH).parent.mkdir(parents=True, exist_ok=True)
  with open(PATH, "w", newline="") as F:
    W = csv.writer(F, delimiter="\t", lineterminator="\n")
    W.writerow(["unit", "function", "line", "view", "rule", "form", "text", "status"])
    for R in ROWS:
      W.writerow([R[0], R[1], R[2], R[3], R[4], R[5], R[6].replace("\t", " ").replace("\n", " "), R[7]])


def print_headline(HEAD, COUNTS, RESULTS, ROWS):
  if HEAD:
    print("functions matched by bytes: %d (game %d, library %d)" % (HEAD["total"], HEAD["game"], HEAD["library"]))
    UNDER = HEAD["clean"] + HEAD["library"]
    print("functions matched under the rules: %d (game %d clean, library %d exempt)"
          % (UNDER, HEAD["clean"], HEAD["library"]))
    print("game functions with matching notes: %d, with [match] findings: %d"
          % (HEAD["exception"], HEAD["findings"]))
  for RULE in ALL_RULES:
    T = [sum(C[RULE][X] for C in COUNTS.values() if RULE in C) for X in (0, 1, 2)]
    print("  %-13s %-8s mwcc %6d  host %6d  union %6d" % (RULE, "[match]" if RULE in MATCH_RULES else "advisory", *T))
  MARKED = sum(1 for R in ROWS if R[7] == "marked")
  ALLOWED = sum(1 for R in ROWS if R[7] == "allowed")
  print("  marked findings %d, allowed asm functions %d" % (MARKED, ALLOWED))


def main():
  AP = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  AP.add_argument("--check", action="store_true", help="fail when a [match] count rises above the baseline")
  AP.add_argument("--update", action="store_true", help="rewrite the baseline (parent only)")
  AP.add_argument("--root", default=str(ROOT), help="tree root, default the repo")
  AP.add_argument("--out", help="output dir, default build/rules under the root")
  AP.add_argument("--rows", help="findings file, default build/rule_check/findings.tsv under the root")
  AP.add_argument("--files", nargs="*", help="limit --check and the printed rows to these units")
  AP.add_argument("--no-cache", action="store_true")
  AP.add_argument("--jobs", type=int, default=min(24, os.process_cpu_count() or 4))
  AP.add_argument("--print-rows", action="store_true", help="print every finding row of --files")
  AP.add_argument("--list-asm", action="store_true", help="list whole-function asm bodies, not in the allowlist")
  AP.add_argument("--scan", nargs="*", help="scan these files (candidates outside src/game too), print their rows, exit 1 on a [match] row")
  AP.add_argument("--no-write", action="store_true", help="skip summary.tsv and ranked.tsv")
  A = AP.parse_args()
  START = time.time()
  ROOTDIR = Path(A.root).resolve()
  OUTDIR = Path(A.out) if A.out else ROOTDIR / OUTPUT
  SOURCES, RESULTS = collect(ROOTDIR, A.jobs, not A.no_cache)
  if A.scan:
    for F in A.scan:
      REL = os.path.relpath(os.path.abspath(F), ROOTDIR)
      RESULTS[REL] = scan_file((str(ROOTDIR), REL))
  ALLOW = load_allow(ROOTDIR)
  ROWS = classify(RESULTS, ALLOW, ROOTDIR, load_exceptions(ROOTDIR))
  if A.scan:
    WANT = {os.path.relpath(os.path.abspath(F), ROOTDIR) for F in A.scan}
    BAD = [R for R in ROWS if R[0] in WANT and R[7] in ("match", "exception")]
    for R in BAD:
      print("\t".join(str(X) for X in R))
    print("rule_check --scan: %d [match] findings in %d files" % (len(BAD), len(WANT)))
    return 1 if any(R[7] == "match" for R in BAD) else 0
  COUNTS = count_rows(ROWS)
  if A.list_asm:
    for R in ROWS:
      if R[4] == "no-asm" and R[5] == "function" and R[7] != "allowed":
        print("%s\t%s\t%d" % (Path(R[0]).name, R[1], R[2]))
    return 0
  HEAD = headline(ROOTDIR, ROWS, RESULTS, load_exceptions(ROOTDIR))
  COVER = read_coverage(ROOTDIR)
  write_rows(Path(A.rows) if A.rows else ROOTDIR / ROWS_FILE, ROWS)
  if not A.no_write:
    write_outputs(ROOTDIR, OUTDIR, ROWS, COUNTS, RESULTS, HEAD, COVER)
  print_headline(HEAD, COUNTS, RESULTS, ROWS)
  if A.files:
    WANT = {os.path.relpath(os.path.abspath(F), ROOTDIR) for F in A.files}
  else:
    WANT = set(SOURCES)
  if A.print_rows:
    for R in ROWS:
      if R[0] in WANT:
        print("\t".join(str(X) for X in R))
  BASE_PATH = OUTDIR / "baseline.tsv"
  if A.update:
    write_baseline(BASE_PATH, COUNTS)
    print("baseline updated: %s" % BASE_PATH)
  if A.check:
    BASE = read_baseline(BASE_PATH)
    BAD = gate(COUNTS, BASE, WANT) + gate_totals(COUNTS, BASE)
    if BAD:
      for UNIT, RULE, V, OLD, NOW in BAD[:60]:
        print("FAIL %s: %s (%s) %d -> %d" % (UNIT, RULE, V, OLD, NOW))
      if len(BAD) > 60:
        print("... and %d more" % (len(BAD) - 60))
      print("rule_check --check: %d counts above the baseline" % len(BAD))
      return 1
    print("rule_check --check: no [match] count above the baseline (%d units)" % len(WANT))
  print("done in %.1f s" % (time.time() - START))
  return 0


if __name__ == "__main__":
  sys.exit(main())
