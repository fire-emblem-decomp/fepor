import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest
import warnings
import mwcc_aliases as ALIASES


def fixture(PATH, PROVIDER=False, HELPER=False, CATS=False, COUNT=8):
  SIZE = 4 * COUNT
  PRIMARY_SIZE = 628 if COUNT == 53 else 256
  CASES = [388 if chr(I+65) in 'AEIOUaeiou' else 396 for I in range(COUNT)] if COUNT == 53 else [64+4*I for I in range(COUNT)]
  NAMES = ['', '.text', '.data', '.rela.text', '.rela.data', '.comment', '.symtab', '.strtab', '.shstrtab']
  if CATS:
    NAMES += ['.mwcats.text', '.rela.mwcats.text']
  SHIFT = int(CATS)
  STRINGS = bytearray(b'\0')
  SYMBOLS, RECORDS = [], []
  def add(NAME, VALUE, SIZE, TYPE, BIND, SECTION, ALIGN, FLAGS=0):
    OFFSET = len(STRINGS) if NAME else 0
    if NAME:
      STRINGS.extend(NAME.encode()+b'\0')
    SYMBOLS.append(struct.pack('>IIIBBH', OFFSET, VALUE, SIZE, BIND << 4 | TYPE, 0, SECTION))
    RECORDS.append(struct.pack('>II', ALIGN, FLAGS))
  add('', 0, 0, 0, 0, 0, 0)
  add('', 0, 0, 3, 0, 1, 4)
  add('', 0, 0, 3, 0, 2, 8)
  if CATS:
    add('', 0, 0, 3, 0, 9, 4)
  if PROVIDER:
    add('TAIL', 4+SIZE, 4, 1, 0, 2, 4)
    add('PREFIX', 0, 4, 1, 1, 2, 4, 0x80000)
    add('jumptable_80299734', 4, SIZE, 1, 1, 2, 4, 0x80000)
    add('fn_801179E0', 0, 0, 0, 1, 0, 0)
    add('OWNER', 0, 4, 2, 1, 1, 4, 0x80000)
    TEXT, DATA, TEXT_RELS = bytes.fromhex('4e800020'), bytes(8+SIZE), b''
    DATA_RELS = b''.join(struct.pack('>IIi', 4+4*I, 6 << 8 | 1, CASES[I]) for I in range(COUNT))
    FIRST = 4
  else:
    add('@42', 0, SIZE, 1, 0, 2, 4)
    add('fn_801179E0', 0, PRIMARY_SIZE, 2, 1, 1, 4)
    TEXT = bytearray(PRIMARY_SIZE)
    struct.pack_into('>I',TEXT,PRIMARY_SIZE-4,0x4E800020)
    if COUNT == 53:
      struct.pack_into('>9I', TEXT, 352, 0x3803FFBF, 0x28000034, 0x41810024, 0x3C600000, 0x5400103A, 0x38630000, 0x7C03002E, 0x7C0903A6, 0x4E800420)
      USES = [(366, 6), (374, 4)]
    else:
      struct.pack_into('>8I', TEXT, 8, 0x28030007, 0x41810030, 0x3C800000, 0x5460103A, 0x38640000, 0x7C03002E, 0x7C0903A6, 0x4E800420)
      USES = [(18, 6), (26, 4)]
    DATA = bytes(SIZE)
    TEXT_RELS = b''.join(struct.pack('>IIi', O, (3+SHIFT) << 8 | K, 0) for O, K in USES)
    DATA_RELS = b''.join(struct.pack('>IIi', 4*I, (4+SHIFT) << 8 | 1, CASES[I]) for I in range(COUNT))
    if HELPER:
      add('__dl__FPv', 0, 0, 0, 1, 0, 0)
      add('__dt__2V3Fv', 256, 60, 2, 2, 1, 4, 0x0D000000)
      TEXT.extend(struct.pack('>15I', 0x9421FFF0, 0x7C0802A6, 0x90010014, 0x93E1000C, 0x7C7F1B79, 0x41820010, 0x7C800735, 0x40810008, 0x48000001, 0x80010014, 0x7FE3FB78, 0x83E1000C, 0x7C0803A6, 0x38210010, 0x4E800020))
      TEXT_RELS += struct.pack('>IIi', 288, (5+SHIFT) << 8 | 10, 0)
    FIRST = 4+SHIFT
  SECNAMES, OFFSETS = bytearray(b'\0'), [0]
  for NAME in NAMES[1:]:
    OFFSETS.append(len(SECNAMES))
    SECNAMES.extend(NAME.encode()+b'\0')
  CONTENTS = [b'', TEXT, DATA, TEXT_RELS, DATA_RELS, b'CodeWarrior'+bytes(33)+b''.join(RECORDS), b''.join(SYMBOLS), STRINGS, SECNAMES]
  TYPES = [0, 1, 1, 4, 4, 1, 2, 3, 3]
  FLAGS = [0, 6, 3, 0, 0, 0, 0, 0, 0]
  ALIGNS = [0, 4, 8, 4, 4, 1, 4, 1, 1]
  if CATS:
    assert not PROVIDER
    FUNCTIONS = [(4+SHIFT, PRIMARY_SIZE)]+([(6+SHIFT, 60)] if HELPER else [])
    CONTENTS += [b''.join(struct.pack('>II',0x02000000|SIZE,0) for I,SIZE in FUNCTIONS), b''.join(struct.pack('>IIi',4+8*P,I << 8 | 1,0) for P,(I,SIZE) in enumerate(FUNCTIONS))]
    TYPES += [0xCA2A82C2, 4]
    FLAGS += [0, 0]
    ALIGNS += [4, 4]
  OUTPUT, HEADERS = bytearray(52), []
  for I, CONTENT in enumerate(CONTENTS):
    OUTPUT.extend(bytes((-len(OUTPUT)) % max(ALIGNS[I], 1)))
    OFFSET = len(OUTPUT) if I else 0
    OUTPUT.extend(CONTENT)
    LINK = 6 if I in (3, 4, 10) else 7 if I == 6 else 1 if I == 9 else 0
    INFO = 1 if I == 3 else 2 if I == 4 else FIRST if I == 6 else 9 if I == 10 else 0
    HEADERS.append((OFFSETS[I], TYPES[I], FLAGS[I], 0, OFFSET, len(CONTENT), LINK, INFO, ALIGNS[I], 12 if I in (3, 4, 10) else 16 if I == 6 else 1 if I == 9 else 0))
  OUTPUT.extend(bytes((-len(OUTPUT)) % 4))
  SHOFF = len(OUTPUT)
  OUTPUT.extend(b''.join(struct.pack('>10I', *H) for H in HEADERS))
  struct.pack_into('>16sHHIIIIIHHHHHH', OUTPUT, 0, b'\x7fELF\x01\x02\x01'+bytes(9), 1, 20, 1, 0, 0, SHOFF, 0, 52, 0, 0, 40, len(NAMES), 8)
  PATH.write_bytes(OUTPUT)


class JumpTableImportTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='jump_import_')))
    SELF.INPUT, SELF.PROVIDER, SELF.OUTPUT = [SELF.ROOT / N for N in ['consumer.o', 'provider.o', 'output.o']]
    fixture(SELF.INPUT)
    fixture(SELF.PROVIDER, True)

  def operation(SELF):
    ALIASES.import_jump_table(SELF.INPUT, SELF.OUTPUT, 'jumptable_80299734', 'fn_801179E0', SELF.PROVIDER)

  def mutate(SELF, OWNER=False, SECTION=None, OFFSET=None, FORMAT=None, VALUE=None, HEADER=None):
    FILE = SELF.PROVIDER if OWNER else SELF.INPUT
    E, H, ST, CI, STR = ALIASES.read_object(FILE)
    CONTENTS = {}
    if SECTION:
      INDEX = {'sym': ST, 'comment': CI, 'strings': STR}.get(SECTION)
      if INDEX is None:
        INDEX, = E.sec_index(SECTION)
      DATA = bytearray(E.sec_bytes(INDEX))
      struct.pack_into(FORMAT, DATA, OFFSET, VALUE)
      CONTENTS[INDEX] = DATA
    if HEADER:
      INDEX, FIELD, NEW = HEADER
      H[INDEX][FIELD] = NEW
    ALIASES.write_sections(FILE, E, H, CONTENTS, FILE)

  def reject(SELF):
    INPUT, PROVIDER = SELF.INPUT.read_bytes(), SELF.PROVIDER.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserve existing output')
    with SELF.assertRaises(ValueError):
      SELF.operation()
    SELF.assertEqual(SELF.INPUT.read_bytes(), INPUT)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), PROVIDER)
    SELF.assertEqual(SELF.OUTPUT.read_bytes(), b'preserve existing output')

  def test_exact_metadata_only_transform_and_four_mod_eight_provider(SELF):
    E, H, ST, CI, STR = ALIASES.read_object(SELF.INPUT)
    PROVIDER = SELF.PROVIDER.read_bytes()
    SELF.operation()
    A, AH, AST, ACI, ASTR = ALIASES.read_object(SELF.OUTPUT)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), PROVIDER)
    SELF.assertEqual(E.rels, A.rels)
    SELF.assertEqual(A.syms[3], dict(E.syms[3], name='jumptable_80299734', bind=2))
    SELF.assertEqual(A.syms[:3]+A.syms[4:], E.syms[:3]+E.syms[4:])
    SELF.assertEqual((H[ST][7], AH[AST][7]), (4, 3))
    for I in range(len(E.secs)):
      if I not in (ST, STR):
        SELF.assertEqual(E.sec_bytes(I), A.sec_bytes(I))
      SELF.assertEqual(H[I][:4]+H[I][8:], AH[I][:4]+AH[I][8:])
    SELF.assertEqual(E.sec_bytes(CI), A.sec_bytes(ACI))

  def test_weak_destructor_is_preserved_and_not_called_helper_free(SELF):
    fixture(SELF.INPUT, HELPER=True)
    E, H, ST, CI, STR = ALIASES.read_object(SELF.INPUT)
    SELF.operation()
    A, AH, AST, ACI, ASTR = ALIASES.read_object(SELF.OUTPUT)
    SELF.assertEqual(E.sec_bytes(1)[256:], A.sec_bytes(1)[256:])
    SELF.assertEqual(A.syms[6], E.syms[6])
    SELF.assertEqual(A.rels, E.rels)

  def test_weak_destructor_retention_rejects(SELF):
    fixture(SELF.INPUT, HELPER=True)
    SELF.mutate(SECTION='comment', OFFSET=44+8*6+4, FORMAT='>I', VALUE=0x0D080000)
    SELF.reject()

  def test_nonallocated_exact_cats_helper_reference_is_preserved(SELF):
    fixture(SELF.INPUT, HELPER=True, CATS=True)
    E, H, ST, CI, STR = ALIASES.read_object(SELF.INPUT)
    SELF.operation()
    A, AH, AST, ACI, ASTR = ALIASES.read_object(SELF.OUTPUT)
    SELF.assertEqual(E.sec_bytes(9), A.sec_bytes(9))
    SELF.assertEqual(E.rels, A.rels)
    SELF.assertEqual(H[9], AH[9])

  def test_cats_cannot_be_allocated_or_have_changed_records(SELF):
    for CHANGE in [dict(HEADER=(9,2,2)),dict(SECTION='.mwcats.text',OFFSET=0,FORMAT='>I',VALUE=0x020000FF)]:
      fixture(SELF.INPUT, HELPER=True, CATS=True)
      SELF.mutate(**CHANGE)
      SELF.reject()

  def test_cats_reference_interior_addend_rejects(SELF):
    fixture(SELF.INPUT, HELPER=True, CATS=True)
    SELF.mutate(SECTION='.rela.mwcats.text',OFFSET=20,FORMAT='>i',VALUE=4)
    SELF.reject()

  def test_cats_duplicate_function_reference_rejects(SELF):
    fixture(SELF.INPUT, HELPER=True, CATS=True)
    SELF.mutate(SECTION='.rela.mwcats.text',OFFSET=16,FORMAT='>I',VALUE=5 << 8 | 1)
    SELF.reject()

  def test_cats_section_symbol_retention_rejects(SELF):
    fixture(SELF.INPUT, HELPER=True, CATS=True)
    SELF.mutate(SECTION='comment',OFFSET=44+8*3+4,FORMAT='>I',VALUE=0x80000)
    SELF.reject()

  def test_weak_destructor_body_change_rejects(SELF):
    fixture(SELF.INPUT, HELPER=True)
    SELF.mutate(SECTION='.text', OFFSET=256+4, FORMAT='>I', VALUE=0x60000000)
    SELF.reject()

  def test_weak_destructor_address_reference_rejects(SELF):
    fixture(SELF.INPUT, HELPER=True)
    SELF.mutate(SECTION='.rela.data', OFFSET=4, FORMAT='>I', VALUE=6 << 8 | 1)
    SELF.reject()

  def helper_branch(SELF, SYMBOL=None, WORD=0x48000001, ADDEND=256):
    fixture(SELF.INPUT, HELPER=True)
    E, H, ST, CI, STR = ALIASES.read_object(SELF.INPUT)
    TEXT = bytearray(E.sec_bytes(1))
    struct.pack_into('>I',TEXT,64,WORD)
    CONTENTS = {1:TEXT}
    if SYMBOL is not None:
      CONTENTS[3] = E.sec_bytes(3)+struct.pack('>IIi',64,SYMBOL << 8 | 10,ADDEND)
    ALIASES.write_sections(SELF.INPUT,E,H,CONTENTS,SELF.INPUT)

  def test_section_relative_helper_call_rejects(SELF):
    SELF.helper_branch(SYMBOL=1)
    SELF.reject()

  def test_primary_relative_helper_call_rejects(SELF):
    SELF.helper_branch(SYMBOL=4)
    SELF.reject()

  def test_direct_helper_negative_addend_still_retains_entity(SELF):
    SELF.helper_branch(SYMBOL=6,ADDEND=-4)
    SELF.reject()

  def test_direct_helper_past_end_still_retains_entity(SELF):
    SELF.helper_branch(SYMBOL=6,ADDEND=60)
    SELF.reject()

  def test_unrelocated_direct_helper_call_rejects(SELF):
    SELF.helper_branch(WORD=0x480000C1)
    SELF.reject()

  def test_unrelocated_conditional_helper_branch_rejects(SELF):
    SELF.helper_branch(WORD=0x418200C0)
    SELF.reject()

  def test_relocation_symbol_out_of_bounds_rejects(SELF):
    SELF.mutate(SECTION='.rela.data', OFFSET=4, FORMAT='>I', VALUE=999 << 8 | 1)
    SELF.reject()

  def test_relocation_field_out_of_bounds_rejects(SELF):
    SELF.mutate(SECTION='.rela.text', OFFSET=0, FORMAT='>I', VALUE=256)
    SELF.reject()

  def test_names_and_provider_self_overlap_reject(SELF):
    for TABLE, FUNCTION in [('bad', 'fn_801179E0'), ('jumptable_80299734', 'bad')]:
      with SELF.assertRaises(ValueError):
        ALIASES.import_jump_table(SELF.INPUT, SELF.OUTPUT, TABLE, FUNCTION, SELF.PROVIDER)
    for PROVIDER in [SELF.INPUT, SELF.OUTPUT]:
      with SELF.assertRaises(ValueError):
        ALIASES.import_jump_table(SELF.INPUT, SELF.OUTPUT, 'jumptable_80299734', 'fn_801179E0', PROVIDER)

  def test_schema_is_exact(SELF):
    VALID = {'table': 'jumptable_80299734', 'function': 'fn_801179E0', 'provider': str(SELF.PROVIDER)}
    SELF.assertEqual(ALIASES.bias_provider({'jump_table_import': VALID}), SELF.PROVIDER)
    for BAD in [{}, {'extra': 1}, {'table': 'bad'}, {'function': 'bad'}, {'provider': ''}, {'provider': 1}, {'function': None}]:
      DATA = dict(VALID, **BAD)
      if not BAD:
        del DATA['table']
      with SELF.assertRaises(ValueError):
        ALIASES.bias_provider({'jump_table_import': DATA})
    with SELF.assertRaises(ValueError):
      ALIASES.bias_provider({'jump_table_import': VALID, 'bias_import': {}})

  def test_primary_cannot_fall_through_into_helper(SELF):
    fixture(SELF.INPUT, HELPER=True)
    SELF.mutate(SECTION='.text',OFFSET=252,FORMAT='>I',VALUE=0x60000000)
    SELF.reject()

  def test_optimized_cli_still_rejects_wrong_table_expression(SELF):
    SELF.mutate(SECTION='.rela.data',OFFSET=8,FORMAT='>i',VALUE=68)
    BEFORE = SELF.INPUT.read_bytes()
    MANIFEST = SELF.ROOT/'aliases.json'
    MANIFEST.write_text(json.dumps({'jump_table_import':{'table':'jumptable_80299734','function':'fn_801179E0','provider':str(SELF.PROVIDER)}}))
    RUN = subprocess.run([sys.executable,'-B','-O',ALIASES.__file__,str(SELF.INPUT),str(MANIFEST)],capture_output=True,text=True)
    SELF.assertNotEqual(RUN.returncode,0)
    SELF.assertIn('canonical public-function/interior-offset expressions differ',RUN.stderr)
    SELF.assertEqual(SELF.INPUT.read_bytes(),BEFORE)

  def test_cli_dispatches_new_profile_in_place(SELF):
    MANIFEST = SELF.ROOT / 'aliases.json'
    MANIFEST.write_text(json.dumps({'jump_table_import': {'table': 'jumptable_80299734', 'function': 'fn_801179E0', 'provider': str(SELF.PROVIDER)}}))
    RUN = subprocess.run([sys.executable, '-B', ALIASES.__file__, str(SELF.INPUT), str(MANIFEST)], capture_output=True, text=True)
    SELF.assertEqual(RUN.returncode, 0, RUN.stderr)
    E, H, ST, CI, STR = ALIASES.read_object(SELF.INPUT)
    SELF.assertEqual(E.syms[3]['bind'], 2)


