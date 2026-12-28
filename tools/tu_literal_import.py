# tu_literal_import: the literal importer for a merged unit. a unit that owns code, data and rodata but not its
# .sdata2 compiles its float literals and conversion biases as file-local pool objects (anonymous literals or
# named statics) in whatever order mwcc creates them. the manifest names the native label of each pool object, in
# pool order:
#   {"tu_literal_import": {"names": ["lbl_...", ...], "providers": ["build/GFEP01/obj/auto_11_..._sdata2.o", ...]}}
# each name must be a strong object of one original data-only dtk provider at its native address whose bytes
# start with the consumer object's bytes. every relocation of a pool object moves to an undefined global with
# the native name (an existing undefined reference when the source also reads the name by extern). the
# pool objects stay local, lose any force_active mark and have no uses left, so the linker drops them as it
# drops the old seed helpers.
# this replaces SEED_* functions, which only existed to make mwcc create the literals in native order
import struct
from pathlib import Path

try:
  from .literal_import import NAME_RE, path_ok
except ImportError:
  from literal_import import NAME_RE, path_ok
import re


def profile(MANIFEST):
  if not isinstance(MANIFEST, dict) or set(MANIFEST) != {'tu_literal_import'}:
    raise ValueError('expected one tu_literal_import profile')
  P = MANIFEST['tu_literal_import']
  if not isinstance(P, dict) or set(P) != {'names', 'providers'}:
    raise ValueError('tu literal import requires names and providers')
  NAMES, PATHS = P['names'], P['providers']
  if not isinstance(NAMES, list) or not NAMES or not all(isinstance(N, str) and re.fullmatch(NAME_RE, N) for N in NAMES):
    raise ValueError('tu literal import names must be native lbl_ addresses')
  if len(set(NAMES)) != len(NAMES):
    raise ValueError('tu literal import names must be distinct')
  if not isinstance(PATHS, list) or not PATHS or not all(path_ok(V) for V in PATHS) or len(set(PATHS)) != len(PATHS):
    raise ValueError('tu literal import requires distinct provider paths')
  return P


def providers(MANIFEST):
  return [Path(V) for V in profile(MANIFEST)['providers']]


def provider_objects(PATHS, NAMES):
  # name -> (bytes from the native address to the end of its object), each from exactly one dtk provider
  from mwcc_aliases import read_object, asm_zero_notes
  FOUND = {}
  USED = set()
  for PATH in PATHS:
    O, H, ST, CI, STR = read_object(PATH)
    if not O.sec_index('.note.split'):
      raise ValueError('tu literal provider %s must be an original dtk object' % PATH)
    if {S['name'] for S in O.secs} != {'', '.sdata2', '.symtab', '.strtab', '.shstrtab', '.comment', '.note.split'} or len(O.secs) != 7:
      raise ValueError('tu literal provider %s must be one data-only sdata2 object' % PATH)
    SD, = O.sec_index('.sdata2')
    if any(O.rels.values()):
      raise ValueError('tu literal provider %s has relocations' % PATH)
    BASE = asm_zero_notes(O, H, SD)
    DATA = O.sec_bytes(SD)
    for S in O.syms:
      if S['name'] in NAMES and S['shndx'] != 0:
        if S['name'] in FOUND:
          raise ValueError('%s is defined by more than one provider' % S['name'])
        if S['bind'] != 1 or S['type'] != 1 or S['shndx'] != SD or BASE + S['value'] != int(S['name'][4:], 16) or S['value'] + S['size'] > len(DATA):
          raise ValueError('tu literal provider %s must be a strong object at its native address' % S['name'])
        FOUND[S['name']] = DATA[S['value']:S['value'] + S['size']]
        USED.add(PATH)
  MISSING = [N for N in NAMES if N not in FOUND]
  if MISSING:
    raise ValueError('no provider defines %s' % ', '.join(MISSING))
  if USED != set(PATHS):
    raise ValueError('every provider must own at least one listed name')
  return FOUND


