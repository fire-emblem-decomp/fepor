#!/usr/bin/env python3
# clean-up stage p2: when two or more callers agree with each other and disagree with a definition on an
# integer or float parameter or return type, try the callers' type in the definition. a definition whose
# object stays identical takes it, then tools/proto_retype.py can align the callers
# usage: tools/proto_def_align.py [-n] [--jobs N] [fn_X ...]
import re, os, sys, json, subprocess, collections
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from proto_table import scan, split_params, klass

DRY = '-n' in sys.argv
JOBS = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else 8
ONLY = {A for A in sys.argv[1:] if A.startswith('fn_')}
SCALAR = {'s8', 'u8', 's16', 'u16', 's32', 'u32', 'f32', 'f64'}

def gate(F):
  R = subprocess.run(['python3', 'tools/unit_gate.py', 'check', F], capture_output=True, text=True)
  return R.stdout.startswith('OK')

def head_parts(TEXT, NAME):
  M = re.match(r'(.*?)\b%s\s*\((.*)\)\s*$' % NAME, TEXT)
  return (M.group(1), split_params(M.group(2))) if M else (None, None)

def param_type(P):
  # a parameter without its name: drop a trailing identifier when what is left still has a type word
  P = P.strip()
  M = re.match(r'(.*?[\w\*\s])\s*\b([A-Za-z_]\w*)$', P)
  if M and klass(M.group(1)) != 'byval:' + M.group(1).split(' ')[0] and M.group(1).strip() not in ('', 'const'):
    return M.group(1).strip(), M.group(2)
  return P, None

def plan():
  DEFS, CALLS = scan()
  OUT = []
  for N, CS in CALLS.items():
    if N not in DEFS or (ONLY and N not in ONLY): continue
    D = DEFS[N]; DR, DP = D['cls']
    OTHER = [C for C in CS if C['file'] != D['file'] and C['cls'] != D['cls'] and len(C['cls'][1]) == len(DP)]
    if len(OTHER) < 2: continue
    TOP, CNT = collections.Counter(json.dumps(C['cls']) for C in OTHER).most_common(1)[0]
    if CNT < 2: continue
    CR, CP = json.loads(TOP)
    SAMPLE = next(C for C in OTHER if json.dumps(C['cls']) == TOP)
    _, CPARAMS = head_parts(SAMPLE['text'], N)
    DHEAD, DPARAMS = head_parts(D['text'], N)
    if DHEAD is None or CPARAMS is None or len(CPARAMS) != len(DPARAMS): continue
    NEWP = list(DPARAMS); CHANGED = False
    for I, (A, B) in enumerate(zip(DP, CP)):
      if A != B and A in SCALAR and B in SCALAR:
        CT, _ = param_type(CPARAMS[I]); DT, DN = param_type(DPARAMS[I])
        NEWP[I] = CT + (' ' + DN if DN else ''); CHANGED = True
    NEWHEAD = DHEAD
    if CR != DR and CR in SCALAR and DR in SCALAR:
      CHEAD, _ = head_parts(SAMPLE['text'], N)
      RT = re.sub(r'^\s*(extern\s+("C"\s+)?)?', '', CHEAD).strip()
      LINK = re.match(r'\s*((?:extern\s+"C"\s+)?(?:static\s+)?(?:inline\s+)?)', DHEAD).group(1)
      NEWHEAD = LINK + RT + ' '; CHANGED = True
    if not CHANGED: continue
    OUT.append(dict(fn=N, file=D['file'], line=D['line'], old=D['text'], new=NEWHEAD + N + '(' + ', '.join(NEWP) + ')', callers=CNT))
  return OUT

def apply_one(P):
  F = P['file']; ORIG = open(F).read(); L = ORIG.split('\n')
  # the definition line and any same-file prototypes of it
  HITS = 0
  for I, LINE in enumerate(L):
    M = re.search(r'([A-Za-z_][\w \*]*?\b%s\s*\([^;{]*?\))(\s*[;{])' % P['fn'], LINE)
    if not M or re.search(r'\b(return|=)\b', LINE[:M.start(1)]): continue
    OLDH = re.sub(r'\s+', ' ', M.group(1))
    _, OP = head_parts(OLDH, P['fn'])
    if OP is None: continue
    L[I] = LINE[:M.start(1)] + P['new'] + LINE[M.end(1):]; HITS += 1
  if not HITS: return P, False
  open(F, 'w').write('\n'.join(L))
  OK = gate(F)
  if not OK: open(F, 'w').write(ORIG)
  return P, OK

def main():
  PL = plan()
  print('candidates', len(PL))
  if DRY:
    for P in PL[:8]: print(P['fn'], '|', P['old'], '->', P['new'])
    return
  # one function per file at a time: files with several candidates go in sequence
  BYFILE = collections.defaultdict(list)
  for P in PL: BYFILE[P['file']].append(P)
  def run(F):
    return [apply_one(P) for P in BYFILE[F]]
  DONE, LEFT = [], []
  with ThreadPoolExecutor(JOBS) as EX:
    for RS in EX.map(run, sorted(BYFILE)):
      for P, OK in RS: (DONE if OK else LEFT).append(P)
  print('definitions aligned', len(DONE), 'kept', len(LEFT))
  json.dump(dict(done=DONE, left=LEFT), open('build/proto_def_align_last.json', 'w'), indent=0)

if __name__ == '__main__':
  main()
