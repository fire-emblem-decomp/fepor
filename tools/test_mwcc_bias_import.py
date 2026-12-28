from pathlib import Path
import json
import struct
import sys
import tempfile
import unittest
from unittest import mock
import warnings

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from mwcc_aliases import bias_provider, export_aliases, import_bias, main
import mwcc_aliases
from test_mwcc_aliases import fixture
from elfdol import Elf


def bias_fixture(PATH):
  fixture(PATH)
  ELF = Elf(str(PATH))
  DATA = bytearray(ELF.D)
  ST, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 2]
  SI, = ELF.sec_index('.sdata2')
  TI, = ELF.sec_index('.text')
  SHOFF = struct.unpack_from('>I', DATA, 32)[0]
  struct.pack_into('>I', DATA, SHOFF + SI * 40 + 20, 8)
  DATA[ELF.secs[SI]['off']:ELF.secs[SI]['off'] + 8] = bytes.fromhex('4330000080000000')
  DATA[ELF.secs[TI]['off']:ELF.secs[TI]['off'] + 4] = bytes.fromhex('c8200000')
  for INDEX in (3, 4, 5):
    struct.pack_into('>IIBBH', DATA, ST['off'] + 16 * INDEX + 4, 0, 0, 0, 0, 0)
  NAME_OFFSET = struct.unpack_from('>I', DATA, ST['off'] + 6 * 16)[0]
  STR = ELF.secs[ST['link']]
  DATA[STR['off'] + NAME_OFFSET:STR['off'] + NAME_OFFSET + 7] = b'@6\0\0\0\0\0'
  struct.pack_into('>IIBBH', DATA, ST['off'] + 6 * 16 + 4, 0, 8, 1, 0, SI)
  RELA, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 4]
  struct.pack_into('>IIi', DATA, RELA['off'], 0, (6 << 8) | 109, 0)
  PATH.write_bytes(DATA)


def pair_fixture(PATH):
  fixture(PATH)
  ELF = Elf(str(PATH))
  SI, = ELF.sec_index('.sdata2')
  TI, = ELF.sec_index('.text')
  RI, = [I for I, S in enumerate(ELF.secs) if S['type'] == 4]
  ST, = [S for S in ELF.secs if S['type'] == 2]
  STR = ELF.secs[ST['link']]
  RAW = bytearray(ELF.D)
  SHOFF = struct.unpack_from('>I', RAW, 32)[0]
  struct.pack_into('>I', RAW, SHOFF + SI * 40 + 20, 16)
  RAW[ELF.secs[SI]['off']:ELF.secs[SI]['off'] + 16] = bytes.fromhex('43300000800000004330000000000000')
  RAW[ELF.secs[TI]['off']:ELF.secs[TI]['off'] + 8] = bytes.fromhex('c8200000c8400000')
  for INDEX in (3, 4):
    struct.pack_into('>IIBBH', RAW, ST['off'] + INDEX * 16 + 4, 0, 0, 0, 0, 0)
  for INDEX, OFFSET in ((5, 0), (6, 8)):
    struct.pack_into('>IIBBH', RAW, ST['off'] + INDEX * 16 + 4, OFFSET, 8, 1, 0, SI)
    NAME = struct.unpack_from('>I', RAW, ST['off'] + INDEX * 16)[0]
    RAW[STR['off'] + NAME:STR['off'] + NAME + 3] = ('@' + str(INDEX)).encode() + bytes(1)
  REL_OFFSET = len(RAW)
  RAW.extend(struct.pack('>IIiIIi', 0, (5 << 8) | 109, 0, 4, (6 << 8) | 109, 0))
  struct.pack_into('>II', RAW, SHOFF + RI * 40 + 16, REL_OFFSET, 24)
  PATH.write_bytes(RAW)


class BiasImportTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.TEMP = tempfile.TemporaryDirectory(prefix='mwcc_bias_')
    SELF.addCleanup(SELF.TEMP.cleanup)
    ROOT = Path(SELF.TEMP.name)
    SELF.INPUT = ROOT / 'consumer.o'
    SELF.OUTPUT = ROOT / 'output.o'
    SELF.PROVIDER = ROOT / 'provider.o'
    SELF.NAME = 'lbl_80378D58'
    bias_fixture(SELF.INPUT)
    export_aliases(SELF.INPUT, SELF.PROVIDER, [dict(name=SELF.NAME, section='.sdata2', offset=0, bytes='4330000080000000', retain=True)])

  def test_only_binding_name_and_first_global_change(SELF):
    import_bias(SELF.INPUT, SELF.OUTPUT, SELF.NAME, SELF.PROVIDER)
    BEFORE, AFTER = Elf(str(SELF.INPUT)), Elf(str(SELF.OUTPUT))
    SELF.assertEqual(len(BEFORE.syms), len(AFTER.syms))
    SELF.assertEqual(AFTER.syms[6], dict(BEFORE.syms[6], name=SELF.NAME, bind=2))
    SELF.assertEqual(AFTER.syms[:6] + AFTER.syms[7:], BEFORE.syms[:6] + BEFORE.syms[7:])
    SELF.assertEqual(AFTER.rels, BEFORE.rels)
    ST, = [SECTION for SECTION in BEFORE.secs if SECTION['type'] == 2]
    NEW_ST, = [SECTION for SECTION in AFTER.secs if SECTION['type'] == 2]
    SELF.assertEqual(ST['info'], 7)
    SELF.assertEqual(NEW_ST['info'], 6)
    RAW = bytearray(AFTER.sec_bytes(AFTER.secs.index(NEW_ST)))
    ORIGINAL = BEFORE.sec_bytes(BEFORE.secs.index(ST))
    RAW[6 * 16:6 * 16 + 4] = ORIGINAL[6 * 16:6 * 16 + 4]
    RAW[6 * 16 + 12] = ORIGINAL[6 * 16 + 12]
    SELF.assertEqual(RAW, ORIGINAL)
    for I, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.symtab', '.strtab'):
        SELF.assertEqual(AFTER.sec_bytes(I), BEFORE.sec_bytes(I))

  def test_rejects_wrong_consumer_bytes(SELF):
    SELF.mutate_section(SELF.INPUT, '.sdata2', 0)
    SELF.reject()

  def test_rejects_wrong_provider_bytes(SELF):
    SELF.mutate_section(SELF.PROVIDER, '.sdata2', 0)
    SELF.reject()

  def test_rejects_unretained_provider_object(SELF):
    export_aliases(SELF.INPUT, SELF.PROVIDER, [dict(name=SELF.NAME, section='.sdata2', offset=0, bytes='4330000080000000', retain=False)])
    SELF.reject()

  def test_rejects_weak_underlying_provider_object(SELF):
    ELF = Elf(str(SELF.PROVIDER))
    ST, = [I for I, SECTION in enumerate(ELF.secs) if SECTION['type'] == 2]
    RAW = bytearray(ELF.D)
    RAW[ELF.secs[ST]['off'] + 6 * 16 + 12] = 0x21
    SHOFF = struct.unpack_from('>I', RAW, 32)[0]
    struct.pack_into('>I', RAW, SHOFF + ST * 40 + 28, 6)
    SELF.PROVIDER.write_bytes(RAW)
    SELF.reject()

  def test_rejects_missing_bias_load(SELF):
    ELF = Elf(str(SELF.INPUT))
    RELA, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 4]
    RAW = bytearray(ELF.D)
    struct.pack_into('>I', RAW, RELA['off'] + 4, (8 << 8) | 109)
    SELF.INPUT.write_bytes(RAW)
    SELF.reject()

  def test_rejects_wrong_bias_alignment_or_extent(SELF):
    for PATH in (SELF.INPUT, SELF.PROVIDER):
      ORIGINAL = PATH.read_bytes()
      for FIELD, VALUE in ((20, 4), (32, 4)):
        with SELF.subTest(path=PATH.name, field=FIELD):
          ELF = Elf(str(PATH))
          SI, = ELF.sec_index('.sdata2')
          RAW = bytearray(ORIGINAL)
          SHOFF = struct.unpack_from('>I', RAW, 32)[0]
          struct.pack_into('>I', RAW, SHOFF + SI * 40 + FIELD, VALUE)
          PATH.write_bytes(RAW)
          SELF.reject()
          PATH.write_bytes(ORIGINAL)

  def test_rejects_forced_consumer_literal(SELF):
    ELF = Elf(str(SELF.INPUT))
    CI, = ELF.sec_index('.comment')
    RAW = bytearray(ELF.D)
    RAW[ELF.secs[CI]['off'] + 44 + 6 * 8 + 5] = 8
    SELF.INPUT.write_bytes(RAW)
    SELF.reject()

  def test_rejects_nontrailing_local_and_invalid_symbol_order(SELF):
    for INFO in (6, 8):
      with SELF.subTest(first_global=INFO):
        bias_fixture(SELF.INPUT)
        RAW = bytearray(SELF.INPUT.read_bytes())
        ELF = Elf(str(SELF.INPUT))
        ST, = [I for I, SECTION in enumerate(ELF.secs) if SECTION['type'] == 2]
        SHOFF = struct.unpack_from('>I', RAW, 32)[0]
        struct.pack_into('>I', RAW, SHOFF + ST * 40 + 28, INFO)
        SELF.INPUT.write_bytes(RAW)
        SELF.reject()

  def test_rejects_existing_target_name(SELF):
    export_aliases(SELF.INPUT, SELF.INPUT, [dict(name=SELF.NAME, section='.sdata2', offset=0, bytes='4330000080000000')])
    SELF.reject()

  def test_rejects_other_consumer_export_from_bias_section(SELF):
    export_aliases(SELF.INPUT, SELF.INPUT, [dict(name='OLD_CONSUMER_BIAS', section='.sdata2', offset=0, bytes='4330000080000000')])
    SELF.reject()

  def test_rejects_valid_order_with_later_local(SELF):
    ELF = Elf(str(SELF.INPUT))
    ST, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 2]
    CI, = ELF.sec_index('.comment')
    RELA, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 4]
    RAW = bytearray(ELF.D)
    A, B = ST['off'] + 5 * 16, ST['off'] + 6 * 16
    RAW[A:A + 16], RAW[B:B + 16] = RAW[B:B + 16], RAW[A:A + 16]
    A, B = ELF.secs[CI]['off'] + 44 + 5 * 8, ELF.secs[CI]['off'] + 44 + 6 * 8
    RAW[A:A + 8], RAW[B:B + 8] = RAW[B:B + 8], RAW[A:A + 8]
    struct.pack_into('>I', RAW, RELA['off'] + 4, (5 << 8) | 109)
    SELF.INPUT.write_bytes(RAW)
    SELF.reject()

  def test_manifest_provider_and_rejected_mixed_operations(SELF):
    SELF.assertIsNone(bias_provider([{'name': SELF.NAME}]))
    SELF.assertEqual(bias_provider({'bias_import': {'name': SELF.NAME, 'provider': str(SELF.PROVIDER)}}), SELF.PROVIDER)
    for MANIFEST in ({}, {'bias_import': {}}, {'bias_import': {'name': SELF.NAME, 'provider': ''}}, {'bias_import': {'name': SELF.NAME, 'provider': str(SELF.PROVIDER)}, 'aliases': []}):
      with SELF.subTest(manifest=MANIFEST), SELF.assertRaises(ValueError):
        bias_provider(MANIFEST)

  def test_cli_dispatches_bias_import_in_place(SELF):
    MANIFEST = Path(SELF.TEMP.name) / 'import.json'
    MANIFEST.write_text(json.dumps({'bias_import': {'name': SELF.NAME, 'provider': str(SELF.PROVIDER)}}))
    with mock.patch.object(sys, 'argv', ['mwcc_aliases.py', str(SELF.INPUT), str(MANIFEST)]):
      main()
    SELF.assertEqual(Elf(str(SELF.INPUT)).syms[6]['bind'], 2)

  def test_rejects_unaligned_instruction_relocation(SELF):
    ELF = Elf(str(SELF.INPUT))
    RELA, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 4]
    RAW = bytearray(ELF.D)
    struct.pack_into('>I', RAW, RELA['off'], 1)
    SELF.INPUT.write_bytes(RAW)
    SELF.reject()

  def test_rejects_additional_reference_through_section_symbol(SELF):
    ELF = Elf(str(SELF.INPUT))
    RI, = [I for I, SECTION in enumerate(ELF.secs) if SECTION['type'] == 4]
    TI, = ELF.sec_index('.text')
    RAW = bytearray(ELF.D)
    OFFSET = len(RAW)
    RAW.extend(ELF.sec_bytes(RI) + struct.pack('>IIi', 4, (2 << 8) | 109, 0))
    SHOFF = struct.unpack_from('>I', RAW, 32)[0]
    struct.pack_into('>II', RAW, SHOFF + RI * 40 + 16, OFFSET, 24)
    RAW[ELF.secs[TI]['off'] + 4:ELF.secs[TI]['off'] + 8] = bytes.fromhex('c8200000')
    SELF.INPUT.write_bytes(RAW)
    SELF.reject()

  def test_rejects_non_sda_load_or_offset_references(SELF):
    for KIND, ADD, INSTRUCTION in ((1, 0, 'c8200000'), (109, 4, 'c8200000'), (109, 0, '90200000')):
      with SELF.subTest(kind=KIND, addend=ADD, instruction=INSTRUCTION):
        bias_fixture(SELF.INPUT)
        ELF = Elf(str(SELF.INPUT))
        RELA, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 4]
        TI, = ELF.sec_index('.text')
        RAW = bytearray(ELF.D)
        struct.pack_into('>IIi', RAW, RELA['off'], 0, (6 << 8) | KIND, ADD)
        RAW[ELF.secs[TI]['off']:ELF.secs[TI]['off'] + 4] = bytes.fromhex(INSTRUCTION)
        SELF.INPUT.write_bytes(RAW)
        SELF.reject()

  def test_rejects_named_or_nonlocal_original_constant(SELF):
    for INFO in (0x11, 0x21):
      with SELF.subTest(info=INFO):
        bias_fixture(SELF.INPUT)
        ELF = Elf(str(SELF.INPUT))
        ST, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 2]
        RAW = bytearray(ELF.D)
        RAW[ST['off'] + 6 * 16 + 12] = INFO
        SELF.INPUT.write_bytes(RAW)
        SELF.reject()
    bias_fixture(SELF.INPUT)
    ELF = Elf(str(SELF.INPUT))
    ST, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 2]
    RAW = bytearray(ELF.D)
    struct.pack_into('>I', RAW, ST['off'] + 6 * 16, struct.unpack_from('>I', RAW, ST['off'] + 5 * 16)[0])
    SELF.INPUT.write_bytes(RAW)
    SELF.reject()

  def test_rejects_missing_or_weak_provider_alias(SELF):
    bias_fixture(SELF.PROVIDER)
    SELF.reject()
    SELF.setUp_provider()
    ELF = Elf(str(SELF.PROVIDER))
    ST, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 2]
    INDEX, = [I for I, SYMBOL in enumerate(ELF.syms) if SYMBOL['name'] == SELF.NAME]
    RAW = bytearray(ELF.D)
    RAW[ST['off'] + INDEX * 16 + 12] = 0x23
    SELF.PROVIDER.write_bytes(RAW)
    SELF.reject()

  def test_failed_atomic_replace_preserves_original(SELF):
    ORIGINAL = SELF.INPUT.read_bytes()
    with mock.patch('os.replace', side_effect=OSError('replacement failed')):
      with SELF.assertRaises(OSError):
        import_bias(SELF.INPUT, SELF.INPUT, SELF.NAME, SELF.PROVIDER)
    SELF.assertEqual(SELF.INPUT.read_bytes(), ORIGINAL)
    SELF.assertEqual(sorted(PATH.name for PATH in Path(SELF.TEMP.name).iterdir()), ['consumer.o', 'provider.o'])

  def paired_provider(SELF):
    fixture(SELF.PROVIDER)
    ELF = Elf(str(SELF.PROVIDER))
    SI, = ELF.sec_index('.sdata2')
    ST, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 2]
    RAW = bytearray(ELF.D)
    SHOFF = struct.unpack_from('>I', RAW, 32)[0]
    struct.pack_into('>I', RAW, SHOFF + SI * 40 + 20, 16)
    RAW[ELF.secs[SI]['off']:ELF.secs[SI]['off'] + 16] = bytes.fromhex('43300000800000004330000000000000')
    for INDEX in (3, 4):
      struct.pack_into('>IIBBH', RAW, ST['off'] + 16 * INDEX + 4, 0, 0, 0, 0, 0)
    for INDEX, OFFSET in ((5, 0), (6, 8)):
      struct.pack_into('>IIBBH', RAW, ST['off'] + 16 * INDEX + 4, OFFSET, 8, 1, 0, SI)
    SELF.PROVIDER.write_bytes(RAW)
    export_aliases(SELF.PROVIDER, SELF.PROVIDER, [
      dict(name=SELF.NAME, section='.sdata2', offset=0, bytes='4330000080000000', retain=True),
      dict(name='lbl_80378D60', section='.sdata2', offset=8, bytes='4330000000000000', retain=True),
    ])

  def unsigned_consumer(SELF):
    SELF.NAME = 'lbl_80378D60'
    ELF = Elf(str(SELF.INPUT))
    SI, = ELF.sec_index('.sdata2')
    RAW = bytearray(ELF.D)
    RAW[ELF.secs[SI]['off'] + 4:ELF.secs[SI]['off'] + 8] = bytes(4)
    SELF.INPUT.write_bytes(RAW)

  def test_signed_consumer_selects_first_retained_pair_object(SELF):
    SELF.paired_provider()
    BEFORE = SELF.PROVIDER.read_bytes()
    SELF.test_only_binding_name_and_first_global_change()
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), BEFORE)

  def test_unsigned_consumer_selects_second_retained_pair_object(SELF):
    SELF.paired_provider()
    SELF.unsigned_consumer()
    BEFORE = SELF.PROVIDER.read_bytes()
    SELF.test_only_binding_name_and_first_global_change()
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), BEFORE)

  def test_rejects_unretained_prefix_even_when_suffix_is_selected(SELF):
    SELF.paired_provider()
    SELF.unsigned_consumer()
    ELF = Elf(str(SELF.PROVIDER))
    CI, = ELF.sec_index('.comment')
    RAW = bytearray(ELF.D)
    RAW[ELF.secs[CI]['off'] + 44 + 5 * 8 + 5] &= ~8
    SELF.PROVIDER.write_bytes(RAW)
    SELF.reject()

  def test_rejects_unretained_suffix_even_when_prefix_is_selected(SELF):
    SELF.paired_provider()
    ELF = Elf(str(SELF.PROVIDER))
    CI, = ELF.sec_index('.comment')
    RAW = bytearray(ELF.D)
    RAW[ELF.secs[CI]['off'] + 44 + 6 * 8 + 5] &= ~8
    SELF.PROVIDER.write_bytes(RAW)
    SELF.reject()

  def test_rejects_wrong_pair_or_selected_bytes(SELF):
    SELF.paired_provider()
    ORIGINAL = SELF.PROVIDER.read_bytes()
    ELF = Elf(str(SELF.PROVIDER))
    SI, = ELF.sec_index('.sdata2')
    for OFFSET in (0, 8, 12):
      SELF.PROVIDER.write_bytes(ORIGINAL)
      SELF.mutate_section(SELF.PROVIDER, '.sdata2', OFFSET)
      SELF.reject()
    SELF.PROVIDER.write_bytes(ORIGINAL)
    SELF.unsigned_consumer()
    SELF.NAME = 'lbl_80378D58'
    SELF.reject()

  def test_rejects_pair_object_overlap_extent_or_extra_object(SELF):
    SELF.paired_provider()
    ORIGINAL = SELF.PROVIDER.read_bytes()
    ELF = Elf(str(SELF.PROVIDER))
    ST, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 2]
    for INDEX, VALUE, SIZE in ((5, 0, 16), (6, 4, 8), (6, 8, 4), (3, 0, 4)):
      RAW = bytearray(ORIGINAL)
      struct.pack_into('>IIBBH', RAW, ST['off'] + INDEX * 16 + 4, VALUE, SIZE, 1, 0, 2)
      SELF.PROVIDER.write_bytes(RAW)
      SELF.reject()

  def test_rejects_pair_alias_at_interior_or_wrong_object(SELF):
    SELF.paired_provider()
    ORIGINAL = SELF.PROVIDER.read_bytes()
    ELF = Elf(str(SELF.PROVIDER))
    ST, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 2]
    INDEX, = [I for I, SYMBOL in enumerate(ELF.syms) if SYMBOL['name'] == SELF.NAME]
    for OFFSET in (4, 8, 16):
      RAW = bytearray(ORIGINAL)
      struct.pack_into('>I', RAW, ST['off'] + INDEX * 16 + 4, OFFSET)
      SELF.PROVIDER.write_bytes(RAW)
      SELF.reject()

  def test_rejects_weak_or_misaligned_pair_objects(SELF):
    SELF.paired_provider()
    ORIGINAL = SELF.PROVIDER.read_bytes()
    ELF = Elf(str(SELF.PROVIDER))
    ST, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 2]
    CI, = ELF.sec_index('.comment')
    for INDEX in (5, 6):
      RAW = bytearray(ORIGINAL)
      RAW[ST['off'] + INDEX * 16 + 12] = 0x21
      SELF.PROVIDER.write_bytes(RAW)
      SELF.reject()
      for ALIGN in (4, 16):
        RAW = bytearray(ORIGINAL)
        struct.pack_into('>I', RAW, ELF.secs[CI]['off'] + 44 + INDEX * 8, ALIGN)
        SELF.PROVIDER.write_bytes(RAW)
        SELF.reject()

  def test_rejects_provider_pair_relocations(SELF):
    SELF.paired_provider()
    ELF = Elf(str(SELF.PROVIDER))
    RI, = [I for I, SECTION in enumerate(ELF.secs) if SECTION['type'] == 4]
    RAW = bytearray(ELF.D)
    SHOFF = struct.unpack_from('>I', RAW, 32)[0]
    struct.pack_into('>I', RAW, SHOFF + RI * 40 + 28, 2)
    SELF.PROVIDER.write_bytes(RAW)
    SELF.reject()

  def test_rejects_selected_provider_alias_alignment_drift(SELF):
    SELF.paired_provider()
    SELF.unsigned_consumer()
    ORIGINAL = SELF.PROVIDER.read_bytes()
    ELF = Elf(str(SELF.PROVIDER))
    CI, = ELF.sec_index('.comment')
    INDEX, = [I for I, SYMBOL in enumerate(ELF.syms) if SYMBOL['name'] == SELF.NAME]
    for ALIGN in (1, 4, 16, 32, 64):
      RAW = bytearray(ORIGINAL)
      struct.pack_into('>I', RAW, ELF.secs[CI]['off'] + 44 + INDEX * 8, ALIGN)
      SELF.PROVIDER.write_bytes(RAW)
      SELF.reject()

  def test_rejects_unsupported_unsigned_only_provider(SELF):
    SELF.unsigned_consumer()
    export_aliases(SELF.INPUT, SELF.PROVIDER, [dict(name=SELF.NAME, section='.sdata2', offset=0, bytes='4330000000000000', retain=True)])
    SELF.reject()

  def test_pair_import_preserves_both_indices_and_runtime(SELF):
    SELF.paired_provider()
    pair_fixture(SELF.INPUT)
    NAMES = [SELF.NAME, 'lbl_80378D60']
    IMPORTER = getattr(mwcc_aliases, 'import_biases', None)
    SELF.assertTrue(callable(IMPORTER), 'pair import capability is missing')
    BEFORE = Elf(str(SELF.INPUT))
    IMPORTER(SELF.INPUT, SELF.OUTPUT, NAMES, SELF.PROVIDER)
    AFTER = Elf(str(SELF.OUTPUT))
    SELF.assertEqual(AFTER.syms[5:7], [dict(BEFORE.syms[5], name=NAMES[0], bind=2), dict(BEFORE.syms[6], name=NAMES[1], bind=2)])
    SELF.assertEqual(AFTER.syms[:5] + AFTER.syms[7:], BEFORE.syms[:5] + BEFORE.syms[7:])
    SELF.assertEqual(AFTER.rels, BEFORE.rels)
    ST, = AFTER.sec_index('.symtab')
    SELF.assertEqual(AFTER.secs[ST]['info'], 5)
    for I, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.symtab', '.strtab'):
        SELF.assertEqual(AFTER.sec_bytes(I), BEFORE.sec_bytes(I))

  def test_pair_manifest_selects_provider(SELF):
    MANIFEST = {'bias_pair_import': {'names': [SELF.NAME, 'lbl_80378D60'], 'provider': str(SELF.PROVIDER)}}
    try:
      PROVIDER = bias_provider(MANIFEST)
    except ValueError as ERROR:
      SELF.fail('pair manifest is not supported: ' + str(ERROR))
    SELF.assertEqual(PROVIDER, SELF.PROVIDER)

  def setup_pair(SELF):
    SELF.paired_provider()
    pair_fixture(SELF.INPUT)
    SELF.PAIR_NAMES = [SELF.NAME, 'lbl_80378D60']

  def reject_pair(SELF, NAMES=None):
    ORIGINAL = SELF.INPUT.read_bytes()
    PROVIDER = SELF.PROVIDER.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserve pair output')
    with SELF.assertRaises(ValueError):
      mwcc_aliases.import_biases(SELF.INPUT, SELF.OUTPUT, SELF.PAIR_NAMES if NAMES is None else NAMES, SELF.PROVIDER)
    SELF.assertEqual(SELF.INPUT.read_bytes(), ORIGINAL)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), PROVIDER)
    SELF.assertEqual(SELF.OUTPUT.read_bytes(), b'preserve pair output')

  def test_pair_rejects_swapped_duplicate_or_wrong_count_names(SELF):
    SELF.setup_pair()
    for NAMES in ([SELF.PAIR_NAMES[1], SELF.PAIR_NAMES[0]], [SELF.NAME, SELF.NAME], [], SELF.PAIR_NAMES * 2, [None, SELF.NAME]):
      SELF.reject_pair(NAMES)

  def test_pair_rejects_changed_bytes_on_either_object(SELF):
    SELF.setup_pair()
    ORIGINAL = SELF.INPUT.read_bytes()
    for OFFSET in (0, 7, 8, 15):
      SELF.INPUT.write_bytes(ORIGINAL)
      SELF.mutate_section(SELF.INPUT, '.sdata2', OFFSET)
      SELF.reject_pair()

  def test_pair_rejects_overlap_extent_or_extra_object(SELF):
    SELF.setup_pair()
    ORIGINAL = SELF.INPUT.read_bytes()
    ELF = Elf(str(SELF.INPUT))
    ST, = ELF.sec_index('.symtab')
    for INDEX, OFFSET, SIZE in ((5, 0, 16), (6, 4, 8), (6, 8, 4), (3, 0, 4)):
      RAW = bytearray(ORIGINAL)
      struct.pack_into('>IIBBH', RAW, ELF.secs[ST]['off'] + INDEX * 16 + 4, OFFSET, SIZE, 1, 0, 2)
      SELF.INPUT.write_bytes(RAW)
      SELF.reject_pair()

  def test_pair_rejects_forcing_either_local(SELF):
    SELF.setup_pair()
    ORIGINAL = SELF.INPUT.read_bytes()
    ELF = Elf(str(SELF.INPUT))
    CI, = ELF.sec_index('.comment')
    for INDEX in (5, 6):
      RAW = bytearray(ORIGINAL)
      RAW[ELF.secs[CI]['off'] + 44 + INDEX * 8 + 5] = 8
      SELF.INPUT.write_bytes(RAW)
      SELF.reject_pair()

  def test_pair_rejects_noncontiguous_local_suffix(SELF):
    SELF.setup_pair()
    ELF = Elf(str(SELF.INPUT))
    ST, = ELF.sec_index('.symtab')
    RAW = bytearray(ELF.D)
    A, B = ELF.secs[ST]['off'] + 4 * 16, ELF.secs[ST]['off'] + 5 * 16
    RAW[A:A + 16], RAW[B:B + 16] = RAW[B:B + 16], RAW[A:A + 16]
    SELF.INPUT.write_bytes(RAW)
    SELF.reject_pair()

  def test_pair_rejects_a_missing_load_to_either_object(SELF):
    SELF.setup_pair()
    ORIGINAL = SELF.INPUT.read_bytes()
    ELF = Elf(str(SELF.INPUT))
    RI, = [I for I, S in enumerate(ELF.secs) if S['type'] == 4]
    for SYMBOL in (5, 6):
      RAW = bytearray(ORIGINAL)
      for INDEX in (0, 1):
        struct.pack_into('>I', RAW, ELF.secs[RI]['off'] + 12 * INDEX + 4, (SYMBOL << 8) | 109)
      SELF.INPUT.write_bytes(RAW)
      SELF.reject_pair()

  def test_pair_rejects_section_based_and_offset_loads(SELF):
    SELF.setup_pair()
    ORIGINAL = SELF.INPUT.read_bytes()
    ELF = Elf(str(SELF.INPUT))
    RI, = [I for I, S in enumerate(ELF.secs) if S['type'] == 4]
    for INDEX in (0, 1):
      RAW = bytearray(ORIGINAL)
      struct.pack_into('>I', RAW, ELF.secs[RI]['off'] + 12 * INDEX + 4, (2 << 8) | 109)
      SELF.INPUT.write_bytes(RAW)
      SELF.reject_pair()
      RAW = bytearray(ORIGINAL)
      struct.pack_into('>i', RAW, ELF.secs[RI]['off'] + 12 * INDEX + 8, 4)
      SELF.INPUT.write_bytes(RAW)
      SELF.reject_pair()

  def test_pair_rejects_alias_alignment_drift_for_either_name(SELF):
    SELF.setup_pair()
    ORIGINAL = SELF.PROVIDER.read_bytes()
    ELF = Elf(str(SELF.PROVIDER))
    CI, = ELF.sec_index('.comment')
    for NAME in SELF.PAIR_NAMES:
      INDEX, = [I for I, S in enumerate(ELF.syms) if S['name'] == NAME]
      RAW = bytearray(ORIGINAL)
      struct.pack_into('>I', RAW, ELF.secs[CI]['off'] + 44 + INDEX * 8, 32)
      SELF.PROVIDER.write_bytes(RAW)
      SELF.reject_pair()
      SELF.PROVIDER.write_bytes(ORIGINAL)

  def test_pair_rejects_existing_consumer_export(SELF):
    SELF.setup_pair()
    export_aliases(SELF.INPUT, SELF.INPUT, [dict(name='OLD_PAIR_BIAS', section='.sdata2', offset=0, bytes='4330000080000000')])
    SELF.reject_pair()

  def test_pair_rejects_extra_runtime_section(SELF):
    SELF.setup_pair()
    ELF = Elf(str(SELF.INPUT))
    CI, = ELF.sec_index('.comment')
    RAW = bytearray(ELF.D)
    SHOFF = struct.unpack_from('>I', RAW, 32)[0]
    struct.pack_into('>I', RAW, SHOFF + CI * 40 + 8, 2)
    SELF.INPUT.write_bytes(RAW)
    SELF.reject_pair()

  def test_pair_rejects_forced_or_nonordinary_section_record(SELF):
    SELF.setup_pair()
    ORIGINAL = SELF.INPUT.read_bytes()
    ELF = Elf(str(SELF.INPUT))
    CI, = ELF.sec_index('.comment')
    SI, = ELF.sec_index('.sdata2')
    INDEX, = [I for I, S in enumerate(ELF.syms) if S['type'] == 3 and S['shndx'] == SI]
    for ALIGN, FLAGS in ((8, 0x80000), (8, 1), (4, 0), (16, 0)):
      RAW = bytearray(ORIGINAL)
      struct.pack_into('>II', RAW, ELF.secs[CI]['off'] + 44 + INDEX * 8, ALIGN, FLAGS)
      SELF.INPUT.write_bytes(RAW)
      SELF.reject_pair()

  def test_pair_cli_dispatches_in_place(SELF):
    SELF.setup_pair()
    MANIFEST = Path(SELF.TEMP.name) / 'pair.json'
    MANIFEST.write_text(json.dumps({'bias_pair_import': {'names': SELF.PAIR_NAMES, 'provider': str(SELF.PROVIDER)}}))
    with mock.patch.object(sys, 'argv', ['mwcc_aliases.py', str(SELF.INPUT), str(MANIFEST)]):
      main()
    ELF = Elf(str(SELF.INPUT))
    SELF.assertEqual([(S['name'], S['bind']) for S in ELF.syms[5:7]], [(SELF.NAME, 2), ('lbl_80378D60', 2)])

  def test_pair_manifest_rejects_malformed_or_mixed_operations(SELF):
    for NAMES in ('not a list', [], [SELF.NAME], [SELF.NAME, SELF.NAME], [None, SELF.NAME]):
      with SELF.assertRaises(ValueError):
        bias_provider({'bias_pair_import': {'names': NAMES, 'provider': str(SELF.PROVIDER)}})
    with SELF.assertRaises(ValueError):
      bias_provider({'bias_import': {'name': SELF.NAME, 'provider': str(SELF.PROVIDER)}, 'bias_pair_import': {'names': [SELF.NAME, 'lbl_80378D60'], 'provider': str(SELF.PROVIDER)}})

  def setUp_provider(SELF):
    export_aliases(SELF.INPUT, SELF.PROVIDER, [dict(name=SELF.NAME, section='.sdata2', offset=0, bytes='4330000080000000', retain=True)])

  def mutate_section(SELF, PATH, NAME, OFFSET):
    ELF = Elf(str(PATH))
    SI, = ELF.sec_index(NAME)
    RAW = bytearray(ELF.D)
    RAW[ELF.secs[SI]['off'] + OFFSET] ^= 1
    PATH.write_bytes(RAW)

  def reject(SELF):
    ORIGINAL = SELF.INPUT.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaises(ValueError):
      import_bias(SELF.INPUT, SELF.OUTPUT, SELF.NAME, SELF.PROVIDER)
    SELF.assertEqual(SELF.INPUT.read_bytes(), ORIGINAL)
    SELF.assertEqual(SELF.OUTPUT.read_bytes(), b'preserve output')


if __name__ == '__main__':
  unittest.main()
