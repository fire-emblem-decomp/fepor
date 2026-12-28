# string_pool_import: binds a consumer's #pragma pool_strings pool to its native owner. the consumer's
# @stringBase0 is one local object that fills a data section, and every use is an ADDR16_HA/LO pair against it
# with the string offset added by a separate addi. when the pool bytes equal the native bytes that start at the
# named symbol, taken from one provider section or from a chain of providers whose splits prove they are
# contiguous, the pairs move to a new undefined reference with the native name.
# the consumer pool and its pad helper (which only exists to lay the strings out) lose every reference, so the
# linker strips both and the provider definition serves the loads.
#
# rodata_object_import does the same for static const arrays: each consumer object must equal a native object
# in a provider at its native address and its address pairs move to a reference with the native name
#
# a manifest with a "steps" list runs several profiles on one object: string_pool_import and then
# rodata_object_import (both optional) and always literal_bias_import last. the later steps learn which pool
# sections were retired and the pad helper name from the earlier ones
import re
import struct
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
NAME_RE = r'lbl_[0-9A-F]{8}'
STEP_KEYS = ('string_pool_import', 'rodata_object_import', 'literal_bias_import')
RODATA_KEYS = {'names', 'provider'}
POOL_KEYS = {'pool', 'name', 'providers', 'pad'}
PROVIDER_KEYS = {'path', 'section'}


def path_ok(VALUE):
  return isinstance(VALUE, str) and VALUE and VALUE.strip() == VALUE and not any(ord(C) < 32 for C in VALUE)


