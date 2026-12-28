#!/usr/bin/env python3
"""Apply reviewed game names from a TSV while nothing else changes the tree."""

import argparse
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass
import os
from pathlib import Path
import re
import subprocess
import sys
from tempfile import NamedTemporaryFile, TemporaryDirectory

from game_symbols import CODE, CONFIG, IDENTIFIER, rename_identifier, symbol_rows
from libsync.elfdol import Elf
from name_pins import affected_profiles, compile_raw, rebase

KINDS = {"function", "global", "record", "member"}
C_FILES = {".c", ".cc", ".cp", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".inc", ".s", ".asm"}
TEXT_FILES = C_FILES | {".py", ".json", ".yml", ".yaml", ".txt", ".tsv", ".cmake", ".sh", ".ps1", ".md"}
C_TOKEN = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\[\s\S]|[^"\\])*"|\'(?:\\[\s\S]|[^\'\\])*\'|'
                     + IDENTIFIER)
SYMBOLS = CONFIG / "symbols.txt"
ROOTS = ("src", "include", "libs", "port", "tools", "config", "build/drafts")
SYMBOL_STEM = r"(?:fn|lbl)_[0-9A-Fa-f]{8}"
POSITION = re.compile(r"(?:Label\d|EntryStep\d|(?:Action|Wait|Tick|Destroy|Branch)Entry$|Step\d+$)")
RECORD = re.compile(rf"\b(?:struct|class|union)\s+({IDENTIFIER})\s*(?::[^;{{}}]+)?\s*\{{")


@dataclass(frozen=True)
class Row:
  address: str
  current: str
  proposed: str
  kind: str
  confidence: str
  evidence: str

  @property
  def label(SELF):
    return f"{SELF.address}\t{SELF.current}\t{SELF.proposed}"


def read_tsv(PATH, REQUIRED):
  with PATH.open(newline="", encoding="utf-8") as FILE:
    TABLE = csv.DictReader(FILE, delimiter="\t")
    if not TABLE.fieldnames or REQUIRED - set(TABLE.fieldnames):
      raise ValueError(f"{PATH}: expected columns {', '.join(sorted(REQUIRED))}")
    return list(TABLE)


def live_files():
  FILES = {Path("configure.py"), Path("docs/guessed-names.tsv"), *(Path("build/rules") / N
                                  for N in ("allow_asm.tsv", "exceptions.tsv"))}
  for ROOT in map(Path, ROOTS):
    for DIR, SUBDIRS, NAMES in os.walk(ROOT):
      SUBDIRS[:] = [N for N in SUBDIRS if N not in {"scratch", "__pycache__", ".git", ".venv"}]
      for NAME in NAMES:
        P = Path(DIR) / NAME
        # the tests of the tools make up their own sources, whose names are no names of the game
        if ROOT == Path("tools") and NAME.startswith("test_"):
          continue
        if P.suffix.lower() in TEXT_FILES and not P.is_symlink() and P != SYMBOLS:
          FILES.add(P)
  return sorted(FILES)


def select(ARGS):
  ROWS = read_tsv(ARGS.names, set(Row.__annotations__))
  EXCLUDED = {(R["address"], R["proposed"]): R["why"] for R in read_tsv(
    ARGS.exclude, {"address", "proposed", "why"})} if ARGS.exclude else {}
  for ENTRY in ROWS:
    R = Row(**{KEY: ENTRY[KEY] for KEY in Row.__annotations__})
    if R.kind not in ARGS.kind or (ARGS.confidence and R.confidence not in ARGS.confidence):
      continue
    if ARGS.record and (R.kind not in {"record", "member"} or R.address not in ARGS.record):
      continue
    if ARGS.address:
      if R.kind not in {"function", "global"}:
        continue
      LOW, HIGH = ARGS.address
      if not LOW <= int(R.address, 16) <= HIGH:
        continue
    WHY = EXCLUDED.get((R.address, R.proposed))
    if not WHY and (not R.evidence.strip() or re.search(r"\b(?:guess(?:ed)?|speculative|unverified)\b", R.evidence, re.I)):
      WHY = "no verified role evidence"
    if not WHY and R.kind in {"function", "global"}:
      if R.address[2:].lower() in R.proposed.lower() or re.fullmatch(SYMBOL_STEM, R.proposed):
        WHY = "name restates the address"
      elif POSITION.search(R.proposed):
        WHY = "name describes only a script position"
    yield R, WHY


