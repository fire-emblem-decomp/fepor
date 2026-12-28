from pathlib import Path
import json
import re
import shlex
import struct
import subprocess
import sys
import tempfile
import unittest
import warnings
import mwcc_aliases as ALIASES
from test_mwcc_bias_import import bias_fixture, pair_fixture
from codeonly import CFLAGS
from elfdol import Elf

REPO = Path(__file__).resolve().parent.parent


class SplitBiasPairTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore',ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='split_bias_')))
    SELF.INPUT,SELF.OUTPUT = SELF.ROOT/'consumer.o',SELF.ROOT/'output.o'
    SELF.PROVIDERS = [SELF.ROOT/'signed.o',SELF.ROOT/'unsigned.o']
    SELF.OBJECTS = [{'name':'lbl_80379AE0','provider':str(SELF.PROVIDERS[0])},{'name':'lbl_80379B78','provider':str(SELF.PROVIDERS[1])}]
    pair_fixture(SELF.INPUT)
    SELF.mutate(SELF.INPUT,SECTION='comment',OFFSET=44+7*8,VALUE=4)
    for INDEX,PROVIDER in enumerate(SELF.PROVIDERS):
      bias_fixture(PROVIDER)
      if INDEX:
        SELF.mutate(PROVIDER,SECTION='.sdata2',OFFSET=4,VALUE=0)
      EXPECTED = '4330000080000000' if not INDEX else '4330000000000000'
      ALIASES.export_aliases(PROVIDER,PROVIDER,[dict(name=SELF.OBJECTS[INDEX]['name'],section='.sdata2',offset=0,bytes=EXPECTED,retain=True)])

  def mutate(SELF,FILE,SECTION=None,OFFSET=0,FORMAT='>I',VALUE=None,HEADER=None):
    E,H,ST,CI,STR = ALIASES.read_object(FILE)
    CONTENTS = {}
    if SECTION:
      INDEX = {'sym':ST,'comment':CI,'strings':STR}.get(SECTION)
      if INDEX is None:
        INDEX, = E.sec_index(SECTION)
      DATA = bytearray(E.sec_bytes(INDEX))
      struct.pack_into(FORMAT,DATA,OFFSET,VALUE)
      CONTENTS[INDEX] = DATA
    if HEADER:
      INDEX,FIELD,VALUE = HEADER
      H[INDEX][FIELD] = VALUE
    ALIASES.write_sections(FILE,E,H,CONTENTS,FILE)

  def operation(SELF):
    ALIASES.import_split_bias_pair(SELF.INPUT,SELF.OUTPUT,SELF.OBJECTS)

  def reject(SELF):
    BEFORE = [FILE.read_bytes() for FILE in [SELF.INPUT]+SELF.PROVIDERS]
    SELF.OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaises(ValueError):
      SELF.operation()
    SELF.assertEqual(BEFORE,[FILE.read_bytes() for FILE in [SELF.INPUT]+SELF.PROVIDERS])
    SELF.assertEqual(SELF.OUTPUT.read_bytes(),b'preserve output')

  def test_exact_metadata_only_transform(SELF):
    E,H,ST,CI,STR = ALIASES.read_object(SELF.INPUT)
    BEFORE = [FILE.read_bytes() for FILE in SELF.PROVIDERS]
    SELF.operation()
    A,AH,AST,ACI,ASTR = ALIASES.read_object(SELF.OUTPUT)
    SELF.assertEqual(E.rels,A.rels)
    SELF.assertEqual(BEFORE,[FILE.read_bytes() for FILE in SELF.PROVIDERS])
    SELF.assertEqual(A.syms[:5]+A.syms[7:],E.syms[:5]+E.syms[7:])
    for INDEX,OBJECT in zip((5,6),SELF.OBJECTS):
      SELF.assertEqual(A.syms[INDEX],dict(E.syms[INDEX],name=OBJECT['name'],bind=2))
    SELF.assertEqual((H[ST][7],AH[AST][7]),(7,5))
    for INDEX in range(len(E.secs)):
      if INDEX not in (ST,STR):
        SELF.assertEqual(E.sec_bytes(INDEX),A.sec_bytes(INDEX))
      SELF.assertEqual(H[INDEX][:4]+H[INDEX][8:],AH[INDEX][:4]+AH[INDEX][8:])

  def test_reverse_pair_maps_independent_owners_in_consumer_order(SELF):
    E,H,ST,CI,STR = ALIASES.read_object(SELF.INPUT)
    SI, = E.sec_index('.sdata2')
    DATA = E.sec_bytes(SI)
    ALIASES.write_sections(SELF.INPUT,E,H,{SI:DATA[8:]+DATA[:8]},SELF.INPUT)
    SELF.OBJECTS.reverse()
    SELF.operation()

  def test_schema_extracts_both_build_dependencies(SELF):
    SELF.assertEqual(ALIASES.bias_providers({'split_bias_pair_import':{'objects':SELF.OBJECTS}}),SELF.PROVIDERS)
    SELF.assertEqual(ALIASES.bias_providers([]),[])
    SELF.assertEqual(ALIASES.bias_providers({'bias_import':SELF.OBJECTS[0]}),[SELF.PROVIDERS[0]])
    for BAD in [{},{'objects':[]},{'objects':SELF.OBJECTS,'extra':1},{'objects':[SELF.OBJECTS[0]]}]:
      with SELF.assertRaises(ValueError):
        ALIASES.bias_providers({'split_bias_pair_import':BAD})

  def test_names_paths_arity_and_mixed_profiles_reject(SELF):
    ORIGINAL = SELF.OBJECTS
    for OBJECTS in [ORIGINAL[:1],ORIGINAL+ORIGINAL, [ORIGINAL[0],ORIGINAL[0]], [ORIGINAL[0],dict(ORIGINAL[1],provider=ORIGINAL[0]['provider'])], [dict(ORIGINAL[0],name='bad'),ORIGINAL[1]], [dict(ORIGINAL[0],extra=1),ORIGINAL[1]]]:
      SELF.OBJECTS = OBJECTS
      SELF.reject()
    SELF.OBJECTS = ORIGINAL
    with SELF.assertRaises(ValueError):
      ALIASES.bias_providers({'split_bias_pair_import':{'objects':ORIGINAL},'bias_import':ORIGINAL[0]})

  def test_provider_must_not_be_input_or_output(SELF):
    ORIGINAL = SELF.OBJECTS
    for PATH in (SELF.INPUT,SELF.OUTPUT):
      SELF.OBJECTS = [dict(ORIGINAL[0],provider=str(PATH)),ORIGINAL[1]]
      SELF.reject()

  def test_swapped_owners_reject_even_when_both_valid(SELF):
    SELF.OBJECTS.reverse()
    SELF.reject()

  def test_optimized_cli_rejects_bad_second_provider_atomically(SELF):
    SELF.mutate(SELF.PROVIDERS[1],SECTION='comment',OFFSET=44+6*8+4,VALUE=0)
    MANIFEST = SELF.ROOT/'manifest.json'
    MANIFEST.write_text(json.dumps({'split_bias_pair_import':{'objects':SELF.OBJECTS}}))
    BEFORE = SELF.INPUT.read_bytes()
    RUN = subprocess.run([sys.executable,'-B','-O',ALIASES.__file__,str(SELF.INPUT),str(MANIFEST)],capture_output=True,text=True)
    SELF.assertNotEqual(RUN.returncode,0)
    SELF.assertIn('explicitly retained',RUN.stderr)
    SELF.assertEqual(SELF.INPUT.read_bytes(),BEFORE)

  def test_cli_dispatches_split_operation_in_place(SELF):
    MANIFEST = SELF.ROOT/'manifest.json'
    MANIFEST.write_text(json.dumps({'split_bias_pair_import':{'objects':SELF.OBJECTS}}))
    RUN = subprocess.run([sys.executable,'-B',ALIASES.__file__,str(SELF.INPUT),str(MANIFEST)],capture_output=True,text=True)
    SELF.assertEqual(RUN.returncode,0,RUN.stderr)
    E,H,ST,CI,STR = ALIASES.read_object(SELF.INPUT)
    SELF.assertEqual([E.syms[I]['bind'] for I in (5,6)],[2,2])


