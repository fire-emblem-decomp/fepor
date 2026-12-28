from pathlib import Path
import re,struct,sys,tempfile,unittest,warnings
REPO=next(P for P in Path(__file__).resolve().parents if (P/'tools/mwcc_aliases.py').is_file())
sys.path[:0]=[str(REPO/'tools'),str(REPO/'tools/libsync')]
import mwcc_aliases
import test_stock_mwcc_bias_import as STOCK
from elfdol import Elf,equal_masked,masked


@unittest.skipUnless(all((REPO/P).is_file() for P in ['build/tools/wibo','build/compilers/GC/2.7/mwcceppc.exe','build/compilers/GC/2.7/mwldeppc.exe']),'stock compiler tools unavailable')
class StockLargerReversePairTests(unittest.TestCase):
  compile=STOCK.StockBiasImportTests.compile
  link=STOCK.StockBiasImportTests.link

  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings());warnings.simplefilter('ignore',ResourceWarning)
    SELF.ROOT=Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='mwcc_reverse_large_')))
    SELF.UNSIGNED=bytes.fromhex('4330000000000000');SELF.SIGNED=bytes.fromhex('4330000080000000');SELF.BIAS=SELF.UNSIGNED+SELF.SIGNED
    SELF.NAMES=['lbl_80379238','lbl_80379240'];SELF.INPUT=SELF.ROOT/'consumer.o';SELF.OUTPUT=SELF.ROOT/'imported.o'
    SELF.CONSUMER=SELF.compile('consumer','''#include "m2c/m2c_prelude.h"
#pragma force_active off
f32 SEED_CONSUMER_U(u32 VALUE) { return (f32)VALUE; }
f32 SEED_CONSUMER_S(s32 VALUE) { return (f32)VALUE; }
#pragma force_active on
void USE_BIAS(f32 *OUT, u32 U, s32 S) {
  OUT[0] = (f32)U;
  OUT[1] = (f32)S;
}
''')
    SELF.INPUT=SELF.CONSUMER;SELF.CONSUMER_BYTES=SELF.INPUT.read_bytes();SELF.provider()
    SELF.LCF=SELF.ROOT/'fixture.lcf';SELF.LCF.write_text('''MEMORY { code : origin = 0x80003100 }
SECTIONS { GROUP: { .text ALIGN(4):{} .sdata2 ALIGN(8):{} } > code }
FORCEACTIVE { USE_BIAS }
''')

  def provider(SELF,SHAPE='native'):
    PREFIX='f32 SEED_PROVIDER_ZERO(void) { return 0.0f; }\nf32 SEED_PROVIDER_ONE(void) { return 1.0f; }\n'
    U='f32 SEED_PROVIDER_U(u32 VALUE) { return (f32)VALUE; }\n';S='f32 SEED_PROVIDER_S(s32 VALUE) { return (f32)VALUE; }\n'
    TAIL='f32 SEED_PROVIDER_255(void) { return 255.0f; }\nf32 SEED_PROVIDER_NEG1(void) { return -1.0f; }\n'
    if SHAPE=='legacy_reverse':SOURCE=U+S;POOL=SELF.BIAS
    elif SHAPE=='forward':SOURCE=PREFIX+S+U+TAIL;POOL=bytes.fromhex('000000003f800000')+SELF.SIGNED+SELF.UNSIGNED+bytes.fromhex('437f0000bf800000')
    elif SHAPE=='noncontiguous':SOURCE=PREFIX+U+'f32 SEED_PROVIDER_GAP(void) { return 3.0f; }\n'+S+TAIL;POOL=bytes.fromhex('000000003f800000')+SELF.UNSIGNED+bytes.fromhex('4040000000000000')+SELF.SIGNED+bytes.fromhex('437f0000bf800000')
    else:SOURCE=PREFIX+U+S+TAIL;POOL=bytes.fromhex('000000003f800000')+SELF.BIAS+bytes.fromhex('437f0000bf800000')
    SELF.PROVIDER=SELF.compile('provider_'+SHAPE,'#include "m2c/m2c_prelude.h"\n#pragma force_active off\n'+SOURCE,POOL)
    E=Elf(SELF.PROVIDER);SI,=E.sec_index('.sdata2');ALIASES=[]
    for I,V in enumerate(S for S in E.syms if S['type']==1 and S['shndx']==SI):
      CONTENT=POOL[V['value']:V['value']+V['size']]
      NAME=SELF.NAMES[0]if CONTENT==SELF.UNSIGNED else SELF.NAMES[1]if CONTENT==SELF.SIGNED else 'FIXTURE_CONSTANT_'+str(I)
      ALIASES.append(dict(name=NAME,section='.sdata2',offset=V['value'],bytes=CONTENT.hex(),retain=True))
    SELF.ALIASED=SELF.ROOT/('aliased_'+SHAPE+'.o');mwcc_aliases.export_aliases(SELF.PROVIDER,SELF.ALIASED,ALIASES);SELF.POOL=POOL

  def rewrite(SELF,PATH,SECTION,CHANGE):
    E,H,ST,CI,STR=mwcc_aliases.read_object(PATH);SI,=E.sec_index(SECTION);DATA=bytearray(E.sec_bytes(SI));CHANGE(E,H,ST,CI,DATA)
    mwcc_aliases.write_sections(PATH,E,[list(R)for R in H],{SI:DATA},PATH)
    AFTER=Elf(PATH)
    for I in range(len(E.secs)):
      SELF.assertEqual(AFTER.sec_bytes(I),DATA if I==SI else E.sec_bytes(I))

  def reject(SELF,NAMES=None,MESSAGE=None):
    BEFORE=SELF.INPUT.read_bytes();OWNER=SELF.ALIASED.read_bytes();SELF.OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaisesRegex(ValueError,MESSAGE or ".*"):mwcc_aliases.import_biases(SELF.INPUT,SELF.OUTPUT,NAMES or SELF.NAMES,SELF.ALIASED)
    SELF.assertEqual(SELF.OUTPUT.read_bytes(),b'preserve output');SELF.assertEqual(SELF.INPUT.read_bytes(),BEFORE);SELF.assertEqual(SELF.ALIASED.read_bytes(),OWNER)

  def import_pair(SELF):
    OWNER=SELF.ALIASED.read_bytes();mwcc_aliases.import_biases(SELF.INPUT,SELF.OUTPUT,SELF.NAMES,SELF.ALIASED);SELF.assertEqual(SELF.ALIASED.read_bytes(),OWNER)

  def test_reverse_pair_both_orders_preserve_code_one_pool_and_stripped_seeds(SELF):
    SELF.import_pair();BEFORE=Elf(SELF.INPUT);AFTER=Elf(SELF.OUTPUT);SI,=BEFORE.sec_index('.sdata2');ST,=[I for I,S in enumerate(BEFORE.secs)if S['type']==2]
    CONSTANTS=[I for I,S in enumerate(BEFORE.syms)if S['type']==1 and S['shndx']==SI];SELF.assertEqual(CONSTANTS,[BEFORE.secs[ST]['info']-2,BEFORE.secs[ST]['info']-1])
    SELF.assertEqual(AFTER.rels,BEFORE.rels);SELF.assertEqual(AFTER.secs[ST]['info'],CONSTANTS[0])
    for I,(A,B) in enumerate(zip(BEFORE.syms,AFTER.syms)):SELF.assertEqual(B,dict(A,name=SELF.NAMES[CONSTANTS.index(I)],bind=2)if I in CONSTANTS else A)
    for I,SECTION in enumerate(BEFORE.secs):
      if SECTION['name']not in ['.strtab','.symtab']:SELF.assertEqual(AFTER.sec_bytes(I),BEFORE.sec_bytes(I))
    TI,=BEFORE.sec_index('.text');FN,=[F for F in BEFORE.funcs(TI)if F['name']=='USE_BIAS'];CODE,MASK=masked(BEFORE.sec_bytes(TI),BEFORE.rels[TI],FN['value'],FN['size'])
    RESULTS=[]
    for I,INPUTS in enumerate([[SELF.ALIASED,SELF.OUTPUT],[SELF.OUTPUT,SELF.ALIASED]]):
      RESULT=SELF.link('positive_'+str(I),INPUTS,SELF.POOL,(8,16));SELF.assertTrue(equal_masked(CODE,RESULT[0],MASK));RESULTS.append(RESULT)
      FINAL=Elf(SELF.ROOT/('positive_'+str(I)+'.elf'));FS,=FINAL.sec_index('.sdata2');SELF.assertEqual(len([S for S in FINAL.syms if S['type']==1 and S['shndx']==FS]),6)
      SELF.assertFalse(any(S['name'].startswith('SEED_')for S in FINAL.syms))
    SELF.assertEqual(RESULTS[0],RESULTS[1])

  def test_selected_biases_require_retention_even_when_forced_function_loads_them(SELF):
    ORIGINAL=SELF.ALIASED.read_bytes()
    for VALUE,NAME in [(8,'SEED_PROVIDER_U'),(16,'SEED_PROVIDER_S')]:
      with SELF.subTest(offset=VALUE):
        SELF.ALIASED.write_bytes(ORIGINAL)
        def CHANGE(E,H,ST,CI,B):
          SI,=E.sec_index('.sdata2');I,=[I for I,S in enumerate(E.syms)if S['type']==1 and S['shndx']==SI and S['value']==VALUE];ROOT,=[I for I,S in enumerate(E.syms)if S['name']==NAME];B[44+8*I+5]=0;B[44+8*ROOT+5]=8
        SELF.rewrite(SELF.ALIASED,'.comment',CHANGE);SELF.reject(MESSAGE='must be retained')

  def test_noncontiguous_reverse_and_reversed_names_reject(SELF):
    SELF.provider('noncontiguous');SELF.reject(MESSAGE='contiguous');SELF.provider();SELF.reject(list(reversed(SELF.NAMES)),MESSAGE='matching8')

  def test_legacy_exact16_reverse_remains_unsupported(SELF):
    SELF.provider('legacy_reverse');SELF.reject()

  def test_dead_prefix_rejects_before_still_linking_shifted_pool(SELF):
    SELF.import_pair();BEFORE=SELF.link('live_prefix',[SELF.ALIASED,SELF.OUTPUT],SELF.POOL,(8,16))
    def CHANGE(E,H,ST,CI,B):
      SI,=E.sec_index('.sdata2')
      for I,S in enumerate(E.syms):
        if S['type']==1 and S['shndx']==SI and S['value']in [0,4]:B[44+8*I+5]=0
    SELF.rewrite(SELF.ALIASED,'.comment',CHANGE);IMPORTED=SELF.OUTPUT.read_bytes();SELF.reject(MESSAGE='lacks retention/forced direct load');SELF.OUTPUT.write_bytes(IMPORTED)
    for I,INPUTS in enumerate([[SELF.ALIASED,SELF.OUTPUT],[SELF.OUTPUT,SELF.ALIASED]]):
      AFTER=SELF.link('dead_prefix_'+str(I),INPUTS,SELF.POOL[8:],(0,8));SELF.assertNotEqual(AFTER[2],BEFORE[2]+8)

  def test_existing_consumer_section_record_and_final_local_guards_remain(SELF):
    for CASE in ['section_force','object_force','local_suffix','wrong_kind']:
      with SELF.subTest(case=CASE):
        SELF.INPUT.write_bytes(SELF.CONSUMER_BYTES)
        def CHANGE(E,H,ST,CI,B):
          SI,=E.sec_index('.sdata2')
          if CASE=='local_suffix':H[ST][7]+=1
          elif CASE=='wrong_kind':
            TI,=E.sec_index('.text');J,R=next((J,R)for J,R in enumerate(E.rels[TI])if E.syms[R[2]]['shndx']==SI);struct.pack_into('>I',B,12*J+4,(R[2]<<8)|4)
          else:
            I=next(I for I,S in enumerate(E.syms)if S['shndx']==SI and S['type']==(3 if CASE=='section_force' else 1));B[44+8*I+5]=8
        SECTION='.symtab'if CASE=='local_suffix'else'.rela.text'if CASE=='wrong_kind'else'.comment'
        SELF.rewrite(SELF.INPUT,SECTION,CHANGE);SELF.reject(MESSAGE={'section_force':'consumer bias section symbol','object_force':'ordinary unforced anonymous','local_suffix':'final local symbols','wrong_kind':'unsupported reference'}[CASE])


  def test_extra_runtime_data_is_not_allowed_for_reverse_pair(SELF):
    SOURCE=SELF.INPUT.with_suffix('.c').read_text()+'\n#pragma force_active on\nu32 EXTRA_DATA[3] = {1, 2, 3};\n'
    SELF.INPUT=SELF.compile('consumer_with_data',SOURCE)
    E=Elf(SELF.INPUT);DI,=E.sec_index('.data');SELF.assertEqual(E.secs[DI]['size'],12)
    SELF.reject(MESSAGE='unsupported runtime sections')


if __name__=='__main__':unittest.main()
