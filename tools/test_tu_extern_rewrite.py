import ast
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import unittest
import warnings


ROOT = Path(__file__).resolve().parent
TOOL = Path(os.environ.get('TU_REWRITE_TOOL', str(ROOT / 'tu_units.py')))


class ExternRewriteTests(unittest.TestCase):
  @classmethod
  def setUpClass(CLS):
    warnings.simplefilter('ignore', ResourceWarning)

  def concat(SELF, FIRST, SECOND):
    TREE = ast.parse(TOOL.read_text())
    TREE.body = [NODE for NODE in TREE.body if isinstance(NODE, ast.FunctionDef)]
    ENV = dict(re=re, EXTC='extern "C" {\n', REALFN=set(), CTX_PROTO={},
               NONCONST=[False], SYM={}, HOISTED=set(),
               INTSIZE={'s32': 4, 'u32': 4, 'u8': 1})
    exec(compile(TREE, str(TOOL), 'exec'), ENV)
    with tempfile.TemporaryDirectory(prefix='sources_', dir=ROOT) as DIRECTORY:
      FILES = [Path(DIRECTORY) / (NAME + '.c') for NAME in ('FIRST', 'SECOND')]
      FILES[0].write_text(FIRST + '\nint FIRST(void) { return 0; }\n')
      FILES[1].write_text(SECOND)
      ENV['source'] = lambda NAME: str(FILES[NAME != 'FIRST'])
      return ENV['concat'](['FIRST', 'SECOND'])

  def pointer_source(SELF, BODY):
    return SELF.concat('extern void *P;',
                       'typedef struct Rec { unsigned A; unsigned B[3]; } Rec;\n'
                       'extern Rec *P;\n' + BODY)

  def execute(SELF, SOURCE, MAIN):
    COMPILER = shutil.which('cc')
    if COMPILER is None:
      SELF.skipTest('requires host c compiler')
    SOURCE = SOURCE.replace('#include "m2c/m2c_prelude.h"', 'typedef int s32; typedef unsigned u32;')
    with tempfile.TemporaryDirectory(prefix='compile_', dir=ROOT) as DIRECTORY:
      FILE = Path(DIRECTORY) / 'test.c'
      BINARY = Path(DIRECTORY) / 'test'
      FILE.write_text(SOURCE + '\n' + MAIN)
      RESULT = subprocess.run([COMPILER, '-std=c99', '-Wall', '-Werror', '-Wno-unknown-pragmas',
                               str(FILE), '-o', str(BINARY)], capture_output=True, text=True)
      SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
      RESULT = subprocess.run([str(BINARY)], capture_output=True, text=True)
      SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)

  def test_address_of_pointer_member_uses_later_view(SELF):
    SOURCE = SELF.pointer_source('unsigned *SECOND(void) { return &P->A; }\n')
    SELF.execute(SOURCE, 'Rec RECORD; void *P = &RECORD;\n'
                 'int main(void) { return SECOND() != &RECORD.A; }\n')

  def test_address_of_pointer_array_keeps_index_side_effect(SELF):
    SOURCE = SELF.pointer_source('unsigned *SECOND(int *I) { return &P->B[(*I)++]; }\n')
    SELF.execute(SOURCE, 'Rec RECORD; void *P = &RECORD;\n'
                 'int main(void) { int I = 1; unsigned *GOT = SECOND(&I); '
                 'return GOT != &RECORD.B[1] || I != 2; }\n')

  def test_plain_pointer_address_is_storage_address(SELF):
    for ADDRESS in ('&P', '& P', '&(P)', '& ( P )'):
      with SELF.subTest(address=ADDRESS):
        SOURCE = SELF.pointer_source('void *SECOND(void) { return ' + ADDRESS + '; }\n')
        SELF.execute(SOURCE, 'Rec RECORD; void *P = &RECORD;\n'
                     'int main(void) { return SECOND() != &P; }\n')

  def test_plain_integer_address_is_storage_address(SELF):
    SOURCE = SELF.concat('extern s32 G;',
                         'extern u32 G;\nvoid *SECOND(void) { return &G; }\n')
    SELF.execute(SOURCE, 'int G;\nint main(void) { return SECOND() != &G; }\n')

  def test_integer_address_keeps_later_pointer_type(SELF):
    SOURCE = SELF.concat('extern s32 G;',
                         'extern u32 G;\nu32 *SECOND(void) { return &G; }\n')
    SELF.execute(SOURCE, 'int G;\nint main(void) { return SECOND() != (void *)&G; }\n')

  def test_integer_bitwise_rhs_keeps_unsigned_view(SELF):
    SOURCE = SELF.concat('extern s32 G;',
                         'extern u32 G;\nunsigned SECOND(void) { return (-1 & G) >> 31; }\n')
    SELF.execute(SOURCE, 'int G = -1;\nint main(void) { return SECOND() != 1; }\n')

  def test_member_address_with_spacing(SELF):
    SOURCE = SELF.pointer_source('unsigned *SECOND(void) { return & P -> A; }\n')
    SELF.execute(SOURCE, 'Rec RECORD; void *P = &RECORD;\n'
                 'int main(void) { return SECOND() != &RECORD.A; }\n')

  def test_pointer_assignment_and_reads_keep_working(SELF):
    SOURCE = SELF.pointer_source('unsigned SECOND(Rec *VALUE) { P = VALUE; return P->A; }\n')
    SELF.execute(SOURCE, 'Rec RECORD = { 17, { 0, 0, 0 } }; void *P;\n'
                 'int main(void) { return SECOND(&RECORD) != 17 || P != &RECORD; }\n')

  def test_comments_strings_and_characters_are_unchanged(SELF):
    BODY = ('/* P->A &P->B[1] */\n'
            'char *SECOND(void) { /* P */ return "P->A &P->B[1] \\"P\\""; }\n'
            "char LETTER(void) { return 'P'; }\n"
            '// P->A &P->B[1]\n')
    SOURCE = SELF.pointer_source(BODY)
    for TEXT in ('/* P->A &P->B[1] */', '/* P */',
                 '"P->A &P->B[1] \\"P\\""', "'P'", '// P->A &P->B[1]'):
      with SELF.subTest(text=TEXT):
        SELF.assertIn(TEXT, SOURCE)


if __name__ == '__main__':
  unittest.main()
