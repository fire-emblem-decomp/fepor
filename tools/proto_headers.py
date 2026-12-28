#!/usr/bin/env python3
# generate shared game prototypes and replace matching local declarations
import argparse
import collections
import json
from pathlib import Path
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache

from game_symbols import IDENTIFIER, game_functions
from host_survey import check as host_check
from proto_table import DECL, scan, split_params
from proto_regroup import MARK, home, write as folder_header
from unit_paths import game_headers, game_sources, is_merged

OUT = Path('include/game/proto')
PRELUDE = '#include "m2c/m2c_prelude.h"'
CPP_PART = re.compile(r'^#if defined\(__cplusplus\) && !defined\(\w+_CPP\)$', re.M)
INCLUDE = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.M)
PRIM = set('void sptr uptr s8 u8 s16 u16 s32 u32 s64 u64 f32 f64 char int short long unsigned signed float double const volatile register struct union enum BOOL bool size_t M2C_UNK M2C_UNK8 M2C_UNK16 M2C_UNK32 M2C_UNK64 __restrict'.split())
GENERIC = {'Obj', 'Unit', 'Side', 'Slot'}
TAG = re.compile(r'\b(?:struct|union|class|enum)\s+(\w+)\s*(?::[^;{}]+)?\s*\{')
CALLBACK = re.compile(r'^[ \t]*typedef\s+([^;{}()]+?)\(\s*\*\s*(\w+)\s*\)\s*(\([^;{}]*?\))\s*;', re.M)
FORWARD = re.compile(r'^[ \t]*typedef\s+(?:struct|union|class|enum)\s+(\w+)\s+(\w+)\s*;', re.M)
TYPEDEF = re.compile(r'\btypedef\s+((?:[^;{}]|\{(?:[^{}]|\{[^{}]*\})*\})+);')
PROTOTYPE = re.compile(rf'^[ \t]*(?!typedef\b|return\b)[A-Za-z_][^;\n{{}}#]*?\b({IDENTIFIER})\s*\([^;{{}}]*?\)\s*;', re.M)
SIG = re.compile(rf'(.+?)\b({IDENTIFIER})\s*\((.*)\)$')
STORAGE = re.compile(r'^(?:(?:extern(?: "C")?|PORT_C_ENTRY|inline|register)\s+)+')
CPP_ON = re.compile(r'^\s*#\s*pragma\s+cplusplus\s+on\b')
GUARDS = re.compile(r'^\s*#\s*(if|ifdef|ifndef|endif)\b')
# a function used only by address, declared as data: extern char fn_X[];
ARRAY = re.compile(rf'^\s*extern\s+(?:"C"\s+)?(?:char|u8)\s+({IDENTIFIER})\s*\[\s*\]\s*;\s*$')


def type_names(TEXT):
  TAGS = set(TAG.findall(TEXT))
  ALIASES = set()
  for BODY in TYPEDEF.findall(TEXT):
    M = re.search(r'\(\s*\*\s*(\w+)\s*\)|\b(\w+)\s*(?:\[[^\]]*\]\s*)*$', BODY)
    if M:
      ALIASES.add(M[1] or M[2])
  return TAGS, ALIASES


def forward_names(TEXT):
  # names this text only declares: typedef struct T T; with no body for T here
  TAGS = set(TAG.findall(TEXT))
  return {M[2] for M in FORWARD.finditer(TEXT) if M[1] not in TAGS and M[2] not in TAGS}


# elaborated type keywords and __restrict do not change a prototype's type, so they never decide whether two lines agree
IGNORED = {'struct', 'union', 'class', 'enum', '__restrict', 'register'}


def tokens(TEXT):
  return tuple(T for T in re.findall(r'\w+|[^\w\s]', TEXT) if T not in IGNORED)


def signature(TEXT):
  M = SIG.fullmatch(STORAGE.sub('', TEXT.strip()))
  if not M:
    return None
  RET, _, PARAMS = M.groups()
  TYPES = [RET.strip()]
  for PARAM in split_params(PARAMS):
    PARAM = re.sub(r'(\(\s*\*\s*)\w+(?=\s*\))', r'\1', PARAM)
    M = re.fullmatch(r'(.+?)(?<=[\s*&])([A-Za-z_]\w*)(\s*(?:\[[^\]]*\]\s*)*)', PARAM)
    if M and (M[2] not in PRIM or M[3]):
      PREFIX = set(re.findall(r'\w+', M[1])) - {'const', 'volatile', 'struct', 'union', 'enum', 'class', '__restrict'}
      if PREFIX:
        PARAM = M[1] + M[3]
    TYPES.append(PARAM)
  return tuple(tokens(T) for T in TYPES)