MUTATIONS = {
  'consumer_table_visibility': dict(SECTION='sym', OFFSET=3*16+13, FORMAT='>B', VALUE=2),
  'provider_table_visibility': dict(OWNER=True, SECTION='sym', OFFSET=5*16+13, FORMAT='>B', VALUE=2),
  'consumer_rela_symbol_table_link': dict(HEADER=(3,6,7)),
  'provider_rela_entry_size': dict(OWNER=True, HEADER=(4,9,8)),
  'consumer_table_alignment': dict(SECTION='comment', OFFSET=44+8*3, FORMAT='>I', VALUE=8),
  'consumer_table_forced': dict(SECTION='comment', OFFSET=44+8*3+4, FORMAT='>I', VALUE=0x80000),
  'consumer_section_alignment': dict(SECTION='comment', OFFSET=44+8*2, FORMAT='>I', VALUE=4),
  'consumer_first_global': dict(HEADER=(6, 7, 3)),
  'consumer_table_not_local': dict(SECTION='sym', OFFSET=3*16+12, FORMAT='>B', VALUE=0x11),
  'consumer_partial_table': dict(SECTION='sym', OFFSET=3*16+8, FORMAT='>I', VALUE=28),
  'consumer_table_interior': dict(SECTION='sym', OFFSET=3*16+4, FORMAT='>I', VALUE=4),
  'consumer_extra_allocated_metadata': dict(HEADER=(5, 2, 2)),
  'consumer_wrong_section_flags': dict(HEADER=(2, 2, 2)),
  'consumer_payload': dict(SECTION='.data', OFFSET=0, FORMAT='>I', VALUE=1),
  'consumer_pointer_addend': dict(SECTION='.rela.data', OFFSET=8, FORMAT='>i', VALUE=68),
  'consumer_pointer_kind': dict(SECTION='.rela.data', OFFSET=4, FORMAT='>I', VALUE=4 << 8 | 4),
  'consumer_pointer_outside': dict(SECTION='.rela.data', OFFSET=8, FORMAT='>i', VALUE=256),
  'consumer_pointer_before_cases': dict(SECTION='.rela.data', OFFSET=8, FORMAT='>i', VALUE=16),
  'consumer_pointer_unaligned': dict(SECTION='.rela.data', OFFSET=8, FORMAT='>i', VALUE=65),
  'consumer_duplicate_field': dict(SECTION='.rela.data', OFFSET=12, FORMAT='>I', VALUE=0),
  'consumer_table_address_interior': dict(SECTION='.rela.text', OFFSET=8, FORMAT='>i', VALUE=4),
  'consumer_section_address_escape': dict(SECTION='.rela.text', OFFSET=4, FORMAT='>I', VALUE=2 << 8 | 6),
  'consumer_table_addr32_escape': dict(SECTION='.rela.text', OFFSET=4, FORMAT='>I', VALUE=3 << 8 | 1),
  'consumer_missing_high': dict(SECTION='.rela.text', OFFSET=4, FORMAT='>I', VALUE=3 << 8 | 4),
  'consumer_wrong_limit': dict(SECTION='.text', OFFSET=8, FORMAT='>I', VALUE=0x28030008),
  'consumer_wrong_condition': dict(SECTION='.text', OFFSET=12, FORMAT='>I', VALUE=0x40810030),
  'consumer_default_in_dispatcher': dict(SECTION='.text', OFFSET=12, FORMAT='>I', VALUE=0x41810008),
  'consumer_default_outside': dict(SECTION='.text', OFFSET=12, FORMAT='>I', VALUE=0x41810130),
  'consumer_wrong_lis_register': dict(SECTION='.text', OFFSET=16, FORMAT='>I', VALUE=0x3C600000),
  'consumer_wrong_stride': dict(SECTION='.text', OFFSET=20, FORMAT='>I', VALUE=0x54601838),
  'consumer_store_instead_of_load': dict(SECTION='.text', OFFSET=28, FORMAT='>I', VALUE=0x7C03012E),
  'consumer_wrong_ctr': dict(SECTION='.text', OFFSET=32, FORMAT='>I', VALUE=0x7C6903A6),
  'provider_weak_object': dict(OWNER=True, SECTION='sym', OFFSET=5*16+12, FORMAT='>B', VALUE=0x21),
  'provider_unretained_object': dict(OWNER=True, SECTION='comment', OFFSET=44+8*5+4, FORMAT='>I', VALUE=0),
  'provider_align8_object': dict(OWNER=True, SECTION='comment', OFFSET=44+8*5, FORMAT='>I', VALUE=8),
  'provider_partial_object': dict(OWNER=True, SECTION='sym', OFFSET=5*16+8, FORMAT='>I', VALUE=28),
  'provider_overlap': dict(OWNER=True, SECTION='sym', OFFSET=3*16+4, FORMAT='>I', VALUE=32),
  'provider_gap': dict(OWNER=True, SECTION='sym', OFFSET=3*16+4, FORMAT='>I', VALUE=40),
  'provider_nonzero_placeholder': dict(OWNER=True, SECTION='.data', OFFSET=4, FORMAT='>I', VALUE=1),
  'provider_pointer_addend': dict(OWNER=True, SECTION='.rela.data', OFFSET=8, FORMAT='>i', VALUE=68),
  'provider_pointer_wrong_kind': dict(OWNER=True, SECTION='.rela.data', OFFSET=4, FORMAT='>I', VALUE=6 << 8 | 4),
  'provider_duplicate_pointer': dict(OWNER=True, SECTION='.rela.data', OFFSET=12, FORMAT='>I', VALUE=4),
  'provider_wrong_primary_binding': dict(OWNER=True, SECTION='sym', OFFSET=6*16+12, FORMAT='>B', VALUE=0x20),
  'provider_wrong_primary_type': dict(OWNER=True, SECTION='sym', OFFSET=6*16+12, FORMAT='>B', VALUE=0x12),
}

