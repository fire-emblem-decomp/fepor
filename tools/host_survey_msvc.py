#!/usr/bin/env python3
# msvc version of tools/host_survey.py: syntax-checks every src/game unit with cl /Zs on windows through tools/win_msvc.sh.
# the current working tree (not HEAD) is copied to <windows user>\fepor-port\survey first. units with #pragma cplusplus on
# go through /TP, the rest /TC. /X drops the msvc crt headers so fepor's msl headers stand in, as -nostdinc does for gcc
# usage: tools/host_survey_msvc.py [--arch x64|x86] [--jobs N] [--out DIR] [--gcc GCC.json] [--fi HEADER] [--no-sync] [FILE.c ...]
#   default arch x64, out build/host_survey/ (msvc_<arch>.txt, .json and .log)
import os, re, json, glob, argparse, subprocess, collections, time
from concurrent.futures import ThreadPoolExecutor
from unit_paths import game_sources

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
# FEPOR_WIN_USER names the windows user when it differs from the linux one
WIN = '/mnt/c/Users/%s/fepor-port' % (os.environ.get('FEPOR_WIN_USER') or os.environ.get('USER', 'user'))
SRC = WIN + '/survey'
INC = ['include', 'src',
  'libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include',
  'libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Math/Include',
  'libs/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include',
  'libs/PowerPC_EABI_Support/MSL/MSL_C++/MSL_Common/Include',
  'libs/PowerPC_EABI_Support/Runtime/Inc', 'libs/dolphin/include', 'libs/dolphin/include/dolphin']
DEFS = ['BUILD_VERSION=0', 'VERSION_GFEP01', 'VERSION=1', 'NDEBUG=1']
# c4068 is unknown pragma, the mwcc pragmas would bury everything else
BASE = ['/nologo', '/Zs', '/X', '/W3', '/wd4068', '/diagnostics:column']
DIAG = re.compile(r'^(.+?)\((\d+)(?:,(\d+))?\)\s*: (fatal error|error|warning) (C\d+): (.*)$', re.M)
UNIT = re.compile(r'^@@UNIT (\S+)\s*$')
RC = re.compile(r'^@@RC (-?\d+)\s*$')

def kind(MSG):
  # strip names so messages group by kind
  K = re.sub(r"'[^']*'", 'X', MSG)
  K = re.sub(r'"[^"]*"', 'X', K)
  K = re.sub(r'\b0x[0-9A-Fa-f]+\b|\b\d+\b', 'N', K)
  return K[:120]

def sync_tree():
  # the working tree as it is now, so uncommitted edits are surveyed
  for D in ('include', 'libs', 'src'):
    R = subprocess.run(['rsync', '-rt', '--delete', '--no-perms', '--omit-dir-times', ROOT + '/' + D + '/', SRC + '/' + D + '/'],
      capture_output=True, text=True)
    if R.returncode != 0:
      raise SystemExit('rsync %s failed: %s' % (D, R.stderr.strip()))

def is_cpp(F):
  return bool(re.search(r'#\s*pragma\s+cplusplus\s+on', open(F, errors='replace').read()))

def run_chunk(K, FILES, ARCH, FI, OUTDIR):
  OPTS = BASE + ['/I' + I.replace('/', '\\') for I in INC] + ['/D' + D for D in DEFS]
  if FI:
    OPTS += ['/FI' + FI]
  BAT = ['@echo off']
  for F in FILES:
    LANG = ['/TP', '/std:c++14'] if is_cpp(SRC + '/' + F) else ['/TC', '/std:c11']
    BAT += ['echo @@UNIT ' + F, 'cl ' + ' '.join(OPTS + LANG) + ' ' + F.replace('/', '\\') + ' 2>&1', 'echo @@RC %ERRORLEVEL%']
  NAME = 'chunk_%s_%d.bat' % (ARCH, K)
  open(OUTDIR + '/' + NAME, 'w', newline='\r\n').write('\n'.join(BAT) + '\n')
  R = subprocess.run([HERE + '/win_msvc.sh', '-a', ARCH, '-d', SRC, 'call bat\\' + NAME],
    capture_output=True, text=True, errors='replace')
  return R.stdout + R.stderr

def parse(TEXT, CPPS):
  RES = {}
  CUR = None
  for LINE in TEXT.splitlines():
    LINE = LINE.rstrip('\r')
    M = UNIT.match(LINE)
    if M:
      CUR = {'src': M.group(1), 'cpp': M.group(1) in CPPS, 'rc': None, 'diags': []}
      RES[CUR['src']] = CUR
      continue
    if CUR is None:
      continue
    M = RC.match(LINE)
    if M:
      CUR['rc'] = int(M.group(1))
      continue
    M = DIAG.match(LINE)
    if M:
      SEV = 'error' if 'error' in M.group(4) else 'warning'
      CUR['diags'].append({'file': M.group(1).replace('\\', '/'), 'line': int(M.group(2)), 'col': int(M.group(3) or 0), 'sev': SEV,
        'code': M.group(5), 'msg': M.group(6), 'fatal': M.group(4) == 'fatal error'})
    elif re.search(r': (fatal error|error) [A-Z]+\d+:', LINE):
      # driver errors without a line number (cl D8xxx, missing file)
      CUR['diags'].append({'file': '', 'line': 0, 'sev': 'error', 'code': '', 'msg': LINE.strip().split(': ', 1)[-1], 'fatal': True})
  return RES

