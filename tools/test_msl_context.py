import json
import os
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile
import unittest
import warnings

from codeonly import CFLAGS
from elfdol import Elf


REPO = Path(__file__).resolve().parent.parent
MSL = 'PowerPC_EABI_Support/MSL/MSL_C/'
SOURCES = {
  'MSL_Common/Src/arith.c': 'int abs(int N) { return N; }\nlong labs(long N) { return N; }\n',
  'MSL_Common/Src/string.c': ('size_t strlen(const char *TEXT) { return 0; }\n'
                            'char *strcpy(char *DST, const char *SRC) { return DST; }\n'
                            'char *strcat(char *DST, const char *SRC) { return DST; }\n'
                            'int strcmp(const char *LEFT, const char *RIGHT) { return 0; }\n'
                            'int strncmp(const char *LEFT, const char *RIGHT, size_t COUNT) { return 0; }\n'),
  'MSL_Common_Embedded/Math/Double_precision/s_sin.c': 'double sin(double X) { return X; }\n',
  'MSL_Common_Embedded/Math/Double_precision/s_cos.c': ('#ifdef __STDC__\ndouble cos(double X)\n'
                                                  '#else\ndouble cos(X) double X;\n#endif\n{ return X; }\n'),
}
NAMES = ['abs', 'labs', 'strlen', 'strcpy', 'strcat', 'strcmp', 'strncmp', 'sin', 'cos']


def fixture(ROOT):
  for DIRECTORY in ['include/m2c', 'src/game', 'config/GFEP01', 'build/drafts', 'build/m2c_sweep/all']:
    (ROOT / DIRECTORY).mkdir(parents=True)
  (ROOT / 'include/m2c/m2c_prelude.h').write_text('typedef signed long s32;\n')
  UNITS = []
  for NAME, TEXT in SOURCES.items():
    SOURCE = MSL + NAME
    FILE = ROOT / 'libs' / SOURCE
    FILE.parent.mkdir(parents=True, exist_ok=True)
    FILE.write_text(TEXT)
    UNITS.append({'lib': 'MSL_C', 'name': SOURCE, 'source': SOURCE, 'src_dir': 'libs', 'matching': True})
  HEADER = ROOT / 'libs' / MSL / 'MSL_Common/Include/cstddef'
  HEADER.parent.mkdir(parents=True)
  HEADER.write_text('typedef unsigned long size_t;\n')
  (ROOT / 'config/GFEP01/libs.json').write_text(json.dumps(UNITS))
  (ROOT / 'config/GFEP01/symbols.txt').write_text(''.join(
    NAME + ' = .text:0x80000000; // type:function size:0x8\n' for NAME in NAMES))
  (ROOT / 'src/game/tu_example.c').write_text(
    'double cos(void *P, float X, float Y, float Z);\nvoid fn_80000000(void) {}\n')


def generate(ROOT):
  return subprocess.run([sys.executable, str(REPO / 'tools/make_context.py')],
                        cwd=ROOT, capture_output=True, text=True)