@lru_cache(None)
def includes(F):
  NAMES = INCLUDE.findall(F.read_text(errors='replace'))
  return {
    P for N in NAMES
    for P in [next((P for P in (F.parent / N, Path('include') / N, Path('src') / N) if P.is_file()), None)]
    if P is not None
  }


def dependencies(F):
  SEEN = set()
  TODO = list(includes(F))
  while TODO:
    H = TODO.pop()
    if H not in SEEN:
      SEEN.add(H)
      TODO.extend(includes(H) - SEEN)
  return SEEN


NOISE = re.compile(r'"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\'|//.*|/\*.*?\*/')
EXTERN_C = re.compile(r'^\s*extern\s+"C"\s*\{')


def extern_c_lines(LINES):
  # lines inside an extern "C" { } block. braces are counted per preprocessor branch (an #else branch starts again from
  # the count at its #if), and a file whose branches disagree or whose braces do not balance gets none
  INSIDE = set()
  OPEN = []
  BRACES = 0
  BRANCHES = []
  IN_COMMENT = False
  for I, LINE in enumerate(LINES):
    if IN_COMMENT:
      IN_COMMENT = '*/' not in LINE
      continue
    if LINE.lstrip().startswith('#'):
      M = GUARDS.match(LINE) or re.match(r'^\s*#\s*(else|elif)\b', LINE)
      if M and M[1] in ('if', 'ifdef', 'ifndef'):
        BRANCHES.append([BRACES, None])
      elif M and M[1] in ('else', 'elif') and BRANCHES:
        BRANCHES[-1][1] = BRACES if BRANCHES[-1][1] is None else BRANCHES[-1][1]
        BRACES = BRANCHES[-1][0]
      elif M and M[1] == 'endif' and BRANCHES:
        FIRST = BRANCHES.pop()[1]
        if FIRST is not None and FIRST != BRACES:
          return set()
      if OPEN:
        INSIDE.add(I)
      continue
    if EXTERN_C.match(LINE):
      OPEN.append(BRACES)
    elif OPEN:
      INSIDE.add(I)
    CODE = NOISE.sub('', LINE)
    IN_COMMENT = '/*' in CODE
    BRACES += CODE.count('{') - CODE.count('}')
    while OPEN and BRACES <= OPEN[-1]:
      OPEN.pop()
    if BRACES < 0:
      return set()
  return INSIDE if BRACES == 0 and not OPEN and not BRANCHES else set()


def source_regions(LINES):
  EXTERN = extern_c_lines(LINES)
  DEPTH = 0
  CPP = None
  LINK = False
  for I, LINE in enumerate(LINES):
    M = GUARDS.match(LINE)
    if M:
      DEPTH += -1 if M[1] == 'endif' else 1
    if CPP_ON.match(LINE):
      CPP = I
    elif re.match(r'^\s*#\s*pragma\s+cplusplus\s+(off|reset)\b', LINE):
      CPP = None
    if LINE.strip() == 'PORT_C_BEGIN':
      LINK = True
    elif LINE.strip() == 'PORT_C_END':
      LINK = False
    yield DEPTH, CPP, LINK or I in EXTERN or LINE.lstrip().startswith(('PORT_C_ENTRY ', 'extern "C" '))


def existing_prototypes(HEADERS, FUNCTIONS):
  PROTOS = collections.defaultdict(list)
  for H, TEXT in HEADERS.items():
    CPP = CPP_PART.search(TEXT)
    REGIONS = list(source_regions(TEXT.splitlines()))
    for M in PROTOTYPE.finditer(TEXT):
      if M[1] not in FUNCTIONS:
        continue
      I = TEXT.count('\n', 0, M.start())
      IS_CPP = bool(CPP and M.start() > CPP.start())
      DEPTH, _, _ = REGIONS[I]
      # platform and compiler branches stay in the header and keep their local callers
      KEY = signature(' '.join(M[0][:-1].split())) if DEPTH == 1 else None
      PROTOS[M[1]].append((H, IS_CPP, KEY, M[0]))
  return PROTOS


