import subprocess as SUBPROCESS
import tempfile as TEMPFILE
import unittest as UNITTEST
from pathlib import Path as PATH
from unittest.mock import patch as PATCH
import mwcc_graph as GRAPH


TRACE='''MWDBG ==== function target
MWDBG vreg r32 = X (local)
MWDBG vreg r33 = Y (local)
MWDBG vreg r34 = @1 (fe-temp)
MWDBG ==== COLORING class 4 (GPR) target
MWDBG ---- GRAPH (before simplify) class=4(GPR) K=29 virt=32..34 first_fe=34 last_temp=35
MWDBG node r32 name=X deg=2 cost=0 flags=0 nb(2)={0 33}
MWDBG node r33 name=Y deg=2 cost=0 flags=48 absorbed nb(2)={0 32}
MWDBG node r34 name=@1 deg=2 cost=0 flags=4 coalesced-into=33 nb(2)={1 32}
MWDBG color r33 (Y) -> 3 from mask 00001ff8
MWDBG color r32 (X) -> 4 from mask 00001ff0
MWDBG ==== AFTER REGISTER COLORING (target)
'''


class GraphTests(UNITTEST.TestCase):
  def test_aliases_absorbed_roots_and_observed_order(SELF):
    DATA=GRAPH.parse_native(TRACE,'target','gpr')
    MODEL,ORDER=GRAPH.replay(DATA)
    SELF.assertEqual(ORDER,[32,33])
    SELF.assertEqual(DATA['nodes'][34]['phys'],3)
    SELF.assertEqual(MODEL.colour(ORDER),([33,32],{33:3,32:4}))

  def test_fpr_class_and_color_pool(SELF):
    TEXT=TRACE.replace('(GPR)','(FPR)').replace('class 4','class 3').replace('class=4','class=3').replace('K=29','K=32')
    TEXT=TEXT.replace('vreg r','vreg f').replace('node r','node f').replace('-> 3 from','-> 1 from').replace('-> 4 from','-> 2 from')
    DATA=GRAPH.parse_native(TEXT,'target','fpr')
    MODEL,ORDER=GRAPH.replay(DATA)
    SELF.assertEqual(MODEL.colour(ORDER)[1],{33:1,32:2})

  def test_exact_function_selection_ignores_substring_matches(SELF):
    TEXT=TRACE.replace('target','target_other')+TRACE
    SELF.assertEqual(GRAPH.parse_native(TEXT,'target','gpr')['function'],'target')
    with SELF.assertRaisesRegex(ValueError,'exactly one'):
      GRAPH.parse_native(TRACE+TRACE,'target','gpr')

  def test_truncated_color_capture_rejects(SELF):
    TEXT=TRACE.replace('MWDBG color r32 (X) -> 4 from mask 00001ff0\n','')
    with SELF.assertRaisesRegex(ValueError,'incomplete'):
      GRAPH.parse_native(TEXT,'target','gpr')

  def test_repeated_spill_graph_rejects(SELF):
    TEXT=TRACE+TRACE[TRACE.index('MWDBG ---- GRAPH'):]
    with SELF.assertRaisesRegex(ValueError,'repeated passes'):
      GRAPH.parse_native(TEXT,'target','gpr')

  def test_duplicate_neighbors_reject(SELF):
    with SELF.assertRaisesRegex(ValueError,'neighbor count'):
      GRAPH.parse_native(TRACE.replace('{0 33}','{33 33}'),'target','gpr')

  def test_missing_virtual_neighbor_rejects(SELF):
    with SELF.assertRaisesRegex(ValueError,'missing virtual'):
      GRAPH.parse_native(TRACE.replace('{0 33}','{0 99}'),'target','gpr')

  def test_alias_cycle_rejects(SELF):
    with SELF.assertRaisesRegex(ValueError,'alias chain'):
      GRAPH.parse_native(TRACE.replace('coalesced-into=33','coalesced-into=34'),'target','gpr')

  def test_unknown_graph_annotation_rejects(SELF):
    with SELF.assertRaisesRegex(ValueError,'unsupported graph row'):
      GRAPH.parse_native(TRACE.replace('absorbed','unknown'),'target','gpr')

  def test_observed_color_mismatch_refuses_predictions(SELF):
    DATA=GRAPH.parse_native(TRACE.replace('-> 4 from','-> 5 from'),'target','gpr')
    with SELF.assertRaisesRegex(ValueError,'predictions refused'):
      GRAPH.replay(DATA)

  def test_color_order_mismatch_refuses_predictions(SELF):
    DATA=GRAPH.parse_native(TRACE,'target','gpr')
    DATA['observed_order'].reverse()
    with SELF.assertRaisesRegex(ValueError,'predictions refused'):
      GRAPH.replay(DATA)

  def test_manual_targets_and_freezing_others(SELF):
    DATA=GRAPH.parse_native(TRACE,'target','gpr')
    SELF.assertEqual(GRAPH.targets(DATA,'X=3',False),{32:3})
    SELF.assertEqual(GRAPH.targets(DATA,'X=3',True),{32:3,33:3})
    for SPECIFICATION in ['missing=3','r34=3','X=32','X=3,r32=4','f32=3','X=f3']:
      with SELF.subTest(SPECIFICATION=SPECIFICATION),SELF.assertRaises(ValueError):
        GRAPH.targets(DATA,SPECIFICATION,False)

  def test_ambiguous_names_require_vreg_ids(SELF):
    DATA=GRAPH.parse_native(TRACE,'target','gpr')
    DATA['nodes'][33]['name']='X'
    with SELF.assertRaisesRegex(ValueError,'ambiguous'):
      GRAPH.targets(DATA,'X=3',False)
    SELF.assertEqual(GRAPH.targets(DATA,'r32=3',False),{32:3})

  def test_different_complete_objects_reject_before_graph_replay(SELF):
    with TEMPFILE.TemporaryDirectory() as DIRECTORY:
      ROOT=PATH(DIRECTORY);SOURCE=ROOT/'input.c';SOURCE.write_text('void target(void) {}\n')
      def NATIVE(COMMAND,**OPTIONS):
        (ROOT/'native/input.o').write_bytes(b'native object')
        return SUBPROCESS.CompletedProcess(COMMAND,0,TRACE,'')
      def STOCK(INPUT,OUTPUT,VERSION,FLAGS):
        PATH(OUTPUT).write_bytes(b'different stock object')
      with PATCH.object(GRAPH.SUBPROCESS,'run',side_effect=NATIVE),PATCH.object(GRAPH.SIM,'compile_obj',side_effect=STOCK):
        with SELF.assertRaisesRegex(ValueError,'complete stock/instrumented'):
          GRAPH.capture(SOURCE,'target',ROOT,'')

  def test_existing_output_directory_is_preserved(SELF):
    with TEMPFILE.TemporaryDirectory() as DIRECTORY:
      MARKER=PATH(DIRECTORY)/'keep';MARKER.write_bytes(b'preserved')
      RUN=SUBPROCESS.run(['python3','tools/mwcc_graph.py','target','missing.c','--out',DIRECTORY],capture_output=True,text=True)
      SELF.assertNotEqual(RUN.returncode,0)
      SELF.assertEqual(MARKER.read_bytes(),b'preserved')
      SELF.assertEqual(list(PATH(DIRECTORY).iterdir()),[MARKER])

  def test_source_mutation_during_capture_rejects(SELF):
    with TEMPFILE.TemporaryDirectory() as DIRECTORY:
      ROOT=PATH(DIRECTORY);SOURCE=ROOT/'input.c';SOURCE.write_text('void target(void) {}\n')
      def NATIVE(COMMAND,**OPTIONS):
        (ROOT/'native/input.o').write_bytes(b'same object')
        return SUBPROCESS.CompletedProcess(COMMAND,0,TRACE,'')
      def STOCK(INPUT,OUTPUT,VERSION,FLAGS):
        PATH(OUTPUT).write_bytes(b'same object')
        SOURCE.write_text('void changed(void) {}\n')
      with PATCH.object(GRAPH.SUBPROCESS,'run',side_effect=NATIVE),PATCH.object(GRAPH.SIM,'compile_obj',side_effect=STOCK):
        with SELF.assertRaisesRegex(ValueError,'source changed'):
          GRAPH.capture(SOURCE,'target',ROOT,'')


if __name__=='__main__':
  UNITTEST.main()
