from pathlib import Path
import re
import shlex
import struct
import subprocess
import sys
import tempfile
import unittest
import warnings

REPO = next(BASE for BASE in Path(__file__).resolve().parents if (BASE / 'tools/mwcc_aliases.py').is_file())
sys.path[:0] = [str(REPO / 'tools'), str(REPO / 'tools/libsync')]
from codeonly import CFLAGS
from elfdol import Elf, sext16
from mwcc_aliases import export_aliases, import_bias
import mwcc_aliases


@unittest.skipUnless(all((REPO / NAME).is_file() for NAME in ('build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe', 'build/compilers/GC/2.7/mwldeppc.exe')), 'stock compiler tools unavailable')
class StockBiasImportTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_stock_bias_')))
    SELF.NAME = 'lbl_80378D58'
    SELF.BIAS = bytes.fromhex('4330000080000000')
    SELF.PROVIDER = SELF.compile('provider', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_PROVIDER(s32 VALUE) {
  return (f32)VALUE;
}
''')
    SELF.CONSUMER = SELF.compile('consumer', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
s32 SEED_CONSUMER(s32 VALUE) {
  return VALUE + 1;
}
f32 USE_BIAS(s32 VALUE) {
  return (f32)VALUE;
}
''')
    SELF.LCF = SELF.ROOT / 'fixture.lcf'
    SELF.LCF.write_text('''MEMORY
{
  code : origin = 0x80003100
}
SECTIONS
{
  GROUP:
  {
    .text ALIGN(4):{}
    .sdata2 ALIGN(8):{}
  } > code
}
FORCEACTIVE
{
  USE_BIAS
}
''')

  def compile(SELF, NAME, SOURCE, EXPECTED=None):
    PATH = SELF.ROOT / (NAME + '.c')
    OBJECT = PATH.with_suffix('.o')
    PATH.write_text(SOURCE)
    RESULT = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe'] + shlex.split(CFLAGS) + ['-c', str(PATH), '-o', str(OBJECT)], cwd=REPO, capture_output=True, text=True)
    SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
    ELF = Elf(str(OBJECT))
    SI, = ELF.sec_index('.sdata2')
    SELF.assertEqual(ELF.sec_bytes(SI), SELF.BIAS if EXPECTED is None else EXPECTED)
    return OBJECT

  def provider_alias(SELF, RETAIN):
    OUTPUT = SELF.ROOT / ('provider_retained.o' if RETAIN else 'provider_unretained.o')
    export_aliases(SELF.PROVIDER, OUTPUT, [dict(name=SELF.NAME, section='.sdata2', offset=0, bytes=SELF.BIAS.hex(), retain=RETAIN)])
    ELF = Elf(str(OUTPUT))
    SI, = ELF.sec_index('.sdata2')
    CI, = ELF.sec_index('.comment')
    INDEX, = [I for I, SYMBOL in enumerate(ELF.syms) if SYMBOL['type'] == 1 and SYMBOL['shndx'] == SI]
    SELF.assertEqual(bool(ELF.sec_bytes(CI)[44 + 8 * INDEX + 5] & 8), RETAIN)
    return OUTPUT

  def link(SELF, NAME, INPUTS, POOL=None, BIAS_OFFSET=0):
    OUTPUT = SELF.ROOT / (NAME + '.elf')
    MAP = SELF.ROOT / (NAME + '.map')
    RESULT = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwldeppc.exe', '-fp', 'hardware', '-nodefaults', '-main', 'USE_BIAS', '-lcf', str(SELF.LCF), '-map', str(MAP), '-o', str(OUTPUT)] + [str(INPUT) for INPUT in INPUTS], cwd=REPO, capture_output=True, text=True)
    SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
    FINAL = Elf(str(OUTPUT))
    SHOFF = struct.unpack_from('>I', FINAL.D, 32)[0]
    ADDRESSES = {I: struct.unpack_from('>I', FINAL.D, SHOFF + 40 * I + 12)[0] for I in range(len(FINAL.secs))}
    SI, = FINAL.sec_index('.sdata2')
    TI, = FINAL.sec_index('.text')
    SELF.assertEqual(FINAL.sec_bytes(SI), SELF.BIAS if POOL is None else POOL)
    SELF.assertEqual([FUNCTION['name'] for FUNCTION in FINAL.funcs(TI)], ['USE_BIAS'])
    SELF.assertFalse({'SEED_PROVIDER', 'SEED_CONSUMER'} & {SYMBOL['name'] for SYMBOL in FINAL.syms})
    FUNCTION, = FINAL.funcs(TI)
    ORIGINAL = Elf(str(SELF.CONSUMER))
    ORIGINAL_TI, = ORIGINAL.sec_index('.text')
    ORIGINAL_FUNCTION, = [FUNCTION for FUNCTION in ORIGINAL.funcs(ORIGINAL_TI) if FUNCTION['name'] == 'USE_BIAS']
    SELF.assertEqual(FUNCTION['size'], ORIGINAL_FUNCTION['size'])
    OFFSET = FUNCTION['value'] - ADDRESSES[TI]
    CODE = FINAL.sec_bytes(TI)[OFFSET:OFFSET + FUNCTION['size']]
    SELF.assertEqual(len(FINAL.sec_bytes(TI)), len(CODE))
    SDA2_MATCH = re.search(r'^\s+_SDA2_BASE_ ([0-9A-Fa-f]+)', MAP.read_text(), re.M)
    SELF.assertIsNotNone(SDA2_MATCH)
    SDA2 = int(SDA2_MATCH[1], 16)
    LOADS = [FUNCTION['value'] + RELOCATION[0] - ORIGINAL_FUNCTION['value']
             for RELOCATION in ORIGINAL.rels[ORIGINAL_TI]
             if RELOCATION[1] == 109 and ORIGINAL_FUNCTION['value'] <= RELOCATION[0] < ORIGINAL_FUNCTION['value'] + ORIGINAL_FUNCTION['size']]
    OFFSETS = BIAS_OFFSET if isinstance(BIAS_OFFSET, tuple) else (BIAS_OFFSET,)
    SELF.assertEqual(len(LOADS), len(OFFSETS))
    for LOAD, OFFSET in zip(LOADS, OFFSETS):
      WORD = struct.unpack_from('>I', FINAL.sec_bytes(TI), LOAD - ADDRESSES[TI])[0]
      SELF.assertEqual(WORD >> 26, 50)
      SELF.assertEqual((WORD >> 16) & 31, 2)
      SELF.assertEqual(SDA2 + sext16(WORD & 0xFFFF), ADDRESSES[SI] + OFFSET)
    return CODE, FUNCTION['value'], ADDRESSES[SI]

  def check_order(SELF, PROVIDER_FIRST):
    BASELINE = SELF.link('baseline', [SELF.CONSUMER])
    PROVIDER = SELF.provider_alias(True)
    IMPORTED = SELF.ROOT / 'imported.o'
    import_bias(SELF.CONSUMER, IMPORTED, SELF.NAME, PROVIDER)
    BEFORE, AFTER = Elf(str(SELF.CONSUMER)), Elf(str(IMPORTED))
    SELF.assertEqual(AFTER.rels, BEFORE.rels)
    for I, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.symtab', '.strtab'):
        SELF.assertEqual(AFTER.sec_bytes(I), BEFORE.sec_bytes(I))
    INPUTS = [PROVIDER, IMPORTED] if PROVIDER_FIRST else [IMPORTED, PROVIDER]
    FINAL = SELF.link('provider_first' if PROVIDER_FIRST else 'consumer_first', INPUTS)
    SELF.assertEqual(FINAL, BASELINE)

  def test_cats_off_baseline_checks_physical_load_without_final_relocations(SELF):
    SELF.CONSUMER = SELF.compile('consumer_cats_off', '#include "m2c/m2c_prelude.h"\n#pragma cats off\n#pragma force_active off\nf32 USE_BIAS(s32 VALUE) { return (f32)VALUE; }\n')
    RAW = Elf(str(SELF.CONSUMER))
    SELF.assertFalse(RAW.sec_index('.mwcats.text'))
    SELF.link('cats_off_baseline', [SELF.CONSUMER])

  def test_provider_first_preserves_encoded_code_and_single_pool(SELF):
    SELF.check_order(True)

  def test_consumer_first_preserves_encoded_code_and_single_pool(SELF):
    SELF.check_order(False)

  def check_pair(SELF, UNSIGNED):
    PAIR = bytes.fromhex('43300000800000004330000000000000')
    PROVIDER = SELF.compile('paired_provider', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_SIGNED(s32 VALUE) { return (f32)VALUE; }
f32 SEED_UNSIGNED(u32 VALUE) { return (f32)VALUE; }
''', PAIR)
    ALIASES = [dict(name='lbl_80377760', section='.sdata2', offset=0, bytes=PAIR[:8].hex(), retain=True), dict(name='lbl_80377768', section='.sdata2', offset=8, bytes=PAIR[8:].hex(), retain=True)]
    export_aliases(PROVIDER, PROVIDER, ALIASES)
    if UNSIGNED:
      SELF.CONSUMER = SELF.compile('unsigned_consumer', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 USE_BIAS(u32 VALUE) { return (f32)VALUE; }
''', PAIR[8:])
    IMPORTED = SELF.ROOT / 'paired_import.o'
    OFFSET = 8 if UNSIGNED else 0
    import_bias(SELF.CONSUMER, IMPORTED, ALIASES[int(UNSIGNED)]['name'], PROVIDER)
    BEFORE, AFTER = Elf(str(SELF.CONSUMER)), Elf(str(IMPORTED))
    SELF.assertEqual(BEFORE.rels, AFTER.rels)
    for I, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.symtab', '.strtab'):
        SELF.assertEqual(BEFORE.sec_bytes(I), AFTER.sec_bytes(I))
    RESULTS = [SELF.link('pair_' + str(I), INPUTS, PAIR, OFFSET) for I, INPUTS in enumerate(([PROVIDER, IMPORTED], [IMPORTED, PROVIDER]))]
    SELF.assertEqual(RESULTS[0], RESULTS[1])

  def test_paired_provider_signed_load_in_both_orders(SELF):
    SELF.check_pair(False)

  def test_paired_provider_unsigned_suffix_load_in_both_orders(SELF):
    SELF.check_pair(True)

  def test_unretained_pair_prefix_is_rejected_even_when_fixture_rebases(SELF):
    SELF.check_pair(True)
    PROVIDER = SELF.ROOT / 'paired_provider.o'
    IMPORTED = SELF.ROOT / 'paired_import.o'
    ELF = Elf(str(PROVIDER))
    CI, = ELF.sec_index('.comment')
    SI, = ELF.sec_index('.sdata2')
    INDEX, = [I for I, SYMBOL in enumerate(ELF.syms) if SYMBOL['type'] == 1 and SYMBOL['shndx'] == SI and SYMBOL['value'] == 0]
    RAW = bytearray(ELF.D)
    RAW[ELF.secs[CI]['off'] + 44 + INDEX * 8 + 5] &= ~8
    PROVIDER.write_bytes(RAW)
    OUTPUT = SELF.ROOT / 'preserved_pair.o'
    OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaises(ValueError):
      import_bias(SELF.CONSUMER, OUTPUT, 'lbl_80377768', PROVIDER)
    SELF.assertEqual(OUTPUT.read_bytes(), b'preserve output')
    for I, INPUTS in enumerate(([PROVIDER, IMPORTED], [IMPORTED, PROVIDER])):
      SELF.link('unsafe_prefix_' + str(I), INPUTS, bytes.fromhex('4330000000000000'), 0)
      FINAL = Elf(str(SELF.ROOT / ('unsafe_prefix_' + str(I) + '.elf')))
      SI, = FINAL.sec_index('.sdata2')
      SELF.assertEqual(FINAL.secs[SI]['size'], 8)

  def test_alias_alignment_drift_would_load_past_retained_pair(SELF):
    SELF.check_pair(True)
    PROVIDER = SELF.ROOT / 'paired_provider.o'
    IMPORTED = SELF.ROOT / 'paired_import.o'
    ELF = Elf(str(PROVIDER))
    CI, = ELF.sec_index('.comment')
    INDEX, = [I for I, SYMBOL in enumerate(ELF.syms) if SYMBOL['name'] == 'lbl_80377768']
    RAW = bytearray(ELF.D)
    struct.pack_into('>I', RAW, ELF.secs[CI]['off'] + 44 + INDEX * 8, 16)
    PROVIDER.write_bytes(RAW)
    OUTPUT = SELF.ROOT / 'preserved_alias.o'
    OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaises(ValueError):
      import_bias(SELF.CONSUMER, OUTPUT, 'lbl_80377768', PROVIDER)
    SELF.assertEqual(OUTPUT.read_bytes(), b'preserve output')
    for I, INPUTS in enumerate(([PROVIDER, IMPORTED], [IMPORTED, PROVIDER])):
      SELF.link('unsafe_alias_' + str(I), INPUTS, bytes.fromhex('43300000800000004330000000000000'), 16)
      FINAL = Elf(str(SELF.ROOT / ('unsafe_alias_' + str(I) + '.elf')))
      SI, = FINAL.sec_index('.sdata2')
      SELF.assertEqual(FINAL.secs[SI]['size'], 16)

  def test_two_bias_consumer_preserves_both_loads_in_both_orders(SELF):
    IMPORTER = getattr(mwcc_aliases, 'import_biases', None)
    SELF.assertTrue(callable(IMPORTER), 'pair import capability is missing')
    SELF.check_pair(False)
    PROVIDER = SELF.ROOT / 'paired_provider.o'
    PAIR = bytes.fromhex('43300000800000004330000000000000')
    SELF.CONSUMER = SELF.compile('two_bias_consumer', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
void USE_BIAS(s32 SIGNED_VALUE, u32 UNSIGNED_VALUE, f32 *OUT) {
  OUT[0] = (f32)SIGNED_VALUE;
  OUT[1] = (f32)UNSIGNED_VALUE;
}
''', PAIR)
    BASELINE = SELF.link('two_bias_baseline', [SELF.CONSUMER], PAIR, (0, 8))
    IMPORTED = SELF.ROOT / 'two_bias_import.o'
    IMPORTER(SELF.CONSUMER, IMPORTED, ['lbl_80377760', 'lbl_80377768'], PROVIDER)
    for I, INPUTS in enumerate(([PROVIDER, IMPORTED], [IMPORTED, PROVIDER])):
      RESULT = SELF.link('two_bias_' + str(I), INPUTS, PAIR, (0, 8))
      SELF.assertEqual(RESULT, BASELINE)

  def test_reverse_pair_maps_complete_objects_in_both_orders(SELF):
    SELF.check_pair(False)
    PROVIDER = SELF.ROOT / 'paired_provider.o'
    SIGNED = bytes.fromhex('4330000080000000')
    UNSIGNED = bytes.fromhex('4330000000000000')
    SELF.CONSUMER = SELF.compile('reverse_consumer', '''#include "m2c/m2c_prelude.h"
#pragma force_active off
void USE_BIAS(u32 UNSIGNED_VALUE, s32 SIGNED_VALUE, f32 *OUT) {
  OUT[0] = (f32)UNSIGNED_VALUE;
  OUT[1] = (f32)SIGNED_VALUE;
}
''', UNSIGNED + SIGNED)
    BASELINE = SELF.link('reverse_baseline', [SELF.CONSUMER], UNSIGNED + SIGNED, (0, 8))
    IMPORTED = SELF.ROOT / 'reverse_import.o'
    mwcc_aliases.import_biases(SELF.CONSUMER, IMPORTED, ['lbl_80377768', 'lbl_80377760'], PROVIDER)
    BEFORE, AFTER = Elf(str(SELF.CONSUMER)), Elf(str(IMPORTED))
    SELF.assertEqual(BEFORE.rels, AFTER.rels)
    for INDEX, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.symtab', '.strtab'):
        SELF.assertEqual(BEFORE.sec_bytes(INDEX), AFTER.sec_bytes(INDEX))
    RESULTS = [SELF.link('reverse_' + str(INDEX), INPUTS, SIGNED + UNSIGNED, (8, 0))
               for INDEX, INPUTS in enumerate(([PROVIDER, IMPORTED], [IMPORTED, PROVIDER]))]
    SELF.assertEqual(RESULTS[0], RESULTS[1])
    SELF.assertEqual(BASELINE[1:], RESULTS[0][1:])
    CODE = bytearray(RESULTS[0][0])
    ORIGINAL = bytearray(BASELINE[0])
    TI, = BEFORE.sec_index('.text')
    for OFFSET, KIND, _, _ in BEFORE.rels[TI]:
      SELF.assertEqual(KIND, 109)
      CODE[OFFSET + 2:OFFSET + 4] = ORIGINAL[OFFSET + 2:OFFSET + 4] = bytes(2)
    SELF.assertEqual(CODE, ORIGINAL)
    OUTPUT = SELF.ROOT / 'reverse_preserved.o'
    OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaises(ValueError):
      mwcc_aliases.import_biases(SELF.CONSUMER, OUTPUT, ['lbl_80377760', 'lbl_80377768'], PROVIDER)
    SELF.assertEqual(OUTPUT.read_bytes(), b'preserve output')
    OWNER = Elf(str(PROVIDER))
    CI, = OWNER.sec_index('.comment')
    SI, = OWNER.sec_index('.sdata2')
    for INDEX, SYMBOL in enumerate(OWNER.syms):
      if SYMBOL['type'] != 1 or SYMBOL['shndx'] != SI:
        continue
      RAW = bytearray(OWNER.D)
      RAW[OWNER.secs[CI]['off'] + 44 + 8 * INDEX + 5] &= ~8
      BAD = SELF.ROOT / ('reverse_unretained_' + str(INDEX) + '.o')
      BAD.write_bytes(RAW)
      with SELF.assertRaises(ValueError):
        mwcc_aliases.import_biases(SELF.CONSUMER, OUTPUT, ['lbl_80377768', 'lbl_80377760'], BAD)
      SELF.assertEqual(OUTPUT.read_bytes(), b'preserve output')

  def test_forced_consumer_section_would_abort_both_link_orders(SELF):
    SELF.test_two_bias_consumer_preserves_both_loads_in_both_orders()
    PROVIDER = SELF.ROOT / 'paired_provider.o'
    GOOD = SELF.ROOT / 'two_bias_import.o'
    ELF = Elf(str(SELF.CONSUMER))
    CI, = ELF.sec_index('.comment')
    SI, = ELF.sec_index('.sdata2')
    INDEX, = [I for I, S in enumerate(ELF.syms) if S['type'] == 3 and S['shndx'] == SI]
    RAW = bytearray(ELF.D)
    RAW[ELF.secs[CI]['off'] + 44 + INDEX * 8 + 5] |= 8
    BAD = SELF.ROOT / 'forced_consumer_section.o'
    BAD.write_bytes(RAW)
    OUTPUT = SELF.ROOT / 'preserved_section.o'
    OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaises(ValueError):
      mwcc_aliases.import_biases(BAD, OUTPUT, ['lbl_80377760', 'lbl_80377768'], PROVIDER)
    SELF.assertEqual(OUTPUT.read_bytes(), b'preserve output')
    UNSAFE = Elf(str(GOOD))
    RAW = bytearray(UNSAFE.D)
    CI, = UNSAFE.sec_index('.comment')
    RAW[UNSAFE.secs[CI]['off'] + 44 + INDEX * 8 + 5] |= 8
    BAD.write_bytes(RAW)
    for I, INPUTS in enumerate(([PROVIDER, BAD], [BAD, PROVIDER])):
      RESULT = subprocess.run([str(REPO / 'build/tools/wibo'), str(REPO / 'build/compilers/GC/2.7/mwldeppc.exe'), '-fp', 'hardware', '-nodefaults', '-main', 'USE_BIAS', '-lcf', str(SELF.LCF), '-o', str(SELF.ROOT / ('forced_section_' + str(I) + '.elf'))] + [str(P) for P in INPUTS], cwd=SELF.ROOT, capture_output=True, text=True)
      SELF.assertNotEqual(RESULT.returncode, 0)
      SELF.assertIn('ELF_linker.c', RESULT.stdout + RESULT.stderr)

  def test_unretained_provider_is_rejected_without_writing(SELF):
    PROVIDER = SELF.provider_alias(False)
    OUTPUT = SELF.ROOT / 'preserved.o'
    OUTPUT.write_bytes(b'preserve output')
    ORIGINAL = SELF.CONSUMER.read_bytes()
    with SELF.assertRaises(ValueError):
      import_bias(SELF.CONSUMER, OUTPUT, SELF.NAME, PROVIDER)
    SELF.assertEqual(OUTPUT.read_bytes(), b'preserve output')
    SELF.assertEqual(SELF.CONSUMER.read_bytes(), ORIGINAL)


if __name__ == '__main__':
  unittest.main()
