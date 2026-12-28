#!/usr/bin/env python3
# text-level permuter for functions decomp-permuter can't parse (c++, mwcc extensions, pragmas).
# random rewrites that keep the code's meaning, inside the target function and its static inline
# helpers: swap adjacent independent statements (no calls, no shared writes), swap declarations, retype a 32-bit local, toggle `register`,
# ++/+=/-- forms, flipped comparisons, add/drop an integer cast. mutation rules adapted from
# decomp.wtf (MIT, src/decompnet/permuter.py). each variant is scored with try_func.py (diff lines,
# plus a penalty per word of size difference) and the walk keeps anything no worse
# usage: tools/text_permute.py <fn> <file.c> [--minutes N] [-j N] [--seed S]
#   improvements go to build/permute/<fn>/text-<score>.c; <file.c> itself is never written
import sys, os, re, random, subprocess, time, multiprocessing

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TYPES_32 = ['int', 'unsigned', 'unsigned int', 'long', 's32', 'u32']
# 32-bit casts only: a narrowing cast (short) on a wider value changes it
CASTS = ['(int)', '(unsigned)', '(s32)', '(u32)']
# a local declaration ('s32 x;', 'u8 *p = q;'); keywords like 'return 0;' and 'goto L;' aren't
DECL = re.compile(r'^(\s+)(register\s+)?((?:unsigned\s+|signed\s+)?(?!(?:return|goto|case|break|continue|else|do|delete|throw)\b)[A-Za-z_]\w*)(\s*\**\s*)([A-Za-z_]\w*)(\s*(?:=[^;]*)?;)\s*$')
STMT = re.compile(r'^\s+[^\s{}#][^{}]*;\s*$')
CONTROL = re.compile(r'\b(return|break|continue|goto|case|default)\b|^\s*(else|for|while|do|switch)\b')
REWRITES = [
  # whole statements only: '*p++;' or 'a[i]++;' must not become '*p += 1;'
  (re.compile(r'^(\s*)(\w+)\+\+;'), lambda M: '%s%s += 1;' % (M.group(1), M.group(2))),
  (re.compile(r'^(\s*)(\w+) \+= 1;'), lambda M: '%s++%s;' % (M.group(1), M.group(2))),
  (re.compile(r'^(\s*)\+\+(\w+);'), lambda M: '%s%s++;' % (M.group(1), M.group(2))),
  (re.compile(r'^(\s*)(\w+)--;'), lambda M: '%s%s -= 1;' % (M.group(1), M.group(2))),
  (re.compile(r'^(\s*)(\w+) -= 1;'), lambda M: '%s%s--;' % (M.group(1), M.group(2))),
  (re.compile(r'\((\w+) < (\w+)\)'), lambda M: '(%s > %s)' % (M.group(2), M.group(1))),
  (re.compile(r'\((\w+) > (\w+)\)'), lambda M: '(%s < %s)' % (M.group(2), M.group(1))),
  (re.compile(r'\((\w+) <= (\w+)\)'), lambda M: '(%s >= %s)' % (M.group(2), M.group(1))),
  (re.compile(r'\((\w+) >= (\w+)\)'), lambda M: '(%s <= %s)' % (M.group(2), M.group(1))),
  (re.compile(r'\(!(\w+)\)'), lambda M: '(%s == 0)' % M.group(1)),
  (re.compile(r'\((\w+) == 0\)'), lambda M: '(!%s)' % M.group(1)),
  (re.compile(r'\((\w+) != 0\)'), lambda M: '(%s)' % M.group(1)),
  (re.compile(r'\(\s*(?:unsigned short|unsigned|short|int|s32|u32)\s*\)\s*(?=\w)'), lambda M: ''),
]

