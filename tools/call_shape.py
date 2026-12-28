#!/usr/bin/env python3
# fallback for a caller that cannot use a prototype header (the plain call changes code or a type name clashes): drop its
# local prototype of the function the compiler names and call it through a cast to that old prototype, until the file gates OK.
# usage: tools/call_shape.py FILE.c   (the first original goes to build/call_shape/orig/)
import re, sys, subprocess, shutil, os
F = sys.argv[1]
ORIG = 'build/call_shape/orig/' + os.path.basename(F)
os.makedirs(os.path.dirname(ORIG), exist_ok=True)
if not os.path.exists(ORIG): shutil.copy2(F, ORIG)
def gate():
  R = subprocess.run(['python3', 'tools/unit_gate.py', 'check', F], capture_output=True, text=True).stdout
  return R.startswith('OK'), R
for STEP in range(12):
  OK, OUT = gate()
  if OK: print('OK', F, 'after', STEP, 'shapes'); sys.exit(0)
  M = re.search(r"identifier '(fn_[0-9A-F]{8})\(", OUT) or re.search(r'^#\s+\d+: .*?\b(fn_[0-9A-F]{8})\s*\(.*\n#\s+Error:.*\n#\s+illegal function overloading', OUT, re.M)
  if not M: print('STUCK', F, OUT[:600]); break
  N = M.group(1); T = open(F).read()
  DECL = list(re.finditer(r'^[ \t]*(?:extern\s+(?:"C"\s+)?)?(?:static\s+)?([A-Za-z_][\w \t\*]*?)\b%s\s*\(([^;{}]*)\)\s*;[^\n]*\n' % N, T, re.M))
  DECL = [D for D in DECL if not D.group(1).strip().startswith(('return', 'else'))]
  if not DECL: print('NO DECL', F, N); break
  RET = DECL[0].group(1).strip(); PS = DECL[0].group(2).strip() or 'void'
  PS = ', '.join(re.sub(r'(?<=[\w\*])\s*\b(arg\d+|ARG\d+|[a-z]\w*)\s*$', '', Q.strip()) if re.search(r'[\w\*]\s*\*?\s*[A-Za-z_]\w*\s*$', Q.strip()) and len(Q.split()) > 1 else Q.strip() for Q in PS.split(','))
  for D in reversed(DECL): T = T[:D.start()] + T[D.end():]
  CAST = '(*(%s (*)(%s))&%s)(' % (RET, PS, N)
  T = re.sub(r'(?<![\w&])%s\s*\(' % N, lambda X: CAST, T)
  open(F, 'w').write(T); print('shape', F, N, CAST)
else:
  print('GAVE UP', F)
sys.exit(1)