MUTATIONS = {
  'consumer_extra_allocated':(None,dict(HEADER=(4,2,2))),
  'consumer_section_size':(None,dict(HEADER=(2,5,8))),
  'consumer_section_alignment':(None,dict(HEADER=(2,8,4))),
  'consumer_section_flags':(None,dict(HEADER=(2,2,6))),
  'consumer_section_record':(None,dict(SECTION='comment',OFFSET=44+2*8,VALUE=4)),
  'consumer_payload':(None,dict(SECTION='.sdata2',OFFSET=4,VALUE=0)),
  'consumer_partial_object':(None,dict(SECTION='sym',OFFSET=5*16+8,VALUE=4)),
  'consumer_overlap':(None,dict(SECTION='sym',OFFSET=6*16+4,VALUE=4)),
  'consumer_object_alignment':(None,dict(SECTION='comment',OFFSET=44+5*8,VALUE=4)),
  'consumer_object_retention':(None,dict(SECTION='comment',OFFSET=44+6*8+4,VALUE=0x80000)),
  'consumer_object_visibility':(None,dict(SECTION='sym',OFFSET=5*16+13,FORMAT='>B',VALUE=2)),
  'consumer_object_bind':(None,dict(SECTION='sym',OFFSET=5*16+12,FORMAT='>B',VALUE=0x11)),
  'consumer_first_global':(None,dict(HEADER=(5,7,6))),
  'consumer_function_extent':(None,dict(SECTION='sym',OFFSET=7*16+8,VALUE=4)),
  'consumer_function_retention':(None,dict(SECTION='comment',OFFSET=44+7*8+4,VALUE=0x80000)),
  'consumer_single_load':(None,dict(SECTION='.text',OFFSET=4,VALUE=0xC0200000)),
  'consumer_wrong_base':(None,dict(SECTION='.text',OFFSET=0,VALUE=0xC82D0000)),
  'consumer_nonzero_displacement':(None,dict(SECTION='.text',OFFSET=0,VALUE=0xC8200004)),
  'consumer_addr32_escape':(None,dict(SECTION='.rela.text',OFFSET=4,VALUE=5<<8|1)),
  'consumer_interior':(None,dict(SECTION='.rela.text',OFFSET=8,FORMAT='>i',VALUE=4)),
  'consumer_section_escape':(None,dict(SECTION='.rela.text',OFFSET=4,VALUE=2<<8|109)),
  'consumer_unknown_symbol':(None,dict(SECTION='.rela.text',OFFSET=4,VALUE=999<<8|109)),
  'consumer_duplicate_field':(None,dict(SECTION='.rela.text',OFFSET=12,VALUE=0)),
  'consumer_outside_text':(None,dict(SECTION='.rela.text',OFFSET=0,VALUE=8)),
  'provider_wrong_bytes':(0,dict(SECTION='.sdata2',OFFSET=4,VALUE=0)),
  'provider_unretained':(1,dict(SECTION='comment',OFFSET=44+6*8+4,VALUE=0)),
  'provider_object_size':(0,dict(SECTION='sym',OFFSET=6*16+8,VALUE=4)),
  'provider_weak_alias':(1,dict(SECTION='sym',OFFSET=9*16+12,FORMAT='>B',VALUE=0x23)),
  'provider_alias_alignment':(0,dict(SECTION='comment',OFFSET=44+9*8,VALUE=4)),
  'provider_alias_offset':(0,dict(SECTION='sym',OFFSET=9*16+4,VALUE=4)),
  'provider_alias_size':(1,dict(SECTION='sym',OFFSET=9*16+8,VALUE=8)),
  'provider_alias_visibility':(1,dict(SECTION='sym',OFFSET=9*16+13,FORMAT='>B',VALUE=2)),
  'provider_section_size':(0,dict(HEADER=(2,5,16))),
  'provider_section_flags':(0,dict(HEADER=(2,2,6))),
  'provider_section_alignment':(1,dict(HEADER=(2,8,4))),
  'provider_object_global':(0,dict(SECTION='sym',OFFSET=6*16+12,FORMAT='>B',VALUE=0x11)),
}


