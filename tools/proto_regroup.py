#!/usr/bin/env python3
"""Sorts the prototypes of the single function units into one header for each source folder, include/game/proto/<folder>_functions.h.

usage: tools/proto_regroup.py [-n]     after a unit has moved to another folder, a second run changes nothing

It reads the shared headers there are, puts each prototype under the folder its unit lies in, in the order of the binary, and changes the
includes of everything that used one: a file gets the headers of the functions it names. What a file could see before through a shared
header and still uses (a type or a prototype) gets an include of its own."""
import argparse, collections, functools, re
from pathlib import Path
from unit_paths import game_headers, game_sources, functions, unit_at

OUT = Path('include/game/proto')
# functions that go into <folder>_functions_apart.h (or _apart_2): a file that uses other functions of the folder declares one of these itself
# in another way, or has a type of its own by a name they need, and mwcc makes other code or none when both are in sight
APART = Path('tools/proto_apart.tsv')
FOLDERS = sorted(P.name for P in Path('src/game').iterdir() if P.is_dir())
MARK = '(kept by tools/proto_regroup.py)'
INCLUDE = re.compile(r'(?m)^[ \t]*#[ \t]*include[ \t]+"([^"]+)"[^\n]*\n')
WORD = re.compile(r'[A-Za-z_]\w*')
TYPE = re.compile(r'\}\s*(\w+)\s*;|\btypedef\s+[^;{}()]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)*;|\btypedef[^;{}]*\(\s*\*\s*(\w+)\s*\)|\b(?:struct|union|class|enum)\s+(\w+)\s*(?::[^{;]*)?\{'
                  r'|PROC_VIEW\((\w+)')
DEFINE = re.compile(r'(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)')


def shared_headers():
  return sorted(H for H in OUT.glob('*.h') if H.stem.startswith('blk_8') or MARK in H.read_text()[:400])


def parse(TEXT):
  """(includes of the two parts, chunks of the c part, chunks of the c++ part). a chunk is a declaration with the comment above it, or a whole
  #if block"""
  INC, PARTS, NOW = ([], []), ([], []), 0
  LINES = TEXT.split('\n')
  i, NOTE = 0, []
  while i < len(LINES):
    L = LINES[i]; S = L.strip()
    if S.startswith('//'):
      if MARK not in S and not re.match(r'// (?:prototypes of the functions |the second part needs |not in \w+_functions\.h |a function with a header )', S): NOTE.append(L)
    elif re.match(r'#if defined\(__cplusplus\) && !defined\(\w+_CPP\)', S): NOW = 1
    elif not S or re.match(r'#ifndef INCLUDE_GAME|#define INCLUDE_GAME|extern "C" \{$|\}$|#endif$|PORT_C_(?:BEGIN|END)$|#include "m2c/port\.h"', S): pass
    elif S == '#ifdef __cplusplus' and LINES[i + 1].strip() in ('extern "C" {', '}') and LINES[i + 2].strip() == '#endif': i += 2
    elif S.startswith('#include'): INC[NOW].append(re.search(r'"([^"]+)"', S)[1])
    else:
      START, DEPTH = i, 0
      while True:
        S = LINES[i].strip()
        DEPTH += S.startswith('#if') - S.startswith('#endif')
        if not DEPTH and (S.startswith('#endif') or S.endswith(';') or re.search(r';\s*//', S)): break
        i += 1
      PARTS[NOW].append('\n'.join(NOTE + LINES[START:i + 1])); NOTE = []
    i += 1
  return INC, *PARTS


def strip(T):
  return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', ' ', T, flags=re.S)


