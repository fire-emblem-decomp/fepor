from pathlib import Path
import re
import shlex
import struct
import subprocess
import sys
import tempfile
import unittest
import warnings

REPO = next(BASE for BASE in Path(__file__).resolve().parents if (BASE/'tools/mwcc_aliases.py').is_file())
sys.path[:0] = [str(REPO/'tools'),str(REPO/'tools/libsync')]
import mwcc_aliases
from elfdol import Elf, masked, equal_masked, sext16
from codeonly import CFLAGS
from test_mwcc_aliases import fixture
from test_mwcc_bias_import import bias_fixture, pair_fixture
import test_stock_mwcc_bias_import as STOCK


def add_sections(PATH, HEADERS, CONTENTS, UPDATE=None):
  E,H,ST,CI,STR = mwcc_aliases.read_object(PATH)
  H.extend(HEADERS)
  if UPDATE:
    UPDATE(H)
  mwcc_aliases.write_sections(PATH,E,H,CONTENTS,PATH)
  DATA = bytearray(PATH.read_bytes())
  struct.pack_into('>H',DATA,48,len(H))
  PATH.write_bytes(DATA)


def table_fixture(PATH):
  bias_fixture(PATH)
  E,H,ST,CI,STR = mwcc_aliases.read_object(PATH)
  TI, = E.sec_index('.text')
  SHSTR = struct.unpack_from('>H',E.D,50)[0]
  NAMES = E.sec_bytes(SHSTR)
  STRINGS = E.sec_bytes(STR)
  TABLE_NAME = len(STRINGS)
  FUNCTION_NAME = TABLE_NAME+4
  STRINGS += b'@28\0fn_80000000\0'
  SYMBOLS = bytearray(E.sec_bytes(ST))
  SYMBOLS[6*16:6*16] = struct.pack('>IIIBBH',0,0,0,3,0,8)+struct.pack('>IIIBBH',TABLE_NAME,0,72,1,0,8)
  struct.pack_into('>III',SYMBOLS,9*16,FUNCTION_NAME,0,112)
  COMMENT = bytearray(E.sec_bytes(CI))
  COMMENT[44+6*8:44+6*8] = struct.pack('>IIII',8,0,4,0)
  struct.pack_into('>II',COMMENT,44+9*8,4,0)
  WORDS = [0xC8200000,0x28000011,0x41810064,0x3C800000,0x5400103A,0x38840000,0x7C04002E,0x7C0903A6,0x4E800420]+[0x4E800020]*19
  TEXT_RELOCS = b''.join(struct.pack('>IIi',O,(I<<8)|K,0) for O,I,K in [(0,8,109),(14,7,6),(22,7,4)])
  TABLE_RELOCS = b''.join(struct.pack('>IIi',4*I,(9<<8)|1,36+4*I) for I in range(18))
  TR, = [I for I,S in enumerate(E.secs) if S['type'] == 4]
  NEW = [
    [len(NAMES),1,3,0,0,72,0,0,8,0],
    [len(NAMES)+6,4,0,0,0,216,ST,8,4,12],
  ]
  add_sections(PATH,NEW,{ST:SYMBOLS,CI:COMMENT,STR:STRINGS,SHSTR:NAMES+b'.data\0.rela.data\0',TI:struct.pack('>28I',*WORDS),TR:TEXT_RELOCS,8:bytes(72),9:TABLE_RELOCS},UPDATE=lambda HEADERS:HEADERS[ST].__setitem__(7,9))


