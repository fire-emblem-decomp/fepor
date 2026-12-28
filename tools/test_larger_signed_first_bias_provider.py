from pathlib import Path
import struct
import sys
import tempfile
import unittest
import warnings
REPO = next(PATH for PATH in Path(__file__).resolve().parents if (PATH / 'tools/mwcc_aliases.py').is_file())
sys.path[:0] = [str(REPO / 'tools'), str(REPO / 'tools/libsync')]
import mwcc_aliases
import test_stock_mwcc_bias_import as STOCK
import test_larger_reverse_bias_provider as REVERSE
from elfdol import Elf, equal_masked, masked


@unittest.skipUnless(all((REPO / P).is_file() for P in [
  'build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe',
  'build/compilers/GC/2.7/mwldeppc.exe']), 'stock compiler tools unavailable')
class StockLargerSignedFirstTests(unittest.TestCase):
  compile = STOCK.StockBiasImportTests.compile
  link = STOCK.StockBiasImportTests.link
  rewrite = REVERSE.StockLargerReversePairTests.rewrite
  reject = REVERSE.StockLargerReversePairTests.reject
  import_pair = REVERSE.StockLargerReversePairTests.import_pair

  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_forward_large_')))
    SELF.SIGNED = bytes.fromhex('4330000080000000')
    SELF.UNSIGNED = bytes.fromhex('4330000000000000')
    SELF.BIAS = SELF.SIGNED + SELF.UNSIGNED
    SELF.NAMES = ['lbl_80379A70', 'lbl_80379A78']
    SELF.POOL = bytes.fromhex('000000003f800000') + SELF.BIAS + bytes.fromhex('437f0000bf800000')
    SELF.INPUT = SELF.compile('consumer', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_CONSUMER_S(s32 VALUE) { return VALUE; }
f32 SEED_CONSUMER_U(u32 VALUE) { return VALUE; }
#pragma force_active on
void USE_BIAS(f32 *OUT, s32 S, u32 U) {
  OUT[0] = S;
  OUT[1] = U;
}
''')
    SELF.CONSUMER = SELF.INPUT
    SELF.CONSUMER_BYTES = SELF.INPUT.read_bytes()
    SELF.OUTPUT = SELF.ROOT / 'imported.o'
    SELF.PROVIDER = SELF.compile('provider', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_ZERO(void) { return 0.0f; }
f32 SEED_ONE(void) { return 1.0f; }
f32 SEED_SIGNED(s32 VALUE) { return VALUE; }
f32 SEED_UNSIGNED(u32 VALUE) { return VALUE; }
f32 SEED_255(void) { return 255.0f; }
f32 SEED_NEG1(void) { return -1.0f; }
''', SELF.POOL)
    SELF.ALIASED = SELF.ROOT / 'provider.retained.o'
    mwcc_aliases.export_aliases(SELF.PROVIDER, SELF.ALIASED, [
      dict(name='FIXTURE_ZERO', section='.sdata2', offset=0, bytes='00000000', retain=True),
      dict(name='FIXTURE_ONE', section='.sdata2', offset=4, bytes='3f800000', retain=True),
      dict(name=SELF.NAMES[0], section='.sdata2', offset=8, bytes=SELF.SIGNED.hex(), retain=True),
      dict(name=SELF.NAMES[1], section='.sdata2', offset=16, bytes=SELF.UNSIGNED.hex(), retain=True),
      dict(name='FIXTURE_255', section='.sdata2', offset=24, bytes='437f0000', retain=True),
      dict(name='FIXTURE_NEG1', section='.sdata2', offset=28, bytes='bf800000', retain=True),
    ])
    SELF.PROVIDER_BYTES = SELF.ALIASED.read_bytes()
    SELF.LCF = SELF.ROOT / 'fixture.lcf'
    SELF.LCF.write_text('''MEMORY { code : origin = 0x80003100 }
SECTIONS { GROUP: { .text ALIGN(4):{} .sdata2 ALIGN(8):{} } > code }
FORCEACTIVE { USE_BIAS }
''')

  def test_signed_first_pair_both_orders_one_complete_pool_and_original_code(SELF):
    try:
      SELF.import_pair()
    except ValueError as ERROR:
      SELF.fail('valid signed-first larger provider rejected: ' + str(ERROR))
    BEFORE, AFTER = Elf(SELF.INPUT), Elf(SELF.OUTPUT)
    SELF.assertEqual(BEFORE.rels, AFTER.rels)
    TI, = BEFORE.sec_index('.text')
    FUNCTION, = [ENTRY for ENTRY in BEFORE.funcs(TI) if ENTRY['name'] == 'USE_BIAS']
    CODE, MASK = masked(BEFORE.sec_bytes(TI), BEFORE.rels[TI], FUNCTION['value'], FUNCTION['size'])
    RESULTS = []
    for INDEX, INPUTS in enumerate([[SELF.ALIASED, SELF.OUTPUT], [SELF.OUTPUT, SELF.ALIASED]]):
      RESULT = SELF.link('forward_' + str(INDEX), INPUTS, SELF.POOL, (8, 16))
      SELF.assertTrue(equal_masked(CODE, RESULT[0], MASK))
      FINAL = Elf(SELF.ROOT / ('forward_' + str(INDEX) + '.elf'))
      SI, = FINAL.sec_index('.sdata2')
      SELF.assertEqual(len([ENTRY for ENTRY in FINAL.syms if ENTRY['type'] == 1 and ENTRY['shndx'] == SI]), 6)
      SELF.assertFalse(any(ENTRY['name'].startswith('SEED_') for ENTRY in FINAL.syms))
      RESULTS.append(RESULT)
    SELF.assertEqual(RESULTS[0], RESULTS[1])

  def test_both_selected_objects_must_stay_explicitly_retained(SELF):
    for VALUE in [8, 16]:
      with SELF.subTest(offset=VALUE):
        SELF.ALIASED.write_bytes(SELF.PROVIDER_BYTES)
        def CHANGE(E, H, ST, CI, DATA):
          SI, = E.sec_index('.sdata2')
          INDEX, = [INDEX for INDEX, ENTRY in enumerate(E.syms) if ENTRY['type'] == 1 and ENTRY['shndx'] == SI and ENTRY['value'] == VALUE]
          DATA[44 + 8 * INDEX + 5] = 0
        SELF.rewrite(SELF.ALIASED, '.comment', CHANGE)
        SELF.reject(MESSAGE='must be retained')

  def test_missing_prefix_liveness_and_bad_pool_partition_reject_atomically(SELF):
    for CASE in ['dead_prefix', 'overlap', 'truncated_object', 'alias_alignment']:
      with SELF.subTest(case=CASE):
        SELF.ALIASED.write_bytes(SELF.PROVIDER_BYTES)
        def CHANGE(E, H, ST, CI, DATA):
          SI, = E.sec_index('.sdata2')
          INDEX, = [INDEX for INDEX, ENTRY in enumerate(E.syms) if ENTRY['type'] == 1 and ENTRY['shndx'] == SI and ENTRY['value'] == 0]
          if CASE == 'dead_prefix':
            DATA[44 + 8 * INDEX + 5] = 0
          elif CASE == 'alias_alignment':
            INDEX, = [INDEX for INDEX, ENTRY in enumerate(E.syms) if ENTRY['name'] == SELF.NAMES[0]]
            struct.pack_into('>I', DATA, 44 + 8 * INDEX, 16)
          else:
            INDEX, = [INDEX for INDEX, ENTRY in enumerate(E.syms) if ENTRY['type'] == 1 and ENTRY['shndx'] == SI and ENTRY['value'] == 8]
            struct.pack_into('>I', DATA, 16 * INDEX + (4 if CASE == 'overlap' else 8), 4)
        SELF.rewrite(SELF.ALIASED, '.comment' if CASE in ['dead_prefix', 'alias_alignment'] else '.symtab', CHANGE)
        SELF.reject()

  def test_reversed_names_and_forced_consumer_still_reject_atomically(SELF):
    SELF.reject(list(reversed(SELF.NAMES)))
    def CHANGE(E, H, ST, CI, DATA):
      SI, = E.sec_index('.sdata2')
      INDEX = next(INDEX for INDEX, ENTRY in enumerate(E.syms) if ENTRY['type'] == 1 and ENTRY['shndx'] == SI)
      DATA[44 + 8 * INDEX + 5] = 8
    SELF.rewrite(SELF.INPUT, '.comment', CHANGE)
    SELF.reject(MESSAGE='ordinary unforced anonymous')

  def test_extra_consumer_runtime_data_stays_rejected(SELF):
    SOURCE = SELF.INPUT.with_suffix('.c').read_text() + '\nu32 EXTRA[2] = {1, 2};\n'
    SELF.INPUT = SELF.compile('consumer_extra', SOURCE)
    SELF.reject(MESSAGE='unsupported runtime sections')


if __name__ == '__main__':
  unittest.main()
