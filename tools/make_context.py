#!/usr/bin/env python3
# build an m2c context header from game signatures and selected linked msl definitions
# usage: tools/make_context.py > build/m2c_context.h
import collections, re, glob, os, json
from context_signatures import normalize_signature, supported_signature
from context_libraries import library_prototypes
from game_symbols import IDENTIFIER, game_functions
from unit_paths import game_sources, is_merged
FUNCTIONS = game_functions()
FUNCTION_NAME = IDENTIFIER if FUNCTIONS else r'fn_[0-9A-F]{8}'
PROTOTYPE = re.compile(rf'^(?!static)([A-Za-z_][\w \*]*?\b({FUNCTION_NAME})\([^)]*\))\s*;', re.M)
# plain typedefs only: m2c's context parser does not take preprocessor directives
for L in open('include/m2c/m2c_prelude.h'):
  if L.startswith('typedef'): print(L.rstrip())
print('typedef s32 M2C_UNK;\ntypedef s8 M2C_UNK8;\ntypedef s16 M2C_UNK16;\ntypedef s32 M2C_UNK32;\ntypedef s64 M2C_UNK64;')
def src_text(P):
  # sptr and uptr are s32 and u32 on the ppc target, so prototypes that use them keep their basic types
  return re.sub(r'\buptr\b', 'u32', re.sub(r'\bsptr\b', 's32', open(P).read()))
SEEN = set()
for NAME, SIG in library_prototypes():
  print(SIG + ';'); SEEN.add(NAME)
def arity(SIG):
  PL = SIG.split('(', 1)[1].rsplit(')', 1)[0].strip()
  return 0 if PL in ('', 'void') else PL.count(',') + 1

# prototypes declared by matched callers: their argument setup matched, so their arity is proven.
# a matched definition can declare fewer parameters than it receives (unused ones vanish)
CALLER = {}
OPAQUE_CALLER = {}
for P in game_sources():
  for M in PROTOTYPE.finditer(src_text(P)):
    SIG, N = M.group(1).strip(), M.group(2)
    if FUNCTIONS and N not in FUNCTIONS: continue
    TARGET = CALLER if supported_signature(SIG, N) else OPAQUE_CALLER
    SIG = normalize_signature(SIG, N)
    if SIG is not None:
      TARGET.setdefault(N, {}).setdefault(SIG, 0); TARGET[N][SIG] += 1
def best_caller(N, OPAQUE=False):
  # the arity most callers declare (ties go to the larger), then its most common prototype. a caller
  # can declare an extra parameter and still match when the register already holds that value
  SOURCE = CALLER if N in CALLER or not OPAQUE else OPAQUE_CALLER
  if N not in SOURCE: return None
  VOTES = collections.Counter()
  for S, C in SOURCE[N].items(): VOTES[arity(S)] += C
  TOP = max(VOTES, key=lambda A: (VOTES[A], A))
  return max((S for S in SOURCE[N] if arity(S) == TOP), key=lambda S: SOURCE[N][S])
def inferred_pointer_return(SIG, NAME, SOURCE_PATH):
  if '/m2c_sweep/all/' not in SOURCE_PATH: return SIG
  HEAD, PARAMETERS = SIG.split('(', 1)
  if not re.fullmatch(r'void\s+' + re.escape(NAME), HEAD.strip()): return SIG
  CALLER_SIG = best_caller(NAME, OPAQUE=True)
  if CALLER_SIG and arity(CALLER_SIG) == arity(SIG) and '*' in CALLER_SIG.split('(', 1)[0]:
    return CALLER_SIG.split('(', 1)[0] + '(' + PARAMETERS
  return SIG

def caller_signature(SIG, CALLER_SIG, MATCHED):
  HEAD = SIG.split('(', 1)[0]
  CALLER_HEAD = CALLER_SIG.split('(', 1)[0]
  UNKNOWN = r'\bM2C_UNK(?:8|16|32|64)?\b'
  if MATCHED and re.search(UNKNOWN, CALLER_HEAD) and not re.search(UNKNOWN, HEAD):
    return HEAD + '(' + CALLER_SIG.split('(', 1)[1]
  return CALLER_SIG

