# literal_bias_import: binds a consumer's anonymous float literals and conversion biases to their native pool
# owners. each literal must equal a strong object in an original dtk sdata2 object at its native address, each
# bias a strong alias in a compiled provider or a strong object at its native address in a dtk object. the
# consumer objects become weak globals with the native names so the provider definitions win at link time, like
# the bias_import profiles in mwcc_aliases.py. a literal the source also reads by address keeps its existing
# undefined reference, and its loads move to it. the manifest may instead give literal_providers and
# bias_providers lists: each name must then be defined by exactly one listed provider and every provider must
# own at least one name. a unit with a dead string-pool helper passes a context from string_pool_import
import re
import struct
from pathlib import Path

NAME_RE = r'lbl_[0-9A-F]{8}'


SINGLE_KEYS = {'literals', 'literal_provider', 'biases', 'bias_provider'}
MULTI_KEYS = {'literals', 'literal_providers', 'biases', 'bias_providers'}


def path_ok(VALUE):
  return isinstance(VALUE, str) and VALUE and VALUE.strip() == VALUE and not any(ord(C) < 32 for C in VALUE)


def profile(MANIFEST):
  if not isinstance(MANIFEST, dict) or set(MANIFEST) != {'literal_bias_import'}:
    raise ValueError('expected one literal_bias_import profile')
  P = MANIFEST['literal_bias_import']
  if not isinstance(P, dict) or set(P) not in (SINGLE_KEYS, MULTI_KEYS):
    raise ValueError('literal/bias import requires literals, biases and both providers')
  # the provider-list form may bind biases alone, with empty literal and literal provider lists
  BIAS_ONLY = set(P) == MULTI_KEYS and P.get('literals') == [] and P.get('literal_providers') == []
  for KEY in ('literals', 'biases'):
    EMPTY_OK = KEY == 'literals' and BIAS_ONLY
    if not isinstance(P[KEY], list) or not (P[KEY] or EMPTY_OK) or not all(isinstance(N, str) and re.fullmatch(NAME_RE, N) for N in P[KEY]):
      raise ValueError('literal/bias import names must be native lbl_ addresses')
  if len(P['biases']) > 2 or len(set(P['literals'] + P['biases'])) != len(P['literals']) + len(P['biases']):
    raise ValueError('literal/bias import names must be distinct, at most two biases')
  if set(P) == SINGLE_KEYS:
    for KEY in ('literal_provider', 'bias_provider'):
      if not path_ok(P[KEY]):
        raise ValueError('literal/bias import requires provider paths')
  else:
    for KEY in ('literal_providers', 'bias_providers'):
      EMPTY_OK = KEY == 'literal_providers' and BIAS_ONLY
      if not isinstance(P[KEY], list) or not (P[KEY] or EMPTY_OK) or not all(path_ok(V) for V in P[KEY]) or len(set(P[KEY])) != len(P[KEY]):
        raise ValueError('literal/bias import requires distinct provider path lists')
  return P


def providers(MANIFEST):
  P = profile(MANIFEST)
  if 'literal_provider' in P:
    return list(dict.fromkeys([Path(P['literal_provider']), Path(P['bias_provider'])]))
  return list(dict.fromkeys(Path(V) for V in P['literal_providers'] + P['bias_providers']))


def owned_bytes(PATHS, NAMES, READER):
  # every name needs exactly one defining provider and every provider must own a name
  from mwcc_aliases import read_object
  DEFINES = []
  for PATH in PATHS:
    DEFINES.append({S['name'] for S in read_object(PATH)[0].syms if S['shndx'] != 0})
  OWNER = {}
  for NAME in NAMES:
    HITS = [I for I, D in enumerate(DEFINES) if NAME in D]
    if len(HITS) != 1:
      raise ValueError('%s must be defined by exactly one provider' % NAME)
    OWNER[NAME] = HITS[0]
  if set(OWNER.values()) != set(range(len(PATHS))):
    raise ValueError('every provider must own at least one listed name')
  VALUES = {}
  for I, PATH in enumerate(PATHS):
    GROUP = [N for N in NAMES if OWNER[N] == I]
    VALUES.update(zip(GROUP, READER(PATH, GROUP)))
  return [VALUES[N] for N in NAMES]


