# shared helpers: dol reader, minimal elf32 reader, relocation masking and target decoding
import struct, collections, re

SDA_BASE, SDA2_BASE = 0x8037D040, 0x8037EE60
MASKS = {1: 0xFFFFFFFF, 4: 0x0000FFFF, 5: 0x0000FFFF, 6: 0x0000FFFF, 10: 0x03FFFFFC, 11: 0x0000FFFC, 109: 0x001FFFFF}

class Dol:
  def __init__(self, PATH):
    self.D = open(PATH, 'rb').read()
    self.OFFS = struct.unpack('>18I', self.D[0:72])
    self.ADDRS = struct.unpack('>18I', self.D[72:144])
    self.SIZES = struct.unpack('>18I', self.D[144:216])
  def read(self, ADDR, N):
    for i in range(18):
      if self.SIZES[i] and self.ADDRS[i] <= ADDR and ADDR + N <= self.ADDRS[i] + self.SIZES[i]:
        O = self.OFFS[i] + ADDR - self.ADDRS[i]
        return self.D[O:O + N]
    return None
  def word(self, ADDR):
    B = self.read(ADDR, 4)
    return struct.unpack('>I', B)[0] if B else None

def sext16(V):
  return V - 0x10000 if V & 0x8000 else V

class Elf:
  def __init__(self, PATH):
    D = self.D = open(PATH, 'rb').read()
    SHOFF = struct.unpack('>I', D[0x20:0x24])[0]
    SHNUM, SHSTRNDX = struct.unpack('>HH', D[0x30:0x34])
    self.secs = []
    for i in range(SHNUM):
      F = struct.unpack('>10I', D[SHOFF + i * 40:SHOFF + i * 40 + 40])
      self.secs.append(dict(name=F[0], type=F[1], off=F[4], size=F[5], link=F[6], info=F[7], align=F[8]))
    def STR(TAB, O):
      S = TAB['off'] + O
      return D[S:D.index(b'\0', S)].decode('latin1')
    for S in self.secs: S['name'] = STR(self.secs[SHSTRNDX], S['name'])
    self.syms = []
    for S in self.secs:
      if S['type'] == 2:
        for j in range(S['size'] // 16):
          NM, VAL, SZ, INFO, _, SHNDX = struct.unpack('>IIIBBH', D[S['off'] + j * 16:S['off'] + j * 16 + 16])
          self.syms.append(dict(name=STR(self.secs[S['link']], NM), value=VAL, size=SZ, type=INFO & 0xf, bind=INFO >> 4, shndx=SHNDX))
    self.rels = collections.defaultdict(list)
    for S in self.secs:
      if S['type'] == 4:
        for j in range(S['size'] // 12):
          OFF, INFO, ADD = struct.unpack('>IIi', D[S['off'] + j * 12:S['off'] + j * 12 + 12])
          self.rels[S['info']].append((OFF, INFO & 0xff, INFO >> 8, ADD))
  def sec_bytes(self, I):
    S = self.secs[I]
    return self.D[S['off']:S['off'] + S['size']]
  def funcs(self, I):
    return sorted([S for S in self.syms if S['type'] == 2 and S['shndx'] == I and S['size']], key=lambda S: S['value'])
  def sec_index(self, NAME):
    return [i for i, S in enumerate(self.secs) if S['name'] == NAME]

def masked(CODE, RELS, START, SIZE):
  # return (bytes, mask) for a function at START..START+SIZE within a section
  C = bytearray(CODE[START:START + SIZE]); M = bytearray(b'\xff' * SIZE)
  for OFF, TYPE, _, _ in RELS:
    if START <= OFF < START + SIZE:
      W = (OFF - START) & ~3; MK = MASKS.get(TYPE, 0xFFFFFFFF)
      for k in range(4):
        if W + k < SIZE: M[W + k] &= ~((MK >> (24 - 8 * k)) & 0xff) & 0xff
  return C, M

def equal_masked(A, B, M):
  return len(A) == len(B) and all((A[i] & M[i]) == (B[i] & M[i]) for i in range(len(A)))

def decode_targets(DOL, FUNC_ADDR, FUNC_START, RELS, SIZE):
  # yield (symidx, addend, target_addr, type) for relocations in a placed function
  RL = [R for R in RELS if FUNC_START <= R[0] < FUNC_START + SIZE]
  HA = {}
  for OFF, TYPE, SYMI, ADD in RL:
    if TYPE in (6, 5):
      W = DOL.word(FUNC_ADDR + (OFF & ~3) - FUNC_START)
      HA[(SYMI, ADD)] = ((W & 0xffff) << 16, TYPE)
  for OFF, TYPE, SYMI, ADD in RL:
    FA = FUNC_ADDR + (OFF & ~3) - FUNC_START
    W = DOL.word(FA); TGT = None
    if TYPE == 4 and (SYMI, ADD) in HA:
      HIGH, HTYPE = HA[(SYMI, ADD)]
      # @ha pairs with a signed low half, @h with an unsigned one
      TGT = (HIGH + (sext16(W & 0xffff) if HTYPE == 6 else (W & 0xffff))) & 0xffffffff
    elif TYPE == 109:
      RA = (W >> 16) & 0x1f
      BASE = {13: SDA_BASE, 2: SDA2_BASE, 0: 0}.get(RA)
      if BASE is not None: TGT = (BASE + sext16(W & 0xffff)) & 0xffffffff
    elif TYPE == 10:
      LI = W & 0x03FFFFFC
      if LI & 0x02000000: LI -= 0x04000000
      TGT = (FA + LI) & 0xffffffff if not (W & 2) else LI & 0xffffffff
    if TGT is not None:
      yield SYMI, ADD, TGT, TYPE

RE_SYMLINE = re.compile(r'^(\S+) = (\S+):0x([0-9A-Fa-f]+);(.*)$')
def read_symbols(PATH):
  OUT = []
  for L in open(PATH).read().split('\n'):
    M = RE_SYMLINE.match(L)
    OUT.append((L, M))
  return OUT

RE_SPLIT_UNIT = re.compile(r'^(\S[^\n]*):\n((?:\t[^\n]*\n?)*)', re.M)
def read_splits(PATH):
  UNITS = {}
  for UNIT, BODY in RE_SPLIT_UNIT.findall(open(PATH).read()):
    if UNIT == 'Sections': continue
    UNITS[UNIT] = {SEC: (int(S, 16), int(E, 16)) for SEC, S, E in re.findall(r'\t(\S+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', BODY)}
  return UNITS