def check_preservation(TEST, INPUT, OUTPUT, PROVIDER, NAME):
  ORIGINAL_INPUT = INPUT.read_bytes()
  ORIGINAL_PROVIDER = PROVIDER.read_bytes()
  mwcc_aliases.import_bias(INPUT,OUTPUT,NAME,PROVIDER)
  TEST.assertEqual(INPUT.read_bytes(),ORIGINAL_INPUT)
  TEST.assertEqual(PROVIDER.read_bytes(),ORIGINAL_PROVIDER)
  BEFORE,AFTER = Elf(str(INPUT)),Elf(str(OUTPUT))
  SI, = BEFORE.sec_index('.sdata2')
  INDEX, = [I for I,S in enumerate(BEFORE.syms) if S['type'] == 1 and S['shndx'] == SI]
  TEST.assertEqual(AFTER.syms[INDEX],dict(BEFORE.syms[INDEX],name=NAME,bind=2))
  TEST.assertEqual(AFTER.syms[:INDEX]+AFTER.syms[INDEX+1:],BEFORE.syms[:INDEX]+BEFORE.syms[INDEX+1:])
  TEST.assertEqual(AFTER.rels,BEFORE.rels)
  ST, = [I for I,S in enumerate(BEFORE.secs) if S['type'] == 2]
  TEST.assertEqual((BEFORE.secs[ST]['info'],AFTER.secs[ST]['info']),(INDEX+1,INDEX))
  SYMBOLS = bytearray(AFTER.sec_bytes(ST))
  OLD = BEFORE.sec_bytes(ST)
  SYMBOLS[16*INDEX:16*INDEX+4] = OLD[16*INDEX:16*INDEX+4]
  SYMBOLS[16*INDEX+12] = OLD[16*INDEX+12]
  TEST.assertEqual(SYMBOLS,OLD)
  STR = BEFORE.secs[ST]['link']
  TEST.assertEqual(AFTER.sec_bytes(STR),BEFORE.sec_bytes(STR)+NAME.encode()+bytes(1))
  for I,S in enumerate(BEFORE.secs):
    for FIELD in ('name','type','align','link'):
      TEST.assertEqual(AFTER.secs[I][FIELD],S[FIELD])
    if I != ST:
      TEST.assertEqual(AFTER.secs[I]['info'],S['info'])
    if S['name'] not in ('.symtab','.strtab'):
      TEST.assertEqual(AFTER.sec_bytes(I),BEFORE.sec_bytes(I))


class TableBiasConsumerTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore',ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_table_bias_')))
    SELF.INPUT = SELF.ROOT/'consumer.o'
    SELF.PROVIDER = SELF.ROOT/'provider.o'
    SELF.OUTPUT = SELF.ROOT/'output.o'
    SELF.NAME = 'lbl_80378D58'
    table_fixture(SELF.INPUT)
    bias_fixture(SELF.PROVIDER)
    mwcc_aliases.export_aliases(SELF.PROVIDER,SELF.PROVIDER,[dict(name=SELF.NAME,section='.sdata2',offset=0,bytes='4330000080000000',retain=True)])
    SELF.ORIGINAL = SELF.INPUT.read_bytes()

  def rewrite(SELF, CONTENTS=None, HEADER=None):
    E,H,ST,CI,STR = mwcc_aliases.read_object(SELF.INPUT)
    if HEADER:
      HEADER(E,H,ST,CI)
    mwcc_aliases.write_sections(SELF.INPUT,E,H,CONTENTS or {},SELF.INPUT)

  def symbol(SELF, INDEX, FIELD, VALUE):
    E,H,ST,CI,STR = mwcc_aliases.read_object(SELF.INPUT)
    DATA = bytearray(E.sec_bytes(ST))
    if FIELD == 'info':
      DATA[16*INDEX+12] = VALUE
    elif FIELD == 'section':
      struct.pack_into('>H',DATA,16*INDEX+14,VALUE)
    else:
      struct.pack_into('>I',DATA,16*INDEX+{'value':4,'size':8}[FIELD],VALUE)
    SELF.rewrite({ST:DATA})

  def reject(SELF):
    INPUT,PROVIDER = SELF.INPUT.read_bytes(),SELF.PROVIDER.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaises(ValueError):
      mwcc_aliases.import_bias(SELF.INPUT,SELF.OUTPUT,SELF.NAME,SELF.PROVIDER)
    SELF.assertEqual((SELF.INPUT.read_bytes(),SELF.PROVIDER.read_bytes(),SELF.OUTPUT.read_bytes()),(INPUT,PROVIDER,b'preserve output'))

  def test_complete_table_and_old_weak_operation_preserve_every_other_record(SELF):
    check_preservation(SELF,SELF.INPUT,SELF.OUTPUT,SELF.PROVIDER,SELF.NAME)
    RESULT = Elf(str(SELF.OUTPUT))
    SELF.assertEqual(RESULT.syms[7]['bind'],0)
    SELF.assertEqual(RESULT.syms[8]['bind'],2)

  def test_table_must_be_one_complete_local_object_without_exports(SELF):
    for INDEX,FIELD,VALUE in [(7,'size',68),(7,'size',76),(7,'value',4),(7,'info',0x11),(7,'info',0x21),(6,'info',0x13),(6,'value',4),(5,'section',8)]:
      with SELF.subTest(index=INDEX,field=FIELD,value=VALUE):
        SELF.INPUT.write_bytes(SELF.ORIGINAL)
        SELF.symbol(INDEX,FIELD,VALUE)
        SELF.reject()

  def test_table_pointers_must_fill_table_and_stay_inside_sole_function(SELF):
    for OFFSET,KIND,INDEX,ADDEND in [(2,1,9,36),(0,1,9,112),(0,1,9,38),(0,10,9,36),(0,1,7,0)]:
      with SELF.subTest(offset=OFFSET,kind=KIND,index=INDEX,addend=ADDEND):
        SELF.INPUT.write_bytes(SELF.ORIGINAL)
        E = Elf(str(SELF.INPUT))
        DATA = bytearray(E.sec_bytes(9))
        struct.pack_into('>IIi',DATA,0,OFFSET,(INDEX<<8)|KIND,ADDEND)
        SELF.rewrite({9:DATA})
        SELF.reject()

  def test_table_has_only_its_direct_zero_addend_address_pair(SELF):
    for INDEX,KIND,ADDEND,OFFSET in [(6,6,0,14),(7,6,4,14),(7,5,0,14),(7,6,0,15)]:
      with SELF.subTest(index=INDEX,kind=KIND,addend=ADDEND,offset=OFFSET):
        SELF.INPUT.write_bytes(SELF.ORIGINAL)
        E = Elf(str(SELF.INPUT))
        DATA = bytearray(E.sec_bytes(3))
        struct.pack_into('>IIi',DATA,12,OFFSET,(INDEX<<8)|KIND,ADDEND)
        SELF.rewrite({3:DATA})
        SELF.reject()

  def test_dispatch_bounds_and_relative_nonlinking_indirect_branch_are_required(SELF):
    for OFFSET,WORD in [(4,0x28000010),(8,0x41810066),(8,0x41810065),(8,0x41817FFC),(24,0x7C04082E),(32,0x4E800421)]:
      with SELF.subTest(offset=OFFSET,word=WORD):
        SELF.INPUT.write_bytes(SELF.ORIGINAL)
        E = Elf(str(SELF.INPUT))
        DATA = bytearray(E.sec_bytes(1))
        struct.pack_into('>I',DATA,OFFSET,WORD)
        SELF.rewrite({1:DATA})
        SELF.reject()

  def default_branch(SELF, DESTINATION):
    SELF.INPUT.write_bytes(SELF.ORIGINAL)
    E = Elf(str(SELF.INPUT))
    TI, = E.sec_index('.text')
    DATA = bytearray(E.sec_bytes(TI))
    struct.pack_into('>I',DATA,8,0x41810000|((DESTINATION-8)&0xFFFC))
    SELF.rewrite({TI:DATA})

  def test_default_cannot_enter_dispatcher_or_earlier_code(SELF):
    for DESTINATION in range(0,36,4):
      with SELF.subTest(destination=DESTINATION):
        SELF.default_branch(DESTINATION)
        SELF.reject()

  def test_default_after_dispatcher_stays_eligible(SELF):
    for DESTINATION in (36,108):
      with SELF.subTest(destination=DESTINATION):
        SELF.default_branch(DESTINATION)
        check_preservation(SELF,SELF.INPUT,SELF.OUTPUT,SELF.PROVIDER,SELF.NAME)

  def test_ordinary_section_object_and_function_metadata_are_required(SELF):
    for INDEX,ALIGN,FLAGS in [(7,8,0),(7,4,0x80000),(6,4,0),(6,8,0x80000),(9,8,0),(9,4,0x80000)]:
      with SELF.subTest(index=INDEX,alignment=ALIGN,flags=FLAGS):
        SELF.INPUT.write_bytes(SELF.ORIGINAL)
        E,H,ST,CI,STR = mwcc_aliases.read_object(SELF.INPUT)
        DATA = bytearray(E.sec_bytes(CI))
        struct.pack_into('>II',DATA,44+8*INDEX,ALIGN,FLAGS)
        SELF.rewrite({CI:DATA})
        SELF.reject()
    for FIELD,VALUE in [('size',108),('value',4),('info',0x22)]:
      with SELF.subTest(function_field=FIELD,value=VALUE):
        SELF.INPUT.write_bytes(SELF.ORIGINAL)
        SELF.symbol(9,FIELD,VALUE)
        SELF.reject()

  def test_only_the_single_signed_eight_byte_provider_profile_is_supported(SELF):
    for PROFILE in ('pair','larger'):
      with SELF.subTest(profile=PROFILE):
        if PROFILE == 'pair':
          pair_fixture(SELF.PROVIDER)
          ALIASES = [dict(name=SELF.NAME,section='.sdata2',offset=0,bytes='4330000080000000',retain=True),dict(name='UNSIGNED',section='.sdata2',offset=8,bytes='4330000000000000',retain=True)]
        else:
          fixture(SELF.PROVIDER)
          ALIASES = [dict(name=NAME,section='.sdata2',offset=OFFSET,bytes=VALUE,retain=True) for NAME,OFFSET,VALUE in [('PREFIX0',0,'3fa00000'),('PREFIX4',4,'40200000'),(SELF.NAME,8,'4330000080000000'),('UNSIGNED',16,'4330000000000000')]]
        mwcc_aliases.export_aliases(SELF.PROVIDER,SELF.PROVIDER,ALIASES)
        PLAIN = SELF.ROOT/'plain.o'
        bias_fixture(PLAIN)
        mwcc_aliases.import_bias(PLAIN,SELF.ROOT/'plain_imported.o',SELF.NAME,SELF.PROVIDER)
        SELF.reject()

  def test_unrecognized_runtime_sections_and_table_storage_reject_atomically(SELF):
    for FIELD,VALUE in [(1,8),(2,2),(2,6),(5,68),(8,4)]:
      with SELF.subTest(header_field=FIELD,value=VALUE):
        SELF.INPUT.write_bytes(SELF.ORIGINAL)
        SELF.rewrite(HEADER=lambda E,H,ST,CI,F=FIELD,V=VALUE:H[8].__setitem__(F,V))
        SELF.reject()
    SELF.INPUT.write_bytes(SELF.ORIGINAL)
    E = Elf(str(SELF.INPUT))
    SHSTR = struct.unpack_from('>H',E.D,50)[0]
    NAMES = E.sec_bytes(SHSTR)
    add_sections(SELF.INPUT,[[len(NAMES),1,2,0,0,4,0,0,4,0]],{SHSTR:NAMES+b'.rodata\0',10:bytes(4)})
    SELF.reject()

  def test_existing_bias_forcing_and_final_local_guards_still_apply(SELF):
    for INDEX in (2,8):
      with SELF.subTest(forced_index=INDEX):
        SELF.INPUT.write_bytes(SELF.ORIGINAL)
        E,H,ST,CI,STR = mwcc_aliases.read_object(SELF.INPUT)
        DATA = bytearray(E.sec_bytes(CI))
        DATA[44+8*INDEX+5] = 8
        SELF.rewrite({CI:DATA})
        SELF.reject()
    SELF.INPUT.write_bytes(SELF.ORIGINAL)
    E,H,ST,CI,STR = mwcc_aliases.read_object(SELF.INPUT)
    SYMBOLS = bytearray(E.sec_bytes(ST))
    SYMBOLS[7*16:8*16],SYMBOLS[8*16:9*16] = SYMBOLS[8*16:9*16],SYMBOLS[7*16:8*16]
    COMMENT = bytearray(E.sec_bytes(CI))
    COMMENT[44+7*8:44+8*8],COMMENT[44+8*8:44+9*8] = COMMENT[44+8*8:44+9*8],COMMENT[44+7*8:44+8*8]
    RELOCS = bytearray(E.sec_bytes(3))
    for O in range(0,len(RELOCS),12):
      INFO = struct.unpack_from('>I',RELOCS,O+4)[0]
      INDEX,KIND = INFO>>8,INFO&255
      struct.pack_into('>I',RELOCS,O+4,((8 if INDEX == 7 else 7 if INDEX == 8 else INDEX)<<8)|KIND)
    SELF.rewrite({ST:SYMBOLS,CI:COMMENT,3:RELOCS})
    SELF.reject()


