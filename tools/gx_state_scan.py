#!/usr/bin/env python3
# direct gx state calls in host code. the game's setters (GXCacheTexCoordGen to GXCacheCurrentMtx) skip a call when their record says the
# value is already set, so a gx call that only the host makes can leave the record stale until the next frame resets it, and a
# game draw after it keeps the host's state (the story movies came out white that way). a call in a src/game unit counts when
# the host build of a function has more of it than the mwcc build does, every call in port/src counts. host code uses the game's
# setters instead, or gets a row in gx_state_allow.tsv that says why the record can't go stale
#   --check   fail on a call with no allow row, or an allow row that matches nothing
#   --list    print every host only call, allowed or not
import os, re, sys, glob, argparse, collections
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bitfield_scan as BF
from unit_paths import game_sources

ROOT = BF.ROOT
ALLOW = 'tools/gx_state_allow.tsv'
# every gx call a record guards (gx_cache.c, gx_cache_z_mode.c, gx_cache_alpha_compare.c, gx_cache_z_comp_loc.c, gx_cache_current_mtx.c) and the ones
# that write the same registers
CACHED = re.compile(r'^GX(SetTexCoordGen2?|SetTevOp|SetTevAlphaIn|SetTevColorIn|SetTevAlphaOp|SetTevColorOp|SetTevOrder|'
                    r'SetNumIndStages|SetNumTexGens|SetNumTevStages|SetBlendMode|SetCullMode|SetNumChans|SetChanCtrl|'
                    r'SetChanMatColor|SetChanAmbColor|SetTevSwapMode|SetZMode|SetAlphaCompare|SetZCompLoc|SetCurrentMtx)$')
NOT_A_NAME = {'if', 'for', 'while', 'switch', 'return', 'sizeof', '__attribute__', 'decltype', 'alignas', 'asm'}


def calls_of(TOKENS, KEEP):
  # counts (function, call) over the tokens, KEEP says whether a token's file is part of the unit
  FOUND = collections.Counter()
  LINES = collections.defaultdict(list)
  STACK = []
  HEAD = []
  PREV = ''
  for I, (T, F, L) in enumerate(TOKENS):
    INSIDE = next((N for N in STACK if N), None)
    if T == '{':
      NAME = None
      if not INSIDE:
        # a function body follows its parameter list, namespaces, classes and initialisers don't
        WORDS = HEAD
        if not any(W in ('struct', 'union', 'class', 'namespace', 'enum', '=') for W in WORDS[:2]) and ')' in WORDS:
          for J, W in enumerate(WORDS):
            if W == '(' and J and re.match(r'[A-Za-z_]', WORDS[J - 1]) and WORDS[J - 1] not in NOT_A_NAME:
              NAME = WORDS[J - 1]
              break
      STACK.append(NAME)
      HEAD = []
    elif T == '}':
      if STACK:
        STACK.pop()
      HEAD = []
    elif T == ';' and not INSIDE:
      HEAD = []
    else:
      HEAD.append(T)
      NEXT = TOKENS[I + 1][0] if I + 1 < len(TOKENS) else ''
      if INSIDE and NEXT == '(' and CACHED.match(T) and PREV not in ('void', 'extern') and KEEP(F):
        FOUND[INSIDE, T] += 1
        LINES[INSIDE, T].append((F, L))
    PREV = T
  return FOUND, LINES


def own(F):
  F = F.replace('\\', '/')
  return F.startswith(('src/', 'include/game/'))


def scan_unit(SRC):
  HOST, RC = BF.preprocess(SRC, True)
  if RC != 0:
    return SRC, None
  NATIVE, RC = BF.preprocess(SRC, False)
  if RC != 0:
    return SRC, None
  H, LINES = calls_of(list(BF.tokens(HOST)), own)
  N, _ = calls_of(list(BF.tokens(NATIVE)), own)
  OUT = []
  for (FN, CALL), COUNT in sorted(H.items()):
    if COUNT > N.get((FN, CALL), 0):
      OUT.append((SRC, FN, CALL, COUNT - N.get((FN, CALL), 0), LINES[FN, CALL][-1]))
  return SRC, OUT