class Tree:
  """what each file sees through its includes"""
  def __init__(SELF, TEXT):
    SELF.TEXT = TEXT
    SELF.DIRECT = {F: [P for N in INCLUDE.findall(T) if (P := next((Q for Q in ('include/' + N, 'src/' + N) if Q in TEXT), None))] for F, T in TEXT.items()}
    SELF.PLAIN = {F: {N for M in TYPE.findall(strip(T)) for N in M if N} for F, T in TEXT.items() if F.startswith('include/')}
    SELF.TYPES = {F: NAMES | set(DEFINE.findall(TEXT[F])) for F, NAMES in SELF.PLAIN.items()}
    SELF.CLOSED = {}

  def closure(SELF, F):
    if F not in SELF.CLOSED:
      SEEN, TODO = set(), list(SELF.DIRECT[F])
      while TODO:
        H = TODO.pop()
        if H not in SEEN: SEEN.add(H); TODO += SELF.DIRECT[H]
      SELF.CLOSED[F] = SEEN
    return SELF.CLOSED[F]

  @functools.cached_property
  def OWNERS(SELF):
    # a type name -> the headers that define it
    OUT = collections.defaultdict(set)
    for F, NAMES in SELF.TYPES.items():
      for N in NAMES: OUT[N].add(F)
    return OUT


@functools.lru_cache(None)
def apart():
  return dict(L.split('\t')[:2] for L in APART.read_text().splitlines() if L and not L.startswith('#')) if APART.is_file() else {}


def home(NAME, ADDRESS):
  # the shared header of a function
  AT = apart().get(NAME, '')
  return AT if AT and AT[0] != '_' else unit_at(ADDRESS).split('/')[2] + '_functions' + AT


def write(NAME, FOLDER, INC, PARTS):
  G = 'INCLUDE_GAME_PROTO_%s_H' % NAME.upper()
  if '_functions' not in NAME: T = '// a function with a header of its own, as other files declare it another way or have types it needs, see tools/proto_apart.tsv\n// %s\n' % MARK
  else:
    T = '// the functions of src/game/%s that have a file of their own and are called from others %s\n' % (FOLDER, MARK)
    if '_apart' in NAME: T += '// not in %s_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv\n' % FOLDER
  if PARTS[1]: T += '// the second part needs c++ mode, include this again after #pragma cplusplus on to get it\n'
  T += '#ifndef %s\n#define %s\n#include "m2c/port.h"\n' % (G, G)
  T += ''.join('#include "%s"\n' % I for I in INC[0]) + '#ifdef __cplusplus\nextern "C" {\n#endif\n' + ''.join(C + '\n' for C in PARTS[0]) + '#ifdef __cplusplus\n}\n#endif\n#endif\n'
  if PARTS[1]: T += '\n#if defined(__cplusplus) && !defined(%s_CPP)\n#define %s_CPP\n%sextern "C" {\n%s}\n#endif\n' % (G, G, ''.join('#include "%s"\n' % I for I in INC[1]), ''.join(C + '\n' for C in PARTS[1]))
  return T


