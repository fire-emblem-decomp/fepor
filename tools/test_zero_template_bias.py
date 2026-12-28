from pathlib import Path
import re
import struct
import subprocess
import tempfile
import unittest
import warnings
import mwcc_aliases as ALIASES
from test_table_bias_consumer import table_fixture, check_preservation
from test_mwcc_bias_import import bias_fixture
import test_stock_mwcc_bias_import as STOCK
from elfdol import Elf


def fixture(PATH):
  table_fixture(PATH)
  E,H,ST,CI,STR = ALIASES.read_object(PATH)
  SHSTR = struct.unpack_from('>H',E.D,50)[0]
  NAMES = E.sec_bytes(SHSTR)
  H[8][0] = len(NAMES)
  H[8][1] = 8
  H[8][5] = 8
  SYMBOLS = bytearray(E.sec_bytes(ST))
  struct.pack_into('>I',SYMBOLS,7*16+8,8)
  WORDS = [0xC8200000,0x80600000,0x60000000,0x80000000,0x60000000,0x80000000,0x60000000,0x80C00000]+[0x4E800020]*20
  ROWS = [(0,8,109,0),(4,7,109,0),(12,7,109,4),(20,7,109,0),(28,7,109,4)]
  ALIASES.write_sections(PATH,E,H,{ST:SYMBOLS,SHSTR:NAMES+b'.sbss2\0',1:struct.pack('>28I',*WORDS),3:b''.join(struct.pack('>IIi',O,I<<8|K,A) for O,I,K,A in ROWS),9:b''},PATH)


class ZeroTemplateBiasTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore',ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='zero_template_')))
    SELF.INPUT,SELF.PROVIDER,SELF.OUTPUT = [SELF.ROOT/NAME for NAME in ('input.o','provider.o','output.o')]
    SELF.NAME = 'lbl_80377FA0'
    fixture(SELF.INPUT)
    bias_fixture(SELF.PROVIDER)
    ALIASES.export_aliases(SELF.PROVIDER,SELF.PROVIDER,[{'name':SELF.NAME,'section':'.sdata2','offset':0,'bytes':'4330000080000000','retain':True}])

  def mutate(SELF, SECTION=None, OFFSET=0, FORMAT='>I', VALUE=None, HEADER=None):
    E,H,ST,CI,STR = ALIASES.read_object(SELF.INPUT)
    CONTENTS = {}
    if SECTION:
      INDEX = {'sym':ST,'comment':CI}.get(SECTION)
      if INDEX is None:
        INDEX, = E.sec_index(SECTION)
      DATA = bytearray(E.sec_bytes(INDEX))
      struct.pack_into(FORMAT,DATA,OFFSET,VALUE)
      CONTENTS[INDEX] = DATA
    if HEADER:
      INDEX,FIELD,VALUE = HEADER
      H[INDEX][FIELD] = VALUE
    ALIASES.write_sections(SELF.INPUT,E,H,CONTENTS,SELF.INPUT)

  def reject(SELF):
    BEFORE = SELF.INPUT.read_bytes(),SELF.PROVIDER.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserved output')
    with SELF.assertRaises(ValueError):
      ALIASES.import_bias(SELF.INPUT,SELF.OUTPUT,SELF.NAME,SELF.PROVIDER)
    SELF.assertEqual(BEFORE,(SELF.INPUT.read_bytes(),SELF.PROVIDER.read_bytes()))
    SELF.assertEqual(SELF.OUTPUT.read_bytes(),b'preserved output')

  def test_exact_template_is_unchanged_by_bias_import(SELF):
    check_preservation(SELF,SELF.INPUT,SELF.OUTPUT,SELF.PROVIDER,SELF.NAME)

  def test_unsigned_bias_cannot_use_zero_template_profile(SELF):
    SELF.mutate(SECTION='.sdata2',OFFSET=4,VALUE=0)
    SELF.reject()

  def test_zero_template_cannot_contain_relocations(SELF):
    E,H,ST,CI,STR = ALIASES.read_object(SELF.INPUT)
    ALIASES.write_sections(SELF.INPUT,E,H,{9:struct.pack('>IIi',0,9<<8|1,0)},SELF.INPUT)
    SELF.reject()


