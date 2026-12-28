#!/usr/bin/env python3
"""share verified compiler constants without changing their runtime bytes."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parent / 'libsync'))
from elfdol import Elf


def game_function(NAME):
  """a function of the game: named after its address, or listed under a name of its own"""
  if re.fullmatch(r'fn_[0-9A-F]{8}', NAME):
    return True
  SYMBOLS = Path(__file__).resolve().parents[1] / 'config/GFEP01/symbols.txt'
  return re.search(r'^' + re.escape(NAME) + r' = \.text:0x[0-9A-F]{8}; // type:function ', SYMBOLS.read_text(), re.M) is not None


def read_object(INPUT):
  ORIGINAL = Path(INPUT).read_bytes()
  if len(ORIGINAL) < 52 or ORIGINAL[:7] != b'\x7fELF\x01\x02\x01':
    raise ValueError('expected big-endian ELF32')
  if struct.unpack_from('>HH', ORIGINAL, 16) != (1, 20) or struct.unpack_from('>H', ORIGINAL, 46)[0] != 40:
    raise ValueError('expected a PowerPC relocatable object with ELF32 section headers')
  ELF = Elf(str(INPUT))
  SHOFF = struct.unpack_from('>I', ORIGINAL, 32)[0]
  HEADERS = [list(struct.unpack_from('>10I', ORIGINAL, SHOFF + 40 * I)) for I in range(len(ELF.secs))]
  SYMTABS = [I for I, SECTION in enumerate(ELF.secs) if SECTION['type'] == 2]
  COMMENTS = ELF.sec_index('.comment')
  if len(SYMTABS) != 1 or len(COMMENTS) != 1:
    raise ValueError('expected one symbol table and CodeWarrior comment table')
  ST, CI = SYMTABS[0], COMMENTS[0]
  STR = ELF.secs[ST]['link']
  if HEADERS[ST][9] != 16 or ELF.secs[STR]['type'] != 3:
    raise ValueError('unsupported symbol or string table')
  COMMENT = bytearray(ELF.sec_bytes(CI))
  if not COMMENT.startswith(b'CodeWarrior') or len(COMMENT) != 44 + 8 * len(ELF.syms):
    raise ValueError('unsupported CodeWarrior per-symbol comment table')
  return ELF, HEADERS, ST, CI, STR


def write_sections(INPUT, ELF, HEADERS, CONTENTS, OUTPUT):
  DATA = bytearray(ELF.D)
  for I, CONTENT in CONTENTS.items():
    DATA.extend(bytes((-len(DATA)) % max(HEADERS[I][8], 1)))
    HEADERS[I][4:6] = [len(DATA), len(CONTENT)]
    DATA.extend(CONTENT)
  DATA.extend(bytes((-len(DATA)) % 4))
  struct.pack_into('>I', DATA, 32, len(DATA))
  for HEADER in HEADERS:
    DATA.extend(struct.pack('>10I', *HEADER))
  OUTPUT = Path(OUTPUT)
  MODE = (OUTPUT if OUTPUT.exists() else Path(INPUT)).stat().st_mode & 0o777
  FD, TEMP = tempfile.mkstemp(prefix='.' + OUTPUT.name + '.', dir=OUTPUT.parent)
  try:
    with os.fdopen(FD, 'wb') as STREAM:
      os.chmod(TEMP, MODE)
      STREAM.write(DATA)
    os.replace(TEMP, OUTPUT)
  finally:
    Path(TEMP).unlink(missing_ok=True)


def import_vtable(INPUT, OUTPUT, IMPORT, PROVIDER):
  NAME = IMPORT['name']
  NATIVE = IMPORT['native']
  OWNER = Elf(str(PROVIDER))
  TABLES = [S for S in OWNER.syms if S['name'] == NATIVE and S['bind'] == 1 and
            S['type'] == 1 and S['shndx'] in OWNER.sec_index('.data')]
  if len(TABLES) != 1 or TABLES[0]['size'] < 12:
    raise ValueError('expected one retained native vtable')
  TABLE = TABLES[0]
  START = TABLE['value']
  METHODS = [OFF for OFF, KIND, _, ADD in OWNER.rels[TABLE['shndx']]
             if START + 8 <= OFF < START + TABLE['size'] and KIND == 1 and ADD == 0]
  if not METHODS or min(METHODS) != START + 8:
    raise ValueError('expected native destructor relocation at the first slot')

  ELF, HEADERS, ST, _, STR = read_object(INPUT)
  SYMBOLS = bytearray(ELF.sec_bytes(ST))
  STRINGS = bytearray(ELF.sec_bytes(STR))
  ROWS = [I for I, S in enumerate(ELF.syms) if S['name'] == NAME and S['bind'] == 1 and
          S['type'] == 0 and S['shndx'] == S['value'] == S['size'] == 0]
  if len(ROWS) != 1 or any(S['name'] == NATIVE for S in ELF.syms):
    raise ValueError('expected one undefined compiler vtable and no native alias')
  INDEX = ROWS[0]
  USES = [(ELF.secs[SEC]['name'], KIND, ADD) for SEC, RELS in ELF.rels.items()
          for _, KIND, SYMBOL, ADD in RELS if SYMBOL == INDEX]
  if sorted(USES) != [('.text', 4, 0), ('.text', 6, 0)]:
    raise ValueError('expected one native constructor vtable load')
  struct.pack_into('>I', SYMBOLS, 16 * INDEX, len(STRINGS))
  STRINGS.extend(NATIVE.encode('ascii') + b'\0')
  write_sections(INPUT, ELF, HEADERS, {ST: SYMBOLS, STR: STRINGS}, OUTPUT)


def export_aliases(INPUT, OUTPUT, ALIASES):
  ELF, HEADERS, ST, CI, STR = read_object(INPUT)
  COMMENT = bytearray(ELF.sec_bytes(CI))
  SYMBOLS = bytearray(ELF.sec_bytes(ST))
  STRINGS = bytearray(ELF.sec_bytes(STR))
  ADDED = set()
  if not isinstance(ALIASES, list) or not ALIASES:
    raise ValueError('expected a nonempty list of constant aliases')
  for ALIAS in ALIASES:
    NAME = ALIAS['name']
    OLD = [SYMBOL for SYMBOL in ELF.syms if SYMBOL['name'] == NAME]
    UNDEFINED = len(OLD) == 1 and OLD[0]['bind'] == 1 and OLD[0]['type'] == 0 and OLD[0]['shndx'] == 0 and OLD[0]['value'] == 0 and OLD[0]['size'] == 0
    if not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', NAME) or NAME in ADDED or (OLD and not UNDEFINED):
      raise ValueError('invalid or existing alias name: ' + NAME)
    if type(ALIAS.get('retain', False)) is not bool:
      raise ValueError('retain must be a boolean: ' + NAME)
    SECTION = ALIAS['section']
    OFFSET = ALIAS['offset']
    EXPECTED = bytes.fromhex(ALIAS['bytes'])
    INDEXES = ELF.sec_index(SECTION)
    if SECTION not in ('.sdata2', '.rodata') or len(INDEXES) != 1 or type(OFFSET) is not int or not EXPECTED:
      raise ValueError('expected an exact constant object boundary and bytes')
    SI = INDEXES[0]
    if HEADERS[SI][1] != 1 or HEADERS[SI][2] not in (2, 3) or OFFSET < 0 or ELF.sec_bytes(SI)[OFFSET:OFFSET + len(EXPECTED)] != EXPECTED:
      raise ValueError('constant section flags, offset or bytes differ: ' + NAME)
    OBJECTS = [I for I, SYMBOL in enumerate(ELF.syms) if SYMBOL['type'] == 1 and SYMBOL['shndx'] == SI and SYMBOL['value'] == OFFSET and SYMBOL['size'] == len(EXPECTED)]
    SECTIONS = [I for I, SYMBOL in enumerate(ELF.syms) if SYMBOL['type'] == 3 and SYMBOL['shndx'] == SI and SYMBOL['value'] == 0]
    if len(OBJECTS) != 1 or len(SECTIONS) != 1:
      raise ValueError('alias must identify one complete original constant: ' + NAME)
    OI, SSI = OBJECTS[0], SECTIONS[0]
    ALIGN = struct.unpack_from('>I', COMMENT, 44 + 8 * OI)[0]
    if ALIGN < 1 or ALIGN & (ALIGN - 1) or OFFSET % ALIGN:
      raise ValueError('unsupported constant alignment: ' + NAME)
    if ALIAS.get('retain', False):
      COMMENT[44 + 8 * OI + 5] |= 8
    SYMBOLS.extend(struct.pack('>IIIBBH', len(STRINGS), OFFSET, 0, 0x13, 0, SI))
    STRINGS.extend(NAME.encode('ascii') + b'\0')
    COMMENT.extend(struct.pack('>I', ALIGN) + COMMENT[48 + 8 * SSI:52 + 8 * SSI])
    ADDED.add(NAME)
  write_sections(INPUT, ELF, HEADERS, {STR: STRINGS, CI: COMMENT, ST: SYMBOLS}, OUTPUT)


def larger_provider_offsets(OWNER, HEADERS, ST, CI, OI, NAMES, EXPECTED):
  SIGNED = bytes.fromhex('4330000080000000')
  UNSIGNED = bytes.fromhex('4330000000000000')
  if not ((len(NAMES) == 1 and EXPECTED == SIGNED) or (len(NAMES) == 2 and EXPECTED in (SIGNED + UNSIGNED, UNSIGNED + SIGNED))):
    raise ValueError('larger provider profile supports signed single or a signed/unsigned conversion pair only')
  DATA = OWNER.sec_bytes(OI)
  if len(DATA) <= 16 or len(DATA) != OWNER.secs[OI]['size']:
    raise ValueError('larger provider section extent differs')
  FIRST = HEADERS[ST][7]
  if not 0 < FIRST <= len(OWNER.syms) or OWNER.secs[ST]['size'] != len(OWNER.syms) * 16 or not all(S['bind'] == 0 for S in OWNER.syms[:FIRST]) or not all(S['bind'] in (1, 2) for S in OWNER.syms[FIRST:]):
    raise ValueError('larger provider requires valid local/global symbol order')
  COMMENT = OWNER.sec_bytes(CI)
  SECTION = [(I, S) for I, S in enumerate(OWNER.syms) if S['shndx'] == OI and S['type'] == 3 and S['bind'] == 0]
  if len(SECTION) != 1 or SECTION[0][1]['value'] or SECTION[0][1]['size'] or COMMENT[44 + 8 * SECTION[0][0]:52 + 8 * SECTION[0][0]] != struct.pack('>II', 8, 0):
    raise ValueError('larger provider requires one ordinary local section record')
  OBJECTS = sorted([(I, S) for I, S in enumerate(OWNER.syms) if S['type'] == 1 and S['shndx'] == OI], key=lambda V: V[1]['value'])
  if not OBJECTS:
    raise ValueError('larger provider has no complete byte objects')
  END = 0
  BY_VALUE = {}
  for I, S in OBJECTS:
    SIZE, VALUE = S['size'], S['value']
    RECORD = COMMENT[44 + 8 * I:52 + 8 * I]
    if S['bind'] != 0 or SIZE not in (4, 8) or RECORD not in (struct.pack('>II', SIZE, 0), struct.pack('>II', SIZE, 0x00080000)):
      raise ValueError('larger provider requires ordinary local complete4/8 byte objects')
    ALIGNED = (END + SIZE - 1) & -SIZE
    if VALUE != ALIGNED or VALUE + SIZE > len(DATA) or any(DATA[END:VALUE]):
      raise ValueError('larger provider object overlap/extent/alignment gap differs')
    BY_VALUE[VALUE] = (I, S)
    END = VALUE + SIZE
  if END != len(DATA):
    raise ValueError('larger provider has unsupported trailing bytes')
  for I, S in enumerate(OWNER.syms):
    if S['shndx'] != OI or S['type'] == 1 or I == SECTION[0][0]:
      continue
    if S['type'] != 3 or S['bind'] != 1 or S['size'] or S['value'] not in BY_VALUE:
      raise ValueError('larger provider has unsupported symbols/exports')
    SIZE = BY_VALUE[S['value']][1]['size']
    if COMMENT[44 + 8 * I:52 + 8 * I] != struct.pack('>II', SIZE, 0):
      raise ValueError('larger provider alias metadata alignment/flags differ')
  SELECTED_OFFSETS = []
  for POSITION, NAME in enumerate(NAMES):
    ALIASES = [S for S in OWNER.syms if S['name'] == NAME]
    if len(ALIASES) != 1 or ALIASES[0]['value'] not in BY_VALUE:
      raise ValueError('larger provider selected alias is missing/ambiguous')
    SELECTED, SYMBOL = BY_VALUE[ALIASES[0]['value']]
    CHUNK = EXPECTED[POSITION * 8:POSITION * 8 + 8]
    if SYMBOL['size'] != 8 or DATA[SYMBOL['value']:SYMBOL['value'] + 8] != CHUNK or not COMMENT[44 + 8 * SELECTED + 5] & 8:
      raise ValueError('larger provider selected complete matching8 object must be retained')
    SELECTED_OFFSETS.append(SYMBOL['value'])
  if len(SELECTED_OFFSETS) == 2 and SELECTED_OFFSETS[1] != SELECTED_OFFSETS[0] + 8:
    raise ValueError('larger provider biases must be contiguous in native order')
  TEXTS = OWNER.sec_index('.text')
  if len(TEXTS) != 1:
    raise ValueError('larger provider requires one text section')
  TEXT = TEXTS[0]
  ROOTS = []
  for I, S in enumerate(OWNER.syms):
    if S['shndx'] != TEXT or S['type'] != 2 or S['bind'] != 1 or not COMMENT[44 + 8 * I + 5] & 8:
      continue
    if COMMENT[44 + 8 * I:52 + 8 * I] != struct.pack('>II', 4, 0x00080000) or S['value'] % 4 or not S['size'] or S['size'] % 4 or S['value'] + S['size'] > OWNER.secs[TEXT]['size']:
      raise ValueError('larger provider forced function extent/retention metadata differs')
    ROOTS.append(S)
  ROOTS.sort(key=lambda S: S['value'])
  if any(A['value'] + A['size'] > B['value'] for A, B in zip(ROOTS, ROOTS[1:])):
    raise ValueError('larger provider forced function extents overlap')
  LIVE = set()
  for OFFSET, KIND, INDEX, ADDEND in OWNER.rels.get(TEXT, []):
    if KIND != 109 or ADDEND or OFFSET < 0 or OFFSET % 4 or OFFSET + 4 > OWNER.secs[TEXT]['size'] or not any(F['value'] <= OFFSET and OFFSET + 4 <= F['value'] + F['size'] for F in ROOTS):
      continue
    MATCH = [(I, S) for I, S in OBJECTS if I == INDEX]
    if not MATCH:
      continue
    I, S = MATCH[0]
    WORD = struct.unpack_from('>I', OWNER.sec_bytes(TEXT), OFFSET)[0]
    if (WORD >> 16) & 31 in (0, 2) and WORD >> 26 in ((32, 48) if S['size'] == 4 else (50,)):
      LIVE.add(I)
  for I, S in OBJECTS:
    if not COMMENT[44 + 8 * I + 5] & 8 and I not in LIVE:
      raise ValueError('larger provider other object lacks retention/forced direct load')
  return tuple(SELECTED_OFFSETS)


def import_bias(INPUT, OUTPUT, NAME, PROVIDER):
  import_biases(INPUT, OUTPUT, [NAME], PROVIDER)


def consumer_jump_table(ELF, HEADERS, CI, DI):
  TI, = ELF.sec_index('.text')
  DATA = ELF.sec_bytes(DI)
  if HEADERS[DI][1] != 1 or HEADERS[DI][2] != 3 or ELF.secs[DI]['align'] != 8 or len(DATA) != 72 or any(DATA):
    raise ValueError('expected one ordinary72-byte jump-table section')
  SYMBOLS = [(I,S) for I,S in enumerate(ELF.syms) if S['shndx'] == DI]
  OBJECTS = [(I,S) for I,S in SYMBOLS if S['type'] == 1]
  SECTIONS = [(I,S) for I,S in SYMBOLS if S['type'] == 3]
  if len(SYMBOLS) != 2 or len(OBJECTS) != 1 or len(SECTIONS) != 1:
    raise ValueError('jump table must have one complete object and local section only')
  INDEX,TABLE = OBJECTS[0]
  SECTION_INDEX,SECTION = SECTIONS[0]
  COMMENT = ELF.sec_bytes(CI)
  if TABLE['bind'] != 0 or not re.fullmatch(r'@\d+',TABLE['name']) or TABLE['value'] or TABLE['size'] != 72 or COMMENT[44+8*INDEX:52+8*INDEX] != struct.pack('>II',4,0):
    raise ValueError('jump table must be an ordinary complete anonymous local')
  if SECTION['bind'] != 0 or SECTION['value'] or SECTION['size'] or COMMENT[44+8*SECTION_INDEX:52+8*SECTION_INDEX] != struct.pack('>II',8,0):
    raise ValueError('jump-table section metadata differs')
  FUNCTIONS = [(I,S) for I,S in enumerate(ELF.syms) if S['shndx'] == TI and S['type'] == 2 and S['size']]
  if len(FUNCTIONS) != 1:
    raise ValueError('jump-table consumer requires one complete function')
  FUNCTION_INDEX,FUNCTION = FUNCTIONS[0]
  if FUNCTION['bind'] != 1 or not game_function(FUNCTION['name']) or FUNCTION['value'] or FUNCTION['size'] != ELF.secs[TI]['size'] or FUNCTION['size'] % 4 or COMMENT[44+8*FUNCTION_INDEX:52+8*FUNCTION_INDEX] != struct.pack('>II',4,0):
    raise ValueError('jump-table consumer function extent or metadata differs')
  RELOCS = ELF.rels.get(DI,[])
  if len(RELOCS) != 18 or sorted(R[0] for R in RELOCS) != list(range(0,72,4)):
    raise ValueError('jump table must contain exactly18 complete pointers')
  for OFFSET,KIND,TARGET,ADDEND in RELOCS:
    if KIND != 1 or TARGET != FUNCTION_INDEX or ADDEND < 0 or ADDEND % 4 or ADDEND >= FUNCTION['size']:
      raise ValueError('jump-table pointer leaves its sole function')
  USES = []
  for SI,ROWS in ELF.rels.items():
    for OFFSET,KIND,TARGET,ADDEND in ROWS:
      if ELF.syms[TARGET]['shndx'] != DI:
        continue
      if SI != TI or TARGET != INDEX or KIND not in (4,6) or ADDEND or OFFSET % 4 != 2:
        raise ValueError('jump table has an unsupported reference or escape')
      USES.append((OFFSET,KIND))
  if len(USES) != 2 or sorted(K for O,K in USES) != [4,6]:
    raise ValueError('jump table requires one complete direct address pair')
  HIGH, = [O&~3 for O,K in USES if K == 6]
  LOW, = [O&~3 for O,K in USES if K == 4]
  TEXT = ELF.sec_bytes(TI)
  if LOW != HIGH+8 or HIGH < 8 or LOW+16 > len(TEXT):
    raise ValueError('jump-table dispatcher extent differs')
  WORDS = struct.unpack_from('>8I',TEXT,HIGH-8)
  if WORDS[0] != 0x28000011 or WORDS[1]&0xFFFF0000 != 0x41810000 or WORDS[1]&3 or WORDS[2]&0xFFFF0000 != 0x3C800000 or WORDS[3] != 0x5400103A or WORDS[4]&0xFFFF0000 != 0x38840000 or WORDS[5:] != (0x7C04002E,0x7C0903A6,0x4E800420):
    raise ValueError('expected the bounded r4/r0 compiler switch dispatcher')
  DELTA = WORDS[1]&0xFFFC
  if DELTA&0x8000:
    DELTA -= 0x10000
  if not HIGH+24 <= HIGH-4+DELTA < len(TEXT):
    raise ValueError('jump-table default branch must bypass its dispatcher within the function')


def consumer_zero_template(ELF, HEADERS, CI, ZI):
  if HEADERS[ZI][1:4] != [8, 3, 0] or HEADERS[ZI][5:] != [8, 0, 0, 8, 0] or ELF.rels.get(ZI):
    raise ValueError('zero template requires one ordinary eight-byte NOBITS section')
  COMMENT = ELF.sec_bytes(CI)
  OBJECTS = [(I, S) for I, S in enumerate(ELF.syms) if S['shndx'] == ZI and S['type'] == 1]
  SECTIONS = [(I, S) for I, S in enumerate(ELF.syms) if S['shndx'] == ZI and S['type'] == 3]
  if len(OBJECTS) != 1 or len(SECTIONS) != 1 or len([S for S in ELF.syms if S['shndx'] == ZI]) != 2:
    raise ValueError('zero template requires one complete local object and section only')
  OI, OBJECT = OBJECTS[0]
  SI, SECTION = SECTIONS[0]
  if OBJECT['bind'] or OBJECT['value'] or OBJECT['size'] != 8 or not re.fullmatch(r'@\d+', OBJECT['name']) or COMMENT[44+8*OI:52+8*OI] != struct.pack('>II', 4, 0):
    raise ValueError('zero template must be one ordinary unforced anonymous align4 object')
  if SECTION['bind'] or SECTION['value'] or SECTION['size'] or COMMENT[44+8*SI:52+8*SI] != struct.pack('>II', 8, 0):
    raise ValueError('zero-template section metadata differs')
  TEXTS = ELF.sec_index('.text')
  if len(TEXTS) != 1:
    raise ValueError('zero-template consumer requires one text section')
  TI = TEXTS[0]
  FUNCTIONS = [(I,S) for I,S in enumerate(ELF.syms) if S['type'] == 2 and S['shndx'] not in (0, 0xFFF1)]
  if len(FUNCTIONS) != 1:
    raise ValueError('zero-template consumer requires one complete function')
  FI, FUNCTION = FUNCTIONS[0]
  if HEADERS[TI][1:4] != [1, 6, 0] or HEADERS[TI][8] != 4 or FUNCTION['bind'] != 1 or FUNCTION['shndx'] != TI or FUNCTION['value'] or not FUNCTION['size'] or FUNCTION['size']%4 or FUNCTION['size'] != ELF.secs[TI]['size'] or COMMENT[44+8*FI:52+8*FI] != struct.pack('>II',4,0):
    raise ValueError('zero-template consumer function extent or metadata differs')
  USES = []
  for INDEX, ROWS in ELF.rels.items():
    for OFFSET, KIND, SYMBOL_INDEX, ADDEND in ROWS:
      if ELF.syms[SYMBOL_INDEX]['shndx'] != ZI:
        continue
      if INDEX != TI or SYMBOL_INDEX != OI or KIND != 109 or ADDEND not in (0, 4) or OFFSET < 0 or OFFSET%4 or OFFSET+4 > FUNCTION['size']:
        raise ValueError('zero template has an unsupported reference or escape')
      WORD = struct.unpack_from('>I',ELF.sec_bytes(TI),OFFSET)[0]
      if WORD >> 26 != 32 or (WORD >> 16)&31 not in (0, 2) or WORD&0xFFFF:
        raise ValueError('zero template requires direct SDA21 word loads only')
      USES.append((OFFSET,ADDEND))
  USES.sort()
  if len(USES) != 4 or len({O for O,A in USES}) != 4 or [A for O,A in USES] != [0,4,0,4]:
    raise ValueError('zero template requires two complete ordered word-pair loads')


def import_biases(INPUT, OUTPUT, NAMES, PROVIDER):
  if not isinstance(NAMES, list) or len(NAMES) not in (1, 2) or not all(isinstance(NAME, str) and re.fullmatch(r'lbl_[0-9A-F]{8}', NAME) for NAME in NAMES) or len(set(NAMES)) != len(NAMES):
    raise ValueError('expected one or two distinct native-address bias names')
  ELF, HEADERS, ST, CI, STR = read_object(INPUT)
  OWNER, OWNER_HEADERS, OWNER_ST, OWNER_CI, OWNER_STR = read_object(PROVIDER)
  SIGNED = bytes.fromhex('4330000080000000')
  UNSIGNED = bytes.fromhex('4330000000000000')
  INDICES = ELF.sec_index('.sdata2')
  OWNER_INDICES = OWNER.sec_index('.sdata2')
  if len(INDICES) != 1 or len(OWNER_INDICES) != 1:
    raise ValueError('expected one consumer and provider bias section')
  SI, OI = INDICES[0], OWNER_INDICES[0]
  for OBJECT, SECTION_HEADERS, INDEX in ((ELF, HEADERS, SI), (OWNER, OWNER_HEADERS, OI)):
    SECTION = OBJECT.secs[INDEX]
    if SECTION['type'] != 1 or SECTION_HEADERS[INDEX][2] not in (2, 3) or SECTION['align'] != 8 or OBJECT.rels.get(INDEX):
      raise ValueError('expected an aligned conversion bias section without relocations')
  EXPECTED = ELF.sec_bytes(SI)
  PROVIDER_BYTES = OWNER.sec_bytes(OI)
  REVERSE_LARGER = len(PROVIDER_BYTES) > 16 and EXPECTED == UNSIGNED + SIGNED
  REVERSE_PAIR = PROVIDER_BYTES == SIGNED + UNSIGNED and EXPECTED == UNSIGNED + SIGNED
  if (len(NAMES) == 1 and EXPECTED not in (SIGNED, UNSIGNED)) or (len(NAMES) == 2 and EXPECTED != SIGNED + UNSIGNED and not (REVERSE_LARGER or REVERSE_PAIR)):
    raise ValueError('expected one exact conversion bias or the signed/unsigned pair')
  if PROVIDER_BYTES == SIGNED:
    OFFSETS = (0,)
  elif PROVIDER_BYTES == SIGNED + UNSIGNED:
    OFFSETS = (8, 0) if REVERSE_PAIR else (0, 8)
  else:
    OFFSETS = larger_provider_offsets(OWNER, OWNER_HEADERS, OWNER_ST, OWNER_CI, OI, NAMES, EXPECTED)
  EXTRA = [I for I,SECTION in enumerate(ELF.secs) if SECTION['size'] and HEADERS[I][2] & 2 and SECTION['name'] not in ('.text','.sdata2')]
  if EXTRA:
    if len(EXTRA) != 1 or len(NAMES) != 1 or EXPECTED != SIGNED or PROVIDER_BYTES != SIGNED:
      raise ValueError('consumer has unsupported runtime sections')
    if ELF.secs[EXTRA[0]]['name'] == '.data':
      consumer_jump_table(ELF,HEADERS,CI,EXTRA[0])
    elif ELF.secs[EXTRA[0]]['name'] == '.sbss2':
      consumer_zero_template(ELF,HEADERS,CI,EXTRA[0])
    else:
      raise ValueError('consumer has unsupported runtime sections')
  if set(NAMES) & {SYMBOL['name'] for SYMBOL in ELF.syms}:
    raise ValueError('bias name already exists in consumer')
  CONSTANTS = [I for I, SYMBOL in enumerate(ELF.syms) if SYMBOL['type'] == 1 and SYMBOL['shndx'] == SI]
  PROVIDER_CONSTANTS = [(I, SYMBOL) for I, SYMBOL in enumerate(OWNER.syms) if SYMBOL['type'] == 1 and SYMBOL['shndx'] == OI]
  if len(CONSTANTS) != len(NAMES):
    raise ValueError('missing unique consumer bias objects')
  for POSITION, NAME in enumerate(NAMES):
    ALIASES = [SYMBOL for SYMBOL in OWNER.syms if SYMBOL['name'] == NAME]
    if len(ALIASES) != 1:
      raise ValueError('missing unique strong provider alias')
    ALIAS = ALIASES[0]
    VALUE = ALIAS['value']
    if ALIAS['bind'] != 1 or ALIAS['type'] != 3 or ALIAS['shndx'] != OI or VALUE not in OFFSETS or ALIAS['size'] != 0 or PROVIDER_BYTES[VALUE:VALUE + 8] != EXPECTED[POSITION * 8:POSITION * 8 + 8] or (len(NAMES) == 2 and VALUE != OFFSETS[POSITION]):
      raise ValueError('provider alias must select a complete matching bias')
    ALIAS_INDEX = OWNER.syms.index(ALIAS)
    if struct.unpack_from('>I', OWNER.sec_bytes(OWNER_CI), 44 + 8 * ALIAS_INDEX)[0] != 8:
      raise ValueError('provider alias alignment must match the eight-byte bias object')
  if PROVIDER_BYTES in (SIGNED, SIGNED + UNSIGNED):
    if len(PROVIDER_CONSTANTS) != len(OFFSETS) or sorted((SYMBOL['value'], SYMBOL['size']) for I, SYMBOL in PROVIDER_CONSTANTS) != sorted((OFFSET, 8) for OFFSET in OFFSETS):
      raise ValueError('provider biases must partition the complete section')
    for PROVIDER_INDEX, SYMBOL in PROVIDER_CONSTANTS:
      PROVIDER_RECORD = OWNER.sec_bytes(OWNER_CI)[44 + 8 * PROVIDER_INDEX:52 + 8 * PROVIDER_INDEX]
      if SYMBOL['bind'] != 0 or struct.unpack_from('>I', PROVIDER_RECORD)[0] != 8 or not PROVIDER_RECORD[5] & 8:
        raise ValueError('every provider bias object must be local and explicitly retained')
  SECTION_SYMBOLS = [S for S in ELF.syms if S['shndx'] == SI and S['type'] == 3 and S['bind'] == 0 and S['value'] == 0 and S['size'] == 0]
  if len(SECTION_SYMBOLS) != 1 or len([S for S in ELF.syms if S['shndx'] == SI]) != len(NAMES) + 1:
    raise ValueError('consumer bias section has additional symbols or exports')
  COMMENT = ELF.sec_bytes(CI)
  SECTION_INDEX = ELF.syms.index(SECTION_SYMBOLS[0])
  if COMMENT[44 + 8 * SECTION_INDEX:52 + 8 * SECTION_INDEX] != struct.pack('>II', 8, 0):
    raise ValueError('consumer bias section symbol must have ordinary alignment and flags')
  for POSITION, INDEX in enumerate(CONSTANTS):
    SYMBOL = ELF.syms[INDEX]
    if SYMBOL['bind'] != 0 or not re.fullmatch(r'@\d+', SYMBOL['name']) or SYMBOL['value'] != POSITION * 8 or SYMBOL['size'] != 8 or COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', 8, 0):
      raise ValueError('bias must be an ordinary unforced anonymous local object')
  FIRST_GLOBAL = HEADERS[ST][7]
  if CONSTANTS != list(range(FIRST_GLOBAL - len(NAMES), FIRST_GLOBAL)) or not all(SYMBOL['bind'] == 0 for SYMBOL in ELF.syms[:FIRST_GLOBAL]) or not all(SYMBOL['bind'] != 0 for SYMBOL in ELF.syms[FIRST_GLOBAL:]):
    raise ValueError('biases must be the final local symbols in valid ELF order')
  TEXT, = ELF.sec_index('.text')
  USES = {INDEX: 0 for INDEX in CONSTANTS}
  for SECTION, RELOCATIONS in ELF.rels.items():
    for OFFSET, KIND, SYMINDEX, ADDEND in RELOCATIONS:
      if ELF.syms[SYMINDEX]['shndx'] != SI:
        continue
      if SYMINDEX not in USES or SECTION != TEXT or KIND != 109 or ADDEND != 0 or OFFSET < 0 or OFFSET % 4 or OFFSET + 4 > ELF.secs[TEXT]['size']:
        raise ValueError('bias has an unsupported reference')
      WORD = struct.unpack_from('>I', ELF.sec_bytes(TEXT), OFFSET)[0]
      if WORD >> 26 != 50 or (WORD >> 16) & 31 not in (0, 2):
        raise ValueError('bias reference must be an SDA21 double load')
      USES[SYMINDEX] += 1
  if not all(USES.values()):
    raise ValueError('bias has no observed load')
  SYMBOLS = bytearray(ELF.sec_bytes(ST))
  STRINGS = bytearray(ELF.sec_bytes(STR))
  for INDEX, NAME in zip(CONSTANTS, NAMES):
    struct.pack_into('>I', SYMBOLS, INDEX * 16, len(STRINGS))
    SYMBOLS[INDEX * 16 + 12] = 0x21
    STRINGS.extend(NAME.encode('ascii') + b'\0')
  HEADERS[ST][7] = CONSTANTS[0]
  write_sections(INPUT, ELF, HEADERS, {STR: STRINGS, ST: SYMBOLS}, OUTPUT)


def require_signed_alias(OWNER, COMMENT_INDEX, SECTION_INDEX, NAME):
  CANDIDATES = [(I, SYMBOL) for I, SYMBOL in enumerate(OWNER.syms) if SYMBOL['name'] == NAME]
  if len(CANDIDATES) != 1:
    raise ValueError('selected signed bias alias is missing or ambiguous')
  INDEX, SYMBOL = CANDIDATES[0]
  RECORD = OWNER.sec_bytes(COMMENT_INDEX)[44 + INDEX * 8:52 + INDEX * 8]
  if SYMBOL['bind'] != 1 or SYMBOL['type'] != 3 or SYMBOL['shndx'] != SECTION_INDEX or SYMBOL['size'] or RECORD != struct.pack('>II', 8, 0):
    raise ValueError('selected signed bias must be a strong constant-section alias with alignment8')


def import_half_signed(INPUT, OUTPUT, HALF_NAME, BIAS_NAME, PROVIDER):
  if not isinstance(HALF_NAME, str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', HALF_NAME) or not isinstance(BIAS_NAME, str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', BIAS_NAME) or HALF_NAME == BIAS_NAME:
    raise ValueError('expected distinct native-address half and signed bias names')
  if Path(PROVIDER).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()):
    raise ValueError('half/signed consumer cannot replace its provider')
  ELF, HEADERS, ST, CI, STR = read_object(INPUT)
  OWNER, OWNER_HEADERS, OWNER_ST, OWNER_CI, OWNER_STR = read_object(PROVIDER)
  INDICES = ELF.sec_index('.sdata2')
  OWNER_INDICES = OWNER.sec_index('.sdata2')
  TEXTS = ELF.sec_index('.text')
  if len(INDICES) != 1 or len(OWNER_INDICES) != 1 or len(TEXTS) != 1:
    raise ValueError('expected one consumer text and consumer/provider constant sections')
  SI, OI, TEXT = INDICES[0], OWNER_INDICES[0], TEXTS[0]
  for OBJECT, SECTION_HEADERS, INDEX in ((ELF, HEADERS, SI), (OWNER, OWNER_HEADERS, OI)):
    if OBJECT.secs[INDEX]['type'] != 1 or SECTION_HEADERS[INDEX][2] not in (2, 3) or OBJECT.secs[INDEX]['align'] != 8 or OBJECT.rels.get(INDEX):
      raise ValueError('half/signed profile requires ordinary aligned constant sections')
  if HEADERS[TEXT][1:3] != [1, 6] or ELF.secs[TEXT]['align'] != 4 or not ELF.secs[TEXT]['size'] or ELF.secs[TEXT]['size'] % 4:
    raise ValueError('half/signed text metadata differs')
  SIGNED = bytes.fromhex('4330000080000000')
  if ELF.sec_bytes(SI) != bytes.fromhex('3f00000000000000') + SIGNED:
    raise ValueError('expected half4, natural alignment and signed8 only')
  if any(S['size'] and HEADERS[I][2] & 2 and I not in (TEXT, SI) for I, S in enumerate(ELF.secs)) or any(S['type'] == 1 and S['shndx'] not in (0, SI) for S in ELF.syms):
    raise ValueError('half/signed consumer has additional runtime storage')
  larger_provider_offsets(OWNER, OWNER_HEADERS, OWNER_ST, OWNER_CI, OI, [BIAS_NAME], SIGNED)
  require_signed_alias(OWNER, OWNER_CI, OI, BIAS_NAME)
  CANDIDATES = [(I, S) for I, S in enumerate(OWNER.syms) if S['name'] == HALF_NAME]
  if len(CANDIDATES) != 1:
    raise ValueError('selected half alias is missing or ambiguous')
  ALIAS_INDEX, ALIAS = CANDIDATES[0]
  OWNER_COMMENT = OWNER.sec_bytes(OWNER_CI)
  OBJECTS = [(I, S) for I, S in enumerate(OWNER.syms) if S['type'] == 1 and S['bind'] == 0 and S['shndx'] == OI and S['value'] == ALIAS['value'] and S['size'] == 4]
  if ALIAS['bind'] != 1 or ALIAS['type'] != 3 or ALIAS['shndx'] != OI or ALIAS['size'] or len(OBJECTS) != 1 or OWNER_COMMENT[44 + 8 * ALIAS_INDEX:52 + 8 * ALIAS_INDEX] != struct.pack('>II', 4, 0):
    raise ValueError('selected half must be a strong constant-section alias with alignment4')
  INDEX, HALF = OBJECTS[0]
  if OWNER.sec_bytes(OI)[HALF['value']:HALF['value'] + 4] != bytes.fromhex('3f000000') or OWNER_COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', 4, 0x00080000):
    raise ValueError('selected half must be an exact complete retained local4 object')
  NAMES = [HALF_NAME, BIAS_NAME]
  if set(NAMES) & {S['name'] for S in ELF.syms}:
    raise ValueError('import name already exists in half/signed consumer')
  CONSTANTS = [I for I, S in enumerate(ELF.syms) if S['type'] == 1 and S['shndx'] == SI]
  SECTIONS = [I for I, S in enumerate(ELF.syms) if S['type'] == 3 and S['shndx'] == SI and S['bind'] == 0 and not S['value'] and not S['size']]
  if len(CONSTANTS) != 2 or len(SECTIONS) != 1 or len([S for S in ELF.syms if S['shndx'] == SI]) != 3:
    raise ValueError('half/signed consumer has additional constant symbols or exports')
  COMMENT = ELF.sec_bytes(CI)
  if COMMENT[44 + 8 * SECTIONS[0]:52 + 8 * SECTIONS[0]] != struct.pack('>II', 8, 0):
    raise ValueError('half/signed section record must have ordinary alignment and flags')
  for INDEX, OFFSET, SIZE in zip(CONSTANTS, (0, 8), (4, 8)):
    SYMBOL = ELF.syms[INDEX]
    if SYMBOL['bind'] != 0 or not re.fullmatch(r'@\d+', SYMBOL['name']) or SYMBOL['value'] != OFFSET or SYMBOL['size'] != SIZE or COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', SIZE, 0):
      raise ValueError('half/signed constants must be ordinary unforced anonymous objects')
  FIRST = HEADERS[ST][7]
  if ELF.secs[ST]['size'] != len(ELF.syms) * 16 or CONSTANTS != list(range(FIRST - 2, FIRST)) or not all(S['bind'] == 0 for S in ELF.syms[:FIRST]) or not all(S['bind'] != 0 for S in ELF.syms[FIRST:]):
    raise ValueError('half/signed constants must be the final two local symbols')
  USES = {INDEX: 0 for INDEX in CONSTANTS}
  for SECTION, RELOCATIONS in ELF.rels.items():
    for OFFSET, KIND, SYMINDEX, ADDEND in RELOCATIONS:
      if ELF.syms[SYMINDEX]['shndx'] != SI:
        continue
      if SYMINDEX not in USES or SECTION != TEXT or KIND != 109 or ADDEND or OFFSET < 0 or OFFSET % 4 or OFFSET + 4 > ELF.secs[TEXT]['size']:
        raise ValueError('half/signed object has an unsupported reference')
      WORD = struct.unpack_from('>I', ELF.sec_bytes(TEXT), OFFSET)[0]
      OPCODE = 48 if SYMINDEX == CONSTANTS[0] else 50
      if WORD >> 26 != OPCODE or (WORD >> 16) & 31 not in (0, 2) or WORD & 0xFFFF:
        raise ValueError('half/signed objects require direct SDA21 float/double loads')
      USES[SYMINDEX] += 1
  if not all(USES.values()):
    raise ValueError('half/signed object lacks an observed load')
  SYMBOLS = bytearray(ELF.sec_bytes(ST))
  STRINGS = bytearray(ELF.sec_bytes(STR))
  for INDEX, NAME in zip(CONSTANTS, NAMES):
    struct.pack_into('>I', SYMBOLS, INDEX * 16, len(STRINGS))
    SYMBOLS[INDEX * 16 + 12] = 0x21
    STRINGS.extend(NAME.encode('ascii') + b'\0')
  HEADERS[ST][7] = CONSTANTS[0]
  write_sections(INPUT, ELF, HEADERS, {STR: STRINGS, ST: SYMBOLS}, OUTPUT)


def import_zero_signed(INPUT, OUTPUT, ZERO_NAME, BIAS_NAME, PROVIDER):
  if not isinstance(ZERO_NAME, str) or not re.fullmatch(r'POOL_ZERO_[0-9A-F]{8}', ZERO_NAME) or not isinstance(BIAS_NAME, str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', BIAS_NAME):
    raise ValueError('expected address-based zero and signed bias names')
  if Path(PROVIDER).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()):
    raise ValueError('zero/signed consumer cannot replace its provider')
  ELF, HEADERS, ST, CI, STR = read_object(INPUT)
  OWNER, OWNER_HEADERS, OWNER_ST, OWNER_CI, OWNER_STR = read_object(PROVIDER)
  INDICES = ELF.sec_index('.sdata2')
  OWNER_INDICES = OWNER.sec_index('.sdata2')
  TEXTS = ELF.sec_index('.text')
  if len(INDICES) != 1 or len(OWNER_INDICES) != 1 or len(TEXTS) != 1:
    raise ValueError('expected one consumer text and consumer/provider constant sections')
  SI, OI, TEXT = INDICES[0], OWNER_INDICES[0], TEXTS[0]
  for OBJECT, SECTION_HEADERS, INDEX in ((ELF, HEADERS, SI), (OWNER, OWNER_HEADERS, OI)):
    if OBJECT.secs[INDEX]['type'] != 1 or SECTION_HEADERS[INDEX][2] not in (2, 3) or OBJECT.secs[INDEX]['align'] != 8 or OBJECT.rels.get(INDEX):
      raise ValueError('zero/signed profile requires ordinary aligned constant sections')
  SIGNED = bytes.fromhex('4330000080000000')
  if ELF.sec_bytes(SI) != bytes(8) + SIGNED:
    raise ValueError('expected zero4, natural alignment and signed8 only')
  if any(S['size'] and HEADERS[I][2] & 2 and I not in (TEXT, SI) for I, S in enumerate(ELF.secs)):
    raise ValueError('zero/signed consumer has additional runtime sections')
  larger_provider_offsets(OWNER, OWNER_HEADERS, OWNER_ST, OWNER_CI, OI, [BIAS_NAME], SIGNED)
  require_signed_alias(OWNER, OWNER_CI, OI, BIAS_NAME)
  ALIASES = [S for S in OWNER.syms if S['name'] == ZERO_NAME]
  if len(ALIASES) != 1:
    raise ValueError('missing unique zero provider alias')
  ALIAS = ALIASES[0]
  OBJECTS = [(I, S) for I, S in enumerate(OWNER.syms) if S['type'] == 1 and S['shndx'] == OI and S['value'] == ALIAS['value'] and S['size'] == 4 and S['bind'] == 0]
  if ALIAS['bind'] != 1 or ALIAS['type'] != 3 or ALIAS['shndx'] != OI or ALIAS['size'] or len(OBJECTS) != 1:
    raise ValueError('zero alias must select a strong complete local4 object')
  INDEX, ZERO = OBJECTS[0]
  OWNER_COMMENT = OWNER.sec_bytes(OWNER_CI)
  ALIAS_INDEX = OWNER.syms.index(ALIAS)
  if OWNER.sec_bytes(OI)[ZERO['value']:ZERO['value'] + 4] != bytes(4) or OWNER_COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', 4, 0x00080000) or OWNER_COMMENT[44 + 8 * ALIAS_INDEX:52 + 8 * ALIAS_INDEX] != struct.pack('>II', 4, 0):
    raise ValueError('zero object must be exact, aligned and explicitly retained')
  NAMES = [ZERO_NAME, BIAS_NAME]
  if set(NAMES) & {S['name'] for S in ELF.syms}:
    raise ValueError('import name already exists in zero/signed consumer')
  CONSTANTS = [I for I, S in enumerate(ELF.syms) if S['type'] == 1 and S['shndx'] == SI]
  SECTIONS = [I for I, S in enumerate(ELF.syms) if S['type'] == 3 and S['shndx'] == SI and S['bind'] == 0 and not S['value'] and not S['size']]
  if len(CONSTANTS) != 2 or len(SECTIONS) != 1 or len([S for S in ELF.syms if S['shndx'] == SI]) != 3:
    raise ValueError('zero/signed consumer has additional constant symbols or exports')
  COMMENT = ELF.sec_bytes(CI)
  if COMMENT[44 + 8 * SECTIONS[0]:52 + 8 * SECTIONS[0]] != struct.pack('>II', 8, 0):
    raise ValueError('zero/signed section record must have ordinary alignment and flags')
  for INDEX, OFFSET, SIZE in zip(CONSTANTS, (0, 8), (4, 8)):
    SYMBOL = ELF.syms[INDEX]
    if SYMBOL['bind'] != 0 or not re.fullmatch(r'@\d+', SYMBOL['name']) or SYMBOL['value'] != OFFSET or SYMBOL['size'] != SIZE or COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', SIZE, 0):
      raise ValueError('zero/signed constants must be ordinary unforced anonymous objects')
  FIRST = HEADERS[ST][7]
  if ELF.secs[ST]['size'] != len(ELF.syms) * 16 or CONSTANTS != list(range(FIRST - 2, FIRST)) or not all(S['bind'] == 0 for S in ELF.syms[:FIRST]) or not all(S['bind'] != 0 for S in ELF.syms[FIRST:]):
    raise ValueError('zero/signed constants must be the final two local symbols')
  USES = {INDEX: 0 for INDEX in CONSTANTS}
  for SECTION, RELOCATIONS in ELF.rels.items():
    for OFFSET, KIND, SYMINDEX, ADDEND in RELOCATIONS:
      if ELF.syms[SYMINDEX]['shndx'] != SI:
        continue
      if SYMINDEX not in USES or SECTION != TEXT or KIND != 109 or ADDEND or OFFSET < 0 or OFFSET % 4 or OFFSET + 4 > ELF.secs[TEXT]['size']:
        raise ValueError('zero/signed object has an unsupported reference')
      WORD = struct.unpack_from('>I', ELF.sec_bytes(TEXT), OFFSET)[0]
      OPCODE = 48 if SYMINDEX == CONSTANTS[0] else 50
      if WORD >> 26 != OPCODE or (WORD >> 16) & 31 not in (0, 2):
        raise ValueError('zero/signed objects require direct SDA21 float/double loads')
      USES[SYMINDEX] += 1
  if not all(USES.values()):
    raise ValueError('zero/signed object lacks an observed load')
  SYMBOLS = bytearray(ELF.sec_bytes(ST))
  STRINGS = bytearray(ELF.sec_bytes(STR))
  for INDEX, NAME in zip(CONSTANTS, NAMES):
    struct.pack_into('>I', SYMBOLS, INDEX * 16, len(STRINGS))
    SYMBOLS[INDEX * 16 + 12] = 0x21
    STRINGS.extend(NAME.encode('ascii') + b'\0')
  HEADERS[ST][7] = CONSTANTS[0]
  write_sections(INPUT, ELF, HEADERS, {STR: STRINGS, ST: SYMBOLS}, OUTPUT)


def import_one_zero_signed(INPUT, OUTPUT, ONE_NAME, ZERO_NAME, BIAS_NAME, PROVIDER):
  if not isinstance(ONE_NAME, str) or not re.fullmatch(r'POOL_ONE_[0-9A-F]{8}', ONE_NAME) or not isinstance(ZERO_NAME, str) or not re.fullmatch(r'POOL_ZERO_[0-9A-F]{8}', ZERO_NAME) or not isinstance(BIAS_NAME, str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', BIAS_NAME):
    raise ValueError('expected address-based one, zero and signed bias names')
  if ONE_NAME == BIAS_NAME:
    raise ValueError('one and signed bias names must differ')
  if Path(PROVIDER).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()):
    raise ValueError('one/zero/signed consumer cannot replace its provider')
  ELF, HEADERS, ST, CI, STR = read_object(INPUT)
  OWNER, OWNER_HEADERS, OWNER_ST, OWNER_CI, OWNER_STR = read_object(PROVIDER)
  INDICES = ELF.sec_index('.sdata2')
  OWNER_INDICES = OWNER.sec_index('.sdata2')
  TEXTS = ELF.sec_index('.text')
  if len(INDICES) != 1 or len(OWNER_INDICES) != 1 or len(TEXTS) != 1:
    raise ValueError('expected one consumer text and consumer/provider constant sections')
  SI, OI, TEXT = INDICES[0], OWNER_INDICES[0], TEXTS[0]
  for OBJECT, SECTION_HEADERS, INDEX in ((ELF, HEADERS, SI), (OWNER, OWNER_HEADERS, OI)):
    if OBJECT.secs[INDEX]['type'] != 1 or SECTION_HEADERS[INDEX][2] not in (2, 3) or OBJECT.secs[INDEX]['align'] != 8 or OBJECT.rels.get(INDEX):
      raise ValueError('one/zero/signed profile requires ordinary aligned constant sections')
  if HEADERS[TEXT][1:3] != [1, 6] or ELF.secs[TEXT]['align'] != 4 or not ELF.secs[TEXT]['size'] or ELF.secs[TEXT]['size'] % 4:
    raise ValueError('one/zero/signed text metadata differs')
  SIGNED = bytes.fromhex('4330000080000000')
  if ELF.sec_bytes(SI) != bytes.fromhex('3f80000000000000') + SIGNED:
    raise ValueError('expected one4, zero4 and signed8 only')
  if any(S['size'] and HEADERS[I][2] & 2 and I not in (TEXT, SI) for I, S in enumerate(ELF.secs)):
    raise ValueError('one/zero/signed consumer has additional runtime sections')
  larger_provider_offsets(OWNER, OWNER_HEADERS, OWNER_ST, OWNER_CI, OI, [BIAS_NAME], SIGNED)
  require_signed_alias(OWNER, OWNER_CI, OI, BIAS_NAME)
  OWNER_COMMENT = OWNER.sec_bytes(OWNER_CI)
  for NAME, EXPECTED in [(ONE_NAME, bytes.fromhex('3f800000')), (ZERO_NAME, bytes(4))]:
    ALIASES = [S for S in OWNER.syms if S['name'] == NAME]
    if len(ALIASES) != 1:
      raise ValueError('missing unique scalar provider alias')
    ALIAS = ALIASES[0]
    OBJECTS = [(I, S) for I, S in enumerate(OWNER.syms) if S['type'] == 1 and S['shndx'] == OI and S['value'] == ALIAS['value'] and S['size'] == 4 and S['bind'] == 0]
    if ALIAS['bind'] != 1 or ALIAS['type'] != 3 or ALIAS['shndx'] != OI or ALIAS['size'] or len(OBJECTS) != 1:
      raise ValueError('scalar alias must select a strong complete local4 object')
    INDEX, SCALAR = OBJECTS[0]
    ALIAS_INDEX = OWNER.syms.index(ALIAS)
    if OWNER.sec_bytes(OI)[SCALAR['value']:SCALAR['value'] + 4] != EXPECTED or OWNER_COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', 4, 0x00080000) or OWNER_COMMENT[44 + 8 * ALIAS_INDEX:52 + 8 * ALIAS_INDEX] != struct.pack('>II', 4, 0):
      raise ValueError('scalar object must be exact, aligned and explicitly retained')
  NAMES = [ONE_NAME, ZERO_NAME, BIAS_NAME]
  if set(NAMES) & {S['name'] for S in ELF.syms}:
    raise ValueError('import name already exists in one/zero/signed consumer')
  CONSTANTS = [I for I, S in enumerate(ELF.syms) if S['type'] == 1 and S['shndx'] == SI]
  SECTIONS = [I for I, S in enumerate(ELF.syms) if S['type'] == 3 and S['shndx'] == SI and S['bind'] == 0 and not S['value'] and not S['size']]
  if len(CONSTANTS) != 3 or len(SECTIONS) != 1 or len([S for S in ELF.syms if S['shndx'] == SI]) != 4:
    raise ValueError('one/zero/signed consumer has additional constant symbols or exports')
  COMMENT = ELF.sec_bytes(CI)
  if COMMENT[44 + 8 * SECTIONS[0]:52 + 8 * SECTIONS[0]] != struct.pack('>II', 8, 0):
    raise ValueError('one/zero/signed section record must have ordinary alignment and flags')
  for INDEX, OFFSET, SIZE in zip(CONSTANTS, (0, 4, 8), (4, 4, 8)):
    SYMBOL = ELF.syms[INDEX]
    if SYMBOL['bind'] != 0 or not re.fullmatch(r'@\d+', SYMBOL['name']) or SYMBOL['value'] != OFFSET or SYMBOL['size'] != SIZE or COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', SIZE, 0):
      raise ValueError('one/zero/signed constants must be ordinary unforced anonymous objects')
  FIRST = HEADERS[ST][7]
  if ELF.secs[ST]['size'] != len(ELF.syms) * 16 or CONSTANTS != list(range(FIRST - 3, FIRST)) or not all(S['bind'] == 0 for S in ELF.syms[:FIRST]) or not all(S['bind'] != 0 for S in ELF.syms[FIRST:]):
    raise ValueError('one/zero/signed constants must be the final three local symbols')
  USES = {INDEX: 0 for INDEX in CONSTANTS}
  for SECTION, RELOCATIONS in ELF.rels.items():
    for OFFSET, KIND, SYMINDEX, ADDEND in RELOCATIONS:
      if ELF.syms[SYMINDEX]['shndx'] != SI:
        continue
      if SYMINDEX not in USES or SECTION != TEXT or KIND != 109 or ADDEND or OFFSET < 0 or OFFSET % 4 or OFFSET + 4 > ELF.secs[TEXT]['size']:
        raise ValueError('one/zero/signed object has an unsupported reference')
      WORD = struct.unpack_from('>I', ELF.sec_bytes(TEXT), OFFSET)[0]
      OPCODE = 50 if SYMINDEX == CONSTANTS[-1] else 48
      if WORD >> 26 != OPCODE or (WORD >> 16) & 31 not in (0, 2) or WORD & 0xFFFF:
        raise ValueError('one/zero/signed objects require direct SDA21 float/double loads')
      USES[SYMINDEX] += 1
  if not all(USES.values()):
    raise ValueError('one/zero/signed object lacks an observed load')
  SYMBOLS = bytearray(ELF.sec_bytes(ST))
  STRINGS = bytearray(ELF.sec_bytes(STR))
  for INDEX, NAME in zip(CONSTANTS, NAMES):
    struct.pack_into('>I', SYMBOLS, INDEX * 16, len(STRINGS))
    SYMBOLS[INDEX * 16 + 12] = 0x21
    STRINGS.extend(NAME.encode('ascii') + b'\0')
  HEADERS[ST][7] = CONSTANTS[0]
  write_sections(INPUT, ELF, HEADERS, {STR: STRINGS, ST: SYMBOLS}, OUTPUT)


def import_half_unsigned_signed(INPUT, OUTPUT, HALF_NAME, UNSIGNED_NAME, BIAS_NAME, PROVIDER):
  if not isinstance(HALF_NAME, str) or not re.fullmatch(r'POOL_HALF_[0-9A-F]{8}', HALF_NAME) or not isinstance(UNSIGNED_NAME, str) or not re.fullmatch(r'POOL_UNSIGNED_[0-9A-F]{8}', UNSIGNED_NAME) or not isinstance(BIAS_NAME, str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', BIAS_NAME):
    raise ValueError('expected address-based half, unsigned and signed bias names')
  if Path(PROVIDER).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()):
    raise ValueError('half/unsigned/signed consumer cannot replace its provider')
  ELF, HEADERS, ST, CI, STR = read_object(INPUT)
  OWNER, OWNER_HEADERS, OWNER_ST, OWNER_CI, OWNER_STR = read_object(PROVIDER)
  INDICES = ELF.sec_index('.sdata2')
  OWNER_INDICES = OWNER.sec_index('.sdata2')
  TEXTS = ELF.sec_index('.text')
  if len(INDICES) != 1 or len(OWNER_INDICES) != 1 or len(TEXTS) != 1:
    raise ValueError('expected one consumer text and consumer/provider constant sections')
  SI, OI, TEXT = INDICES[0], OWNER_INDICES[0], TEXTS[0]
  for OBJECT, SECTION_HEADERS, INDEX in ((ELF, HEADERS, SI), (OWNER, OWNER_HEADERS, OI)):
    if OBJECT.secs[INDEX]['type'] != 1 or SECTION_HEADERS[INDEX][2] not in (2, 3) or OBJECT.secs[INDEX]['align'] != 8 or OBJECT.rels.get(INDEX):
      raise ValueError('half/unsigned/signed profile requires ordinary aligned constant sections')
  if HEADERS[TEXT][1:3] != [1, 6] or ELF.secs[TEXT]['align'] != 4 or not ELF.secs[TEXT]['size'] or ELF.secs[TEXT]['size'] % 4:
    raise ValueError('half/unsigned/signed text metadata differs')
  SIGNED = bytes.fromhex('4330000080000000')
  if ELF.sec_bytes(SI) != bytes.fromhex('3f000000000000004330000000000000') + SIGNED:
    raise ValueError('expected half4, natural alignment, unsigned8 and signed8 only')
  if any(S['size'] and HEADERS[I][2] & 2 and I not in (TEXT, SI) for I, S in enumerate(ELF.secs)):
    raise ValueError('half/unsigned/signed consumer has additional runtime sections')
  larger_provider_offsets(OWNER, OWNER_HEADERS, OWNER_ST, OWNER_CI, OI, [BIAS_NAME], SIGNED)
  require_signed_alias(OWNER, OWNER_CI, OI, BIAS_NAME)
  OWNER_COMMENT = OWNER.sec_bytes(OWNER_CI)
  for NAME, EXPECTED in [(HALF_NAME, bytes.fromhex('3f000000')), (UNSIGNED_NAME, bytes.fromhex('4330000000000000'))]:
    SIZE = len(EXPECTED)
    ALIASES = [S for S in OWNER.syms if S['name'] == NAME]
    if len(ALIASES) != 1:
      raise ValueError('missing unique scalar provider alias')
    ALIAS = ALIASES[0]
    OBJECTS = [(I, S) for I, S in enumerate(OWNER.syms) if S['type'] == 1 and S['shndx'] == OI and S['value'] == ALIAS['value'] and S['size'] == SIZE and S['bind'] == 0]
    if ALIAS['bind'] != 1 or ALIAS['type'] != 3 or ALIAS['shndx'] != OI or ALIAS['size'] or len(OBJECTS) != 1:
      raise ValueError('scalar alias must select a strong complete local scalar/bias object')
    INDEX, SCALAR = OBJECTS[0]
    ALIAS_INDEX = OWNER.syms.index(ALIAS)
    if OWNER.sec_bytes(OI)[SCALAR['value']:SCALAR['value'] + SIZE] != EXPECTED or OWNER_COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', SIZE, 0x00080000) or OWNER_COMMENT[44 + 8 * ALIAS_INDEX:52 + 8 * ALIAS_INDEX] != struct.pack('>II', SIZE, 0):
      raise ValueError('scalar object must be exact, aligned and explicitly retained')
  NAMES = [HALF_NAME, UNSIGNED_NAME, BIAS_NAME]
  if set(NAMES) & {S['name'] for S in ELF.syms}:
    raise ValueError('import name already exists in half/unsigned/signed consumer')
  CONSTANTS = [I for I, S in enumerate(ELF.syms) if S['type'] == 1 and S['shndx'] == SI]
  SECTIONS = [I for I, S in enumerate(ELF.syms) if S['type'] == 3 and S['shndx'] == SI and S['bind'] == 0 and not S['value'] and not S['size']]
  if len(CONSTANTS) != 3 or len(SECTIONS) != 1 or len([S for S in ELF.syms if S['shndx'] == SI]) != 4:
    raise ValueError('half/unsigned/signed consumer has additional constant symbols or exports')
  COMMENT = ELF.sec_bytes(CI)
  if COMMENT[44 + 8 * SECTIONS[0]:52 + 8 * SECTIONS[0]] != struct.pack('>II', 8, 0):
    raise ValueError('half/unsigned/signed section record must have ordinary alignment and flags')
  for INDEX, OFFSET, SIZE in zip(CONSTANTS, (0, 8, 16), (4, 8, 8)):
    SYMBOL = ELF.syms[INDEX]
    if SYMBOL['bind'] != 0 or not re.fullmatch(r'@\d+', SYMBOL['name']) or SYMBOL['value'] != OFFSET or SYMBOL['size'] != SIZE or COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', SIZE, 0):
      raise ValueError('half/unsigned/signed constants must be ordinary unforced anonymous objects')
  FIRST = HEADERS[ST][7]
  if ELF.secs[ST]['size'] != len(ELF.syms) * 16 or CONSTANTS != list(range(FIRST - 3, FIRST)) or not all(S['bind'] == 0 for S in ELF.syms[:FIRST]) or not all(S['bind'] != 0 for S in ELF.syms[FIRST:]):
    raise ValueError('half/unsigned/signed constants must be the final three local symbols')
  USES = {INDEX: 0 for INDEX in CONSTANTS}
  for SECTION, RELOCATIONS in ELF.rels.items():
    for OFFSET, KIND, SYMINDEX, ADDEND in RELOCATIONS:
      if ELF.syms[SYMINDEX]['shndx'] != SI:
        continue
      if SYMINDEX not in USES or SECTION != TEXT or KIND != 109 or ADDEND or OFFSET < 0 or OFFSET % 4 or OFFSET + 4 > ELF.secs[TEXT]['size']:
        raise ValueError('half/unsigned/signed object has an unsupported reference')
      WORD = struct.unpack_from('>I', ELF.sec_bytes(TEXT), OFFSET)[0]
      OPCODE = 48 if SYMINDEX == CONSTANTS[0] else 50
      if WORD >> 26 != OPCODE or (WORD >> 16) & 31 not in (0, 2) or WORD & 0xFFFF:
        raise ValueError('half/unsigned/signed objects require direct SDA21 float/double loads')
      USES[SYMINDEX] += 1
  if not all(USES.values()):
    raise ValueError('half/unsigned/signed object lacks an observed load')
  SYMBOLS = bytearray(ELF.sec_bytes(ST))
  STRINGS = bytearray(ELF.sec_bytes(STR))
  for INDEX, NAME in zip(CONSTANTS, NAMES):
    struct.pack_into('>I', SYMBOLS, INDEX * 16, len(STRINGS))
    SYMBOLS[INDEX * 16 + 12] = 0x21
    STRINGS.extend(NAME.encode('ascii') + b'\0')
  HEADERS[ST][7] = CONSTANTS[0]
  write_sections(INPUT, ELF, HEADERS, {STR: STRINGS, ST: SYMBOLS}, OUTPUT)


def import_joint_table_bias(INPUT, OUTPUT, TABLE_NAME, BIAS_NAME, PROVIDER):
  if not isinstance(TABLE_NAME, str) or not re.fullmatch(r'jumptable_[0-9A-F]{8}', TABLE_NAME) or not isinstance(BIAS_NAME, str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', BIAS_NAME):
    raise ValueError('expected native table and bias names')
  if Path(PROVIDER).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()):
    raise ValueError('joint provider must differ from consumer and output')
  ELF, HEADERS, ST, CI, STR = read_object(INPUT)
  OWNER, OH, OST, OCI, OSTR = read_object(PROVIDER)
  INDICES = {}
  for NAME in ('.text', '.data', '.sdata2'):
    ROWS = ELF.sec_index(NAME)
    if len(ROWS) != 1:
      raise ValueError('joint consumer requires text, data and signed bias sections')
    INDICES[NAME] = ROWS[0]
  TI, DI, SI = [INDICES[NAME] for NAME in ('.text', '.data', '.sdata2')]
  if any(SECTION['size'] and HEADERS[INDEX][2] & 2 and INDEX not in (TI, DI, SI) for INDEX, SECTION in enumerate(ELF.secs)):
    raise ValueError('joint consumer has unsupported runtime sections')
  if HEADERS[TI][1:3] != [1, 6] or ELF.secs[TI]['align'] != 4 or not ELF.secs[TI]['size'] or ELF.secs[TI]['size'] % 4:
    raise ValueError('joint consumer text metadata differs')
  SIGNED = bytes.fromhex('4330000080000000')
  if HEADERS[DI][1:3] != [1, 3] or ELF.secs[DI]['align'] != 8 or ELF.sec_bytes(DI) != bytes(36):
    raise ValueError('joint consumer requires one zero-placeholder36-byte table')
  if HEADERS[SI][1] != 1 or HEADERS[SI][2] not in (2, 3) or ELF.secs[SI]['align'] != 8 or ELF.sec_bytes(SI) != SIGNED or ELF.rels.get(SI):
    raise ValueError('joint consumer requires one exact signed8 bias')
  COMMENT = ELF.sec_bytes(CI)
  SUFFIX = []
  for SECTION, SIZE, ALIGN in [(DI, 36, 4), (SI, 8, 8)]:
    SYMBOLS = [(INDEX, SYMBOL) for INDEX, SYMBOL in enumerate(ELF.syms) if SYMBOL['shndx'] == SECTION]
    OBJECTS = [(INDEX, SYMBOL) for INDEX, SYMBOL in SYMBOLS if SYMBOL['type'] == 1]
    SECTIONS = [(INDEX, SYMBOL) for INDEX, SYMBOL in SYMBOLS if SYMBOL['type'] == 3]
    if len(SYMBOLS) != 2 or len(OBJECTS) != 1 or len(SECTIONS) != 1:
      raise ValueError('joint section must contain one complete object and one local section')
    INDEX, SYMBOL = OBJECTS[0]
    SECTION_INDEX, SECTION_SYMBOL = SECTIONS[0]
    if SYMBOL['bind'] != 0 or not re.fullmatch(r'@\d+', SYMBOL['name']) or SYMBOL['value'] or SYMBOL['size'] != SIZE or COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', ALIGN, 0):
      raise ValueError('joint objects must be ordinary unforced anonymous locals')
    if SECTION_SYMBOL['bind'] != 0 or SECTION_SYMBOL['value'] or SECTION_SYMBOL['size'] or COMMENT[44 + 8 * SECTION_INDEX:52 + 8 * SECTION_INDEX] != struct.pack('>II', 8, 0):
      raise ValueError('joint section metadata differs')
    SUFFIX.append(INDEX)
  FIRST = HEADERS[ST][7]
  if not 2 <= FIRST <= len(ELF.syms) or SUFFIX != [FIRST - 2, FIRST - 1] or not all(SYMBOL['bind'] == 0 for SYMBOL in ELF.syms[:FIRST]) or not all(SYMBOL['bind'] in (1, 2) for SYMBOL in ELF.syms[FIRST:]):
    raise ValueError('joint table and bias must be the final two locals in order')
  TABLE_INDEX, BIAS_INDEX = SUFFIX
  FUNCTIONS = [(INDEX, SYMBOL) for INDEX, SYMBOL in enumerate(ELF.syms) if SYMBOL['type'] == 2 and SYMBOL['shndx'] not in (0, 0xFFF1) and SYMBOL['size']]
  if len(FUNCTIONS) != 1:
    raise ValueError('joint consumer requires one complete function')
  FUNCTION_INDEX, FUNCTION = FUNCTIONS[0]
  if FUNCTION['shndx'] != TI or FUNCTION['bind'] != 1 or not game_function(FUNCTION['name']) or FUNCTION['value'] or FUNCTION['size'] != ELF.secs[TI]['size'] or COMMENT[44 + 8 * FUNCTION_INDEX:52 + 8 * FUNCTION_INDEX] != struct.pack('>II', 4, 0):
    raise ValueError('joint consumer function must be complete ordinary global')
  EXPECTED = []
  TABLE_RELS = ELF.rels.get(DI, [])
  if len(TABLE_RELS) != 9 or sorted(ROW[0] for ROW in TABLE_RELS) != list(range(0, 36, 4)):
    raise ValueError('joint table requires exactly nine complete pointers')
  for OFFSET, KIND, INDEX, ADDEND in TABLE_RELS:
    if KIND != 1 or INDEX != FUNCTION_INDEX or ADDEND < 0 or ADDEND % 4 or ADDEND >= FUNCTION['size']:
      raise ValueError('joint table pointer leaves its sole function')
    EXPECTED.append((OFFSET, KIND, FUNCTION['name'], ADDEND))
  USES = []
  BIAS_USES = 0
  for SECTION, ROWS in ELF.rels.items():
    for OFFSET, KIND, INDEX, ADDEND in ROWS:
      if ELF.syms[INDEX]['shndx'] == DI:
        if SECTION != TI or INDEX != TABLE_INDEX or KIND not in (4, 6) or ADDEND or OFFSET < 2 or OFFSET % 4 != 2 or OFFSET + 2 > ELF.secs[TI]['size']:
          raise ValueError('joint table has an unsupported reference or escape')
        USES.append((OFFSET & ~3, KIND))
      if ELF.syms[INDEX]['shndx'] == SI:
        if SECTION != TI or INDEX != BIAS_INDEX or KIND != 109 or ADDEND or OFFSET < 0 or OFFSET % 4 or OFFSET + 4 > ELF.secs[TI]['size']:
          raise ValueError('joint bias has an unsupported reference')
        WORD = struct.unpack_from('>I', ELF.sec_bytes(TI), OFFSET)[0]
        if WORD >> 26 != 50 or (WORD >> 16) & 31 not in (0, 2) or WORD & 0xFFFF:
          raise ValueError('joint bias reference must be a direct SDA21 double load')
        BIAS_USES += 1
  if not BIAS_USES or len(USES) != 2 or sorted(KIND for OFFSET, KIND in USES) != [4, 6]:
    raise ValueError('joint table and bias loads are missing or duplicated')
  HIGH, = [OFFSET for OFFSET, KIND in USES if KIND == 6]
  LOW, = [OFFSET for OFFSET, KIND in USES if KIND == 4]
  if LOW != HIGH + 8 or HIGH < 16 or HIGH + 24 > ELF.secs[TI]['size']:
    raise ValueError('joint dispatcher extent differs')
  WORDS = struct.unpack_from('>10I', ELF.sec_bytes(TI), HIGH - 16)
  if WORDS[:3] != (0x28000008, 0x7F9C0774, 0x7F7B0774) or WORDS[3] & 0xFFFF0000 != 0x41810000 or WORDS[3] & 3 or WORDS[4] != 0x3C600000 or WORDS[5] != 0x5400103A or WORDS[6] != 0x38630000 or WORDS[7:] != (0x7C03002E, 0x7C0903A6, 0x4E800420):
    raise ValueError('expected the joint nine-case r3/r0 dispatcher')
  DELTA = WORDS[3] & 0xFFFC
  if DELTA & 0x8000:
    DELTA -= 0x10000
  if not HIGH + 24 <= HIGH - 4 + DELTA < FUNCTION['size']:
    raise ValueError('joint default must bypass dispatcher within its function')
  DATA_SECTIONS = OWNER.sec_index('.data')
  SDA_SECTIONS = OWNER.sec_index('.sdata2')
  if len(DATA_SECTIONS) != 1 or len(SDA_SECTIONS) != 1:
    raise ValueError('joint provider requires data and signed bias pools')
  OD, OS = DATA_SECTIONS[0], SDA_SECTIONS[0]
  DATA = OWNER.sec_bytes(OD)
  if OH[OD][1:3] != [1, 3] or OWNER.secs[OD]['align'] != 8 or len(DATA) != 176:
    raise ValueError('joint provider requires the complete176-byte data pool')
  OWNER_COMMENT = OWNER.sec_bytes(OCI)
  OBJECTS = sorted([(INDEX, SYMBOL) for INDEX, SYMBOL in enumerate(OWNER.syms) if SYMBOL['shndx'] == OD and SYMBOL['type'] == 1], key=lambda ROW: ROW[1]['value'])
  if [(SYMBOL['value'], SYMBOL['size']) for INDEX, SYMBOL in OBJECTS] != [(0, 40), (40, 28), (68, 36), (104, 36), (140, 36)]:
    raise ValueError('joint provider five complete objects must partition its data')
  for INDEX, SYMBOL in OBJECTS:
    if SYMBOL['bind'] not in (0, 1) or OWNER_COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', 4, 0x80000):
      raise ValueError('all five joint provider data objects must be retained')
  SECTION_SYMBOLS = [(INDEX, SYMBOL) for INDEX, SYMBOL in enumerate(OWNER.syms) if SYMBOL['shndx'] == OD and SYMBOL['type'] == 3]
  if len(SECTION_SYMBOLS) != 1 or len([SYMBOL for SYMBOL in OWNER.syms if SYMBOL['shndx'] == OD]) != 6:
    raise ValueError('joint provider data has unsupported symbols or exports')
  INDEX, SECTION = SECTION_SYMBOLS[0]
  if SECTION['bind'] or SECTION['value'] or SECTION['size'] or OWNER_COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', 8, 0):
    raise ValueError('joint provider data section metadata differs')
  SELECTED = [(INDEX, SYMBOL) for INDEX, SYMBOL in OBJECTS if SYMBOL['name'] == TABLE_NAME]
  if len(SELECTED) != 1 or len([SYMBOL for SYMBOL in OWNER.syms if SYMBOL['name'] == TABLE_NAME]) != 1:
    raise ValueError('joint provider selected table is missing or ambiguous')
  INDEX, TABLE = SELECTED[0]
  if TABLE['bind'] != 1 or TABLE['value'] != 68 or TABLE['size'] != 36 or DATA[68:104] != bytes(36):
    raise ValueError('joint provider selected strong table must be complete')
  ACTUAL = []
  for OFFSET, KIND, INDEX, ADDEND in OWNER.rels.get(OD, []):
    if OFFSET < 0 or OFFSET % 4 or OFFSET + 4 > len(DATA) or KIND != 1:
      raise ValueError('joint provider data relocation metadata differs')
    if 68 <= OFFSET < 104:
      SYMBOL = OWNER.syms[INDEX]
      if SYMBOL['shndx'] or SYMBOL['bind'] != 1 or SYMBOL['type'] != 0 or SYMBOL['value'] or SYMBOL['size']:
        raise ValueError('joint provider table must point into the external consumer')
      ACTUAL.append((OFFSET - 68, KIND, SYMBOL['name'], ADDEND))
  if sorted(ACTUAL) != sorted(EXPECTED):
    raise ValueError('joint provider table pointers differ from the consumer')
  if OH[OS][1] != 1 or OH[OS][2] not in (2, 3) or OWNER.secs[OS]['align'] != 8 or OWNER.rels.get(OS):
    raise ValueError('joint provider bias pool metadata differs')
  OFFSETS = larger_provider_offsets(OWNER, OH, OST, OCI, OS, [BIAS_NAME], SIGNED)
  ALIASES = [(INDEX, SYMBOL) for INDEX, SYMBOL in enumerate(OWNER.syms) if SYMBOL['name'] == BIAS_NAME]
  if len(ALIASES) != 1:
    raise ValueError('joint provider signed alias is missing or ambiguous')
  INDEX, ALIAS = ALIASES[0]
  if ALIAS['type'] != 3 or ALIAS['bind'] != 1 or ALIAS['shndx'] != OS or ALIAS['value'] not in OFFSETS or ALIAS['size'] or OWNER_COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', 8, 0):
    raise ValueError('joint provider signed alias metadata differs')
  if {TABLE_NAME, BIAS_NAME} & {SYMBOL['name'] for SYMBOL in ELF.syms}:
    raise ValueError('joint names already exist in consumer')
  SYMBOLS = bytearray(ELF.sec_bytes(ST))
  STRINGS = bytearray(ELF.sec_bytes(STR))
  for INDEX, NAME in zip(SUFFIX, [TABLE_NAME, BIAS_NAME]):
    struct.pack_into('>I', SYMBOLS, INDEX * 16, len(STRINGS))
    SYMBOLS[INDEX * 16 + 12] = 0x21
    STRINGS.extend(NAME.encode() + b'\0')
  HEADERS[ST][7] = TABLE_INDEX
  write_sections(INPUT, ELF, HEADERS, {STR: STRINGS, ST: SYMBOLS}, OUTPUT)


def import_jump_table(INPUT, OUTPUT, TABLE_NAME, FUNCTION_NAME, PROVIDER):
  if not isinstance(TABLE_NAME, str) or not re.fullmatch(r'jumptable_[0-9A-F]{8}', TABLE_NAME) or not isinstance(FUNCTION_NAME, str) or not game_function(FUNCTION_NAME):
    raise ValueError('expected native jump-table and primary-function names')
  if Path(PROVIDER).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()):
    raise ValueError('jump-table provider must differ from consumer and output')
  ELF, HEADERS, ST, CI, STR = read_object(INPUT)
  OWNER, OH, OST, OCI, OSTR = read_object(PROVIDER)
  for OBJECT, RH, RST in ((ELF, HEADERS, ST), (OWNER, OH, OST)):
    SYMBOL_BYTES = OBJECT.sec_bytes(RST)
    if any(SYMBOL_BYTES[16*I+13] for I in range(len(OBJECT.syms))):
      raise ValueError('jump-table symbols require ordinary default visibility')
    for H in RH:
      if H[1] == 4 and (H[2] or H[3] or H[5] % 12 or H[6] != RST or not 0 <= H[7] < len(OBJECT.secs) or H[8:] != [4, 12]):
        raise ValueError('jump-table relocation section metadata differs')
    for SI, ROWS in OBJECT.rels.items():
      if not 0 <= SI < len(OBJECT.secs):
        raise ValueError('jump-table relocation section index differs')
      if len({O & ~3 for O, K, J, A in ROWS}) != len(ROWS):
        raise ValueError('jump-table relocation fields overlap or repeat')
      for O, K, J, A in ROWS:
        WIDTH = 2 if K in (4, 5, 6) else 4
        if K not in (1, 4, 5, 6, 10, 109) or not 0 <= J < len(OBJECT.syms) or O < 0 or O % WIDTH or O+WIDTH > OBJECT.secs[SI]['size']:
          raise ValueError('jump-table relocation record is out of bounds or unsupported')
  TEXTS, DATAS = ELF.sec_index('.text'), ELF.sec_index('.data')
  if len(TEXTS) != 1 or len(DATAS) != 1:
    raise ValueError('jump-table consumer requires one text and data section')
  TI, DI = TEXTS[0], DATAS[0]
  if HEADERS[TI][1:3] != [1, 6] or ELF.secs[TI]['align'] != 4 or not ELF.secs[TI]['size'] or ELF.secs[TI]['size'] % 4:
    raise ValueError('jump-table consumer text metadata differs')
  TABLE_SIZE = ELF.secs[DI]['size']
  if TABLE_SIZE not in (32, 48, 212) or HEADERS[DI][1:3] != [1, 3] or ELF.secs[DI]['align'] != 8 or ELF.sec_bytes(DI) != bytes(TABLE_SIZE):
    raise ValueError('jump-table consumer requires an observed ordinary zero-placeholder 32/48/212-byte table')
  COUNT = TABLE_SIZE // 4
  if any(S['size'] and HEADERS[I][2] & 2 and I not in (TI, DI) for I, S in enumerate(ELF.secs)):
    raise ValueError('jump-table consumer has extra allocated storage')
  COMMENT = ELF.sec_bytes(CI)
  FIRST = HEADERS[ST][7]
  if not 1 < FIRST <= len(ELF.syms) or not all(S['bind'] == 0 for S in ELF.syms[:FIRST]) or not all(S['bind'] in (1, 2) for S in ELF.syms[FIRST:]):
    raise ValueError('jump-table consumer local/global symbol order differs')
  OBJECTS = [(I, S) for I, S in enumerate(ELF.syms) if S['shndx'] == DI and S['type'] == 1]
  SECTIONS = [(I, S) for I, S in enumerate(ELF.syms) if S['shndx'] == DI and S['type'] == 3]
  if len(OBJECTS) != 1 or len(SECTIONS) != 1 or len([S for S in ELF.syms if S['shndx'] == DI]) != 2:
    raise ValueError('jump-table consumer data must contain one complete object and local section only')
  TABLE_INDEX, TABLE = OBJECTS[0]
  SECTION_INDEX, SECTION = SECTIONS[0]
  if TABLE_INDEX != FIRST - 1 or TABLE['bind'] or not re.fullmatch(r'@\d+', TABLE['name']) or TABLE['value'] or TABLE['size'] != TABLE_SIZE or COMMENT[44+8*TABLE_INDEX:52+8*TABLE_INDEX] != struct.pack('>II', 4, 0):
    raise ValueError('jump-table object must be the final ordinary unforced anonymous local')
  if SECTION['bind'] or SECTION['value'] or SECTION['size'] or COMMENT[44+8*SECTION_INDEX:52+8*SECTION_INDEX] != struct.pack('>II', 8, 0):
    raise ValueError('jump-table consumer section record differs')
  PRIMARY = [(I, S) for I, S in enumerate(ELF.syms) if S['name'] == FUNCTION_NAME]
  if len(PRIMARY) != 1:
    raise ValueError('jump-table primary function is missing or ambiguous')
  FUNCTION_INDEX, FUNCTION = PRIMARY[0]
  if FUNCTION['shndx'] != TI or FUNCTION['type'] != 2 or FUNCTION['bind'] != 1 or FUNCTION['value'] or not FUNCTION['size'] or FUNCTION['size'] > ELF.secs[TI]['size'] or FUNCTION['size'] % 4 or COMMENT[44+8*FUNCTION_INDEX:52+8*FUNCTION_INDEX] != struct.pack('>II', 4, 0):
    raise ValueError('jump-table primary function must be an ordinary complete public function')
  FUNCTIONS = [(I, S) for I, S in enumerate(ELF.syms) if S['type'] == 2 and S['shndx'] not in (0, 0xFFF1) and S['size']]
  CATS_USES = set()
  CATS_SECTIONS = ELF.sec_index('.mwcats.text')
  if CATS_SECTIONS:
    if len(CATS_SECTIONS) != 1:
      raise ValueError('jump-table CATS metadata section is ambiguous')
    CATS = CATS_SECTIONS[0]
    CF = sorted(FUNCTIONS, key=lambda ROW: ROW[1]['value'])
    RECORDS = b''.join(struct.pack('>II', 0x02000000 | S['size'], 0) for I, S in CF)
    ROWS = [(4+8*POSITION, 1, I, 0) for POSITION, (I, S) in enumerate(CF)]
    if HEADERS[CATS][1:4] != [0xCA2A82C2, 0, 0] or HEADERS[CATS][6:] != [TI, 0, 4, 1] or ELF.sec_bytes(CATS) != RECORDS or ELF.rels.get(CATS, []) != ROWS:
      raise ValueError('jump-table CATS metadata must exactly describe its ordinary function records')
    CS = [(I, S) for I, S in enumerate(ELF.syms) if S['shndx'] == CATS]
    if len(CS) != 1 or CS[0][1]['type'] != 3 or CS[0][1]['bind'] or CS[0][1]['value'] or CS[0][1]['size'] or COMMENT[44+8*CS[0][0]:52+8*CS[0][0]] != struct.pack('>II', 4, 0):
      raise ValueError('jump-table CATS section symbol metadata differs')
    CATS_USES = {(CATS, *ROW) for ROW in ROWS}
  HELPERS = [(I, S) for I, S in FUNCTIONS if I != FUNCTION_INDEX]
  if COUNT == 53 and HELPERS:
    raise ValueError('53-case jump-table profile has no companion functions')
  if len(HELPERS) > 1:
    raise ValueError('jump-table consumer has unsupported companion functions')
  END = FUNCTION['size']
  if HELPERS:
    HI, HELPER = HELPERS[0]
    if HELPER['name'] != '__dt__2V3Fv' or HELPER['shndx'] != TI or HELPER['bind'] != 2 or HELPER['value'] != END or HELPER['size'] != 60 or END+60 > ELF.secs[TI]['size'] or COMMENT[44+8*HI:52+8*HI] != struct.pack('>II', 4, 0x0D000000):
      raise ValueError('jump-table companion must be the observed ordinary unforced weak V3 destructor')
    if struct.unpack_from('>I', ELF.sec_bytes(TI), END-4)[0] != 0x4E800020:
      raise ValueError('jump-table ordinary primary must return before the weak destructor')
    WORDS = struct.unpack_from('>15I', ELF.sec_bytes(TI), END)
    if WORDS != (0x9421FFF0, 0x7C0802A6, 0x90010014, 0x93E1000C, 0x7C7F1B79, 0x41820010, 0x7C800735, 0x40810008, 0x48000001, 0x80010014, 0x7FE3FB78, 0x83E1000C, 0x7C0803A6, 0x38210010, 0x4E800020):
      raise ValueError('jump-table weak destructor body differs')
    HELPER_RELS = [(O-END, K, ELF.syms[J]['name'], A) for O, K, J, A in ELF.rels.get(TI, []) if END <= O < END+60]
    if HELPER_RELS != [(32, 10, '__dl__FPv', 0)] or len([S for S in ELF.syms if S['name'] == HELPER['name']]) != 1:
      raise ValueError('jump-table weak destructor references or caller escape differs')
    for SI, ROWS in ELF.rels.items():
      for O, K, J, A in ROWS:
        S = ELF.syms[J]
        if (J == HI or (S['shndx'] == TI and END <= S['value']+A < END+60)) and (SI, O, K, J, A) not in CATS_USES:
          raise ValueError('jump-table weak destructor has a resolved text reference or escape')
    BRANCH_RELS = {O & ~3: K for O, K, J, A in ELF.rels.get(TI, []) if O < FUNCTION['size']}
    for O in range(0, FUNCTION['size'], 4):
      W = struct.unpack_from('>I', ELF.sec_bytes(TI), O)[0]
      OPCODE = W >> 26
      if OPCODE not in (16, 18):
        continue
      if O in BRANCH_RELS:
        if OPCODE != 18 or BRANCH_RELS[O] != 10:
          raise ValueError('jump-table primary has unsupported direct-branch relocation')
        continue
      MASK, SIGN = (0xFFFC, 0x8000) if OPCODE == 16 else (0x3FFFFFC, 0x2000000)
      DELTA = W & MASK
      if DELTA & SIGN:
        DELTA -= SIGN << 1
      TARGET = (DELTA & 0xFFFFFFFF)-int(FUNCTION_NAME[3:], 16) if W & 2 else O+DELTA
      if END <= TARGET < END+60:
        raise ValueError('jump-table primary directly branches into the weak destructor')
    END += 60
  TEXT_SECTION = [(I, S) for I, S in enumerate(ELF.syms) if S['shndx'] == TI and S['type'] == 3]
  if len(TEXT_SECTION) != 1:
    raise ValueError('jump-table consumer text section symbol differs')
  TSI, TSS = TEXT_SECTION[0]
  if TSS['bind'] or TSS['value'] or TSS['size'] or COMMENT[44+8*TSI:52+8*TSI] != struct.pack('>II', 4, 0) or {I for I, S in enumerate(ELF.syms) if S['shndx'] == TI} != {TSI, FUNCTION_INDEX, *[I for I, S in HELPERS]}:
    raise ValueError('jump-table consumer has unsupported text aliases')
  if END != ELF.secs[TI]['size'] or any(S['type'] == 1 and S['shndx'] != DI and S['shndx'] not in (0, 0xFFF1) for S in ELF.syms):
    raise ValueError('jump-table consumer has unaccounted code or storage')
  if any(S['name'] == TABLE_NAME for S in ELF.syms):
    raise ValueError('jump-table import name already exists in consumer')
  TABLE_RELS = ELF.rels.get(DI, [])
  if len(TABLE_RELS) != COUNT or sorted(O for O, K, J, A in TABLE_RELS) != list(range(0, TABLE_SIZE, 4)):
    raise ValueError('jump table must contain exactly its observed complete pointer fields')
  EXPECTED = []
  for O, K, J, A in TABLE_RELS:
    if K != 1 or J != FUNCTION_INDEX or A < 0 or A % 4 or A >= FUNCTION['size']:
      raise ValueError('jump-table pointer must name the public primary and an exact interior offset')
    EXPECTED.append((O, FUNCTION_NAME, A))
  USES = []
  for SI, ROWS in ELF.rels.items():
    for O, K, J, A in ROWS:
      if ELF.syms[J]['shndx'] != DI:
        continue
      if SI != TI or J != TABLE_INDEX or K not in (4, 6) or A or O < 2 or O % 4 != 2 or O+2 > FUNCTION['size']:
        raise ValueError('jump table has an unsupported address use, escape or interior reference')
      USES.append((O & ~3, K))
  if len(USES) != 2 or sorted(K for O, K in USES) != [4, 6]:
    raise ValueError('jump-table consumer needs one complete HA/LO use')
  HIGH, = [O for O, K in USES if K == 6]
  LOW, = [O for O, K in USES if K == 4]
  if HIGH < 8 or LOW != HIGH+8 or HIGH+24 > FUNCTION['size']:
    raise ValueError('jump-table dispatcher extent differs')
  WORDS = struct.unpack_from('>8I', ELF.sec_bytes(TI), HIGH-8)
  DISPATCH = {
    8: (0x28030007, (0x3C800000, 0x5460103A, 0x38640000, 0x7C03002E, 0x7C0903A6, 0x4E800420)),
    # 12 cases: the r4 bound check sits before the prologue stores, so the word before bgt is the r3 save
    12: (0x7C7F1B78, (0x3C600000, 0x5480103A, 0x38630000, 0x7C03002E, 0x7C0903A6, 0x4E800420)),
    53: (0x28000034, (0x3C600000, 0x5400103A, 0x38630000, 0x7C03002E, 0x7C0903A6, 0x4E800420)),
  }
  LIMIT, BODY = DISPATCH[COUNT]
  if WORDS[0] != LIMIT or WORDS[1] & 0xFFFF0003 != 0x41810000 or WORDS[2:] != BODY:
    raise ValueError('expected the observed indexed-load dispatcher for the exact table size')
  if COUNT == 12 and (HIGH != 28 or struct.unpack_from('>3I', ELF.sec_bytes(TI), 8) != (0x2804000B, 0x90010014, 0x93E1000C)):
    raise ValueError('12-case dispatcher requires the observed r4 bound check and saved-register prologue')
  if COUNT == 53 and (HIGH < 12 or struct.unpack_from('>I', ELF.sec_bytes(TI), HIGH-12)[0] != 0x3803FFBF):
    raise ValueError('53-case dispatcher requires the observed unsigned character base subtraction')
  DELTA = WORDS[1] & 0xFFFC
  if DELTA & 0x8000:
    DELTA -= 0x10000
  if not HIGH+24 <= HIGH-4+DELTA < FUNCTION['size'] or any(A < HIGH+24 for O, N, A in EXPECTED):
    raise ValueError('jump-table case/default must bypass dispatcher within primary')
  ODS = OWNER.sec_index('.data')
  if len(ODS) != 1:
    raise ValueError('jump-table provider needs one initialized-data pool')
  OD = ODS[0]
  DATA = OWNER.sec_bytes(OD)
  if OH[OD][1:3] != [1, 3] or OWNER.secs[OD]['align'] != 8 or not DATA or any(DATA):
    raise ValueError('jump-table provider must have an ordinary pointer-placeholder data pool')
  OFIRST = OH[OST][7]
  if not 0 < OFIRST <= len(OWNER.syms) or not all(S['bind'] == 0 for S in OWNER.syms[:OFIRST]) or not all(S['bind'] in (1, 2) for S in OWNER.syms[OFIRST:]):
    raise ValueError('jump-table provider local/global symbol order differs')
  OCOMMENT = OWNER.sec_bytes(OCI)
  OOBJECTS = sorted([(I, S) for I, S in enumerate(OWNER.syms) if S['shndx'] == OD and S['type'] == 1], key=lambda ROW: ROW[1]['value'])
  OSECTIONS = [(I, S) for I, S in enumerate(OWNER.syms) if S['shndx'] == OD and S['type'] == 3]
  if len(OSECTIONS) != 1 or len([S for S in OWNER.syms if S['shndx'] == OD]) != len(OOBJECTS)+1:
    raise ValueError('jump-table provider has unsupported data aliases')
  OSI, OSS = OSECTIONS[0]
  if OSS['bind'] or OSS['value'] or OSS['size'] or OCOMMENT[44+8*OSI:52+8*OSI] != struct.pack('>II', 8, 0):
    raise ValueError('jump-table provider data section record differs')
  END = 0
  for I, S in OOBJECTS:
    if S['bind'] not in (0, 1) or S['value'] != END or S['size'] < 4 or S['size'] % 4 or OCOMMENT[44+8*I:52+8*I] not in (struct.pack('>II', 4, 0), struct.pack('>II', 4, 0x80000)):
      raise ValueError('jump-table provider requires complete ordinary align4 objects without gaps/overlap')
    END += S['size']
  if END != len(DATA):
    raise ValueError('jump-table provider data object partition is incomplete')
  SELECTED = [(I, S) for I, S in OOBJECTS if S['name'] == TABLE_NAME]
  if len(SELECTED) != 1 or len([S for S in OWNER.syms if S['name'] == TABLE_NAME]) != 1:
    raise ValueError('jump-table provider selected object is missing or ambiguous')
  OI, OBJECT = SELECTED[0]
  if OBJECT['bind'] != 1 or OBJECT['size'] != TABLE_SIZE or OCOMMENT[44+8*OI:52+8*OI] != struct.pack('>II', 4, 0x80000):
    raise ValueError('jump-table provider selected object must be complete strong retained align4')
  ACTUAL = []
  SEEN = set()
  for O, K, J, A in OWNER.rels.get(OD, []):
    if K != 1 or O < 0 or O % 4 or O+4 > len(DATA) or O in SEEN:
      raise ValueError('jump-table provider pointer metadata differs')
    SEEN.add(O)
    if OBJECT['value'] <= O < OBJECT['value']+TABLE_SIZE:
      S = OWNER.syms[J]
      if S['name'] != FUNCTION_NAME or S['bind'] != 1 or S['type'] or S['shndx'] or S['value'] or S['size']:
        raise ValueError('jump-table provider pointers must name the external public primary')
      ACTUAL.append((O-OBJECT['value'], FUNCTION_NAME, A))
  if sorted(ACTUAL) != sorted(EXPECTED):
    raise ValueError('jump-table canonical public-function/interior-offset expressions differ')
  SYMBOLS = bytearray(ELF.sec_bytes(ST))
  STRINGS = bytearray(ELF.sec_bytes(STR))
  struct.pack_into('>I', SYMBOLS, TABLE_INDEX*16, len(STRINGS))
  SYMBOLS[TABLE_INDEX*16+12] = 0x21
  STRINGS.extend(TABLE_NAME.encode('ascii') + b'\0')
  HEADERS[ST][7] = TABLE_INDEX
  write_sections(INPUT, ELF, HEADERS, {STR: STRINGS, ST: SYMBOLS}, OUTPUT)



def split_table_bias_objects(MANIFEST):
  if not isinstance(MANIFEST,dict) or set(MANIFEST)!={'split_table_bias_import'}:
    raise ValueError('expected one split table/signed-bias operation')
  IMPORT=MANIFEST['split_table_bias_import']
  if not isinstance(IMPORT,dict) or set(IMPORT)!={'table','bias'}:
    raise ValueError('split table/bias requires distinct table and bias specifications')
  for KIND,PATTERN in [('table',r'jumptable_[0-9A-F]{8}'),('bias',r'lbl_[0-9A-F]{8}')]:
    VALUE=IMPORT[KIND]
    if not isinstance(VALUE,dict) or set(VALUE)!={'name','provider'} or not isinstance(VALUE['name'],str) or not re.fullmatch(PATTERN,VALUE['name']) or not isinstance(VALUE['provider'],str) or not VALUE['provider'] or VALUE['provider'].strip()!=VALUE['provider'] or '\0' in VALUE['provider']:
      raise ValueError('split table/bias requires exact native names and provider paths')
  if Path(IMPORT['table']['provider']).resolve()==Path(IMPORT['bias']['provider']).resolve():
    raise ValueError('split table/bias providers must be distinct files')
  return IMPORT


def split_table_bias_providers(MANIFEST):
  IMPORT=split_table_bias_objects(MANIFEST)
  return [Path(IMPORT[KIND]['provider']) for KIND in ('table','bias')]


def import_split_table_bias(INPUT,OUTPUT,TABLE_NAME,BIAS_NAME,TABLE_PROVIDER,BIAS_PROVIDER):
  IMPORT=split_table_bias_objects({'split_table_bias_import':{'table':{'name':TABLE_NAME,'provider':str(TABLE_PROVIDER)},'bias':{'name':BIAS_NAME,'provider':str(BIAS_PROVIDER)}}})
  if any(Path(VALUE['provider']).resolve() in (Path(INPUT).resolve(),Path(OUTPUT).resolve()) for VALUE in IMPORT.values()):
    raise ValueError('split table/bias providers must differ from consumer and output')
  ELF,HEADERS,ST,CI,STR=read_object(INPUT)
  TABLE_OWNER,TH,TST,TCI,TSTR=read_object(TABLE_PROVIDER)
  BIAS_OWNER,BH,BST,BCI,BSTR=read_object(BIAS_PROVIDER)
  for IMAGE,RH,RST in [(ELF,HEADERS,ST),(TABLE_OWNER,TH,TST),(BIAS_OWNER,BH,BST)]:
    SYMBOL_BYTES=IMAGE.sec_bytes(RST)
    FIRST=RH[RST][7]
    if IMAGE.secs[RST]['size']!=16*len(IMAGE.syms) or not 0<FIRST<=len(IMAGE.syms) or any(SYMBOL_BYTES[16*i+13] for i in range(len(IMAGE.syms))) or not all(S['bind']==0 for S in IMAGE.syms[:FIRST]) or not all(S['bind'] in (1,2) for S in IMAGE.syms[FIRST:]):
      raise ValueError('split table/bias requires ordinary symbol order and visibility')
    for HEADER in RH:
      if HEADER[1]==4 and (HEADER[2] or HEADER[3] or HEADER[5]%12 or HEADER[6]!=RST or not 0<=HEADER[7]<len(IMAGE.secs) or HEADER[8:]!=[4,12]):
        raise ValueError('split table/bias relocation section metadata differs')
    for SECTION,ROWS in IMAGE.rels.items():
      if not 0<=SECTION<len(IMAGE.secs) or len({OFFSET&~3 for OFFSET,KIND,INDEX,ADDEND in ROWS})!=len(ROWS):
        raise ValueError('split table/bias has invalid or overlapping relocation fields')
      for OFFSET,KIND,INDEX,ADDEND in ROWS:
        WIDTH=2 if KIND in (4,5,6) else 4
        if KIND not in (1,4,5,6,10,109) or not 0<=INDEX<len(IMAGE.syms) or OFFSET<0 or OFFSET%WIDTH or OFFSET+WIDTH>IMAGE.secs[SECTION]['size']:
          raise ValueError('split table/bias relocation is unsupported or out of bounds')
  INDICES={}
  for NAME in ('.text','.data','.sdata2'):
    ROWS=ELF.sec_index(NAME)
    if len(ROWS)!=1:
      raise ValueError('split table/bias consumer requires text, table and bias sections')
    INDICES[NAME]=ROWS[0]
  TI,DI,SI=[INDICES[NAME] for NAME in ('.text','.data','.sdata2')]
  SIGNED=bytes.fromhex('4330000080000000')
  UNSIGNED=bytes.fromhex('4330000000000000')
  if any(SECTION['size'] and HEADERS[i][2]&2 and i not in (TI,DI,SI) for i,SECTION in enumerate(ELF.secs)):
    raise ValueError('split table/bias consumer has extra allocated storage')
  if HEADERS[TI][1:4]!=[1,6,0] or ELF.secs[TI]['align']!=4 or not ELF.secs[TI]['size'] or ELF.secs[TI]['size']%4:
    raise ValueError('split table/bias consumer text metadata differs')
  if HEADERS[DI][1:4]!=[1,3,0] or ELF.secs[DI]['align']!=8 or ELF.sec_bytes(DI)!=bytes(40):
    raise ValueError('split table/bias requires the observed zero-placeholder40 table')
  if HEADERS[SI][1]!=1 or HEADERS[SI][2] not in (2,3) or HEADERS[SI][3] or ELF.secs[SI]['align']!=8 or ELF.sec_bytes(SI)!=SIGNED or ELF.rels.get(SI):
    raise ValueError('split table/bias requires one exact signed8 conversion object')
  COMMENT=ELF.sec_bytes(CI)
  OBJECT_INDICES={}
  for SECTION,SIZE,ALIGN in [(DI,40,4),(SI,8,8)]:
    MEMBERS=[(i,S) for i,S in enumerate(ELF.syms) if S['shndx']==SECTION]
    OBJECTS=[(i,S) for i,S in MEMBERS if S['type']==1]
    SECTIONS=[(i,S) for i,S in MEMBERS if S['type']==3]
    if len(MEMBERS)!=2 or len(OBJECTS)!=1 or len(SECTIONS)!=1:
      raise ValueError('split table/bias section must contain one complete local object and section')
    INDEX,OBJECT=OBJECTS[0]
    SECTION_INDEX,SECTION_SYMBOL=SECTIONS[0]
    if OBJECT['bind'] or not re.fullmatch(r'@\d+',OBJECT['name']) or OBJECT['value'] or OBJECT['size']!=SIZE or COMMENT[44+8*INDEX:52+8*INDEX]!=struct.pack('>II',ALIGN,0):
      raise ValueError('split table/bias consumer objects must be complete ordinary unforced locals')
    if SECTION_SYMBOL['bind'] or SECTION_SYMBOL['value'] or SECTION_SYMBOL['size'] or COMMENT[44+8*SECTION_INDEX:52+8*SECTION_INDEX]!=struct.pack('>II',8,0):
      raise ValueError('split table/bias consumer section record differs')
    OBJECT_INDICES[SECTION]=INDEX
  FIRST=HEADERS[ST][7]
  TABLE_INDEX,BIAS_INDEX=OBJECT_INDICES[DI],OBJECT_INDICES[SI]
  if [BIAS_INDEX,TABLE_INDEX]!=[FIRST-2,FIRST-1]:
    raise ValueError('split table/bias requires the observed signed/table final-local order')
  FUNCTIONS=[(i,S) for i,S in enumerate(ELF.syms) if S['type']==2 and S['shndx'] not in (0,0xFFF1) and S['size']]
  if len(FUNCTIONS)!=1:
    raise ValueError('split table/bias consumer requires one complete function')
  FUNCTION_INDEX,FUNCTION=FUNCTIONS[0]
  if FUNCTION['shndx']!=TI or FUNCTION['bind']!=1 or not game_function(FUNCTION['name']) or FUNCTION['value'] or FUNCTION['size']!=ELF.secs[TI]['size'] or COMMENT[44+8*FUNCTION_INDEX:52+8*FUNCTION_INDEX]!=struct.pack('>II',4,0):
    raise ValueError('split table/bias consumer function must be ordinary complete public text')
  TABLE_ROWS=ELF.rels.get(DI,[])
  if len(TABLE_ROWS)!=10 or sorted(ROW[0] for ROW in TABLE_ROWS)!=list(range(0,40,4)):
    raise ValueError('split table/bias requires ten complete case pointers')
  EXPECTED=[]
  TARGETS={}
  for OFFSET,KIND,INDEX,ADDEND in TABLE_ROWS:
    if KIND!=1 or INDEX!=FUNCTION_INDEX or ADDEND<0 or ADDEND%4 or ADDEND>=FUNCTION['size']:
      raise ValueError('split table/bias case pointer leaves its sole function')
    EXPECTED.append((OFFSET,KIND,FUNCTION['name'],ADDEND))
    TARGETS[OFFSET//4]=ADDEND
  USES=[]
  BIAS_USES=[]
  for SECTION,ROWS in ELF.rels.items():
    for OFFSET,KIND,INDEX,ADDEND in ROWS:
      if ELF.syms[INDEX]['shndx']==DI:
        if SECTION!=TI or INDEX!=TABLE_INDEX or KIND not in (4,6) or ADDEND or OFFSET%4!=2:
          raise ValueError('split table/bias table has an unsupported reference or escape')
        USES.append((OFFSET&~3,KIND))
      if ELF.syms[INDEX]['shndx']==SI:
        if SECTION!=TI or INDEX!=BIAS_INDEX or KIND!=109 or ADDEND or OFFSET%4:
          raise ValueError('split table/bias constant has an unsupported reference or escape')
        WORD=struct.unpack_from('>I',ELF.sec_bytes(TI),OFFSET)[0]
        if WORD>>26!=50 or (WORD>>16)&31 not in (0,2) or WORD&0xFFFF:
          raise ValueError('split table/bias requires direct SDA21 double loads')
        BIAS_USES.append(OFFSET)
  if len(USES)!=2 or sorted(KIND for OFFSET,KIND in USES)!=[4,6] or not BIAS_USES:
    raise ValueError('split table/bias table/bias load inventory differs')
  HIGH,=[OFFSET for OFFSET,KIND in USES if KIND==6]
  LOW,=[OFFSET for OFFSET,KIND in USES if KIND==4]
  TEXT=ELF.sec_bytes(TI)
  if LOW!=HIGH+8 or HIGH<12 or HIGH+24>FUNCTION['size']:
    raise ValueError('split table/bias dispatcher extent differs')
  WORDS=struct.unpack_from('>9I',TEXT,HIGH-12)
  if WORDS[:2]!=(0x881C0065,0x28000009) or WORDS[2]&0xFFFF0003!=0x41810000 or WORDS[3:]!=(0x3C600000,0x5400103A,0x38630000,0x7C03002E,0x7C0903A6,0x4E800420):
    raise ValueError('expected the observed ten-case byte65/r28 dispatcher')
  DELTA=WORDS[2]&0xFFFC
  if DELTA&0x8000: DELTA-=0x10000
  DEFAULT=HIGH-4+DELTA
  if not HIGH+24<=DEFAULT or DEFAULT+20>=FUNCTION['size'] or [TARGETS[i] for i in (0,3,4,8)]!=[DEFAULT]*4:
    raise ValueError('split table/bias default mapping differs')
  if struct.unpack_from('>3I',TEXT,DEFAULT)!=(0x38000000,0x981F0018,0x4800000C):
    raise ValueError('split table/bias default must clear the current label then join')
  CASES={1:0x59E,2:0x5A7,5:0x5B0,6:0x5B9,7:0x5C2,9:0x5CB}
  ACTIVE=[TARGETS[i] for i in CASES]
  if len(set(ACTIVE))!=6:
    raise ValueError('split table/bias requires six distinct active cases')
  for CASE,KEY_OFFSET in CASES.items():
    TARGET=TARGETS[CASE]
    if TARGET<HIGH+24 or TARGET+32>DEFAULT:
      raise ValueError('split table/bias active case extent differs')
    BODY=struct.unpack_from('>8I',TEXT,TARGET)
    if BODY[:7]!=(0x3C600000,0x38630000,0x38630000|KEY_OFFSET,0x48000001,0x7C641B78,0x387F0018,0x48000001) or BODY[7]&0xFC000003!=0x48000000:
      raise ValueError('split table/bias observed lookup/copy case differs')
    DELTA=BODY[7]&0x03FFFFFC
    if DELTA&0x02000000: DELTA-=0x04000000
    if TARGET+28+DELTA!=DEFAULT+20:
      raise ValueError('split table/bias case must join the common continuation')
    EXPECTED_RELS=[(TARGET+2,6,'lbl_80288098',0),(TARGET+6,4,'lbl_80288098',0),(TARGET+12,10,'MessageGet',0),(TARGET+24,10,'strcpy',0)]
    ACTUAL_RELS=[(OFFSET,KIND,ELF.syms[INDEX]['name'],ADDEND) for OFFSET,KIND,INDEX,ADDEND in ELF.rels[TI] if TARGET<=OFFSET<TARGET+32]
    if sorted(ACTUAL_RELS)!=sorted(EXPECTED_RELS):
      raise ValueError('split table/bias lookup/copy case targets differ')
  DATAS=TABLE_OWNER.sec_index('.data')
  TEXTS=TABLE_OWNER.sec_index('.text')
  if len(DATAS)!=1 or len(TEXTS)!=1:
    raise ValueError('split table provider requires one text and data section')
  TD,TT=DATAS[0],TEXTS[0]
  if TH[TT][1:4]!=[1,6,0] or TABLE_OWNER.secs[TT]['align']!=4 or not TABLE_OWNER.secs[TT]['size'] or TABLE_OWNER.secs[TT]['size']%4:
    raise ValueError('split table provider text metadata differs')
  if any(S['size'] and TH[i][2]&2 and i not in (TD,TT) for i,S in enumerate(TABLE_OWNER.secs)):
    raise ValueError('split table provider has unsupported extra runtime storage')
  if TH[TD][1:4]!=[1,3,0] or TABLE_OWNER.secs[TD]['align']!=8 or TABLE_OWNER.sec_bytes(TD)!=bytes(108):
    raise ValueError('split table provider requires complete108-byte pointer storage')
  TC=TABLE_OWNER.sec_bytes(TCI)
  ROOTS=sorted([(i,S) for i,S in enumerate(TABLE_OWNER.syms) if S['type']==2 and S['shndx'] not in (0,0xFFF1) and S['size']],key=lambda ROW:ROW[1]['value'])
  END=0
  if len(ROOTS)!=7:
    raise ValueError('split table provider requires its seven complete live functions')
  for i,S in ROOTS:
    if S['shndx']!=TT or S['bind']!=1 or not game_function(S['name']) or S['value']!=END or S['size']%4 or TC[44+8*i:52+8*i]!=struct.pack('>II',4,0x80000):
      raise ValueError('split table provider complete function retention differs')
    END+=S['size']
  if END!=TABLE_OWNER.secs[TT]['size']:
    raise ValueError('split table provider functions must cover its text')
  MEMBERS=[(i,S) for i,S in enumerate(TABLE_OWNER.syms) if S['shndx']==TD]
  OBJECTS=sorted([(i,S) for i,S in MEMBERS if S['type']==1],key=lambda ROW:ROW[1]['value'])
  SECTIONS=[(i,S) for i,S in MEMBERS if S['type']==3]
  if len(MEMBERS)!=4 or len(SECTIONS)!=1 or [(S['value'],S['size']) for i,S in OBJECTS]!=[(0,28),(28,40),(68,40)]:
    raise ValueError('split table provider objects must partition108 exactly')
  for POSITION,(i,S) in enumerate(OBJECTS):
    if (POSITION<2 and (S['bind'] or not re.fullmatch(r'@\d+',S['name']))) or S['bind'] not in (0,1) or TC[44+8*i:52+8*i]!=struct.pack('>II',4,0x80000):
      raise ValueError('split table provider objects must all be retained')
  i,S=SECTIONS[0]
  if S['bind'] or S['value'] or S['size'] or TC[44+8*i:52+8*i]!=struct.pack('>II',8,0):
    raise ValueError('split table provider section record differs')
  SELECTED=[(i,S) for i,S in OBJECTS if S['name']==TABLE_NAME]
  if len(SELECTED)!=1 or len([S for S in TABLE_OWNER.syms if S['name']==TABLE_NAME])!=1:
    raise ValueError('split table provider name is missing or ambiguous')
  i,S=SELECTED[0]
  if S['bind']!=1 or S['value']!=68 or S['size']!=40:
    raise ValueError('split table provider selected strong object extent differs')
  ROWS=TABLE_OWNER.rels.get(TD,[])
  if len(ROWS)!=27 or sorted(ROW[0] for ROW in ROWS)!=list(range(0,108,4)):
    raise ValueError('split table provider requires all27 complete pointer fields')
  ACTUAL=[]
  for OFFSET,KIND,INDEX,ADDEND in ROWS:
    S=TABLE_OWNER.syms[INDEX]
    if KIND!=1 or ADDEND<0 or ADDEND%4:
      raise ValueError('split table provider pointer metadata differs')
    if OFFSET>=68:
      if S['shndx'] or S['bind']!=1 or S['type'] or S['value'] or S['size']:
        raise ValueError('split table provider selected pointers must name the external consumer')
      ACTUAL.append((OFFSET-68,KIND,S['name'],ADDEND))
    elif S['shndx']!=TT or S['type']!=2 or S['bind']!=1 or not S['size'] or ADDEND>=S['size']:
      raise ValueError('split table provider other pointers must target its own live functions')
  if sorted(ACTUAL)!=sorted(EXPECTED):
    raise ValueError('split table provider pointers differ from consumer case mapping')
  BS=BIAS_OWNER.sec_index('.sdata2')
  BT=BIAS_OWNER.sec_index('.text')
  if len(BS)!=1 or len(BT)!=1:
    raise ValueError('split signed provider requires one text and bias section')
  BS,BT=BS[0],BT[0]
  if BH[BT][1:4]!=[1,6,0] or BIAS_OWNER.secs[BT]['align']!=4 or not BIAS_OWNER.secs[BT]['size'] or BIAS_OWNER.secs[BT]['size']%4:
    raise ValueError('split signed provider text metadata differs')
  if any(S['size'] and BH[i][2]&2 and i not in (BS,BT) for i,S in enumerate(BIAS_OWNER.secs)) or BH[BS][1]!=1 or BH[BS][2] not in (2,3) or BH[BS][3] or BIAS_OWNER.secs[BS]['align']!=8 or BIAS_OWNER.rels.get(BS) or len(BIAS_OWNER.sec_bytes(BS))!=88:
    raise ValueError('split signed provider requires the observed complete88-byte pool')
  OFFSETS=larger_provider_offsets(BIAS_OWNER,BH,BST,BCI,BS,[BIAS_NAME],SIGNED)
  BC=BIAS_OWNER.sec_bytes(BCI)
  ALIASES=[(i,S) for i,S in enumerate(BIAS_OWNER.syms) if S['name']==BIAS_NAME]
  if len(ALIASES)!=1:
    raise ValueError('split signed provider alias is missing or ambiguous')
  i,ALIAS=ALIASES[0]
  if ALIAS['bind']!=1 or ALIAS['type']!=3 or ALIAS['shndx']!=BS or ALIAS['value']!=72 or ALIAS['size'] or BC[44+8*i:52+8*i]!=struct.pack('>II',8,0):
    raise ValueError('split signed provider requires its unique strong signed alias')
  CONSTANTS=sorted([(i,S) for i,S in enumerate(BIAS_OWNER.syms) if S['shndx']==BS and S['type']==1],key=lambda ROW:ROW[1]['value'])
  if [(S['value'],S['size'],S['bind']) for i,S in CONSTANTS]!=[(4*i,4,0) for i in range(18)]+[(72,8,0),(80,8,0)] or OFFSETS!=(72,) or BIAS_OWNER.sec_bytes(BS)[72:]!=SIGNED+UNSIGNED:
    raise ValueError('split signed provider must completely own eighteen words and final retained pair')
  if any(BC[44+8*i:52+8*i]!=struct.pack('>II',S['size'],0x80000) for i,S in CONSTANTS):
    raise ValueError('split signed provider all88 bytes must be explicitly retained')
  ROOTS=[(i,S) for i,S in enumerate(BIAS_OWNER.syms) if S['type']==2 and S['shndx'] not in (0,0xFFF1) and S['size']]
  if len(ROOTS)!=1:
    raise ValueError('split signed provider requires its sole complete public root')
  i,ROOT=ROOTS[0]
  if ROOT['shndx']!=BT or ROOT['bind']!=1 or ROOT['value'] or ROOT['size']!=BIAS_OWNER.secs[BT]['size'] or BC[44+8*i:52+8*i]!=struct.pack('>II',4,0x80000):
    raise ValueError('split signed provider complete root retention differs')
  if {TABLE_NAME,BIAS_NAME}&{S['name'] for S in ELF.syms}:
    raise ValueError('split table/bias names already exist in consumer')
  SYMBOLS=bytearray(ELF.sec_bytes(ST))
  STRINGS=bytearray(ELF.sec_bytes(STR))
  for INDEX,NAME in [(BIAS_INDEX,BIAS_NAME),(TABLE_INDEX,TABLE_NAME)]:
    struct.pack_into('>I',SYMBOLS,16*INDEX,len(STRINGS))
    SYMBOLS[16*INDEX+12]=0x21
    STRINGS.extend(NAME.encode('ascii')+b'\0')
  HEADERS[ST][7]=FIRST-2
  write_sections(INPUT,ELF,HEADERS,{ST:SYMBOLS,STR:STRINGS},OUTPUT)


def apply_split_table_bias_manifest(INPUT,OUTPUT,MANIFEST):
  IMPORT=split_table_bias_objects(MANIFEST)
  import_split_table_bias(INPUT,OUTPUT,IMPORT['table']['name'],IMPORT['bias']['name'],IMPORT['table']['provider'],IMPORT['bias']['provider'])


def literal_pool_object(MANIFEST):
  if not isinstance(MANIFEST,dict) or set(MANIFEST)!={'literal_pool_import'}:
    raise ValueError('expected one literal pool import')
  OBJECT=MANIFEST['literal_pool_import']
  if not isinstance(OBJECT,dict) or set(OBJECT)!={'name','provider'} or OBJECT['name']!='lbl_80279320' or not isinstance(OBJECT['provider'],str) or not OBJECT['provider'] or OBJECT['provider'].strip()!=OBJECT['provider'] or '\0' in OBJECT['provider']:
    raise ValueError('literal pool requires observed native name and provider path')
  return OBJECT


def import_literal_pool(INPUT,OUTPUT,NAME,PROVIDER):
  NATIVE_NAME='lbl_80279320'
  OWNER_SHA256='b84322d46dd07ff003ca8c7eac1901e0f05c03e549a7f441a84d5b4534646e96'
  if NAME!=NATIVE_NAME or not isinstance(PROVIDER,(str,Path)):
    raise ValueError('expected observed heap literal name and provider path')
  if Path(PROVIDER).resolve() in (Path(INPUT).resolve(),Path(OUTPUT).resolve()):
    raise ValueError('literal consumer cannot replace provider')
  try:
    E,H,ST,CI,STR=read_object(INPUT)
    O,OH,OST,OCI,OSTR=read_object(PROVIDER)
  except (IndexError,KeyError,struct.error,UnicodeDecodeError,TypeError,OSError) as ERROR:
    raise ValueError('malformed literal input or provider object') from ERROR
  for IMAGE,HEADERS,SYMTAB,COMMENT_INDEX in ((E,H,ST,CI),(O,OH,OST,OCI)):
    FIRST=HEADERS[SYMTAB][7]
    RECORDS=IMAGE.sec_bytes(SYMTAB)
    STRINGS=IMAGE.sec_bytes(IMAGE.secs[SYMTAB]['link'])
    for SI,SECTION in enumerate(IMAGE.secs):
      if SECTION['type']!=8 and (SECTION['off']<0 or SECTION['off']+SECTION['size']>len(IMAGE.D)):
        raise ValueError('literal section file bounds differ')
      if SECTION['type']==4 and (IMAGE is O or HEADERS[SI][6]!=SYMTAB or HEADERS[SI][9]!=12 or SECTION['size']%12 or not 0<HEADERS[SI][7]<len(IMAGE.secs)):
        raise ValueError('literal relocation section metadata differs')
    if IMAGE.secs[SYMTAB]['size']!=len(IMAGE.syms)*16 or not 1<=FIRST<=len(IMAGE.syms) or RECORDS[:16]!=bytes(16):
      raise ValueError('literal symbol table size or local boundary differs')
    if not all(S['bind']==0 for S in IMAGE.syms[:FIRST]) or not all(S['bind']==1 for S in IMAGE.syms[FIRST:]):
      raise ValueError('literal symbol local/global order differs')
    for I,SYMBOL in enumerate(IMAGE.syms):
      NAME_OFFSET=struct.unpack_from('>I',RECORDS,I*16)[0]
      if NAME_OFFSET>=len(STRINGS) or b'\0' not in STRINGS[NAME_OFFSET:]:
        raise ValueError('literal symbol name bounds differ')
      if RECORDS[I*16+13] or SYMBOL['type'] not in (0,1,2,3,4) or SYMBOL['shndx'] not in (0,0xFFF1) and not 0<SYMBOL['shndx']<len(IMAGE.secs):
        raise ValueError('literal symbol visibility, kind or section differs')
  if any(O.rels.values()):
    raise ValueError('literal data-only provider cannot have relocations')
  for SI,RELOCS in E.rels.items():
    if not isinstance(SI,int) or not 0<SI<len(E.secs):
      raise ValueError('literal relocation section is out of bounds')
    SECTION=E.secs[SI]
    if SECTION['name'] not in ('.text','.mwcats.text'):
      raise ValueError('literal consumer relocation section is unsupported')
    SEEN=set()
    for OFFSET,KIND,SYMINDEX,ADDEND in RELOCS:
      if not isinstance(SYMINDEX,int) or not 0<SYMINDEX<len(E.syms):
        raise ValueError('literal consumer relocation symbol is out of bounds')
      if SECTION['name']=='.text':
        if KIND not in (4,6,10,109):
          raise ValueError('literal consumer code relocation kind differs')
        ALIGN,WIDTH=(2,2) if KIND in (4,6) else (0,4)
        if OFFSET%4!=ALIGN or OFFSET<ALIGN or OFFSET+WIDTH>SECTION['size']:
          raise ValueError('literal consumer code relocation bounds or alignment differ')
      elif KIND!=1 or OFFSET%4 or OFFSET<0 or OFFSET+4>SECTION['size'] or ADDEND:
        raise ValueError('literal consumer metadata relocation differs')
      SITE=OFFSET&~3
      if SITE in SEEN:
        raise ValueError('literal consumer relocation fields overlap')
      SEEN.add(SITE)

  RI=E.sec_index('.rodata');TI=E.sec_index('.text');ORI=O.sec_index('.rodata')
  if len(RI)!=1 or len(TI)!=1 or len(ORI)!=1:
    raise ValueError('literal profile requires sole text and readonly pools')
  RI,TI,ORI=RI[0],TI[0],ORI[0]
  if H[RI][1:3]!=[1,2] or E.secs[RI]['align']!=8 or E.secs[RI]['size']!=383 or E.rels.get(RI):
    raise ValueError('literal consumer pool metadata differs')
  if H[TI][1:3]!=[1,6] or E.secs[TI]['align']!=4 or E.secs[TI]['size']!=6332:
    raise ValueError('literal consumer text metadata differs')
  if any(S['size'] and H[I][2]&2 and I not in (TI,RI) for I,S in enumerate(E.secs)):
    raise ValueError('literal consumer has additional runtime storage')
  if OH[ORI][1:3]!=[1,2] or O.secs[ORI]['align']!=8 or O.secs[ORI]['size']!=464 or O.rels.get(ORI):
    raise ValueError('literal provider pool metadata differs')
  if any(S['size'] and OH[I][2]&2 and I!=ORI for I,S in enumerate(O.secs)):
    raise ValueError('literal provider must contain data only')
  FULL=O.sec_bytes(ORI);PREFIX=E.sec_bytes(RI)
  if hashlib.sha256(FULL).hexdigest()!=OWNER_SHA256 or PREFIX!=FULL[:383]:
    raise ValueError('literal native provider or complete prefix bytes differ')
  if any(S['name']==NAME for S in E.syms):
    raise ValueError('literal name already exists in consumer')
  POOLS=[(I,S) for I,S in enumerate(E.syms) if S['shndx']==RI]
  OBJECTS=[(I,S) for I,S in POOLS if S['type']==1]
  SECTIONS=[(I,S) for I,S in POOLS if S['type']==3]
  if len(POOLS)!=2 or len(OBJECTS)!=1 or len(SECTIONS)!=1:
    raise ValueError('literal consumer has additional pool symbols')
  INDEX,SYMBOL=OBJECTS[0];SSI,SECTION=SECTIONS[0]
  COMMENT=E.sec_bytes(CI)
  if SYMBOL!={'name':'@stringBase0','value':0,'size':383,'type':1,'bind':0,'shndx':RI} or COMMENT[44+8*INDEX:52+8*INDEX]!=struct.pack('>II',4,0):
    raise ValueError('literal pool must be an ordinary unforced compiler string object')
  if SECTION['name'] or SECTION['value'] or SECTION['size'] or SECTION['bind'] or COMMENT[44+8*SSI:52+8*SSI]!=struct.pack('>II',8,0):
    raise ValueError('literal section record differs')
  FIRST=H[ST][7]
  if INDEX!=FIRST-1 or not all(S['bind']==0 for S in E.syms[:FIRST]) or not all(S['bind']!=0 for S in E.syms[FIRST:]):
    raise ValueError('literal pool must be final local object')
  PROVIDER_SECTIONS=[(I,S) for I,S in enumerate(O.syms) if S['shndx']==ORI and S['type']==3 and S['bind']==0]
  if len(PROVIDER_SECTIONS)!=1:
    raise ValueError('literal provider requires one ordinary local section record')
  OSECTION_INDEX,OSECTION=PROVIDER_SECTIONS[0]
  OC=O.sec_bytes(OCI)
  if OSECTION['name'] or OSECTION['value'] or OSECTION['size'] or OC[44+8*OSECTION_INDEX:52+8*OSECTION_INDEX]!=struct.pack('>II',8,0):
    raise ValueError('literal provider section metadata differs')
  OBJECTS=[(I,S) for I,S in enumerate(O.syms) if S['shndx']==ORI and S['type']==1]
  ALIASES=[(I,S) for I,S in enumerate(O.syms) if S['name']==NAME]
  if len(OBJECTS)!=1 or len(ALIASES)!=1:
    raise ValueError('literal provider requires unique complete object and alias')
  OI,OBJECT=OBJECTS[0];AI,ALIAS=ALIASES[0]
  OC=O.sec_bytes(OCI)
  if OBJECT['bind']!=0 or OBJECT['value'] or OBJECT['size']!=464 or OC[44+8*OI:52+8*OI]!=struct.pack('>II',4,0x00080000):
    raise ValueError('literal provider must be one retained complete native464 object')
  if ALIAS!={'name':NAME,'value':0,'size':0,'type':3,'bind':1,'shndx':ORI} or OC[44+8*AI:52+8*AI]!=struct.pack('>II',4,0):
    raise ValueError('literal provider alias must be strong aligned and native')
  FUNCTIONS=[(I,S) for I,S in enumerate(E.syms) if S['type']==2]
  if len(FUNCTIONS)!=25 or len({S['name'] for _,S in FUNCTIONS})!=25:
    raise ValueError('literal consumer function inventory differs')
  CURSOR=0
  for FI,F in sorted(FUNCTIONS,key=lambda P:P[1]['value']):
    if F['bind']!=1 or F['shndx']!=TI or not F['size'] or F['size']%4 or F['value']!=CURSOR or COMMENT[44+8*FI:52+8*FI]!=struct.pack('>II',4,0x00080000 if F['name'] in ('vm_ArenaDump','ArenaInitialize') else 0):
      raise ValueError('literal consumer functions must strongly partition text without holes')
    CURSOR+=F['size']
  if CURSOR!=6332:
    raise ValueError('literal consumer text is not completely covered')
  if len([S for S in O.syms if S['shndx']==ORI])!=3:
    raise ValueError('literal provider has additional pool symbols')
  USES={4:0,6:0}
  for SI,RELOCS in E.rels.items():
    for OFFSET,KIND,SYMINDEX,ADDEND in RELOCS:
      if E.syms[SYMINDEX]['shndx']!=RI:continue
      if SI!=TI or SYMINDEX!=INDEX or KIND not in USES or ADDEND or OFFSET%4!=2 or OFFSET<2 or OFFSET+2>E.secs[TI]['size']:
        raise ValueError('literal object has unsupported reference or escape')
      WORD=struct.unpack_from('>I',E.sec_bytes(TI),OFFSET-2)[0]
      if WORD&0xFFFF or WORD>>26!=(15 if KIND==6 else 14) or KIND==6 and WORD&0x001F0000:
        raise ValueError('literal imports require direct zero-field lis/addi addresses')
      USES[KIND]+=1
  if USES!={4:28,6:28}:
    raise ValueError('literal address-use inventory differs')
  SYMBOLS=bytearray(E.sec_bytes(ST));STRINGS=bytearray(E.sec_bytes(STR))
  struct.pack_into('>I',SYMBOLS,INDEX*16,len(STRINGS));SYMBOLS[INDEX*16+12]=0x21
  STRINGS.extend(NAME.encode('ascii')+b'\0');H[ST][7]=INDEX
  write_sections(INPUT,E,H,{ST:SYMBOLS,STR:STRINGS},OUTPUT)
  return USES



def asm_zero_object(MANIFEST):
  if not isinstance(MANIFEST, dict) or set(MANIFEST) != {'asm_zero_import'}:
    raise ValueError('expected one asm_zero_import profile')
  OBJECT = MANIFEST['asm_zero_import']
  if not isinstance(OBJECT, dict) or set(OBJECT) != {'zero', 'provider'}:
    raise ValueError('asm zero profile requires exactly zero and provider')
  if not isinstance(OBJECT['zero'], str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', OBJECT['zero']):
    raise ValueError('asm zero requires a native-address symbol name')
  if not isinstance(OBJECT['provider'], str) or not OBJECT['provider'] or OBJECT['provider'].strip() != OBJECT['provider'] or '\0' in OBJECT['provider']:
    raise ValueError('asm zero requires a provider path')
  return dict(OBJECT)


def asm_zero_notes(OWNER, HEADERS, SD):
  NOTES = OWNER.sec_index('.note.split')
  if len(NOTES) != 1:
    raise ValueError('asm zero requires original dtk split provenance')
  NI = NOTES[0]
  if HEADERS[NI][1:4] != [0xCA2A82C2, 0, 0] or HEADERS[NI][6:] != [0, 0, 4, 0]:
    raise ValueError('asm zero split note metadata differs')
  DATA = OWNER.sec_bytes(NI)
  POSITION = 0
  VALUES = {}
  while POSITION < len(DATA):
    if POSITION % 4 or POSITION + 12 > len(DATA):
      raise ValueError('asm zero split note is truncated')
    NAME_SIZE, DESC_SIZE, TAG = struct.unpack_from('>III', DATA, POSITION)
    POSITION += 12
    if NAME_SIZE != 6 or POSITION + 8 > len(DATA) or DATA[POSITION:POSITION + 8] != b'Split\0\0\0' or TAG in VALUES:
      raise ValueError('asm zero split note identity or multiplicity differs')
    POSITION += 8
    END = POSITION + DESC_SIZE
    PADDED = (END + 3) & ~3
    if END > len(DATA) or PADDED > len(DATA) or DATA[END:PADDED] != bytes(PADDED - END):
      raise ValueError('asm zero split note extent or padding differs')
    VALUES[TAG] = DATA[POSITION:END]
    POSITION = PADDED
  if set(VALUES) != {0x47454E52, 0x4D4F444E, 0x4D4F4449, 0x56495254}:
    raise ValueError('asm zero split note fields differ')
  if not re.fullmatch(rb'decomp-toolkit [0-9]+\.[0-9]+\.[0-9]+', VALUES[0x47454E52]) or VALUES[0x4D4F444E] != b'main' or VALUES[0x4D4F4449] != bytes(4):
    raise ValueError('asm zero requires an original main-module dtk object')
  VIRTUAL = VALUES[0x56495254]
  if len(VIRTUAL) != 4 * len(OWNER.syms):
    raise ValueError('asm zero split virtual-address census differs')
  ADDRESSES = struct.unpack('>%dI' % len(OWNER.syms), VIRTUAL)
  if ADDRESSES[:2] != (0, 0) or not ADDRESSES[2] or ADDRESSES[2] % 8:
    raise ValueError('asm zero split section address differs')
  BASE = ADDRESSES[2]
  for INDEX, SYMBOL in enumerate(OWNER.syms[2:], 2):
    if SYMBOL['shndx'] != SD or ADDRESSES[INDEX] != BASE + SYMBOL['value']:
      raise ValueError('asm zero split symbol address differs')
  return BASE


def asm_zero_provider(OWNER, HEADERS, ST, CI, ZERO_NAME):
  NAMES = [SECTION['name'] for SECTION in OWNER.secs]
  if len(NAMES) != 7 or set(NAMES) != {'', '.sdata2', '.symtab', '.strtab', '.shstrtab', '.comment', '.note.split'}:
    raise ValueError('asm zero requires one ordinary original data-only dtk object')
  SD, = OWNER.sec_index('.sdata2')
  if HEADERS[SD][1:4] != [1, 2, 0] or HEADERS[SD][8:] != [8, 0] or not OWNER.secs[SD]['size'] or OWNER.secs[SD]['size'] % 8 or any(OWNER.rels.values()):
    raise ValueError('asm zero provider payload section or relocations differ')
  if any(SECTION['size'] and HEADERS[INDEX][2] & 2 and INDEX != SD for INDEX, SECTION in enumerate(OWNER.secs)):
    raise ValueError('asm zero provider has additional runtime storage')
  COMMENT = OWNER.sec_bytes(CI)
  RAW_SYMBOLS = OWNER.sec_bytes(ST)
  if HEADERS[ST][7] != 3 or len(OWNER.syms) < 4 or any(RAW_SYMBOLS[16 * INDEX + 13] for INDEX in range(len(OWNER.syms))):
    raise ValueError('asm zero original provider symbol boundary differs')
  EMPTY, FILE, SECTION = OWNER.syms[:3]
  if EMPTY != dict(name='', value=0, size=0, type=0, bind=0, shndx=0) or COMMENT[44:52] != bytes(8):
    raise ValueError('asm zero null symbol differs')
  if not FILE['name'] or FILE['value'] or FILE['size'] or FILE['type'] != 4 or FILE['bind'] or FILE['shndx'] != 0xFFF1 or COMMENT[52:60] != struct.pack('>II', 1, 0):
    raise ValueError('asm zero original source-file record differs')
  if SECTION != dict(name='', value=0, size=0, type=3, bind=0, shndx=SD) or COMMENT[60:68] != struct.pack('>II', 8, 0):
    raise ValueError('asm zero original section record differs')
  BASE = asm_zero_notes(OWNER, HEADERS, SD)
  DATA = OWNER.sec_bytes(SD)
  END = 0
  MATCHES = []
  SEEN = set()
  for INDEX, SYMBOL in enumerate(OWNER.syms[3:], 3):
    NAME = SYMBOL['name']
    ALIGN, FLAGS = struct.unpack_from('>II', COMMENT, 44 + 8 * INDEX)
    if not re.fullmatch(r'lbl_[0-9A-F]{8}', NAME) or NAME in SEEN or SYMBOL['type'] != 1 or SYMBOL['bind'] != 1 or SYMBOL['shndx'] != SD or SYMBOL['size'] not in (4, 8) or ALIGN != SYMBOL['size'] or FLAGS != 0x80000:
      raise ValueError('asm zero provider objects must be unique complete strong retained native values')
    EXPECTED = (END + ALIGN - 1) & ~(ALIGN - 1)
    if SYMBOL['value'] != EXPECTED or int(NAME[4:], 16) != BASE + EXPECTED or EXPECTED + SYMBOL['size'] > len(DATA) or DATA[END:EXPECTED] != bytes(EXPECTED - END):
      raise ValueError('asm zero provider objects overlap or have unproven gaps/addresses')
    END = EXPECTED + SYMBOL['size']
    SEEN.add(NAME)
    if NAME == ZERO_NAME:
      MATCHES.append((INDEX, SYMBOL))
  if len(DATA) != ((END + 7) & ~7) or DATA[END:] != bytes(len(DATA) - END):
    raise ValueError('asm zero provider tail is not its natural zero alignment')
  if len(MATCHES) != 1:
    raise ValueError('asm zero requires one strong original zero object')
  INDEX, ZERO = MATCHES[0]
  if ZERO['size'] != 4 or COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', 4, 0x80000) or DATA[ZERO['value']:ZERO['value'] + 4] != bytes(4):
    raise ValueError('asm zero provider value must be the complete retained aligned positive zero')


def import_asm_zero(INPUT, OUTPUT, ZERO_NAME, PROVIDER):
  if not isinstance(ZERO_NAME, str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', ZERO_NAME):
    raise ValueError('asm zero requires a native-address symbol name')
  if Path(PROVIDER).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()):
    raise ValueError('asm zero provider must differ from consumer and output')
  IMAGE, HEADERS, ST, CI, STR = read_object(INPUT)
  OWNER, OH, OST, OCI, OSTR = read_object(PROVIDER)
  asm_zero_provider(OWNER, OH, OST, OCI, ZERO_NAME)
  TEXTS, CONSTANTS = IMAGE.sec_index('.text'), IMAGE.sec_index('.sdata2')
  if len(TEXTS) != 1 or len(CONSTANTS) != 1:
    raise ValueError('asm zero consumer requires one text and literal section')
  TI, SD = TEXTS[0], CONSTANTS[0]
  if HEADERS[TI][1:4] != [1, 6, 0] or HEADERS[TI][8:] != [4, 0] or not IMAGE.secs[TI]['size'] or IMAGE.secs[TI]['size'] % 4:
    raise ValueError('asm zero consumer text metadata differs')
  if HEADERS[SD][1:4] not in ([1, 2, 0], [1, 3, 0]) or IMAGE.secs[SD]['align'] != 8 or IMAGE.sec_bytes(SD) != bytes(4) or IMAGE.rels.get(SD):
    raise ValueError('asm zero consumer requires exactly its four-byte positive-zero literal')
  if any(SECTION['size'] and HEADERS[INDEX][2] & 2 and INDEX not in (TI, SD) for INDEX, SECTION in enumerate(IMAGE.secs)):
    raise ValueError('asm zero consumer has extra runtime storage')
  COMMENT = IMAGE.sec_bytes(CI)
  SYMBOL_BYTES = IMAGE.sec_bytes(ST)
  FIRST = HEADERS[ST][7]
  if not 1 < FIRST <= len(IMAGE.syms) or any(SYMBOL_BYTES[16 * INDEX + 13] for INDEX in range(len(IMAGE.syms))) or not all(SYMBOL['bind'] == 0 for SYMBOL in IMAGE.syms[:FIRST]) or not all(SYMBOL['bind'] in (1, 2) for SYMBOL in IMAGE.syms[FIRST:]):
    raise ValueError('asm zero consumer requires ordinary local/global symbol order')
  if any(SYMBOL['name'] == ZERO_NAME for SYMBOL in IMAGE.syms):
    raise ValueError('asm zero name already exists in consumer')
  MEMBERS = [(INDEX, SYMBOL) for INDEX, SYMBOL in enumerate(IMAGE.syms) if SYMBOL['shndx'] == SD]
  OBJECTS = [(INDEX, SYMBOL) for INDEX, SYMBOL in MEMBERS if SYMBOL['type'] == 1]
  SECTIONS = [(INDEX, SYMBOL) for INDEX, SYMBOL in MEMBERS if SYMBOL['type'] == 3]
  if len(MEMBERS) != 2 or len(OBJECTS) != 1 or len(SECTIONS) != 1:
    raise ValueError('asm zero consumer requires only one literal object and section')
  ZI, ZERO = OBJECTS[0]
  SSI, SECTION = SECTIONS[0]
  if ZI != FIRST - 1 or ZERO['bind'] or ZERO['value'] or ZERO['size'] != 4 or not re.fullmatch(r'@\d+', ZERO['name']) or COMMENT[44 + 8 * ZI:52 + 8 * ZI] != struct.pack('>II', 4, 0):
    raise ValueError('asm zero literal must be the final ordinary unforced anonymous local')
  if SECTION['bind'] or SECTION['value'] or SECTION['size'] or COMMENT[44 + 8 * SSI:52 + 8 * SSI] != struct.pack('>II', 8, 0):
    raise ValueError('asm zero consumer section metadata differs')
  FUNCTIONS = [(INDEX, SYMBOL) for INDEX, SYMBOL in enumerate(IMAGE.syms) if SYMBOL['type'] == 2 and SYMBOL['shndx'] not in (0, 0xFFF1)]
  if len(FUNCTIONS) != 1:
    raise ValueError('asm zero consumer requires one complete function')
  FI, FUNCTION = FUNCTIONS[0]
  if FUNCTION['bind'] != 1 or FUNCTION['shndx'] != TI or not game_function(FUNCTION['name']) or FUNCTION['value'] or FUNCTION['size'] != IMAGE.secs[TI]['size'] or COMMENT[44 + 8 * FI:52 + 8 * FI] != struct.pack('>II', 4, 0):
    raise ValueError('asm zero consumer function must be complete, strong and ordinarily unforced')
  USES = 0
  for INDEX, ROWS in IMAGE.rels.items():
    SEEN = set()
    for OFFSET, KIND, SYMBOL_INDEX, ADDEND in ROWS:
      WIDTH = 2 if KIND in (4, 5, 6) else 4
      if not 0 <= INDEX < len(IMAGE.secs) or KIND not in (1, 4, 5, 6, 10, 109) or not 0 <= SYMBOL_INDEX < len(IMAGE.syms) or OFFSET < 0 or OFFSET % WIDTH or OFFSET + WIDTH > IMAGE.secs[INDEX]['size'] or OFFSET // 4 in SEEN:
        raise ValueError('asm zero relocation metadata is unsupported or overlapping')
      SEEN.add(OFFSET // 4)
      if IMAGE.syms[SYMBOL_INDEX]['shndx'] != SD:
        continue
      if INDEX != TI or SYMBOL_INDEX != ZI or KIND != 109 or ADDEND or OFFSET % 4:
        raise ValueError('asm zero literal has an unsupported reference or escape')
      WORD = struct.unpack_from('>I', IMAGE.sec_bytes(TI), OFFSET)[0]
      if WORD >> 26 != 48 or (WORD >> 16) & 31 not in (0, 2) or WORD & 0xFFFF:
        raise ValueError('asm zero literal requires direct SDA21 float loads')
      USES += 1
  if not USES:
    raise ValueError('asm zero literal is unused')
  REWRITTEN = bytearray(SYMBOL_BYTES)
  STRINGS = bytearray(IMAGE.sec_bytes(STR))
  struct.pack_into('>I', REWRITTEN, ZI * 16, len(STRINGS))
  REWRITTEN[ZI * 16 + 12] = 0x21
  STRINGS.extend(ZERO_NAME.encode('ascii') + b'\0')
  HEADERS[ST][7] = FIRST - 1
  write_sections(INPUT, IMAGE, HEADERS, {ST: REWRITTEN, STR: STRINGS}, OUTPUT)


def dispatch_asm_zero(INPUT, OUTPUT, MANIFEST):
  OBJECT = asm_zero_object(MANIFEST)
  import_asm_zero(INPUT, OUTPUT, OBJECT['zero'], OBJECT['provider'])


def split_bias_objects(MANIFEST):
  if not isinstance(MANIFEST, dict) or set(MANIFEST) != {'split_bias_pair_import'}:
    raise ValueError('expected one split conversion-pair import')
  IMPORT = MANIFEST['split_bias_pair_import']
  if not isinstance(IMPORT, dict) or set(IMPORT) != {'objects'} or not isinstance(IMPORT['objects'], list) or len(IMPORT['objects']) != 2:
    raise ValueError('split conversion pair requires exactly two object specifications')
  OBJECTS = IMPORT['objects']
  for OBJECT in OBJECTS:
    if not isinstance(OBJECT, dict) or set(OBJECT) != {'name', 'provider'} or not isinstance(OBJECT['name'], str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', OBJECT['name']) or not isinstance(OBJECT['provider'], str) or not OBJECT['provider']:
      raise ValueError('split conversion object requires an exact native name and provider path')
  if len({OBJECT['name'] for OBJECT in OBJECTS}) != 2 or len({Path(OBJECT['provider']).resolve() for OBJECT in OBJECTS}) != 2:
    raise ValueError('split conversion pair requires distinct names and provider files')
  return OBJECTS


def import_split_bias_pair(INPUT, OUTPUT, OBJECTS):
  OBJECTS = split_bias_objects({'split_bias_pair_import': {'objects': OBJECTS}})
  if any(Path(OBJECT['provider']).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()) for OBJECT in OBJECTS):
    raise ValueError('split conversion providers must differ from consumer and output')
  ELF, HEADERS, ST, CI, STR = read_object(INPUT)
  SI, TI = ELF.sec_index('.sdata2'), ELF.sec_index('.text')
  if len(SI) != 1 or len(TI) != 1:
    raise ValueError('split conversion consumer requires one text and bias section')
  SI, TI = SI[0], TI[0]
  SIGNED, UNSIGNED = bytes.fromhex('4330000080000000'), bytes.fromhex('4330000000000000')
  PAYLOAD = ELF.sec_bytes(SI)
  if ELF.secs[SI]['size']!=16 or PAYLOAD not in (SIGNED+UNSIGNED, UNSIGNED+SIGNED) or HEADERS[SI][1:4] not in ([1,2,0], [1,3,0]) or ELF.secs[SI]['align'] != 8 or ELF.rels.get(SI):
    raise ValueError('split conversion consumer must contain exactly the ordinary signed/unsigned pair')
  if HEADERS[TI][1:4] != [1,6,0] or ELF.secs[TI]['align'] != 4 or not ELF.secs[TI]['size'] or ELF.secs[TI]['size']%4 or any(S['size'] and HEADERS[I][2]&2 and I not in (SI,TI) for I,S in enumerate(ELF.secs)):
    raise ValueError('split conversion consumer has unsupported text or extra runtime storage')
  COMMENT, SYMBOL_BYTES = ELF.sec_bytes(CI), ELF.sec_bytes(ST)
  FIRST = HEADERS[ST][7]
  if not 2 < FIRST <= len(ELF.syms) or any(SYMBOL_BYTES[16*I+13] for I in range(len(ELF.syms))) or not all(S['bind']==0 for S in ELF.syms[:FIRST]) or not all(S['bind'] in (1,2) for S in ELF.syms[FIRST:]):
    raise ValueError('split conversion consumer requires ordinary local/global symbol order')
  MEMBERS = [(I,S) for I,S in enumerate(ELF.syms) if S['shndx']==SI]
  CONSTANTS = sorted([(I,S) for I,S in MEMBERS if S['type']==1],key=lambda ROW:ROW[1]['value'])
  SECTIONS = [(I,S) for I,S in MEMBERS if S['type']==3]
  if len(MEMBERS)!=3 or len(CONSTANTS)!=2 or len(SECTIONS)!=1:
    raise ValueError('split conversion bias section requires exactly two objects and one section record')
  SSI, SECTION = SECTIONS[0]
  if SECTION['bind'] or SECTION['value'] or SECTION['size'] or COMMENT[44+8*SSI:52+8*SSI] != struct.pack('>II',8,0):
    raise ValueError('split conversion section metadata differs')
  for POSITION,(INDEX,SYMBOL) in enumerate(CONSTANTS):
    if INDEX != FIRST-2+POSITION or SYMBOL['bind'] or SYMBOL['value'] != 8*POSITION or SYMBOL['size']!=8 or not re.fullmatch(r'@\d+',SYMBOL['name']) or COMMENT[44+8*INDEX:52+8*INDEX]!=struct.pack('>II',8,0):
      raise ValueError('split conversion objects must be the final two ordinary unforced anonymous locals')
  FUNCTIONS = [(I,S) for I,S in enumerate(ELF.syms) if S['type']==2 and S['shndx'] not in (0,0xFFF1)]
  if len(FUNCTIONS)!=1:
    raise ValueError('split conversion consumer requires one complete function')
  FI, FUNCTION = FUNCTIONS[0]
  if FUNCTION['bind']!=1 or FUNCTION['shndx']!=TI or FUNCTION['value'] or FUNCTION['size']!=ELF.secs[TI]['size'] or COMMENT[44+8*FI:52+8*FI]!=struct.pack('>II',4,0):
    raise ValueError('split conversion function extent or retention differs')
  if {OBJECT['name'] for OBJECT in OBJECTS} & {S['name'] for S in ELF.syms}:
    raise ValueError('split conversion import name already exists')
  USES = {I:0 for I,S in CONSTANTS}
  for INDEX,ROWS in ELF.rels.items():
    SEEN = set()
    for OFFSET,KIND,SYMBOL_INDEX,ADDEND in ROWS:
      WIDTH = 2 if KIND in (4,5,6) else 4
      if not 0<=INDEX<len(ELF.secs) or KIND not in (1,4,5,6,10,109) or not 0<=SYMBOL_INDEX<len(ELF.syms) or OFFSET<0 or OFFSET%WIDTH or OFFSET+WIDTH>ELF.secs[INDEX]['size'] or OFFSET//4 in SEEN:
        raise ValueError('split conversion relocation metadata is unsupported or overlapping')
      SEEN.add(OFFSET//4)
      if ELF.syms[SYMBOL_INDEX]['shndx']!=SI:
        continue
      if INDEX!=TI or SYMBOL_INDEX not in USES or KIND!=109 or ADDEND or OFFSET%4:
        raise ValueError('split conversion bias has an unsupported reference or escape')
      WORD = struct.unpack_from('>I',ELF.sec_bytes(TI),OFFSET)[0]
      if WORD>>26!=50 or (WORD>>16)&31 not in (0,2) or WORD&0xFFFF:
        raise ValueError('split conversion bias requires direct SDA21 double loads')
      USES[SYMBOL_INDEX] += 1
  if not all(USES.values()):
    raise ValueError('split conversion bias object is unused')
  for POSITION,OBJECT in enumerate(OBJECTS):
    OWNER, OH, OST, OCI, OSTR = read_object(OBJECT['provider'])
    OI = OWNER.sec_index('.sdata2')
    if len(OI)!=1:
      raise ValueError('split conversion provider requires one bias section')
    OI = OI[0]
    EXPECTED = PAYLOAD[8*POSITION:8*POSITION+8]
    OC, OS = OWNER.sec_bytes(OCI), OWNER.sec_bytes(OST)
    OFIRST = OH[OST][7]
    if OH[OI][1:4] not in ([1,2,0],[1,3,0]) or OWNER.secs[OI]['size']!=8 or OWNER.secs[OI]['align']!=8 or OWNER.sec_bytes(OI)!=EXPECTED or OWNER.rels.get(OI) or any(OS[16*I+13] for I in range(len(OWNER.syms))) or not 0<OFIRST<=len(OWNER.syms) or not all(S['bind']==0 for S in OWNER.syms[:OFIRST]) or not all(S['bind'] in (1,2) for S in OWNER.syms[OFIRST:]):
      raise ValueError('split conversion provider bias bytes, section or symbol order differ')
    MEMBERS = [(I,S) for I,S in enumerate(OWNER.syms) if S['shndx']==OI]
    OCONSTANTS = [(I,S) for I,S in MEMBERS if S['type']==1]
    OSECTIONS = [(I,S) for I,S in MEMBERS if S['type']==3 and S['bind']==0]
    ALIASES = [(I,S) for I,S in enumerate(OWNER.syms) if S['name']==OBJECT['name']]
    if len(MEMBERS)!=3 or len(OCONSTANTS)!=1 or len(OSECTIONS)!=1 or len(ALIASES)!=1:
      raise ValueError('split conversion provider requires one complete constant and its unique alias')
    COI, VALUE = OCONSTANTS[0]
    SSI, SECTION = OSECTIONS[0]
    AI, ALIAS = ALIASES[0]
    if VALUE['bind'] or VALUE['value'] or VALUE['size']!=8 or OC[44+8*COI:52+8*COI]!=struct.pack('>II',8,0x80000) or SECTION['value'] or SECTION['size'] or OC[44+8*SSI:52+8*SSI]!=struct.pack('>II',8,0):
      raise ValueError('split conversion provider constant must be complete and explicitly retained')
    if ALIAS['bind']!=1 or ALIAS['type']!=3 or ALIAS['shndx']!=OI or ALIAS['value'] or ALIAS['size'] or OC[44+8*AI:52+8*AI]!=struct.pack('>II',8,0):
      raise ValueError('split conversion provider requires a unique strong align8 alias')
  SYMBOLS, STRINGS = bytearray(ELF.sec_bytes(ST)), bytearray(ELF.sec_bytes(STR))
  for (INDEX,SYMBOL),OBJECT in zip(CONSTANTS,OBJECTS):
    struct.pack_into('>I',SYMBOLS,16*INDEX,len(STRINGS))
    SYMBOLS[16*INDEX+12] = 0x21
    STRINGS.extend(OBJECT['name'].encode('ascii')+b'\0')
  HEADERS[ST][7] = FIRST-2
  write_sections(INPUT,ELF,HEADERS,{ST:SYMBOLS,STR:STRINGS},OUTPUT)


def read_asm_pair_object(INPUT):
  DATA = Path(INPUT).read_bytes()
  if len(DATA) < 52 or DATA[:16] != b'\x7fELF\x01\x02\x01' + bytes(9):
    raise ValueError('asm conversion requires ordinary big-endian ELF32 identity')
  TYPE, MACHINE, VERSION, ENTRY, PHOFF, SHOFF, FLAGS, EHSIZE, PHENT, PHNUM, SHENT, SHNUM, SHSTR = struct.unpack_from('>HHIIIIIHHHHHH', DATA, 16)
  if (TYPE, MACHINE, VERSION, ENTRY, PHOFF, FLAGS, EHSIZE, PHENT, PHNUM, SHENT) != (1, 20, 1, 0, 0, 0x80000000, 52, 0, 0, 40) or not SHNUM or not 0 < SHSTR < SHNUM or SHOFF < 52 or SHOFF % 4 or SHOFF + 40 * SHNUM > len(DATA):
    raise ValueError('asm conversion ELF header or section-table extent differs')
  HEADERS = [struct.unpack_from('>10I', DATA, SHOFF + 40 * i) for i in range(SHNUM)]
  if HEADERS[0] != (0,) * 10:
    raise ValueError('asm conversion requires an empty null section')
  SPANS = [(0, 52), (SHOFF, SHOFF + 40 * SHNUM)]
  for HEADER in HEADERS[1:]:
    NAME, KIND, ALLOC, ADDRESS, OFFSET, SIZE, LINK, INFO, ALIGN, ENTSIZE = HEADER
    if KIND not in (1, 2, 3, 4, 8, 0xCA2A82C2) or ADDRESS or not ALIGN or ALIGN & (ALIGN - 1) or OFFSET % ALIGN or OFFSET > len(DATA) or (KIND != 8 and OFFSET + SIZE > len(DATA)):
      raise ValueError('asm conversion section type, extent or alignment differs')
    if SIZE and KIND != 8:
      SPANS.append((OFFSET, OFFSET + SIZE))
  SPANS.sort()
  if any(LEFT[1] > RIGHT[0] for LEFT, RIGHT in zip(SPANS, SPANS[1:])):
    raise ValueError('asm conversion ELF file sections overlap')
  def string(TABLE, OFFSET):
    if TABLE[1] != 3 or not 0 <= OFFSET < TABLE[5]:
      raise ValueError('asm conversion string-table reference leaves its table')
    START, END = TABLE[4] + OFFSET, TABLE[4] + TABLE[5]
    TERMINATOR = DATA.find(b'\0', START, END)
    if TERMINATOR < 0 or any(VALUE > 127 for VALUE in DATA[START:TERMINATOR]):
      raise ValueError('asm conversion string is unterminated or non-ASCII')
    return DATA[START:TERMINATOR].decode('ascii')
  SECTION_NAMES = [string(HEADERS[SHSTR], HEADER[0]) for HEADER in HEADERS]
  if len(set(SECTION_NAMES)) != SHNUM:
    raise ValueError('asm conversion section names must be unique')
  TABLES = [i for i, HEADER in enumerate(HEADERS) if HEADER[1] == 2]
  if len(TABLES) != 1:
    raise ValueError('asm conversion requires one symbol table')
  ST = TABLES[0]
  TABLE = HEADERS[ST]
  if TABLE[5] % 16 or TABLE[9] != 16 or not 0 < TABLE[6] < SHNUM or TABLE[7] > TABLE[5] // 16:
    raise ValueError('asm conversion symbol-table extent or links differ')
  for i in range(TABLE[5] // 16):
    NAME, VALUE, SIZE, INFO, OTHER, SECTION = struct.unpack_from('>IIIBBH', DATA, TABLE[4] + 16 * i)
    string(HEADERS[TABLE[6]], NAME)
    if SECTION >= SHNUM and SECTION != 0xFFF1:
      raise ValueError('asm conversion symbol section index is unsupported')
    if SECTION == 0xFFF1 and (INFO != 4 or VALUE or SIZE or OTHER):
      raise ValueError('asm conversion only permits an ordinary absolute source-file symbol')
    if SECTION and SECTION < SHNUM and (VALUE > HEADERS[SECTION][5] or SIZE > HEADERS[SECTION][5] - VALUE):
      raise ValueError('asm conversion symbol leaves its complete section')
  TARGETS = set()
  for HEADER in HEADERS:
    if HEADER[1] != 4:
      continue
    if HEADER[5] % 12 or HEADER[9] != 12 or HEADER[6] != ST or not 0 < HEADER[7] < SHNUM or HEADER[7] in TARGETS:
      raise ValueError('asm conversion relocation-table extent, links or multiplicity differ')
    TARGETS.add(HEADER[7])
    for i in range(HEADER[5] // 12):
      OFFSET, INFO, ADDEND = struct.unpack_from('>IIi', DATA, HEADER[4] + 12 * i)
      if INFO >> 8 >= TABLE[5] // 16:
        raise ValueError('asm conversion relocation symbol index leaves its table')
  return read_object(INPUT)


def asm_bias_pair_object(MANIFEST):
  if not isinstance(MANIFEST, dict) or set(MANIFEST) != {'asm_bias_pair_import'}:
    raise ValueError('expected one original asm conversion-pair profile')
  OBJECT = MANIFEST['asm_bias_pair_import']
  if not isinstance(OBJECT, dict) or set(OBJECT) != {'objects', 'provider'}:
    raise ValueError('asm conversion pair requires exactly objects and provider')
  NAMES = OBJECT['objects']
  if not isinstance(NAMES, list) or len(NAMES) != 2 or not all(isinstance(NAME, str) and re.fullmatch(r'lbl_[0-9A-F]{8}', NAME) for NAME in NAMES) or len(set(NAMES)) != 2:
    raise ValueError('asm conversion pair requires two distinct ordered native-address names')
  PROVIDER = OBJECT['provider']
  if not isinstance(PROVIDER, str) or not PROVIDER or PROVIDER.strip() != PROVIDER or any(ord(CHAR) < 32 for CHAR in PROVIDER):
    raise ValueError('asm conversion pair requires one provider path')
  return {'objects': list(NAMES), 'provider': PROVIDER}


def asm_bias_pair_provider(OWNER, HEADERS, ST, CI, BIAS_NAMES, EXPECTED_BYTES):
  NAMES = [SECTION['name'] for SECTION in OWNER.secs]
  if len(NAMES) != 7 or set(NAMES) != {'', '.sdata2', '.symtab', '.strtab', '.shstrtab', '.comment', '.note.split'}:
    raise ValueError('asm conversion requires one ordinary original data-only dtk object')
  SD, = OWNER.sec_index('.sdata2')
  if HEADERS[SD][1:4] != [1, 2, 0] or HEADERS[SD][8:] != [8, 0] or not OWNER.secs[SD]['size'] or OWNER.secs[SD]['size'] % 8 or any(OWNER.rels.values()):
    raise ValueError('asm conversion provider payload section or relocations differ')
  if any(SECTION['size'] and HEADERS[INDEX][2] & 2 and INDEX != SD for INDEX, SECTION in enumerate(OWNER.secs)):
    raise ValueError('asm conversion provider has additional runtime storage')
  COMMENT = OWNER.sec_bytes(CI)
  RAW_SYMBOLS = OWNER.sec_bytes(ST)
  if HEADERS[ST][7] != 3 or len(OWNER.syms) < 4 or any(RAW_SYMBOLS[16 * INDEX + 13] for INDEX in range(len(OWNER.syms))):
    raise ValueError('asm conversion original provider symbol boundary differs')
  EMPTY, FILE, SECTION = OWNER.syms[:3]
  if EMPTY != dict(name='', value=0, size=0, type=0, bind=0, shndx=0) or COMMENT[44:52] != bytes(8):
    raise ValueError('asm conversion null symbol differs')
  if not FILE['name'] or FILE['value'] or FILE['size'] or FILE['type'] != 4 or FILE['bind'] or FILE['shndx'] != 0xFFF1 or COMMENT[52:60] != struct.pack('>II', 1, 0):
    raise ValueError('asm conversion original source-file record differs')
  if SECTION != dict(name='', value=0, size=0, type=3, bind=0, shndx=SD) or COMMENT[60:68] != struct.pack('>II', 8, 0):
    raise ValueError('asm conversion original section record differs')
  BASE = asm_zero_notes(OWNER, HEADERS, SD)
  DATA = OWNER.sec_bytes(SD)
  END = 0
  MATCHES = []
  SEEN = set()
  for INDEX, SYMBOL in enumerate(OWNER.syms[3:], 3):
    NAME = SYMBOL['name']
    ALIGN, FLAGS = struct.unpack_from('>II', COMMENT, 44 + 8 * INDEX)
    if not re.fullmatch(r'lbl_[0-9A-F]{8}', NAME) or NAME in SEEN or SYMBOL['type'] != 1 or SYMBOL['bind'] != 1 or SYMBOL['shndx'] != SD or SYMBOL['size'] not in (4, 8) or ALIGN != SYMBOL['size'] or FLAGS != 0x80000:
      raise ValueError('asm conversion provider objects must be unique complete strong retained native values')
    EXPECTED = (END + ALIGN - 1) & ~(ALIGN - 1)
    if SYMBOL['value'] != EXPECTED or int(NAME[4:], 16) != BASE + EXPECTED or EXPECTED + SYMBOL['size'] > len(DATA) or DATA[END:EXPECTED] != bytes(EXPECTED - END):
      raise ValueError('asm conversion provider objects overlap or have unproven gaps/addresses')
    END = EXPECTED + SYMBOL['size']
    SEEN.add(NAME)
    if NAME in BIAS_NAMES:
      MATCHES.append((INDEX, SYMBOL))
  if len(DATA) != ((END + 7) & ~7) or DATA[END:] != bytes(len(DATA) - END):
    raise ValueError('asm conversion provider tail is not its natural zero alignment')
  if len(MATCHES) != 2 or {SYMBOL['name'] for INDEX, SYMBOL in MATCHES} != set(BIAS_NAMES):
    raise ValueError('asm conversion requires two strong original conversion objects')
  for POSITION, NAME in enumerate(BIAS_NAMES):
    INDEX, VALUE = next((INDEX, SYMBOL) for INDEX, SYMBOL in MATCHES if SYMBOL['name'] == NAME)
    if VALUE['size'] != 8 or COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', 8, 0x80000) or DATA[VALUE['value']:VALUE['value'] + 8] != EXPECTED_BYTES[8 * POSITION:8 * POSITION + 8]:
      raise ValueError('asm conversion provider requires complete retained aligned matching bias objects')
  return BASE

def import_asm_bias_pair(INPUT, OUTPUT, NAMES, PROVIDER):
  OBJECT = asm_bias_pair_object({'asm_bias_pair_import': {'objects': NAMES, 'provider': str(PROVIDER)}})
  NAMES = OBJECT['objects']
  if Path(PROVIDER).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()):
    raise ValueError('asm conversion provider must differ from consumer and output')
  ELF, HEADERS, ST, CI, STR = read_asm_pair_object(INPUT)
  SI, TI = ELF.sec_index('.sdata2'), ELF.sec_index('.text')
  if len(SI) != 1 or len(TI) != 1:
    raise ValueError('asm conversion consumer requires one text and bias section')
  SI, TI = SI[0], TI[0]
  SIGNED, UNSIGNED = bytes.fromhex('4330000080000000'), bytes.fromhex('4330000000000000')
  PAYLOAD = ELF.sec_bytes(SI)
  if ELF.secs[SI]['size']!=16 or PAYLOAD not in (SIGNED+UNSIGNED, UNSIGNED+SIGNED) or HEADERS[SI][1:4] not in ([1,2,0], [1,3,0]) or ELF.secs[SI]['align'] != 8 or ELF.rels.get(SI):
    raise ValueError('asm conversion consumer must contain exactly the ordinary signed/unsigned pair')
  if HEADERS[TI][1:4] != [1,6,0] or ELF.secs[TI]['align'] != 4 or not ELF.secs[TI]['size'] or ELF.secs[TI]['size']%4 or any(S['size'] and HEADERS[I][2]&2 and I not in (SI,TI) for I,S in enumerate(ELF.secs)):
    raise ValueError('asm conversion consumer has unsupported text or extra runtime storage')
  COMMENT, SYMBOL_BYTES = ELF.sec_bytes(CI), ELF.sec_bytes(ST)
  FIRST = HEADERS[ST][7]
  if not 2 < FIRST <= len(ELF.syms) or any(SYMBOL_BYTES[16*I+13] for I in range(len(ELF.syms))) or not all(S['bind']==0 for S in ELF.syms[:FIRST]) or not all(S['bind'] in (1,2) for S in ELF.syms[FIRST:]):
    raise ValueError('asm conversion consumer requires ordinary local/global symbol order')
  MEMBERS = [(I,S) for I,S in enumerate(ELF.syms) if S['shndx']==SI]
  CONSTANTS = sorted([(I,S) for I,S in MEMBERS if S['type']==1],key=lambda ROW:ROW[1]['value'])
  SECTIONS = [(I,S) for I,S in MEMBERS if S['type']==3]
  if len(MEMBERS)!=3 or len(CONSTANTS)!=2 or len(SECTIONS)!=1:
    raise ValueError('asm conversion bias section requires exactly two objects and one section record')
  SSI, SECTION = SECTIONS[0]
  if SECTION['bind'] or SECTION['value'] or SECTION['size'] or COMMENT[44+8*SSI:52+8*SSI] != struct.pack('>II',8,0):
    raise ValueError('asm conversion section metadata differs')
  for POSITION,(INDEX,SYMBOL) in enumerate(CONSTANTS):
    if INDEX != FIRST-2+POSITION or SYMBOL['bind'] or SYMBOL['value'] != 8*POSITION or SYMBOL['size']!=8 or not re.fullmatch(r'@\d+',SYMBOL['name']) or COMMENT[44+8*INDEX:52+8*INDEX]!=struct.pack('>II',8,0):
      raise ValueError('asm conversion objects must be the final two ordinary unforced anonymous locals')
  FUNCTIONS = [(I,S) for I,S in enumerate(ELF.syms) if S['type']==2 and S['shndx'] not in (0,0xFFF1)]
  if len(FUNCTIONS)!=1:
    raise ValueError('asm conversion consumer requires one complete function')
  FI, FUNCTION = FUNCTIONS[0]
  if not game_function(FUNCTION['name']) or FUNCTION['bind']!=1 or FUNCTION['shndx']!=TI or FUNCTION['value'] or FUNCTION['size']!=ELF.secs[TI]['size'] or COMMENT[44+8*FI:52+8*FI]!=struct.pack('>II',4,0):
    raise ValueError('asm conversion function extent or retention differs')
  if set(NAMES) & {S['name'] for S in ELF.syms}:
    raise ValueError('asm conversion import name already exists')
  USES = {I:0 for I,S in CONSTANTS}
  for INDEX,ROWS in ELF.rels.items():
    SEEN = set()
    for OFFSET,KIND,SYMBOL_INDEX,ADDEND in ROWS:
      WIDTH = 2 if KIND in (4,5,6) else 4
      if not 0<=INDEX<len(ELF.secs) or KIND not in (1,4,5,6,10,109) or not 0<=SYMBOL_INDEX<len(ELF.syms) or OFFSET<0 or OFFSET%WIDTH or OFFSET+WIDTH>ELF.secs[INDEX]['size'] or OFFSET//4 in SEEN:
        raise ValueError('asm conversion relocation metadata is unsupported or overlapping')
      SEEN.add(OFFSET//4)
      if ELF.syms[SYMBOL_INDEX]['shndx']!=SI:
        continue
      if INDEX!=TI or SYMBOL_INDEX not in USES or KIND!=109 or ADDEND or OFFSET%4:
        raise ValueError('asm conversion bias has an unsupported reference or escape')
      WORD = struct.unpack_from('>I',ELF.sec_bytes(TI),OFFSET)[0]
      if WORD>>26!=50 or (WORD>>16)&31 not in (0,2) or WORD&0xFFFF:
        raise ValueError('asm conversion bias requires direct SDA21 double loads')
      USES[SYMBOL_INDEX] += 1
  if not all(USES.values()):
    raise ValueError('asm conversion bias object is unused')
  OWNER, OH, OST, OCI, OSTR = read_asm_pair_object(PROVIDER)
  asm_bias_pair_provider(OWNER, OH, OST, OCI, NAMES, PAYLOAD)
  SYMBOLS, STRINGS = bytearray(ELF.sec_bytes(ST)), bytearray(ELF.sec_bytes(STR))
  for (INDEX,SYMBOL),NAME in zip(CONSTANTS,NAMES):
    struct.pack_into('>I',SYMBOLS,16*INDEX,len(STRINGS))
    SYMBOLS[16*INDEX+12] = 0x21
    STRINGS.extend(NAME.encode('ascii')+b'\0')
  HEADERS[ST][7] = FIRST-2
  write_sections(INPUT,ELF,HEADERS,{ST:SYMBOLS,STR:STRINGS},OUTPUT)


def dispatch_asm_bias_pair(INPUT, OUTPUT, MANIFEST):
  OBJECT = asm_bias_pair_object(MANIFEST)
  import_asm_bias_pair(INPUT, OUTPUT, OBJECT['objects'], OBJECT['provider'])


def asm_bias_single_provider(OWNER, HEADERS, ST, CI, BIAS_NAMES, EXPECTED_BYTES):
  NAMES = [SECTION['name'] for SECTION in OWNER.secs]
  if len(NAMES) != 7 or set(NAMES) != {'', '.sdata2', '.symtab', '.strtab', '.shstrtab', '.comment', '.note.split'}:
    raise ValueError('asm conversion requires one ordinary original data-only dtk object')
  SD, = OWNER.sec_index('.sdata2')
  if HEADERS[SD][1:4] != [1, 2, 0] or HEADERS[SD][8:] != [8, 0] or not OWNER.secs[SD]['size'] or OWNER.secs[SD]['size'] % 8 or any(OWNER.rels.values()):
    raise ValueError('asm conversion provider payload section or relocations differ')
  if any(SECTION['size'] and HEADERS[INDEX][2] & 2 and INDEX != SD for INDEX, SECTION in enumerate(OWNER.secs)):
    raise ValueError('asm conversion provider has additional runtime storage')
  COMMENT = OWNER.sec_bytes(CI)
  RAW_SYMBOLS = OWNER.sec_bytes(ST)
  if HEADERS[ST][7] != 3 or len(OWNER.syms) < 4 or any(RAW_SYMBOLS[16 * INDEX + 13] for INDEX in range(len(OWNER.syms))):
    raise ValueError('asm conversion original provider symbol boundary differs')
  EMPTY, FILE, SECTION = OWNER.syms[:3]
  if EMPTY != dict(name='', value=0, size=0, type=0, bind=0, shndx=0) or COMMENT[44:52] != bytes(8):
    raise ValueError('asm conversion null symbol differs')
  if not FILE['name'] or FILE['value'] or FILE['size'] or FILE['type'] != 4 or FILE['bind'] or FILE['shndx'] != 0xFFF1 or COMMENT[52:60] != struct.pack('>II', 1, 0):
    raise ValueError('asm conversion original source-file record differs')
  if SECTION != dict(name='', value=0, size=0, type=3, bind=0, shndx=SD) or COMMENT[60:68] != struct.pack('>II', 8, 0):
    raise ValueError('asm conversion original section record differs')
  BASE = asm_zero_notes(OWNER, HEADERS, SD)
  DATA = OWNER.sec_bytes(SD)
  EXPECTED_PROVIDER = bytes.fromhex('43300000800000003f800000000000003e800000c2480000c000000040400000bf800000bf060a92406a927f402000003dcccccdbdcccccdc0400000000000003f8000000000000021170dcd191e28cd')
  if DATA != EXPECTED_PROVIDER or BASE != 0x803799D8:
    raise ValueError('signed bias provider must preserve all 80 native bytes')
  END = 0
  MATCHES = []
  SEEN = set()
  for INDEX, SYMBOL in enumerate(OWNER.syms[3:], 3):
    NAME = SYMBOL['name']
    ALIGN, FLAGS = struct.unpack_from('>II', COMMENT, 44 + 8 * INDEX)
    if not re.fullmatch(r'lbl_[0-9A-F]{8}', NAME) or NAME in SEEN or SYMBOL['type'] != 1 or SYMBOL['bind'] != 1 or SYMBOL['shndx'] != SD or SYMBOL['size'] not in (4, 8) or (ALIGN not in (4, 8) or ALIGN > SYMBOL['size']) or FLAGS != 0x80000:
      raise ValueError('asm conversion provider objects must be unique complete strong retained native values')
    EXPECTED = (END + ALIGN - 1) & ~(ALIGN - 1)
    if SYMBOL['value'] != EXPECTED or int(NAME[4:], 16) != BASE + EXPECTED or EXPECTED + SYMBOL['size'] > len(DATA) or DATA[END:EXPECTED] != bytes(EXPECTED - END):
      raise ValueError('asm conversion provider objects overlap or have unproven gaps/addresses')
    END = EXPECTED + SYMBOL['size']
    SEEN.add(NAME)
    if NAME in BIAS_NAMES:
      MATCHES.append((INDEX, SYMBOL))
  if len(DATA) != ((END + 7) & ~7) or DATA[END:] != bytes(len(DATA) - END):
    raise ValueError('asm conversion provider tail is not its natural zero alignment')
  if len(MATCHES) != 1 or {SYMBOL['name'] for INDEX, SYMBOL in MATCHES} != set(BIAS_NAMES):
    raise ValueError('asm conversion requires one strong original conversion object')
  for POSITION, NAME in enumerate(BIAS_NAMES):
    INDEX, VALUE = next((INDEX, SYMBOL) for INDEX, SYMBOL in MATCHES if SYMBOL['name'] == NAME)
    if VALUE['size'] != 8 or COMMENT[44 + 8 * INDEX:52 + 8 * INDEX] != struct.pack('>II', 8, 0x80000) or DATA[VALUE['value']:VALUE['value'] + 8] != EXPECTED_BYTES[8 * POSITION:8 * POSITION + 8]:
      raise ValueError('asm conversion provider requires complete retained aligned matching bias objects')
  return BASE

def import_asm_bias_single(INPUT, OUTPUT, NAMES, PROVIDER):
  if NAMES != ['lbl_803799D8']:
    raise ValueError('expected one native-address signed bias name')
  if Path(PROVIDER).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()):
    raise ValueError('asm conversion provider must differ from consumer and output')
  ELF, HEADERS, ST, CI, STR = read_asm_pair_object(INPUT)
  SI, TI = ELF.sec_index('.sdata2'), ELF.sec_index('.text')
  if len(SI) != 1 or len(TI) != 1:
    raise ValueError('asm conversion consumer requires one text and bias section')
  SI, TI = SI[0], TI[0]
  SIGNED, UNSIGNED = bytes.fromhex('4330000080000000'), bytes.fromhex('4330000000000000')
  PAYLOAD = ELF.sec_bytes(SI)
  if ELF.secs[SI]['size']!=8 or PAYLOAD != SIGNED or HEADERS[SI][1:4] not in ([1,2,0], [1,3,0]) or ELF.secs[SI]['align'] != 8 or ELF.rels.get(SI):
    raise ValueError('asm conversion consumer must contain exactly the ordinary signed bias')
  if HEADERS[TI][1:4] != [1,6,0] or ELF.secs[TI]['align'] != 4 or not ELF.secs[TI]['size'] or ELF.secs[TI]['size']%4 or any(S['size'] and HEADERS[I][2]&2 and I not in (SI,TI) for I,S in enumerate(ELF.secs)):
    raise ValueError('asm conversion consumer has unsupported text or extra runtime storage')
  COMMENT, SYMBOL_BYTES = ELF.sec_bytes(CI), ELF.sec_bytes(ST)
  FIRST = HEADERS[ST][7]
  if not 2 < FIRST <= len(ELF.syms) or any(SYMBOL_BYTES[16*I+13] for I in range(len(ELF.syms))) or not all(S['bind']==0 for S in ELF.syms[:FIRST]) or not all(S['bind'] in (1,2) for S in ELF.syms[FIRST:]):
    raise ValueError('asm conversion consumer requires ordinary local/global symbol order')
  MEMBERS = [(I,S) for I,S in enumerate(ELF.syms) if S['shndx']==SI]
  CONSTANTS = sorted([(I,S) for I,S in MEMBERS if S['type']==1],key=lambda ROW:ROW[1]['value'])
  SECTIONS = [(I,S) for I,S in MEMBERS if S['type']==3]
  if len(MEMBERS)!=2 or len(CONSTANTS)!=1 or len(SECTIONS)!=1:
    raise ValueError('asm conversion bias section requires exactly one object and one section record')
  SSI, SECTION = SECTIONS[0]
  if SECTION['bind'] or SECTION['value'] or SECTION['size'] or COMMENT[44+8*SSI:52+8*SSI] != struct.pack('>II',8,0):
    raise ValueError('asm conversion section metadata differs')
  for POSITION,(INDEX,SYMBOL) in enumerate(CONSTANTS):
    if INDEX != FIRST-1+POSITION or SYMBOL['bind'] or SYMBOL['value'] != 8*POSITION or SYMBOL['size']!=8 or not re.fullmatch(r'@\d+',SYMBOL['name']) or COMMENT[44+8*INDEX:52+8*INDEX]!=struct.pack('>II',8,0):
      raise ValueError('asm conversion objects must be the final one ordinary unforced anonymous local')
  FUNCTIONS = [(I,S) for I,S in enumerate(ELF.syms) if S['type']==2 and S['shndx'] not in (0,0xFFF1)]
  if len(FUNCTIONS)!=1:
    raise ValueError('asm conversion consumer requires one complete function')
  FI, FUNCTION = FUNCTIONS[0]
  if not game_function(FUNCTION['name']) or FUNCTION['bind']!=1 or FUNCTION['shndx']!=TI or FUNCTION['value'] or FUNCTION['size']!=ELF.secs[TI]['size'] or COMMENT[44+8*FI:52+8*FI]!=struct.pack('>II',4,0):
    raise ValueError('asm conversion function extent or retention differs')
  if set(NAMES) & {S['name'] for S in ELF.syms}:
    raise ValueError('asm conversion import name already exists')
  USES = {I:0 for I,S in CONSTANTS}
  for INDEX,ROWS in ELF.rels.items():
    SEEN = set()
    for OFFSET,KIND,SYMBOL_INDEX,ADDEND in ROWS:
      WIDTH = 2 if KIND in (4,5,6) else 4
      if not 0<=INDEX<len(ELF.secs) or KIND not in (1,4,5,6,10,109) or not 0<=SYMBOL_INDEX<len(ELF.syms) or OFFSET<0 or OFFSET%WIDTH or OFFSET+WIDTH>ELF.secs[INDEX]['size'] or OFFSET//4 in SEEN:
        raise ValueError('asm conversion relocation metadata is unsupported or overlapping')
      SEEN.add(OFFSET//4)
      if ELF.syms[SYMBOL_INDEX]['shndx']!=SI:
        continue
      if INDEX!=TI or SYMBOL_INDEX not in USES or KIND!=109 or ADDEND or OFFSET%4:
        raise ValueError('asm conversion bias has an unsupported reference or escape')
      WORD = struct.unpack_from('>I',ELF.sec_bytes(TI),OFFSET)[0]
      if WORD>>26!=50 or (WORD>>16)&31 not in (0,2) or WORD&0xFFFF:
        raise ValueError('asm conversion bias requires direct SDA21 double loads')
      USES[SYMBOL_INDEX] += 1
  if not all(USES.values()):
    raise ValueError('asm conversion bias object is unused')
  OWNER, OH, OST, OCI, OSTR = read_asm_pair_object(PROVIDER)
  asm_bias_single_provider(OWNER, OH, OST, OCI, NAMES, PAYLOAD)
  SYMBOLS, STRINGS = bytearray(ELF.sec_bytes(ST)), bytearray(ELF.sec_bytes(STR))
  for (INDEX,SYMBOL),NAME in zip(CONSTANTS,NAMES):
    struct.pack_into('>I',SYMBOLS,16*INDEX,len(STRINGS))
    SYMBOLS[16*INDEX+12] = 0x21
    STRINGS.extend(NAME.encode('ascii')+b'\0')
  HEADERS[ST][7] = FIRST-1
  write_sections(INPUT,ELF,HEADERS,{ST:SYMBOLS,STR:STRINGS},OUTPUT)


def asm_bias_single_object(MANIFEST):
  if not isinstance(MANIFEST, dict) or set(MANIFEST) != {'asm_bias_single_import'}:
    raise ValueError('expected one original assembly signed-bias profile')
  OBJECT = MANIFEST['asm_bias_single_import']
  if not isinstance(OBJECT, dict) or set(OBJECT) != {'name', 'provider'} or OBJECT['name'] != 'lbl_803799D8':
    raise ValueError('expected the native signed bias and provider')
  PROVIDER = OBJECT['provider']
  if not isinstance(PROVIDER, str) or not PROVIDER or PROVIDER.strip() != PROVIDER or any(ord(CHAR) < 32 for CHAR in PROVIDER):
    raise ValueError('expected one provider path')
  return OBJECT


def dispatch_asm_bias_single(INPUT, OUTPUT, MANIFEST):
  OBJECT = asm_bias_single_object(MANIFEST)
  import_asm_bias_single(INPUT, OUTPUT, [OBJECT['name']], OBJECT['provider'])


def bias_providers(MANIFEST):
  if isinstance(MANIFEST,dict) and set(MANIFEST)=={'steps'}:
    try:
      from .string_pool_import import providers as step_providers
    except ImportError:
      from string_pool_import import providers as step_providers
    return step_providers(MANIFEST)
  if isinstance(MANIFEST,dict) and set(MANIFEST)=={'tu_literal_import'}:
    try:
      from .tu_literal_import import providers as tu_providers
    except ImportError:
      from tu_literal_import import providers as tu_providers
    return tu_providers(MANIFEST)
  if isinstance(MANIFEST,dict) and set(MANIFEST)=={'literal_bias_import'}:
    try:
      from .literal_import import providers
    except ImportError:
      from literal_import import providers
    return providers(MANIFEST)
  if isinstance(MANIFEST,dict) and set(MANIFEST)=={'split_table_bias_import'}:
    return split_table_bias_providers(MANIFEST)
  if isinstance(MANIFEST,dict) and set(MANIFEST)=={'split_bias_pair_import'}:
    return [Path(OBJECT['provider']) for OBJECT in split_bias_objects(MANIFEST)]
  PROVIDER = bias_provider(MANIFEST)
  return [] if PROVIDER is None else [PROVIDER]


def bias_provider(MANIFEST):
  if isinstance(MANIFEST, dict) and set(MANIFEST) == {'vtable_import'}:
    IMPORT = MANIFEST['vtable_import']
    if not isinstance(IMPORT, dict) or set(IMPORT) != {'name', 'native', 'provider'}:
      raise ValueError('vtable import requires compiler and native names and a provider path')
    if not re.fullmatch(r'lbl_[0-9A-F]{8}', IMPORT['native']) or IMPORT['name'] != '__vt__9V' + IMPORT['native'][4:]:
      raise ValueError('vtable import requires corresponding address-based names')
    return Path(IMPORT['provider'])
  if isinstance(MANIFEST, dict) and set(MANIFEST) == {'weak_suffix'}:
    return None
  if isinstance(MANIFEST, dict) and set(MANIFEST) == {'asm_bias_single_import'}:
    return Path(asm_bias_single_object(MANIFEST)['provider'])
  if isinstance(MANIFEST, dict) and set(MANIFEST) == {'asm_bias_pair_import'}:
    return Path(asm_bias_pair_object(MANIFEST)['provider'])
  if isinstance(MANIFEST,dict) and set(MANIFEST)=={'literal_pool_import'}:
    return Path(literal_pool_object(MANIFEST)['provider'])
  if isinstance(MANIFEST, dict) and set(MANIFEST) == {'asm_zero_import'}:
    return Path(asm_zero_object(MANIFEST)['provider'])
  if isinstance(MANIFEST, list):
    return None
  if isinstance(MANIFEST, dict) and set(MANIFEST) == {'jump_table_import'}:
    IMPORT = MANIFEST['jump_table_import']
    if not isinstance(IMPORT, dict) or set(IMPORT) != {'table', 'function', 'provider'} or not isinstance(IMPORT['provider'], str) or not IMPORT['provider'] or not isinstance(IMPORT['table'], str) or not re.fullmatch(r'jumptable_[0-9A-F]{8}', IMPORT['table']) or not isinstance(IMPORT['function'], str) or not game_function(IMPORT['function']):
      raise ValueError('jump-table import requires exact native table/function names and provider path')
    return Path(IMPORT['provider'])
  if isinstance(MANIFEST, dict) and set(MANIFEST) == {'half_signed_import'}:
    IMPORT = MANIFEST['half_signed_import']
    if not isinstance(IMPORT, dict) or set(IMPORT) != {'half', 'bias', 'provider'} or not isinstance(IMPORT['provider'], str) or not IMPORT['provider'] or not isinstance(IMPORT['half'], str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', IMPORT['half']) or not isinstance(IMPORT['bias'], str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', IMPORT['bias']) or IMPORT['half'] == IMPORT['bias']:
      raise ValueError('half/signed import requires distinct half/bias names and provider path')
    return Path(IMPORT['provider'])
  if isinstance(MANIFEST, dict) and set(MANIFEST) == {'one_zero_signed_import'}:
    IMPORT = MANIFEST['one_zero_signed_import']
    if not isinstance(IMPORT, dict) or set(IMPORT) != {'one', 'zero', 'bias', 'provider'} or not isinstance(IMPORT['provider'], str) or not IMPORT['provider'] or not isinstance(IMPORT['one'], str) or not re.fullmatch(r'POOL_ONE_[0-9A-F]{8}', IMPORT['one']) or not isinstance(IMPORT['zero'], str) or not re.fullmatch(r'POOL_ZERO_[0-9A-F]{8}', IMPORT['zero']) or not isinstance(IMPORT['bias'], str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', IMPORT['bias']) or IMPORT['one'] == IMPORT['bias']:
      raise ValueError('one/zero/signed import requires exact distinct names and provider path')
    return Path(IMPORT['provider'])
  if isinstance(MANIFEST, dict) and set(MANIFEST) == {'half_unsigned_signed_import'}:
    IMPORT = MANIFEST['half_unsigned_signed_import']
    if not isinstance(IMPORT, dict) or set(IMPORT) != {'half', 'unsigned', 'signed', 'provider'} or not isinstance(IMPORT['provider'], str) or not IMPORT['provider'] or not isinstance(IMPORT['half'], str) or not re.fullmatch(r'POOL_HALF_[0-9A-F]{8}', IMPORT['half']) or not isinstance(IMPORT['unsigned'], str) or not re.fullmatch(r'POOL_UNSIGNED_[0-9A-F]{8}', IMPORT['unsigned']) or not isinstance(IMPORT['signed'], str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', IMPORT['signed']):
      raise ValueError('half/unsigned/signed import requires exact names and provider path')
    return Path(IMPORT['provider'])
  if isinstance(MANIFEST, dict) and set(MANIFEST) == {'zero_signed_import'}:
    IMPORT = MANIFEST['zero_signed_import']
    if not isinstance(IMPORT, dict) or set(IMPORT) != {'zero', 'bias', 'provider'} or not isinstance(IMPORT['provider'], str) or not IMPORT['provider'] or not isinstance(IMPORT['zero'], str) or not re.fullmatch(r'POOL_ZERO_[0-9A-F]{8}', IMPORT['zero']) or not isinstance(IMPORT['bias'], str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', IMPORT['bias']):
      raise ValueError('zero/signed import requires exact zero/bias names and provider path')
    return Path(IMPORT['provider'])
  if isinstance(MANIFEST, dict) and set(MANIFEST) == {'joint_table_bias_import'}:
    IMPORT = MANIFEST['joint_table_bias_import']
    if not isinstance(IMPORT, dict) or set(IMPORT) != {'table', 'bias', 'provider'} or not isinstance(IMPORT['provider'], str) or not IMPORT['provider'] or not isinstance(IMPORT['table'], str) or not re.fullmatch(r'jumptable_[0-9A-F]{8}', IMPORT['table']) or not isinstance(IMPORT['bias'], str) or not re.fullmatch(r'lbl_[0-9A-F]{8}', IMPORT['bias']):
      raise ValueError('joint import requires native table/bias names and provider path')
    return Path(IMPORT['provider'])
  if not isinstance(MANIFEST, dict) or set(MANIFEST) not in ({'bias_import'}, {'bias_pair_import'}):
    raise ValueError('expected aliases or one bias import operation')
  KEY, = MANIFEST
  IMPORT = MANIFEST[KEY]
  FIELDS = {'name', 'provider'} if KEY == 'bias_import' else {'names', 'provider'}
  if not isinstance(IMPORT, dict) or set(IMPORT) != FIELDS or not isinstance(IMPORT['provider'], str) or not IMPORT['provider']:
    raise ValueError('bias import requires names and a provider object path')
  NAMES = [IMPORT['name']] if KEY == 'bias_import' else IMPORT['names']
  if not isinstance(NAMES, list) or len(NAMES) != (1 if KEY == 'bias_import' else 2) or not all(isinstance(NAME, str) and NAME for NAME in NAMES) or len(set(NAMES)) != len(NAMES):
    raise ValueError('bias import requires distinct names')
  return Path(IMPORT['provider'])


def main():
  PARSER = argparse.ArgumentParser(description=__doc__)
  PARSER.add_argument('object', type=Path)
  PARSER.add_argument('manifest', type=Path)
  ARGS = PARSER.parse_args()
  try:
    MANIFEST = json.loads(ARGS.manifest.read_text())
    PROVIDERS = bias_providers(MANIFEST)
    PROVIDER = PROVIDERS[0] if PROVIDERS else None
    if isinstance(MANIFEST, dict) and 'weak_suffix' in MANIFEST:
      from weak_suffix import transform
      transform(ARGS.object, ARGS.object, MANIFEST)
    elif isinstance(MANIFEST,dict) and 'steps' in MANIFEST:
      from string_pool_import import run as steps_run
      steps_run(ARGS.object,ARGS.object,MANIFEST)
    elif isinstance(MANIFEST,dict) and 'tu_literal_import' in MANIFEST:
      from tu_literal_import import transform as tu_literal_transform
      tu_literal_transform(ARGS.object,ARGS.object,MANIFEST)
    elif isinstance(MANIFEST,dict) and 'literal_bias_import' in MANIFEST:
      from literal_import import transform as literal_transform
      literal_transform(ARGS.object,ARGS.object,MANIFEST)
    elif isinstance(MANIFEST,dict) and 'split_table_bias_import' in MANIFEST:
      apply_split_table_bias_manifest(ARGS.object,ARGS.object,MANIFEST)
    elif isinstance(MANIFEST,dict) and 'split_bias_pair_import' in MANIFEST:
      import_split_bias_pair(ARGS.object,ARGS.object,split_bias_objects(MANIFEST))
    elif isinstance(MANIFEST,dict) and 'literal_pool_import' in MANIFEST:
      IMPORT=literal_pool_object(MANIFEST)
      import_literal_pool(ARGS.object,ARGS.object,IMPORT['name'],IMPORT['provider'])
    elif isinstance(MANIFEST, dict) and 'vtable_import' in MANIFEST:
      import_vtable(ARGS.object, ARGS.object, MANIFEST['vtable_import'], PROVIDER)
    elif isinstance(MANIFEST, dict) and 'asm_bias_single_import' in MANIFEST:
      dispatch_asm_bias_single(ARGS.object, ARGS.object, MANIFEST)
    elif isinstance(MANIFEST, dict) and 'asm_bias_pair_import' in MANIFEST:
      dispatch_asm_bias_pair(ARGS.object, ARGS.object, MANIFEST)
    elif isinstance(MANIFEST, dict) and 'asm_zero_import' in MANIFEST:
      dispatch_asm_zero(ARGS.object, ARGS.object, MANIFEST)
    elif PROVIDER is None:
      export_aliases(ARGS.object, ARGS.object, MANIFEST)
    elif 'jump_table_import' in MANIFEST:
      IMPORT = MANIFEST['jump_table_import']
      import_jump_table(ARGS.object, ARGS.object, IMPORT['table'], IMPORT['function'], PROVIDER)
    elif 'half_signed_import' in MANIFEST:
      IMPORT = MANIFEST['half_signed_import']
      import_half_signed(ARGS.object, ARGS.object, IMPORT['half'], IMPORT['bias'], PROVIDER)
    elif 'one_zero_signed_import' in MANIFEST:
      IMPORT = MANIFEST['one_zero_signed_import']
      import_one_zero_signed(ARGS.object, ARGS.object, IMPORT['one'], IMPORT['zero'], IMPORT['bias'], PROVIDER)
    elif 'half_unsigned_signed_import' in MANIFEST:
      IMPORT = MANIFEST['half_unsigned_signed_import']
      import_half_unsigned_signed(ARGS.object, ARGS.object, IMPORT['half'], IMPORT['unsigned'], IMPORT['signed'], PROVIDER)
    elif 'zero_signed_import' in MANIFEST:
      IMPORT = MANIFEST['zero_signed_import']
      import_zero_signed(ARGS.object, ARGS.object, IMPORT['zero'], IMPORT['bias'], PROVIDER)
    elif 'joint_table_bias_import' in MANIFEST:
      IMPORT = MANIFEST['joint_table_bias_import']
      import_joint_table_bias(ARGS.object, ARGS.object, IMPORT['table'], IMPORT['bias'], PROVIDER)
    elif 'bias_import' in MANIFEST:
      import_bias(ARGS.object, ARGS.object, MANIFEST['bias_import']['name'], PROVIDER)
    else:
      import_biases(ARGS.object, ARGS.object, MANIFEST['bias_pair_import']['names'], PROVIDER)
  except (KeyError, ValueError) as ERROR:
    PARSER.error(str(ERROR))


if __name__ == '__main__':
  main()