def compiled_literal_bytes(PATH, NAMES, O, H):
  # a compiled unit proves its sdata2 address through its splits.txt range
  try:
    from string_pool_import import segment_start
  except ImportError:
    from .string_pool_import import segment_start
  SD = O.sec_index('.sdata2')
  if len(SD) != 1 or O.rels.get(SD[0]):
    raise ValueError('compiled literal provider needs one sdata2 section without relocations')
  SD = SD[0]
  BASE = segment_start(PATH, '.sdata2', SD, H, O)
  DATA = O.sec_bytes(SD)
  OUT = []
  for NAME in NAMES:
    # a provider that also reads the name through an extern keeps an undefined row beside its definition (r332)
    ROWS = [S for S in O.syms if S['name'] == NAME and S['shndx'] != 0]
    if len(ROWS) != 1:
      raise ValueError('literal provider needs one %s' % NAME)
    S = ROWS[0]
    if S['bind'] != 1 or S['type'] not in (1, 3) or S['shndx'] != SD or BASE + S['value'] != int(NAME[4:], 16) or S['value'] + 4 > len(DATA):
      raise ValueError('compiled literal provider %s must be a strong name at its native address' % NAME)
    OUT.append(DATA[S['value']:S['value'] + 4])
  return OUT


def literal_provider_bytes(PATH, NAMES):
  from mwcc_aliases import read_object, asm_zero_notes
  O, H, ST, CI, STR = read_object(PATH)
  if not O.sec_index('.note.split'):
    return compiled_literal_bytes(PATH, NAMES, O, H)
  if {S['name'] for S in O.secs} != {'', '.sdata2', '.symtab', '.strtab', '.shstrtab', '.comment', '.note.split'} or len(O.secs) != 7:
    raise ValueError('literal provider must be one original data-only dtk object')
  SD, = O.sec_index('.sdata2')
  if any(O.rels.values()) or any(S['size'] and H[I][2] & 2 and I != SD for I, S in enumerate(O.secs)):
    raise ValueError('literal provider has relocations or other runtime storage')
  BASE = asm_zero_notes(O, H, SD)
  DATA = O.sec_bytes(SD)
  OUT = []
  for NAME in NAMES:
    ROWS = [S for S in O.syms if S['name'] == NAME]
    if len(ROWS) != 1:
      raise ValueError('literal provider needs one %s' % NAME)
    S = ROWS[0]
    if S['bind'] != 1 or S['type'] != 1 or S['shndx'] != SD or S['size'] != 4 or BASE + S['value'] != int(NAME[4:], 16) or S['value'] + 4 > len(DATA):
      raise ValueError('literal provider %s must be a strong four-byte object at its native address' % NAME)
    OUT.append(DATA[S['value']:S['value'] + 4])
  return OUT