def scan_port(PATH):
  TEXT = open(PATH, errors='replace').read()
  # comments and strings can't hold calls, blank them and keep the line breaks
  TEXT = re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', lambda M: '\n' * M.group(0).count('\n'), TEXT, flags=re.S)
  TEXT = '\n'.join('' if L.lstrip().startswith('#') else L for L in TEXT.split('\n'))
  TOKENS = []
  for NUMBER, LINE in enumerate(TEXT.split('\n'), 1):
    TOKENS += [(M.group(0), PATH, NUMBER) for M in BF.TOKEN.finditer(LINE)]
  H, LINES = calls_of(TOKENS, lambda F: True)
  return [(PATH, FN, CALL, COUNT, LINES[FN, CALL][0]) for (FN, CALL), COUNT in sorted(H.items())]


def has_calls(PATH):
  TEXT = open(PATH, errors='replace').read()
  for INC in re.findall(r'#\s*include\s+"([^"]+\.inc)"', TEXT):
    for BASE in (os.path.dirname(PATH), 'include', 'src'):
      P = os.path.join(BASE, INC)
      if os.path.exists(P):
        TEXT += open(P, errors='replace').read()
        break
  return re.search(r'\bGXSet(TexCoordGen|Tev|Num|BlendMode|CullMode|Chan|ZMode|AlphaCompare|ZCompLoc|CurrentMtx)', TEXT)


def main():
  A = argparse.ArgumentParser()
  A.add_argument('--check', action='store_true')
  A.add_argument('--list', action='store_true')
  A.add_argument('--jobs', type=int, default=4)
  O = A.parse_args()
  os.chdir(ROOT)
  UNITS = [P for P in game_sources() if has_calls(P)]
  FOUND = []
  PROBLEMS = []
  with ThreadPoolExecutor(O.jobs) as EX:
    for SRC, OUT in EX.map(scan_unit, UNITS):
      if OUT is None:
        PROBLEMS.append('%s: a preprocessor run failed' % SRC)
      else:
        FOUND += OUT
  for PATH in sorted(glob.glob('port/src/**/*.c*', recursive=True)):
    FOUND += scan_port(PATH)
  ALLOWED = {}
  if os.path.exists(ALLOW):
    for LINE in open(ALLOW):
      if LINE.strip() and not LINE.startswith('#'):
        FILE, FN, CALL, REASON = LINE.rstrip('\n').split('\t')
        ALLOWED[FILE, FN, CALL] = REASON
  USED = set()
  for FILE, FN, CALL, COUNT, (F, L) in FOUND:
    KEY = (FILE, FN, CALL) if (FILE, FN, CALL) in ALLOWED else (FILE, '*', CALL)
    if KEY not in ALLOWED:
      KEY = (FILE, FN, '*') if (FILE, FN, '*') in ALLOWED else (FILE, '*', '*')
    if O.list:
      print('%s\t%s\t%s\t%d\t%s:%d\t%s' % (FILE, FN, CALL, COUNT, F, L, ALLOWED.get(KEY, '-')))
    if KEY in ALLOWED:
      USED.add(KEY)
    else:
      PROBLEMS.append('%s:%d: %s calls %s, which the record of the game\'s setters does not see' % (F, L, FN, CALL))
  for KEY in sorted(set(ALLOWED) - USED):
    PROBLEMS.append('%s: the row for %s %s %s matches nothing' % ((ALLOW,) + KEY))
  for P in PROBLEMS:
    print(P)
  print('gx_state_scan: %d host only calls in %d units and port/src, %d findings' % (len(FOUND), len(UNITS), len(PROBLEMS)))
  if O.check and PROBLEMS:
    sys.exit(1)


main()
