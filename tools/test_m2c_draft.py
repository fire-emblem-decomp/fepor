import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().with_name('m2c_draft.py')


class DraftPrototypeTests(unittest.TestCase):
  def generate(SELF, BODY):
    with tempfile.TemporaryDirectory(prefix='draft_prototypes_') as DIRECTORY:
      ROOT = Path(DIRECTORY)
      ASM = ROOT / 'build/GFEP01/asm/fixture.s'
      ASM.parent.mkdir(parents=True)
      ASM.write_text('.fn fn_80074484, global\nblr\n.endfn fn_80074484\n')
      CONTEXT = ROOT / 'build/m2c_context.h'
      CONTEXT.write_text('void *UnitGetItemChecked(void *OBJECT, s32 INDEX);\n')
      M2C = ROOT / 'fake_m2c.py'
      M2C.write_text('print(' + repr(BODY) + ')\n')
      ENVIRONMENT = dict(os.environ, M2C=str(M2C))
      RESULT = subprocess.run(
        [sys.executable, str(SCRIPT), 'fn_80074484', 'draft.c'],
        cwd=ROOT, env=ENVIRONMENT, capture_output=True, text=True,
      )
      SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
      return (ROOT / 'draft.c').read_text(), RESULT.stdout

  def test_label_before_call_keeps_pointer_prototype(SELF):
    OUTPUT, STATUS = SELF.generate('''void *fn_80074484(void *OBJECT) {
  void *VALUE;
block_0:
  VALUE = UnitGetItemChecked(OBJECT, 0);
  return VALUE;
}
''')
    SELF.assertIn('void *UnitGetItemChecked(', OUTPUT)
    SELF.assertIn('1 prototypes from context', STATUS)

  def test_unindented_assignment_is_not_a_declaration(SELF):
    OUTPUT, STATUS = SELF.generate('''void *fn_80074484(void *OBJECT) {
  void *VALUE;
VALUE = UnitGetItemChecked(OBJECT, 0);
  return VALUE;
}
''')
    SELF.assertIn('void *UnitGetItemChecked(', OUTPUT)
    SELF.assertIn('1 prototypes from context', STATUS)

  def test_existing_multiline_prototype_is_preserved(SELF):
    BODY = '''void *
UnitGetItemChecked(
  void *OBJECT,
  s32 INDEX
);
void *fn_80074484(void *OBJECT) {
  return UnitGetItemChecked(OBJECT, 0);
}
'''
    OUTPUT, STATUS = SELF.generate(BODY)
    SELF.assertTrue(OUTPUT.endswith(BODY + '\n'))
    SELF.assertEqual(OUTPUT.count('UnitGetItemChecked('), 2)
    SELF.assertIn('0 prototypes from context', STATUS)


if __name__ == '__main__':
  unittest.main()