def active_word_pattern(MAP):
  if not MAP:
    return None
  return re.compile(r"\b(?:" + "|".join(re.escape(K) for K in sorted(MAP, key=len, reverse=True)) + r")\b")


def rename_text(PATH, TEXT, MAP):
  if not MAP:
    return TEXT
  PAT = re.compile(rf"\b{IDENTIFIER}\b")

  def reference(TEXT):
    def token(M):
      # unit and manifest filenames are build identities
      if re.match(r"\.(?:c|cpp|cp|h|s|o|json|inc|asm)\b", TEXT[M.end():]):
        return M[0]
      return rename_identifier(M[0], MAP)
    return PAT.sub(token, TEXT)

  if PATH.suffix.lower() not in C_FILES:
    return reference(TEXT)

  def token(M):
    WORD = M[0]
    if WORD.startswith(("//", "/*")):
      return reference(WORD)
    if WORD.startswith(('"', "'")):
      LINE = TEXT[TEXT.rfind("\n", 0, M.start()) + 1:M.start()]
      if re.search(r"\b(?:asm|__asm__|PORT_STRINGIFY|GetProcAddress|dlsym)\s*\(", LINE):
        return reference(WORD)
      return WORD
    return rename_identifier(WORD, MAP)

  return C_TOKEN.sub(token, TEXT)


def registered_names(FILES, WANTED):
  PATTERN = active_word_pattern(WANTED)
  if not PATTERN:
    return {}
  FOUND = {}
  for P, T in FILES.items():
    if P.suffix.lower() not in C_FILES or not P.parts[0] in {"src", "include", "port", "libs"}:
      continue
    for M in PATTERN.finditer(T):
      FOUND.setdefault(M[0], P)
  if not FOUND:
    return {}
  # discard hits found only in a resource string or comment
  return {
    NAME: P for P, T in FILES.items() if P.suffix.lower() in C_FILES
      and P.parts[0] in {"src", "include", "port", "libs"} and PATTERN.search(T)
    for M in C_TOKEN.finditer(T) if (NAME := M[0]) in FOUND
  }


def defs_in(TEXT, NAME):
  # use lexical braces so comments, strings and anonymous members do not close the record
  CODE_TEXT = C_TOKEN.sub(lambda M: " " * len(M[0]) if not M[0][0].isidentifier() else M[0], TEXT)
  for M in RECORD.finditer(CODE_TEXT):
    if M[1] != NAME:
      continue
    DEPTH = 1
    for BRACE in re.finditer(r"[{}]", CODE_TEXT[M.end():]):
      DEPTH += 1 if BRACE[0] == "{" else -1
      if not DEPTH:
        yield M.end(), M.end() + BRACE.start(), CODE_TEXT
        break