def spans(TEXT, NAME):
  # line ranges (body only) of the target and of every static inline helper
  LINES = TEXT.split('\n'); OUT = []
  for I, L in enumerate(LINES):
    # the target, static inline helpers, other inline functions and c++ methods defined in a class
    # body (multi-line ones; a one-line body has nothing to reorder)
    if re.match(r'^[^\s#/].*\b%s\s*\([^;]*\)\s*\{?\s*$' % re.escape(NAME), L) or re.match(r'^(?:static\s+)?inline\b.*\(.*\)\s*\{?\s*$', L) \
        or re.match(r'^[ \t]+(?![ \t])(?!(?:if|for|while|switch|return|else|do)\b)[\w:<>\*& ]+\b\w+\s*\([^;{}]*\)\s*(?:const\s*)?\{\s*$', L):
      J = I; D = 0; SEEN = False
      while J < len(LINES):
        D += LINES[J].count('{') - LINES[J].count('}'); SEEN = SEEN or '{' in LINES[J]
        if SEEN and D == 0: break
        J += 1
      if SEEN: OUT.append((I + 1, J))
  return OUT

CALL = re.compile(r'\b(?!(?:if|while|for|switch|return|sizeof)\b)\w+\s*\(')
def written(L):
  # names a statement assigns or increments (the base name of 'a.b[i] = ...' is a)
  W = set(re.findall(r'(\w+)[\w.\[\]>-]*\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)', L))
  # ++/-- on a name or on an element of one ('a[i]++', '*p++' count as writing a and p)
  W |= set(re.findall(r'(\w+)[\w.\[\]>-]*\s*(?:\+\+|--)', L)) | set(re.findall(r'(?:\+\+|--)\s*\**(\w+)', L))
  return {X for X in W if X}

def independent(A, B):
  # swapping two statements keeps the meaning only if neither calls anything (a call can read or
  # write anything, and two calls must keep their order) and neither writes what the other uses
  if CALL.search(A) or CALL.search(B) or '*' in A.split('=')[0] or '*' in B.split('=')[0]: return False
  WA, WB = written(A), written(B)
  NA, NB = set(re.findall(r'\w+', A)), set(re.findall(r'\w+', B))
  return not (WA & NB) and not (WB & NA)

def mutate(LINES, LO, HI, RNG):
  K = RNG.randrange(7)
  if K == 0:
    P = [i for i in range(LO, HI - 1) if STMT.match(LINES[i]) and STMT.match(LINES[i + 1]) and not CONTROL.search(LINES[i] + LINES[i + 1])
         and not DECL.match(LINES[i]) and len(LINES[i]) - len(LINES[i].lstrip()) == len(LINES[i + 1]) - len(LINES[i + 1].lstrip())
         and independent(LINES[i], LINES[i + 1])]
    if not P: return False
    i = RNG.choice(P); LINES[i], LINES[i + 1] = LINES[i + 1], LINES[i]; return True
  if K == 1:
    RUN = [i for i in range(LO, HI) if DECL.match(LINES[i]) and '=' not in LINES[i]]
    if len(RUN) < 2: return False
    A, B = RNG.sample(RUN, 2); LINES[A], LINES[B] = LINES[B], LINES[A]; return True
  if K == 2:
    C = [i for i in range(LO, HI) if (M := DECL.match(LINES[i])) and M.group(3) in TYPES_32 and not M.group(4).strip()]
    if not C: return False
    i = RNG.choice(C); M = DECL.match(LINES[i])
    LINES[i] = M.group(1) + (M.group(2) or '') + RNG.choice([T for T in TYPES_32 if T != M.group(3)]) + M.group(4) + M.group(5) + M.group(6); return True
  if K == 3:
    C = [i for i in range(LO, HI) if DECL.match(LINES[i])]
    if not C: return False
    i = RNG.choice(C); M = DECL.match(LINES[i])
    LINES[i] = M.group(1) + ('' if M.group(2) else 'register ') + M.group(3) + M.group(4) + M.group(5) + M.group(6); return True
  if K in (4, 5):
    O = [(i, RX, FN) for i in range(LO, HI) for RX, FN in REWRITES if RX.search(LINES[i])]
    if not O: return False
    i, RX, FN = RNG.choice(O); M = RNG.choice(list(RX.finditer(LINES[i])))
    LINES[i] = LINES[i][:M.start()] + FN(M) + LINES[i][M.end():]; return True
  # rvalues only: never an assignment target, a call, or the base of a member/array access
  C = [(i, M) for i in range(LO, HI) if not DECL.match(LINES[i]) and '=' in LINES[i]
       for M in re.finditer(r'(?<=[=(,+\-*/&|^ ])(\w+)\b(?!\s*(?:\(|=(?!=)|\+\+|--|\[|\.|->|[-+*/&|^]=))', LINES[i]) if not M.group(1).isdigit()]
  if not C: return False
  i, M = RNG.choice(C); LINES[i] = LINES[i][:M.start()] + RNG.choice(CASTS) + LINES[i][M.start():]; return True

