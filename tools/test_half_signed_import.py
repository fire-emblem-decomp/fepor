from pathlib import Path as PATH
import json as JSON
import struct as STRUCT
import subprocess as SUBPROCESS
import sys as SYS
import tempfile as TEMPFILE
import unittest as UNITTEST
import warnings as WARNINGS
REPO = next(P for P in PATH(__file__).resolve().parents if (P/'tools/mwcc_aliases.py').is_file())
SYS.path[:0] = [str(REPO/'tools'),str(REPO/'tools/libsync')]
import mwcc_aliases as ALIASES
from elfdol import Elf as ELF
from test_mwcc_aliases import fixture as FIXTURE
from test_mwcc_bias_import import pair_fixture as PAIR_FIXTURE,bias_fixture as BIAS_FIXTURE
import test_zero_signed_import as ZERO_TESTS


class HalfSignedImportTests(UNITTEST.TestCase):
  rewrite = ZERO_TESTS.ZeroSignedImportTests.rewrite
  symbol = ZERO_TESTS.ZeroSignedImportTests.symbol
  record = ZERO_TESTS.ZeroSignedImportTests.record

  def setUp(SELF):
    SELF.enterContext(WARNINGS.catch_warnings())
    WARNINGS.simplefilter('ignore',ResourceWarning)
    SELF.ROOT = PATH(SELF.enterContext(TEMPFILE.TemporaryDirectory(prefix='half_signed_')))
    SELF.INPUT = SELF.ROOT/'consumer.o'
    SELF.PROVIDER = SELF.ROOT/'provider.o'
    SELF.OUTPUT = SELF.ROOT/'output.o'
    SELF.HALF,SELF.BIAS = 'lbl_803771E0','lbl_803771E8'
    PAIR_FIXTURE(SELF.INPUT)
    E,H,ST,CI,STR = ALIASES.read_object(SELF.INPUT)
    SI, = E.sec_index('.sdata2');TI, = E.sec_index('.text')
    SYMBOLS = bytearray(E.sec_bytes(ST));COMMENT = bytearray(E.sec_bytes(CI))
    STRUCT.pack_into('>I',SYMBOLS,5*16+8,4)
    STRUCT.pack_into('>II',COMMENT,44+5*8,4,0)
    ALIASES.write_sections(SELF.INPUT,E,H,{ST:SYMBOLS,CI:COMMENT,SI:bytes.fromhex('3f000000000000004330000080000000'),TI:bytes.fromhex('c0200000c8400000')},SELF.INPUT)
    FIXTURE(SELF.PROVIDER)
    E,H,ST,CI,STR = ALIASES.read_object(SELF.PROVIDER)
    SI, = E.sec_index('.sdata2')
    ALIASES.write_sections(SELF.PROVIDER,E,H,{SI:bytes.fromhex('3f0000000000000043300000800000004330000000000000')},SELF.PROVIDER)
    ALIASES.export_aliases(SELF.PROVIDER,SELF.PROVIDER,[
      dict(name=SELF.HALF,section='.sdata2',offset=0,bytes='3f000000',retain=True),
      dict(name='ZERO',section='.sdata2',offset=4,bytes='00000000',retain=True),
      dict(name=SELF.BIAS,section='.sdata2',offset=8,bytes='4330000080000000',retain=True),
      dict(name='UNSIGNED',section='.sdata2',offset=16,bytes='4330000000000000',retain=True)])
    SELF.ORIGINAL_INPUT = SELF.INPUT.read_bytes()
    SELF.ORIGINAL_PROVIDER = SELF.PROVIDER.read_bytes()

  def invoke(SELF):
    SELF.assertTrue(callable(getattr(ALIASES,'import_half_signed',None)),'half/signed profile missing')
    ALIASES.import_half_signed(SELF.INPUT,SELF.OUTPUT,SELF.HALF,SELF.BIAS,SELF.PROVIDER)

  def reject(SELF):
    INPUT,PROVIDER = SELF.INPUT.read_bytes(),SELF.PROVIDER.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserve output')
    with SELF.assertRaises(ValueError):SELF.invoke()
    SELF.assertEqual(SELF.OUTPUT.read_bytes(),b'preserve output')
    SELF.assertEqual(SELF.INPUT.read_bytes(),INPUT)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(),PROVIDER)

  def alias_index(SELF,NAME):
    E,H,ST,CI,STR = ALIASES.read_object(SELF.PROVIDER)
    I, = [I for I,S in enumerate(E.syms) if S['name']==NAME]
    return I

  def test_import_preserves_runtime_records_indices_and_provider(SELF):
    SELF.invoke()
    B,A = ELF(SELF.INPUT),ELF(SELF.OUTPUT)
    EXPECTED = [dict(S) for S in B.syms]
    EXPECTED[5].update(name=SELF.HALF,bind=2);EXPECTED[6].update(name=SELF.BIAS,bind=2)
    SELF.assertEqual(A.syms,EXPECTED);SELF.assertEqual(A.rels,B.rels)
    ST, = [I for I,S in enumerate(B.secs) if S['type']==2]
    SELF.assertEqual((B.secs[ST]['info'],A.secs[ST]['info']),(7,5))
    for I,S in enumerate(B.secs):
      if S['name'] not in ('.symtab','.strtab'):SELF.assertEqual(A.sec_bytes(I),B.sec_bytes(I))
    SELF.assertEqual(SELF.INPUT.read_bytes(),SELF.ORIGINAL_INPUT)
    SELF.assertEqual(SELF.PROVIDER.read_bytes(),SELF.ORIGINAL_PROVIDER)

  def test_half_bias_gap_and_extent_reject_atomically(SELF):
    for OFFSET in [0,3,4,7,8,15,16]:
      with SELF.subTest(offset=OFFSET):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E,H,ST,CI):
          I, = E.sec_index('.sdata2');B = bytearray(E.sec_bytes(I))
          if OFFSET==16:B.append(0)
          else:B[OFFSET]^=1
          return {I:B}
        SELF.rewrite(SELF.INPUT,CHANGE);SELF.reject()

  def test_consumer_storage_must_be_local_anonymous_exact_and_final(SELF):
    for I,F,V in [(5,'info',0x11),(5,'info',0x21),(6,'info',0x21),(5,'size',8),(5,'value',4),(6,'value',4),(6,'size',4),(7,'info',2)]:
      with SELF.subTest(index=I,field=F,value=V):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT);SELF.symbol(SELF.INPUT,I,F,V);SELF.reject()

  def test_object_and_section_records_require_exact_ordinary_metadata(SELF):
    for I,A,F in [(5,4,0x80000),(6,8,0x80000),(5,8,0),(6,4,0),(2,4,0),(2,8,0x80000),(5,4,1),(6,8,1)]:
      with SELF.subTest(index=I,align=A,flags=F):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT);SELF.record(SELF.INPUT,I,A,F);SELF.reject()

  def test_consumer_section_types_flags_alignment_order_and_extra_runtime(SELF):
    for CASE in ['type','flags','align','texttype','textflags','textalign','order','extra','extraobject','textobject']:
      with SELF.subTest(case=CASE):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E,H,ST,CI):
          SI, = E.sec_index('.sdata2');TI, = E.sec_index('.text')
          if CASE=='type':H[SI][1]=8
          elif CASE=='flags':H[SI][2]=6
          elif CASE=='align':H[SI][8]=4
          elif CASE=='texttype':H[TI][1]=8
          elif CASE=='textflags':H[TI][2]=2
          elif CASE=='textalign':H[TI][8]=8
          elif CASE=='order':H[ST][7]=6
          elif CASE in ['extraobject','textobject']:
            B=bytearray(E.sec_bytes(ST));STRUCT.pack_into('>IIBBH',B,3*16+4,4,4,1,0,SI if CASE=='extraobject' else TI);return {ST:B}
          else:H[CI][2]|=2
          return {}
        SELF.rewrite(SELF.INPUT,CHANGE);SELF.reject()

  def test_typed_direct_zero_addend_loads_and_exclusive_section_references(SELF):
    for O,W,K,I,A in [(0,0xc8200000,109,5,0),(4,0xc0400000,109,6,0),(0,0xc0200000,4,5,0),(0,0xc0200000,109,2,0),(0,0xc0200000,109,5,4),(4,0xc8400000,109,6,4),(0,0xc0210000,109,5,0),(0,0xc0200004,109,5,0),(0,0x90200000,109,5,0),(2,0xc0200000,109,5,0),(8,0xc0200000,109,5,0)]:
      with SELF.subTest(offset=O,word=W,kind=K,index=I,addend=A):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E,H,ST,CI):
          T, = E.sec_index('.text');RI, = [I for I,S in enumerate(E.secs) if S['type']==4]
          B = bytearray(E.sec_bytes(T));STRUCT.pack_into('>I',B,0 if O!=4 else 4,W)
          R = bytearray(E.sec_bytes(RI));STRUCT.pack_into('>IIi',R,0 if O!=4 else 12,O,I<<8|K,A)
          return {T:B,RI:R}
        SELF.rewrite(SELF.INPUT,CHANGE);SELF.reject()

  def test_both_objects_need_observed_loads(SELF):
    for INDEX in [5,6]:
      with SELF.subTest(index=INDEX):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E,H,ST,CI):
          RI, = [I for I,S in enumerate(E.secs) if S['type']==4]
          ROWS=[R for R in E.rels[E.sec_index('.text')[0]] if R[2]!=INDEX]
          return {RI:b''.join(STRUCT.pack('>IIi',O,I<<8|K,A) for O,K,I,A in ROWS)}
        SELF.rewrite(SELF.INPUT,CHANGE);SELF.reject()

  def test_base2_zero_immediate_loads_are_valid(SELF):
    def CHANGE(E,H,ST,CI):
      T, = E.sec_index('.text');return {T:bytes.fromhex('c0220000c8420000')}
    SELF.rewrite(SELF.INPUT,CHANGE);SELF.invoke()

  def test_nontext_reference_and_constant_relocation_reject(SELF):
    for DEST in ['.comment','.sdata2']:
      with SELF.subTest(destination=DEST):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E,H,ST,CI):
          RI, = [I for I,S in enumerate(E.secs) if S['type']==4];H[RI][7]=E.sec_index(DEST)[0];return {}
        SELF.rewrite(SELF.INPUT,CHANGE);SELF.reject()

  def test_half_and_signed_aliases_need_strong_section_correct_OI(SELF):
    for NAME in [SELF.HALF,SELF.BIAS]:
      for FIELD,VALUE in [('info',0x23),('info',0x11),('size',4),('value',4)]:
        with SELF.subTest(name=NAME,field=FIELD,value=VALUE):
          SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER);SELF.symbol(SELF.PROVIDER,SELF.alias_index(NAME),FIELD,VALUE);SELF.reject()
      for SECTION in ['.text',None]:
        with SELF.subTest(name=NAME,section=SECTION):
          SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
          def CHANGE(E,H,ST,CI):
            I, = [I for I,S in enumerate(E.syms) if S['name']==NAME]
            B=bytearray(E.sec_bytes(ST));STRUCT.pack_into('>H',B,I*16+14,E.sec_index(SECTION)[0] if SECTION else 0);return {ST:B}
          SELF.rewrite(SELF.PROVIDER,CHANGE);SELF.reject()

  def test_duplicate_aliases_are_rejected_even_when_other_record_is_undefined(SELF):
    for NAME in [SELF.HALF,SELF.BIAS]:
      with SELF.subTest(name=NAME):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        def CHANGE(E,H,ST,CI):
          I, = [I for I,S in enumerate(E.syms) if S['name']==NAME]
          B=bytearray(E.sec_bytes(ST));B[8*16:8*16+4]=B[I*16:I*16+4];return {ST:B}
        SELF.rewrite(SELF.PROVIDER,CHANGE);SELF.reject()

  def test_alias_record_alignment_and_flags_are_exact(SELF):
    for NAME,WANT in [(SELF.HALF,4),(SELF.BIAS,8)]:
      for A,F in [(WANT*2,0),(WANT,1),(WANT,0x80000)]:
        with SELF.subTest(name=NAME,align=A,flags=F):
          SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER);SELF.record(SELF.PROVIDER,SELF.alias_index(NAME),A,F);SELF.reject()

  def test_selected_objects_require_retention_size_type_and_alignment(SELF):
    for I,SIZE in [(3,4),(5,8)]:
      for F,V in [('info',0x11),('info',0x21),('size',SIZE//2)]:
        with SELF.subTest(index=I,field=F,value=V):
          SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER);SELF.symbol(SELF.PROVIDER,I,F,V);SELF.reject()
      for A,FLAGS in [(SIZE,0),(SIZE*2,0x80000)]:
        with SELF.subTest(index=I,alignment=A,flags=FLAGS):
          SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER);SELF.record(SELF.PROVIDER,I,A,FLAGS);SELF.reject()

  def test_provider_complete_pool_bytes_extent_gaps_and_partition(SELF):
    for CASE in ['half','bias','tail','gap','extent','overlap','sectiontype','sectionflags','sectionalign']:
      with SELF.subTest(case=CASE):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        def CHANGE(E,H,ST,CI):
          S, = E.sec_index('.sdata2');B=bytearray(E.sec_bytes(S))
          if CASE in ['half','bias','tail']:B[{'half':0,'bias':8,'tail':15}[CASE]]^=1
          elif CASE=='gap':
            SYM=bytearray(E.sec_bytes(ST));STRUCT.pack_into('>I',SYM,4*16+4,8);return {ST:SYM}
          elif CASE=='extent':B+=bytes(4)
          elif CASE=='overlap':
            SYM=bytearray(E.sec_bytes(ST));STRUCT.pack_into('>I',SYM,5*16+4,4);return {ST:SYM}
          elif CASE=='sectiontype':H[S][1]=8
          elif CASE=='sectionflags':H[S][2]=6
          else:H[S][8]=4
          return {S:B}
        SELF.rewrite(SELF.PROVIDER,CHANGE);SELF.reject()

  def test_weak_or_global_provider_storage_rejects_with_valid_symbol_order(SELF):
    for BIND in [1,2]:
      with SELF.subTest(binding=BIND):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER)
        def CHANGE(E,H,ST,CI):
          B=bytearray(E.sec_bytes(ST))
          for I in [3,4,5,6]:B[I*16+12]=BIND<<4|1
          H[ST][7]=3
          return {ST:B}
        SELF.rewrite(SELF.PROVIDER,CHANGE);SELF.reject()

  def test_provider_all_other_objects_need_liveness_or_retention(SELF):
    for I,SIZE in [(4,4),(6,8)]:
      with SELF.subTest(index=I):
        SELF.PROVIDER.write_bytes(SELF.ORIGINAL_PROVIDER);SELF.record(SELF.PROVIDER,I,SIZE,0);SELF.reject()

  def test_import_names_must_be_distinct_address_labels_and_absent(SELF):
    for HALF,BIAS in [('HALF',SELF.BIAS),(SELF.HALF,'SIGNED'),(SELF.BIAS,SELF.BIAS),(None,SELF.BIAS)]:
      with SELF.subTest(half=HALF,bias=BIAS):
        with SELF.assertRaises(ValueError):ALIASES.import_half_signed(SELF.INPUT,SELF.OUTPUT,HALF,BIAS,SELF.PROVIDER)
    def CHANGE(E,H,ST,CI):
      STR=E.secs[ST]['link'];B=bytearray(E.sec_bytes(STR));POS=next(S['name'] for S in E.syms if S['name']=='EXTERNAL');B+=SELF.HALF.encode()+b'\0'
      SYM=bytearray(E.sec_bytes(ST));STRUCT.pack_into('>I',SYM,8*16,len(E.sec_bytes(STR)));return {ST:SYM,STR:B}
    SELF.rewrite(SELF.INPUT,CHANGE);SELF.reject()

  def test_existing_profile_and_mixed16_guards_do_not_change(SELF):
    with SELF.assertRaises(ValueError):ALIASES.import_bias(SELF.INPUT,SELF.OUTPUT,SELF.BIAS,SELF.PROVIDER)
    SINGLE=SELF.ROOT/'single.o';BIAS_FIXTURE(SINGLE)
    def CHANGE(E,H,ST,CI):
      S, = E.sec_index('.sdata2');B=bytearray(E.sec_bytes(ST));B[6*16:7*16]=bytes(16);return {ST:B,S:E.sec_bytes(S)[:16]}
    SELF.rewrite(SELF.PROVIDER,CHANGE)
    with SELF.assertRaisesRegex(ValueError,'extent'):ALIASES.import_bias(SINGLE,SELF.OUTPUT,SELF.BIAS,SELF.PROVIDER)
    SELF.reject()

  def test_output_or_input_cannot_be_provider(SELF):
    for WHICH in ['input','output']:
      with SELF.subTest(which=WHICH):
        ORIGINAL=SELF.PROVIDER.read_bytes()
        with SELF.assertRaises(ValueError):ALIASES.import_half_signed(SELF.PROVIDER if WHICH=='input' else SELF.INPUT,SELF.PROVIDER if WHICH=='output' else SELF.OUTPUT,SELF.HALF,SELF.BIAS,SELF.PROVIDER)
        SELF.assertEqual(SELF.PROVIDER.read_bytes(),ORIGINAL)

  def test_manifest_routes_private_or_installed_CLI_in_place(SELF):
    M=dict(half_signed_import=dict(half=SELF.HALF,bias=SELF.BIAS,provider=str(SELF.PROVIDER)))
    SELF.assertEqual(ALIASES.bias_provider(M),SELF.PROVIDER)
    FILE=SELF.ROOT/'manifest.json';FILE.write_text(JSON.dumps(M))
    RUN=SUBPROCESS.run([SYS.executable,str(REPO/'tools/mwcc_aliases.py'),str(SELF.INPUT),str(FILE)],capture_output=True,text=True)
    SELF.assertEqual(RUN.returncode,0,RUN.stdout+RUN.stderr)
    SELF.assertEqual([S['name'] for S in ELF(SELF.INPUT).syms[5:7]],[SELF.HALF,SELF.BIAS])
    SELF.assertEqual(SELF.PROVIDER.read_bytes(),SELF.ORIGINAL_PROVIDER)

  def test_malformed_CLI_is_atomic(SELF):
    BASE=dict(half=SELF.HALF,bias=SELF.BIAS,provider=str(SELF.PROVIDER))
    for CHANGE in [dict(half='HALF'),dict(extra=True),dict(half=SELF.BIAS)]:
      with SELF.subTest(change=CHANGE):
        FILE=SELF.ROOT/'bad_manifest.json'
        FILE.write_text(JSON.dumps(dict(half_signed_import=dict(BASE,**CHANGE))))
        RUN=SUBPROCESS.run([SYS.executable,str(REPO/'tools/mwcc_aliases.py'),str(SELF.INPUT),str(FILE)],capture_output=True,text=True)
        SELF.assertNotEqual(RUN.returncode,0)
        SELF.assertEqual(SELF.INPUT.read_bytes(),SELF.ORIGINAL_INPUT)
        SELF.assertEqual(SELF.PROVIDER.read_bytes(),SELF.ORIGINAL_PROVIDER)

  def test_malformed_schema_rejects(SELF):
    VALID=dict(half=SELF.HALF,bias=SELF.BIAS,provider=str(SELF.PROVIDER))
    for CHANGE in [dict(half=SELF.BIAS),dict(half='POOL_HALF_803771E0'),dict(bias=4),dict(provider=''),dict(provider=4),dict(extra=True)]:
      with SELF.subTest(change=CHANGE):
        with SELF.assertRaises(ValueError):ALIASES.bias_provider(dict(half_signed_import=dict(VALID,**CHANGE)))
    with SELF.assertRaises(ValueError):ALIASES.bias_provider(dict(half_signed_import=VALID,bias_import={}))


if __name__=='__main__':UNITTEST.main()