def new_header(H):
  if H.stem.endswith(('_functions', '_apart')): return folder_header(H.stem, H.stem.split('_')[0], ([], []), ([], []))
  G = re.sub(r'\W', '_', str(H).upper())
  return (
    '// prototypes of the functions %s defines that other files call (generated by tools/proto_headers.py)\n' % H.stem
    + '#ifndef %s\n#define %s\n' % (G, G)
    + '#include "m2c/port.h"\nPORT_C_BEGIN\nPORT_C_END\n#endif\n'
  )


def own_header(F, HEADERS):
  # a unit of several functions has a header of its own by its name, and so does each unit that got one while it had more.
  # the others share one header for each folder (tools/proto_regroup.py). a header written by hand can go by the name of a unit
  H = OUT / (F.stem + '.h')
  return H if is_merged(F.as_posix()) or 'generated by tools/proto_headers.py' in HEADERS.get(H, '') else None


def add_prototypes(H, TEXT, ENTRIES):
  CPP = CPP_PART.search(TEXT)
  C = TEXT[:CPP.start()] if CPP else TEXT
  X = TEXT[CPP.start():] if CPP else ''
  for IS_CPP, PART in ((False, C), (True, X)):
    ROWS = [E for E in ENTRIES if E[1] == IS_CPP]
    if not ROWS:
      continue
    if not PART and IS_CPP:
      G = re.sub(r'\W', '_', str(H).upper()) + '_CPP'
      # mwcc leaves PORT_C_BEGIN empty, so the c++ part needs the real linkage block or its functions get mangled names
      PART = '#if defined(__cplusplus) && !defined(%s)\n#define %s\nextern "C" {\n}\n#endif\n' % (G, G)
      C = C.replace('\n#ifndef ', '\n// the second part needs c++ mode, include this again after #pragma cplusplus on to get it\n#ifndef ', 1)
      if '"m2c/port.h"' not in C:
        C = re.sub(r'(^#define [^\n]+\n)', r'\1#include "m2c/port.h"\n', C, count=1, flags=re.M)
      C += '\n'
    WRAPPER = re.search(r'^(?:PORT_C_BEGIN\n|#ifdef __cplusplus\nextern "C" \{\n#endif\n|extern "C" \{\n)', PART, re.M)
    END = re.search(r'^PORT_C_END\n#endif\s*\Z|^(?:#ifdef __cplusplus\n)?\}\n(?:#endif\n)?#endif\s*\Z', PART, re.M)
    if not WRAPPER or not END or WRAPPER.end() > END.start():
      return None
    NEED = sorted({D for _, _, DS, _, _ in ROWS for D in DS} - set(INCLUDE.findall(PART[:WRAPPER.start()])))
    BODY = PART[WRAPPER.start():END.start()]
    for S, _, _, OLD, _ in ROWS:
      if OLD is None:
        BODY += S + ';\n'
      elif OLD in BODY:
        BODY = BODY.replace(OLD, S + ';', 1)
      else:
        return None
    PART = PART[:WRAPPER.start()] + ''.join('#include "%s"\n' % D for D in NEED) + BODY + PART[END.start():]
    if IS_CPP:
      X = PART
    else:
      C = PART
  return C + X


def host_only_includes(SOURCES):
  # proto includes that only the host sees: inside #ifndef __MWERKS__ or the #else of #ifdef __MWERKS__.
  # the edit pass never rewrites these guards, an include moved out of one stays where it is
  COUNT = collections.Counter()
  for F, LINES in SOURCES.items():
    STACK = []
    for LINE in LINES:
      M = re.match(r'\s*#\s*(if|ifdef|ifndef|else|elif|endif)\b\s*(.*)', LINE)
      if M:
        if M[1] in ('if', 'ifdef', 'ifndef'):
          STACK.append((M[1], M[2].strip()))
        elif M[1] == 'endif' and STACK:
          STACK.pop()
        elif M[1] == 'else' and STACK:
          STACK[-1] = ('else', STACK[-1])
      elif re.match(r'\s*#\s*include\s*"game/proto/', LINE) and any(
          S == ('ifndef', '__MWERKS__') or S == ('else', ('ifdef', '__MWERKS__')) for S in STACK):
        COUNT[F] += 1
  return COUNT


