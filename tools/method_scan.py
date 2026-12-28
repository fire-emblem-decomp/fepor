#!/usr/bin/env python3
"""Check what the host's class methods do in the vtable slot they stand for.

slot_scan.py finds slots the host never fills. This scan reads the filled ones: for every native table bound to a host
class it takes the slot's original function and the method the host class (or a base) runs there. A method settles itself
- when it is one call of that function with `this` and its parameters in order (casts and view helpers are looked through),
- when both do nothing or return the same constant (read from main.dol).
Every other method has a body of its own and needs a row in tools/method_allow.tsv that says who compared it.

Free functions only the host compiles (src/game, include/game and port/src/host/rt_*) have no slot to check. Each needs a row in
tools/free_allow.tsv with what it stands for. The byte swaps port_swap_* and port_fix_* are left out, tools/port_disc.py writes
and checks them.

Every row ends with a hash of the reviewed text (parameters and body, without comments and spacing). When the text changes the
check fails until somebody compares it again and runs --accept NAME, which also fills in the hash of a new row.

It uses the class tables of the last slot_scan run (build/slot_scan/results.pickle), so run that first.

--check fails on a body without a row, on a changed body, on a stale row and on a row without a reason. methods.tsv (in --out)
lists the methods.
"""

import argparse
from collections import defaultdict
import hashlib
from pathlib import Path
import pickle
import re
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import rule_check as RC
import slot_scan as SS
from unit_paths import game_sources

RESULTS = Path("build/slot_scan/results.pickle")
ALLOW = Path("tools/method_allow.tsv")
FREE_ALLOW = Path("tools/free_allow.tsv")
OUT_DEFAULT = Path("build/slot_scan/methods.tsv")
SDA13, SDA2 = 0x8037D860, 0x8037E620
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "catch", "defined"}
TOKEN = re.compile(r'"[^"\n]*"|\'[^\'\n]*\'|[A-Za-z_]\w*|::|\S')
VIEWS = ("PORT_CAST", "PROC_OF", "process_of", "menu_process", "window_record", "PROC_VIEW_OF")
VERDICTS = {"same", "deliberate", "host guard", "host only"}


def match(TOKENS, i, OPEN, CLOSE):
  """index of the token that closes the one at i"""
  DEPTH = 0
  while i < len(TOKENS):
    DEPTH += (TOKENS[i][0] == OPEN) - (TOKENS[i][0] == CLOSE)
    if not DEPTH:
      return i
    i += 1
  return None


def methods(TEXT):
  """(class, name, parameters, first line, body) of every method defined in a preprocessed source, and where the text starts and ends"""
  T = [(M.group(0), M.start(), M.end()) for M in TOKEN.finditer(TEXT)]
  OUT, SCOPES = [], []
  i = 0
  while i < len(T):
    WORD = T[i][0]
    if WORD in ("struct", "class") and i + 1 < len(T) and re.match(r"[A-Za-z_]", T[i + 1][0]) and (not i or T[i - 1][0] not in ("<", ",")):
      j = i + 2
      while j < len(T) and T[j][0] not in "{;()*=,&":
        j += 1
      if j < len(T) and T[j][0] == "{":
        SCOPES.append(T[i + 1][0])
        i = j + 1
        continue
    if WORD == "{":
      SCOPES.append("extern" if i and (T[i - 1][0].startswith('"') or "namespace" in (T[i - 1][0], T[i - 2][0])) else "")
    elif WORD == "}":
      if SCOPES:
        SCOPES.pop()
    elif re.match(r"[A-Za-z_]", WORD) and WORD not in KEYWORDS and i + 1 < len(T) and T[i + 1][0] == "(" and (not SCOPES or SCOPES[-1]):
      CLASS = SCOPES[-1] if SCOPES and SCOPES[-1] != "extern" else ""
      BEFORE = i - 1
      NAME = WORD
      if i and T[BEFORE][0] == "~":
        NAME = "~" + NAME
        BEFORE -= 1
      if BEFORE >= 1 and T[BEFORE][0] == "::":
        CLASS = T[BEFORE - 1][0]
      END = match(T, i + 1, "(", ")")
      j = END + 1 if END is not None else len(T)
      # qualifiers and an initializer list, whose members may use braces
      LIST = False
      while j < len(T) and T[j][0] not in "{;=}":
        LIST |= T[j][0] == ":"
        if T[j][0] == "(":
          j = match(T, j, "(", ")") or len(T)
        elif LIST and j + 1 < len(T) and T[j + 1][0] == "{" and re.match(r"[A-Za-z_]", T[j][0]):
          j = match(T, j + 1, "{", "}") or len(T)
        j += 1
      if j < len(T) and T[j][0] == "{":
        STOP = match(T, j, "{", "}")
        if STOP is None:
          break
        if CLASS:
          OUT.append((CLASS, NAME, TEXT[T[i + 1][2]:T[END][1]], TEXT.count("\n", 0, T[i][1]) + 1, TEXT[T[j][2]:T[STOP][1]].strip(), T[i + 1][1], T[STOP][2]))
        i = STOP
    i += 1
  return OUT


