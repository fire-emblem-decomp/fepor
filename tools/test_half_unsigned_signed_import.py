from pathlib import Path
import sys
import unittest

REPO = next(PARENT for PARENT in Path(__file__).resolve().parents if (PARENT / 'tools/mwcc_aliases.py').is_file())
sys.path[:0] = [str(REPO / 'tools'), str(REPO / 'tools/libsync')]
import mwcc_aliases as ALIASES


import json
import shlex
import struct
import subprocess
import tempfile
import warnings
from elfdol import Elf
from test_mwcc_aliases import fixture
from test_mwcc_bias_import import pair_fixture
from codeonly import CFLAGS

HALF = bytes.fromhex('3f000000')
UNSIGNED = bytes.fromhex('4330000000000000')
SIGNED = bytes.fromhex('4330000080000000')
CONSUMER_POOL = HALF + bytes(4) + UNSIGNED + SIGNED
PROVIDER_POOL = SIGNED + HALF + bytes(4) + UNSIGNED
STOCK_PROVIDER_SOURCE = '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_SIGNED(s32 VALUE) { return VALUE; }
f32 SEED_HALF(void) { return 0.5f; }
f32 SEED_UNSIGNED(u32 VALUE) { return VALUE; }
'''
STOCK_CONSUMER_SOURCE = '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_HALF_CONSUMER(void) { return 0.5f; }
f32 SEED_UNSIGNED_CONSUMER(u32 VALUE) { return VALUE; }
f32 SEED_SIGNED_CONSUMER(s32 VALUE) { return VALUE; }
#pragma force_active on
void STORE_TRIPLE(f32 *, f32, f32, f32);
void USE_BIAS(f32 *OUT, u32 U, s32 S) { STORE_TRIPLE(OUT, 0.5f, (f32)U, (f32)S); }
'''


class HalfUnsignedSignedImportTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_half_unsigned_signed_')))
    SELF.INPUT = SELF.ROOT / 'consumer.o'
    SELF.RAW_PROVIDER = SELF.ROOT / 'provider.raw.o'
    SELF.PROVIDER = SELF.ROOT / 'provider.o'
    SELF.OUTPUT = SELF.ROOT / 'output.o'
    SELF.HALF = 'POOL_HALF_803771E8'
    SELF.UNSIGNED = 'POOL_UNSIGNED_803771F0'
    SELF.SIGNED = 'lbl_803771E0'
    fixture(SELF.INPUT)
    E, H, ST, CI, STR = ALIASES.read_object(SELF.INPUT)
    SI, = E.sec_index('.sdata2')
    TI, = E.sec_index('.text')
    RI, = [I for I, SECTION in enumerate(E.secs) if SECTION['type'] == 4]
    SYMBOLS = bytearray(E.sec_bytes(ST))
    STRINGS = bytearray(E.sec_bytes(STR))
    COMMENT = bytearray(E.sec_bytes(CI))
    SYMBOLS[3 * 16:4 * 16] = bytes(16)
    for INDEX, OFFSET, SIZE in [(4, 0, 4), (5, 8, 8), (6, 16, 8)]:
      struct.pack_into('>IIIBBH', SYMBOLS, INDEX * 16, len(STRINGS), OFFSET, SIZE, 1, 0, SI)
      STRINGS.extend(('@' + str(INDEX)).encode() + bytes(1))
      struct.pack_into('>II', COMMENT, 44 + INDEX * 8, SIZE, 0)
    struct.pack_into('>I', SYMBOLS, 7 * 16 + 8, 12)
    struct.pack_into('>II', COMMENT, 44 + 7 * 8, 4, 0)
    ALIASES.write_sections(SELF.INPUT, E, H, {ST: SYMBOLS, STR: STRINGS, CI: COMMENT,
      SI: CONSUMER_POOL, TI: bytes.fromhex('c0200000c8400000c8600000'),
      RI: b''.join(struct.pack('>IIi', POSITION * 4, (INDEX << 8) | 109, 0)
        for POSITION, INDEX in enumerate([4, 5, 6]))}, SELF.INPUT)
    fixture(SELF.RAW_PROVIDER)
    E, H, ST, CI, STR = ALIASES.read_object(SELF.RAW_PROVIDER)
    SI, = E.sec_index('.sdata2')
    SYMBOLS = bytearray(E.sec_bytes(ST))
    SYMBOLS[3 * 16:4 * 16] = bytes(16)
    COMMENT = bytearray(E.sec_bytes(CI))
    for INDEX, OFFSET, SIZE in [(4, 8, 4), (5, 0, 8), (6, 16, 8)]:
      struct.pack_into('>II', SYMBOLS, INDEX * 16 + 4, OFFSET, SIZE)
      struct.pack_into('>II', COMMENT, 44 + INDEX * 8, SIZE, 0)
    ALIASES.write_sections(SELF.RAW_PROVIDER, E, H,
      {ST: SYMBOLS, CI: COMMENT, SI: PROVIDER_POOL}, SELF.RAW_PROVIDER)
    SELF.MANIFEST = [
      dict(name=SELF.HALF, section='.sdata2', offset=8, bytes=HALF.hex(), retain=True),
      dict(name=SELF.UNSIGNED, section='.sdata2', offset=16, bytes=UNSIGNED.hex(), retain=True),
      dict(name=SELF.SIGNED, section='.sdata2', offset=0, bytes=SIGNED.hex(), retain=True)]
    ALIASES.export_aliases(SELF.RAW_PROVIDER, SELF.PROVIDER, SELF.MANIFEST)
    SELF.ORIGINAL_INPUT = SELF.INPUT.read_bytes()
    SELF.ORIGINAL_PROVIDER = SELF.PROVIDER.read_bytes()

  def invoke(SELF):
    SELF.assertTrue(callable(getattr(ALIASES, 'import_half_unsigned_signed', None)), 'half/unsigned/signed profile is missing')
    ALIASES.import_half_unsigned_signed(SELF.INPUT, SELF.OUTPUT,
      SELF.HALF, SELF.UNSIGNED, SELF.SIGNED, SELF.PROVIDER)

  def rewrite(SELF, PATH, CHANGE):
    E, H, ST, CI, STR = ALIASES.read_object(PATH)
    ALIASES.write_sections(PATH, E, H, CHANGE(E, H, ST, CI), PATH)

  def reject(SELF):
    BEFORE_INPUT = SELF.INPUT.read_bytes()
    BEFORE_PROVIDER = SELF.PROVIDER.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaises(ValueError):
      SELF.invoke()
    SELF.assertEqual(SELF.OUTPUT.read_bytes(), b'preserve output')
    SELF.assertEqual(SELF.INPUT.read_bytes(), BEFORE_INPUT)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), BEFORE_PROVIDER)

  def symbol(SELF, PATH, INDEX, FIELD, VALUE):
    def CHANGE(E, H, ST, CI):
      DATA = bytearray(E.sec_bytes(ST))
      if FIELD == 'info':
        DATA[INDEX * 16 + 12] = VALUE
      elif FIELD == 'section':
        struct.pack_into('>H', DATA, INDEX * 16 + 14, VALUE)
      else:
        struct.pack_into('>I', DATA, INDEX * 16 + {'name': 0, 'value': 4, 'size': 8}[FIELD], VALUE)
      return {ST: DATA}
    SELF.rewrite(PATH, CHANGE)

  def record(SELF, PATH, INDEX, ALIGN, FLAGS):
    def CHANGE(E, H, ST, CI):
      DATA = bytearray(E.sec_bytes(CI))
      struct.pack_into('>II', DATA, 44 + INDEX * 8, ALIGN, FLAGS)
      return {CI: DATA}
    SELF.rewrite(PATH, CHANGE)

  def test_provider_fixture_passes_unchanged_complete_pool_guards(SELF):
    E, H, ST, CI, STR = ALIASES.read_object(SELF.PROVIDER)
    SI, = E.sec_index('.sdata2')
    SELF.assertEqual(E.sec_bytes(SI), PROVIDER_POOL)
    SELF.assertEqual(ALIASES.larger_provider_offsets(E, H, ST, CI, SI, [SELF.SIGNED], SIGNED), (0,))
    SELF.assertEqual(sorted((S['value'], S['size']) for S in E.syms
      if S['type'] == 1 and S['shndx'] == SI), [(0, 8), (8, 4), (16, 8)])

  def test_preserves_runtime_bytes_indices_relocations_metadata_and_provider(SELF):
    SELF.invoke()
    BEFORE, BH, BST, BCI, BSTR = ALIASES.read_object(SELF.INPUT)
    AFTER, AH, AST, ACI, ASTR = ALIASES.read_object(SELF.OUTPUT)
    EXPECTED = [dict(S) for S in BEFORE.syms]
    for INDEX, NAME in zip([4, 5, 6], [SELF.HALF, SELF.UNSIGNED, SELF.SIGNED]):
      EXPECTED[INDEX].update(name=NAME, bind=2)
    SELF.assertEqual(AFTER.syms, EXPECTED)
    SELF.assertEqual(AFTER.rels, BEFORE.rels)
    SELF.assertEqual((BH[BST][7], AH[AST][7]), (7, 4))
    for I, SECTION in enumerate(BEFORE.secs):
      SELF.assertEqual(AH[I][:4], BH[I][:4])
      SELF.assertEqual(AH[I][6:7] + AH[I][8:], BH[I][6:7] + BH[I][8:])
      if I != BST:
        SELF.assertEqual(AH[I][7], BH[I][7])
      if SECTION['name'] not in ('.symtab', '.strtab'):
        SELF.assertEqual(AFTER.sec_bytes(I), BEFORE.sec_bytes(I))
    RAW = bytearray(AFTER.sec_bytes(AST))
    ORIGINAL = BEFORE.sec_bytes(BST)
    for INDEX in [4, 5, 6]:
      RAW[INDEX * 16:INDEX * 16 + 4] = ORIGINAL[INDEX * 16:INDEX * 16 + 4]
      RAW[INDEX * 16 + 12] = ORIGINAL[INDEX * 16 + 12]
    SELF.assertEqual(RAW, ORIGINAL)
    SELF.assertEqual(SELF.INPUT.read_bytes(), SELF.ORIGINAL_INPUT)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), SELF.ORIGINAL_PROVIDER)

  def test_accepts_and_preserves_explicit_sda2_base_loads(SELF):
    def CHANGE(E, H, ST, CI):
      TI, = E.sec_index('.text')
      return {TI: bytes.fromhex('c0220000c8420000c8620000')}
    SELF.rewrite(SELF.INPUT, CHANGE)
    SELF.invoke()
    SELF.assertEqual(Elf(SELF.INPUT).sec_bytes(1), Elf(SELF.OUTPUT).sec_bytes(1))

  def test_consumer_bytes_and_natural_gap_are_exact(SELF):
    for OFFSET in [0, 3, 4, 7, 8, 15, 16, 23]:
      with SELF.subTest(offset=OFFSET):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E, H, ST, CI):
          SI, = E.sec_index('.sdata2')
          DATA = bytearray(E.sec_bytes(SI))
          DATA[OFFSET] ^= 1
          return {SI: DATA}
        SELF.rewrite(SELF.INPUT, CHANGE)
        SELF.reject()

  def test_consumer_objects_are_complete_anonymous_final_unforced_locals(SELF):
    for INDEX, FIELD, VALUE in [(4, 'info', 0x11), (5, 'info', 0x21), (6, 'info', 0x11),
        (4, 'size', 8), (5, 'value', 4), (6, 'value', 8), (6, 'size', 4), (2, 'info', 1)]:
      with SELF.subTest(index=INDEX, field=FIELD, value=VALUE):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        SELF.symbol(SELF.INPUT, INDEX, FIELD, VALUE)
        SELF.reject()
    for INDEX, ALIGN, FLAGS in [(4, 4, 0x80000), (5, 4, 0), (6, 8, 0x80000), (2, 4, 0)]:
      with SELF.subTest(index=INDEX, alignment=ALIGN, flags=FLAGS):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        SELF.record(SELF.INPUT, INDEX, ALIGN, FLAGS)
        SELF.reject()

  def test_consumer_order_flags_extra_storage_and_relocated_pool_reject(SELF):
    for CASE in ['order', 'extra', 'sda_flags', 'sda_alignment', 'text_flags', 'text_alignment', 'trailing', 'relocated_pool']:
      with SELF.subTest(case=CASE):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E, H, ST, CI):
          SI, = E.sec_index('.sdata2')
          TI, = E.sec_index('.text')
          if CASE == 'order':
            H[ST][7] = 6
          elif CASE == 'extra':
            H[CI][2] |= 2
          elif CASE == 'sda_flags':
            H[SI][2] = 6
          elif CASE == 'sda_alignment':
            H[SI][8] = 4
          elif CASE == 'text_flags':
            H[TI][2] = 2
          elif CASE == 'text_alignment':
            H[TI][8] = 8
          elif CASE == 'trailing':
            return {SI: E.sec_bytes(SI) + bytes(4)}
          else:
            RI, = [I for I, S in enumerate(E.secs) if S['type'] == 4]
            H[RI][7] = SI
          return {}
        SELF.rewrite(SELF.INPUT, CHANGE)
        SELF.reject()

  def test_selected_provider_aliases_require_unique_strong_constant_sections(SELF):
    for NAME in [SELF.HALF, SELF.UNSIGNED, SELF.SIGNED]:
      for SECTION in ['.text', None]:
        with SELF.subTest(name=NAME, section=SECTION):
          SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
          E = Elf(SELF.PROVIDER)
          INDEX, = [I for I, S in enumerate(E.syms) if S['name'] == NAME]
          SELF.symbol(SELF.PROVIDER, INDEX, 'section', E.sec_index(SECTION)[0] if SECTION else 0)
          SELF.reject()
      for FIELD, VALUE in [('info', 0x23), ('info', 0x11), ('size', 4)]:
        with SELF.subTest(name=NAME, field=FIELD, value=VALUE):
          SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
          INDEX, = [I for I, S in enumerate(Elf(SELF.PROVIDER).syms) if S['name'] == NAME]
          SELF.symbol(SELF.PROVIDER, INDEX, FIELD, VALUE)
          SELF.reject()

  def test_selected_provider_alias_names_cannot_be_missing_or_duplicated(SELF):
    for NAME in [SELF.HALF, SELF.UNSIGNED, SELF.SIGNED]:
      for DUPLICATE in [False, True]:
        with SELF.subTest(name=NAME, duplicate=DUPLICATE):
          SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
          def CHANGE(E, H, ST, CI):
            INDEX, = [I for I, SYMBOL in enumerate(E.syms) if SYMBOL['name'] == NAME]
            SYMBOLS = bytearray(E.sec_bytes(ST))
            COMMENT = bytearray(E.sec_bytes(CI))
            if DUPLICATE:
              SYMBOLS.extend(SYMBOLS[INDEX * 16:(INDEX + 1) * 16])
              COMMENT.extend(COMMENT[44 + INDEX * 8:52 + INDEX * 8])
            else:
              struct.pack_into('>I', SYMBOLS, INDEX * 16, 0)
            return {ST: SYMBOLS, CI: COMMENT}
          SELF.rewrite(SELF.PROVIDER, CHANGE)
          SELF.reject()

  def test_consumer_constants_must_keep_anonymous_names(SELF):
    for INDEX in [4, 5, 6]:
      with SELF.subTest(index=INDEX):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        E, H, ST, CI, STR = ALIASES.read_object(SELF.INPUT)
        NAME_OFFSET = struct.unpack_from('>I', E.sec_bytes(ST), 7 * 16)[0]
        SELF.symbol(SELF.INPUT, INDEX, 'name', NAME_OFFSET)
        SELF.reject()

  def test_provider_objects_alignment_retention_bytes_and_gaps_reject(SELF):
    for INDEX, FIELD, VALUE in [(4, 'size', 8), (5, 'size', 4), (6, 'size', 4),
        (4, 'value', 4), (6, 'value', 8), (4, 'info', 0x21)]:
      with SELF.subTest(index=INDEX, field=FIELD, value=VALUE):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        SELF.symbol(SELF.PROVIDER, INDEX, FIELD, VALUE)
        SELF.reject()
    for INDEX, ALIGN, FLAGS in [(4, 4, 0), (5, 8, 0), (6, 8, 0),
        (4, 8, 0x80000), (9, 8, 0), (10, 4, 0), (11, 8, 0x80000)]:
      with SELF.subTest(index=INDEX, alignment=ALIGN, flags=FLAGS):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        SELF.record(SELF.PROVIDER, INDEX, ALIGN, FLAGS)
        SELF.reject()
    for OFFSET in [0, 7, 8, 11, 12, 15, 16, 23]:
      with SELF.subTest(offset=OFFSET):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        def CHANGE(E, H, ST, CI):
          SI, = E.sec_index('.sdata2')
          DATA = bytearray(E.sec_bytes(SI))
          DATA[OFFSET] ^= 1
          return {SI: DATA}
        SELF.rewrite(SELF.PROVIDER, CHANGE)
        SELF.reject()

  def test_larger_provider_checks_retention_of_unselected_complete_objects(SELF):
    for RETAIN in [False, True]:
      with SELF.subTest(retained=RETAIN):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        def CHANGE(E, H, ST, CI):
          SI, = E.sec_index('.sdata2')
          STR, = [E.secs[ST]['link']]
          STRINGS = bytearray(E.sec_bytes(STR))
          SYMBOLS = bytearray(E.sec_bytes(ST))
          struct.pack_into('>IIIBBH', SYMBOLS, 3 * 16, len(STRINGS), 24, 4, 1, 0, SI)
          STRINGS.extend(b'OTHER\0')
          COMMENT = bytearray(E.sec_bytes(CI))
          struct.pack_into('>II', COMMENT, 44 + 3 * 8, 4, 0x80000 if RETAIN else 0)
          return {ST: SYMBOLS, STR: STRINGS, CI: COMMENT, SI: E.sec_bytes(SI) + bytes(4)}
        SELF.rewrite(SELF.PROVIDER, CHANGE)
        if RETAIN:
          SELF.invoke()
        else:
          SELF.reject()

  def test_references_are_typed_direct_zero_addend_loads_and_every_object_is_used(SELF):
    for SLOT, OFFSET, INDEX, KIND, ADDEND, WORD in [
        (0, 0, 4, 109, 0, 0xC8200000), (1, 4, 5, 109, 0, 0xC0400000),
        (2, 8, 6, 109, 0, 0xC0600000), (0, 0, 4, 4, 0, 0xC0200000),
        (0, 0, 4, 109, 4, 0xC0200000), (0, 0, 2, 109, 0, 0xC0200000),
        (0, 0, 4, 109, 0, 0xC0210000), (0, 0, 4, 109, 0, 0xC0200004),
        (0, 12, 4, 109, 0, 0xC0200000), (0, 2, 4, 109, 0, 0xC0200000)]:
      with SELF.subTest(slot=SLOT, offset=OFFSET, index=INDEX, kind=KIND, addend=ADDEND, word=WORD):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E, H, ST, CI):
          TI, = E.sec_index('.text')
          RI, = [I for I, S in enumerate(E.secs) if S['type'] == 4]
          CODE = bytearray(E.sec_bytes(TI))
          struct.pack_into('>I', CODE, SLOT * 4, WORD)
          RELS = bytearray(E.sec_bytes(RI))
          struct.pack_into('>IIi', RELS, SLOT * 12, OFFSET, (INDEX << 8) | KIND, ADDEND)
          return {TI: CODE, RI: RELS}
        SELF.rewrite(SELF.INPUT, CHANGE)
        SELF.reject()
    for SLOT in range(3):
      with SELF.subTest(missing_object=SLOT):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E, H, ST, CI):
          RI, = [I for I, S in enumerate(E.secs) if S['type'] == 4]
          DATA = E.sec_bytes(RI)
          return {RI: DATA[:SLOT * 12] + DATA[(SLOT + 1) * 12:]}
        SELF.rewrite(SELF.INPUT, CHANGE)
        SELF.reject()

  def test_consumer_cannot_already_contain_selected_names(SELF):
    for NAME in [SELF.HALF, SELF.UNSIGNED, SELF.SIGNED]:
      with SELF.subTest(name=NAME):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E, H, ST, CI):
          STR = E.secs[ST]['link']
          STRINGS = bytearray(E.sec_bytes(STR))
          SYMBOLS = bytearray(E.sec_bytes(ST))
          struct.pack_into('>I', SYMBOLS, 8 * 16, len(STRINGS))
          STRINGS.extend(NAME.encode() + bytes(1))
          return {ST: SYMBOLS, STR: STRINGS}
        SELF.rewrite(SELF.INPUT, CHANGE)
        SELF.reject()

  def test_old_bias_pair_still_rejects_noncontiguous_reversed_unsigned_signed(SELF):
    PAIR = SELF.ROOT / 'reversed_pair.o'
    pair_fixture(PAIR)
    def CHANGE(E, H, ST, CI):
      SI, = E.sec_index('.sdata2')
      return {SI: UNSIGNED + SIGNED}
    SELF.rewrite(PAIR, CHANGE)
    PROVIDER = SELF.ROOT / 'provider.with_legacy_unsigned_alias.o'
    NAME = 'lbl_803771F0'
    ALIASES.export_aliases(SELF.RAW_PROVIDER, PROVIDER, SELF.MANIFEST + [
      dict(name=NAME, section='.sdata2', offset=16, bytes=UNSIGNED.hex(), retain=True)])
    BEFORE = PAIR.read_bytes(), PROVIDER.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaisesRegex(ValueError, 'contiguous'):
      ALIASES.import_biases(PAIR, SELF.OUTPUT, [NAME, SELF.SIGNED], PROVIDER)
    SELF.assertEqual((PAIR.read_bytes(), PROVIDER.read_bytes()), BEFORE)
    SELF.assertEqual(SELF.OUTPUT.read_bytes(), b'preserve output')

  def test_provider_cannot_be_overwritten_or_used_as_consumer(SELF):
    OUTPUT = SELF.OUTPUT
    SELF.OUTPUT = SELF.PROVIDER
    with SELF.assertRaises(ValueError):
      SELF.invoke()
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), SELF.ORIGINAL_PROVIDER)
    SELF.OUTPUT = OUTPUT
    SELF.INPUT = SELF.PROVIDER
    with SELF.assertRaises(ValueError):
      SELF.invoke()
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), SELF.ORIGINAL_PROVIDER)

  def test_manifest_routes_actual_in_place_import(SELF):
    SELF.assertTrue(callable(getattr(ALIASES, 'import_half_unsigned_signed', None)), 'half/unsigned/signed profile is missing')
    MANIFEST = SELF.ROOT / 'import.json'
    MANIFEST.write_text(json.dumps(dict(half_unsigned_signed_import=dict(half=SELF.HALF,
      unsigned=SELF.UNSIGNED, signed=SELF.SIGNED, provider=str(SELF.PROVIDER)))))
    SELF.assertEqual(ALIASES.bias_provider(json.loads(MANIFEST.read_text())), SELF.PROVIDER)
    RESULT = subprocess.run([sys.executable, str(REPO / 'tools/mwcc_aliases.py'),
      str(SELF.INPUT), str(MANIFEST)], capture_output=True, text=True)
    SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
    SELF.assertEqual([S['name'] for S in Elf(SELF.INPUT).syms[4:7]], [SELF.HALF, SELF.UNSIGNED, SELF.SIGNED])
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), SELF.ORIGINAL_PROVIDER)

  def test_malformed_manifest_rejects(SELF):
    VALID = dict(half=SELF.HALF, unsigned=SELF.UNSIGNED, signed=SELF.SIGNED, provider=str(SELF.PROVIDER))
    for CHANGE in [dict(half=SELF.UNSIGNED), dict(unsigned=SELF.SIGNED), dict(signed=SELF.HALF),
        dict(half='POOL_HALF_123'), dict(unsigned=3), dict(signed='lbl_abcdef12'),
        dict(provider=''), dict(provider=3), dict(extra=True)]:
      with SELF.subTest(change=CHANGE):
        with SELF.assertRaises(ValueError):
          ALIASES.bias_provider(dict(half_unsigned_signed_import=dict(VALID, **CHANGE)))
    for FIELD in VALID:
      with SELF.subTest(missing=FIELD):
        INCOMPLETE = dict(VALID)
        del INCOMPLETE[FIELD]
        with SELF.assertRaises(ValueError):
          ALIASES.bias_provider(dict(half_unsigned_signed_import=INCOMPLETE))
    with SELF.assertRaises(ValueError):
      ALIASES.bias_provider(dict(half_unsigned_signed_import=VALID, bias_import={}))