def host_diagnostics(F, AURORA):
  MODES = [(32, False, ''), (64, False, '')]
  if not re.search(r'#\s*pragma\s+cplusplus\s+on', F.read_text()):
    MODES.append((32, True, ''))
  if AURORA:
    MODES.append((64, False, AURORA))
  for BITS, CPP, SDK in MODES:
    HOST = host_check(str(F), BITS, CPP, SDK)
    DIAGS = collections.Counter((D['file'], D['sev'], D['flag'], D['msg']) for D in HOST['diags'])
    yield (BITS, CPP, bool(SDK)), bool(HOST['rc']), DIAGS


def why_text(W):
  if isinstance(W, dict):
    return '; '.join('%s %s %s' % (D[0], D[2] or D[1], D[3][:70]) for D in W['new diagnostics'][:2])
  LINES = [re.sub(r'^#', '', L).strip() for L in str(W).splitlines()]
  TEXT = ' '.join(LINES)
  M = re.search(r'Error:\s*\^?\s*(.*)', TEXT)
  # the source line the compiler points at, with its line number
  SRC = next((L for L in LINES if re.match(r'\d+:', L)), '')
  return ((M[1] if M else TEXT)[:120] + (' @ ' + SRC[:100] if SRC else ''))[:260]


def check(F, BASELINE, WHY, AURORA, POOL):
  R = subprocess.run(['python3', 'tools/unit_gate.py', 'check', str(F)], capture_output=True, text=True)
  if R.returncode or not R.stdout.startswith('OK '):
    WHY[str(F)] = (R.stdout + R.stderr).strip()
    return False
  for MODE, FAILED, DIAGS in host_diagnostics(F, AURORA):
    WAS_FAILED, BEFORE = BASELINE[F][MODE]
    # a warning from a header that some other unit already builds with is not made by this edit
    NEW = DIAGS - BEFORE - POOL[MODE]
    if (FAILED and not WAS_FAILED) or NEW:
      WHY[str(F)] = {'bits': MODE[0], 'cxx': MODE[1], 'aurora': MODE[2], 'new diagnostics': list(NEW.elements())}
      return False
  return True


