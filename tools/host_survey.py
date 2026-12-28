#!/usr/bin/env python3
# port readiness survey: syntax-checks every src/game unit with the host gcc and groups the diagnostics by kind.
# files that switch to c++ with #pragma cplusplus on are checked whole as c++ (gcc has no per-region language switch).
# --cxx checks every file as c++, the likely shape of a port build since 267 units already mix both languages
# --aurora DIR checks against aurora's sdk headers and the host libc instead of msl and libs/dolphin, as the port build does
# usage: tools/host_survey.py [--bits 32|64] [--cxx] [--aurora DIR] [--jobs N] [--out DIR] [FILE.c ...]   (default 32 bits, out build/host_survey/)
import os, re, json, glob, argparse, subprocess, collections
from concurrent.futures import ThreadPoolExecutor
from unit_paths import game_sources

INC = ['include', 'build/GFEP01/include', 'src',
  'libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include',
  'libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Math/Include',
  'libs/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include',
  'libs/PowerPC_EABI_Support/MSL/MSL_C++/MSL_Common/Include',
  'libs/PowerPC_EABI_Support/Runtime/Inc', 'libs/dolphin/include', 'libs/dolphin/include/dolphin']
DEFS = ['BUILD_VERSION=0', 'VERSION_GFEP01', 'VERSION=1', 'NDEBUG=1']
AURORA_DEFS = ['PORT_AURORA', 'TARGET_PC=1', 'AURORA']
# warnings that matter for a port even when gcc only warns
WARN = ['-Wint-to-pointer-cast', '-Wpointer-to-int-cast', '-Wreturn-type', '-Wimplicit-function-declaration',
  '-Wint-conversion', '-Wincompatible-pointer-types', '-Wbuiltin-declaration-mismatch']
DIAG = re.compile(r'^([^:\n]+):(\d+):(\d+): (?:fatal )?(error|warning): (.*?)(?: \[(-W[^\]]+|-fpermissive)\])?$', re.M)
VOID_TO_TYPE = re.compile(r"invalid conversion from ‘void\*’ to ‘(?!(?:const )?void\*)[^’]*\*’")
CONST_DROPPED = re.compile(r"invalid conversion from ‘const (\w+)\*’ to ‘(\w+)\*’")

def kind(MSG):
  # strip names so messages group by kind
  K = re.sub(r"[‘'][^’']*[’']", 'X', MSG)
  K = re.sub(r'\b0x[0-9A-Fa-f]+\b|\b\d+\b', 'N', K)
  return K[:120]

def check(F, BITS, CXX=False, AURORA=''):
  CPP = CXX or bool(re.search(r'#\s*pragma\s+cplusplus\s+on', open(F, errors='replace').read()))
  if AURORA:
    # the port build's view: aurora's dolphin headers, the host libc and c++17
    CC = ['g++', '-x', 'c++', '-std=gnu++17', '-fpermissive'] if CPP else ['gcc', '-x', 'c', '-std=gnu11']
    OPTS = ['-I' + I for I in [AURORA + '/include', 'include', 'src', AURORA + '/include/dolphin']] + ['-D' + D for D in DEFS + AURORA_DEFS]
  else:
    CC = ['g++', '-x', 'c++', '-std=gnu++98', '-fpermissive'] if CPP else ['gcc', '-x', 'c', '-std=gnu99']
    OPTS = ['-nostdinc'] + ['-I' + I for I in INC] + ['-D' + D for D in DEFS]
  CMD = CC + ['-m%d' % BITS, '-fsyntax-only', '-fmax-errors=0', '-Wno-unknown-pragmas'] + WARN + OPTS + [F]
  # the rules below look for gcc's quotes, which a C locale turns into plain ones
  R = subprocess.run(CMD, capture_output=True, text=True, encoding='utf-8', env={**os.environ, 'LC_ALL': 'C.UTF-8'})
  OUT = []
  for M in DIAG.finditer(R.stderr):
    SEV = M.group(4)
    # msvc has no -fpermissive for these two, so a unit that the port builds as c++ fails there
    CONST = CONST_DROPPED.match(M.group(5))
    if not CXX and (VOID_TO_TYPE.match(M.group(5)) or CONST and CONST[1] == CONST[2] and CONST[1] not in ('void', 'char')): SEV = 'error'
    OUT.append({'file': M.group(1), 'line': int(M.group(2)), 'sev': SEV, 'msg': M.group(5), 'flag': M.group(6) or ''})
  FAILED = R.returncode or int(any(D['sev'] == 'error' for D in OUT))
  return {'src': F, 'cpp': CPP, 'rc': FAILED, 'diags': OUT}

def main():
  A = argparse.ArgumentParser()
  A.add_argument('--bits', type=int, default=0)
  A.add_argument('--cxx', action='store_true')
  A.add_argument('--aurora', default='', help='aurora checkout, e.g. ref/ext/portres/aurora')
  A.add_argument('--jobs', type=int, default=os.process_cpu_count())
  A.add_argument('--out', default='build/host_survey')
  A.add_argument('files', nargs='*')
  O = A.parse_args()
  # the aurora view needs the host libc headers, which are 64-bit only here
  O.bits = O.bits or (64 if O.aurora else 32)
  FILES = O.files or game_sources()
  os.makedirs(O.out, exist_ok=True)
  with ThreadPoolExecutor(O.jobs) as P:
    RES = list(P.map(lambda F: check(F, O.bits, O.cxx, O.aurora), FILES))
  json.dump(RES, open('%s/m%d%s%s.json' % (O.out, O.bits, '_cxx' if O.cxx else '', '_aurora' if O.aurora else ''), 'w'), indent=1)
  BAD = [R for R in RES if R['rc'] != 0]
  ERRK = collections.Counter(); WARNK = collections.Counter(); HDR = collections.Counter()
  for R in RES:
    for D in R['diags']:
      (ERRK if D['sev'] == 'error' else WARNK)[(D['flag'], kind(D['msg']))] += 1
      if D['sev'] == 'error' and not D['file'].startswith('src/'): HDR[D['file']] += 1
  L = [('c++ ' if O.cxx else '') + ('aurora ' if O.aurora else '') + 'm%d: %d units, %d fail (%d c, %d c++), %d errors, %d warnings' % (O.bits, len(RES), len(BAD),
    sum(1 for R in BAD if not R['cpp']), sum(1 for R in BAD if R['cpp']), sum(ERRK.values()), sum(WARNK.values())), '', 'errors by kind:']
  L += ['%6d  %s %s' % (N, F, K) for (F, K), N in ERRK.most_common(60)]
  L += ['', 'warnings by kind:'] + ['%6d  %s %s' % (N, F, K) for (F, K), N in WARNK.most_common(40)]
  L += ['', 'errors in headers:'] + ['%6d  %s' % (N, H) for H, N in HDR.most_common(30)]
  open('%s/m%d%s%s.txt' % (O.out, O.bits, '_cxx' if O.cxx else '', '_aurora' if O.aurora else ''), 'w').write('\n'.join(L) + '\n')
  print('\n'.join(L[:1]))

if __name__ == '__main__':
  main()
