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
from codeonly import CFLAGS

REPO = Path(__file__).resolve().parent.parent


class OneZeroSignedImportTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_one_zero_')))
    SELF.INPUT = SELF.ROOT / 'consumer.o'
    SELF.PROVIDER = SELF.ROOT / 'provider.o'
    SELF.OUTPUT = SELF.ROOT / 'output.o'
    SELF.ONE = 'POOL_ONE_803771E0'
    SELF.ZERO = 'POOL_ZERO_803771E4'
    SELF.BIAS = 'lbl_803771E8'
    fixture(SELF.INPUT)
    E, H, ST, CI, STR = ALIASES.read_object(SELF.INPUT)
    SI, = E.sec_index('.sdata2')
    TI, = E.sec_index('.text')
    RI, = [I for I, S in enumerate(E.secs) if S['type'] == 4]
    SYMBOLS = bytearray(E.sec_bytes(ST))
    STRINGS = bytearray(E.sec_bytes(STR))
    COMMENT = bytearray(E.sec_bytes(CI))
    SYMBOLS[3 * 16:4 * 16] = bytes(16)
    for INDEX, OFFSET, SIZE in [(4, 0, 4), (5, 4, 4), (6, 8, 8)]:
      struct.pack_into('>IIIBBH', SYMBOLS, INDEX * 16, len(STRINGS), OFFSET, SIZE, 1, 0, SI)
      STRINGS.extend(('@' + str(INDEX)).encode() + bytes(1))
      struct.pack_into('>II', COMMENT, 44 + INDEX * 8, SIZE, 0)
    struct.pack_into('>I', SYMBOLS, 7 * 16 + 8, 12)
    struct.pack_into('>II', COMMENT, 44 + 7 * 8, 4, 0)
    ALIASES.write_sections(SELF.INPUT, E, H, {ST: SYMBOLS, STR: STRINGS, CI: COMMENT,
      SI: bytes.fromhex('3f800000000000004330000080000000'),
      TI: bytes.fromhex('c0200000c0400000c8600000'),
      RI: b''.join(struct.pack('>IIi', POSITION * 4, (INDEX << 8) | 109, 0)
        for POSITION, INDEX in enumerate([4, 5, 6]))}, SELF.INPUT)
    fixture(SELF.PROVIDER)
    E, H, ST, CI, STR = ALIASES.read_object(SELF.PROVIDER)
    SI, = E.sec_index('.sdata2')
    ALIASES.write_sections(SELF.PROVIDER, E, H, {SI:
      bytes.fromhex('3f8000000000000043300000800000004330000000000000')}, SELF.PROVIDER)
    ALIASES.export_aliases(SELF.PROVIDER, SELF.PROVIDER, [
      dict(name=SELF.ONE, section='.sdata2', offset=0, bytes='3f800000', retain=True),
      dict(name=SELF.ZERO, section='.sdata2', offset=4, bytes='00000000', retain=True),
      dict(name=SELF.BIAS, section='.sdata2', offset=8, bytes='4330000080000000', retain=True),
      dict(name='UNSIGNED', section='.sdata2', offset=16, bytes='4330000000000000', retain=True)])
    SELF.ORIGINAL_INPUT = SELF.INPUT.read_bytes()
    SELF.ORIGINAL_PROVIDER = SELF.PROVIDER.read_bytes()

  def invoke(SELF):
    SELF.assertTrue(callable(getattr(ALIASES, 'import_one_zero_signed', None)), 'one/zero/signed profile is missing')
    ALIASES.import_one_zero_signed(SELF.INPUT, SELF.OUTPUT, SELF.ONE, SELF.ZERO, SELF.BIAS, SELF.PROVIDER)

  def rewrite(SELF, PATH, CHANGE):
    E, H, ST, CI, STR = ALIASES.read_object(PATH)
    CONTENTS = CHANGE(E, H, ST, CI)
    ALIASES.write_sections(PATH, E, H, CONTENTS, PATH)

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
      else:
        struct.pack_into('>I', DATA, INDEX * 16 + {'value': 4, 'size': 8}[FIELD], VALUE)
      return {ST: DATA}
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

  def test_preserves_runtime_bytes_indices_relocations_and_provider(SELF):
    SELF.invoke()
    BEFORE = Elf(SELF.INPUT)
    AFTER = Elf(SELF.OUTPUT)
    EXPECTED = [dict(S) for S in BEFORE.syms]
    for INDEX, NAME in zip([4, 5, 6], [SELF.ONE, SELF.ZERO, SELF.BIAS]):
      EXPECTED[INDEX].update(name=NAME, bind=2)
    SELF.assertEqual(AFTER.syms, EXPECTED)
    SELF.assertEqual(AFTER.rels, BEFORE.rels)
    ST, = [I for I, S in enumerate(BEFORE.secs) if S['type'] == 2]
    SELF.assertEqual((BEFORE.secs[ST]['info'], AFTER.secs[ST]['info']), (7, 4))
    for I, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.symtab', '.strtab'):
        SELF.assertEqual(AFTER.sec_bytes(I), BEFORE.sec_bytes(I))
    SELF.assertEqual(SELF.INPUT.read_bytes(), SELF.ORIGINAL_INPUT)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), SELF.ORIGINAL_PROVIDER)

  def test_wrong_one_zero_or_signed_bytes_reject_atomically(SELF):
    for OFFSET in [0, 3, 4, 7, 8, 15]:
      with SELF.subTest(offset=OFFSET):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E, H, ST, CI):
          SI, = E.sec_index('.sdata2')
          DATA = bytearray(E.sec_bytes(SI))
          DATA[OFFSET] ^= 1
          return {SI: DATA}
        SELF.rewrite(SELF.INPUT, CHANGE)
        SELF.reject()

  def test_consumer_objects_must_be_complete_anonymous_final_locals(SELF):
    for INDEX, FIELD, VALUE in [(4, 'info', 0x11), (5, 'info', 0x21), (6, 'info', 0x11),
        (4, 'size', 8), (5, 'value', 0), (6, 'value', 4), (6, 'size', 4), (2, 'info', 1)]:
      with SELF.subTest(index=INDEX, field=FIELD, value=VALUE):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        SELF.symbol(SELF.INPUT, INDEX, FIELD, VALUE)
        SELF.reject()

  def test_consumer_records_order_runtime_and_section_flags_reject(SELF):
    for CASE in ['forced', 'section_record', 'order', 'extra', 'sda_flags', 'text_flags', 'trailing', 'relocated_pool']:
      with SELF.subTest(case=CASE):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E, H, ST, CI):
          SI, = E.sec_index('.sdata2')
          TI, = E.sec_index('.text')
          if CASE in ['forced', 'section_record']:
            DATA = bytearray(E.sec_bytes(CI))
            INDEX, ALIGN, FLAGS = (4, 4, 0x80000) if CASE == 'forced' else (2, 4, 0)
            struct.pack_into('>II', DATA, 44 + INDEX * 8, ALIGN, FLAGS)
            return {CI: DATA}
          if CASE == 'order':
            H[ST][7] = 6
          elif CASE == 'extra':
            H[CI][2] |= 2
          elif CASE == 'sda_flags':
            H[SI][2] = 6
          elif CASE == 'text_flags':
            H[TI][2] = 2
          elif CASE == 'trailing':
            return {SI: E.sec_bytes(SI) + bytes(4)}
          else:
            RI, = [I for I, S in enumerate(E.secs) if S['type'] == 4]
            H[RI][7] = SI
          return {}
        SELF.rewrite(SELF.INPUT, CHANGE)
        SELF.reject()

  def test_provider_requires_complete_retained_scalar_objects_and_strong_aliases(SELF):
    for INDEX, FIELD, VALUE in [(3, 'size', 8), (4, 'size', 8), (3, 'info', 0x21),
        (9, 'info', 0x23), (10, 'info', 0x11), (11, 'info', 0x23), (9, 'value', 4)]:
      with SELF.subTest(index=INDEX, field=FIELD, value=VALUE):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        SELF.symbol(SELF.PROVIDER, INDEX, FIELD, VALUE)
        SELF.reject()
    for INDEX, ALIGN, FLAGS in [(3, 4, 0), (4, 4, 0), (5, 8, 0), (6, 8, 0),
        (9, 8, 0), (10, 4, 0x80000)]:
      with SELF.subTest(index=INDEX, alignment=ALIGN, flags=FLAGS):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        def CHANGE(E, H, ST, CI):
          DATA = bytearray(E.sec_bytes(CI))
          struct.pack_into('>II', DATA, 44 + INDEX * 8, ALIGN, FLAGS)
          return {CI: DATA}
        SELF.rewrite(SELF.PROVIDER, CHANGE)
        SELF.reject()

  def test_provider_wrong_scalar_bytes_reject(SELF):
    for OFFSET in [0, 4, 8]:
      with SELF.subTest(offset=OFFSET):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        def CHANGE(E, H, ST, CI):
          SI, = E.sec_index('.sdata2')
          DATA = bytearray(E.sec_bytes(SI))
          DATA[OFFSET] ^= 1
          return {SI: DATA}
        SELF.rewrite(SELF.PROVIDER, CHANGE)
        SELF.reject()

  def test_references_must_be_typed_direct_zero_addend_loads(SELF):
    for POSITION, INDEX, KIND, ADDEND, WORD in [(0, 4, 109, 0, 0xC8200000),
        (4, 5, 109, 0, 0xC8400000), (8, 6, 109, 0, 0xC0600000),
        (0, 4, 4, 0, 0xC0200000), (0, 4, 109, 4, 0xC0200000),
        (0, 2, 109, 0, 0xC0200000), (0, 4, 109, 0, 0xC0210000),
        (0, 4, 109, 0, 0xC0200004), (4, 4, 109, 0, 0xC0200000)]:
      with SELF.subTest(position=POSITION, index=INDEX, kind=KIND, addend=ADDEND, word=WORD):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E, H, ST, CI):
          TI, = E.sec_index('.text')
          RI, = [I for I, S in enumerate(E.secs) if S['type'] == 4]
          CODE = bytearray(E.sec_bytes(TI))
          struct.pack_into('>I', CODE, POSITION, WORD)
          RELS = bytearray(E.sec_bytes(RI))
          struct.pack_into('>IIi', RELS, POSITION // 4 * 12, POSITION, (INDEX << 8) | KIND, ADDEND)
          return {TI: CODE, RI: RELS}
        SELF.rewrite(SELF.INPUT, CHANGE)
        SELF.reject()

  def test_old_profiles_still_reject_three_object_pool(SELF):
    with SELF.assertRaises(ValueError):
      ALIASES.import_zero_signed(SELF.INPUT, SELF.OUTPUT, SELF.ZERO, SELF.BIAS, SELF.PROVIDER)
    with SELF.assertRaises(ValueError):
      ALIASES.import_bias(SELF.INPUT, SELF.OUTPUT, SELF.BIAS, SELF.PROVIDER)

  def test_provider_cannot_be_overwritten(SELF):
    SELF.OUTPUT = SELF.PROVIDER
    BEFORE = SELF.PROVIDER.read_bytes()
    with SELF.assertRaises(ValueError):
      SELF.invoke()
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), BEFORE)

  def test_manifest_routes_actual_in_place_import(SELF):
    MANIFEST = SELF.ROOT / 'import.json'
    MANIFEST.write_text(json.dumps(dict(one_zero_signed_import=dict(one=SELF.ONE,
      zero=SELF.ZERO, bias=SELF.BIAS, provider=str(SELF.PROVIDER)))))
    SELF.assertEqual(ALIASES.bias_provider(json.loads(MANIFEST.read_text())), SELF.PROVIDER)
    RESULT = subprocess.run([sys.executable, str(REPO / 'tools/mwcc_aliases.py'),
      str(SELF.INPUT), str(MANIFEST)], capture_output=True, text=True)
    SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
    SELF.assertEqual([S['name'] for S in Elf(SELF.INPUT).syms[4:7]], [SELF.ONE, SELF.ZERO, SELF.BIAS])
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), SELF.ORIGINAL_PROVIDER)

  def test_malformed_manifest_rejects(SELF):
    VALID = dict(one=SELF.ONE, zero=SELF.ZERO, bias=SELF.BIAS, provider=str(SELF.PROVIDER))
    for CHANGE in [dict(one=SELF.ZERO), dict(zero=SELF.BIAS), dict(bias=SELF.ZERO),
        dict(one=SELF.BIAS), dict(provider=''), dict(extra=True), dict(provider=3)]:
      with SELF.subTest(change=CHANGE):
        with SELF.assertRaises(ValueError):
          ALIASES.bias_provider(dict(one_zero_signed_import=dict(VALID, **CHANGE)))