def pool_profile(STEP):
  if not isinstance(STEP, dict) or set(STEP) != {'string_pool_import'}:
    raise ValueError('expected one string_pool_import profile')
  P = STEP['string_pool_import']
  if not isinstance(P, dict) or set(P) != POOL_KEYS:
    raise ValueError('string pool import requires pool, name, section, provider and pad')
  if P['pool'] != '@stringBase0' or not isinstance(P['name'], str) or not re.fullmatch(NAME_RE, P['name']):
    raise ValueError('string pool import needs the @stringBase0 pool and a native lbl_ name')
  if not isinstance(P['providers'], list) or not P['providers']:
    raise ValueError('string pool import needs a provider chain')
  for LINK in P['providers']:
    if not isinstance(LINK, dict) or set(LINK) != PROVIDER_KEYS or LINK['section'] not in ('.rodata', '.data') or not path_ok(LINK['path']):
      raise ValueError('string pool providers need a path and a .rodata/.data section')
  if len({L['path'] for L in P['providers']}) != len(P['providers']):
    raise ValueError('string pool providers must be distinct')
  # a null pad means the consumer's pool already starts at the native name (r330)
  if P['pad'] is not None and (not isinstance(P['pad'], str) or not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', P['pad'])):
    raise ValueError('string pool import needs the pad helper name or null')
  return P


def rodata_profile(STEP):
  if not isinstance(STEP, dict) or set(STEP) != {'rodata_object_import'}:
    raise ValueError('expected one rodata_object_import profile')
  P = STEP['rodata_object_import']
  if not isinstance(P, dict) or set(P) != RODATA_KEYS or not path_ok(P['provider']):
    raise ValueError('rodata object import requires names and a provider path')
  if not isinstance(P['names'], list) or not P['names'] or not all(isinstance(N, str) and re.fullmatch(NAME_RE, N) for N in P['names']) or len(set(P['names'])) != len(P['names']):
    raise ValueError('rodata object import needs distinct native lbl_ names')
  return P


def steps(MANIFEST):
  if not isinstance(MANIFEST, dict) or set(MANIFEST) != {'steps'}:
    raise ValueError('expected one steps profile')
  LIST = MANIFEST['steps']
  if not isinstance(LIST, list) or not 1 <= len(LIST) <= 3 or not all(isinstance(S, dict) and len(S) == 1 for S in LIST):
    raise ValueError('steps must be pool steps then an optional literal step')
  KEYS = [next(iter(S)) for S in LIST]
  # a consumer without an sdata2 pool has no literal step
  POOLS = KEYS[:-1] if KEYS[-1] == 'literal_bias_import' else KEYS
  if not POOLS or POOLS != [K for K in STEP_KEYS[:2] if K in POOLS] or len(set(KEYS)) != len(KEYS):
    raise ValueError('steps must be string_pool_import, rodata_object_import, then an optional literal_bias_import')
  for STEP in pool_steps(LIST):
    (pool_profile if 'string_pool_import' in STEP else rodata_profile)(STEP)
  return LIST


def pool_steps(LIST):
  return LIST[:-1] if 'literal_bias_import' in LIST[-1] else LIST


def providers(MANIFEST):
  try:
    from .literal_import import providers as literal_providers
  except ImportError:
    from literal_import import providers as literal_providers
  LIST = steps(MANIFEST)
  FOUND = []
  for STEP in pool_steps(LIST):
    if 'string_pool_import' in STEP:
      FOUND.extend(Path(L['path']) for L in STEP['string_pool_import']['providers'])
    else:
      FOUND.append(Path(STEP['rodata_object_import']['provider']))
  if 'literal_bias_import' in LIST[-1]:
    FOUND += literal_providers(LIST[-1])
  return list(dict.fromkeys(FOUND))


def split_note_start(ELF, HEADERS, SI):
  # same provenance proof as asm_zero_notes, without its eight-byte base alignment (string areas are byte aligned)
  NOTES = ELF.sec_index('.note.split')
  if len(NOTES) != 1 or HEADERS[NOTES[0]][1:4] != [0xCA2A82C2, 0, 0] or HEADERS[NOTES[0]][6:] != [0, 0, 4, 0]:
    raise ValueError('string pool provider needs one original dtk split note')
  DATA = ELF.sec_bytes(NOTES[0])
  POSITION, VALUES = 0, {}
  while POSITION < len(DATA):
    if POSITION % 4 or POSITION + 20 > len(DATA):
      raise ValueError('split note is truncated')
    NAME_SIZE, DESC_SIZE, TAG = struct.unpack_from('>III', DATA, POSITION)
    POSITION += 12
    if NAME_SIZE != 6 or DATA[POSITION:POSITION + 8] != b'Split\0\0\0' or TAG in VALUES:
      raise ValueError('split note identity or multiplicity differs')
    POSITION += 8
    END = POSITION + DESC_SIZE
    PADDED = (END + 3) & ~3
    if PADDED > len(DATA) or DATA[END:PADDED] != bytes(PADDED - END):
      raise ValueError('split note extent or padding differs')
    VALUES[TAG] = DATA[POSITION:END]
    POSITION = PADDED
  if set(VALUES) != {0x47454E52, 0x4D4F444E, 0x4D4F4449, 0x56495254}:
    raise ValueError('split note fields differ')
  if not re.fullmatch(rb'decomp-toolkit [0-9]+\.[0-9]+\.[0-9]+', VALUES[0x47454E52]) or VALUES[0x4D4F444E] != b'main' or VALUES[0x4D4F4449] != bytes(4):
    raise ValueError('string pool provider needs an original main-module dtk object')
  if len(VALUES[0x56495254]) != 4 * len(ELF.syms):
    raise ValueError('split note virtual-address census differs')
  ADDRESSES = struct.unpack('>%dI' % len(ELF.syms), VALUES[0x56495254])
  BASE = ADDRESSES[2]
  if ADDRESSES[:2] != (0, 0) or not BASE or ELF.syms[2]['type'] != 3 or ELF.syms[2]['shndx'] != SI:
    raise ValueError('split note section address differs')
  for INDEX, SYMBOL in enumerate(ELF.syms[2:], 2):
    # undefined relocation targets of pointer tables in the section are recorded at zero (r330)
    if SYMBOL['shndx'] == 0 and SYMBOL['value'] == 0 and ADDRESSES[INDEX] == 0 and SYMBOL['bind'] == 1:
      continue
    if SYMBOL['shndx'] != SI or ADDRESSES[INDEX] != BASE + SYMBOL['value']:
      raise ValueError('split note symbol address differs')
  return BASE


def segment_start(PROVIDER, SECTION, SI, HEADERS, ELF):
  # a compiled provider proves its range through its splits entry, an original dtk object through its split note
  SIZE = len(ELF.sec_bytes(SI))
  if ELF.sec_index('.note.split'):
    return split_note_start(ELF, HEADERS, SI)
  PARTS = Path(PROVIDER).resolve().relative_to((REPO / 'build/GFEP01/src').resolve()).with_suffix('.c')
  KEY = PARTS.as_posix() + ':'
  FOUND = []
  INSIDE = False
  for LINE in (REPO / 'config/GFEP01/splits.txt').read_text().split('\n'):
    if LINE and not LINE[0].isspace():
      INSIDE = LINE == KEY
    elif INSIDE:
      M = re.fullmatch(r'\t(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', LINE)
      if M and M.group(1) == SECTION:
        FOUND.append((int(M.group(2), 16), int(M.group(3), 16)))
  if len(FOUND) != 1:
    raise ValueError('provider split needs exactly one %s range' % SECTION)
  # the split may end at the next 8-aligned object, after up to 7 bytes of link padding (r332)
  GAP = FOUND[0][1] - FOUND[0][0] - SIZE
  if GAP < 0 or GAP >= 8 or (GAP and FOUND[0][1] % 8):
    raise ValueError('provider section does not fill its split range')
  return FOUND[0][0]


def native_chain(P):
  # native bytes from the named symbol onward across the contiguous providers
  from mwcc_aliases import read_object
  NAME = P['name']
  CHAIN = bytearray()
  USED = []
  RELOCS = set()
  NEXT = None
  for K, LINK in enumerate(P['providers']):
    O, OH, OST, OCI, OSTR = read_object(LINK['path'])
    SI = O.sec_index(LINK['section'])
    if len(SI) != 1 or OH[SI[0]][1] != 1:
      raise ValueError('string pool provider needs one %s' % LINK['section'])
    SI = SI[0]
    START = segment_start(LINK['path'], LINK['section'], SI, OH, O)
    BYTES = O.sec_bytes(SI)
    OFFSET = 0
    if K == 0:
      OWNERS = [S for S in O.syms if S['name'] == NAME and S['shndx'] != 0]
      if len(OWNERS) != 1 or OWNERS[0]['bind'] != 1 or OWNERS[0]['shndx'] != SI or OWNERS[0]['type'] not in (1, 3):
        raise ValueError('string pool provider needs one strong %s in its section' % NAME)
      OFFSET = OWNERS[0]['value']
      if START + OFFSET != int(NAME[4:], 16) or OFFSET > len(BYTES):
        raise ValueError('string pool provider does not place %s at its native address' % NAME)
    elif START != NEXT or any(S['name'] == NAME and S['shndx'] != 0 for S in O.syms):
      raise ValueError('string pool providers must be contiguous')
    NEXT = START + len(BYTES)
    USED.append(len(CHAIN))
    # relocated words (pointer tables sharing the section) are recorded in chain offsets, the pool must avoid them
    for ROFF, KIND, SYM, ADD in O.rels.get(SI, []):
      if ROFF + 4 > OFFSET:
        RELOCS.add(len(CHAIN) + max(ROFF - OFFSET, 0))
    CHAIN.extend(BYTES[OFFSET:])
  return bytes(CHAIN), USED, RELOCS


def transform(INPUT, OUTPUT, STEP):
  from mwcc_aliases import read_object, write_sections
  P = pool_profile(STEP)
  NAME, POOL = P['name'], P['pool']
  if any(Path(L['path']).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()) for L in P['providers']):
    raise ValueError('string pool provider cannot be the consumer')
  E, H, ST, CI, STR = read_object(INPUT)
  TI = E.sec_index('.text')
  if len(TI) != 1:
    raise ValueError('string pool consumer needs one text section')
  TI = TI[0]
  COMMENT, RAW = E.sec_bytes(CI), E.sec_bytes(ST)
  FIRST = H[ST][7]
  if not all(S['bind'] == 0 for S in E.syms[:FIRST]) or not all(S['bind'] in (1, 2) for S in E.syms[FIRST:]):
    raise ValueError('string pool consumer symbol order differs')
  if any(S['name'] == NAME for S in E.syms):
    raise ValueError('string pool name already exists in consumer')
  POOLS = [(I, S) for I, S in enumerate(E.syms) if S['name'] == POOL]
  if len(POOLS) != 1:
    raise ValueError('string pool consumer needs one %s' % POOL)
  PI, PS = POOLS[0]
  DI = PS['shndx']
  if not 0 < DI < len(E.secs) or E.secs[DI]['name'] != '.data' or H[DI][1] != 1 or H[DI][2] != 3:
    raise ValueError('string pool must sit in a writable data section')
  DATA = E.sec_bytes(DI)
  if PS['bind'] != 0 or PS['type'] != 1 or PS['value'] != 0 or PS['size'] != len(DATA) or not DATA or E.rels.get(DI):
    raise ValueError('string pool must be one local object filling its relocation-free section')
  if COMMENT[44 + 8 * PI:52 + 8 * PI] != struct.pack('>II', 4, 0):
    raise ValueError('string pool object metadata differs')
  MEMBERS = [I for I, S in enumerate(E.syms) if S['shndx'] == DI]
  if len(MEMBERS) != 2 or not any(E.syms[I]['type'] == 3 for I in MEMBERS):
    raise ValueError('string pool section has other symbols')
  SECTION_SYM = [I for I in MEMBERS if I != PI][0]
  # the pad helper is the first function in text and the pool is read from text only
  FUNCTIONS = sorted([(I, S) for I, S in enumerate(E.syms) if S['type'] == 2 and S['shndx'] == TI], key=lambda R: R[1]['value'])
  if P['pad'] is None:
    if not FUNCTIONS:
      raise ValueError('string pool consumer needs a function in text')
  elif len(FUNCTIONS) < 2 or FUNCTIONS[0][1]['name'] != P['pad'] or FUNCTIONS[0][1]['value'] or FUNCTIONS[0][1]['bind'] != 1:
    raise ValueError('string pool consumer needs the pad helper first in text')
  RELA = [I for I, S in enumerate(E.secs) if S['type'] == 4 and H[I][7] == TI]
  if len(RELA) != 1 or any(K != TI and any(R[2] in (PI, SECTION_SYM) for R in ROWS) for K, ROWS in E.rels.items()):
    raise ValueError('string pool is referenced outside text')
  ROWS = bytearray(E.sec_bytes(RELA[0]))
  HITS = []
  for OFF in range(0, len(ROWS), 12):
    RELOC_OFFSET, INFO, ADDEND = struct.unpack_from('>IIi', ROWS, OFF)
    if INFO >> 8 == SECTION_SYM:
      raise ValueError('string pool section symbol must not be referenced')
    if INFO >> 8 == PI:
      if INFO & 0xFF not in (4, 6) or ADDEND or RELOC_OFFSET % 2 or RELOC_OFFSET + 4 > E.secs[TI]['size']:
        raise ValueError('string pool references must be ADDR16_HA/LO against its base')
      HITS.append((OFF, INFO & 0xFF))
  if not HITS or sum(1 for O, K in HITS if K == 6) != sum(1 for O, K in HITS if K == 4):
    raise ValueError('string pool needs matched HA/LO references')

  # the provider chain holds the same bytes at the native address
  CHAIN, STARTS, RELOCS = native_chain(P)
  if any(R < len(DATA) for R in RELOCS):
    raise ValueError('string pool overlaps a relocated provider word')
  if len(CHAIN) < len(DATA) or CHAIN[:len(DATA)] != DATA:
    raise ValueError('consumer pool bytes differ from the native owner')
  if STARTS[-1] >= len(DATA):
    raise ValueError('every string pool provider must supply pool bytes')

  # new undefined reference, every pool pair moves to it, the local pool is left unused
  NEW = len(E.syms)
  for OFF, KIND in HITS:
    INFO = struct.unpack_from('>I', ROWS, OFF + 4)[0]
    struct.pack_into('>I', ROWS, OFF + 4, NEW << 8 | INFO & 0xFF)
  SYMBOLS, STRINGS, COMMENTS = bytearray(RAW), bytearray(E.sec_bytes(STR)), bytearray(COMMENT)
  SYMBOLS.extend(struct.pack('>IIIBBH', len(STRINGS), 0, 0, 0x10, 0, 0))
  STRINGS.extend(NAME.encode('ascii') + b'\0')
  COMMENTS.extend(bytes(8))
  write_sections(INPUT, E, H, {RELA[0]: bytes(ROWS), ST: SYMBOLS, STR: STRINGS, CI: COMMENTS}, OUTPUT)
  return {'retired': {DI}, 'pad': P['pad']}