def definitions(P):
  T = src_text(P)
  STEM = os.path.basename(P)[:-2]
  MERGED = P.startswith('src/game/') and is_merged(P)
  ENTRY = re.fullmatch(r'fn_([0-9A-F]{8})', STEM)
  PAT = FUNCTION_NAME if FUNCTIONS or MERGED else re.escape(STEM)
  for M in re.finditer(r'^(?!PORT_WEAK)(?:extern "C"\s+)?([A-Za-z_][\w \*]*?\b(' + PAT + r')\([^)]*\))\s*\{', T, re.M):
    NAME = M[2]
    if FUNCTIONS:
      FOUND = FUNCTIONS.get(NAME)
      if not FOUND: continue
      if ENTRY and not P.startswith('src/game/') and FOUND[0] != int(ENTRY[1], 16): continue
      if P.startswith('src/game/') and FOUND[1] != P.removeprefix('src/'): continue
    yield NAME, M[1]
    if not MERGED: return
# matched code first (trusted), then raw m2c drafts (inferred signatures) for everything else
FILES = sorted(game_sources(), key=is_merged) + sorted(glob.glob('build/drafts/*.c')) + sorted(glob.glob('build/m2c_sweep/all/fn_*.c'))
CONFIGURED = set()
if os.path.isfile('config/GFEP01/game.json'):
  with open('config/GFEP01/game.json') as CONFIG:
    CONFIGURED = {'src/' + ENTRY['name'] for ENTRY in json.load(CONFIG) if ENTRY.get('matching') is True}

def fixed_parameters(SIG):
  PARAMETERS = SIG.split('(', 1)[1].rsplit(')', 1)[0].strip()
  return PARAMETERS if PARAMETERS and '...' not in PARAMETERS else None

MATCHED_PARAMETERS = collections.defaultdict(set)
MATCHED_DEFINITIONS = collections.defaultdict(list)
MATCHED_CALLERS = collections.defaultdict(set)
for P in FILES:
  if P not in CONFIGURED: continue
  for M in PROTOTYPE.finditer(src_text(P)):
    if FUNCTIONS and M[2] not in FUNCTIONS: continue
    MATCHED_CALLERS[M.group(2)].add((P, M.group(1).strip()))
  for NAME, SIG in definitions(P):
    MATCHED_DEFINITIONS[NAME].append((P, SIG))
    if supported_signature(SIG, NAME): continue
    NORMAL = normalize_signature(SIG, NAME)
    PARAMETERS = fixed_parameters(NORMAL) if NORMAL is not None else None
    if PARAMETERS is not None: MATCHED_PARAMETERS[NAME].add(PARAMETERS)


def scalar_return(SIG, NAME):
  HEAD = SIG.split('(', 1)[0]
  RETURN = HEAD.rstrip()[:-len(NAME)].strip()
  SCALARS = {'void', 'char', 'int', 'short', 'long', 'float', 'double', 'signed', 'unsigned',
             's8', 'u8', 's16', 'u16', 's32', 'u32', 's64', 'u64', 'f32', 'f64'}
  return ' '.join(RETURN.split()) if RETURN and all(WORD in SCALARS for WORD in RETURN.split()) else None