MUTATIONS = {
  'initialized_section':dict(HEADER=(8,1,1)),
  'readonly_section':dict(HEADER=(8,2,2)),
  'section_address':dict(HEADER=(8,3,0x80000000)),
  'partial_template':dict(HEADER=(8,5,4)),
  'larger_template':dict(HEADER=(8,5,12)),
  'section_alignment':dict(HEADER=(8,8,4)),
  'section_object_alignment':dict(SECTION='comment',OFFSET=44+8*6,VALUE=4),
  'section_retention':dict(SECTION='comment',OFFSET=44+8*6+4,VALUE=0x80000),
  'partial_object':dict(SECTION='sym',OFFSET=7*16+8,VALUE=4),
  'interior_object':dict(SECTION='sym',OFFSET=7*16+4,VALUE=4),
  'object_forced':dict(SECTION='comment',OFFSET=44+8*7+4,VALUE=0x80000),
  'object_alignment':dict(SECTION='comment',OFFSET=44+8*7,VALUE=8),
  'object_export':dict(SECTION='sym',OFFSET=7*16+12,FORMAT='>B',VALUE=0x11),
  'extra_object_alias':dict(SECTION='sym',OFFSET=5*16+14,FORMAT='>H',VALUE=8),
  'incomplete_function':dict(SECTION='sym',OFFSET=9*16+8,VALUE=108),
  'function_interior':dict(SECTION='sym',OFFSET=9*16+4,VALUE=4),
  'function_weak':dict(SECTION='sym',OFFSET=9*16+12,FORMAT='>B',VALUE=0x22),
  'function_retention':dict(SECTION='comment',OFFSET=44+8*9+4,VALUE=0x80000),
  'template_store':dict(SECTION='.text',OFFSET=4,VALUE=0x90600000),
  'template_halfword':dict(SECTION='.text',OFFSET=4,VALUE=0xA0600000),
  'template_load_displacement':dict(SECTION='.text',OFFSET=4,VALUE=0x80600004),
  'template_wrong_base':dict(SECTION='.text',OFFSET=4,VALUE=0x80630000),
  'template_interior':dict(SECTION='.rela.text',OFFSET=12+8,FORMAT='>i',VALUE=8),
  'template_missing_second_word':dict(SECTION='.rela.text',OFFSET=24+8,FORMAT='>i',VALUE=0),
  'template_address_escape':dict(SECTION='.rela.text',OFFSET=12+4,VALUE=7<<8|1),
  'template_section_reference':dict(SECTION='.rela.text',OFFSET=12+4,VALUE=6<<8|109),
  'template_unaligned_field':dict(SECTION='.rela.text',OFFSET=12,VALUE=5),
  'template_outside_text':dict(SECTION='.rela.text',OFFSET=12,VALUE=112),
  'template_duplicate_field':dict(SECTION='.rela.text',OFFSET=24,VALUE=4),
  'extra_runtime_section':dict(HEADER=(5,2,2)),
}


def negative(CHANGE):
  def test(SELF):
    SELF.mutate(**CHANGE)
    SELF.reject()
  return test


for NAME,CHANGE in MUTATIONS.items():
  setattr(ZeroTemplateBiasTests,'test_reject_'+NAME,negative(CHANGE))