@unittest.skipUnless(all((REPO/NAME).is_file() for NAME in ('build/tools/wibo','build/compilers/GC/2.7/mwcceppc.exe','build/compilers/GC/2.7/mwldeppc.exe')),'stock compiler tools unavailable')
class StockTableBiasConsumerTests(unittest.TestCase):
  compile = STOCK.StockBiasImportTests.compile

  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore',ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_stock_table_')))
    SELF.NAME = 'lbl_80378D58'
    SELF.BIAS = bytes.fromhex('4330000080000000')
    PROVIDER = SELF.compile('provider','''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_PROVIDER(s32 VALUE) { return (f32)VALUE; }
#pragma force_active on
s32 PROVIDER_ENTRY(void) { return 0; }
''')
    SELF.PROVIDER = SELF.ROOT/'provider_aliased.o'
    mwcc_aliases.export_aliases(PROVIDER,SELF.PROVIDER,[dict(name=SELF.NAME,section='.sdata2',offset=0,bytes=SELF.BIAS.hex(),retain=True)])
    DECLS = '\n'.join('s32 CASE_%d(s32 *);'%I for I in range(18))
    CASES = '\n'.join('  case %d: VALUE = CASE_%d(BASE); break;'%(I,I) for I in range(18))
    SELF.CONSUMER = SELF.compile('consumer','#include "m2c/m2c_prelude.h"\n#pragma force_active off\ns32 *GET_BASE(void);\nvoid SINK(void *,void *,s32);\nvoid SINK_FLOAT(f32);\n'+DECLS+'\nvoid fn_80000000(void *A,void *B,u8 *INDEX) {\n  s32 *BASE = GET_BASE();\n  s32 VALUE = 0;\n  switch (*INDEX) {\n'+CASES+'\n  }\n  SINK(A,B,VALUE);\n  SINK_FLOAT((f32)VALUE);\n}\n')
    CALLBACK_SOURCE = SELF.ROOT/'callback.c'
    CALLBACK_SOURCE.write_text('#include "m2c/m2c_prelude.h"\n#pragma force_active on\nextern void fn_80000000(void *,void *,u8 *);\n__declspec(section ".data") void (*const CALLBACK)(void *,void *,u8 *) = fn_80000000;\n')
    CALLBACK = SELF.ROOT/'callback.o'
    RESULT = subprocess.run(['build/tools/wibo','build/compilers/GC/2.7/mwcceppc.exe']+shlex.split(CFLAGS)+['-c',str(CALLBACK_SOURCE),'-o',str(CALLBACK)],cwd=REPO,capture_output=True,text=True)
    SELF.assertEqual(RESULT.returncode,0,RESULT.stdout+RESULT.stderr)
    E,H,ST,CI,STR = mwcc_aliases.read_object(CALLBACK)
    DI, = E.sec_index('.data')
    SHSTR = struct.unpack_from('>H',E.D,50)[0]
    OLD = E.sec_bytes(SHSTR)
    H[DI][0] = len(OLD)
    SELF.CALLBACK = SELF.ROOT/'callback_fixture.o'
    mwcc_aliases.write_sections(CALLBACK,E,H,{SHSTR:OLD+b'.callback_data\0'},SELF.CALLBACK)
    SELF.IMPORTED = SELF.ROOT/'consumer_imported.o'
    SELF.LCF = SELF.ROOT/'fixture.lcf'
    SELF.TARGETS = {'CASE_%d'%I:0x80006000+I*4 for I in range(18)}
    SELF.TARGETS.update(GET_BASE=0x80005000,SINK=0x80005100,SINK_FLOAT=0x80005200)
    EXTERNS = '\n'.join('  CASE_%d = 0x%08X;'%(I,0x80006000+I*4) for I in range(18))
    SELF.LCF.write_text('MEMORY { code : origin = 0x80003100 }\nSECTIONS {\n'+EXTERNS+'\n  GET_BASE = 0x80005000;\n  SINK = 0x80005100;\n  SINK_FLOAT = 0x80005200;\n  GROUP: { .text ALIGN(4):{} .sdata2 ALIGN(8):{} .data ALIGN(8):{} .callback_data ALIGN(4):{} } > code\n}\n')

  def link(SELF, NAME, INPUTS, EXPECT_CONSUMER=True, VERIFY=True):
    OUTPUT = SELF.ROOT/(NAME+'.elf')
    MAP = SELF.ROOT/(NAME+'.map')
    RESULT = subprocess.run(['build/tools/wibo','build/compilers/GC/2.7/mwldeppc.exe','-fp','hardware','-nodefaults','-main','PROVIDER_ENTRY','-lcf',str(SELF.LCF),'-map',str(MAP),'-o',str(OUTPUT)]+[str(F) for F in INPUTS],cwd=REPO,capture_output=True,text=True)
    SELF.assertEqual(RESULT.returncode,0,RESULT.stdout+RESULT.stderr)
    if VERIFY:
      SELF.verify_link(OUTPUT,MAP,EXPECT_CONSUMER)
    return OUTPUT,MAP

  def verify_link(SELF, OUTPUT, MAP, EXPECT_CONSUMER=True):
    FINAL = Elf(str(OUTPUT))
    SHOFF = struct.unpack_from('>I',FINAL.D,32)[0]
    ADDRS = {I:struct.unpack_from('>I',FINAL.D,SHOFF+40*I+12)[0] for I in range(len(FINAL.secs))}
    SI, = FINAL.sec_index('.sdata2')
    TI, = FINAL.sec_index('.text')
    SELF.assertEqual(FINAL.sec_bytes(SI),SELF.BIAS)
    SELF.assertNotIn('SEED_PROVIDER',{S['name'] for S in FINAL.syms})
    SELF.assertEqual({F['name'] for F in FINAL.funcs(TI)},{'PROVIDER_ENTRY','fn_80000000'} if EXPECT_CONSUMER else {'PROVIDER_ENTRY'})
    ENTRY, = [F for F in FINAL.funcs(TI) if F['name'] == 'PROVIDER_ENTRY']
    PROVIDER = Elf(str(SELF.PROVIDER))
    PT, = PROVIDER.sec_index('.text')
    PE, = [F for F in PROVIDER.funcs(PT) if F['name'] == 'PROVIDER_ENTRY']
    SELF.assertEqual(FINAL.sec_bytes(TI)[ENTRY['value']-ADDRS[TI]:ENTRY['value']-ADDRS[TI]+ENTRY['size']],PROVIDER.sec_bytes(PT)[PE['value']:PE['value']+PE['size']])
    if not EXPECT_CONSUMER:
      SELF.assertFalse(any(S['size'] and S['name'] in ('.data','.callback_data') for S in FINAL.secs))
      return
    FN, = [F for F in FINAL.funcs(TI) if F['name'] == 'fn_80000000']
    ORIGINAL = Elf(str(SELF.CONSUMER))
    OT, = ORIGINAL.sec_index('.text')
    OF, = ORIGINAL.funcs(OT)
    SELF.assertEqual(FN['size'],OF['size'])
    CODE,MASK = masked(ORIGINAL.sec_bytes(OT),ORIGINAL.rels[OT],0,OF['size'])
    OFFSET = FN['value']-ADDRS[TI]
    SELF.assertTrue(equal_masked(CODE,FINAL.sec_bytes(TI)[OFFSET:OFFSET+FN['size']],MASK))
    DI, = FINAL.sec_index('.data')
    OD, = ORIGINAL.sec_index('.data')
    EXPECTED = bytearray(72)
    for O,K,I,A in ORIGINAL.rels[OD]:
      SELF.assertEqual(K,1)
      struct.pack_into('>I',EXPECTED,O,FN['value']+ORIGINAL.syms[I]['value']+A)
    SELF.assertEqual(FINAL.sec_bytes(DI),EXPECTED)
    CI, = FINAL.sec_index('.callback_data')
    SELF.assertEqual(FINAL.sec_bytes(CI),struct.pack('>I',FN['value']))
    SDA = re.search(r'^\s+_SDA2_BASE_ ([0-9A-Fa-f]+)',MAP.read_text(),re.M)
    SELF.assertIsNotNone(SDA)
    LOAD, = [R for R in FINAL.rels[TI] if R[1] == 109 and FN['value'] <= R[0] < FN['value']+FN['size']]
    WORD = struct.unpack_from('>I',FINAL.sec_bytes(TI),LOAD[0]-ADDRS[TI])[0]
    SELF.assertEqual((WORD>>26,(WORD>>16)&31),(50,2))
    SELF.assertEqual(int(SDA[1],16)+sext16(WORD&0xFFFF),ADDRS[SI])
    HIGH = {}
    for O,K,I,A in ORIGINAL.rels[OT]:
      AT = FN['value']+(O&~3)
      WORD = struct.unpack_from('>I',FINAL.sec_bytes(TI),AT-ADDRS[TI])[0]
      if K == 10:
        DELTA = WORD&0x03FFFFFC
        if DELTA&0x02000000:
          DELTA -= 0x04000000
        SELF.assertEqual(AT+DELTA,SELF.TARGETS[ORIGINAL.syms[I]['name']]+A)
      elif K == 6:
        HIGH[I,A] = (WORD&0xFFFF)<<16
      elif K == 4:
        SELF.assertEqual(ORIGINAL.syms[I]['shndx'],OD)
        SELF.assertEqual(HIGH[I,A]+sext16(WORD&0xFFFF),ADDRS[DI]+ORIGINAL.syms[I]['value']+A)
      else:
        SELF.assertEqual(K,109)

  def test_retained_callback_keeps_nonentry_consumer_and_table_in_both_orders(SELF):
    check_preservation(SELF,SELF.CONSUMER,SELF.IMPORTED,SELF.PROVIDER,SELF.NAME)
    for I,INPUTS in enumerate(([SELF.PROVIDER,SELF.IMPORTED,SELF.CALLBACK],[SELF.CALLBACK,SELF.IMPORTED,SELF.PROVIDER])):
      with SELF.subTest(provider_first=not I):
        SELF.link('positive_'+str(I),INPUTS)

  def test_unretained_callback_strips_consumer_and_table_despite_successful_link(SELF):
    check_preservation(SELF,SELF.CONSUMER,SELF.IMPORTED,SELF.PROVIDER,SELF.NAME)
    E,H,ST,CI,STR = mwcc_aliases.read_object(SELF.CALLBACK)
    INDEX, = [I for I,S in enumerate(E.syms) if S['name'] == 'CALLBACK']
    DATA = bytearray(E.sec_bytes(CI))
    SELF.assertTrue(DATA[44+8*INDEX+5]&8)
    DATA[44+8*INDEX+5] &= ~8
    mwcc_aliases.write_sections(SELF.CALLBACK,E,H,{CI:DATA},SELF.CALLBACK)
    for I,INPUTS in enumerate(([SELF.PROVIDER,SELF.IMPORTED,SELF.CALLBACK],[SELF.CALLBACK,SELF.IMPORTED,SELF.PROVIDER])):
      with SELF.subTest(provider_first=not I):
        SELF.link('dead_callback_'+str(I),INPUTS,False)

  def test_within_function_wrong_jump_target_still_requires_final_data_check(SELF):
    E,H,ST,CI,STR = mwcc_aliases.read_object(SELF.CONSUMER)
    DI, = E.sec_index('.data')
    RI, = [I for I,S in enumerate(E.secs) if S['type'] == 4 and S['info'] == DI]
    DATA = bytearray(E.sec_bytes(RI))
    struct.pack_into('>i',DATA,8,struct.unpack_from('>i',DATA,8)[0]+4)
    BAD = SELF.ROOT/'wrong_jump.o'
    mwcc_aliases.write_sections(SELF.CONSUMER,E,H,{RI:DATA},BAD)
    check_preservation(SELF,BAD,SELF.IMPORTED,SELF.PROVIDER,SELF.NAME)
    for I,INPUTS in enumerate(([SELF.PROVIDER,SELF.IMPORTED,SELF.CALLBACK],[SELF.CALLBACK,SELF.IMPORTED,SELF.PROVIDER])):
      with SELF.subTest(provider_first=not I):
        OUTPUT,MAP = SELF.link('wrong_jump_'+str(I),INPUTS,VERIFY=False)
        with SELF.assertRaises(AssertionError):
          SELF.verify_link(OUTPUT,MAP)


if __name__ == '__main__':
  unittest.main()