def matched_scalar_return(SIG, NAME, SOURCE_PATH):
  if '/m2c_sweep/all/' not in SOURCE_PATH or fixed_parameters(SIG) is None or scalar_return(SIG, NAME) is None:
    return SIG
  CANDIDATES = MATCHED_DEFINITIONS.get(NAME, [])
  if len(CANDIDATES) != 1: return SIG
  (MATCHED_PATH, MATCHED), = CANDIDATES
  if supported_signature(MATCHED, NAME): return SIG
  NORMAL = normalize_signature(MATCHED, NAME)
  RETURN = scalar_return(MATCHED, NAME)
  if NORMAL is None or RETURN is None or fixed_parameters(NORMAL) is None or arity(NORMAL) != arity(SIG):
    return SIG
  RETURNS = set()
  for CALLER_PATH, CALLER_SIG in MATCHED_CALLERS.get(NAME, set()):
    if CALLER_PATH == MATCHED_PATH: continue
    CALLER_NORMAL = normalize_signature(CALLER_SIG, NAME)
    if CALLER_NORMAL is None or fixed_parameters(CALLER_NORMAL) is None or arity(CALLER_NORMAL) != arity(SIG):
      continue
    CALLER_RETURN = scalar_return(CALLER_SIG, NAME)
    if CALLER_RETURN is None: return SIG
    RETURNS.add(CALLER_RETURN)
  if RETURNS != {RETURN}: return SIG
  return MATCHED.split('(', 1)[0] + '(' + SIG.split('(', 1)[1]

def matched_parameter_positions(SIG, NAME, SOURCE_PATH):
  if '/m2c_sweep/all/' not in SOURCE_PATH or NAME in CALLER or fixed_parameters(SIG) is None:
    return SIG
  CANDIDATES = MATCHED_PARAMETERS.get(NAME, set())
  if len(CANDIDATES) != 1: return SIG
  RESULT = SIG.split('(', 1)[0] + '(' + next(iter(CANDIDATES)) + ')'
  return RESULT if arity(RESULT) > arity(SIG) else SIG

OPAQUE_DEFINITIONS = []
for P, NAME, SIG in ((P, N, S) for P in FILES for N, S in definitions(P)):
  if NAME in SEEN: continue
  SIG = re.sub(r'\bstatic\s+', '', SIG)
  if not supported_signature(SIG, NAME):
    SIG = normalize_signature(SIG, NAME)
    if SIG is not None: OPAQUE_DEFINITIONS.append((P, NAME, SIG))
    continue
  if '/m2c_sweep/all/' in P:
    # inferred from an unmatched draft: trust the arity, not narrow integer types
    HEAD, PL = SIG.split('(', 1)
    PL = re.sub(r'\b(s8|u8|s16|u16)\b(?!\s*\*)', 's32', PL)
    SIG = HEAD + '(' + PL
  B = best_caller(NAME)
  if B and arity(B) > arity(SIG): SIG = caller_signature(SIG, B, P.startswith('src/game/'))
  SIG = inferred_pointer_return(SIG, NAME, P)
  SIG = matched_scalar_return(SIG, NAME, P)
  SIG = matched_parameter_positions(SIG, NAME, P)
  print(SIG + ';'); SEEN.add(NAME)
# a definition can use a type m2c doesn't know (ProcWake takes a ProcessNode *); matched callers still prove a prototype
for NAME in sorted(set(CALLER) - SEEN):
  print(best_caller(NAME) + ';'); SEEN.add(NAME)
# preserve existing basic-type evidence before using opaque pointer approximations
for P, NAME, SIG in OPAQUE_DEFINITIONS:
  if NAME in SEEN: continue
  if '/m2c_sweep/all/' in P:
    HEAD, PL = SIG.split('(', 1)
    PL = re.sub(r'\b(s8|u8|s16|u16)\b(?!\s*\*)', 's32', PL)
    SIG = HEAD + '(' + PL
  B = best_caller(NAME, OPAQUE=True)
  if B and arity(B) > arity(SIG): SIG = caller_signature(SIG, B, P.startswith('src/game/'))
  SIG = inferred_pointer_return(SIG, NAME, P)
  print(SIG + ';'); SEEN.add(NAME)
for NAME in sorted(set(OPAQUE_CALLER) - SEEN):
  print(best_caller(NAME, OPAQUE=True) + ';'); SEEN.add(NAME)
