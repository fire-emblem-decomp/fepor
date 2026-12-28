# compile dumped library objects with mwcc via wibo, in parallel
import sys, os, json, shlex, subprocess, concurrent.futures as CF
ROOT, LIBS_JSON, OUTDIR, WIBO, COMPILERS = sys.argv[1:6]
FILTER = sys.argv[6].split(',')
LIBS = [L for L in json.load(open(LIBS_JSON)) if any(os.path.join(L['src_dir'], L['name']).startswith(F) for F in FILTER)]
def BUILD(L):
  SRC = os.path.join(L['src_dir'], L['name'])
  if not os.path.exists(os.path.join(ROOT, SRC)):
    # handle dtk-template strip_prefix (e.g. dolphin/)
    SRC = os.path.join(L['src_dir'], L['name'].split('/', 1)[1])
  OUT = os.path.join(OUTDIR, L['src_dir'], os.path.splitext(L['name'])[0] + '.o')
  os.makedirs(os.path.dirname(OUT), exist_ok=True)
  if SRC.endswith('.s'):
    return (SRC, 'skip-asm')
  CMD = [WIBO, os.path.join(COMPILERS, L['mw_version'], 'mwcceppc.exe')] + shlex.split(' '.join(L['cflags'])) + ['-c', SRC, '-o', OUT]
  P = subprocess.run(CMD, cwd=ROOT, capture_output=True, text=True)
  return (SRC, 'ok' if P.returncode == 0 else 'FAIL ' + (P.stdout + P.stderr)[-300:].replace('\n', ' | '))
with CF.ThreadPoolExecutor(16) as EX:
  RES = list(EX.map(BUILD, LIBS))
OK = sum(1 for R in RES if R[1] == 'ok')
print('compiled', OK, 'of', len(RES))
for R in RES:
  if R[1] != 'ok': print(R[0], R[1][:200])