@unittest.skipUnless(all((REPO / NAME).is_file() for NAME in ['build/tools/wibo',
  'build/compilers/GC/2.7/mwcceppc.exe', 'build/compilers/GC/2.7/mwldeppc.exe']), 'stock compiler unavailable')
class StockOneZeroSignedTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_stock_one_zero_')))
    SELF.ONE = 'POOL_ONE_803771E0'
    SELF.ZERO = 'POOL_ZERO_803771E4'
    SELF.BIAS = 'lbl_803771E8'
    SELF.POOL = bytes.fromhex('3f8000000000000043300000800000004330000000000000')
    SELF.PROVIDER = SELF.compile('provider', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_ONE(void) { return 1.0f; }
f32 SEED_ZERO(void) { return 0.0f; }
f32 SEED_SIGNED(s32 VALUE) { return VALUE; }
f32 SEED_UNSIGNED(u32 VALUE) { return VALUE; }
''')
    SELF.INPUT = SELF.compile('consumer', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_ONE_CONSUMER(void) { return 1.0f; }
f32 SEED_ZERO_CONSUMER(void) { return 0.0f; }
f32 SEED_SIGNED_CONSUMER(s32 VALUE) { return VALUE; }
#pragma force_active on
void STORE_TRIPLE(f32 *, f32, f32, f32);
void USE_BIAS(f32 *OUT, s32 VALUE) { STORE_TRIPLE(OUT, 1.0f, 0.0f, (f32)VALUE); }
''')
    SELF.ALIASED = SELF.ROOT / 'provider.aliased.o'
    ALIASES.export_aliases(SELF.PROVIDER, SELF.ALIASED, [
      dict(name=SELF.ONE, section='.sdata2', offset=0, bytes='3f800000', retain=True),
      dict(name=SELF.ZERO, section='.sdata2', offset=4, bytes='00000000', retain=True),
      dict(name=SELF.BIAS, section='.sdata2', offset=8, bytes='4330000080000000', retain=True),
      dict(name='UNSIGNED', section='.sdata2', offset=16, bytes='4330000000000000', retain=True)])
    SELF.IMPORTED = SELF.ROOT / 'consumer.imported.o'
    ALIASES.import_one_zero_signed(SELF.INPUT, SELF.IMPORTED,
      SELF.ONE, SELF.ZERO, SELF.BIAS, SELF.ALIASED)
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
    FINAL = Elf(OUTPUT)
    SI, = FINAL.sec_index('.sdata2')
    TI, = FINAL.sec_index('.text')
    SH = struct.unpack_from('>I', FINAL.D, 32)[0]
    SELF.assertEqual(struct.unpack_from('>I', FINAL.D, SH + 40 * SI + 12)[0], 0x803771E0)
    SELF.assertEqual(struct.unpack_from('>I', FINAL.D, SH + 40 * TI + 12)[0], 0x80003100)
    SELF.assertEqual(FINAL.sec_bytes(SI), SELF.POOL)
    SELF.assertEqual([F['name'] for F in FINAL.funcs(TI)], ['USE_BIAS'])
    ORIGINAL = Elf(SELF.INPUT)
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
        SELF.assertEqual(SYMBOL['name'], 'STORE_TRIPLE')
        WORD = (WORD & ~0x03FFFFFC) | ((0x80008000 - 0x80003100 - POSITION) & 0x03FFFFFC)
      else:
        SELF.assertEqual(KIND, 109)
        TARGET = 0x803771E0 + SYMBOL['value']
        OPCODE = 50 if SYMBOL['size'] == 8 else 48
        SELF.assertEqual(WORD >> 26, OPCODE)
        WORD = (WORD & ~0x001FFFFF) | (2 << 16) | ((TARGET - 0x8037EE60) & 0xFFFF)
        LOADS.append(OPCODE)
      struct.pack_into('>I', CODE, POSITION, WORD)
    SELF.assertEqual(sorted(LOADS), [48, 48, 50])
    SELF.assertEqual(FINAL.sec_bytes(TI), bytes(CODE))
    SELF.assertFalse(any(S['name'].startswith('SEED_') for S in FINAL.syms))

  def test_provider_first_keeps_native_pool_and_strips_consumer_objects(SELF):
    SELF.check_order(False)

  def test_consumer_first_keeps_native_pool_and_strips_consumer_objects(SELF):
    SELF.check_order(True)


if __name__ == '__main__':
  unittest.main()