def negative(PROVIDER,CHANGE):
  def test(SELF):
    SELF.mutate(SELF.INPUT if PROVIDER is None else SELF.PROVIDERS[PROVIDER],**CHANGE)
    SELF.reject()
  return test


for NAME,(PROVIDER,CHANGE) in MUTATIONS.items():
  setattr(SplitBiasPairTests,'test_reject_'+NAME,negative(PROVIDER,CHANGE))


@unittest.skipUnless(all((REPO/NAME).is_file() for NAME in ('build/tools/wibo','build/compilers/GC/2.7/mwcceppc.exe','build/compilers/GC/2.7/mwldeppc.exe')),'stock compiler tools unavailable')
class StockSplitBiasPairTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore',ResourceWarning)
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='stock_split_bias_')))

  def compile(SELF,NAME,SOURCE):
    FILE = SELF.ROOT/(NAME+'.c')
    OBJECT = FILE.with_suffix('.o')
    FILE.write_text(SOURCE)
    RUN = subprocess.run(['build/tools/wibo','build/compilers/GC/2.7/mwcceppc.exe']+shlex.split(CFLAGS)+['-c',str(FILE),'-o',str(OBJECT)],cwd=REPO,capture_output=True,text=True)
    SELF.assertEqual(RUN.returncode,0,RUN.stdout+RUN.stderr)
    return OBJECT

  def test_both_pair_orders_and_six_link_orders_keep_two_separated_native_biases(SELF):
    PROVIDERS = []
    SPECS = [('signed','s32','lbl_80379AE0','4330000080000000'),('unsigned','u32','lbl_80379B78','4330000000000000')]
    for LABEL,TYPE,NAME,BYTES in SPECS:
      FILE = SELF.compile(LABEL,'#include "m2c/m2c_prelude.h"\n#pragma force_active off\nf32 SEED_'+LABEL.upper()+'('+TYPE+' VALUE) { return (f32)VALUE; }\n')
      ALIASES.export_aliases(FILE,FILE,[dict(name=NAME,section='.sdata2',offset=0,bytes=BYTES,retain=True)])
      PROVIDERS.append(FILE)
    GAP = SELF.compile('gap','''#include "m2c/m2c_prelude.h"
#pragma force_active on
__declspec(section ".sdata2") static const f64 KEEP_GAP[4] = {1.125, 2.25, 3.5, 4.75};
''')
    LCF = SELF.ROOT/'fixture.lcf'
    LCF.write_text('''MEMORY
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
  USE_PAIR
}
''')
    EXPECTED_BYTES = {NAME:bytes.fromhex(BYTES) for LABEL,TYPE,NAME,BYTES in SPECS}
    SEEN_ORDERS = set()
    for CASE,(FIRST_TYPE,SECOND_TYPE) in enumerate((('s32','u32'),('u32','s32'))):
      CONSUMER = SELF.compile('consumer'+str(CASE),'#include "m2c/m2c_prelude.h"\n#pragma force_active off\nf32 USE_PAIR('+FIRST_TYPE+' A,'+SECOND_TYPE+' B) { return (f32)A+(f32)B; }\n')
      RAW = Elf(CONSUMER)
      SI, = RAW.sec_index('.sdata2')
      TI, = RAW.sec_index('.text')
      DATA = RAW.sec_bytes(SI)
      SELF.assertEqual(len(DATA),16)
      SEEN_ORDERS.add(DATA)
      OBJECTS = []
      for OFFSET in (0,8):
        MATCHES = [INDEX for INDEX,SPEC in enumerate(SPECS) if bytes.fromhex(SPEC[3])==DATA[OFFSET:OFFSET+8]]
        INDEX, = MATCHES
        OBJECTS.append({'name':SPECS[INDEX][2],'provider':str(PROVIDERS[INDEX])})
      IMPORTED = SELF.ROOT/('imported'+str(CASE)+'.o')
      ALIASES.import_split_bias_pair(CONSUMER,IMPORTED,OBJECTS)
      SHARED = Elf(IMPORTED)
      SELF.assertEqual(RAW.rels,SHARED.rels)
      for INDEX,SECTION in enumerate(RAW.secs):
        if SECTION['name'] not in ('.symtab','.strtab'):
          SELF.assertEqual(RAW.sec_bytes(INDEX),SHARED.sec_bytes(INDEX))
      SIGNED,UNSIGNED = PROVIDERS
      ORDERS = [[SIGNED,GAP,UNSIGNED,IMPORTED],[UNSIGNED,GAP,SIGNED,IMPORTED],[IMPORTED,SIGNED,GAP,UNSIGNED],[IMPORTED,UNSIGNED,GAP,SIGNED],[SIGNED,IMPORTED,GAP,UNSIGNED],[UNSIGNED,IMPORTED,GAP,SIGNED]]
      for NUMBER,INPUTS in enumerate(ORDERS):
        OUTPUT = SELF.ROOT/('linked'+str(CASE)+'_'+str(NUMBER)+'.elf')
        MAP = OUTPUT.with_suffix('.map')
        RUN = subprocess.run(['build/tools/wibo','build/compilers/GC/2.7/mwldeppc.exe','-fp','hardware','-nodefaults','-main','USE_PAIR','-lcf',str(LCF),'-map',str(MAP),'-o',str(OUTPUT)]+[str(FILE) for FILE in INPUTS],cwd=REPO,capture_output=True,text=True)
        SELF.assertEqual(RUN.returncode,0,RUN.stdout+RUN.stderr)
        FINAL = Elf(OUTPUT)
        SHOFF = struct.unpack_from('>I',FINAL.D,32)[0]
        BASES = {INDEX:struct.unpack_from('>I',FINAL.D,SHOFF+40*INDEX+12)[0] for INDEX in range(len(FINAL.secs))}
        DI, = FINAL.sec_index('.sdata2')
        FTI, = FINAL.sec_index('.text')
        SYMBOLS = {S['name']:S['value'] for S in FINAL.syms if S['shndx'] != 0}
        ALIAS_ROWS = re.findall(r'^\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+1\s+(lbl_[0-9A-F]{8})\s',MAP.read_text(),re.M)
        SELF.assertEqual(len(ALIAS_ROWS),2)
        for SIZE,ADDRESS,NAME in ALIAS_ROWS:
          SELF.assertEqual(int(SIZE,16),8)
          SYMBOLS[NAME] = int(ADDRESS,16)
        SELF.assertEqual(FINAL.secs[DI]['size'],48)
        SELF.assertIn(SPECS[0][2],SYMBOLS)
        SELF.assertEqual(abs(SYMBOLS[SPECS[0][2]]-SYMBOLS[SPECS[1][2]]),40)
        for NAME,BYTES in EXPECTED_BYTES.items():
          OFFSET = SYMBOLS[NAME]-BASES[DI]
          SELF.assertEqual(FINAL.sec_bytes(DI)[OFFSET:OFFSET+8],BYTES)
        SDA2 = int(re.search(r'^\s+_SDA2_BASE_ ([0-9A-Fa-f]+)',MAP.read_text(),re.M)[1],16)
        CODE = bytearray(RAW.sec_bytes(TI))
        for OFFSET,KIND,INDEX,ADDEND in SHARED.rels[TI]:
          SELF.assertEqual(KIND,109)
          NAME = SHARED.syms[INDEX]['name']
          TARGET = SYMBOLS[NAME]+ADDEND
          SELF.assertTrue(-0x8000<=TARGET-SDA2<0x8000)
          WORD = int.from_bytes(CODE[OFFSET:OFFSET+4],'big')
          SELF.assertEqual(WORD>>26,50)
          CODE[OFFSET:OFFSET+4] = (WORD&~0x1FFFFF|2<<16|(TARGET-SDA2)&0xFFFF).to_bytes(4,'big')
        ROOT, = [S for S in FINAL.syms if S['name']=='USE_PAIR']
        START = ROOT['value']-BASES[FTI]
        SELF.assertEqual(FINAL.sec_bytes(FTI)[START:START+ROOT['size']],CODE)
        SELF.assertEqual(len(FINAL.sec_bytes(FTI)),len(CODE))
        SELF.assertFalse({'SEED_SIGNED','SEED_UNSIGNED'}&set(SYMBOLS))
    SELF.assertEqual(len(SEEN_ORDERS),2)
