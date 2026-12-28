#!/usr/bin/env python3
# finds prototypes whose parameter class order disagrees with a definition of the same function. mwcc passes integer
# and float arguments in separate register files, so a legacy declaration may list the floats first to steer scheduling
# and still match the definition's registers, but the host ABI assigns registers by position and gets it wrong.
# dc2: a declaration of an sdk function (PORT_GAME_SDK) is checked against aurora's header, which the host's calls go to. the calls follow the
# game's own declaration, so a swapped one gives aurora the wrong values without a word from a c compiler
# only what a host build sees is checked: code under #ifdef __MWERKS__ is skipped.
# usage: tools/proto_order_scan.py   (prints one line per mismatch, exit 1 when there is any)
import os, re, sys, glob, collections
from game_symbols import IDENTIFIER, game_functions
from unit_paths import game_headers, game_sources
FUNCTIONS = game_functions()
# finds declarations whose parameter class sequence (int/pointer vs f32/f64) differs from a definition of the same function
FILES = game_sources() + game_headers(True)
SIG = re.compile(rf'(?m)^([A-Za-z_][\w \t\*]*?)\b({IDENTIFIER})\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*([;{{])')
def classes(params):
  params = params.strip()
  if params in ('', 'void'): return ''
  out = []
  depth = 0; cur = ''
  parts = []
  for ch in params:
    if ch == '(' : depth += 1
    if ch == ')' : depth -= 1
    if ch == ',' and depth == 0:
      parts.append(cur); cur = ''
    else: cur += ch
  parts.append(cur)
  for p in parts:
    p = p.strip()
    if p == '...': out.append('V'); continue
    if '(*' in p or '*' in p or '[' in p: out.append('I'); continue
    toks = re.findall(r'[A-Za-z_]\w*', p)
    t = toks[:-1] if len(toks) > 1 else toks
    if any(x in ('f32', 'float') for x in t): out.append('F')
    elif any(x in ('f64', 'double') for x in t): out.append('D')
    else: out.append('I')
  return ''.join(out)
AURORA = os.environ.get('FEPOR_AURORA', 'ref/ext/portres/aurora') + '/include'
SDK = collections.defaultdict(set)
for F in glob.glob(f'{AURORA}/dolphin/**/*.h', recursive=True):
  S = re.sub(r'/\*.*?\*/|//[^\n]*', '', open(F, errors='replace').read(), flags=re.S)
  for ret, name, params, end in SIG.findall(S):
    if name not in FUNCTIONS or name.startswith('GX'): SDK[name].add(classes(params))
if not SDK: print('no aurora headers, sdk declarations not checked', file=sys.stderr)
sdk_decls = collections.defaultdict(list)
defs = collections.defaultdict(list)
decls = collections.defaultdict(list)
for F in FILES:
  try: S = open(F, errors='replace').read()
  except Exception: continue
  # keep only what a host build sees
  OUT = []; STACK = []
  for LINE in S.split('\n'):
    T = LINE.strip()
    if T.startswith('#'):
      W = T[1:].strip()
      if W.startswith('ifdef __MWERKS__') or W.startswith('if defined(__MWERKS__)'): STACK.append('mw')
      elif W.startswith('ifndef __MWERKS__') or W.startswith('if !defined(__MWERKS__)'): STACK.append('host')
      elif W.startswith(('if', 'ifdef', 'ifndef')): STACK.append('other')
      elif W.startswith('else'):
        if STACK and STACK[-1] == 'mw': STACK[-1] = 'host'
        elif STACK and STACK[-1] == 'host': STACK[-1] = 'mw'
      elif W.startswith('endif'):
        if STACK: STACK.pop()
      OUT.append(''); continue
    OUT.append('' if 'mw' in STACK else LINE)
  S = '\n'.join(OUT)
  # strip comments
  S2 = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), S, flags=re.S)
  S2 = re.sub(r'//[^\n]*', '', S2)
  for m in SIG.finditer(S2):
    ret, name, params, end = m.groups()
    if name in SDK and end == ';' and 'return' not in ret: sdk_decls[name].append((classes(params), F, S2.count('\n', 0, m.start()) + 1))
    if name not in FUNCTIONS: continue
    if 'return' in ret or '=' in ret or ret.strip().startswith(('else', 'if')): continue
    (defs if end == '{' else decls)[name].append((classes(params), F, S2.count('\n', 0, m.start()) + 1))
bad = 0
for name, D in sorted(defs.items()):
  dc = {c for c, _, _ in D}
  for c, F, L in decls.get(name, []):
    if c not in dc and sorted(c) == sorted(next(iter(dc))):
      bad += 1
      print(f'{name} def {sorted(dc)} decl {c} at {F}:{L}')
for name, D in sorted(sdk_decls.items()):
  for c, F, L in D:
    if c not in SDK[name] and any(sorted(c) == sorted(W) for W in SDK[name]):
      bad += 1
      print(f'{name} aurora {sorted(SDK[name])} decl {c} at {F}:{L}')
print('declarations whose class order differs from the definition:', bad, file=sys.stderr)
sys.exit(1 if bad else 0)
