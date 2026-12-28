from pathlib import Path
import json
import os
import subprocess
import sys
import tempfile
import unittest
P = Path(__file__).resolve().parent
ENGINE = Path(os.environ.get('CONTEXT_GENERATOR',str(P/'make_context.py')))


def fixture(ROOT):
  for NAME in ['include/m2c','src/game','config/GFEP01','build/drafts','build/m2c_sweep/all','libs/dolphin/src/os','libs/dolphin/src/card','libs/dolphin/include/dolphin']:
    (ROOT/NAME).mkdir(parents=True,exist_ok=True)
  (ROOT/'include/m2c/m2c_prelude.h').write_text('typedef signed long s32;\ntypedef signed long long s64;\n')
  (ROOT/'libs/dolphin/include/dolphin/os.h').write_text('typedef s64 OSTime;\nOSTime OSGetTime(void);\nvoid OSReport(const char *FORMAT, ...);\n')
  (ROOT/'libs/dolphin/include/dolphin/card.h').write_text('s32 CARDProbeEx(s32 chan, s32* memSize, s32* sectorSize);\n')
  (ROOT/'libs/dolphin/src/os/OSTime.c').write_text('asm OSTime OSGetTime(void) { blr }\nasm void __div2i(void) { blr }\n')
  (ROOT/'libs/dolphin/src/card/CARDMount.c').write_text('s32 CARDProbeEx(s32 channel, s32 *memory, s32 *sector) { return 0; }\n')
  UNITS = [dict(lib=LIB,name='dolphin/'+SOURCE,source=SOURCE,src_dir='libs/dolphin/src',matching=True) for LIB,SOURCE in [('os','os/OSTime.c'),('card','card/CARDMount.c')]]
  (ROOT/'config/GFEP01/libs.json').write_text(json.dumps(UNITS))
  (ROOT/'config/GFEP01/symbols.txt').write_text('OSGetTime = .text:0x80000000;\nCARDProbeEx = .text:0x80000000;\n__div2i = .text:0x80000000;\nOSReport = .text:0x80000000;\n')
  (ROOT/'src/game/tu_example.c').write_text('u32 OSGetTime(u32 X, s32 Y);\ns16 CARDProbeEx(void *, void *, void *);\nvoid fn_80000000(void) { }\n')


def generate(ROOT):
  return subprocess.run([sys.executable,str(ENGINE)],cwd=ROOT,capture_output=True,text=True,env=dict(os.environ,PYTHONDONTWRITEBYTECODE='1'))


