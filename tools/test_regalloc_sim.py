import unittest
from pathlib import Path
import tempfile
import regalloc_sim as SIM

from regalloc_sim import Model, load_graph, mask_ops


class OperandMaskTests(unittest.TestCase):
  def test_quoted_local_constant_matches_named_constant(SELF):
    SELF.assertEqual(mask_ops('f1, "@33"@sda21(r0)'), mask_ops('f1, lbl_80379E20@sda21(r0)'))

  def test_quoted_local_address_matches_named_address(SELF):
    SELF.assertEqual(mask_ops('r3, "@42"@ha'), mask_ops('r4, lbl_8028AD18@ha'))

  def test_register_changes_are_ignored(SELF):
    SELF.assertEqual(mask_ops('r3, 0x34(r29)'), mask_ops('r4, 0x34(r27)'))

  def test_displacement_changes_are_retained(SELF):
    SELF.assertNotEqual(mask_ops('r3, 0x34(r29)'), mask_ops('r3, 0x38(r29)'))

  def test_immediate_changes_are_retained(SELF):
    SELF.assertNotEqual(mask_ops('r3, -0x1'), mask_ops('r3, 0x1'))


class SpillCostTests(unittest.TestCase):
  def test_graph_retains_raw_cost(SELF):
    with tempfile.TemporaryDirectory() as DIRECTORY:
      FILE = Path(DIRECTORY) / 'graph.txt'
      FILE.write_text('r32 -> r31 VALUE\n  flags:\n  cost: 49\n  adjusted cost: 1.53\n  neighbors: 1 (r0)\n')
      SELF.assertEqual(load_graph(str(FILE), 'r')[32]['cost'], 49)

  def test_multiple_stuck_webs_follow_cost(SELF):
    NODES = {
      32: {'nb': [0, 33, 34], 'cost': 100, 'flags': ''},
      33: {'nb': [0, 32, 34], 'cost': 6, 'flags': ''},
      34: {'nb': [0, 32, 33], 'cost': 3, 'flags': ''},
    }
    ORDER, COLOURS = Model(NODES, 'gpr', 2).colour([32, 33, 34])
    SELF.assertEqual(ORDER, [32, 33, 34])
    SELF.assertEqual(COLOURS, {32: 3, 33: 4, 34: 5})

  def test_spill_cost_is_adjusted_by_remaining_degree(SELF):
    NODES = {
      32: {'nb': [0, 3, 4, 33], 'cost': 12, 'flags': ''},
      33: {'nb': [0, 32], 'cost': 8, 'flags': ''},
    }
    ORDER, COLOURS = Model(NODES, 'gpr', 2).colour([32, 33])
    SELF.assertEqual(ORDER, [33, 32])
    SELF.assertEqual(COLOURS, {33: 3, 32: 5})


class StuckTieTests(unittest.TestCase):
  def test_equal_cost_per_neighbour_picks_the_highest_vreg(SELF):
    # the compiler scans its stuck list newest vreg first and keeps the first minimum
    NODES = {
      32: {'nb': [0, 33], 'cost': 3, 'flags': ''},
      33: {'nb': [0, 32], 'cost': 3, 'flags': ''},
    }
    # 33 is pushed first, so it is coloured last
    ORDER, COLOURS = Model(NODES, 'gpr', 2).colour([32, 33])
    SELF.assertEqual(ORDER, [32, 33])