def main():
  PARSER = argparse.ArgumentParser(description=__doc__)
  PARSER.add_argument('--check', action='store_true',
                      help='verify existing generated declarations against symbol addresses')
  PARSER.add_argument('-n', action='store_true', help='list candidates without editing')
  PARSER.add_argument('--jobs', type=int, default=12)
  PARSER.add_argument('--exclude', metavar='FILE',
                      help='source files (one path or several per line) that are never edited, as definitions or as callers')
  PARSER.add_argument('--explain', metavar='FILE',
                      help='with -n, print why each function name listed in FILE (one per line) is not exported')
  PARSER.add_argument('--hand', metavar='FILE',
                      help='with -n, write a tsv of every header prototype with how the tool sees it (generated, guarded or hand)')
  PARSER.add_argument('--drift', metavar='FILE',
                      help='write a tsv of every change the run wants (header lines, caller lines) with its outcome and cause')
  PARSER.add_argument('--rewrite', metavar='NAMES',
                      help='comma-separated functions whose existing header line is replaced by the definition (after a retyped '
                           'definition). other header updates wait for a run without it')
  PARSER.add_argument('--why', nargs='?', const='build/proto_why.json', metavar='FILE',
                      help='write rejected compiler checks to FILE (default build/proto_why.json)')
  SDK = Path('ref/ext/portres/aurora')
  PARSER.add_argument('--aurora', default=str(SDK) if (SDK / 'include').is_dir() else '',
                      help='also gate edits against this Aurora checkout')
  ARGS = PARSER.parse_args()
  if ARGS.jobs < 1:
    PARSER.error('--jobs must be positive')
  if ARGS.aurora and not (Path(ARGS.aurora) / 'include').is_dir():
    PARSER.error(f'Aurora headers missing from {ARGS.aurora}')
  FUNCTIONS = game_functions()
  HEADERS = {H: H.read_text() for H in sorted(OUT.glob('*.h'))}
  PROTOS = existing_prototypes(HEADERS, FUNCTIONS)
  if ARGS.check:
    ERRORS = []
    for H, CONTENT in HEADERS.items():
      for M in PROTOTYPE.finditer(CONTENT):
        if M[1] not in FUNCTIONS:
          ERRORS.append(f"{H}: no game symbol for {M[1]}")
        elif MARK in CONTENT[:400] and home(M[1], FUNCTIONS[M[1]][0]) != H.stem and '_functions' in H.stem:
          ERRORS.append(f"{H}: {M[1]} belongs in {home(M[1], FUNCTIONS[M[1]][0])}.h, run tools/proto_regroup.py")
    for ERROR in ERRORS:
      print(ERROR)
    print(f"{len(HEADERS)} headers, {len(PROTOS)} game prototypes, {len(ERRORS)} errors")
    HOST = host_only_includes({F: F.read_text(errors='replace').splitlines() for F in map(Path, game_sources())})
    print(f"proto includes seen only by the host: {sum(HOST.values())} in {len(HOST)} sources")
    return bool(ERRORS)
  DEFS, CALLS = scan(FUNCTIONS)
  EXCL = {Path(P) for P in Path(ARGS.exclude).read_text().split()} if ARGS.exclude else set()
  UNITS = {Path('src') / G['name'] for G in json.loads(Path('config/GFEP01/game.json').read_text()) if G['name'].endswith('.c')}
  SOURCES = {F: F.read_text(errors='replace').splitlines(keepends=True) for F in map(Path, game_sources())}
  REGIONS = {F: list(source_regions(LINES)) for F, LINES in SOURCES.items()}
  # functions that a unit only takes the address of, written as an extern char array. one entry per line
  ARRAYS = collections.defaultdict(list)
  for F, LINES in SOURCES.items():
    for J, LINE in enumerate(LINES):
      M = ARRAY.match(LINE)
      if M and M[1] in FUNCTIONS:
        ARRAYS[M[1]].append((F, J))
  CPP = {F for F, LINES in SOURCES.items() if any(CPP_ON.match(L) for L in LINES)}
  DEPS = {F: dependencies(F) for F in SOURCES}
  USERS = collections.defaultdict(set)
  for F, DS in DEPS.items():
    for H in DS:
      USERS[H].add(F)
  TYPES = collections.defaultdict(set)
  FORWARDS = collections.defaultdict(set)
  CALLBACKS = {}
  for H in map(Path, game_headers()):
    TEXT = H.read_text(errors='replace')
    for T in set.union(*type_names(TEXT)):
      TYPES[T].add(H)
    for T in forward_names(TEXT):
      FORWARDS[T].add(H)
    REG = list(source_regions(TEXT.splitlines()))
    for M in CALLBACK.finditer(TEXT):
      if REG[TEXT.count('\n', 0, M.start())][0] == 1:
        CALLBACKS[H, M[2]] = tokens(M[1] + '(*)' + M[3])

  ADD = collections.defaultdict(list)
  OWN = collections.defaultdict(list)
  EDIT = collections.defaultdict(list)
  # caller lines whose header only gets the prototype from this run, they stay when the header update is rejected
  NEWDECL = set()
  WANTED = {}
  LOOSE_LINES = set()
  SKIP = collections.Counter()

  def eligible(F, I):
    DEPTH, _, LINK = REGIONS[F][I]
    return F in UNITS and F not in EXCL and not DEPTH and (F not in CPP or LINK)

  def edit_point(F, I, IS_CPP):
    if IS_CPP:
      POINT = REGIONS[F][I][1]
    else:
      POINT = next((J for J, L in enumerate(SOURCES[F]) if L.rstrip('\n') == PRELUDE), None)
    return POINT if POINT is not None and not REGIONS[F][POINT][0] else None

  REASON = {}
  REWRITE = set(ARGS.rewrite.split(',')) if ARGS.rewrite else set()
  for N in sorted(CALLS.keys() | PROTOS.keys() | ARRAYS.keys()):
    if N not in DEFS:
      REASON[N] = 'no definition in src/game'
      continue
    DEF = DEFS[N]
    F = Path(DEF['file'])
    I = DEF['line'] - 1
    KEY = signature(DEF['text'])
    KNOWN = PROTOS.get(N, [])
    if not KEY or (not KNOWN and not eligible(F, I)):
      SKIP['guarded or implicit linkage'] += 1
      REASON[N] = 'definition guarded, in a c++ region outside PORT_C or without a parsable signature'
      continue
    CALLERS = []
    LOOSE = []
    for CALL in CALLS.get(N, []):
      P = Path(CALL['file'])
      J = CALL['line'] - 1
      LINE = SOURCES[P][J].strip()
      if P != F and eligible(P, J) and DECL.fullmatch(LINE):
        if signature(LINE[:-1]) == KEY:
          CALLERS.append((P, J))
        else:
          LOOSE.append((P, J))
    # address-only users: the extern array line becomes an include of the header that declares the function
    ARRAYED = [(P, J) for P, J in ARRAYS.get(N, []) if P != F and eligible(P, J)]
    if KNOWN and (len(KNOWN) != 1 or KNOWN[0][2] is None):
      for P, J in ARRAYED:
        POINT = edit_point(P, J, KNOWN[0][1])
        if POINT is not None:
          EDIT[P].append((KNOWN[0][0], POINT, J))
          WANTED[P, J] = N
      SKIP['guarded or multiple declarations'] += 1
      REASON[N] = 'several or guarded header declarations'
      continue
    CALLERS += ARRAYED
    if KNOWN:
      H, IS_CPP, CURRENT, OLD = KNOWN[0]
    else:
      H = own_header(F, HEADERS) or OUT / (home(N, FUNCTIONS[N][0]) + '.h')
      IS_CPP = REGIONS[F][I][1] is not None
      CURRENT = OLD = None
    if CURRENT != KEY:
      if (not eligible(F, I) and N not in REWRITE) or (not KNOWN and not CALLERS):
        REASON[N] = 'definition not eligible' if not eligible(F, I) else 'no caller declaration agrees with the definition'
        continue
      TOKENS = {T for PART in KEY for T in PART if T.isidentifier()} - PRIM
      PROVIDERS = {}
      LOCAL = set()
      if TOKENS:
        PRIVATE = [''.join(SOURCES[F])] + [P.read_text(errors='replace') for P in DEPS[F] if P.is_relative_to('src')]
        for TEXT in PRIVATE:
          LOCAL.update(set.union(*type_names(TEXT)))
      for T in TOKENS:
        FOUND = TYPES[T] & DEPS[F]
        # a forward typedef of a type another header defines is not a second provider
        if len(FOUND) > 1 and len(FOUND - FORWARDS[T]) == 1:
          FOUND -= FORWARDS[T]
        if len(FOUND) == 1:
          PROVIDERS[T] = next(iter(FOUND))
      if TOKENS & (LOCAL | GENERIC) or TOKENS != PROVIDERS.keys():
        SKIP['private or ambiguous type'] += 1
        REASON[N] = 'private or ambiguous type %s' % sorted(TOKENS - PROVIDERS.keys() | TOKENS & (LOCAL | GENERIC))
        continue
      if KNOWN and N not in REWRITE:
        EXPANDED = tuple(CALLBACKS.get((PROVIDERS.get(P[0]), P[0]), P) if len(P) == 1 else P for P in KEY)
        if EXPANDED != CURRENT:
          SKIP['existing signature'] += 1
          REASON[N] = 'existing header signature differs'
          continue
      # a rewrite run only updates the listed header lines, so a consumer that fails is blamed on them alone
      if REWRITE and N not in REWRITE:
        REASON[N] = 'header update left for a run without --rewrite'
        continue
      POINT = edit_point(F, I, IS_CPP)
      if POINT is None:
        REASON[N] = 'no edit point in the definition file'
        continue
      NEED = {str(P.relative_to('include')) for P in PROVIDERS.values()}
      ADD[H].append((STORAGE.sub('', DEF['text']), IS_CPP, NEED, OLD, N))
      OWN[F].append((H, POINT, None))
    for P, J in CALLERS:
      POINT = edit_point(P, J, IS_CPP)
      if POINT is not None:
        EDIT[P].append((H, POINT, J))
        WANTED[P, J] = N
        if not KNOWN:
          NEWDECL.add((P, J))
    # a local line that disagrees with a header that agrees with the definition conflicts once the header is
    # included, so it is replaced too. it only stays when the compiler and the object gate accept it
    if KNOWN and CURRENT == KEY and LOOSE:
      for P, J in LOOSE:
        POINT = edit_point(P, J, IS_CPP)
        if POINT is not None:
          EDIT[P].append((H, POINT, J))
          WANTED[P, J] = N
          LOOSE_LINES.add((P, J))

  print('existing headers', len(HEADERS), 'prototype updates', sum(map(len, ADD.values())),
        'candidate caller lines', sum(map(len, EDIT.values())), 'skipped', dict(SKIP), flush=True)
  if ARGS.hand:
    ROWS = []
    for N, ENTRIES in sorted(PROTOS.items()):
      DEF = DEFS.get(N)
      WANT = signature(DEF['text']) if DEF else None
      for H, IS_CPP, CURRENT, _ in ENTRIES:
        if CURRENT is None:
          STATUS = 'guarded: declared in a platform or compiler branch'
        elif WANT == CURRENT:
          STATUS = 'generated: header line equals the definition'
        else:
          STATUS = 'hand: ' + REASON.get(N, 'header line differs from the definition' if DEF else 'no definition in src/game')
        ROWS.append((str(H), N, 'c++' if IS_CPP else 'c', STATUS))
    Path(ARGS.hand).write_text(''.join('\t'.join(R) + '\n' for R in ROWS))
  if ARGS.explain:
    for N in Path(ARGS.explain).read_text().split():
      print(N, REASON.get(N, 'exported or not seen' if N in DEFS else 'no definition in src/game'))
  if ARGS.n:
    return

  WHY = {}
  WRITTEN = set()
  BLAME = collections.defaultdict(list)
  FAILED = {}
  DONE = set()
  OUT.mkdir(parents=True, exist_ok=True)
  UPDATES = {}
  for H, ROWS in ADD.items():
    T = add_prototypes(H, HEADERS.get(H, new_header(H)), ROWS)
    if T is not None:
      UPDATES[H] = T

  def rewrite(F, ACTIONS):
    LINES = SOURCES[F].copy()
    for _, _, I in ACTIONS:
      if I is not None:
        LINES[I] = ''
    for H, POINT in sorted({(H, P) for H, P, _ in ACTIONS}, reverse=True):
      INC = '#include "%s"\n' % H.relative_to('include')
      END = next((J for J in range(POINT + 1, len(LINES)) if re.match(r'^\s*#\s*pragma\s+cplusplus\s+', LINES[J])), len(LINES))
      if not any(LINES[J] == INC and REGIONS[F][J][0] == 0 for J in range(POINT + 1, END)):
        LINES[POINT] += INC
    return ''.join(LINES)

  def apply(F, ACTIONS):
    ORIG = ''.join(SOURCES[F])
    T = rewrite(F, ACTIONS)
    if T == ORIG:
      return True
    F.write_text(T)
    OK = False
    try:
      OK = check(F, BASELINE, WHY, ARGS.aurora, POOL)
      return OK
    finally:
      if not OK:
        F.write_text(ORIG)
        for E in ACTIONS:
          if E[2] is not None:
            FAILED.setdefault((F, E[2]), []).append(WHY.get(str(F)))

  def header_failures(F):
    OWNED = [E for E in OWN.get(F, []) if E[0] in WRITTEN]
    ORIG = ''.join(SOURCES[F])
    T = rewrite(F, OWNED)
    if T != ORIG:
      F.write_text(T)
    try:
      OK = check(F, BASELINE, WHY, ARGS.aurora, POOL)
    finally:
      if T != ORIG:
        F.write_text(ORIG)
    BAD = set() if OK else (DEPS[F] | {E[0] for E in OWNED}) & WRITTEN
    for H in BAD:
      BLAME[H].append((F, WHY.get(str(F))))
    return BAD

  with ThreadPoolExecutor(ARGS.jobs) as EX:
    TO_CHECK = sorted(OWN.keys() | EDIT.keys() | {F for H in UPDATES for F in USERS[H]})
    BASELINE = dict(zip(TO_CHECK, EX.map(
      lambda F: {M: (FAIL, DS) for M, FAIL, DS in host_diagnostics(F, ARGS.aurora)}, TO_CHECK)))
    POOL = collections.defaultdict(collections.Counter)
    for MODES in BASELINE.values():
      for MODE, (_, DS) in MODES.items():
        POOL[MODE].update(D for D in DS if D[1] == 'warning' and D[0].startswith('include/'))
    for H, T in UPDATES.items():
      H.write_text(T)
      WRITTEN.add(H)
    while WRITTEN:
      AFFECTED = sorted({F for H in WRITTEN for F in USERS[H]} |
                        {F for F, ES in OWN.items() if any(E[0] in WRITTEN for E in ES)})
      REJECT = set().union(*EX.map(header_failures, AFFECTED))
      if not REJECT:
        break
      for H in REJECT:
        if H in HEADERS:
          H.write_text(HEADERS[H])
        else:
          H.unlink()
      WRITTEN -= REJECT

    def edit(F):
      OWNED = [E for E in OWN.get(F, []) if E[0] in WRITTEN]
      GROUPS = collections.defaultdict(list)
      LOOSE_GROUPS = collections.defaultdict(list)
      for E in EDIT.get(F, []):
        if E[0] in WRITTEN or (E[0] in HEADERS and (F, E[2]) not in NEWDECL):
          (LOOSE_GROUPS if (F, E[2]) in LOOSE_LINES else GROUPS)[E[:2]].append(E)
      ACTIONS = [E for GROUP in list(GROUPS.values()) + list(LOOSE_GROUPS.values()) for E in GROUP]
      if apply(F, OWNED + ACTIONS):
        DONE.update((F, E[2]) for E in ACTIONS)
        return len(ACTIONS)

      KEEP = OWNED.copy()
      for KEY in sorted(GROUPS.keys() | LOOSE_GROUPS.keys()):
        for GROUP in (GROUPS.get(KEY, []) + LOOSE_GROUPS.get(KEY, []), GROUPS.get(KEY, [])):
          if GROUP and apply(F, KEEP + GROUP):
            KEEP.extend(GROUP)
            DONE.update((F, E[2]) for E in GROUP)
            break
      if not apply(F, KEEP):
        raise RuntimeError(f'{F}: a previously verified rewrite failed')
      return len(KEEP) - len(OWNED)

    RESULTS = list(EX.map(edit, sorted(OWN.keys() | EDIT.keys())))
  print('headers updated', len(WRITTEN), 'caller lines replaced', sum(RESULTS),
        'header consumers checked', len({F for H in WRITTEN for F in USERS[H]}))
  if ARGS.drift:
    ROWS = []
    for H, ENTRIES in sorted(ADD.items()):
      for TEXT, IS_CPP, _, OLD, N in ENTRIES:
        if H in WRITTEN:
          OUTCOME, CAUSE = 'applied', ''
        elif H not in UPDATES:
          OUTCOME, CAUSE = 'rejected', 'header text could not be edited in place'
        else:
          OUTCOME = 'rejected'
          CAUSE = '; '.join(sorted({'%s: %s' % (F, why_text(W)) for F, W in BLAME[H]}))[:400]
        ROWS.append((str(H), N, 'c++' if IS_CPP else 'c', 'header ' + ('replaces a line' if OLD else 'adds a line'), OUTCOME, CAUSE))
    for F, ES in sorted(EDIT.items()):
      for H, _, J in sorted(ES, key=lambda E: E[2] if E[2] is not None else -1):
        if J is None:
          continue
        N = WANTED.get((F, J), '')
        if (F, J) in DONE:
          OUTCOME, CAUSE = 'applied', ''
        elif H not in WRITTEN and not (H in HEADERS and (F, J) not in NEWDECL):
          OUTCOME, CAUSE = 'rejected', 'header update rejected'
        else:
          CAUSES = []
          for W in FAILED.get((F, J), ['a sibling line of the same file failed']):
            if why_text(W) not in CAUSES:
              CAUSES.append(why_text(W))
          OUTCOME, CAUSE = 'rejected', ' || '.join(CAUSES)
        ROWS.append((str(F), N, str(H), 'caller line %d' % (J + 1), OUTCOME, CAUSE))
    Path(ARGS.drift).write_text('file\tfunction\theader\tchange\toutcome\tcause\n' + ''.join('\t'.join(R) + '\n' for R in ROWS))
  if ARGS.why:
    Path(ARGS.why).write_text(json.dumps(WHY, indent=2) + '\n')


if __name__ == '__main__':
  raise SystemExit(main())