def free_functions(TEXT):
  """(name, first line, start, end) of every function outside a class in a preprocessed source"""
  T = [(M.group(0), M.start(), M.end()) for M in TOKEN.finditer(TEXT)]
  OUT, SCOPES = [], []
  i = 0
  while i < len(T):
    WORD, BEFORE = T[i][0], T[i - 1][0] if i else ""
    if WORD in ("struct", "class", "union", "enum"):
      j = i + 1
      while j < len(T) and T[j][0] not in "{;()=,&*>":
        j += 1
      if j < len(T) and T[j][0] == "{":
        SCOPES.append("class")
        i = j + 1
        continue
    if WORD == "{":
      SCOPES.append("extern" if BEFORE.startswith('"') or "namespace" in (BEFORE, T[i - 2][0] if i > 1 else "") else "other")
    elif WORD == "}":
      if SCOPES:
        SCOPES.pop()
    elif re.match(r"[A-Za-z_]", WORD) and WORD not in KEYWORDS and i + 1 < len(T) and T[i + 1][0] == "(" and all(S == "extern" for S in SCOPES):
      END = match(T, i + 1, "(", ")")
      if END is None:
        break
      if END + 1 < len(T) and T[END + 1][0] == "{":
        STOP = match(T, END + 1, "{", "}")
        if STOP is None:
          break
        if BEFORE not in ("::", "~", ":", ",", "operator") and WORD != "throw" and not WORD.isupper():
          OUT.append((WORD, TEXT.count("\n", 0, T[i][1]) + 1, T[i + 1][1], T[STOP][2]))
        i = STOP
    i += 1
  return OUT


def active(TEXT, VIEW):
  """the text one compiler sees, once with its strings masked and once with them, both with the same offsets"""
  MASKED = RC.strip_source(TEXT)
  PLAIN = RC.COMMENT.sub(lambda M: re.sub(r"[^\n]", " ", M[0]) if M[0][0] == "/" else M[0], TEXT)
  ACTIVE = RC.preprocess(MASKED, VIEW)[0]
  LINES = [P if A == S else A for A, S, P in zip(ACTIVE.split("\n"), MASKED.split("\n"), PLAIN.split("\n"))]
  return ACTIVE, "\n".join(LINES)


def digest(*TEXTS):
  return hashlib.sha1("\n".join(sorted(" ".join(TOKEN.findall(T)) for T in TEXTS)).encode()).hexdigest()[:10]


def game_files():
  return [Path(P) for P in game_sources(".c", ".cpp", ".inc")] + \
    sorted(Path("include/game").rglob("*.h"))


