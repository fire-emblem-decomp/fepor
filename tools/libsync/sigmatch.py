# match functions from compiled .o files against a dol using relocation-masked bytes
# usage: sigmatch.py <main.dol> <symbols.txt> <objdir> <out.json>
import sys, os, struct, json, re, collections

DOL_PATH, SYMS_PATH, OBJDIR, OUT_PATH = sys.argv[1:5]

# --- dol loading ---
DOL = open(DOL_PATH, 'rb').read()
OFFS = struct.unpack('>18I', DOL[0:72]); ADDRS = struct.unpack('>18I', DOL[72:144]); SIZES = struct.unpack('>18I', DOL[144:216])
def READ(ADDR, N):
  for i in range(18):
    if SIZES[i] and ADDRS[i] <= ADDR and ADDR + N <= ADDRS[i] + SIZES[i]:
      O = OFFS[i] + ADDR - ADDRS[i]
      return DOL[O:O + N]
  return None

# --- target functions from symbols.txt ---
TARGETS = collections.defaultdict(list)
RE_SYM = re.compile(r'^(\S+) = \.text:0x([0-9A-Fa-f]+); // type:function size:0x([0-9A-Fa-f]+)')
for L in open(SYMS_PATH):
  M = RE_SYM.match(L)
  if M:
    TARGETS[int(M.group(3), 16)].append((int(M.group(2), 16), M.group(1)))

# --- minimal elf32 big-endian reader ---
def ELF(PATH):
  D = open(PATH, 'rb').read()
  SHOFF = struct.unpack('>I', D[0x20:0x24])[0]
  SHNUM, SHSTRNDX = struct.unpack('>HH', D[0x30:0x34])
  SECS = []
  for i in range(SHNUM):
    NAME, TYPE, FLAGS, ADDR, OFF, SIZE, LINK, INFO, ALIGN, ENTSIZE = struct.unpack('>10I', D[SHOFF + i * 40:SHOFF + i * 40 + 40])
    SECS.append(dict(name=NAME, type=TYPE, off=OFF, size=SIZE, link=LINK, info=INFO))
  SHSTR = SECS[SHSTRNDX]
  def STR(TAB, O):
    S = TAB['off'] + O
    return D[S:D.index(b'\0', S)].decode('latin1')
  for S in SECS: S['name'] = STR(SHSTR, S['name'])
  SYMS = []
  for S in SECS:
    if S['type'] == 2:
      STRTAB = SECS[S['link']]
      for j in range(S['size'] // 16):
        NM, VAL, SZ, INFO, OTHER, SHNDX = struct.unpack('>IIIBBH', D[S['off'] + j * 16:S['off'] + j * 16 + 16])
        SYMS.append(dict(name=STR(STRTAB, NM), value=VAL, size=SZ, type=INFO & 0xf, bind=INFO >> 4, shndx=SHNDX))
  RELS = collections.defaultdict(list)
  for S in SECS:
    if S['type'] == 4:
      for j in range(S['size'] // 12):
        OFF, INFO, ADD = struct.unpack('>IIi', D[S['off'] + j * 12:S['off'] + j * 12 + 12])
        RELS[S['info']].append((OFF, INFO & 0xff, INFO >> 8))
  return D, SECS, SYMS, RELS

MASKS = {1: 0xFFFFFFFF, 4: 0x0000FFFF, 5: 0x0000FFFF, 6: 0x0000FFFF, 10: 0x03FFFFFC, 11: 0x0000FFFC, 109: 0x001FFFFF}

RESULTS = []
for DIRPATH, _, FILES in os.walk(OBJDIR):
  for F in FILES:
    if not F.endswith('.o'): continue
    PATH = os.path.join(DIRPATH, F)
    D, SECS, SYMS, RELS = ELF(PATH)
    for SYM in SYMS:
      if SYM['type'] != 2 or SYM['size'] < 8 or SYM['shndx'] >= len(SECS): continue
      SEC = SECS[SYM['shndx']]
      if not SEC['name'].startswith('.text') and SEC['name'] != '.init': continue
      CODE = bytearray(D[SEC['off'] + SYM['value']:SEC['off'] + SYM['value'] + SYM['size']])
      MASK = bytearray(b'\xff' * len(CODE))
      for OFF, TYPE, _ in RELS.get(SYM['shndx'], []):
        if SYM['value'] <= OFF < SYM['value'] + SYM['size']:
          W = (OFF - SYM['value']) & ~3
          M = MASKS.get(TYPE, 0xFFFFFFFF)
          for k in range(4):
            MASK[W + k] &= ~((M >> (24 - 8 * k)) & 0xff) & 0xff
      HITS = []
      for ADDR, NAME in TARGETS.get(SYM['size'], []):
        T = READ(ADDR, SYM['size'])
        if T and all((T[i] & MASK[i]) == (CODE[i] & MASK[i]) for i in range(len(CODE))):
          HITS.append((ADDR, NAME))
      if HITS:
        RESULTS.append(dict(obj=os.path.relpath(PATH, OBJDIR), func=SYM['name'], bind=SYM['bind'], size=SYM['size'], hits=[[hex(A), N] for A, N in HITS]))

json.dump(RESULTS, open(OUT_PATH, 'w'), indent=1)
UNIQUE = [R for R in RESULTS if len(R['hits']) == 1]
print('functions matched:', len(RESULTS), 'unique:', len(UNIQUE), 'bytes:', sum(R['size'] for R in UNIQUE))