@unittest.skipUnless(all((REPO / NAME).is_file() for NAME in ['build/tools/wibo',
  'build/compilers/GC/2.7/mwcceppc.exe', 'build/compilers/GC/2.7/mwldeppc.exe']), 'stock compiler unavailable')
class StockHalfUnsignedSignedTests(unittest.TestCase):
  def setUp(SELF):
    SELF.assertTrue(callable(getattr(ALIASES, 'import_half_unsigned_signed', None)), 'half/unsigned/signed profile is missing')
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_stock_half_unsigned_signed_')))
    SELF.HALF = 'POOL_HALF_803771E8'
    SELF.UNSIGNED = 'POOL_UNSIGNED_803771F0'
    SELF.SIGNED = 'lbl_803771E0'
    SELF.PROVIDER = SELF.compile('provider', STOCK_PROVIDER_SOURCE)
    SELF.INPUT = SELF.compile('consumer', STOCK_CONSUMER_SOURCE)
    SELF.assertEqual(Elf(SELF.PROVIDER).sec_bytes(Elf(SELF.PROVIDER).sec_index('.sdata2')[0]), PROVIDER_POOL)
    SELF.assertEqual(Elf(SELF.INPUT).sec_bytes(Elf(SELF.INPUT).sec_index('.sdata2')[0]), CONSUMER_POOL)
    SELF.ALIASED = SELF.ROOT / 'provider.aliased.o'
    ALIASES.export_aliases(SELF.PROVIDER, SELF.ALIASED, [
      dict(name=SELF.HALF, section='.sdata2', offset=8, bytes=HALF.hex(), retain=True),
      dict(name=SELF.UNSIGNED, section='.sdata2', offset=16, bytes=UNSIGNED.hex(), retain=True),
      dict(name=SELF.SIGNED, section='.sdata2', offset=0, bytes=SIGNED.hex(), retain=True)])
    SELF.IMPORTED = SELF.ROOT / 'consumer.imported.o'
    ALIASES.import_half_unsigned_signed(SELF.INPUT, SELF.IMPORTED,
      SELF.HALF, SELF.UNSIGNED, SELF.SIGNED, SELF.ALIASED)
    SELF.LCF = SELF.ROOT / 'fixture.lcf'
    SELF.LCF.write_text('''MEMORY { code : origin = 0x80003100
  constants : origin = 0x803771E0 }
SECTIONS {
  _SDA2_BASE_ = 0x8037EE60;
  STORE_TRIPLE = 0x80008000;
  GROUP: { .sdata2 ALIGN(8):{} } > constants
  GROUP: { .text ALIGN(4):{} } > code
}
FORCEACTIVE { USE_BIAS }
''')

  def compile(SELF, NAME, SOURCE):
    PATH = SELF.ROOT / (NAME + '.c')
    OBJECT = PATH.with_suffix('.o')
    PATH.write_text(SOURCE)
    RESULT = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe',
      *shlex.split(CFLAGS), '-c', str(PATH), '-o', str(OBJECT)], cwd=REPO, capture_output=True, text=True)
    SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
    return OBJECT

  def check_order(SELF, REVERSE):
    OUTPUT = SELF.ROOT / 'linked.elf'
    INPUTS = [SELF.ALIASED, SELF.IMPORTED]
    if REVERSE:
      INPUTS.reverse()
    RESULT = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwldeppc.exe',
      '-fp', 'hardware', '-nodefaults', '-main', 'USE_BIAS', '-lcf', str(SELF.LCF),
      '-o', str(OUTPUT)] + [str(PATH) for PATH in INPUTS], cwd=REPO, capture_output=True, text=True)
    SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
    FINAL = Elf(OUTPUT)
    SI, = FINAL.sec_index('.sdata2')
    TI, = FINAL.sec_index('.text')
    SHOFF = struct.unpack_from('>I', FINAL.D, 32)[0]
    SELF.assertEqual(struct.unpack_from('>I', FINAL.D, SHOFF + SI * 40 + 12)[0], 0x803771E0)
    SELF.assertEqual(struct.unpack_from('>I', FINAL.D, SHOFF + TI * 40 + 12)[0], 0x80003100)
    SELF.assertEqual(FINAL.sec_bytes(SI), PROVIDER_POOL)
    SELF.assertEqual([F['name'] for F in FINAL.funcs(TI)], ['USE_BIAS'])
    SELF.assertEqual(sorted((S['value'], S['size']) for S in FINAL.syms
      if S['type'] == 1 and S['shndx'] == SI), [(0x803771E0, 8), (0x803771E8, 4), (0x803771F0, 8)])
    ALLOC = {SECTION['name']: SECTION['size'] for I, SECTION in enumerate(FINAL.secs)
      if SECTION['size'] and struct.unpack_from('>I', FINAL.D, SHOFF + I * 40 + 8)[0] & 2}
    SELF.assertEqual(ALLOC, {'.sdata2': 24, '.text': FINAL.secs[TI]['size']})
    ORIGINAL = Elf(SELF.INPUT)
    OT, = ORIGINAL.sec_index('.text')
    FUNCTION, = [F for F in ORIGINAL.funcs(OT) if F['name'] == 'USE_BIAS']
    CODE = bytearray(ORIGINAL.sec_bytes(OT)[FUNCTION['value']:FUNCTION['value'] + FUNCTION['size']])
    LOADS = []
    TARGET_OFFSETS = {0: 8, 8: 16, 16: 0}
    for OFFSET, KIND, INDEX, ADDEND in ORIGINAL.rels[OT]:
      if not FUNCTION['value'] <= OFFSET < FUNCTION['value'] + FUNCTION['size']:
        continue
      SELF.assertEqual(ADDEND, 0)
      SYMBOL = ORIGINAL.syms[INDEX]
      POSITION = OFFSET - FUNCTION['value']
      WORD, = struct.unpack_from('>I', CODE, POSITION)
      if KIND == 10:
        SELF.assertEqual(SYMBOL['name'], 'STORE_TRIPLE')
        WORD = (WORD & ~0x03FFFFFC) | ((0x80008000 - 0x80003100 - POSITION) & 0x03FFFFFC)
      else:
        SELF.assertEqual(KIND, 109)
        SELF.assertEqual(SYMBOL['shndx'], ORIGINAL.sec_index('.sdata2')[0])
        TARGET = 0x803771E0 + TARGET_OFFSETS[SYMBOL['value']]
        OPCODE = 48 if SYMBOL['size'] == 4 else 50
        SELF.assertEqual(WORD >> 26, OPCODE)
        WORD = (WORD & ~0x001FFFFF) | (2 << 16) | ((TARGET - 0x8037EE60) & 0xFFFF)
        LOADS.append((SYMBOL['value'], OPCODE))
      struct.pack_into('>I', CODE, POSITION, WORD)
    SELF.assertEqual(sorted(LOADS), [(0, 48), (8, 50), (16, 50)])
    SELF.assertEqual(FINAL.sec_bytes(TI), bytes(CODE))
    SELF.assertFalse(any(S['name'].startswith('SEED_') for S in FINAL.syms))

  def test_provider_first_keeps_exact_pool_and_resolved_runtime_code(SELF):
    SELF.check_order(False)

  def test_consumer_first_keeps_exact_pool_and_resolved_runtime_code(SELF):
    SELF.check_order(True)