def transform_rodata(INPUT, OUTPUT, STEP):
  from mwcc_aliases import read_object, write_sections
  P = rodata_profile(STEP)
  NAMES = P['names']
  if Path(P['provider']).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()):
    raise ValueError('rodata provider cannot be the consumer')
  E, H, ST, CI, STR = read_object(INPUT)
  TI, RI = E.sec_index('.text'), E.sec_index('.rodata')
  if len(TI) != 1 or len(RI) != 1:
    raise ValueError('rodata consumer needs one text and one rodata section')
  TI, RI = TI[0], RI[0]
  COMMENT, RAW = E.sec_bytes(CI), E.sec_bytes(ST)
  FIRST = H[ST][7]
  if not all(S['bind'] == 0 for S in E.syms[:FIRST]) or not all(S['bind'] in (1, 2) for S in E.syms[FIRST:]):
    raise ValueError('rodata consumer symbol order differs')
  if H[RI][1] != 1 or H[RI][2] != 2 or E.rels.get(RI):
    raise ValueError('rodata consumer section must be read-only data without relocations')
  DATA = E.sec_bytes(RI)
  MEMBERS = [(I, S) for I, S in enumerate(E.syms) if S['shndx'] == RI]
  OBJECTS = sorted([(I, S) for I, S in MEMBERS if S['type'] == 1], key=lambda R: R[1]['value'])
  if len(MEMBERS) != len(OBJECTS) + 1 or len(OBJECTS) != len(NAMES) or sum(1 for I, S in MEMBERS if S['type'] == 3 and not S['value'] and not S['size'] and not S['bind']) != 1:
    raise ValueError('rodata consumer has other symbols than the named objects')
  END = 0
  for I, S in OBJECTS:
    if S['bind'] != 0 or S['value'] != END or not S['size'] or not re.fullmatch(r'@\d+', S['name']) or COMMENT[44 + 8 * I:52 + 8 * I] != struct.pack('>II', 4, 0):
      raise ValueError('rodata objects must be contiguous ordinary unforced anonymous locals')
    END += S['size']
  if END != len(DATA):
    raise ValueError('rodata objects must fill the section')
  if any(S['name'] in NAMES for S in E.syms):
    raise ValueError('rodata import name already exists in consumer')
  O, OH, OST, OCI, OSTR = read_object(P['provider'])
  SI = O.sec_index('.rodata')
  if len(SI) != 1:
    raise ValueError('rodata provider needs one rodata section')
  SI = SI[0]
  START = segment_start(P['provider'], '.rodata', SI, OH, O)
  OBYTES = O.sec_bytes(SI)
  if OH[SI][1] != 1:
    raise ValueError('rodata provider section must be progbits')
  for (I, S), NAME in zip(OBJECTS, NAMES):
    ROWS = [T for T in O.syms if T['name'] == NAME and T['shndx'] != 0]
    if len(ROWS) != 1:
      raise ValueError('rodata provider needs one %s' % NAME)
    T = ROWS[0]
    if T['bind'] != 1 or T['type'] != 1 or T['shndx'] != SI or T['size'] != S['size'] or START + T['value'] != int(NAME[4:], 16) or T['value'] + T['size'] > len(OBYTES):
      raise ValueError('rodata provider %s must be a strong object of the same size at its native address' % NAME)
    if any(T['value'] <= R[0] < T['value'] + T['size'] for R in O.rels.get(SI, [])):
      raise ValueError('rodata provider %s holds a relocation, its bytes are not final' % NAME)
    if OBYTES[T['value']:T['value'] + T['size']] != DATA[S['value']:S['value'] + S['size']]:
      raise ValueError('consumer %s bytes differ from the native owner' % S['name'])
  RELA = [I for I, S in enumerate(E.secs) if S['type'] == 4 and H[I][7] == TI]
  OWN = {I for I, S in OBJECTS}
  SECTION_SYM = [I for I, S in MEMBERS if S['type'] == 3][0]
  if len(RELA) != 1 or any(K != TI and any(R[2] in OWN | {SECTION_SYM} for R in ROWS) for K, ROWS in E.rels.items()):
    raise ValueError('rodata objects are referenced outside text')
  TARGET = {}
  SYMBOLS, STRINGS, COMMENTS = bytearray(RAW), bytearray(E.sec_bytes(STR)), bytearray(COMMENT)
  for K, ((I, S), NAME) in enumerate(zip(OBJECTS, NAMES)):
    TARGET[I] = len(E.syms) + K
    SYMBOLS.extend(struct.pack('>IIIBBH', len(STRINGS), 0, 0, 0x10, 0, 0))
    STRINGS.extend(NAME.encode('ascii') + b'\0')
    COMMENTS.extend(bytes(8))
  ROWS = bytearray(E.sec_bytes(RELA[0]))
  USED = set()
  for OFF in range(0, len(ROWS), 12):
    RELOC_OFFSET, INFO, ADDEND = struct.unpack_from('>IIi', ROWS, OFF)
    if INFO >> 8 == SECTION_SYM:
      raise ValueError('rodata section symbol must not be referenced')
    if INFO >> 8 in TARGET:
      if INFO & 0xFF not in (4, 6) or ADDEND or RELOC_OFFSET % 2 or RELOC_OFFSET + 4 > E.secs[TI]['size']:
        raise ValueError('rodata references must be ADDR16_HA/LO against the object base')
      USED.add(INFO >> 8)
      struct.pack_into('>I', ROWS, OFF + 4, TARGET[INFO >> 8] << 8 | INFO & 0xFF)
  if USED != OWN:
    raise ValueError('every rodata object needs a use')
  write_sections(INPUT, E, H, {RELA[0]: bytes(ROWS), ST: SYMBOLS, STR: STRINGS, CI: COMMENTS}, OUTPUT)
  return {'retired': {RI}}


def run(INPUT, OUTPUT, MANIFEST):
  from literal_import import transform as literal_transform
  LIST = steps(MANIFEST)
  CTX = {'retired': set(), 'pad': None}
  for STEP in pool_steps(LIST):
    if 'string_pool_import' in STEP:
      DONE = transform(INPUT if not CTX['retired'] else OUTPUT, OUTPUT, STEP)
      CTX['pad'] = DONE['pad']
    else:
      DONE = transform_rodata(INPUT if not CTX['retired'] else OUTPUT, OUTPUT, STEP)
    CTX['retired'] |= DONE['retired']
  if 'literal_bias_import' in LIST[-1]:
    literal_transform(OUTPUT, OUTPUT, LIST[-1], CTX)
