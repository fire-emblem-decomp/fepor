import hashlib as HASHLIB
import os as OS
from pathlib import Path as PATH
import struct as STRUCT
import tempfile as TEMPFILE


# primary: (first removed symbol index, removed symbol names, weak retention metadata, allowed destructor sizes)
PROFILES = {
  'MCExportFile': (17, ['ArenaFree', '__dl__FPv', '__dt__9V8028EBB8Fv', '__dt__9V8028E1BCFv'], ['000000040d080000', '000000040d080000'], (0x78, 0x88)),
  '__ct__9V8028E1D0FPCc': (6, ['ArenaFree', '__dl__FPv', '__dt__9V8028E1BCFv'], ['000000040d000000'], (0x78, 0x88)),
  # r329: unreferenced weak destructors that these single-function units emit after themselves
  'BattleActorDodge': (29, ['__dl__FPv', '__dt__2V3Fv'], ['000000040d080000'], (0x3C,)),
  'AiFindNewWeaponAttack': (16, ['__dl__FPv', '__dt__3RefFv'], ['000000040d080000'], (0x54,)),
  # r330
  'StrTreeGetEntry': (12, ['__dt__4PairFv', '__dt__3StrFv'], ['000000040d080000', '000000040d080000'], (0x7C, 0x5C)),
}


def digest(DATA, PRIMARY_NAME, ALIGN=16):
  # the hash of an object as if its source were called PRIMARY_NAME.c. mwcc writes the file name into the symbol names, and the
  # digests of a manifest shall not depend on it. its section headers start at a multiple of 8, those of a filtered object of 16
  HEADER, = STRUCT.unpack_from('>I', DATA, 32)
  COUNT, = STRUCT.unpack_from('>H', DATA, 48)
  HEADERS = [list(STRUCT.unpack_from('>10I', DATA, HEADER + 40 * I)) for I in range(COUNT)]
  CONTENT = [DATA[H[4]:H[4] + H[5]] for H in HEADERS]
  ST, = [I for I, H in enumerate(HEADERS) if H[1] == 2]
  STR = HEADERS[ST][6]
  SYMBOLS = bytearray(CONTENT[ST])
  AT, = [STRUCT.unpack_from('>I', SYMBOLS, I)[0] for I in range(0, len(SYMBOLS), 16) if SYMBOLS[I + 12] & 15 == 4]
  END = CONTENT[STR].index(b'\0', AT)
  NAME = PRIMARY_NAME.encode() + b'.c'
  CONTENT[STR] = CONTENT[STR][:AT] + NAME + CONTENT[STR][END:]
  for I in range(0, len(SYMBOLS), 16):
    OFFSET, = STRUCT.unpack_from('>I', SYMBOLS, I)
    if OFFSET > AT: STRUCT.pack_into('>I', SYMBOLS, I, OFFSET + len(NAME) - (END - AT))
  CONTENT[ST] = bytes(SYMBOLS)
  return HASHLIB.sha256(layout(DATA[:52], HEADERS, CONTENT, ALIGN)).hexdigest()


def layout(START, HEADERS, CONTENT, HEADER_ALIGN):
  # sections one after the other, then their headers, as mwcc writes a file
  DATA = bytearray(START)
  for I in range(1, len(HEADERS)):
    DATA.extend(bytes((-len(DATA)) % max(HEADERS[I][8], 1)))
    HEADERS[I][4:6] = [len(DATA), len(CONTENT[I])]
    DATA.extend(CONTENT[I])
  DATA.extend(bytes((-len(DATA)) % HEADER_ALIGN))
  STRUCT.pack_into('>I', DATA, 32, len(DATA))
  for HEADER in HEADERS:
    DATA.extend(STRUCT.pack('>10I', *HEADER))
  return DATA


def transform(INPUT, OUTPUT, MANIFEST):
  if not isinstance(MANIFEST, dict) or set(MANIFEST) != {'weak_suffix'}:
    raise ValueError('expected one weak suffix profile')
  PROFILE = MANIFEST['weak_suffix']
  if not isinstance(PROFILE, dict) or set(PROFILE) != {'primary', 'raw_sha256', 'output_sha256'}:
    raise ValueError('invalid weak suffix profile')
  if not isinstance(PROFILE['primary'], str) or PROFILE['primary'] not in PROFILES:
    raise ValueError('unsupported weak suffix primary')
  if any(not isinstance(PROFILE[KEY], str) or len(PROFILE[KEY]) != 64 or any(CHAR not in '0123456789abcdef' for CHAR in PROFILE[KEY]) for KEY in ('raw_sha256', 'output_sha256')):
    raise ValueError('invalid digest')
  RAW = PATH(INPUT).read_bytes()
  if digest(RAW, PROFILE['primary'], 8) != PROFILE['raw_sha256']:
    raise ValueError('unexpected compiler object')
  DATA = filter_object(INPUT, PROFILE['primary'])
  if digest(DATA, PROFILE['primary']) != PROFILE['output_sha256']:
    raise ValueError('unexpected filtered compiler object')
  OUTPUT = PATH(OUTPUT)
  MODE = (OUTPUT if OUTPUT.exists() else PATH(INPUT)).stat().st_mode & 0o777
  FD, TEMP = TEMPFILE.mkstemp(prefix='.' + OUTPUT.name + '.', dir=OUTPUT.parent)
  try:
    with OS.fdopen(FD, 'wb') as STREAM:
      OS.chmod(TEMP, MODE)
      STREAM.write(DATA)
    OS.replace(TEMP, OUTPUT)
  finally:
    PATH(TEMP).unlink(missing_ok=True)


