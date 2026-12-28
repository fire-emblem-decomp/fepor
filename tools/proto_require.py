#!/usr/bin/env python3
# compile every unit with #pragma require_prototypes on and list calls to functions that have no prototype
# (an implicit declaration). writes nothing into the build tree except build/proto_require/
# usage: tools/proto_require.py [--jobs N]
import os, re, sys, shutil, subprocess
from concurrent.futures import ThreadPoolExecutor
from unit_paths import game_sources

JOBS = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else 12
OUT = 'build/proto_require'
SRCS = game_sources()

def one(I_S):
  I, S = I_S
  CMD = subprocess.run(['ninja', '-t', 'commands', 'build/GFEP01/' + S[:-2] + '.o'], capture_output=True, text=True).stdout
  CMD = CMD.strip().splitlines()[-1].split(' && ')[0].replace(' -MMD', '').replace('-maxerrors 1', '-maxerrors 100')
  D = '%s/%d' % (OUT, I); os.makedirs(D, exist_ok=True)
  R = subprocess.run(re.sub(r'-o \S+', '-o ' + D, CMD) + ' -pragma "require_prototypes on"', shell=True, capture_output=True, text=True)
  T = R.stdout + R.stderr
  CALLS = re.findall(r'#\s+\d+:\s*([^\n]*)\n#\s+Error:[^\n]*\n#\s+function has no prototype', T)
  return S, R.returncode, CALLS

def main():
  shutil.rmtree(OUT, ignore_errors=True)
  BAD = []
  with ThreadPoolExecutor(JOBS) as EX:
    for S, RC, CALLS in EX.map(one, enumerate(SRCS)):
      if RC or CALLS: BAD.append((S, RC, CALLS))
  for S, RC, CALLS in BAD:
    print(S, *(CALLS or ['compile error with the pragma (rc %d)' % RC]), sep='\n  ')
  print('units', len(SRCS), 'with calls lacking a prototype', len(BAD))
  return 1 if BAD else 0

if __name__ == '__main__':
  sys.exit(main())