def member_changes(ROWS, FILES, SITE_FILE, RENAMED_RECORDS):
  SITES = defaultdict(list)
  if SITE_FILE:
    for S in read_tsv(SITE_FILE, {"record", "current", "file", "line", "column", "role"}):
      P = Path(S["file"])
      if P not in FILES or P.suffix.lower() not in C_FILES:
        raise ValueError(f"{P}: member site is outside live C and C++ sources")
      SITES[S["record"], S["current"]].append((P, int(S["line"]), int(S["column"]), S["role"]))

  EDITS = defaultdict(dict)
  APPLIED = []
  for R in ROWS:
    OWNER = RENAMED_RECORDS.get(R.address, R.address)
    DEFS = [(P, START, END, CODE_TEXT) for P, T in FILES.items()
            if P.suffix.lower() in C_FILES and OWNER in T
            for START, END, CODE_TEXT in defs_in(T, OWNER)]
    if not DEFS:
      raise ValueError(f"{R.label}: no definition of {R.address}")
    OLD = active_word_pattern({R.current})
    NEW = active_word_pattern({R.proposed})
    DECLS = {(P, M.start()) for P, START, END, T in DEFS for M in OLD.finditer(T, START, END)}
    TARGETS = {(P, M.start()) for P, START, END, T in DEFS for M in NEW.finditer(T, START, END)}
    if not DECLS and TARGETS:
      continue
    if re.search(rf"(?m)^\s*#\s*define\s+{R.proposed}\b",
                 "\n".join(T for P, T in FILES.items() if P.suffix.lower() in C_FILES)):
      raise ValueError(f"{R.label}: field name collides with a macro")
    if not DECLS or TARGETS:
      raise ValueError(f"{R.label}: missing field or destination already exists in {R.address}")
    LOCATIONS = SITES.get((R.address, R.current))
    if not LOCATIONS:
      raise ValueError(f"{R.label}: provide a reviewed --member-sites TSV for this record and field")
    SEEN = set()
    for P, LINE, COL, ROLE in LOCATIONS:
      LINES = FILES[P].splitlines(keepends=True)
      if not 0 < LINE <= len(LINES) or not 0 < COL <= len(LINES[LINE - 1]):
        raise ValueError(f"{P}:{LINE}:{COL}: invalid member site")
      OFFSET = sum(map(len, LINES[:LINE - 1])) + COL - 1
      TOKEN = OLD.match(FILES[P], OFFSET)
      if not TOKEN or ROLE not in {"declaration", "reference", "layout", "annotation"}:
        raise ValueError(f"{P}:{LINE}:{COL}: stale or unclassified member site for {R.label}")
      PREFIX = LINES[LINE - 1][:COL - 1]
      if ROLE == "declaration":
        SEEN.add((P, OFFSET))
      elif ROLE == "layout" and not re.search(rf"\b(?:{OWNER}|{R.address})\s*[,)]", PREFIX):
        raise ValueError(f"{P}:{LINE}:{COL}: layout site needs the reviewed record type")
      elif ROLE == "reference" and not re.search(r"(?:->|\.|::)\s*$", PREFIX):
        raise ValueError(f"{P}:{LINE}:{COL}: mark implicit receivers and macros as annotation sites")
      if OFFSET in EDITS[P]:
        raise ValueError(f"{P}:{LINE}:{COL}: overlapping member sites")
      EDITS[P][OFFSET] = (TOKEN.end(), R.proposed)
    if SEEN != DECLS:
      raise ValueError(f"{R.label}: reviewed declarations do not cover all matching record definitions")
    APPLIED.append(R)
  return EDITS, APPLIED


def publish(CHANGES, ORIGINALS):
  STAGED = {}
  INSTALLED = []
  try:
    for P, T in CHANGES.items():
      if P.read_bytes() != ORIGINALS[P].encode("latin1"):
        raise ValueError(f"{P}: changed while preparing the rename")
      with NamedTemporaryFile(dir=P.parent, delete=False) as FILE:
        STAGED[P] = Path(FILE.name)
        FILE.write(T.encode("latin1"))
      STAGED[P].chmod(P.stat().st_mode)
    for P, TMP in STAGED.items():
      TMP.replace(P)
      INSTALLED.append(P)
  except BaseException:
    for P in reversed(INSTALLED):
      P.write_bytes(ORIGINALS[P].encode("latin1"))
    raise
  finally:
    for TMP in STAGED.values():
      TMP.unlink(missing_ok=True)


def address_range(VALUE):
  LOW, SEP, HIGH = VALUE.partition("-")
  try:
    BOUNDS = (int(LOW, 16), int(HIGH if SEP else LOW, 16))
    if BOUNDS[0] <= BOUNDS[1]:
      return BOUNDS
  except ValueError:
    pass
  raise argparse.ArgumentTypeError("expected an inclusive hexadecimal START-END")