class PinTests(unittest.TestCase):
  def test_pinned_volatile_leaves_the_colour_set(SELF):
    NODES = {32: {'nb': [0, 3, 4, 5, 6, 7, 8, 9, 10, 12], 'cost': 1, 'flags': ''}}
    SELF.assertEqual(Model(NODES, 'gpr', 29).colour([32])[1], {32: 11})
    SELF.assertEqual(Model(NODES, 'gpr', 28, {11}).colour([32])[1], {32: 31})

  def test_pinned_callee_saved_register_is_skipped(SELF):
    NODES = {32: {'nb': list(range(0, 13)), 'cost': 1, 'flags': ''}}
    SELF.assertEqual(Model(NODES, 'gpr', 28, {31}).colour([32])[1], {32: 30})

  def test_detect_pins_reads_written_registers_only(SELF):
    TEXT = 'void f(register int a) { asm { mr r11, a; mr a, r11 } asm { stw r12, 0(r11) cmpwi r10, 0 } }'
    SELF.assertEqual(SIM.detect_pins(TEXT, 'r'), {11})

  def test_detect_pins_ignores_reserved_registers(SELF):
    SELF.assertEqual(SIM.detect_pins('void f(void) { asm { mr r1, r3 } }', 'r'), set())

  def test_function_body_limits_detection(SELF):
    TEXT = 'void a(void) { asm { li r4, 1 } }\nvoid b(int x) { if (x) { x++; } asm { li r5, 2 } }'
    SELF.assertEqual(SIM.detect_pins(SIM.function_body(TEXT, 'b'), 'r'), {5})


class SearchTargetTests(unittest.TestCase):
  def setUp(SELF):
    SELF.BUILD = getattr(SIM, 'search_targets', None)
    SELF.assertTrue(callable(SELF.BUILD), 'mapped-register target selection is not implemented')
    SELF.NODES = {
      32: {'nb': [0, 33], 'cost': 1, 'flags': '', 'name': 'COUNT', 'phys': 4},
      33: {'nb': [0, 32], 'cost': 1, 'flags': '', 'name': '@P', 'phys': 3},
    }
    SELF.ORDER = [32, 33]
    SELF.ROLE = {32: 'temp', 33: 'temp'}
    SELF.MODEL = Model(SELF.NODES, 'gpr', 29)

  def test_exact_volatiles_find_a_repair_for_swapped_registers(SELF):
    TARGET = SELF.BUILD(SELF.NODES, SELF.ORDER, {32: 3, 33: 4}, True)
    RESULT = SIM.search(SELF.MODEL, SELF.ORDER, SELF.ROLE, TARGET, 1, 1, 8)
    SELF.assertEqual(RESULT['base'], 0)
    SELF.assertEqual(RESULT['full'], 2)
    SELF.assertTrue(RESULT['results'])
    SELF.assertEqual(SELF.MODEL.colour(RESULT['results'][0][2])[1], {32: 3, 33: 4})

  def test_default_search_still_accepts_other_volatile_registers(SELF):
    TARGET = SELF.BUILD(SELF.NODES, SELF.ORDER, {32: 3, 33: 4})
    RESULT = SIM.search(SELF.MODEL, SELF.ORDER, SELF.ROLE, TARGET, 0, 1, 8)
    SELF.assertEqual(RESULT['base'], 2)
    SELF.assertEqual(RESULT['full'], 2)

  def test_default_search_keeps_callee_saved_targets_exact(SELF):
    TARGET = SELF.BUILD(SELF.NODES, SELF.ORDER, {32: 31, 33: 4})
    RESULT = SIM.search(SELF.MODEL, SELF.ORDER, SELF.ROLE, TARGET, 0, 1, 8)
    SELF.assertEqual(RESULT['base'], 1)
    SELF.assertEqual(RESULT['full'], 2)

  def test_unavailable_or_inactive_webs_do_not_inflate_target_count(SELF):
    NODES = dict(SELF.NODES)
    NODES[34] = {'nb': [0], 'cost': 1, 'flags': '', 'name': '@UNUSED', 'phys': 5}
    TARGET = SELF.BUILD(NODES, SELF.ORDER, {32: 3, 33: 4, 34: 5, 99: 6}, True)
    RESULT = SIM.search(SELF.MODEL, SELF.ORDER, SELF.ROLE, TARGET, 1, 1, 8)
    SELF.assertEqual(RESULT['base'], 0)
    SELF.assertEqual(RESULT['full'], 2)
    SELF.assertEqual(RESULT['results'][0][0], 2)


if __name__ == '__main__':
  unittest.main()