def host_free_functions(IMAGE):
  """{(name, file): (first line, hash)} of the functions only the host compiles"""
  HOST, NATIVE = defaultdict(list), set(IMAGE.NAMES.values())
  for F in game_files():
    NATIVE |= {R[0] for R in free_functions(active(F.read_text(errors="replace"), dict(RC.VIEWS["mwcc"]))[0])}
  for F in game_files() + sorted(Path("port/src/host").glob("rt_*.c*")):
    ACTIVE, PLAIN = active(F.read_text(errors="replace"), dict(RC.VIEWS["host"], __cplusplus="201703"))
    for NAME, LINE, START, END in free_functions(ACTIVE):
      if not NAME.startswith(("port_swap_", "port_fix_")):
        HOST[(NAME, F.as_posix())].append((LINE, PLAIN[START:END]))
  return {K: (R[0][0], digest(*(T for _, T in R))) for K, R in HOST.items() if K[0] not in NATIVE}


def host_methods():
  OUT = defaultdict(list)
  FILES = game_files() + sorted(Path("port/src/host").glob("rt_*.cpp"))
  VIEW = dict(RC.VIEWS["host"], __cplusplus="201703")
  for F in FILES:
    TEXT = F.read_text(errors="replace")
    if "::" not in TEXT and "struct" not in TEXT and "class" not in TEXT:
      continue
    ACTIVE, PLAIN = active(TEXT, VIEW)
    for CLASS, NAME, PARAMETERS, LINE, BODY, START, END in methods(ACTIVE):
      OUT[(CLASS, NAME)].append((F.as_posix(), LINE, PARAMETERS, BODY, TEXT, PLAIN[START:END]))
  return OUT


def arguments(TEXT):
  OUT, DEPTH, PART = [], 0, ""
  for X in TEXT:
    DEPTH += (X in "([{") - (X in ")]}")
    if X == "," and not DEPTH:
      OUT.append(PART.strip())
      PART = ""
    else:
      PART += X
  return OUT + [PART.strip()] if PART.strip() else OUT


def parameter_names(TEXT):
  return [re.search(r"(\w+)\s*(?:\[.*)?$", P)[1] if re.search(r"\w[\s*&]+\w+\s*(?:\[.*)?$", P) else "" for P in arguments(TEXT) if P != "void"]


def bare(TEXT):
  """an argument without its casts"""
  BEFORE = None
  while BEFORE != TEXT:
    BEFORE = TEXT
    TEXT = re.sub(r"^\((?:const\s+)?(?:struct\s+)?\w+\s*\**\)\s*", "", TEXT.strip())
    M = re.match(r"^(?:static_cast|reinterpret_cast|const_cast)\s*<[^>]*>\s*\((.*)\)$", TEXT) or \
      re.match(r"^(?:" + "|".join(VIEWS) + r")\s*\((?:[^,()]*,)?\s*(.*)\)$", TEXT)
    TEXT = M[1] if M else TEXT
  return TEXT


class Dol:
  def __init__(SELF):
    SELF.RAW = SS.DOL.read_bytes()
    HEAD = struct.unpack(">18I18I18I", SELF.RAW[:216])
    SELF.SECTIONS = [(HEAD[18 + i], HEAD[36 + i], HEAD[i]) for i in range(18) if HEAD[36 + i]]
    SELF.FUNCTIONS, SELF.NAMES = {}, {}
    for L in SS.SYMBOLS.read_text().splitlines():
      M = SS.SYMBOL.match(L)
      if M:
        SELF.NAMES[int(M[3], 16)] = M[1]
        if M[4] == "function":
          SELF.FUNCTIONS[M[1]] = (int(M[3], 16), int(M[5] or "0", 16))

  def read(SELF, ADDRESS, SIZE):
    for START, LENGTH, OFFSET in SELF.SECTIONS:
      if START <= ADDRESS < START + LENGTH:
        return SELF.RAW[OFFSET + ADDRESS - START:OFFSET + ADDRESS - START + SIZE]
    return b""

  def constant(SELF, NAME):
    """what a function that only returns a constant gives back: () for nothing, a number, a string address as ("at", address) or None"""
    ADDRESS, SIZE = SELF.FUNCTIONS.get(NAME, (0, 0))
    if not 4 <= SIZE <= 16:
      return None
    WORDS = struct.unpack(f">{SIZE // 4}I", SELF.read(ADDRESS, SIZE))
    if WORDS[-1] != 0x4E800020:
      return None
    LOW = lambda W: (W & 0xFFFF) - ((W & 0x8000) << 1)
    if len(WORDS) == 1:
      return ()
    if len(WORDS) == 2 and WORDS[0] >> 16 == 0x3860:
      return LOW(WORDS[0])
    if len(WORDS) == 2 and WORDS[0] >> 16 in (0xC02D, 0xC022):
      return struct.unpack(">f", SELF.read((SDA13 if WORDS[0] >> 16 == 0xC02D else SDA2) + LOW(WORDS[0]), 4))[0]
    if len(WORDS) >= 3 and WORDS[0] >> 16 == 0x3C60 and all(W >> 16 == 0x3863 for W in WORDS[1:-1]):
      return "at", ((WORDS[0] & 0xFFFF) << 16) + sum(map(LOW, WORDS[1:-1]))
    return None


