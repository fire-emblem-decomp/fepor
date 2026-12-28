#!/usr/bin/env python3
# writes the host thunks of the vm builtins (port/src/vm_natives.c) from their registrations and definitions.
# a script calls a builtin with s32 argument words, and a word that holds an address holds a 32-bit game address
# (see include/game/script/vm_record.h). each thunk reads the words and calls the builtin through its own prototype:
# a pointer, sptr or uptr parameter gets port_ptr32 of its word, any other parameter the word converted to its type,
# and the result comes back as an s32 (0 for a void builtin). the host registrar stores the thunk's index.
# the builtins are every function a call to the registrar at 0x80013c08 registers. a definition must be
# unique (or repeated with the same signature in #ifdef branches), not static, return void or an integer type and take
# scalar or pointer parameters, and each sptr or uptr parameter must be used as a pointer (cast to a pointer type,
# checked with PORT_MEM1_OUT, or passed on to a callee that takes or uses it as one) so a number is never turned into an
# address. anything else stops with an error. an address word in an integer parameter of another type stays a word,
# so such a parameter has to be sptr or uptr.
# usage: tools/port_vm.py [--check] [-v]   (--check reports a stale file and changes nothing, -v lists the
# registrations whose argument count differs from the definition's, except the ones in UNREAD)
import os, re, sys, glob
from game_symbols import IDENTIFIER, game_functions, name_at
from unit_paths import game_sources
OUT = 'port/src/vm_natives.c'
INTS = {'s32', 'u32', 's16', 'u16', 's8', 'u8', 'int', 'char', 'BOOL', 'u64', 's64'}
WORDS = {'sptr', 'uptr'}
# registrations with more words than the definition takes, where the original asm never reads the extra words. the
# thunk passes only the declared ones, which is what the builtin uses
UNREAD = {0x800B8178: 1, 0x800B819C: 1, 0x800BAEFC: 2, 0x801A1170: 3, 0x801A2654: 2}

def body_at(T, I):
  D = 1
  J = I
  while D:
    D += {'{': 1, '}': -1}.get(T[J], 0); J += 1
  return T[I:J - 1]

def split_args(S):
  OUT = []; D = 0; CUR = ''
  for C in S:
    if C == ',' and D == 0:
      OUT.append(CUR.strip()); CUR = ''; continue
    D += {'(': 1, ')': -1}.get(C, 0); CUR += C
  if CUR.strip(): OUT.append(CUR.strip())
  return OUT

def definition(SRC, F):
  for P, T in SRC.items():
    M = re.search(r'^(?:extern "C" |PORT_C_ENTRY )?[A-Za-z_][\w \*]*?\b%s\s*\(([^)]*)\)\s*\{' % F, T, re.M)
    if M: return [A.strip() for A in M.group(1).split(',')], body_at(T, M.end())
  return None, None

# a parameter is used as a pointer when the body casts it to a pointer type, checks it with PORT_MEM1_OUT, or passes
# it on to a callee whose definition takes a pointer there, or an sptr or uptr the callee uses as a pointer
def pointer_use(BODY, NM, SRC, FUNCTIONS, DEPTH):
  if re.search(r'\(\s*(?:const\s+)?\w+\s*\*+\s*\)\s*\(?\s*%s\b|PORT_MEM1_OUT\(\s*%s\s*\)' % (NM, NM), BODY):
    return True
  if DEPTH == 0: return False
  for C in re.finditer(rf'\b({IDENTIFIER})\s*\)*\s*\(', BODY):
    if C[1] not in FUNCTIONS: continue
    J = C.end(); D = 1; K = J
    while D and K < len(BODY):
      D += {'(': 1, ')': -1}.get(BODY[K], 0); K += 1
    for N, A in enumerate(split_args(BODY[J:K - 1])):
      if A != NM: continue
      PS, B = definition(SRC, C.group(1))
      if not PS or N >= len(PS): continue
      M = re.match(r'(?:const\s+)?(\w+)\s*(\**)\s*(\w+)$', PS[N])
      if not M: continue
      if M.group(2): return True
      if M.group(1) in WORDS and pointer_use(B, M.group(3), SRC, FUNCTIONS, DEPTH - 1): return True
  return False

