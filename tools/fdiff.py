#!/usr/bin/env python3
# show per-function match and a side-by-side instruction diff for one unit
# usage: tools/fdiff.py <unit> [function]
#   unit: name as in objdiff.json, e.g. dolphin/os/OSCache (the "main/" prefix is optional)
#   with no function, lists every function's match percent
import sys, json, subprocess, os

UNIT = sys.argv[1]
if not UNIT.startswith('main/'): UNIT = 'main/' + UNIT
UNIT = os.path.splitext(UNIT)[0]
FUNC = sys.argv[2] if len(sys.argv) > 2 else None
OUT = 'build/fdiff.json'
P = subprocess.run(['build/tools/objdiff-cli', 'diff', '-p', '.', '-u', UNIT, '-o', OUT, '--format', 'json'], capture_output=True, text=True)
if P.returncode:
  print(P.stdout + P.stderr); sys.exit(1)
D = json.load(open(OUT))
LEFT, RIGHT = D['left'], D.get('right') or {'symbols': []}

def IS_FUNC(S):
  return 'instructions' in S

def ROWS(S):
  OUT_ROWS = []
  for I in S.get('instructions', []):
    INS = I.get('instruction')
    OUT_ROWS.append(((INS or {}).get('formatted', ''), I.get('diff_kind', '')))
  return OUT_ROWS

if not FUNC:
  for S in LEFT['symbols']:
    if IS_FUNC(S):
      MP = S.get('match_percent')
      print('%7s  %s' % ('-' if MP is None else '%.1f%%' % MP, S['name']))
  sys.exit(0)

L = next((S for S in LEFT['symbols'] if S['name'] == FUNC), None)
if L is None:
  print('no function', FUNC); sys.exit(1)
R = next((S for S in RIGHT['symbols'] if S['name'] == FUNC), {'instructions': []})
print('%s: %s%%' % (FUNC, L.get('match_percent')))
LR, RR = ROWS(L), ROWS(R)
for i in range(max(len(LR), len(RR))):
  A = LR[i] if i < len(LR) else ('', '')
  B = RR[i] if i < len(RR) else ('', '')
  MARK = ' ' if not A[1] and not B[1] else '!'
  print('%4x %s %-42s | %s' % (i * 4, MARK, A[0][:42], B[0][:42]))
