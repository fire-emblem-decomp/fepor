# mark units in config/GFEP01/libs.json as matching (or not, with --off)
import sys, json
P = 'config/GFEP01/libs.json'
VAL = '--off' not in sys.argv
NAMES = [A for A in sys.argv[1:] if not A.startswith('--')]
L = json.load(open(P))
for E in L:
  if E['name'] in NAMES: E['matching'] = VAL; print(E['name'], '->', VAL)
json.dump(L, open(P, 'w'), indent=1)