def filter_object(INPUT, PRIMARY_NAME):
  from mwcc_aliases import read_object

  EXPECTED, REMOVED_NAMES, METADATA, SIZES = PROFILES[PRIMARY_NAME]
  RAW = PATH(INPUT).read_bytes()
  ELF, HEADERS, ST, CI, STR = read_object(INPUT)
  NAMES = [S['name'] for S in ELF.syms]
  if EXPECTED >= len(NAMES) or NAMES[EXPECTED:] != REMOVED_NAMES:
    raise ValueError('unexpected removed symbol suffix')
  if [S['name'] for S in ELF.secs] != ['', '.text', '.rela.text', '.symtab', '.strtab', '.shstrtab', '.comment']:
    raise ValueError('unsupported sections')
  TI, RI = 1, 2
  if ST != 3 or STR != 4 or CI != 6 or ELF.secs[RI]['link'] != ST:
    raise ValueError('unexpected section layout')
  REMOVED = ELF.syms[EXPECTED:]
  FUNCS = [S for S in REMOVED if S['type'] == 2]
  PRIMARY = [S for S in ELF.syms[:EXPECTED] if S['name'] == PRIMARY_NAME and S['type'] == 2 and S['shndx'] == TI]
  if len(PRIMARY) != 1:
    raise ValueError('unexpected primary')
  COMMENT = ELF.sec_bytes(CI)
  ACTUAL_METADATA = [COMMENT[44 + 8 * I:52 + 8 * I].hex() for I, S in enumerate(ELF.syms) if S in FUNCS]
  if ACTUAL_METADATA != METADATA:
    raise ValueError('unexpected weak retention metadata')
  if not FUNCS or any(S['bind'] != 2 or S['shndx'] != TI or S['size'] not in SIZES for S in FUNCS):
    raise ValueError('expected bounded weak destructor definitions')
  if any(S['shndx'] != 0 for S in REMOVED if S['type'] != 2):
    raise ValueError('unexpected suffix symbol')
  CUT = min(S['value'] for S in FUNCS)
  ACTUAL = sorted((S['value'], S['size']) for S in FUNCS)
  OFFSET = CUT
  for POSITION, SIZE in ACTUAL:
    if POSITION != OFFSET:
      raise ValueError('weak code suffix is not contiguous')
    OFFSET += SIZE
  if OFFSET != ELF.secs[TI]['size']:
    raise ValueError('weak code does not occupy text suffix')
  if any(S['shndx'] == TI and S['type'] == 2 and S not in FUNCS and S['value'] + S['size'] > CUT for S in ELF.syms):
    raise ValueError('weak suffix overlaps retained code')
  R = ELF.sec_bytes(RI)
  if len(R) % 12:
    raise ValueError('malformed relocation table')
  ENTRIES = [STRUCT.unpack_from('>III', R, I) for I in range(0, len(R), 12)]
  KEPT = [ENTRY for ENTRY in ENTRIES if ENTRY[0] < CUT]
  if any((INFO >> 8) >= EXPECTED for OFFSET, INFO, ADDEND in KEPT):
    raise ValueError('retained code refers to removed symbol')
  if ENTRIES[:len(KEPT)] != KEPT or any(OFFSET >= ELF.secs[TI]['size'] for OFFSET, INFO, ADDEND in ENTRIES):
    raise ValueError('unsupported relocation order or extent')
  SYMBOLS = ELF.sec_bytes(ST)
  STRING = ELF.sec_bytes(STR)
  OFFSETS = [STRUCT.unpack_from('>I', SYMBOLS, 16 * I)[0] for I in range(EXPECTED, len(ELF.syms))]
  if not OFFSETS or OFFSETS != sorted(OFFSETS) or len(set(OFFSETS)) != len(OFFSETS):
    raise ValueError('unsupported string suffix')
  STRCUT = min(OFFSETS)
  if any(STRUCT.unpack_from('>I', SYMBOLS, 16 * I)[0] >= STRCUT for I in range(EXPECTED)):
    raise ValueError('retained symbol refers to string suffix')
  COMMENT = ELF.sec_bytes(CI)
  CONTENT = {TI:ELF.sec_bytes(TI)[:CUT], RI:R[:12 * len(KEPT)], ST:SYMBOLS[:16 * EXPECTED], STR:STRING[:STRCUT], CI:COMMENT[:44 + 8 * EXPECTED]}
  SECTIONS = [CONTENT.get(I, ELF.sec_bytes(I)) if I else b'' for I in range(len(HEADERS))]
  if any(SECTION is None for SECTION in SECTIONS):
    raise ValueError('unsupported NOBITS section')
  return layout(ELF.D[:52], HEADERS, SECTIONS, 16)