def same_constant(DOL, VALUE, BODY, RAW):
  if VALUE is None:
    return False
  if VALUE == ():
    return BODY in ("", "return;")
  M = re.fullmatch(r"return\s+(.+?)\s*;", BODY)
  if not M:
    return False
  if isinstance(VALUE, tuple):
    TEXT = re.search(r'"((?:\\.|[^"\\])*)"', RAW)
    HELD = DOL.read(VALUE[1], 256).split(b"\0")[0]
    return DOL.NAMES.get(VALUE[1]) == M[1] or bool(TEXT) and TEXT[1].encode("latin1").decode("unicode_escape").encode("latin1") == HELD
  WORDS = {"NULL": 0, "nullptr": 0, "false": 0, "true": 1}
  try:
    return VALUE == (WORDS[M[1]] if M[1] in WORDS else float(M[1].rstrip("f")) if isinstance(VALUE, float) else int(M[1], 0))
  except ValueError:
    return False


def calls(NAME, PARAMETERS, BODY):
  """the body is one call of the original function with this and the parameters in order (it may leave the last ones out)"""
  M = re.search(r"\b" + re.escape(NAME) + r"\s*\(", BODY)
  if not M:
    return False
  DEPTH, i = 0, M.end() - 1
  while i < len(BODY):
    DEPTH += (BODY[i] == "(") - (BODY[i] == ")")
    if not DEPTH:
      break
    i += 1
  if BODY[:i].count(";") or BODY[i:].count(";") != 1 or "{" in BODY:
    return False
  GIVEN = [bare(A) for A in arguments(BODY[M.end():i])]
  return GIVEN == (["this"] + parameter_names(PARAMETERS))[:len(GIVEN)]


def rows():
  TREE = SS.Tree(pickle.loads(RESULTS.read_bytes()))
  TABLES = SS.native_tables()
  TABLES.update(SS.dol_tables(TABLES))
  METHODS, IMAGE = host_methods(), Dol()
  OUT, HASHES = {}, {}
  for TABLE, CLASS in sorted(SS.bind(TABLES, TREE).items()):
    for SLOT, NAME in enumerate(TABLES[TABLE]):
      OWNER, METHOD = TREE.host_entry(CLASS, SLOT) if NAME else (None, None)
      if METHOD is None or METHOD.startswith("~"):
        continue
      OWNER = re.sub(r"<.*>", "", OWNER).split("::")[-1]
      HASH = digest(*(R[5] for R in METHODS.get((OWNER, METHOD), [])))
      for FILE, LINE, PARAMETERS, BODY, TEXT, _ in METHODS.get((OWNER, METHOD), []):
        RAW = "\n".join(TEXT.split("\n")[LINE - 1:LINE + 2])
        KIND = "call" if calls(NAME, PARAMETERS, BODY) else "constant" if same_constant(IMAGE, IMAGE.constant(NAME), BODY, RAW) else "body"
        KEY = (f"{OWNER}::{METHOD}", NAME)
        if OUT.get(KEY, ("",))[0] != "body":
          OUT[KEY] = (KIND, TABLE, SLOT, f"{FILE}:{LINE}")
          HASHES[KEY] = HASH
  return OUT, HASHES, host_free_functions(IMAGE)