class MSLContextTests(unittest.TestCase):
  def test_linked_definitions_supply_scalar_signatures(SELF):
    with tempfile.TemporaryDirectory() as DIRECTORY:
      ROOT = Path(DIRECTORY)
      fixture(ROOT)
      RESULT = generate(ROOT)
      SELF.assertEqual(RESULT.returncode, 0, RESULT.stderr)
      LINES = set(RESULT.stdout.splitlines())
      SELF.assertTrue({'int abs(int N);', 'long labs(long N);', 'double cos(double X);',
                       'double sin(double X);', 'unsigned long strlen(const char *TEXT);',
                       'int strncmp(const char *LEFT, const char *RIGHT, unsigned long COUNT);',
                       'char *strcpy(char *DST, const char *SRC);',
                       'char *strcat(char *DST, const char *SRC);',
                       'int strcmp(const char *LEFT, const char *RIGHT);'} <= LINES)
      SELF.assertNotIn('double cos(void *P, float X, float Y, float Z);', LINES)

  def test_unmatched_units_and_absent_symbols_are_excluded(SELF):
    with tempfile.TemporaryDirectory() as DIRECTORY:
      ROOT = Path(DIRECTORY)
      fixture(ROOT)
      CONFIG = ROOT / 'config/GFEP01/libs.json'
      UNITS = json.loads(CONFIG.read_text())
      for UNIT in UNITS:
        if UNIT['source'].endswith('/s_sin.c'): UNIT['matching'] = False
      CONFIG.write_text(json.dumps(UNITS))
      SYMBOLS = ROOT / 'config/GFEP01/symbols.txt'
      SYMBOLS.write_text(''.join(LINE for LINE in SYMBOLS.read_text().splitlines(True)
                                 if not LINE.startswith('abs = ')))
      RESULT = generate(ROOT)
      SELF.assertEqual(RESULT.returncode, 0, RESULT.stderr)
      SELF.assertNotIn('int abs(', RESULT.stdout)
      SELF.assertNotIn('double sin(', RESULT.stdout)
      SELF.assertIn('long labs(long N);', RESULT.stdout)

  def test_conflicting_library_definitions_stop_generation(SELF):
    with tempfile.TemporaryDirectory() as DIRECTORY:
      ROOT = Path(DIRECTORY)
      fixture(ROOT)
      SOURCE = ROOT / 'libs' / MSL / 'MSL_Common_Embedded/Math/Double_precision/s_cos.c'
      SOURCE.write_text(SOURCE.read_text() + '\nfloat cos(float X) { return X; }\n')
      RESULT = generate(ROOT)
      SELF.assertNotEqual(RESULT.returncode, 0)
      SELF.assertIn('cos', RESULT.stderr)

  def test_unknown_size_alias_is_not_guessed(SELF):
    with tempfile.TemporaryDirectory() as DIRECTORY:
      ROOT = Path(DIRECTORY)
      fixture(ROOT)
      HEADER = ROOT / 'libs' / MSL / 'MSL_Common/Include/cstddef'
      HEADER.write_text('typedef UnknownSize size_t;\n')
      RESULT = generate(ROOT)
      SELF.assertNotEqual(RESULT.returncode, 0)
      SELF.assertIn('strlen', RESULT.stderr)

  @unittest.skipUnless((REPO / 'build/tools/wibo').exists(), 'game compiler is unavailable')
  def test_draft_preserves_library_prototypes_and_real_abs_calls(SELF):
    with tempfile.TemporaryDirectory() as DIRECTORY:
      ROOT = Path(DIRECTORY)
      fixture(ROOT)
      CONTEXT = ROOT / 'build/m2c_context.h'
      RESULT = generate(ROOT)
      SELF.assertEqual(RESULT.returncode, 0, RESULT.stderr)
      CONTEXT.write_text(RESULT.stdout)
      ASM = ROOT / 'build/GFEP01/asm'
      ASM.mkdir(parents=True)
      (ASM / 'auto_text.s').write_text('.fn fn_80000000, global\nblr\n.endfn fn_80000000\n')
      FAKE = ROOT / 'fake_m2c.py'
      FAKE.write_text('print("s32 fn_80000000(s32 VALUE, char *DST, const char *SRC) { strcpy(DST, SRC); return abs(VALUE) + labs(5) + (s32)cos(0.5) + strcmp(DST, SRC); }")\n')
      ENV = dict(os.environ, M2C=str(FAKE))
      OUTPUT = ROOT / 'draft.c'
      RESULT = subprocess.run([sys.executable, str(REPO / 'tools/m2c_draft.py'),
                               'fn_80000000', str(OUTPUT)], cwd=ROOT, env=ENV,
                              capture_output=True, text=True)
      SELF.assertEqual(RESULT.returncode, 0, RESULT.stderr)
      TEXT = OUTPUT.read_text()
      SELF.assertIn('double cos(double X);', TEXT)
      SELF.assertIn('int abs(int N);', TEXT)
      SELF.assertIn('long labs(long N);', TEXT)
      SELF.assertIn('char *strcpy(char *DST, const char *SRC);', TEXT)
      SELF.assertIn('int strcmp(const char *LEFT, const char *RIGHT);', TEXT)
      OBJECT = ROOT / 'draft.o'
      COMMAND = ['build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe']
      RESULT = subprocess.run(COMMAND + shlex.split(CFLAGS) + ['-c', str(OUTPUT), '-o', str(OBJECT)],
                              cwd=REPO, capture_output=True, text=True)
      SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
      with warnings.catch_warnings():
        # the legacy elf reader closes its input through garbage collection.
        warnings.simplefilter('ignore', ResourceWarning)
        ELF = Elf(str(OBJECT))
      CALLEES = {ELF.syms[SYMBOL]['name'] for INDEX in ELF.sec_index('.text')
                 for OFFSET, KIND, SYMBOL, ADDEND in ELF.rels.get(INDEX, []) if KIND == 10}
      SELF.assertTrue({'abs', 'labs', 'cos'} <= CALLEES, CALLEES)


if __name__ == '__main__':
  unittest.main()
