from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile
import unittest
import warnings

REPO = next(BASE for BASE in Path(__file__).resolve().parents if (BASE / 'tools/mwcc_aliases.py').is_file())
sys.path[:0] = [str(REPO / 'tools'), str(REPO / 'tools/libsync')]
import mwcc_aliases
from elfdol import Dol, Elf, equal_masked, masked, sext16
from test_mwcc_aliases import fixture
from test_mwcc_bias_import import bias_fixture
import test_stock_mwcc_bias_import as STOCK


class LargerProviderTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_large_bias_')))
    SELF.INPUT = SELF.ROOT / 'consumer.o'
    SELF.PROVIDER = SELF.ROOT / 'provider.o'
    SELF.OUTPUT = SELF.ROOT / 'output.o'
    SELF.NAME = 'lbl_803782E0'
    bias_fixture(SELF.INPUT)
    fixture(SELF.PROVIDER)
    E, H, ST, CI, STR = mwcc_aliases.read_object(SELF.PROVIDER)
    SI, = E.sec_index('.sdata2')
    TI, = E.sec_index('.text')
    RI, = [I for I, S in enumerate(E.secs) if S['type'] == 4]
    SYMBOLS = bytearray(E.sec_bytes(ST))
    struct.pack_into('>IIBBH', SYMBOLS, 4 * 16 + 4, 0, 0, 0, 0, 0)
    COMMENT = bytearray(E.sec_bytes(CI))
    struct.pack_into('>II', COMMENT, 44 + 8 * 7, 4, 0x00080000)
    COMMENT[44 + 8 * 6 + 5] = 8
    DATA = bytearray(E.sec_bytes(SI))
    DATA[4:8] = bytes(4)
    mwcc_aliases.write_sections(SELF.PROVIDER, E, H, {
      ST: SYMBOLS, CI: COMMENT, SI: DATA,
      TI: bytes.fromhex('806000004e800020'),
      RI: struct.pack('>IIi', 0, (3 << 8) | 109, 0),
    }, SELF.PROVIDER)
    mwcc_aliases.export_aliases(SELF.PROVIDER, SELF.PROVIDER, [dict(name=SELF.NAME, section='.sdata2', offset=8, bytes='4330000080000000', retain=True)])
    SELF.ORIGINAL = SELF.PROVIDER.read_bytes()

  def rewrite(SELF, CONTENTS=None, HEADER=None):
    E, H, ST, CI, STR = mwcc_aliases.read_object(SELF.PROVIDER)
    if HEADER:
      HEADER(E, H, ST, CI)
    mwcc_aliases.write_sections(SELF.PROVIDER, E, H, CONTENTS or {}, SELF.PROVIDER)

  def symbol(SELF, INDEX, FIELD, VALUE):
    E, H, ST, CI, STR = mwcc_aliases.read_object(SELF.PROVIDER)
    DATA = bytearray(E.sec_bytes(ST))
    if FIELD == 'info':
      DATA[16 * INDEX + 12] = VALUE
    else:
      struct.pack_into('>I', DATA, 16 * INDEX + {'value':4, 'size':8}[FIELD], VALUE)
    SELF.rewrite({ST: DATA})

  def record(SELF, INDEX, ALIGN=None, FORCED=None):
    E, H, ST, CI, STR = mwcc_aliases.read_object(SELF.PROVIDER)
    DATA = bytearray(E.sec_bytes(CI))
    if ALIGN is not None:
      struct.pack_into('>I', DATA, 44 + 8 * INDEX, ALIGN)
    if FORCED is not None:
      DATA[44 + 8 * INDEX + 5] = 8 if FORCED else 0
    SELF.rewrite({CI: DATA})

  def load(SELF, OFFSET=0, KIND=109, INDEX=3, ADDEND=0, WORD=0x80600000):
    E, H, ST, CI, STR = mwcc_aliases.read_object(SELF.PROVIDER)
    TI, = E.sec_index('.text')
    RI, = [I for I, S in enumerate(E.secs) if S['type'] == 4]
    SELF.rewrite({TI: struct.pack('>II', WORD, 0x4E800020), RI: struct.pack('>IIi', OFFSET, (INDEX << 8) | KIND, ADDEND)})

  def reject(SELF):
    INPUT = SELF.INPUT.read_bytes()
    PROVIDER = SELF.PROVIDER.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserve existing output')
    with SELF.assertRaises(ValueError):
      mwcc_aliases.import_bias(SELF.INPUT, SELF.OUTPUT, SELF.NAME, SELF.PROVIDER)
    SELF.assertEqual(SELF.OUTPUT.read_bytes(), b'preserve existing output')
    SELF.assertEqual(SELF.INPUT.read_bytes(), INPUT)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), PROVIDER)

  def accept(SELF):
    ORIGINAL = SELF.PROVIDER.read_bytes()
    mwcc_aliases.import_bias(SELF.INPUT, SELF.OUTPUT, SELF.NAME, SELF.PROVIDER)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(), ORIGINAL)
    BEFORE, AFTER = Elf(str(SELF.INPUT)), Elf(str(SELF.OUTPUT))
    SELF.assertEqual(AFTER.syms[6], dict(BEFORE.syms[6], name=SELF.NAME, bind=2))
    SELF.assertEqual(AFTER.syms[:6] + AFTER.syms[7:], BEFORE.syms[:6] + BEFORE.syms[7:])
    SELF.assertEqual(AFTER.rels, BEFORE.rels)
    ST, = [I for I, S in enumerate(BEFORE.secs) if S['type'] == 2]
    SELF.assertEqual((BEFORE.secs[ST]['info'], AFTER.secs[ST]['info']), (7, 6))
    for I, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.symtab', '.strtab'):
        SELF.assertEqual(AFTER.sec_bytes(I), BEFORE.sec_bytes(I))

  def test_signed_bias_with_forced_direct_prefix_load_preserves_objects(SELF):
    SELF.accept()

  def test_explicitly_retained_prefix_needs_no_function_reference(SELF):
    SELF.record(3, FORCED=True)
    SELF.record(7, FORCED=False)
    SELF.accept()

  def test_selected_object_requires_explicit_retention_even_when_loaded(SELF):
    SELF.record(5, FORCED=False)
    SELF.load(INDEX=5, WORD=0xC8200000)
    SELF.record(3, FORCED=True)
    SELF.reject()

  def test_dead_prefix_cannot_rely_on_unforced_or_weak_function(SELF):
    for CASE in ('unforced', 'weak', 'missing_reference'):
      with SELF.subTest(case=CASE):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL)
        if CASE == 'unforced':
          SELF.record(7, FORCED=False)
        elif CASE == 'weak':
          SELF.symbol(7, 'info', 0x22)
        else:
          SELF.load(INDEX=6, WORD=0xC8200000)
        SELF.reject()

  def test_liveness_requires_complete_direct_zero_addend_load(SELF):
    CASES = [dict(KIND=4), dict(ADDEND=4), dict(INDEX=2), dict(WORD=0x90600000),
             dict(WORD=0x80610000), dict(WORD=0xC8200000), dict(OFFSET=1), dict(OFFSET=8)]
    for CASE in CASES:
      with SELF.subTest(case=CASE):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL)
        SELF.load(**CASE)
        SELF.reject()

  def test_complete_object_extent_alignment_and_overlap_guards(SELF):
    for INDEX, FIELD, VALUE in [(5,'size',4), (5,'size',16), (5,'value',12),
                                (6,'value',8), (6,'size',4), (3,'size',8), (3,'info',0x11)]:
      with SELF.subTest(index=INDEX, field=FIELD, value=VALUE):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL)
        SELF.symbol(INDEX, FIELD, VALUE)
        SELF.reject()

  def test_only_natural_zero_alignment_gap_is_accepted(SELF):
    E = Elf(str(SELF.PROVIDER))
    SI, = E.sec_index('.sdata2')
    DATA = bytearray(E.sec_bytes(SI))
    DATA[4] = 1
    SELF.rewrite({SI: DATA})
    SELF.reject()

  def test_ordinary_object_alias_and_forced_function_records_are_required(SELF):
    for INDEX, ALIGN, FORCED in [(5,4,None), (9,16,None), (9,None,True),
                                 (2,None,True), (7,8,None)]:
      with SELF.subTest(index=INDEX, alignment=ALIGN, forced=FORCED):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL)
        SELF.record(INDEX, ALIGN, FORCED)
        SELF.reject()
    for FIELD, VALUE in [('size',0), ('size',12), ('value',4)]:
      with SELF.subTest(function_field=FIELD, value=VALUE):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL)
        SELF.symbol(7, FIELD, VALUE)
        SELF.reject()

  def test_malformed_symbol_order_comment_and_pool_relocations_reject_atomically(SELF):
    for CASE in ('order', 'entry_size', 'comment', 'data_relocations'):
      with SELF.subTest(case=CASE):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL)
        if CASE == 'order':
          SELF.rewrite(HEADER=lambda E,H,ST,CI: H[ST].__setitem__(7,6))
        elif CASE == 'entry_size':
          SELF.rewrite(HEADER=lambda E,H,ST,CI: H[ST].__setitem__(9,8))
        elif CASE == 'comment':
          E, H, ST, CI, STR = mwcc_aliases.read_object(SELF.PROVIDER)
          SELF.rewrite({CI:E.sec_bytes(CI)[:-1]})
        else:
          E = Elf(str(SELF.PROVIDER))
          RI, = [I for I, S in enumerate(E.secs) if S['type'] == 4]
          SI, = E.sec_index('.sdata2')
          SELF.rewrite(HEADER=lambda E,H,ST,CI: H[RI].__setitem__(7,SI))
        SELF.reject()