def read_allow(PATH):
  """{(name, original or file): [verdict, reason, hash]}"""
  OUT = {}
  for L in PATH.read_text().splitlines() if PATH.is_file() else []:
    if L and not L.startswith("#"):
      C = L.split("\t") + [""] * 3
      OUT[(C[0], C[1])] = C[2:5]
  return OUT


def accept(PATH, HASHES, NAMES):
  """write the hashes of the named bodies into their rows"""
  LINES, DONE = [], 0
  for L in PATH.read_text().splitlines():
    C = L.split("\t")
    if not L.startswith("#") and len(C) > 3 and C[0] in NAMES and (C[0], C[1]) in HASHES:
      L = "\t".join(C[:4] + [HASHES[(C[0], C[1])]])
      DONE += 1
    LINES.append(L)
  PATH.write_text("\n".join(LINES) + "\n")
  return DONE


def findings(WHAT, HASHES, ALLOWED, WHERE):
  FAIL = [f"new {WHAT} {K[0]}, {WHERE[K]}" for K in sorted(HASHES) if K not in ALLOWED]
  FAIL += [f"{K[0]} {K[1]} changed since it was compared, read it again and run --accept {K[0]} ({WHERE[K]})"
           for K, H in sorted(HASHES.items()) if K in ALLOWED and ALLOWED[K][2] != H]
  FAIL += [f"stale allow row {K[0]} {K[1]}" for K in ALLOWED if K not in HASHES]
  return FAIL + [f"row {K[0]} {K[1]} has verdict {R[0]!r} and reason {R[1]!r}" for K, R in ALLOWED.items() if R[0] not in VERDICTS or not R[1].strip()]


def main():
  P = argparse.ArgumentParser(description=__doc__.split("\n")[0])
  P.add_argument("--check", action="store_true", help="fail on a body without a row in tools/method_allow.tsv or tools/free_allow.tsv, or with a new text")
  P.add_argument("--accept", nargs="+", metavar="NAME", help="write the hash of a compared body (Class::method or function name) into its row")
  P.add_argument("--out", default=str(OUT_DEFAULT))
  O = P.parse_args()
  if not RESULTS.is_file():
    print(f"{RESULTS} is missing, run tools/slot_scan.py first")
    return 2
  ROWS, HASHES, FREE = rows()
  HASHES = {K: H for K, H in HASHES.items() if ROWS[K][0] == "body"}
  FREE_HASHES = {K: H for K, (_, H) in FREE.items()}
  if O.accept:
    COUNT = accept(ALLOW, HASHES, O.accept) + accept(FREE_ALLOW, FREE_HASHES, O.accept)
    print(f"{COUNT} rows written")
    return 0 if COUNT else 1
  ALLOWED, FREE_ALLOWED = read_allow(ALLOW), read_allow(FREE_ALLOW)
  Path(O.out).parent.mkdir(parents=True, exist_ok=True)
  with open(O.out, "w") as W:
    W.write("method\toriginal\tkind\ttable\tslot\tsource\tverdict\treason\n")
    for KEY, ROW in sorted(ROWS.items()):
      W.write("\t".join(map(str, KEY + ROW + tuple(ALLOWED.get(KEY, ("", ""))[:2]))) + "\n")
  COUNT = defaultdict(int)
  for ROW in ROWS.values():
    COUNT[ROW[0]] += 1
  print(f"{len(ROWS)} methods in a slot: {COUNT['call']} call the original's function, {COUNT['constant']} give its constant, {COUNT['body']} have a body")
  print(f"{len(FREE)} free functions only the host has")
  if not O.check:
    return 0
  FAIL = findings("body", HASHES, ALLOWED, {K: f"for {K[1]} ({R[3]}, slot {R[2]} of {R[1]})" for K, R in ROWS.items()})
  FAIL += findings("free function", FREE_HASHES, FREE_ALLOWED, {K: f"{K[1]}:{R[0]}" for K, R in FREE.items()})
  for L in FAIL:
    print(L)
  print(f"{len(FAIL)} findings")
  return 1 if FAIL else 0


if __name__ == "__main__":
  sys.exit(main())
