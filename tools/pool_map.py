#!/usr/bin/env python3
# maps a matched function's anonymous .sdata2 pool objects to their native labels and owners, and prints a
# literal_bias_import manifest for config/GFEP01/symbol_aliases/<fn>.json
# usage: tools/pool_map.py <fn_name> <file.c>
#   the source must already match (tools/try_func.py), so each pool load sits at the native load's offset
import sys, os, re, glob, json, shlex, subprocess, tempfile, shutil, atexit
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'libsync'))
from elfdol import Elf

NAME, SRC = sys.argv[1], sys.argv[2]
CFLAGS = ('-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -RTTI off '
          '-str reuse -maxerrors 1 -nosyspath -i include -fp_contract on -O4,p -inline auto')
SIGNED, UNSIGNED = bytes.fromhex('4330000080000000'), bytes.fromhex('4330000000000000')

ORIG = None
for P in glob.glob('build/GFEP01/asm/**/*.s', recursive=True):
  M = re.search(r'^\.fn ' + re.escape(NAME) + r',.*?^\.endfn ' + re.escape(NAME) + r'$', open(P).read(), re.M | re.S)
  if M:
    ORIG = M.group(0); break
if ORIG is None: sys.exit('function not found in build/GFEP01/asm: ' + NAME)
ADDR = int(re.search(r'/\* ([0-9A-F]{8}) ', ORIG).group(1), 16)
NATIVE = {}
for L in ORIG.split('\n'):
  M = re.match(r'^/\* ([0-9A-F]{8}) .*?(lbl_[0-9A-F]{8})@sda21', L)
  if M: NATIVE[int(M.group(1), 16) - ADDR] = M.group(2)

TMP = tempfile.mkdtemp(prefix='poolmap_')
atexit.register(shutil.rmtree, TMP, True)
O = os.path.join(TMP, 'f.o')
R = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe'] + shlex.split(CFLAGS) + ['-c', SRC, '-o', O], capture_output=True, text=True)
if R.returncode: sys.exit('compile error')
E = Elf(O)
TI = [I for I in E.sec_index('.text') if any(F['name'] == NAME for F in E.funcs(I))][0]
FUNC = [F for F in E.funcs(TI) if F['name'] == NAME][0]
SD = E.sec_index('.sdata2')
if not SD: sys.exit('no .sdata2 pool')
SD = SD[0]
POOL = E.sec_bytes(SD)

# anonymous pool object -> set of native labels at its load sites
SEEN = {}
for OFF, KIND, SYM, ADD in E.rels.get(TI, []):
  S = E.syms[SYM]
  if S['shndx'] != SD or not S['name'].startswith('@'): continue
  LBL = NATIVE.get(OFF - FUNC['value'])
  SEEN.setdefault(SYM, set()).add(LBL)
ROWS = []
for SYM, LBLS in sorted(SEEN.items(), key=lambda P: E.syms[P[0]]['value']):
  S = E.syms[SYM]
  if len(LBLS) != 1 or None in LBLS: sys.exit('%s maps to %s' % (S['name'], sorted(map(str, LBLS))))
  ROWS.append((S['value'], S['size'], POOL[S['value']:S['value'] + S['size']], LBLS.pop()))

# owner: the linked object that defines each native label, either a top-level dtk auto object or a compiled unit
# only objects the current build.ninja links count, so stale auto objects from older splits are ignored
LINKED = set(re.findall(r'build/GFEP01/(?:obj/auto_[^\s$:|]+\.o|src/[^\s$:|]+\.o)', open('build.ninja').read()))
def owner(LBL):
  HITS = []
  for P in sorted(LINKED):
    try: OBJ = Elf(P)
    except Exception: continue
    if any(S['name'] == LBL and S['shndx'] not in (0,) and S['bind'] == 1 for S in OBJ.syms): HITS.append(P)
  if len(HITS) != 1: sys.exit('%s owners: %s' % (LBL, HITS))
  return HITS[0]

LITS, LPROV, BIAS, BPROV = [], [], [], []
for VALUE, SIZE, DATA, LBL in ROWS:
  PROV = owner(LBL)
  print('  0x%02x %d %s %s %s' % (VALUE, SIZE, DATA.hex(), LBL, PROV), file=sys.stderr)
  if SIZE == 8 and DATA in (SIGNED, UNSIGNED):
    BIAS.append(LBL); BPROV.append(PROV)
  elif SIZE == 4:
    LITS.append(LBL); LPROV.append(PROV)
  else: sys.exit('unsupported pool object at 0x%x' % VALUE)
# biases alone from one compiled unit use the older bias_import / bias_pair_import profiles
def sdata2_size(P):
  OBJ = Elf(P)
  SD = OBJ.sec_index('.sdata2')
  return len(OBJ.sec_bytes(SD[0])) if SD else -1
# the older profiles need a provider holding exactly those biases, otherwise use the reference form
if not LITS and len(set(BPROV)) == 1 and BPROV[0].startswith('build/GFEP01/src/') and sdata2_size(BPROV[0]) == 8 * len(BIAS):
  if len(BIAS) == 1: print(json.dumps({'bias_import': {'name': BIAS[0], 'provider': BPROV[0]}}, indent=2))
  else: print(json.dumps({'bias_pair_import': {'names': BIAS, 'provider': BPROV[0]}}, indent=2))
  sys.exit(0)
OUT = {'literal_bias_import': {}}
OUT['literal_bias_import'].update({'literals': LITS, 'literal_providers': sorted(set(LPROV))})
OUT['literal_bias_import'].update({'biases': BIAS, 'bias_providers': sorted(set(BPROV))})
print(json.dumps(OUT, indent=2))