def negative(CHANGE):
  def test(SELF):
    SELF.mutate(**CHANGE)
    SELF.reject()
  return test

for NAME, CHANGE in MUTATIONS.items():
  setattr(JumpTableImportTests, 'test_reject_'+NAME, negative(CHANGE))


class CharacterJumpTableImportTests(unittest.TestCase):
  operation = JumpTableImportTests.operation
  mutate = JumpTableImportTests.mutate
  reject = JumpTableImportTests.reject
  test_exact_metadata_only_transform_and_four_mod_eight_provider = JumpTableImportTests.test_exact_metadata_only_transform_and_four_mod_eight_provider

  def setUp(SELF):
    JumpTableImportTests.setUp(SELF)
    fixture(SELF.INPUT, COUNT=53)
    fixture(SELF.PROVIDER, PROVIDER=True, COUNT=53)

  def test_nonallocated_exact_cats_is_preserved(SELF):
    fixture(SELF.INPUT, CATS=True, COUNT=53)
    E, H, ST, CI, STR = ALIASES.read_object(SELF.INPUT)
    SELF.operation()
    A, AH, AST, ACI, ASTR = ALIASES.read_object(SELF.OUTPUT)
    SELF.assertEqual(E.rels, A.rels)
    SELF.assertEqual(E.sec_bytes(9), A.sec_bytes(9))
    SELF.assertEqual(H[9], AH[9])

  def test_optimized_cli_rejects_changed_character_case(SELF):
    SELF.mutate(SECTION='.rela.data', OFFSET=8, FORMAT='>i', VALUE=396)
    BEFORE = SELF.INPUT.read_bytes()
    MANIFEST = SELF.ROOT/'aliases.json'
    MANIFEST.write_text(json.dumps({'jump_table_import':{'table':'jumptable_80299734','function':'fn_801179E0','provider':str(SELF.PROVIDER)}}))
    RUN = subprocess.run([sys.executable,'-B','-O',ALIASES.__file__,str(SELF.INPUT),str(MANIFEST)],capture_output=True,text=True)
    SELF.assertNotEqual(RUN.returncode,0)
    SELF.assertIn('canonical public-function/interior-offset expressions differ',RUN.stderr)
    SELF.assertEqual(SELF.INPUT.read_bytes(),BEFORE)

  def test_other_sizes_and_provider_profile_mismatch_reject(SELF):
    for COUNT in (7, 9, 52, 54):
      fixture(SELF.INPUT, COUNT=COUNT)
      SELF.reject()
    fixture(SELF.INPUT, COUNT=53)
    fixture(SELF.PROVIDER, PROVIDER=True)
    SELF.reject()

  def test_character_base_and_register_reject(SELF):
    for WORD in (0x3803FFC0, 0x3863FFBF, 0x3804FFBF):
      fixture(SELF.INPUT, COUNT=53)
      SELF.mutate(SECTION='.text', OFFSET=352, FORMAT='>I', VALUE=WORD)
      SELF.reject()

  def test_final_pointer_and_final_case_extent_reject(SELF):
    for OWNER in (False, True):
      SELF.mutate(OWNER=OWNER, SECTION='.rela.data', OFFSET=52*12+8, FORMAT='>i', VALUE=628)
      SELF.reject()
      fixture(SELF.INPUT, COUNT=53)
      fixture(SELF.PROVIDER, PROVIDER=True, COUNT=53)


for NAME, CHANGE in MUTATIONS.items():
  CHANGE = dict(CHANGE)
  if CHANGE.get('SECTION') == '.text':
    CHANGE['OFFSET'] += 348
  if NAME == 'consumer_pointer_outside':
    CHANGE['VALUE'] = 628
  if NAME == 'consumer_wrong_lis_register':
    CHANGE['VALUE'] = 0x3C800000
  setattr(CharacterJumpTableImportTests, 'test_reject_'+NAME, negative(CHANGE))