@unittest.skipUnless(all((REPO / NAME).is_file() for NAME in ('build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe', 'build/compilers/GC/2.7/mwldeppc.exe')), 'stock compiler tools unavailable')
class StockLargerProviderTests(unittest.TestCase):
  compile = STOCK.StockBiasImportTests.compile

  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_stock_large_')))
    SELF.NAME = 'lbl_803782E0'
    SELF.BIAS = bytes.fromhex('4330000080000000')
    SELF.POOL = bytes.fromhex('3fa000000000000043300000800000004330000000000000')
    SELF.PROVIDER = SELF.compile('larger_provider', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_PREFIX(void) { return 1.25f; }
f32 SEED_SIGNED(s32 VALUE) { return (f32)VALUE; }
f32 SEED_UNSIGNED(u32 VALUE) { return (f32)VALUE; }
#pragma force_active on
f32 KEEP_PREFIX(void) { return 1.25f; }
''', SELF.POOL)
    SELF.CONSUMER = SELF.compile('consumer', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 USE_BIAS(s32 VALUE) { return (f32)VALUE; }
''')
    SELF.ALIASED = SELF.ROOT / 'provider.o'
    mwcc_aliases.export_aliases(SELF.PROVIDER, SELF.ALIASED, [
      dict(name=SELF.NAME, section='.sdata2', offset=8, bytes=SELF.BIAS.hex(), retain=True),
      dict(name='lbl_803782E8', section='.sdata2', offset=16, bytes='4330000000000000', retain=True),
    ])
    SELF.IMPORTED = SELF.ROOT / 'imported.o'
    SELF.LCF = SELF.ROOT / 'fixture.lcf'
    SELF.LCF.write_text('''MEMORY { code : origin = 0x80003100 }
SECTIONS {
  GROUP: { .text ALIGN(4):{} .sdata2 ALIGN(8):{} } > code
}
FORCEACTIVE { USE_BIAS }
''')

  def link(SELF, NAME, INPUTS, EXPECTED_POOL, BIAS_OFFSET, PREFIX_LIVE=True):
    OUTPUT = SELF.ROOT / (NAME + '.elf')
    MAP = SELF.ROOT / (NAME + '.map')
    RESULT = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwldeppc.exe', '-fp', 'hardware', '-nodefaults', '-main', 'USE_BIAS', '-lcf', str(SELF.LCF), '-map', str(MAP), '-o', str(OUTPUT)] + [str(INPUT) for INPUT in INPUTS], cwd=REPO, capture_output=True, text=True)
    SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
    FINAL = Elf(str(OUTPUT))
    SELF.assertEqual(struct.unpack_from('>H', FINAL.D, 16)[0], 2)
    SHOFF = struct.unpack_from('>I', FINAL.D, 32)[0]
    ADDRESSES = {I:struct.unpack_from('>I', FINAL.D, SHOFF + 40 * I + 12)[0] for I in range(len(FINAL.secs))}
    SI, = FINAL.sec_index('.sdata2')
    TI, = FINAL.sec_index('.text')
    SELF.assertEqual(FINAL.sec_bytes(SI), EXPECTED_POOL)
    SELF.assertEqual({F['name'] for F in FINAL.funcs(TI)}, {'KEEP_PREFIX', 'USE_BIAS'} if PREFIX_LIVE else {'USE_BIAS'})
    SELF.assertFalse({'SEED_PREFIX', 'SEED_SIGNED', 'SEED_UNSIGNED', 'SEED_CONSUMER'} & {S['name'] for S in FINAL.syms})
    for FUNCTION in FINAL.funcs(TI):
      SOURCE = Elf(str(SELF.CONSUMER if FUNCTION['name'] == 'USE_BIAS' else SELF.ALIASED))
      OT, = SOURCE.sec_index('.text')
      ORIGINAL, = [F for F in SOURCE.funcs(OT) if F['name'] == FUNCTION['name']]
      SELF.assertEqual(FUNCTION['size'], ORIGINAL['size'])
      CODE, MASK = masked(SOURCE.sec_bytes(OT), SOURCE.rels[OT], ORIGINAL['value'], ORIGINAL['size'])
      OFFSET = FUNCTION['value'] - ADDRESSES[TI]
      SELF.assertTrue(equal_masked(CODE, FINAL.sec_bytes(TI)[OFFSET:OFFSET + FUNCTION['size']], MASK))
    FUNCTION, = [F for F in FINAL.funcs(TI) if F['name'] == 'USE_BIAS']
    SDA = re.search(r'^\s+_SDA2_BASE_ ([0-9A-Fa-f]+)', MAP.read_text(), re.M)
    SELF.assertIsNotNone(SDA)
    RELOC, = [R for R in FINAL.rels[TI] if R[1] == 109 and FUNCTION['value'] <= R[0] < FUNCTION['value'] + FUNCTION['size']]
    WORD = struct.unpack_from('>I', FINAL.sec_bytes(TI), RELOC[0] - ADDRESSES[TI])[0]
    SELF.assertEqual((WORD >> 26, (WORD >> 16) & 31), (50,2))
    SELF.assertEqual(int(SDA[1],16) + sext16(WORD & 0xFFFF), ADDRESSES[SI] + BIAS_OFFSET)
    return FINAL, ADDRESSES[SI] + BIAS_OFFSET

  def test_stock_larger_provider_preserves_pool_and_selected_load_both_orders(SELF):
    ORIGINAL = SELF.ALIASED.read_bytes()
    mwcc_aliases.import_bias(SELF.CONSUMER, SELF.IMPORTED, SELF.NAME, SELF.ALIASED)
    SELF.assertEqual(SELF.ALIASED.read_bytes(), ORIGINAL)
    BEFORE, AFTER = Elf(str(SELF.CONSUMER)), Elf(str(SELF.IMPORTED))
    SELF.assertEqual(BEFORE.rels, AFTER.rels)
    for I, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.symtab', '.strtab'):
        SELF.assertEqual(BEFORE.sec_bytes(I), AFTER.sec_bytes(I))
    for I, INPUTS in enumerate(([SELF.ALIASED, SELF.IMPORTED], [SELF.IMPORTED, SELF.ALIASED])):
      with SELF.subTest(provider_first=not I):
        SELF.link('positive_' + str(I), INPUTS, SELF.POOL, 8)

  def test_stock_real_52byte_consumer_body_uses_larger_pool_both_orders(SELF):
    SELF.CONSUMER = SELF.compile('native_consumer', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_CONSUMER(s32 VALUE) { return (f32)VALUE; }
#pragma force_active on
void USE_BIAS(void *OBJECT, s32 VALUE, s32 OTHER, f32 FLOAT) {
  M2C_FIELD(OBJECT, f32 *, 0x10C) = (f32)VALUE;
  M2C_FIELD(OBJECT, f32 *, 0x110) = FLOAT;
  M2C_FIELD(OBJECT, s32 *, 0x114) = OTHER;
}
''')
    E = Elf(str(SELF.CONSUMER))
    TI, = E.sec_index('.text')
    FUNCTION, = [F for F in E.funcs(TI) if F['name'] == 'USE_BIAS']
    SELF.assertEqual(FUNCTION['size'], 52)
    if (REPO / 'orig/GFEP01/sys/main.dol').is_file():
      CODE, MASK = masked(E.sec_bytes(TI), E.rels[TI], FUNCTION['value'], 52)
      SELF.assertTrue(equal_masked(CODE, Dol(REPO / 'orig/GFEP01/sys/main.dol').read(0x800E542C, 52), MASK))
    mwcc_aliases.import_bias(SELF.CONSUMER, SELF.IMPORTED, SELF.NAME, SELF.ALIASED)
    for I, INPUTS in enumerate(([SELF.ALIASED, SELF.IMPORTED], [SELF.IMPORTED, SELF.ALIASED])):
      with SELF.subTest(provider_first=not I):
        SELF.link('native_consumer_' + str(I), INPUTS, SELF.POOL, 8)

  def test_stock_dead_prefix_rejects_before_still_linking_pool_shrink(SELF):
    mwcc_aliases.import_bias(SELF.CONSUMER, SELF.IMPORTED, SELF.NAME, SELF.ALIASED)
    _, ORIGINAL_TARGET = SELF.link('before_strip', [SELF.ALIASED, SELF.IMPORTED], SELF.POOL, 8)
    E, H, ST, CI, STR = mwcc_aliases.read_object(SELF.ALIASED)
    SI, = E.sec_index('.sdata2')
    PREFIX, = [I for I, S in enumerate(E.syms) if S['type'] == 1 and S['shndx'] == SI and S['value'] == 0]
    ROOT, = [I for I, S in enumerate(E.syms) if S['name'] == 'KEEP_PREFIX']
    COMMENT = bytearray(E.sec_bytes(CI))
    SELF.assertFalse(COMMENT[44 + 8 * PREFIX + 5] & 8)
    COMMENT[44 + 8 * ROOT + 5] &= ~8
    mwcc_aliases.write_sections(SELF.ALIASED, E, H, {CI:COMMENT}, SELF.ALIASED)
    OUTPUT = SELF.ROOT / 'preserved.o'
    OUTPUT.write_bytes(b'preserve existing output')
    ORIGINAL = SELF.ALIASED.read_bytes()
    with SELF.assertRaises(ValueError):
      mwcc_aliases.import_bias(SELF.CONSUMER, OUTPUT, SELF.NAME, SELF.ALIASED)
    SELF.assertEqual(OUTPUT.read_bytes(), b'preserve existing output')
    SELF.assertEqual(SELF.ALIASED.read_bytes(), ORIGINAL)
    for I, INPUTS in enumerate(([SELF.ALIASED, SELF.IMPORTED], [SELF.IMPORTED, SELF.ALIASED])):
      with SELF.subTest(provider_first=not I):
        FINAL, TARGET = SELF.link('dead_prefix_' + str(I), INPUTS, SELF.POOL[8:], 0, False)
        SELF.assertNotEqual(TARGET, ORIGINAL_TARGET)
        SI, = FINAL.sec_index('.sdata2')
        SELF.assertEqual(FINAL.secs[SI]['size'], 16)


if __name__ == '__main__':
  unittest.main()