def main():
  P = argparse.ArgumentParser(description=__doc__)
  P.add_argument("names", type=Path)
  P.add_argument("-n", "--dry-run", action="store_true")
  P.add_argument("--kind", type=lambda S: set(S.split(",")), default=KINDS)
  P.add_argument("--confidence", type=lambda S: set(S.split(",")))
  P.add_argument("--address", type=address_range)
  P.add_argument("--record", action="append", help="limit member or record work to a named type")
  P.add_argument("--exclude", type=Path, help="reviewed TSV with address, proposed and why columns")
  P.add_argument("--member-sites", type=Path,
                 help="reviewed TSV with record, current, file, line, column and role")
  P.add_argument("--map-out", type=Path, help="write the applied symbol spellings as current/proposed TSV")
  ARGS = P.parse_args()
  if not ARGS.kind <= KINDS:
    P.error(f"unknown kinds: {sorted(ARGS.kind - KINDS)}")
  if ARGS.dry_run and ARGS.map_out:
    P.error("--map-out requires an applied rename")

  FILES = {P: P.read_bytes().decode("latin1") for P in live_files() if P.is_file()}
  if ARGS.map_out:
    PROTECTED = {*FILES, SYMBOLS, ARGS.names, ARGS.exclude, ARGS.member_sites}
    if ARGS.map_out.resolve() in {P.resolve() for P in PROTECTED if P is not None}:
      P.error("--map-out must use a separate output path")
    if not ARGS.map_out.parent.is_dir() or ARGS.map_out.is_dir():
      P.error("--map-out needs a file path in an existing directory")
  ROWS = list(select(ARGS))
  ALL_SYMBOLS = defaultdict(list)
  for NAME, SECTION, ADDRESS, ATTRS in symbol_rows():
    ALL_SYMBOLS[NAME].append((SECTION, ADDRESS, ATTRS))
  ELF = Path("build/GFEP01/main.elf")
  LINKED = set()
  if ELF.is_file() and any(R.kind == "record" and not WHY for R, WHY in ROWS):
    for OBJECT in (ELF, *Path("build/GFEP01/src/game").rglob("*.o")):
      LINKED.update(Y["name"] for Y in Elf(OBJECT).syms if Y["name"])
    LINKED.update(ALL_SYMBOLS)
  EXISTING = registered_names(FILES, {R.proposed for R, WHY in ROWS if not WHY and R.kind != "member"})
  DESTINATIONS = Counter(R.proposed for R, WHY in ROWS if not WHY and R.kind != "member")
  KEYS = Counter((R.address, R.current) if R.kind == "member" else R.current for R, WHY in ROWS if not WHY)
  SYMBOL_MAP = {}
  RECORD_MAP = {}
  RENAMED_RECORDS = {}
  MEMBERS = []
  HARD = 0
  for R, WHY in ROWS:
    if WHY:
      print(f"skip\t{R.label}\t{WHY}")
      continue
    REFUSAL = None
    if not all(re.fullmatch(IDENTIFIER, NAME) for NAME in (R.current, R.proposed)):
      REFUSAL = "expected plain identifiers"
    elif KEYS[(R.address, R.current) if R.kind == "member" else R.current] > 1:
      REFUSAL = "source has competing proposals"
    elif R.kind == "member":
      MEMBERS.append(R)
      continue
    elif DESTINATIONS[R.proposed] > 1:
      REFUSAL = "destination has competing proposals"
    elif R.kind == "record":
      if not LINKED:
        REFUSAL = "build main.elf before checking type linkage"
      elif any(f"{len(R.current)}{R.current}" in NAME for NAME in LINKED):
        REFUSAL = "record appears in compiler linkage and needs trial mangling"
      else:
        DEFS = [P for P, T in FILES.items() if P.suffix.lower() in C_FILES and R.current in T
                and any(defs_in(T, R.current))]
        if not DEFS and R.proposed in EXISTING and any(
            defs_in(FILES[EXISTING[R.proposed]], R.proposed)):
          RENAMED_RECORDS[R.current] = R.proposed
          continue
        if len(DEFS) != 1:
          REFUSAL = "record does not have one unambiguous definition"
        elif any(re.search(rf"(?:->|\.|#\s*define\s+)\s*{R.current}\b", T)
                 for P, T in FILES.items() if P.suffix.lower() in C_FILES and R.current in T):
          REFUSAL = "record spelling also appears as a field, macro or path"
        elif R.proposed in EXISTING or R.proposed in ALL_SYMBOLS:
          REFUSAL = f"destination already exists in {EXISTING.get(R.proposed, SYMBOLS)}"
        else:
          RECORD_MAP[R.current] = R.proposed
    else:
      ADDRESS = int(R.address, 16)
      OLD = ALL_SYMBOLS[R.current]
      NEW = ALL_SYMBOLS[R.proposed]
      VALID = lambda S: S[1] == ADDRESS and ((S[0] in CODE and "type:function" in S[2]) == (R.kind == "function"))
      if not OLD and len(NEW) == 1 and VALID(NEW[0]):
        continue
      if len(OLD) != 1 or not VALID(OLD[0]):
        REFUSAL = "current symbol does not resolve uniquely at the requested address and kind"
      elif NEW or R.proposed in EXISTING:
        REFUSAL = f"destination already exists in {EXISTING.get(R.proposed, SYMBOLS)}"
      else:
        SYMBOL_MAP[R.current] = R.proposed
    if REFUSAL:
      HARD += 1
      print(f"refuse\t{R.label}\t{REFUSAL}")

  try:
    FIELD_EDITS, APPLIED_MEMBERS = member_changes(MEMBERS, FILES, ARGS.member_sites, RENAMED_RECORDS)
  except ValueError as ERROR:
    print(f"refuse\t{ERROR}")
    return 1
  CHANGES = {}
  for NAME, NEW in sorted((SYMBOL_MAP | RECORD_MAP).items()):
    print(f"rename\t{NAME}\t{NEW}")
  for R in APPLIED_MEMBERS:
    print(f"rename\t{R.address}.{R.current}\t{R.proposed}")
  for PATH, TEXT in FILES.items():
    REVISED = TEXT
    for START, (END, NEW) in sorted(FIELD_EDITS.get(PATH, {}).items(), reverse=True):
      REVISED = REVISED[:START] + NEW + REVISED[END:]
    REVISED = rename_text(PATH, REVISED, SYMBOL_MAP | RECORD_MAP)
    if REVISED != TEXT:
      CHANGES[PATH] = REVISED
  FILES[SYMBOLS] = SYMBOLS.read_bytes().decode("latin1")
  REVISED = re.sub(r"^([^\s]+)(?= = \S+:0x[0-9A-Fa-f]+;)",
                   lambda M: SYMBOL_MAP.get(M[0], M[0]), FILES[SYMBOLS], flags=re.M)
  if REVISED != FILES[SYMBOLS]:
    CHANGES[SYMBOLS] = REVISED
  PINNED = affected_profiles(FILES, SYMBOL_MAP)
  for PATH in sorted(CHANGES.keys() | PINNED.keys()):
    print(f"file\t{PATH}")
  print(f"{len(SYMBOL_MAP)} symbols, {len(RECORD_MAP)} records, "
        f"{sum(map(len, FIELD_EDITS.values()))} member sites, {len(CHANGES.keys() | PINNED.keys())} files, {HARD} refused")
  if ARGS.dry_run:
    return 0
  if HARD:
    raise ValueError("rename refused without writing files; review the rows or supply --exclude")
  if PINNED:
    with TemporaryDirectory(prefix="name_pins_", dir="build") as NAME:
      DIRECTORY = Path(NAME)
      BASELINES = {P: compile_raw(U, DIRECTORY / P.stem / "before") for P, U in PINNED.items()}
      publish(CHANGES, FILES)
      try:
        UPDATED = {
          P: rebase(FILES[P], BASELINES[P], compile_raw(U, DIRECTORY / P.stem / "after"),
                    SYMBOL_MAP, DIRECTORY / P.stem)
          for P, U in PINNED.items()
        }
        publish(UPDATED, {P: CHANGES.get(P, FILES[P]) for P in UPDATED})
      except BaseException:
        publish({P: FILES[P] for P in CHANGES}, CHANGES)
        raise
  else:
    publish(CHANGES, FILES)
  if ARGS.map_out and SYMBOL_MAP:
    ARGS.map_out.write_text("current\tproposed\n" + "".join(f"{A}\t{B}\n" for A, B in sorted(SYMBOL_MAP.items())))
  return 0


if __name__ == "__main__":
  try:
    sys.exit(main())
  except subprocess.CalledProcessError as ERROR:
    sys.exit(f"apply_names.py: compiler check failed: {ERROR.stderr}")
  except (OSError, ValueError) as ERROR:
    sys.exit(f"apply_names.py: {ERROR}")