def bias_provider_bytes(PATH, NAMES):
  from mwcc_aliases import read_object
  O, H, ST, CI, STR = read_object(PATH)
  SD = O.sec_index('.sdata2')
  if len(SD) != 1 or O.rels.get(SD[0]):
    raise ValueError('bias provider needs one sdata2 section without relocations')
  SD = SD[0]
  DATA, COMMENT = O.sec_bytes(SD), O.sec_bytes(CI)
  # an original dtk object also proves each bias sits at its native address
  BASE = None
  if O.sec_index('.note.split'):
    from mwcc_aliases import asm_zero_notes
    BASE = asm_zero_notes(O, H, SD)
  OUT = []
  for NAME in NAMES:
    ROWS = [(I, S) for I, S in enumerate(O.syms) if S['name'] == NAME]
    if len(ROWS) != 1:
      raise ValueError('bias provider needs one %s' % NAME)
    I, S = ROWS[0]
    if S['bind'] != 1 or S['shndx'] != SD or S['value'] % 8 or S['value'] + 8 > len(DATA) or struct.unpack_from('>I', COMMENT, 44 + 8 * I)[0] != 8:
      raise ValueError('bias provider %s must be a strong aligned alias' % NAME)
    if BASE is not None and (S['type'] != 1 or S['size'] != 8 or BASE + S['value'] != int(NAME[4:], 16)):
      raise ValueError('bias provider %s must be a strong eight-byte object at its native address' % NAME)
    VALUE = DATA[S['value']:S['value'] + 8]
    if VALUE not in (bytes.fromhex('4330000080000000'), bytes.fromhex('4330000000000000')):
      raise ValueError('bias provider %s is not a conversion bias' % NAME)
    OUT.append(VALUE)
  return OUT