def main():
  A = argparse.ArgumentParser()
  A.add_argument('--arch', default='x64')
  A.add_argument('--jobs', type=int, default=12)
  A.add_argument('--out', default=ROOT + '/build/host_survey')
  A.add_argument('--gcc', default='')
  A.add_argument('--fi', default='', help='header to force-include, found through the include paths')
  A.add_argument('--tag', default='', help='output name, default msvc_<arch>')
  A.add_argument('--no-sync', action='store_true', help='reuse the copy already on windows')
  A.add_argument('files', nargs='*')
  O = A.parse_args()
  os.makedirs(SRC, exist_ok=True)
  if not O.no_sync:
    sync_tree()
  TAG = O.tag or 'msvc_' + O.arch
  FILES = [os.path.relpath(os.path.abspath(F), ROOT) for F in O.files] or game_sources(ROOT=ROOT)
  CPPS = {F for F in FILES if is_cpp(SRC + '/' + F)}
  BATDIR = SRC + '/bat'
  os.makedirs(BATDIR, exist_ok=True)
  os.makedirs(O.out, exist_ok=True)
  CHUNKS = [FILES[I::O.jobs] for I in range(O.jobs)]
  T0 = time.time()
  with ThreadPoolExecutor(O.jobs) as P:
    OUTS = list(P.map(lambda KC: run_chunk(KC[0], KC[1], O.arch, O.fi, BATDIR), enumerate(CHUNKS)))
  SECS = time.time() - T0
  open('%s/%s.log' % (O.out, TAG), 'w').write('\n'.join(OUTS))
  RES = {}
  for T in OUTS:
    RES.update(parse(T, CPPS))
  MISSING = [F for F in FILES if F not in RES or RES[F]['rc'] is None]
  RL = [RES[F] for F in FILES if F in RES]
  json.dump(RL, open('%s/%s.json' % (O.out, TAG), 'w'), indent=1)

  BAD = [R for R in RL if R['rc'] != 0]
  ERRK = collections.Counter(); WARNK = collections.Counter(); HDR = collections.Counter(); FIRST = collections.Counter()
  FIRST_EX = {}
  for R in RL:
    ERRS = [D for D in R['diags'] if D['sev'] == 'error']
    for D in R['diags']:
      (ERRK if D['sev'] == 'error' else WARNK)[(D['code'], kind(D['msg']))] += 1
      if D['sev'] == 'error' and not D['file'].startswith('src/'):
        HDR[D['file']] += 1
    if R['rc'] != 0:
      if ERRS:
        D = ERRS[0]
        KEY = (D['code'], kind(D['msg']))
        FIRST_EX.setdefault(KEY, '%s:%d: %s' % (D['file'], D['line'], D['msg'][:100]))
      else:
        KEY = ('', 'nonzero exit, no parsed error')
      FIRST[KEY] += 1
  NERR = sum(ERRK.values())
  L = ['%s: %d units, %d fail (%d c, %d c++), %d errors, %d warnings, %.0f s%s' % (TAG, len(RL), len(BAD),
    sum(1 for R in BAD if not R['cpp']), sum(1 for R in BAD if R['cpp']), NERR, sum(WARNK.values()), SECS,
    ', %d units missing from the output' % len(MISSING) if MISSING else ''), '']
  L += ['failing units by first error:'] + ['%6d  %s %s\n          e.g. %s' % (N, C, K, FIRST_EX.get((C, K), '')) for (C, K), N in FIRST.most_common(40)]
  L += ['', 'errors by kind:'] + ['%6d  %s %s' % (N, C, K) for (C, K), N in ERRK.most_common(60)]
  L += ['', 'warnings by kind:'] + ['%6d  %s %s' % (N, C, K) for (C, K), N in WARNK.most_common(40)]
  L += ['', 'errors in headers:'] + ['%6d  %s' % (N, H) for H, N in HDR.most_common(30)]
  if O.gcc:
    G = {R['src']: R for R in json.load(open(O.gcc))}
    GB = {S for S, R in G.items() if R['rc'] != 0}
    MB = {R['src'] for R in BAD}
    L += ['', 'against gcc (%s): gcc fails %d, msvc fails %d, both %d, msvc only %d, gcc only %d' % (os.path.basename(O.gcc),
      len(GB), len(MB), len(GB & MB), len(MB - GB), len(GB - MB))]
    L += ['  gcc only: ' + ' '.join(sorted(os.path.basename(S) for S in GB - MB))]
  if MISSING:
    L += ['', 'missing: ' + ' '.join(MISSING)]
  open('%s/%s.txt' % (O.out, TAG), 'w').write('\n'.join(L) + '\n')
  print(L[0])

if __name__ == '__main__':
  main()
