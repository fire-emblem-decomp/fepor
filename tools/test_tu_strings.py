import ast
from pathlib import Path
import re
import shlex
import subprocess
import tempfile
import unittest

from codeonly import CFLAGS


class StringPoolTests(unittest.TestCase):
  def rewrite(SELF, SRC):
    TREE = ast.parse(Path(__file__).with_name('tu_units.py').read_text())
    TREE.body = [NODE for NODE in TREE.body if isinstance(NODE, ast.FunctionDef)
                 and NODE.name in ('c_string', 'strings_for')]
    DATA = b'first\0\x83A\x83j\0'
    class Image:
      def read(SELF, ADDRESS, SIZE):
        return DATA[ADDRESS:ADDRESS + SIZE]
    ENV = dict(re=re, SYM={'POOL': ('.rodata', 0)}, DOL=Image(),
               auto_relocs=lambda NAME: False, defined_in=lambda SRC, NAME: False,
               sym_size=lambda *ARGS: len(DATA))
    exec(compile(TREE, 'tu_units.py', 'exec'), ENV)
    return ENV['strings_for'](SRC, 'POOL')

  def test_plain_char_literal(SELF):
    SELF.assertEqual(SELF.rewrite('extern char POOL[];\nreturn POOL;\n'), 'return "first";\n')

  def test_declared_byte_signedness(SELF):
    for TYPE in ('u8', 's8', 'const u8', 'const s8'):
      with SELF.subTest(type=TYPE):
        SELF.assertEqual(SELF.rewrite('extern %s POOL[];\nreturn POOL + 6;\n' % TYPE),
                         'return ((%s *)"\\203A\\203j");\n' % TYPE)

  def test_nested_per_use_view_overrides_first_declaration(SELF):
    SRC = ('extern char POOL[];\n'
           'return (*(u8 (*)[])&(*(u8 (*)[])&POOL)) + 6;\n')
    SELF.assertEqual(SELF.rewrite(SRC), 'return ((u8 *)"\\203A\\203j");\n')

  def test_outer_view_wins_and_multiple_uses_stay_distinct(SELF):
    SRC = ('extern u8 POOL[];\n'
           'A = (*(s8 (*)[])&(*(u8 (*)[])&POOL)) + 6;\n'
           'B = (*(char (*)[])&POOL);\n'
           'C = POOL;\n')
    SELF.assertEqual(SELF.rewrite(SRC),
                     'A = ((s8 *)"\\203A\\203j");\nB = "first";\nC = ((u8 *)"first");\n')

  def test_signed_byte_subscript_keeps_pointer_cast_grouped(SELF):
    SELF.assertEqual(SELF.rewrite('extern s8 POOL[];\nreturn POOL[1];\n'),
                     'return ((s8 *)"first")[1];\n')

  def test_invalid_offset_is_rejected(SELF):
    SELF.assertIsNone(SELF.rewrite('extern char POOL[];\nreturn POOL + 1;\n'))

  def test_address_of_array_is_rejected(SELF):
    SELF.assertIsNone(SELF.rewrite('extern char POOL[];\nreturn &POOL;\n'))

  @unittest.skipUnless(Path('build/compilers/GC/2.7/mwcceppc.exe').exists(), 'requires game compiler')
  def test_cpp_byte_pointer_return_compiles(SELF):
    SRC = ('extern char POOL[];\n'
           'u8 *TEXT(void) { return (*(u8 (*)[])&(*(u8 (*)[])&POOL)) + 6; }\n')
    with tempfile.TemporaryDirectory(prefix='tu_strings_') as DIRECTORY:
      SOURCE = Path(DIRECTORY) / 'strings.cpp'
      SOURCE.write_text('#include "m2c/m2c_prelude.h"\n' + SELF.rewrite(SRC))
      RESULT = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe']
                              + shlex.split(CFLAGS) + ['-c', str(SOURCE), '-o', str(Path(DIRECTORY) / 'strings.o')],
                              capture_output=True, text=True)
      SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)


if __name__ == '__main__':
  unittest.main()