def transform(INPUT, OUTPUT, MANIFEST):
  from mwcc_aliases import read_object, write_sections
  P = profile(MANIFEST)
  NAMES = P['names']
  if any(Path(V).resolve() in (Path(INPUT).resolve(), Path(OUTPUT).resolve()) for V in P['providers']):
    raise ValueError('tu literal provider cannot be the consumer')
  E, H, ST, CI, STR = read_object(INPUT)
  SI = E.sec_index('.sdata2')
  if len(SI) != 1:
    raise ValueError('tu literal consumer needs one sdata2 section')
  SI = SI[0]
  if E.rels.get(SI):
    raise ValueError('tu literal consumer pool has relocations')
  FIRST = H[ST][7]
  MEMBERS = [(I, S) for I, S in enumerate(E.syms) if S['shndx'] == SI]
  OBJECTS = sorted([(I, S) for I, S in MEMBERS if S['type'] != 3], key=lambda R: R[1]['value'])
  if len(OBJECTS) != len(NAMES):
    raise ValueError('tu literal consumer has %d pool objects, the manifest names %d' % (len(OBJECTS), len(NAMES)))
  for I, S in OBJECTS:
    if S['bind'] != 0 or S['type'] != 1 or I >= FIRST:
      raise ValueError('tu literal pool objects must be file-local objects, %s is not' % S['name'])
  POOL = E.sec_bytes(SI)
  NATIVE = provider_objects([Path(V) for V in P['providers']], NAMES)
  for (I, S), NAME in zip(OBJECTS, NAMES):
    MINE = POOL[S['value']:S['value'] + S['size']]
    if len(MINE) != S['size'] or NATIVE[NAME][:S['size']] != MINE:
      raise ValueError('consumer %s bytes differ from native %s' % (S['name'], NAME))

  # an existing undefined reference with the native name takes the loads, otherwise a new one is added
  EXISTING = {}
  POOL_INDEX = {I for I, S in OBJECTS}
  for I, S in enumerate(E.syms):
    if S['name'] in NAMES and I not in POOL_INDEX:
      if S['shndx'] != 0 or S['bind'] != 1 or S['name'] in EXISTING:
        raise ValueError('tu literal name %s already exists in the consumer' % S['name'])
      EXISTING[S['name']] = I
  SYMBOLS, STRINGS, COMMENTS = bytearray(E.sec_bytes(ST)), bytearray(E.sec_bytes(STR)), bytearray(E.sec_bytes(CI))
  # the pool objects lose their uses here, so clear a force_active mark mwcc gave them inside forced code: the
  # linker then drops them with the rest of the unreferenced locals
  for I, S in OBJECTS:
    struct.pack_into('>I', COMMENTS, 44 + 8 * I + 4, 0)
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
  CONTENTS = {ST: bytes(SYMBOLS), STR: bytes(STRINGS), CI: bytes(COMMENTS)}
  USES = {I: 0 for I in TARGET}
  for R, SEC in enumerate(E.secs):
    if SEC['type'] != 4:
      continue
    ROWS = bytearray(E.sec_bytes(R))
    CHANGED = False
    for OFF in range(0, len(ROWS), 12):
      INFO = struct.unpack_from('>I', ROWS, OFF + 4)[0]
      if INFO >> 8 in TARGET:
        struct.pack_into('>I', ROWS, OFF + 4, TARGET[INFO >> 8] << 8 | INFO & 0xFF)
        USES[INFO >> 8] += 1
        CHANGED = True
    if CHANGED:
      CONTENTS[R] = bytes(ROWS)
  UNUSED = [S['name'] for (I, S) in OBJECTS if not USES[I]]
  if UNUSED:
    raise ValueError('tu literal pool objects without uses: %s' % ', '.join(UNUSED))
  write_sections(INPUT, E, H, CONTENTS, OUTPUT)