def main():
  CHECK = '--check' in sys.argv
  VERB = '-v' in sys.argv
  SRC = {P: open(P, errors='replace').read() for P in game_sources()}
  FUNCTIONS = game_functions()
  REGISTRAR = name_at(0x80013C08, ".text")
  REG_CALL = re.compile(rf'\b{REGISTRAR}\s*\(')
  REG_DECL = re.compile(rf'\s*(extern\s+)?(void|s32)\s+{REGISTRAR}\b')
  REG = re.compile(rf'\b{REGISTRAR}\s*\((.*?),\s*\(?[^,]*?\b({IDENTIFIER})\)?\s*,\s*(\d+)\s*\)\s*;')
  REGS = []
  for P, T in SRC.items():
    if P == "src/" + FUNCTIONS[REGISTRAR][1]: continue
    for LINE in T.splitlines():
      if not REG_CALL.search(LINE) or REG_DECL.match(LINE): continue
      M = REG.search(LINE)
      if not M or M[2] not in FUNCTIONS:
        raise SystemExit(f'{P}: cannot resolve {REGISTRAR} registration: {LINE.strip()}')
      REGS.append((P, M[2], int(M[3])))
  FNS = sorted({F for _, F, _ in REGS}, key=lambda F: (FUNCTIONS[F][0], F))
  ERR = []
  ROWS = []
  for F in FNS:
    DEFS = []
    for P, T in SRC.items():
      for M in re.finditer(r'^((?:[A-Za-z_]\w*[ \t\*]+)+?)%s\s*\(([^)]*)\)\s*\{' % F, T, re.M):
        DEFS.append((P, ' '.join(M.group(1).split()), ' '.join(M.group(2).split()), body_at(T, M.end())))
    if not DEFS:
      ERR.append('%s: no definition' % F); continue
    if len({(R, A) for _, R, A, _ in DEFS}) > 1:
      ERR.append('%s: definitions disagree: %s' % (F, '; '.join('%s %s(%s)' % (P, R, A) for P, R, A, _ in DEFS))); continue
    P, RET, ARGS, BODY = DEFS[0]
    if 'static' in RET.split() or 'inline' in RET.split():
      ERR.append('%s: static definition in %s' % (F, P)); continue
    RET = re.sub(r'^(?:extern |PORT_C_ENTRY )', '', RET).strip()
    if RET != 'void' and RET not in INTS:
      ERR.append('%s: returns %s' % (F, RET)); continue
    PARAMS = []
    if ARGS not in ('', 'void'):
      for A in ARGS.split(','):
        A = A.strip()
        M = re.match(r'((?:const\s+)?\w+(?:\s*\*+)?)\s*(\w+)$', A.replace(' *', ' *'))
        if not M:
          ERR.append('%s: parameter "%s" in %s' % (F, A, P)); break
        TY, NM = re.sub(r'\s*\*', ' *', ' '.join(M.group(1).split())).replace('* *', '**'), M.group(2)
        if '*' in TY: KIND = 'ptr'
        elif TY in WORDS: KIND = 'word'
        elif TY in INTS: KIND = 'int'
        else:
          ERR.append('%s: parameter type %s in %s' % (F, TY, P)); break
        if KIND == 'word':
          if not pointer_use(BODY, NM, SRC, FUNCTIONS, 2):
            ERR.append('%s: %s parameter %s is not used as a pointer' % (F, TY, NM))
        PARAMS.append((TY, NM, KIND))
    ROWS.append((F, RET, PARAMS, P))
  if ERR:
    raise SystemExit('\n'.join(ERR))
  NARGS = {F: len(PS) for F, _, PS, _ in ROWS}
  if VERB:
    for P, F, N in REGS:
      if N != NARGS[F] and UNREAD.get(FUNCTIONS[F][0]) != N: print('%s registers %s with %d words, its definition takes %d' % (P, F, N, NARGS[F]))
  L = ['// host thunks of the vm builtins (generated by tools/port_vm.py, don\'t edit). each reads the argument words',
       '// and calls its builtin through the prototype of the definition in src/game, see include/game/script/vm_record.h',
       '#include "m2c/m2c_prelude.h"',
       '#include "game/script/vm_record.h"',
       '#ifndef __MWERKS__']
  for F, RET, PARAMS, P in ROWS:
    L.append('%s %s(%s); // %s' % (RET, F, ', '.join(('%s%s' if T.endswith('*') else '%s %s') % (T, N) for T, N, _ in PARAMS) or 'void', os.path.basename(P)))
  L.append('')
  for F, RET, PARAMS, P in ROWS:
    CONV = []
    for I, (TY, NM, KIND) in enumerate(PARAMS):
      if KIND == 'ptr': CONV.append('(%s)port_ptr32((u32)A[%d])' % (TY, I))
      elif KIND == 'word': CONV.append('(%s)port_ptr32((u32)A[%d])' % (TY, I))
      else: CONV.append('(%s)A[%d]' % (TY, I))
    CALL = '%s(%s)' % (F, ', '.join(CONV))
    L.append('static s32 thunk_%s(const s32 *A) {' % F)
    if not PARAMS: L.append('  (void)A;')
    if RET == 'void':
      L += ['  %s;' % CALL, '  return 0;']
    else:
      L.append('  return (s32)%s;' % CALL)
    L.append('}')
  L.append('')
  L.append('const PortVmNative port_vm_natives[] = {')
  for F, RET, PARAMS, P in ROWS:
    L.append('  {(const void *)%s, thunk_%s, %d},' % (F, F, len(PARAMS)))
  L.append('};')
  L += ['',
        'u32 port_vm_find(const void *FN) {',
        '  u32 I;',
        '  for (I = 0; I < sizeof(port_vm_natives) / sizeof(port_vm_natives[0]); I++) {',
        '    if (port_vm_natives[I].fn == FN) return I + 1;',
        '  }',
        '  return 0;',
        '}',
        '#endif',
        '']
  TEXT = '\n'.join(L)
  OLD = open(OUT).read() if os.path.exists(OUT) else None
  if CHECK:
    print('%s %s (%d builtins, %d registrations)' % ('ok' if OLD == TEXT else 'stale', OUT, len(ROWS), len(REGS)))
    sys.exit(0 if OLD == TEXT else 1)
  if OLD != TEXT:
    open(OUT, 'w').write(TEXT)
  print('wrote %s (%d builtins, %d registrations)' % (OUT, len(ROWS), len(REGS)))

if __name__ == '__main__':
  main()