def score(ARGS):
  NAME, PATH = ARGS
  R = subprocess.run(['python3', os.path.join(ROOT, 'tools/try_func.py'), NAME, PATH], capture_output=True, text=True, cwd=ROOT)
  OUT = R.stdout
  if OUT.startswith('MATCH'): return 0
  M = re.search(r'original 0x([0-9a-f]+) bytes, ours 0x([0-9a-f]+) bytes', OUT)
  if not M: return None
  DIFF = sum(1 for L in OUT.split('\n') if L[:1] in '+-' and not L.startswith(('+++', '---')))
  return DIFF + 25 * abs(int(M.group(1), 16) - int(M.group(2), 16)) // 4 + (1 if DIFF == 0 else 0)

def main():
  NAME, SRC = sys.argv[1], sys.argv[2]
  OPT = lambda K, D: type(D)(sys.argv[sys.argv.index(K) + 1]) if K in sys.argv else D
  MIN, JOBS, SEED = OPT('--minutes', 10.0), OPT('-j', 6), OPT('--seed', int(time.time()))
  D = os.path.join(ROOT, 'build/permute', NAME); os.makedirs(D, exist_ok=True)
  TEXT = open(SRC).read()
  if TEXT.startswith('//') and '/fail/' in os.path.abspath(SRC): TEXT = TEXT.split('\n', 1)[1]
  BASE = os.path.join(D, 'text-base.c'); open(BASE, 'w').write(TEXT)
  BEST = CUR = score((NAME, BASE)); BEST_T = CUR_T = TEXT
  if BEST is None: sys.exit('base version does not compile')
  print('base score', BEST, flush=True)
  RNG = random.Random(SEED); END = time.time() + MIN * 60; N = 0; IDLE = 0
  with multiprocessing.Pool(JOBS) as POOL:
    while time.time() < END and BEST:
      CANDS = []
      for K in range(JOBS):
        LINES = CUR_T.split('\n'); SP = spans(CUR_T, NAME)
        if not SP: sys.exit('no function body found')
        for _ in range(RNG.choice((1, 1, 2, 3))):
          LO, HI = RNG.choice(SP); mutate(LINES, LO, HI, RNG)
        T = '\n'.join(LINES)
        if T == CUR_T: continue
        P = os.path.join(D, 'text-w%d.c' % K); open(P, 'w').write(T); CANDS.append((P, T))
      # nothing left to rewrite (a tiny function): stop instead of spinning until the deadline
      IDLE = 0 if CANDS else IDLE + 1
      if IDLE >= 500: print('no rewritable statements left', flush=True); break
      for (P, T), S in zip(CANDS, POOL.map(score, [(NAME, P) for P, _ in CANDS])):
        N += 1
        if S is None: continue
        if S <= CUR: CUR, CUR_T = S, T
        if S < BEST:
          BEST, BEST_T = S, T
          open(os.path.join(D, 'text-%d.c' % S), 'w').write(T)
          print('%d variants: score %d' % (N, S), flush=True)
  for K in range(JOBS):
    P = os.path.join(D, 'text-w%d.c' % K)
    if os.path.exists(P): os.remove(P)
  print('done: %d variants, best %d%s' % (N, BEST, ' (MATCH: build/permute/%s/text-0.c)' % NAME if BEST == 0 else ''))

if __name__ == '__main__':
  main()