def regroup(DRY=False):
  FILES = game_sources('.c', '.cpp', '.inc') + game_headers(True) + [str(P) for P in sorted(Path('port/src').rglob('*')) if P.suffix in ('.c', '.cpp', '.h', '.hpp')]
  FILES += [str(P) for P in Path('include/m2c').glob('*.h')]
  TEXT = {F: Path(F).read_text(encoding='latin1') for F in FILES}
  OLD = Tree(TEXT)
  ADDRESS = {N: A for A, N in functions()}
  SHARED_NOW = [str(H) for H in shared_headers()]
  GROUPS = collections.defaultdict(lambda: ({0: set(), 1: set()}, {0: [], 1: []}))
  HOLDS, LOOSE = {}, []
  def used(CHUNK): return set(WORD.findall(strip(CHUNK)))
  for H in SHARED_NOW:
    INCS, *PARTS = parse(TEXT[H])
    for K, CHUNKS in enumerate(PARTS):
      # the second part comes after the first
      INC = [(0, I) for I in INCS[0]] + ([(1, I) for I in INCS[1]] if K else [])
      for C in CHUNKS:
        NAMES = [M[1] for M in re.finditer(r'\b(\w+)\s*\(', strip(C)) if M[1] in ADDRESS]
        if not NAMES: LOOSE.append((K, C)); continue
        HOMES = {home(N, ADDRESS[N]) for N in NAMES}
        # functions of one #if block stay together
        NAME = sorted(HOMES, key=lambda N: (N.endswith('_functions'), not N.endswith('_apart'), N))[0]
        GROUPS[NAME][1][K].append((ADDRESS[NAMES[0]], C))
        for N in NAMES: HOLDS[N] = NAME
        for N in {N for M in TYPE.findall(strip(C)) for N in M if N}: HOLDS[N] = NAME
        # an include goes along with the type it is needed for, and names the header that defines it
        for W in used(C):
          for PART, I in INC:
            P = 'include/' + I
            FOUND = [P] if W in OLD.PLAIN.get(P, ()) else [Q for Q in sorted(OLD.closure(P)) if W in OLD.PLAIN.get(Q, ())] if P in OLD.DIRECT else []
            # what only c++ mode has can't be what a declaration of the first part means
            FOUND = [Q for Q in FOUND if Q.startswith('include/game/') and (PART or Q == P or not re.search(r'needs? c\+\+ mode', TEXT[Q]))]
            if FOUND:
              GROUPS[NAME][0][PART].add(FOUND[0][len('include/'):])
              # some headers have a second part of their own
              if K and FOUND[0][len('include/'):] in INCS[1]: GROUPS[NAME][0][1].add(FOUND[0][len('include/'):])
              break
  NEW = {}
  for NAME, (INC, PARTS) in sorted(GROUPS.items()):
    BODY = {}
    for K in (0, 1):
      ROWS = [C for _, C in sorted(PARTS[K], key=lambda R: R[0])]
      WORDS = set().union(*map(used, ROWS)) if ROWS else set()
      # a forward declaration stands in every header that needs it
      HEAD = []
      for PART, C in LOOSE:
        M = re.search(r'(?:struct|class|union)\s+(\w+)\s*;|typedef .*?(\w+)\s*;', C)
        if M: NEEDED = (M[1] or M[2]) in WORDS
        else:
          # an include for one side only
          I = 'include/' + INCLUDE.search(C)[1]
          NEEDED = any(W in OLD.TYPES.get(Q, ()) for Q in {I} | OLD.closure(I) for W in WORDS)
        if PART == K and NEEDED and C not in HEAD: HEAD.append(C)
      BODY[K] = HEAD + ROWS
    FOLDER = NAME.split('_')[0]
    INC = [sorted(I for I in INC[K] if I != 'game/proto/%s.h' % NAME and 'include/' + I not in SHARED_NOW and I[11:-2] not in GROUPS) for K in (0, 1)]
    NEW[str(OUT / (NAME + '.h'))] = write(NAME, FOLDER, INC, BODY)
  # who used one
  NEXT = {F: T for F, T in TEXT.items() if F not in SHARED_NOW} | NEW
  # a file names what its macros name
  MACROS = collections.defaultdict(set)
  for F, T in TEXT.items():
    if F.startswith('include/'):
      for M in re.finditer(r'(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)((?:[^\n]*\\\n)*[^\n]*)', T): MACROS[M[1]] |= set(WORD.findall(strip(M[2])))
  def named(T):
    WORDS = used(T); TODO = [W for W in WORDS if W in MACROS]; DONE = set()
    while TODO:
      W = TODO.pop()
      if W in DONE: continue
      DONE.add(W); NEWS = MACROS[W] - WORDS; WORDS |= NEWS; TODO += [N for N in NEWS if N in MACROS]
    return WORDS
  ANY = '|'.join({Path(H).stem for H in SHARED_NOW} | GROUPS.keys())
  SPAN = re.compile(r'(?m)^[ \t]*#[ \t]*include[ \t]+"game/proto/(?:%s)\.h"[^\n]*\n' % ANY)
  for F, T in list(NEXT.items()):
    if F in NEW or not SPAN.search(T): continue
    WORDS = named(T)
    def lines(M):
      H = 'include/' + re.search(r'"([^"]+)"', M[0])[1]
      if H not in TEXT: return M[0]
      _, *PARTS = parse(TEXT[H])
      HERE = {HOLDS[N] for C in PARTS[0] + PARTS[1] for N in WORD.findall(strip(C)) if N in HOLDS and N in WORDS}
      return ''.join('#include "game/proto/%s.h"\n' % N for N in sorted(HERE)) or '//DROP\n'
    T = SPAN.sub(lines, T)
    # the same line twice in one stretch of includes
    OUTL, SEEN = [], set()
    for L in T.split('\n'):
      if L == '//DROP': continue
      if re.match(r'\s*#\s*(?:pragma|if|else|elif|endif)', L): SEEN = set()
      if re.match(r'#include "game/proto/(?:%s)\.h"' % ANY, L):
        if L in SEEN: continue
        SEEN.add(L)
      OUTL.append(L)
    NEXT[F] = '\n'.join(OUTL)
  # what was in sight and isn't any more
  PROTO = lambda TREE: {F: {N for N in set(WORD.findall(strip(TREE.TEXT[F]))) & HOLDS.keys()} for F in TREE.TEXT if F in SHARED_NOW or F in NEW}
  NAMED = {F: {M[1] for M in re.finditer(r'\b(\w+)\s*\(', strip(T)) if M[1] in ADDRESS} for F, T in NEXT.items() if F.startswith('include/')}
  for TURN in range(3):
    TREE = Tree(NEXT); BEFORE, AFTER = PROTO(OLD), PROTO(TREE); ADDED = 0
    for F in sorted(NEXT):
      if F not in TEXT or F in NEW or not F.startswith(('src/', 'port/')): continue
      SAW, SEES = OLD.closure(F), TREE.closure(F)
      if not SAW & set(SHARED_NOW): continue
      WORDS = named(NEXT[F]) - {N for M in TYPE.findall(strip(NEXT[F])) for N in M if N}; NEED = set()
      for H in SAW & BEFORE.keys():
        for N in BEFORE[H] & WORDS:
          if not any(N in AFTER.get(Q, ()) for Q in SEES): NEED.add('game/proto/%s.h' % HOLDS[N])
      for H in SAW - SEES - set(SHARED_NOW):
        LOST = NAMED.get(H, set()) & WORDS
        if any(W in WORDS and not OLD.OWNERS[W] & SEES for W in OLD.TYPES.get(H, ())) or (LOST and LOST - set().union(*(NAMED.get(Q, set()) for Q in SEES))): NEED.add(H[len('include/'):])
      if not NEED: continue
      ADDED += len(NEED)
      T = NEXT[F]; TOP = INCLUDE.search(T).end()
      for M in INCLUDE.finditer(T):
        if re.search(r'(?m)^\s*#\s*(?:pragma|if)', T[TOP:M.start()]): break
        TOP = M.end()
      CPP = re.search(r'(?m)^[ \t]*#[ \t]*pragma[ \t]+cplusplus[ \t]+on[^\n]*\n', T)
      # what only c++ mode has comes behind the pragma
      LATE = [N for N in sorted(NEED) if CPP and CPP.end() > TOP and re.search(r'needs? c\+\+ mode', TREE.TEXT['include/' + N]) and 'generated by' not in TREE.TEXT['include/' + N]]
      LINES = lambda L: ''.join('#include "%s"\n' % N for N in L)
      if LATE: T = T[:CPP.end()] + LINES(LATE) + T[CPP.end():]
      NEXT[F] = T[:TOP] + LINES(N for N in sorted(NEED) if N not in LATE) + T[TOP:]
    if not ADDED: break
  CHANGED = [F for F in NEXT if NEXT[F] != TEXT.get(F)]
  GONE = [F for F in SHARED_NOW if F not in NEW]
  print('%d prototypes in %d headers, %d files change, %d headers go' % (len(HOLDS), len(NEW), len(CHANGED), len(GONE)))
  if DRY: return
  for F in CHANGED: Path(F).write_text(NEXT[F], encoding='latin1')
  for F in GONE: Path(F).unlink()


if __name__ == '__main__':
  P = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  P.add_argument('-n', action='store_true', help='only count')
  regroup(P.parse_args().n)