class SDKContextTests(unittest.TestCase):
  def setUp(SELF):
    SELF.ROOT = Path(SELF.enterContext(tempfile.TemporaryDirectory(prefix='sdk_context_')))
    fixture(SELF.ROOT)

  def test_verified_header_and_matching_definition_supply_only_two_public_prototypes(SELF):
    R = generate(SELF.ROOT)
    SELF.assertEqual(R.returncode,0,R.stderr)
    LINES = set(R.stdout.splitlines())
    SELF.assertIn('s64 OSGetTime(void);',LINES)
    SELF.assertIn('s32 CARDProbeEx(s32 chan, s32* memSize, s32* sectorSize);',LINES)
    SELF.assertNotIn('__div2i(',R.stdout)
    SELF.assertNotIn('OSReport(',R.stdout)
    SELF.assertNotIn('u32 OSGetTime(',R.stdout)

  def test_unmatched_units_are_excluded(SELF):
    FILE = SELF.ROOT/'config/GFEP01/libs.json'
    UNITS = json.loads(FILE.read_text())
    UNITS[0]['matching'] = False
    UNITS[1]['matching'] = False
    FILE.write_text(json.dumps(UNITS))
    R = generate(SELF.ROOT)
    SELF.assertEqual(R.returncode,0,R.stderr)
    SELF.assertNotIn('OSGetTime(',R.stdout)
    SELF.assertNotIn('CARDProbeEx(',R.stdout)

  def test_absent_native_symbols_are_excluded(SELF):
    (SELF.ROOT/'config/GFEP01/symbols.txt').write_text('')
    R = generate(SELF.ROOT)
    SELF.assertEqual(R.returncode,0,R.stderr)
    SELF.assertNotIn('OSGetTime(',R.stdout)
    SELF.assertNotIn('CARDProbeEx(',R.stdout)

  def test_wrong_library_source_or_root_are_not_sdk_evidence(SELF):
    FILE = SELF.ROOT/'config/GFEP01/libs.json'
    ORIGINAL = FILE.read_text()
    for FIELD,VALUE in [('lib','MSL_C'),('source','os/Other.c'),('src_dir','elsewhere'),('name','other/OSTime.c')]:
      with SELF.subTest(field=FIELD):
        UNITS = json.loads(ORIGINAL)
        UNITS[0][FIELD] = VALUE
        FILE.write_text(json.dumps(UNITS))
        R = generate(SELF.ROOT)
        SELF.assertEqual(R.returncode,0,R.stderr)
        SELF.assertNotIn('OSGetTime(',R.stdout)

  def test_unknown_or_conflicting_time_alias_fails_closed(SELF):
    FILE = SELF.ROOT/'libs/dolphin/include/dolphin/os.h'
    ORIGINAL = FILE.read_text()
    for TEXT in [ORIGINAL.replace('typedef s64 OSTime;','typedef u32 OSTime;'),ORIGINAL+'typedef u32 OSTime;\n']:
      with SELF.subTest(text=TEXT):
        FILE.write_text(TEXT)
        R = generate(SELF.ROOT)
        SELF.assertNotEqual(R.returncode,0)
        SELF.assertIn('OSGetTime',R.stderr)

  def test_missing_or_conflicting_public_declarations_fail_closed(SELF):
    FILE = SELF.ROOT/'libs/dolphin/include/dolphin/card.h'
    ORIGINAL = FILE.read_text()
    for TEXT in ['',ORIGINAL+'s16 CARDProbeEx(s32 chan, s32 *memory, s32 *sector);\n']:
      with SELF.subTest(text=TEXT):
        FILE.write_text(TEXT)
        R = generate(SELF.ROOT)
        SELF.assertNotEqual(R.returncode,0)
        SELF.assertIn('CARDProbeEx',R.stderr)

  def test_definition_type_arity_or_assembly_kind_disagreement_fails_closed(SELF):
    FILE = SELF.ROOT/'libs/dolphin/src/card/CARDMount.c'
    for TEXT in ['s16 CARDProbeEx(s32 X, s32 *Y, s32 *Z) { }\n','s32 CARDProbeEx(s32 X, s32 *Y) { }\n','asm s32 CARDProbeEx(s32 X, s32 *Y, s32 *Z) { }\n','s32 CARDProbeEx(s32 X, s32 *Y, s32 *Z) { }\ns32 CARDProbeEx(s32 X) { }\n']:
      with SELF.subTest(text=TEXT):
        FILE.write_text(TEXT)
        R = generate(SELF.ROOT)
        SELF.assertNotEqual(R.returncode,0)
        SELF.assertIn('CARDProbeEx',R.stderr)

  def test_only_exact_verified_scalar_shapes_are_accepted(SELF):
    HEADER = SELF.ROOT/'libs/dolphin/include/dolphin/card.h'
    SOURCE = SELF.ROOT/'libs/dolphin/src/card/CARDMount.c'
    for SIG in ['s32 CARDProbeEx(s32 X, u32 *Y, s32 *Z)','s32 CARDProbeEx(s32 X, s32 *Y, ...)','s64 CARDProbeEx(s32 X, s32 *Y, s32 *Z)']:
      with SELF.subTest(signature=SIG):
        HEADER.write_text(SIG+';\n')
        SOURCE.write_text(SIG+' { }\n')
        R = generate(SELF.ROOT)
        SELF.assertNotEqual(R.returncode,0)
        SELF.assertIn('CARDProbeEx',R.stderr)

if __name__ == '__main__':
  unittest.main(verbosity=2)