def transform(INPUT, OUTPUT, MANIFEST, CTX=None):
  from mwcc_aliases import read_object, write_sections
  P = profile(MANIFEST)
  LITERALS, BIASES = P['literals'], P['biases']
  RETIRED = set(CTX['retired']) if CTX else set()
  PAD = CTX['pad'] if CTX else None
  if any(Path(V).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()) for V in providers(MANIFEST)):
    raise ValueError('literal/bias provider cannot be the consumer')
  E, H, ST, CI, STR = read_object(INPUT)
  SI, TI = E.sec_index('.sdata2'), E.sec_index('.text')
  if len(SI) != 1 or len(TI) != 1:
    raise ValueError('literal/bias consumer needs one text and one sdata2 section')
  SI, TI = SI[0], TI[0]
  if H[SI][1:4] not in ([1, 2, 0], [1, 3, 0]) or E.secs[SI]['align'] != 8 or E.rels.get(SI):
    raise ValueError('literal/bias consumer pool section differs')
  if any(S['size'] and H[I][2] & 2 and I not in (SI, TI) and I not in RETIRED for I, S in enumerate(E.secs)):
    raise ValueError('literal/bias consumer has other runtime storage')
  COMMENT, RAW = E.sec_bytes(CI), E.sec_bytes(ST)
  FIRST = H[ST][7]
  if any(RAW[16 * I + 13] for I in range(len(E.syms))) or not all(S['bind'] == 0 for S in E.syms[:FIRST]) or not all(S['bind'] in (1, 2) for S in E.syms[FIRST:]):
    raise ValueError('literal/bias consumer symbol order differs')
  # a literal the source also reads by address already has an undefined reference with its native name
  EXISTING = {}
  for I, S in enumerate(E.syms):
    if S['name'] in LITERALS + BIASES:
      if S['name'] not in LITERALS or S['shndx'] != 0 or S['bind'] != 1 or S['type'] not in (0, 1) or S['name'] in EXISTING:
        raise ValueError('literal/bias import name already exists in consumer')
      EXISTING[S['name']] = I
  FUNCTIONS = sorted([(I, S) for I, S in enumerate(E.syms) if S['type'] == 2 and S['shndx'] == TI], key=lambda R: R[1]['value'])
  if PAD is None:
    if len(FUNCTIONS) != 1 or FUNCTIONS[0][1]['value'] or FUNCTIONS[0][1]['size'] != E.secs[TI]['size'] or FUNCTIONS[0][1]['bind'] != 1:
      raise ValueError('literal/bias consumer needs one complete function')
    MAIN_START = 0
  else:
    # the dead string-pool helper comes first, the one real function fills the rest of text
    if len(FUNCTIONS) != 2 or FUNCTIONS[0][1]['name'] != PAD or FUNCTIONS[0][1]['value'] or FUNCTIONS[0][1]['bind'] != 1:
      raise ValueError('literal/bias consumer needs the pad helper then one function')
    MAIN_START = FUNCTIONS[0][1]['size']
    if FUNCTIONS[1][1]['value'] != MAIN_START or FUNCTIONS[1][1]['bind'] != 1 or MAIN_START + FUNCTIONS[1][1]['size'] != E.secs[TI]['size']:
      raise ValueError('literal/bias consumer functions must fill text')

  # pool layout: four-byte literals from 0, zero pad to 8, then the eight-byte biases
  N = len(LITERALS) + len(BIASES)
  MEMBERS = [(I, S) for I, S in enumerate(E.syms) if S['shndx'] == SI]
  SECTIONS = [(I, S) for I, S in MEMBERS if S['type'] == 3]
  OBJECTS = sorted([(I, S) for I, S in MEMBERS if S['type'] == 1], key=lambda R: R[1]['value'])
  if len(MEMBERS) != N + 1 or len(SECTIONS) != 1 or len(OBJECTS) != N:
    raise ValueError('literal/bias consumer pool has other symbols')
  SSI, SEC = SECTIONS[0]
  if SEC['bind'] or SEC['value'] or SEC['size'] or COMMENT[44 + 8 * SSI:52 + 8 * SSI] != struct.pack('>II', 8, 0):
    raise ValueError('literal/bias consumer section record differs')
  REF_MODE = 'literal_providers' in P
  if not REF_MODE and [I for I, S in OBJECTS] != list(range(FIRST - N, FIRST)):
    raise ValueError('literal/bias objects must be the final locals in pool order')
  BIAS_START = (4 * len(LITERALS) + 7) & ~7
  LAYOUT = [(4 * K, 4, 4) for K in range(len(LITERALS))] + [(BIAS_START + 8 * K, 8, 8) for K in range(len(BIASES))]
  POOL = E.sec_bytes(SI)
  if len(POOL) != BIAS_START + 8 * len(BIASES) or POOL[4 * len(LITERALS):BIAS_START] != bytes(BIAS_START - 4 * len(LITERALS)):
    raise ValueError('literal/bias consumer pool extent or padding differs')
  for (I, S), (VALUE, SIZE, ALIGN) in zip(OBJECTS, LAYOUT):
    if not re.fullmatch(r'@\d+', S['name']) or S['value'] != VALUE or S['size'] != SIZE or COMMENT[44 + 8 * I:52 + 8 * I] != struct.pack('>II', ALIGN, 0):
      raise ValueError('literal/bias pool objects must be ordinary unforced anonymous locals')
  if 'literal_provider' in P:
    EXPECTED = literal_provider_bytes(P['literal_provider'], LITERALS) + bias_provider_bytes(P['bias_provider'], BIASES)
  else:
    EXPECTED = owned_bytes([Path(V) for V in P['literal_providers']], LITERALS, literal_provider_bytes)
    EXPECTED += owned_bytes([Path(V) for V in P['bias_providers']], BIASES, bias_provider_bytes)
  for (I, S), WANT in zip(OBJECTS, EXPECTED):
    if POOL[S['value']:S['value'] + S['size']] != WANT:
      raise ValueError('consumer %s bytes differ from the native owner' % S['name'])

  # every use is a direct sda21 lfs/lfd from text
  USES = {I: 0 for I, S in OBJECTS}
  for SEC_INDEX, ROWS in E.rels.items():
    for OFFSET, KIND, SYM, ADDEND in ROWS:
      if E.syms[SYM]['shndx'] != SI:
        continue
      if SEC_INDEX != TI or SYM not in USES or KIND != 109 or ADDEND or OFFSET % 4 or OFFSET < MAIN_START or OFFSET + 4 > E.secs[TI]['size']:
        raise ValueError('literal/bias object has an unsupported reference')
      WORD = struct.unpack_from('>I', E.sec_bytes(TI), OFFSET)[0]
      if WORD >> 26 != (48 if E.syms[SYM]['size'] == 4 else 50) or (WORD >> 16) & 31 not in (0, 2) or WORD & 0xFFFF:
        raise ValueError('literal/bias object needs direct sda21 float loads')
      USES[SYM] += 1
  if not all(USES.values()):
    raise ValueError('literal/bias object is unused')

  # loads of a literal with an existing reference move to that reference, the anonymous copy is left unused
  NAMES = LITERALS + BIASES
  if REF_MODE:
    # provider-list form: every pool object's loads move to an undefined reference with the native name, an
    # existing one when the source reads the constant by address, a new one otherwise. the anonymous pool
    # objects stay local and unused, so locals keep their order and the existing symbols are untouched
    RELA = [I for I, S in enumerate(E.secs) if S['type'] == 4 and H[I][7] == TI]
    if len(RELA) != 1:
      raise ValueError('literal/bias consumer needs one text relocation section')
    SYMBOLS, STRINGS, COMMENTS = bytearray(RAW), bytearray(E.sec_bytes(STR)), bytearray(COMMENT)
    TARGET, NEXT = {}, len(E.syms)
    for (I, S), NAME in zip(OBJECTS, NAMES):
      if NAME in EXISTING:
        TARGET[I] = EXISTING[NAME]
        continue
      TARGET[I] = NEXT
      NEXT += 1
      SYMBOLS.extend(struct.pack('>IIIBBH', len(STRINGS), 0, 0, 0x10, 0, 0))
      STRINGS.extend(NAME.encode('ascii') + b'\0')
      COMMENTS.extend(bytes(8))
    ROWS = bytearray(E.sec_bytes(RELA[0]))
    MOVED = 0
    for OFF in range(0, len(ROWS), 12):
      INFO = struct.unpack_from('>I', ROWS, OFF + 4)[0]
      if INFO >> 8 in TARGET:
        struct.pack_into('>I', ROWS, OFF + 4, TARGET[INFO >> 8] << 8 | INFO & 0xFF)
        MOVED += 1
    if MOVED != sum(USES.values()):
      raise ValueError('literal relocation rewrite count differs')
    write_sections(INPUT, E, H, {RELA[0]: bytes(ROWS), ST: SYMBOLS, STR: STRINGS, CI: COMMENTS}, OUTPUT)
    return
  K = len([N for N in NAMES if N in EXISTING])
  if [N for N in NAMES[:K]] != [N for N in NAMES if N in EXISTING]:
    raise ValueError('literals with existing references must come first')
  MOVE = {OBJECTS[P][0]: EXISTING[NAMES[P]] for P in range(K)}
  CONTENTS = {}
  if MOVE:
    RELA = [I for I, S in enumerate(E.secs) if S['type'] == 4 and H[I][7] == TI]
    if len(RELA) != 1:
      raise ValueError('literal/bias consumer needs one text relocation section')
    ROWS = bytearray(E.sec_bytes(RELA[0]))
    MOVED = 0
    for OFF in range(0, len(ROWS), 12):
      INFO = struct.unpack_from('>I', ROWS, OFF + 4)[0]
      if INFO >> 8 in MOVE:
        struct.pack_into('>I', ROWS, OFF + 4, MOVE[INFO >> 8] << 8 | INFO & 0xFF)
        MOVED += 1
    if MOVED != sum(USES[I] for I in MOVE):
      raise ValueError('literal relocation rewrite count differs')
    CONTENTS[RELA[0]] = bytes(ROWS)

  SYMBOLS, STRINGS = bytearray(RAW), bytearray(E.sec_bytes(STR))
  for (I, S), NAME in list(zip(OBJECTS, NAMES))[K:]:
    struct.pack_into('>I', SYMBOLS, 16 * I, len(STRINGS))
    SYMBOLS[16 * I + 12] = 0x21
    STRINGS.extend(NAME.encode('ascii') + b'\0')
  H[ST][7] = FIRST - N + K
  CONTENTS.update({ST: SYMBOLS, STR: STRINGS})
  write_sections(INPUT, E, H, CONTENTS, OUTPUT)