@unittest.skipUnless(all((STOCK.REPO/NAME).is_file() for NAME in ('build/tools/wibo','build/compilers/GC/2.7/mwcceppc.exe','build/compilers/GC/2.7/mwldeppc.exe')),'stock compiler tools unavailable')
class StockZeroTemplateBiasTests(unittest.TestCase):
  compile = STOCK.StockBiasImportTests.compile
  provider_alias = STOCK.StockBiasImportTests.provider_alias

  def setUp(SELF):
    STOCK.StockBiasImportTests.setUp(SELF)
    SELF.PROVIDER = SELF.compile('zero_provider','''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_PROVIDER(s32 VALUE) { return (f32)VALUE; }
void SINK(void **PAIR) {}
''')
    SELF.CONSUMER = SELF.compile('zero_consumer','''#include "m2c/m2c_prelude.h"
#pragma force_active off
#pragma cplusplus on
extern "C" void SINK(void **);
static inline void pair(void *A, void *B) {
  void *PAIR[2] = {A, B};
  SINK(PAIR);
}
extern "C" f32 USE_BIAS(s32 VALUE, void *A, void *B) {
  pair(A, B);
  pair(A, B);
  return (f32)VALUE;
}
''')
    SELF.LCF.write_text(SELF.LCF.read_text().replace('.sdata2 ALIGN(8):{}','.sdata2 ALIGN(8):{}\n    .sbss2 ALIGN(8):{}'))

  def test_stock_pair_template_keeps_exact_loads_and_single_zero_backing_in_both_orders(SELF):
    PROVIDER = SELF.provider_alias(True)
    IMPORTED = SELF.ROOT/'imported.o'
    check_preservation(SELF,SELF.CONSUMER,IMPORTED,PROVIDER,SELF.NAME)
    RAW = Elf(SELF.CONSUMER)
    TI, = RAW.sec_index('.text')
    ZI, = RAW.sec_index('.sbss2')
    SELF.assertEqual((RAW.secs[ZI]['type'],RAW.secs[ZI]['size']),(8,8))
    for NUMBER,INPUTS in enumerate(([PROVIDER,IMPORTED],[IMPORTED,PROVIDER])):
      OUTPUT,MAP = SELF.ROOT/(str(NUMBER)+'.elf'),SELF.ROOT/(str(NUMBER)+'.map')
      RUN = subprocess.run(['build/tools/wibo','build/compilers/GC/2.7/mwldeppc.exe','-fp','hardware','-nodefaults','-main','USE_BIAS','-lcf',str(SELF.LCF),'-map',str(MAP),'-o',str(OUTPUT)]+[str(INPUT) for INPUT in INPUTS],cwd=STOCK.REPO,capture_output=True,text=True)
      SELF.assertEqual(RUN.returncode,0,RUN.stdout+RUN.stderr)
      FINAL = Elf(OUTPUT)
      SHOFF = struct.unpack_from('>I',FINAL.D,32)[0]
      BASES = {I:struct.unpack_from('>I',FINAL.D,SHOFF+40*I+12)[0] for I in range(len(FINAL.secs))}
      DI, = FINAL.sec_index('.sdata2')
      BSS, = FINAL.sec_index('.sbss2')
      FTI, = FINAL.sec_index('.text')
      SELF.assertEqual(FINAL.sec_bytes(DI),SELF.BIAS)
      SELF.assertEqual((FINAL.secs[BSS]['type'],FINAL.secs[BSS]['size']),(8,8))
      SELF.assertEqual(BASES[BSS]%8,0)
      PRIMARY, = [S for S in FINAL.syms if S['name']=='USE_BIAS']
      SDA2 = int(re.search(r'^\s+_SDA2_BASE_ ([0-9A-Fa-f]+)',MAP.read_text(),re.M)[1],16)
      EXPECTED = bytearray(RAW.sec_bytes(TI))
      ZERO_USES = []
      SYMBOLS = {S['name']:S['value'] for S in FINAL.syms if S['shndx'] not in (0,0xFFF1)}
      for OFFSET,KIND,INDEX,ADDEND in RAW.rels[TI]:
        SYMBOL = RAW.syms[INDEX]
        WORD = int.from_bytes(EXPECTED[OFFSET:OFFSET+4],'big')
        if KIND == 109:
          IS_ZERO = SYMBOL['shndx']==ZI
          TARGET = BASES[BSS if IS_ZERO else DI]+SYMBOL['value']+ADDEND
          SELF.assertTrue(-0x8000 <= TARGET-SDA2 < 0x8000)
          MASK,VALUE = 0x1FFFFF,2<<16|(TARGET-SDA2)&0xFFFF
          if IS_ZERO:
            SELF.assertEqual(WORD>>26,32)
            ZERO_USES.append(ADDEND)
        else:
          SELF.assertEqual(KIND,10)
          DELTA = SYMBOLS[SYMBOL['name']]+ADDEND-PRIMARY['value']-OFFSET
          SELF.assertTrue(DELTA%4==0 and -0x2000000 <= DELTA < 0x2000000)
          MASK,VALUE = 0x03FFFFFC,DELTA&0x03FFFFFC
        EXPECTED[OFFSET:OFFSET+4] = (WORD&~MASK|VALUE).to_bytes(4,'big')
      START = PRIMARY['value']-BASES[FTI]
      SELF.assertEqual(FINAL.sec_bytes(FTI)[START:START+PRIMARY['size']],EXPECTED)
      SELF.assertEqual(ZERO_USES,[0,4,0,4])
      SELF.assertFalse(any(S['name']=='SEED_PROVIDER' for S in FINAL.syms))
