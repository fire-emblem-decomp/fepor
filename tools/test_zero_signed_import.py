from pathlib import Path
import json
import shlex
import struct
import subprocess
import sys
import tempfile
import unittest
import warnings

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path(__file__).resolve().parent / 'libsync')]
import mwcc_aliases as ALIASES
from elfdol import Elf
from test_mwcc_aliases import fixture
from test_mwcc_bias_import import pair_fixture
from codeonly import CFLAGS

REPO = Path(__file__).resolve().parent.parent


class ZeroSignedImportTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_zero_signed_')))
    SELF.INPUT = SELF.ROOT / 'consumer.o'
    SELF.PROVIDER = SELF.ROOT / 'provider.o'
    SELF.OUTPUT = SELF.ROOT / 'output.o'
    SELF.ZERO = 'POOL_ZERO_803771F4'
    SELF.BIAS = 'lbl_80377208'
    pair_fixture(SELF.INPUT)
    E, H, ST, CI, STR = ALIASES.read_object(SELF.INPUT)
    SI, = E.sec_index('.sdata2')
    TI, = E.sec_index('.text')
    SYMBOLS = bytearray(E.sec_bytes(ST))
    struct.pack_into('>I', SYMBOLS, 5 * 16 + 8, 4)
    COMMENT = bytearray(E.sec_bytes(CI))
    struct.pack_into('>II', COMMENT, 44 + 5 * 8, 4, 0)
    ALIASES.write_sections(SELF.INPUT, E, H, {ST: SYMBOLS, CI: COMMENT,
      SI: bytes(8) + bytes.fromhex('4330000080000000'), TI: bytes.fromhex('c0200000c8400000')}, SELF.INPUT)
    fixture(SELF.PROVIDER)
    E, H, ST, CI, STR = ALIASES.read_object(SELF.PROVIDER)
    SI, = E.sec_index('.sdata2')
    TI, = E.sec_index('.text')
    RI, = [I for I, S in enumerate(E.secs) if S['type'] == 4]
    SYMBOLS = bytearray(E.sec_bytes(ST))
    struct.pack_into('>IIBBH', SYMBOLS, 4 * 16 + 4, 0, 0, 0, 0, 0)
    COMMENT = bytearray(E.sec_bytes(CI))
    struct.pack_into('>II', COMMENT, 44 + 7 * 8, 4, 0x00080000)
    COMMENT[44 + 6 * 8 + 5] = 8
    ALIASES.write_sections(SELF.PROVIDER, E, H, {ST: SYMBOLS, CI: COMMENT,
      SI: bytes(8) + E.sec_bytes(SI)[8:], TI: bytes.fromhex('c02000004e800020'),
      RI: struct.pack('>IIi', 0, (3 << 8) | 109, 0)}, SELF.PROVIDER)
    ALIASES.export_aliases(SELF.PROVIDER, SELF.PROVIDER, [
      dict(name=SELF.ZERO, section='.sdata2', offset=0, bytes='00000000', retain=True),
      dict(name=SELF.BIAS, section='.sdata2', offset=8, bytes='4330000080000000', retain=True)])
    SELF.ORIGINAL_INPUT = SELF.INPUT.read_bytes()
    SELF.ORIGINAL_PROVIDER = SELF.PROVIDER.read_bytes()

  def invoke(SELF):
    SELF.assertTrue(callable(getattr(ALIASES, 'import_zero_signed', None)), 'zero/signed import profile is missing')
    ALIASES.import_zero_signed(SELF.INPUT, SELF.OUTPUT, SELF.ZERO, SELF.BIAS, SELF.PROVIDER)

  def reject(SELF):
    BEFORE_INPUT = SELF.INPUT.read_bytes()
    BEFORE_PROVIDER = SELF.PROVIDER.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaises(ValueError):
      SELF.invoke()
    SELF.assertEqual(SELF.OUTPUT.read_bytes(), b'preserve output')
    SELF.assertEqual(SELF.INPUT.read_bytes(), BEFORE_INPUT)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), BEFORE_PROVIDER)

  def rewrite(SELF, PATH, CHANGE):
    E, H, ST, CI, STR = ALIASES.read_object(PATH)
    CONTENTS = CHANGE(E, H, ST, CI)
    ALIASES.write_sections(PATH, E, H, CONTENTS, PATH)

  def symbol(SELF, PATH, INDEX, FIELD, VALUE):
    def CHANGE(E, H, ST, CI):
      DATA = bytearray(E.sec_bytes(ST))
      if FIELD == 'info':
        DATA[16 * INDEX + 12] = VALUE
      else:
        struct.pack_into('>I', DATA, 16 * INDEX + {'value': 4, 'size': 8}[FIELD], VALUE)
      return {ST: DATA}
    SELF.rewrite(PATH, CHANGE)

  def record(SELF, PATH, INDEX, ALIGN, FLAGS):
    def CHANGE(E, H, ST, CI):
      DATA = bytearray(E.sec_bytes(CI))
      struct.pack_into('>II', DATA, 44 + INDEX * 8, ALIGN, FLAGS)
      return {CI: DATA}
    SELF.rewrite(PATH, CHANGE)

  def test_signed_alias_must_belong_to_the_provider_constant_section(SELF):
    for SECTION in ['.text', None]:
      with SELF.subTest(section=SECTION):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        def CHANGE(E, H, ST, CI):
          INDEX, = [I for I, SYMBOL in enumerate(E.syms) if SYMBOL['name'] == SELF.BIAS]
          TARGET = E.sec_index(SECTION)[0] if SECTION else 0
          DATA = bytearray(E.sec_bytes(ST))
          struct.pack_into('>H', DATA, INDEX * 16 + 14, TARGET)
          return {ST: DATA}
        SELF.rewrite(SELF.PROVIDER, CHANGE)
        SELF.reject()

  def test_import_preserves_indices_relocations_data_and_provider(SELF):
    SELF.invoke()
    BEFORE = Elf(str(SELF.INPUT))
    AFTER = Elf(str(SELF.OUTPUT))
    SELF.assertEqual(SELF.INPUT.read_bytes(), SELF.ORIGINAL_INPUT)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), SELF.ORIGINAL_PROVIDER)
    EXPECTED = [dict(S) for S in BEFORE.syms]
    EXPECTED[5].update(name=SELF.ZERO, bind=2)
    EXPECTED[6].update(name=SELF.BIAS, bind=2)
    SELF.assertEqual(AFTER.syms, EXPECTED)
    SELF.assertEqual(AFTER.rels, BEFORE.rels)
    ST, = [I for I, S in enumerate(BEFORE.secs) if S['type'] == 2]
    SELF.assertEqual((BEFORE.secs[ST]['info'], AFTER.secs[ST]['info']), (7, 5))
    for I, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.symtab', '.strtab'):
        SELF.assertEqual(AFTER.sec_bytes(I), BEFORE.sec_bytes(I))

  def test_wrong_zero_bias_or_alignment_fill_rejects_atomically(SELF):
    for OFFSET in [0, 4, 8, 15]:
      with SELF.subTest(offset=OFFSET):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E, H, ST, CI):
          SI, = E.sec_index('.sdata2')
          CONTENT = bytearray(E.sec_bytes(SI))
          CONTENT[OFFSET] ^= 1
          return {SI: CONTENT}
        SELF.rewrite(SELF.INPUT, CHANGE)
        SELF.reject()

  def test_consumer_objects_must_be_anonymous_local_complete_and_final(SELF):
    for INDEX, FIELD, VALUE in [(5, 'info', 0x11), (5, 'size', 8), (5, 'value', 4),
        (6, 'size', 4), (6, 'value', 4), (7, 'info', 2)]:
      with SELF.subTest(index=INDEX, field=FIELD, value=VALUE):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        SELF.symbol(SELF.INPUT, INDEX, FIELD, VALUE)
        SELF.reject()

  def test_consumer_object_and_section_metadata_are_exact(SELF):
    for INDEX, ALIGN, FLAGS in [(5, 8, 0), (5, 4, 0x80000), (6, 4, 0),
        (6, 8, 0x80000), (2, 4, 0), (2, 8, 0x80000)]:
      with SELF.subTest(index=INDEX, alignment=ALIGN, flags=FLAGS):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        SELF.record(SELF.INPUT, INDEX, ALIGN, FLAGS)
        SELF.reject()

  def test_provider_selected_zero_requires_retained_local_object_and_strong_section_alias(SELF):
    for INDEX, FIELD, VALUE in [(3, 'info', 0x11), (3, 'size', 8), (9, 'info', 0x11),
        (9, 'info', 0x23), (9, 'size', 4), (9, 'value', 4)]:
      with SELF.subTest(index=INDEX, field=FIELD, value=VALUE):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        SELF.symbol(SELF.PROVIDER, INDEX, FIELD, VALUE)
        SELF.reject()
    for INDEX, ALIGN, FLAGS in [(3, 4, 0), (3, 8, 0x80000), (9, 8, 0), (9, 4, 0x80000)]:
      with SELF.subTest(index=INDEX, alignment=ALIGN, flags=FLAGS):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        SELF.record(SELF.PROVIDER, INDEX, ALIGN, FLAGS)
        SELF.reject()

  def test_selected_bias_and_dead_provider_prefix_keep_existing_guards(SELF):
    for INDEX in [5, 6]:
      with SELF.subTest(unretained_object=INDEX):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        SELF.record(SELF.PROVIDER, INDEX, 8, 0)
        SELF.reject()

  def test_references_require_zero_addend_direct_typed_small_data_loads(SELF):
    for POSITION, WORD, KIND, INDEX, ADDEND in [(0, 0xC8200000, 109, 5, 0),
        (4, 0xC0400000, 109, 6, 0), (0, 0xC0200000, 4, 5, 0),
        (0, 0xC0200000, 109, 2, 0), (0, 0xC0200000, 109, 5, 4),
        (0, 0xC0210000, 109, 5, 0)]:
      with SELF.subTest(position=POSITION, word=WORD, kind=KIND, index=INDEX, addend=ADDEND):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E, H, ST, CI):
          TI, = E.sec_index('.text')
          RI, = [I for I, S in enumerate(E.secs) if S['type'] == 4]
          TEXT = bytearray(E.sec_bytes(TI))
          struct.pack_into('>I', TEXT, POSITION, WORD)
          RELOCS = bytearray(E.sec_bytes(RI))
          struct.pack_into('>IIi', RELOCS, POSITION // 4 * 12, POSITION, (INDEX << 8) | KIND, ADDEND)
          return {TI: TEXT, RI: RELOCS}
        SELF.rewrite(SELF.INPUT, CHANGE)
        SELF.reject()

  def test_legacy_bias_import_still_rejects_the_mixed_pool(SELF):
    with SELF.assertRaises(ValueError):
      ALIASES.import_bias(SELF.INPUT, SELF.OUTPUT, SELF.BIAS, SELF.PROVIDER)

  def test_manifest_routes_real_in_place_import(SELF):
    MANIFEST = SELF.ROOT / 'import.json'
    MANIFEST.write_text(json.dumps(dict(zero_signed_import=dict(zero=SELF.ZERO,
      bias=SELF.BIAS, provider=str(SELF.PROVIDER)))))
    SELF.assertEqual(ALIASES.bias_provider(json.loads(MANIFEST.read_text())), SELF.PROVIDER)
    RESULT = subprocess.run([sys.executable, str(REPO / 'tools/mwcc_aliases.py'),
      str(SELF.INPUT), str(MANIFEST)], capture_output=True, text=True)
    SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
    SELF.assertEqual([S['name'] for S in Elf(str(SELF.INPUT)).syms[5:7]], [SELF.ZERO, SELF.BIAS])
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), SELF.ORIGINAL_PROVIDER)

  def test_malformed_manifest_rejects(SELF):
    VALID = dict(zero=SELF.ZERO, bias=SELF.BIAS, provider=str(SELF.PROVIDER))
    for CHANGE in [dict(zero=SELF.BIAS), dict(bias=SELF.ZERO), dict(provider=3),
        dict(extra=True), dict(provider='')]:
      with SELF.subTest(change=CHANGE):
        with SELF.assertRaises(ValueError):
          ALIASES.bias_provider(dict(zero_signed_import=dict(VALID, **CHANGE)))

  def test_bad_consumer_extent_symbol_order_and_extra_runtime_storage_reject(SELF):
    for CASE in ['extent', 'order', 'extra', 'flags']:
      with SELF.subTest(case=CASE):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E, H, ST, CI):
          SI, = E.sec_index('.sdata2')
          if CASE == 'extent':
            return {SI: E.sec_bytes(SI) + bytes(4)}
          if CASE == 'order':
            H[ST][7] = 6
          elif CASE == 'extra':
            H[CI][2] |= 2
          else:
            H[SI][2] = 6
          return {}
        SELF.rewrite(SELF.INPUT, CHANGE)
        SELF.reject()

  def test_output_cannot_replace_provider(SELF):
    SELF.OUTPUT = SELF.PROVIDER
    ORIGINAL = SELF.PROVIDER.read_bytes()
    with SELF.assertRaises(ValueError):
      SELF.invoke()
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), ORIGINAL)


