import unittest
import json
from pathlib import Path
import subprocess
import sys
import tempfile

from context_signatures import normalize_signature


class ContextSignatureTests(unittest.TestCase):
  def generate_fixture(SELF, SOURCES, INFERRED, CONFIGURED=None):
    SCRIPT = Path(__file__).with_name('make_context.py').resolve()
    with tempfile.TemporaryDirectory() as DIRECTORY:
      ROOT = Path(DIRECTORY)
      for NAME in ['include/m2c', 'src/game', 'build/drafts', 'build/m2c_sweep/all', 'config/GFEP01']:
        (ROOT / NAME).mkdir(parents=True)
      (ROOT / 'include/m2c/m2c_prelude.h').write_text('typedef signed long s32;\ntypedef unsigned long u32;\ntypedef signed short s16;\n')
      for NAME, CONTENT in SOURCES.items():
        (ROOT / 'src/game' / NAME).write_text(CONTENT)
      for NAME, CONTENT in INFERRED.items():
        (ROOT / 'build/m2c_sweep/all' / NAME).write_text(CONTENT)
      SELECTED = CONFIGURED if CONFIGURED is not None else list(SOURCES)
      (ROOT / 'config/GFEP01/game.json').write_text(json.dumps([{'name':'game/' + NAME, 'matching':True} for NAME in SELECTED]))
      RESULT = subprocess.run([sys.executable, str(SCRIPT)], cwd=ROOT, capture_output=True, text=True, check=True)
      return {LINE for LINE in RESULT.stdout.splitlines() if 'fn_' in LINE}

  def test_matched_pointer_definition_restores_skipped_argument_slot(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'fn_80000001.c':'void fn_80000001(void *UNUSED, Node *USED) { }\n'},
      {'fn_80000001.c':'void fn_80000001(void *USED) { }\n'})
    SELF.assertEqual(PROTOTYPES, {'void fn_80000001(void *UNUSED, void *USED);'})

  def test_parameter_promotion_preserves_existing_return_evidence(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'tu_example.c':
       'Node *fn_80000001(Node *SELF, Node *VALUE) { }\n'
       'Node *fn_80000001(Node *SELF, Node *VALUE);\n'
       'Node *fn_80000002(Node *SELF, Node *VALUE, Node *OTHER) { }\n'},
      {'fn_80000001.c':'void fn_80000001(void *VALUE) { }\n',
       'fn_80000002.c':'s32 fn_80000002(void *VALUE) { }\n'})
    SELF.assertEqual(PROTOTYPES, {
      'void fn_80000001(void *SELF, void *VALUE);',
      's32 fn_80000002(void *SELF, void *VALUE, void *OTHER);'})

  def test_primitive_evidence_and_equal_arity_keep_priority(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'tu_example.c':
       'void fn_80000001(Node *LEFT, Node *RIGHT) { }\n'
       'void fn_80000001(void *VALUE);\n'
       'void fn_80000002(Node *VALUE, s16 FLAGS) { }\n'
       'void fn_80000003(Node *LEFT, Node *RIGHT) { }\n'
       'void fn_80000003();\n',
       'fn_80000004.c':'void fn_80000004(void *VALUE) { }\n'},
      {'fn_80000001.c':'void fn_80000001(void *VALUE) { }\n',
       'fn_80000002.c':'void fn_80000002(void *VALUE, s32 FLAGS) { }\n',
       'fn_80000003.c':'void fn_80000003(void *VALUE) { }\n',
       'fn_80000004.c':'void fn_80000004(void) { }\n'})
    SELF.assertEqual(PROTOTYPES, {
      'void fn_80000001(void *VALUE);',
      'void fn_80000002(void *VALUE, s32 FLAGS);',
      'void fn_80000003(void *VALUE);',
      'void fn_80000004(void *VALUE);'})

  def test_nonfixed_by_value_conflicting_and_unconfigured_candidates_stay_inferred(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'tu_one.c':
       'void fn_80000001(Node *LEFT, Node *RIGHT) { }\n'
       'void fn_80000002() { }\n'
       'void fn_80000003(Node *VALUE, ...) { }\n'
       'Vec fn_80000004(Node *LEFT, Node *RIGHT) { }\n'
       'void fn_80000005(Node *LEFT, Vec RIGHT) { }\n'
       'void fn_80000006(Node *LEFT, Node *RIGHT) { }\n'
       'void fn_80000007(Node *LEFT, Node *RIGHT, Node *OTHER) { }\n',
       'tu_two.c':'void fn_80000006(Node *LEFT, s32 RIGHT) { }\n',
       'fn_80000008.c':'void fn_80000008(Node *LEFT, Node *RIGHT) { }\n'},
      {'fn_80000001.c':'void fn_80000001() { }\n',
       'fn_80000002.c':'void fn_80000002(void) { }\n',
       'fn_80000003.c':'void fn_80000003(void *VALUE) { }\n',
       'fn_80000004.c':'void fn_80000004(void *VALUE) { }\n',
       'fn_80000005.c':'void fn_80000005(void *VALUE) { }\n',
       'fn_80000006.c':'void fn_80000006(void *VALUE) { }\n',
       'fn_80000007.c':'void fn_80000007(void *VALUE, ...) { }\n',
       'fn_80000008.c':'void fn_80000008(void *VALUE) { }\n'},
      ['tu_one.c','tu_two.c'])
    SELF.assertEqual(PROTOTYPES, {
      'void fn_80000001();', 'void fn_80000002();',
      'void fn_80000003(void *VALUE);', 'void fn_80000004(void *VALUE);',
      'void fn_80000005(void *VALUE);', 'void fn_80000006(void *VALUE);',
      'void fn_80000007(void *VALUE, ...);', 'void fn_80000008(void *VALUE);'})

  def test_merged_menu_definition_keeps_pointer_abi(SELF):
    SELF.assertEqual(normalize_signature('void fn_801AC670(Menu *M)', 'fn_801AC670'),
                     'void fn_801AC670(void *M)')

  def test_pointer_return_and_qualifiers(SELF):
    SELF.assertEqual(normalize_signature('const Node *fn_80000000(volatile Node **VALUE)', 'fn_80000000'),
                     'const void * fn_80000000(volatile void **VALUE)')

  def test_primitive_signature_is_unchanged(SELF):
    SIG = 's16 fn_80000000(const char *TEXT, f32 SCALE, u32 FLAGS)'
    SELF.assertEqual(normalize_signature(SIG, 'fn_80000000'), SIG)

  def test_unknown_values_and_complex_declarators_are_rejected(SELF):
    for SIG in ['Vec fn_80000000(void)', 'void fn_80000000(Vec VALUE)',
                'void fn_80000000(Vec)', 'void fn_80000000(const Vec)',
                'void fn_80000000(volatile Vec)', 'void fn_80000000(Vec VALUE[3])',
                'void fn_80000000(Vec &VALUE)', 'void fn_80000000(void (*CALLBACK)(Node *))']:
      with SELF.subTest(signature=SIG):
        SELF.assertIsNone(normalize_signature(SIG, 'fn_80000000'))

  def test_named_aggregate_pointers_and_unnamed_parameters(SELF):
    SELF.assertEqual(normalize_signature('void fn_80000000(struct Node *, union Data *VALUE)', 'fn_80000000'),
                     'void fn_80000000(void *, void *VALUE)')

  def test_generator_preserves_existing_evidence_before_opaque_fallback(SELF):
    SCRIPT = Path(__file__).with_name('make_context.py').resolve()
    with tempfile.TemporaryDirectory() as DIRECTORY:
      ROOT = Path(DIRECTORY)
      for NAME in ['include/m2c', 'src/game', 'build/drafts', 'build/m2c_sweep/all']:
        (ROOT / NAME).mkdir(parents=True)
      (ROOT / 'include/m2c/m2c_prelude.h').write_text('typedef signed long s32;\n')
      (ROOT / 'src/game/tu_example.c').write_text(
        'void fn_80000002(void *ARG);\n'
        'void fn_80000003(Menu *ARG, s32 EXTRA);\n'
        'void fn_801AC670(Menu *M) { }\n'
        'void fn_80000001(Menu *M, s16 FLAGS) { }\n'
        'void fn_80000002(Menu *M) { }\n'
        'void fn_80000003(Menu *M) { }\n'
        'void fn_80000004(Vec VALUE) { }\n')
      (ROOT / 'build/m2c_sweep/all/fn_80000001.c').write_text(
        'void fn_80000001(void *ARG, s32 FLAGS) { }\n')
      (ROOT / 'build/m2c_sweep/all/fn_80000005.c').write_text(
        'void fn_80000005(Menu *ARG, u8 FLAGS) { }\n')
      RESULT = subprocess.run([sys.executable, str(SCRIPT)], cwd=ROOT, capture_output=True, text=True, check=True)
      PROTOTYPES = {LINE for LINE in RESULT.stdout.splitlines() if 'fn_' in LINE}
      SELF.assertEqual(PROTOTYPES, {
        'void fn_801AC670(void *M);',
        'void fn_80000001(void *ARG, s32 FLAGS);',
        'void fn_80000002(void *ARG);',
        'void fn_80000003(void *ARG, s32 EXTRA);',
        'void fn_80000005(void *ARG, s32 FLAGS);',
      })

  def test_extra_caller_arguments_keep_known_native_return(SELF):
    SCRIPT = Path(__file__).with_name('make_context.py').resolve()
    with tempfile.TemporaryDirectory() as DIRECTORY:
      ROOT = Path(DIRECTORY)
      for NAME in ['include/m2c', 'src/game', 'build/drafts', 'build/m2c_sweep/all']:
        (ROOT / NAME).mkdir(parents=True)
      (ROOT / 'include/m2c/m2c_prelude.h').write_text('typedef signed long s32;\n')
      (ROOT / 'src/game/tu_example.c').write_text(
        'M2C_UNK fn_80000001(s8 ARG);\n'
        'M2C_UNK32 fn_80000002(s32 ARG, s32 EXTRA);\n'
        'M2C_UNK fn_80000003(Menu *ARG, s32 EXTRA);\n'
        's16 fn_80000004(s32 ARG, s32 EXTRA);\n'
        'void *fn_80000005(s32 ARG, s32 EXTRA);\n'
        'M2C_UNK fn_80000006(s32 ARG);\n'
        'void fn_80000001(void) { }\n'
        's16 fn_80000002(s32 ARG) { return 1; }\n'
        'Menu *fn_80000003(Menu *ARG) { return ARG; }\n'
        'M2C_UNK fn_80000004(s32 ARG) { return ARG; }\n'
        's32 fn_80000005(s32 ARG) { return ARG; }\n')
      (ROOT / 'build/m2c_sweep/all/fn_80000006.c').write_text('s16 fn_80000006(void) { return 1; }\n')
      RESULT = subprocess.run([sys.executable, str(SCRIPT)], cwd=ROOT, capture_output=True, text=True, check=True)
      PROTOTYPES = {LINE for LINE in RESULT.stdout.splitlines() if 'fn_' in LINE}
      SELF.assertEqual(PROTOTYPES, {
        'void fn_80000001(s8 ARG);',
        's16 fn_80000002(s32 ARG, s32 EXTRA);',
        'void * fn_80000003(void *ARG, s32 EXTRA);',
        's16 fn_80000004(s32 ARG, s32 EXTRA);',
        'void *fn_80000005(s32 ARG, s32 EXTRA);',
        'M2C_UNK fn_80000006(s32 ARG);',
      })

  def test_inferred_void_return_uses_matched_pointer_evidence(SELF):
    SCRIPT = Path(__file__).with_name('make_context.py').resolve()
    with tempfile.TemporaryDirectory() as DIRECTORY:
      ROOT = Path(DIRECTORY)
      for NAME in ['include/m2c', 'src/game', 'build/drafts', 'build/m2c_sweep/all']:
        (ROOT / NAME).mkdir(parents=True)
      (ROOT / 'include/m2c/m2c_prelude.h').write_text('typedef signed long s32;\n')
      (ROOT / 'src/game/tu_example.c').write_text(
        'Node *fn_80000001(Node *ARG);\n'
        'Node *fn_80000002(Node *ARG);\n'
        'Node *fn_80000003(Node *ARG);\n'
        'Vec fn_80000004(Node *ARG);\n'
        'void fn_80000005(Node *ARG);\n'
        'Node *fn_80000006(Node *ARG, s32 EXTRA);\n'
        'void *fn_80000007(void *ARG);\n'
        'Node *fn_80000008(Node *ARG);\n'
        'void fn_80000003(void *ARG) { }\n')
      for NAME, SIG in {
        'fn_80000001': 'void fn_80000001(const void *ARG)',
        'fn_80000002': 's32 fn_80000002(void *ARG)',
        'fn_80000004': 'void fn_80000004(void *ARG)',
        'fn_80000005': 'void fn_80000005(void *ARG)',
        'fn_80000006': 'void fn_80000006(void *ARG)',
        'fn_80000007': 'void fn_80000007(void *ARG)',
        'fn_80000008': 'void fn_80000008(Node *ARG)',
      }.items():
        (ROOT / 'build/m2c_sweep/all' / (NAME + '.c')).write_text(SIG + ' { }\n')
      RESULT = subprocess.run([sys.executable, str(SCRIPT)], cwd=ROOT, capture_output=True, text=True, check=True)
      PROTOTYPES = {LINE for LINE in RESULT.stdout.splitlines() if 'fn_' in LINE}
      SELF.assertEqual(PROTOTYPES, {
        'void * fn_80000001(const void *ARG);',
        's32 fn_80000002(void *ARG);',
        'void fn_80000003(void *ARG);',
        'void fn_80000004(void *ARG);',
        'void fn_80000005(void *ARG);',
        'void fn_80000006(void *ARG);',
        'void *fn_80000007(void *ARG);',
        'void * fn_80000008(void *ARG);',
      })


  def test_configured_definition_and_caller_agree_on_inferred_return(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'tu_definition.c':
       's32 fn_80000005(Unit *UNIT) { }\n'
       'void fn_80000002(Unit *UNIT) { }\n'
       'unsigned long long fn_80000003(Unit *UNIT) { }\n'
       'f64 fn_80000004(Unit *UNIT) { }\n',
       'tu_caller.c':
       's32 fn_80000005(Unit *UNIT);\n'
       'void fn_80000002(Unit *UNIT);\n'
       'unsigned long long fn_80000003(Unit *UNIT);\n'
       'f64 fn_80000004(Unit *UNIT);\n'
       'void fn_800000F0(void *ARG) { fn_80000005(ARG); }\n'},
      {'fn_80000005.c':'s8 fn_80000005(void *arg0) { }\n',
       'fn_80000002.c':'s32 fn_80000002(void *arg0) { }\n',
       'fn_80000003.c':'s32 fn_80000003(void *arg0) { }\n',
       'fn_80000004.c':'s32 fn_80000004(void *arg0) { }\n'})
    SELF.assertEqual(PROTOTYPES, {
      's32 fn_80000005(void *arg0);', 'void fn_80000002(void *arg0);',
      'unsigned long long fn_80000003(void *arg0);', 'f64 fn_80000004(void *arg0);',
      'void fn_800000F0(void *ARG);'})

  def test_corroborated_return_keeps_inferred_primitive_parameters(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'fn_80000001.c':'s32 fn_80000001(Unit *UNIT, s16 FLAGS) { }\n',
       'tu_caller.c':'s32 fn_80000001(Unit *UNIT, s16 FLAGS);\n'},
      {'fn_80000001.c':'s8 fn_80000001(const void *ARG, s32 FLAGS) { }\n'})
    SELF.assertEqual(PROTOTYPES, {'s32 fn_80000001(const void *ARG, s32 FLAGS);'})

  def test_configured_return_requires_matching_configured_caller(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'tu_definition.c':
       's32 fn_80000001(Unit *UNIT) { }\n'
       's32 fn_80000002(Unit *UNIT) { }\n'
       's32 fn_80000003(Unit *UNIT) { }\n'
       's32 fn_80000004(Unit *UNIT) { }\n'
       's32 fn_80000005(Unit *UNIT) { }\n'
       's32 fn_80000006(Unit *UNIT) { }\n',
       'tu_caller.c':
       's16 fn_80000003(Unit *UNIT);\n'
       's32 fn_80000004(Unit *UNIT);\n'
       's16 fn_80000004(Unit *UNIT);\n'
       's32 fn_80000005(Unit *LEFT, Unit *RIGHT);\n'
       's32 fn_80000006();\n',
       'tu_unconfigured.c':'s32 fn_80000002(Unit *UNIT);\n'},
      {f'fn_{INDEX:08X}.c':f's8 fn_{INDEX:08X}(void *ARG) {{ }}\n' for INDEX in range(0x80000001, 0x80000007)},
      ['tu_definition.c', 'tu_caller.c'])
    SELF.assertEqual(PROTOTYPES, {f's8 fn_{INDEX:08X}(void *ARG);' for INDEX in range(0x80000001, 0x80000007)})

  def test_configured_return_requires_unambiguous_normalizable_definition(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'tu_one.c':
       's32 fn_80000001(Unit *UNIT) { }\n'
       's32 fn_80000002(Unit *UNIT) { }\n'
       'Vec fn_80000003(Unit *UNIT) { }\n'
       'M2C_UNK fn_80000004(Unit *UNIT) { }\n'
       'Unit *fn_80000005(Unit *UNIT) { }\n'
       'void *fn_80000006(Unit *UNIT) { }\n'
       's32 fn_80000007(Vec VALUE) { }\n',
       'tu_two.c':
       'void fn_80000001(Unit *UNIT) { }\n'
       's32 fn_80000002(Unit *UNIT) { }\n',
       'tu_caller.c': ''.join(f's32 fn_{INDEX:08X}(Unit *UNIT);\n' for INDEX in range(0x80000001, 0x80000009)),
       'fn_80000008.c':'s32 fn_80000008(Unit *UNIT) { }\n'},
      {f'fn_{INDEX:08X}.c':f's8 fn_{INDEX:08X}(void *ARG) {{ }}\n' for INDEX in range(0x80000001, 0x80000009)},
      ['tu_one.c', 'tu_two.c', 'tu_caller.c'])
    SELF.assertEqual(PROTOTYPES, {f's8 fn_{INDEX:08X}(void *ARG);' for INDEX in range(0x80000001, 0x80000009)})

  def test_configured_return_preserves_pointer_and_unknown_evidence(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'tu_definition.c': ''.join(f's32 fn_{INDEX:08X}(Unit *UNIT) {{ }}\n' for INDEX in range(0x80000001, 0x80000005)),
       'tu_caller.c':
       's32 fn_80000001(Unit *UNIT);\n'
       's32 fn_80000002(Unit *UNIT);\n'
       's32 fn_80000003(Unit *UNIT);\n'
       'Node *fn_80000003(Unit *UNIT);\n'
       's32 fn_80000004(Unit *UNIT);\n'
       'M2C_UNK fn_80000004(Unit *UNIT);\n'},
      {'fn_80000001.c':'void *fn_80000001(void *ARG) { }\n',
       'fn_80000002.c':'M2C_UNK fn_80000002(void *ARG) { }\n',
       'fn_80000003.c':'s8 fn_80000003(void *ARG) { }\n',
       'fn_80000004.c':'s8 fn_80000004(void *ARG) { }\n'})
    SELF.assertEqual(PROTOTYPES, {
      'void *fn_80000001(void *ARG);', 'M2C_UNK fn_80000002(void *ARG);',
      's8 fn_80000003(void *ARG);', 's8 fn_80000004(void *ARG);'})

  def test_configured_return_requires_equal_fixed_arity_before_parameter_repair(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'tu_example.c':
       's32 fn_80000001(Unit *LEFT, Unit *RIGHT) { }\n'
       's32 fn_80000002() { }\n'
       's32 fn_80000003(Unit *UNIT, ...) { }\n'
       's32 fn_80000004(Unit *UNIT) { }\n',
       'tu_caller.c':
       's32 fn_80000001(Unit *LEFT, Unit *RIGHT);\n'
       's32 fn_80000002(void);\n'
       's32 fn_80000003(Unit *UNIT, ...);\n'
       's32 fn_80000004(Unit *UNIT);\n'},
      {'fn_80000001.c':'s8 fn_80000001(void *ARG) { }\n',
       'fn_80000002.c':'s8 fn_80000002(void) { }\n',
       'fn_80000003.c':'s8 fn_80000003(void *ARG) { }\n',
       'fn_80000004.c':'s8 fn_80000004(void *ARG, ...) { }\n'})
    SELF.assertEqual(PROTOTYPES, {
      's8 fn_80000001(void *LEFT, void *RIGHT);', 's32 fn_80000002();',
      's8 fn_80000003(void *ARG);', 's8 fn_80000004(void *ARG, ...);'})

  def test_configured_opaque_return_does_not_override_primitive_definitions(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'tu_opaque.c':'s32 fn_80000001(Unit *UNIT) { }\n',
       'fn_80000001.c':'s16 fn_80000001(void *ARG) { }\n',
       'fn_80000002.c':'void fn_80000002(void *ARG) { }\n',
       'tu_caller.c':'s32 fn_80000001(Unit *UNIT);\nvoid fn_80000002(void *ARG);\n'},
      {'fn_80000001.c':'s8 fn_80000001(void *ARG) { }\n',
       'fn_80000002.c':'s8 fn_80000002(void *ARG) { }\n'},
      ['tu_opaque.c', 'fn_80000002.c', 'tu_caller.c'])
    SELF.assertEqual(PROTOTYPES, {'s16 fn_80000001(void *ARG);', 'void fn_80000002(void *ARG);'})



  def test_definition_forward_declaration_is_not_independent_caller_evidence(SELF):
    PROTOTYPES = SELF.generate_fixture(
      {'fn_80000001.c':'s32 fn_80000001(Unit *UNIT);\ns32 fn_80000001(Unit *UNIT) { }\n'},
      {'fn_80000001.c':'s8 fn_80000001(void *ARG) { }\n'})
    SELF.assertEqual(PROTOTYPES, {'s8 fn_80000001(void *ARG);'})


if __name__ == '__main__':
  unittest.main()
