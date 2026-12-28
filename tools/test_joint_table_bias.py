from pathlib import Path
import struct
import sys
import tempfile
import unittest
import warnings
REPO = next(PATH for PATH in Path(__file__).resolve().parents if (PATH / 'tools/mwcc_aliases.py').is_file())
sys.path[:0] = [str(REPO / 'tools'), str(REPO / 'tools/libsync')]
import mwcc_aliases
from elfdol import Elf


def fixture(PATH, PROVIDER=False):
  NAMES = ['', '.text', '.data', '.sdata2', '.rela.text', '.rela.data', '.comment', '.symtab', '.strtab', '.shstrtab']
  STRINGS = bytearray(b'\0')
  SYMBOLS = []
  RECORDS = []
  def add(NAME, VALUE, SIZE, KIND, BIND, SECTION, ALIGN, FORCE=False):
    OFFSET = len(STRINGS) if NAME else 0
    if NAME:
      STRINGS.extend(NAME.encode() + b'\0')
    SYMBOLS.append(struct.pack('>IIIBBH', OFFSET, VALUE, SIZE, (BIND << 4) | KIND, 0, SECTION))
    RECORDS.append(struct.pack('>II', ALIGN, 0x80000 if FORCE else 0))
  add('', 0, 0, 0, 0, 0, 0)
  for INDEX in [1, 2, 3]:
    add('', 0, 0, 3, 0, INDEX, 4 if INDEX == 1 else 8)
  if PROVIDER:
    for NAME, OFFSET, SIZE in [('@4', 0, 4), ('@5', 8, 8), ('@6', 16, 8)]:
      add(NAME, OFFSET, SIZE, 1, 0, 3, SIZE, True)
    add('@7', 104, 36, 1, 0, 2, 4, True)
    add('@8', 140, 36, 1, 0, 2, 4, True)
    add('PREFIX0', 0, 40, 1, 1, 2, 4, True)
    add('PREFIX40', 40, 28, 1, 1, 2, 4, True)
    add('jumptable_8028F6DC', 68, 36, 1, 1, 2, 4, True)
    add('MapFindBuilding', 0, 4, 2, 1, 1, 4, True)
    add('MapRestoreEvents', 0, 0, 0, 1, 0, 4)
    add('lbl_80377208', 8, 0, 3, 1, 3, 8)
    TEXT = bytes.fromhex('4e800020')
    DATA = bytes(176)
    SDA = bytes.fromhex('3fa000000000000043300000800000004330000000000000')
    TEXT_RELS = b''
    DATA_RELS = b''.join(struct.pack('>IIi', 68 + 4 * INDEX, (13 << 8) | 1, 44 + 4 * INDEX) for INDEX in range(9))
    DATA_RELS += b''.join(struct.pack('>IIi', OFFSET, (12 << 8) | 1, 0) for OFFSET in range(104, 176, 4))
    FIRST = 9
  else:
    add('@4', 0, 36, 1, 0, 2, 4)
    add('@5', 0, 8, 1, 0, 3, 8)
    add('MapRestoreEvents', 0, 80, 2, 1, 1, 4)
    WORDS = [0xC8200000, 0x28000008, 0x7F9C0774, 0x7F7B0774, 0x4181001C, 0x3C600000, 0x5400103A, 0x38630000, 0x7C03002E, 0x7C0903A6, 0x4E800420] + [0x4E800020] * 9
    TEXT = struct.pack('>20I', *WORDS)
    DATA = bytes(36)
    SDA = bytes.fromhex('4330000080000000')
    TEXT_RELS = b''.join(struct.pack('>IIi', OFFSET, (INDEX << 8) | KIND, 0) for OFFSET, INDEX, KIND in [(0, 5, 109), (22, 4, 6), (30, 4, 4)])
    DATA_RELS = b''.join(struct.pack('>IIi', INDEX * 4, (6 << 8) | 1, 44 + INDEX * 4) for INDEX in range(9))
    FIRST = 6
  SECNAMES = bytearray(b'\0')
  OFFSETS = [0]
  for NAME in NAMES[1:]:
    OFFSETS.append(len(SECNAMES))
    SECNAMES.extend(NAME.encode() + b'\0')
  CONTENT = [b'', TEXT, DATA, SDA, TEXT_RELS, DATA_RELS, b'CodeWarrior' + bytes(33) + b''.join(RECORDS), b''.join(SYMBOLS), STRINGS, SECNAMES]
  TYPES = [0, 1, 1, 1, 4, 4, 1, 2, 3, 3]
  FLAGS = [0, 6, 3, 3, 0, 0, 0, 0, 0, 0]
  ALIGNS = [0, 4, 8, 8, 4, 4, 1, 4, 1, 1]
  OUTPUT = bytearray(52)
  HEADERS = []
  for INDEX, NAME in enumerate(NAMES):
    OUTPUT.extend(bytes((-len(OUTPUT)) % max(ALIGNS[INDEX], 1)))
    OFFSET = len(OUTPUT) if INDEX else 0
    OUTPUT.extend(CONTENT[INDEX])
    LINK = 7 if INDEX in [4, 5] else 8 if INDEX == 7 else 0
    INFO = 1 if INDEX == 4 else 2 if INDEX == 5 else FIRST if INDEX == 7 else 0
    HEADERS.append((OFFSETS[INDEX], TYPES[INDEX], FLAGS[INDEX], 0, OFFSET, len(CONTENT[INDEX]), LINK, INFO, ALIGNS[INDEX], 12 if INDEX in [4, 5] else 16 if INDEX == 7 else 0))
  OUTPUT.extend(bytes((-len(OUTPUT)) % 4))
  SHOFF = len(OUTPUT)
  OUTPUT.extend(b''.join(struct.pack('>10I', *ROW) for ROW in HEADERS))
  struct.pack_into('>16sHHIIIIIHHHHHH', OUTPUT, 0, b'\x7fELF\x01\x02\x01' + bytes(9), 1, 20, 1, 0, 0, SHOFF, 0, 52, 0, 0, 40, 10, 9)
  PATH.write_bytes(OUTPUT)


class JointTableBiasTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_joint36_')))
    SELF.INPUT = SELF.ROOT / 'consumer.o'
    SELF.PROVIDER = SELF.ROOT / 'provider.o'
    SELF.OUTPUT = SELF.ROOT / 'output.o'
    fixture(SELF.INPUT)
    fixture(SELF.PROVIDER, True)
    SELF.TABLE = 'jumptable_8028F6DC'
    SELF.BIAS = 'lbl_80377208'

  def operation(SELF):
    FUNCTION = getattr(mwcc_aliases, 'import_joint_table_bias', None)
    SELF.assertTrue(callable(FUNCTION), 'separate guarded joint36 table/bias operation is missing')
    FUNCTION(SELF.INPUT, SELF.OUTPUT, SELF.TABLE, SELF.BIAS, SELF.PROVIDER)

  def test_joint_suffix_preserves_every_index_relocation_and_runtime_byte(SELF):
    BEFORE = Elf(SELF.INPUT)
    OWNER = SELF.PROVIDER.read_bytes()
    SELF.operation()
    AFTER = Elf(SELF.OUTPUT)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), OWNER)
    SELF.assertEqual(AFTER.rels, BEFORE.rels)
    SELF.assertEqual(AFTER.syms[4], dict(BEFORE.syms[4], name=SELF.TABLE, bind=2))
    SELF.assertEqual(AFTER.syms[5], dict(BEFORE.syms[5], name=SELF.BIAS, bind=2))
    SELF.assertEqual(AFTER.syms[:4] + AFTER.syms[6:], BEFORE.syms[:4] + BEFORE.syms[6:])
    ST, = [INDEX for INDEX, SECTION in enumerate(BEFORE.secs) if SECTION['type'] == 2]
    SELF.assertEqual((BEFORE.secs[ST]['info'], AFTER.secs[ST]['info']), (6, 4))
    for INDEX, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.symtab', '.strtab'):
        SELF.assertEqual(AFTER.sec_bytes(INDEX), BEFORE.sec_bytes(INDEX))

  def test_all_five_provider_data_objects_must_remain_complete_and_retained(SELF):
    ORIGINAL = SELF.PROVIDER.read_bytes()
    for INDEX in [7, 8, 9, 10, 11]:
      with SELF.subTest(index=INDEX):
        SELF.PROVIDER.write_bytes(ORIGINAL)
        E, H, ST, CI, STR = mwcc_aliases.read_object(SELF.PROVIDER)
        DATA = bytearray(E.sec_bytes(CI))
        DATA[44 + 8 * INDEX + 5] = 0
        mwcc_aliases.write_sections(SELF.PROVIDER, E, H, {CI: DATA}, SELF.PROVIDER)
        SELF.reject()

  def reject(SELF):
    BEFORE = SELF.INPUT.read_bytes()
    OWNER = SELF.PROVIDER.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserve output')
    FUNCTION = getattr(mwcc_aliases, 'import_joint_table_bias', None)
    SELF.assertTrue(callable(FUNCTION))
    with SELF.assertRaises(ValueError):
      FUNCTION(SELF.INPUT, SELF.OUTPUT, SELF.TABLE, SELF.BIAS, SELF.PROVIDER)
    SELF.assertEqual(SELF.OUTPUT.read_bytes(), b'preserve output')
    SELF.assertEqual(SELF.INPUT.read_bytes(), BEFORE)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), OWNER)

  def test_manifest_mode_is_explicit_and_old_runtime_profile_remains_rejected(SELF):
    MANIFEST = {'joint_table_bias_import': {'table': SELF.TABLE, 'bias': SELF.BIAS, 'provider': str(SELF.PROVIDER)}}
    try:
      RESULT = mwcc_aliases.bias_provider(MANIFEST)
    except ValueError as ERROR:
      SELF.fail('new explicit manifest mode rejected: ' + str(ERROR))
    SELF.assertEqual(RESULT, SELF.PROVIDER)
    SELF.OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaises(ValueError):
      mwcc_aliases.import_bias(SELF.INPUT, SELF.OUTPUT, SELF.BIAS, SELF.PROVIDER)
    SELF.assertEqual(SELF.OUTPUT.read_bytes(), b'preserve output')

  def test_corrupt_consumer_inputs_reject_atomically(SELF):
    ORIGINAL = SELF.INPUT.read_bytes()
    CASES = ['table_bytes', 'bias_bytes', 'table_size', 'table_force', 'bias_force', 'section_force', 'function_force', 'function_extent', 'suffix_order', 'table_pointer_target', 'table_pointer_addend', 'missing_pointer', 'duplicate_pointer', 'address_addend', 'section_reference', 'bias_kind', 'bias_store', 'no_bias_read', 'bound', 'scheduled_extend', 'default_inside', 'dispatcher_register', 'address_placeholder', 'bias_placeholder', 'extra_runtime']
    for CASE in CASES:
      with SELF.subTest(case=CASE):
        SELF.INPUT.write_bytes(ORIGINAL)
        E, H, ST, CI, STR = mwcc_aliases.read_object(SELF.INPUT)
        TI, = E.sec_index('.text')
        DI, = E.sec_index('.data')
        SI, = E.sec_index('.sdata2')
        TR, = [INDEX for INDEX, SECTION in enumerate(E.secs) if SECTION['type'] == 4 and SECTION['info'] == TI]
        DR, = [INDEX for INDEX, SECTION in enumerate(E.secs) if SECTION['type'] == 4 and SECTION['info'] == DI]
        CONTENTS = {}
        if CASE in ['table_bytes', 'bias_bytes']:
          INDEX = DI if CASE == 'table_bytes' else SI
          DATA = bytearray(E.sec_bytes(INDEX)); DATA[0] ^= 1; CONTENTS[INDEX] = DATA
        elif CASE in ['table_force', 'bias_force', 'section_force', 'function_force']:
          INDEX = {'table_force': 4, 'bias_force': 5, 'section_force': 2, 'function_force': 6}[CASE]
          DATA = bytearray(E.sec_bytes(CI)); DATA[44 + 8 * INDEX + 5] = 8; CONTENTS[CI] = DATA
        elif CASE in ['table_size', 'function_extent']:
          DATA = bytearray(E.sec_bytes(ST)); struct.pack_into('>I', DATA, 16 * (4 if CASE == 'table_size' else 6) + 8, 32 if CASE == 'table_size' else 76); CONTENTS[ST] = DATA
        elif CASE == 'suffix_order':
          H[ST][7] = 5
        elif CASE in ['table_pointer_target', 'table_pointer_addend', 'missing_pointer', 'duplicate_pointer']:
          DATA = bytearray(E.sec_bytes(DR))
          if CASE == 'table_pointer_target': struct.pack_into('>I', DATA, 4, (5 << 8) | 1)
          elif CASE == 'table_pointer_addend': struct.pack_into('>i', DATA, 8, 80)
          elif CASE == 'missing_pointer': del DATA[-12:]
          else: struct.pack_into('>I', DATA, 12, 0)
          CONTENTS[DR] = DATA
        elif CASE in ['address_addend', 'section_reference', 'bias_kind', 'no_bias_read']:
          DATA = bytearray(E.sec_bytes(TR))
          if CASE == 'address_addend': struct.pack_into('>i', DATA, 20, 4)
          elif CASE == 'section_reference': struct.pack_into('>I', DATA, 16, (2 << 8) | 6)
          elif CASE == 'bias_kind': struct.pack_into('>I', DATA, 4, (5 << 8) | 1)
          else: del DATA[:12]
          CONTENTS[TR] = DATA
        elif CASE == 'extra_runtime':
          H[CI][2] = 2
        else:
          DATA = bytearray(E.sec_bytes(TI))
          OFFSET, WORD = {'bias_store': (0, 0xD8200000), 'bound': (4, 0x28000009), 'scheduled_extend': (8, 0x7F9C0775), 'default_inside': (16, 0x41810018), 'dispatcher_register': (20, 0x3C800000), 'address_placeholder': (20, 0x3C600004), 'bias_placeholder': (0, 0xC8200004)}[CASE]
          struct.pack_into('>I', DATA, OFFSET, WORD); CONTENTS[TI] = DATA
        mwcc_aliases.write_sections(SELF.INPUT, E, H, CONTENTS, SELF.INPUT)
        SELF.reject()

  def test_corrupt_provider_partition_pointers_and_signed_bias_reject_atomically(SELF):
    ORIGINAL = SELF.PROVIDER.read_bytes()
    CASES = ['data_extent', 'data_alignment', 'overlap', 'truncated_object', 'weak_object', 'object_alignment', 'table_bytes', 'wrong_function', 'wrong_case', 'duplicate_pointer', 'signed_bytes', 'bias_unretained', 'alias_alignment', 'alias_binding']
    for CASE in CASES:
      with SELF.subTest(case=CASE):
        SELF.PROVIDER.write_bytes(ORIGINAL)
        E, H, ST, CI, STR = mwcc_aliases.read_object(SELF.PROVIDER)
        DI, = E.sec_index('.data')
        SI, = E.sec_index('.sdata2')
        DR, = [INDEX for INDEX, SECTION in enumerate(E.secs) if SECTION['type'] == 4 and SECTION['info'] == DI]
        CONTENTS = {}
        if CASE in ['data_extent', 'data_alignment']:
          H[DI][5 if CASE == 'data_extent' else 8] = 172 if CASE == 'data_extent' else 4
        elif CASE in ['overlap', 'truncated_object', 'weak_object', 'alias_binding']:
          DATA = bytearray(E.sec_bytes(ST))
          if CASE == 'overlap': struct.pack_into('>I', DATA, 11 * 16 + 4, 64)
          elif CASE == 'truncated_object': struct.pack_into('>I', DATA, 11 * 16 + 8, 32)
          else: DATA[(11 if CASE == 'weak_object' else 14) * 16 + 12] = 0x21 if CASE == 'weak_object' else 0x23
          CONTENTS[ST] = DATA
        elif CASE in ['object_alignment', 'bias_unretained', 'alias_alignment']:
          DATA = bytearray(E.sec_bytes(CI))
          if CASE == 'bias_unretained': DATA[44 + 8 * 5 + 5] = 0
          else: struct.pack_into('>I', DATA, 44 + 8 * (11 if CASE == 'object_alignment' else 14), 8 if CASE == 'object_alignment' else 16)
          CONTENTS[CI] = DATA
        elif CASE in ['table_bytes', 'signed_bytes']:
          INDEX = DI if CASE == 'table_bytes' else SI
          DATA = bytearray(E.sec_bytes(INDEX)); DATA[68 if CASE == 'table_bytes' else 15] ^= 1; CONTENTS[INDEX] = DATA
        else:
          DATA = bytearray(E.sec_bytes(DR))
          if CASE == 'wrong_function': struct.pack_into('>I', DATA, 4, (12 << 8) | 1)
          elif CASE == 'wrong_case': struct.pack_into('>i', DATA, 8, 48)
          else: struct.pack_into('>I', DATA, 12, 68)
          CONTENTS[DR] = DATA
        mwcc_aliases.write_sections(SELF.PROVIDER, E, H, CONTENTS, SELF.PROVIDER)
        SELF.reject()

  def test_provider_cannot_be_used_as_output(SELF):
    ORIGINAL = SELF.PROVIDER.read_bytes()
    FUNCTION = getattr(mwcc_aliases, 'import_joint_table_bias', None)
    SELF.assertTrue(callable(FUNCTION), 'separate guarded joint36 table/bias operation is missing')
    with SELF.assertRaises(ValueError):
      FUNCTION(SELF.INPUT, SELF.PROVIDER, SELF.TABLE, SELF.BIAS, SELF.PROVIDER)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), ORIGINAL)


  def test_selected_provider_table_name_must_be_unique_across_all_sections_and_undefineds(SELF):
    ORIGINAL = SELF.PROVIDER.read_bytes()
    for CASE in ['other_section', 'undefined']:
      with SELF.subTest(case=CASE):
        SELF.PROVIDER.write_bytes(ORIGINAL)
        E, H, ST, CI, STR = mwcc_aliases.read_object(SELF.PROVIDER)
        DATA = bytearray(E.sec_bytes(ST))
        NAME_OFFSET = struct.unpack_from('>I', DATA, 11 * 16)[0]
        CONTENTS = {}
        if CASE == 'other_section':
          struct.pack_into('>I', DATA, 12 * 16, NAME_OFFSET)
        else:
          DATA.extend(struct.pack('>IIIBBH', NAME_OFFSET, 0, 0, 0x10, 0, 0))
          CONTENTS[CI] = E.sec_bytes(CI) + struct.pack('>II', 4, 0)
        CONTENTS[ST] = DATA
        mwcc_aliases.write_sections(SELF.PROVIDER, E, H, CONTENTS, SELF.PROVIDER)
        SELF.reject()



if __name__ == '__main__':
  unittest.main()