@unittest.skipUnless(all((REPO / NAME).is_file() for NAME in ['build/tools/wibo',
  'build/compilers/GC/2.7/mwcceppc.exe', 'build/compilers/GC/2.7/mwldeppc.exe']), 'stock compiler unavailable')
class StockZeroSignedTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_stock_zero_')))
    SELF.ZERO = 'POOL_ZERO_803771E4'
    SELF.BIAS = 'lbl_803771E8'
    SELF.POOL = bytes.fromhex('3fa000000000000043300000800000004330000000000000')
    SELF.PROVIDER = SELF.compile('provider', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_PREFIX(void) { return 1.25f; }
f32 SEED_ZERO(void) { return 0.0f; }
f32 SEED_SIGNED(s32 VALUE) { return VALUE; }
f32 SEED_UNSIGNED(u32 VALUE) { return VALUE; }
''')
    SELF.INPUT = SELF.compile('consumer', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_ZERO_CONSUMER(void) { return 0.0f; }
f32 SEED_SIGNED_CONSUMER(s32 VALUE) { return VALUE; }
#pragma force_active on
void STORE_PAIR(f32 *, f32, f32);
void USE_BIAS(f32 *OUT, s32 VALUE) { STORE_PAIR(OUT, (f32)VALUE, 0.0f); }
''')
    SELF.ALIASED = SELF.ROOT / 'provider.aliased.o'
    ALIASES.export_aliases(SELF.PROVIDER, SELF.ALIASED, [
      dict(name='PREFIX', section='.sdata2', offset=0, bytes='3fa00000', retain=True),
      dict(name=SELF.ZERO, section='.sdata2', offset=4, bytes='00000000', retain=True),
      dict(name=SELF.BIAS, section='.sdata2', offset=8, bytes='4330000080000000', retain=True),
      dict(name='UNSIGNED', section='.sdata2', offset=16, bytes='4330000000000000', retain=True)])
    SELF.IMPORTED = SELF.ROOT / 'consumer.imported.o'
    ALIASES.import_zero_signed(SELF.INPUT, SELF.IMPORTED, SELF.ZERO, SELF.BIAS, SELF.ALIASED)
    SELF.LCF = SELF.ROOT / 'fixture.lcf'
    SELF.LCF.write_text('''MEMORY { code : origin = 0x80003100
  constants : origin = 0x803771E0 }
SECTIONS {
  _SDA2_BASE_ = 0x8037EE60;
  STORE_PAIR = 0x80008000;
  GROUP: { .text ALIGN(4):{} } > code
  GROUP: { .sdata2 ALIGN(8):{} } > constants
}
FORCEACTIVE { USE_BIAS }
''')

  def compile(SELF, NAME, SOURCE):
    PATH = SELF.ROOT / (NAME + '.c')
    OBJECT = PATH.with_suffix('.o')
    PATH.write_text(SOURCE)
    RESULT = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe']
      + shlex.split(CFLAGS) + ['-c', str(PATH), '-o', str(OBJECT)], cwd=REPO, capture_output=True, text=True)
    SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
    return OBJECT

  def check_order(SELF, REVERSE):
    OUTPUT = SELF.ROOT / 'linked.elf'
    INPUTS = [SELF.ALIASED, SELF.IMPORTED]
    if REVERSE:
      INPUTS.reverse()
    RESULT = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwldeppc.exe',
      '-fp', 'hardware', '-nodefaults', '-main', 'USE_BIAS', '-lcf', str(SELF.LCF),
      '-o', str(OUTPUT)] + [str(P) for P in INPUTS], cwd=REPO, capture_output=True, text=True)
    SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
    FINAL = Elf(str(OUTPUT))
    SI, = FINAL.sec_index('.sdata2')
    TI, = FINAL.sec_index('.text')
    SELF.assertEqual(FINAL.sec_bytes(SI), SELF.POOL)
    SELF.assertEqual([F['name'] for F in FINAL.funcs(TI)], ['USE_BIAS'])
    ORIGINAL = Elf(str(SELF.INPUT))
    OT, = ORIGINAL.sec_index('.text')
    FUNCTION, = [F for F in ORIGINAL.funcs(OT) if F['name'] == 'USE_BIAS']
    CODE = bytearray(ORIGINAL.sec_bytes(OT)[FUNCTION['value']:FUNCTION['value'] + FUNCTION['size']])
    LOADS = []
    for OFFSET, KIND, INDEX, ADDEND in ORIGINAL.rels[OT]:
      if not FUNCTION['value'] <= OFFSET < FUNCTION['value'] + FUNCTION['size']:
        continue
      SELF.assertEqual(ADDEND, 0)
      SYMBOL = ORIGINAL.syms[INDEX]
      POSITION = OFFSET - FUNCTION['value']
      WORD, = struct.unpack_from('>I', CODE, POSITION)
      if KIND == 10:
        SELF.assertEqual(SYMBOL['name'], 'STORE_PAIR')
        WORD = (WORD & ~0x03FFFFFC) | ((0x80008000 - 0x80003100 - POSITION) & 0x03FFFFFC)
      else:
        SELF.assertEqual(KIND, 109)
        TARGET, OPCODE = (0x803771E4, 48) if SYMBOL['size'] == 4 else (0x803771E8, 50)
        SELF.assertEqual(WORD >> 26, OPCODE)
        WORD = (WORD & ~0x001FFFFF) | (2 << 16) | ((TARGET - 0x8037EE60) & 0xFFFF)
        LOADS.append(OPCODE)
      struct.pack_into('>I', CODE, POSITION, WORD)
    SELF.assertEqual(sorted(LOADS), [48, 50])
    SELF.assertEqual(FINAL.sec_bytes(TI), bytes(CODE))
    SELF.assertFalse(any(S['name'].startswith('SEED_') for S in FINAL.syms))

  def test_provider_first_keeps_four_aligned_zero_and_strips_both_consumer_objects(SELF):
    SELF.check_order(False)

  def test_consumer_first_keeps_four_aligned_zero_and_strips_both_consumer_objects(SELF):
    SELF.check_order(True)


if __name__ == '__main__':
  unittest.main()
