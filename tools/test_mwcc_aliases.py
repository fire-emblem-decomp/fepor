from pathlib import Path
import json
import shlex
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest import mock
import warnings

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from mwcc_aliases import export_aliases
from tools import project

sys.path.insert(0, str(Path(__file__).resolve().parent / 'libsync'))
from elfdol import Elf, sext16
from codeonly import CFLAGS

REPO = Path(__file__).resolve().parent.parent


def fixture(PATH, SECTION='.sdata2'):
  NAMES = ['', '.text', SECTION, '.rela.text', '.comment', '.symtab', '.strtab', '.shstrtab']
  STRINGS = bytearray(b'\0')
  OFFSETS = {}
  for NAME in ('WORD0', 'WORD4', 'BIAS8', 'BIAS16', 'OWNER', 'EXTERNAL'):
    OFFSETS[NAME] = len(STRINGS)
    STRINGS.extend(NAME.encode() + b'\0')
  SYMBOLS = [(0, 0, 0, 0, 0, 0), (0, 0, 0, 3, 0, 1), (0, 0, 0, 3, 0, 2)]
  for NAME, OFFSET, SIZE in (('WORD0', 0, 4), ('WORD4', 4, 4), ('BIAS8', 8, 8), ('BIAS16', 16, 8)):
    SYMBOLS.append((OFFSETS[NAME], OFFSET, SIZE, 1, 0, 2))
  SYMBOLS.extend([(OFFSETS['OWNER'], 0, 8, 0x12, 0, 1), (OFFSETS['EXTERNAL'], 0, 0, 0x10, 0, 0)])
  COMMENT = bytearray(b'CodeWarrior' + bytes(33))
  for _, _, SIZE, INFO, _, _ in SYMBOLS:
    COMMENT.extend(struct.pack('>II', 8 if SIZE == 8 or INFO == 3 else 4, 0))
  SECNAMES = bytearray(b'\0')
  NAME_OFFSETS = [0]
  for NAME in NAMES[1:]:
    NAME_OFFSETS.append(len(SECNAMES))
    SECNAMES.extend(NAME.encode() + b'\0')
  CONTENT = [b'', bytes.fromhex('480000004e800020'), bytes.fromhex('3fa000004020000043300000800000004330000000000000'), struct.pack('>IIi', 0, (8 << 8) | 10, 0), COMMENT, b''.join(struct.pack('>IIIBBH', *ROW) for ROW in SYMBOLS), STRINGS, SECNAMES]
  TYPES = [0, 1, 1, 4, 1, 2, 3, 3]
  FLAGS = [0, 6, 2, 0, 0, 0, 0, 0]
  ALIGNS = [0, 4, 8, 4, 1, 4, 1, 1]
  DATA = bytearray(52)
  HEADERS = []
  for I in range(len(NAMES)):
    DATA.extend(bytes((-len(DATA)) % max(ALIGNS[I], 1)))
    OFFSET = len(DATA) if I else 0
    DATA.extend(CONTENT[I])
    LINK = 5 if I == 3 else 6 if I == 5 else 0
    INFO = 1 if I == 3 else 7 if I == 5 else 0
    HEADERS.append((NAME_OFFSETS[I], TYPES[I], FLAGS[I], 0, OFFSET, len(CONTENT[I]), LINK, INFO, ALIGNS[I], 12 if I == 3 else 16 if I == 5 else 0))
  DATA.extend(bytes((-len(DATA)) % 4))
  SHOFF = len(DATA)
  for HEADER in HEADERS:
    DATA.extend(struct.pack('>10I', *HEADER))
  struct.pack_into('>16sHHIIIIIHHHHHH', DATA, 0, b'\x7fELF\x01\x02\x01' + bytes(9), 1, 20, 1, 0, 0, SHOFF, 0, 52, 0, 0, 40, 8, 7)
  PATH.write_bytes(DATA)


class AliasTests(unittest.TestCase):
  def setUp(SELF):
    SELF.enterContext(warnings.catch_warnings())
    warnings.simplefilter('ignore', ResourceWarning)
    SELF.TEMP = tempfile.TemporaryDirectory(prefix='mwcc_aliases_')
    SELF.addCleanup(SELF.TEMP.cleanup)
    SELF.INPUT = Path(SELF.TEMP.name) / 'input.o'
    SELF.OUTPUT = Path(SELF.TEMP.name) / 'output.o'
    fixture(SELF.INPUT)
    SELF.ALIASES = [
      {'name': 'ALIAS_WORD', 'section': '.sdata2', 'offset': 4, 'bytes': '40200000'},
      {'name': 'ALIAS_BIAS', 'section': '.sdata2', 'offset': 8, 'bytes': '4330000080000000'},
    ]

  def test_symbols_relocations_runtime_and_comment_prefix_preserved(SELF):
    export_aliases(SELF.INPUT, SELF.OUTPUT, SELF.ALIASES)
    BEFORE, AFTER = Elf(str(SELF.INPUT)), Elf(str(SELF.OUTPUT))
    SELF.assertEqual(AFTER.syms[:len(BEFORE.syms)], BEFORE.syms)
    SELF.assertEqual(AFTER.rels, BEFORE.rels)
    for I, SECTION in enumerate(BEFORE.secs):
      SELF.assertEqual(AFTER.secs[I]['align'], SECTION['align'])
      OLD_SHOFF = struct.unpack_from('>I', BEFORE.D, 32)[0]
      NEW_SHOFF = struct.unpack_from('>I', AFTER.D, 32)[0]
      SELF.assertEqual(BEFORE.D[OLD_SHOFF + 40 * I:OLD_SHOFF + 40 * I + 16], AFTER.D[NEW_SHOFF + 40 * I:NEW_SHOFF + 40 * I + 16])
      if SECTION['name'] not in ('.symtab', '.strtab', '.comment'):
        SELF.assertEqual(AFTER.sec_bytes(I), BEFORE.sec_bytes(I))
    CI, = BEFORE.sec_index('.comment')
    ORIGINAL = BEFORE.sec_bytes(CI)
    SELF.assertEqual(AFTER.sec_bytes(CI)[:len(ORIGINAL)], ORIGINAL)
    SELF.assertEqual(len(AFTER.sec_bytes(CI)), len(ORIGINAL) + 16)
    for ALIAS, SYMBOL in zip(SELF.ALIASES, AFTER.syms[len(BEFORE.syms):]):
      SELF.assertEqual(SYMBOL, dict(name=ALIAS['name'], value=ALIAS['offset'], size=0, type=3, bind=1, shndx=2))
    SELF.assertEqual(AFTER.sec_bytes(CI)[len(ORIGINAL):], struct.pack('>IIII', 4, 0, 8, 0))

  def test_rejects_alias_inside_object(SELF):
    SELF.ALIASES[0].update(offset=12, bytes='80000000')
    SELF.reject()

  def test_retains_only_requested_original_constant(SELF):
    SELF.ALIASES[0]['retain'] = True
    export_aliases(SELF.INPUT, SELF.OUTPUT, SELF.ALIASES)
    BEFORE, AFTER = Elf(str(SELF.INPUT)), Elf(str(SELF.OUTPUT))
    CI, = BEFORE.sec_index('.comment')
    EXPECTED = bytearray(BEFORE.sec_bytes(CI))
    OI, = [I for I, SYMBOL in enumerate(BEFORE.syms) if SYMBOL['name'] == 'WORD4']
    EXPECTED[44 + 8 * OI + 5] |= 8
    SELF.assertEqual(AFTER.sec_bytes(CI)[:len(EXPECTED)], EXPECTED)
    SELF.assertEqual(AFTER.syms[:len(BEFORE.syms)], BEFORE.syms)
    SELF.assertEqual(AFTER.rels, BEFORE.rels)
    for I, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.symtab', '.strtab', '.comment'):
        SELF.assertEqual(AFTER.sec_bytes(I), BEFORE.sec_bytes(I))

  def test_accepts_and_preserves_stock_mwcc_sdata2_flags(SELF):
    DATA = bytearray(SELF.INPUT.read_bytes())
    SHOFF = struct.unpack_from('>I', DATA, 32)[0]
    struct.pack_into('>I', DATA, SHOFF + 2 * 40 + 8, 3)
    SELF.INPUT.write_bytes(DATA)
    export_aliases(SELF.INPUT, SELF.OUTPUT, SELF.ALIASES)
    RESULT = SELF.OUTPUT.read_bytes()
    NEW_SHOFF = struct.unpack_from('>I', RESULT, 32)[0]
    SELF.assertEqual(struct.unpack_from('>I', RESULT, NEW_SHOFF + 2 * 40 + 8)[0], 3)

  def test_rejects_wrong_expected_bytes(SELF):
    SELF.ALIASES[0]['bytes'] = '00000000'
    SELF.reject()

  def test_rejects_existing_symbol_name(SELF):
    SELF.ALIASES[0]['name'] = 'WORD0'
    SELF.reject()

  def test_rejects_wrong_object_extent(SELF):
    SELF.ALIASES[1]['bytes'] = '43300000'
    SELF.reject()

  def test_rejects_wrong_comment_shape_without_writing(SELF):
    ELF = Elf(str(SELF.INPUT))
    CI, = ELF.sec_index('.comment')
    DATA = bytearray(ELF.D)
    DATA[ELF.secs[CI]['off']] = 0
    SELF.INPUT.write_bytes(DATA)
    SELF.reject()

  def test_failed_atomic_replace_preserves_inplace_original(SELF):
    ORIGINAL = SELF.INPUT.read_bytes()
    with mock.patch('os.replace', side_effect=OSError('simulated replacement failure')):
      with SELF.assertRaises(OSError):
        export_aliases(SELF.INPUT, SELF.INPUT, SELF.ALIASES)
    SELF.assertEqual(SELF.INPUT.read_bytes(), ORIGINAL)
    SELF.assertEqual(list(Path(SELF.TEMP.name).iterdir()), [SELF.INPUT])

  def test_rejects_sdata2_without_file_backed_storage(SELF):
    DATA = bytearray(SELF.INPUT.read_bytes())
    SHOFF = struct.unpack_from('>I', DATA, 32)[0]
    struct.pack_into('>I', DATA, SHOFF + 2 * 40 + 4, 8)
    SELF.INPUT.write_bytes(DATA)
    SELF.reject()

  def test_cli_processes_paths_with_spaces_inplace(SELF):
    TARGET = SELF.INPUT.with_name('object with spaces.o')
    TARGET.write_bytes(SELF.INPUT.read_bytes())
    MANIFEST = TARGET.with_name('manifest with spaces.json')
    MANIFEST.write_text(json.dumps(SELF.ALIASES))
    RESULT = subprocess.run([sys.executable, str(Path(__file__).with_name('mwcc_aliases.py')), str(TARGET), str(MANIFEST)], capture_output=True, text=True)
    SELF.assertEqual(RESULT.returncode, 0, RESULT.stderr)
    SELF.assertEqual([SYMBOL['name'] for SYMBOL in Elf(str(TARGET)).syms[-2:]], ['ALIAS_WORD', 'ALIAS_BIAS'])

  def test_exports_complete_rodata_objects_without_changing_old_records(SELF):
    fixture(SELF.INPUT, '.rodata')
    for ALIAS in SELF.ALIASES:
      ALIAS['section'] = '.rodata'
    export_aliases(SELF.INPUT, SELF.OUTPUT, SELF.ALIASES)
    SELF.check_old_records()
    RESULT = Elf(str(SELF.OUTPUT))
    SI, = RESULT.sec_index('.rodata')
    SELF.assertEqual([(SYMBOL['shndx'], SYMBOL['value']) for SYMBOL in RESULT.syms[-2:]], [(SI, 4), (SI, 8)])

  def test_existing_global_undefined_reference_keeps_its_index(SELF):
    SELF.ALIASES[0]['name'] = 'EXTERNAL'
    export_aliases(SELF.INPUT, SELF.OUTPUT, SELF.ALIASES)
    SELF.check_old_records()
    RESULT = Elf(str(SELF.OUTPUT))
    UNDEFINED, DEFINED = [SYMBOL for SYMBOL in RESULT.syms if SYMBOL['name'] == 'EXTERNAL']
    SELF.assertEqual(UNDEFINED, dict(name='EXTERNAL', value=0, size=0, type=0, bind=1, shndx=0))
    SELF.assertEqual(DEFINED, dict(name='EXTERNAL', value=4, size=0, type=3, bind=1, shndx=2))

  def test_rejects_unsupported_existing_symbols(SELF):
    CASES = {
      'defined': (4, 4, 0x11, 2),
      'local': (0, 0, 0, 0),
      'weak': (0, 0, 0x20, 0),
      'section': (0, 0, 0x13, 2),
      'value': (4, 0, 0x10, 0),
      'size': (0, 4, 0x10, 0),
      'object': (0, 0, 0x11, 0),
      'function': (0, 0, 0x12, 0),
    }
    SELF.ALIASES[0]['name'] = 'EXTERNAL'
    for NAME, (VALUE, SIZE, INFO, SHNDX) in CASES.items():
      with SELF.subTest(case=NAME):
        fixture(SELF.INPUT)
        ELF = Elf(str(SELF.INPUT))
        ST, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 2]
        INDEX, = [I for I, SYMBOL in enumerate(ELF.syms) if SYMBOL['name'] == 'EXTERNAL']
        DATA = bytearray(ELF.D)
        OFFSET = ST['off'] + 16 * INDEX
        struct.pack_into('>IIBBH', DATA, OFFSET + 4, VALUE, SIZE, INFO, 0, SHNDX)
        SELF.INPUT.write_bytes(DATA)
        SELF.reject()

  def test_rejects_two_existing_undefined_records(SELF):
    ELF = Elf(str(SELF.INPUT))
    ST, = [SECTION for SECTION in ELF.secs if SECTION['type'] == 2]
    DATA = bytearray(ELF.D)
    DATA[ST['off'] + 7 * 16:ST['off'] + 8 * 16] = DATA[ST['off'] + 8 * 16:ST['off'] + 9 * 16]
    SELF.INPUT.write_bytes(DATA)
    SELF.ALIASES[0]['name'] = 'EXTERNAL'
    SELF.reject()

  def test_rejects_repeated_originally_undefined_manifest_name(SELF):
    SELF.ALIASES[0]['name'] = 'EXTERNAL'
    SELF.ALIASES.append(dict(SELF.ALIASES[0]))
    SELF.reject()

  def test_rejects_repeated_new_manifest_name(SELF):
    SELF.ALIASES.append(dict(SELF.ALIASES[0]))
    SELF.reject()

  def test_rodata_guards_preserve_input_and_output(SELF):
    CASES = ('interior', 'extent', 'bytes', 'nobits', 'executable')
    for NAME in CASES:
      with SELF.subTest(case=NAME):
        fixture(SELF.INPUT, '.rodata')
        ALIAS = dict(name='POOL', section='.rodata', offset=8, bytes='4330000080000000')
        SELF.ALIASES = [ALIAS]
        if NAME == 'interior':
          ALIAS.update(offset=12, bytes='80000000')
        elif NAME == 'extent':
          ALIAS['bytes'] = '43300000'
        elif NAME == 'bytes':
          ALIAS['bytes'] = '0000000080000000'
        else:
          DATA = bytearray(SELF.INPUT.read_bytes())
          SHOFF = struct.unpack_from('>I', DATA, 32)[0]
          struct.pack_into('>I', DATA, SHOFF + 2 * 40 + (4 if NAME == 'nobits' else 8), 8 if NAME == 'nobits' else 6)
          SELF.INPUT.write_bytes(DATA)
        SELF.reject()

  def check_old_records(SELF):
    BEFORE, AFTER = Elf(str(SELF.INPUT)), Elf(str(SELF.OUTPUT))
    ST, = [SECTION for SECTION in BEFORE.secs if SECTION['type'] == 2]
    NEW_ST, = [SECTION for SECTION in AFTER.secs if SECTION['type'] == 2]
    SELF.assertEqual(AFTER.D[NEW_ST['off']:NEW_ST['off'] + ST['size']], BEFORE.D[ST['off']:ST['off'] + ST['size']])
    SELF.assertEqual(AFTER.rels, BEFORE.rels)
    for I, SECTION in enumerate(BEFORE.secs):
      if SECTION['name'] not in ('.strtab', '.symtab', '.comment'):
        SELF.assertEqual(AFTER.sec_bytes(I), BEFORE.sec_bytes(I))

  def reject(SELF):
    ORIGINAL = SELF.INPUT.read_bytes()
    SELF.OUTPUT.write_bytes(b'preserve output on failure')
    with SELF.assertRaises(ValueError):
      export_aliases(SELF.INPUT, SELF.OUTPUT, SELF.ALIASES)
    SELF.assertEqual(SELF.OUTPUT.read_bytes(), b'preserve output on failure')
    SELF.assertEqual(SELF.INPUT.read_bytes(), ORIGINAL)


class AliasCommandTests(unittest.TestCase):
  def test_windows_chaining_wraps_plain_and_existing_compound_commands_once(SELF):
    with mock.patch.object(project, 'CHAIN', 'cmd /c '):
      for COMMAND in ('compiler.exe $in', 'cmd /c compiler.exe $in && dtk extab clean $out $out'):
        RESULT = project.alias_command(COMMAND, Path('tools/mwcc_aliases.py'))
        SELF.assertTrue(RESULT.startswith('cmd /c '))
        SELF.assertEqual(RESULT.count('cmd /c '), 1)
        SELF.assertIn(COMMAND, RESULT)
        SELF.assertTrue(RESULT.endswith('"$out" "$symbol_aliases"'))

  def test_dependency_transformation_precedes_alias_processing(SELF):
    COMMAND = 'compiler $in && $python transform_dep.py $basefile.d $basefile.d'
    with mock.patch.object(project, 'CHAIN', ''):
      RESULT = project.alias_command(COMMAND, Path('tools/mwcc_aliases.py'))
    SELF.assertEqual(RESULT, COMMAND + ' && $python tools/mwcc_aliases.py "$out" "$symbol_aliases"')


@unittest.skipUnless(all((REPO / NAME).is_file() for NAME in ('build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe', 'build/compilers/GC/2.7/mwldeppc.exe')), 'stock compiler tools unavailable')
class StockAliasTests(unittest.TestCase):
  def test_same_object_rodata_name_resolves_code_and_data_after_dead_stripping(SELF):
    with tempfile.TemporaryDirectory(prefix='mwcc_stock_alias_') as DIRECTORY, warnings.catch_warnings():
      warnings.simplefilter('ignore', ResourceWarning)
      ROOT = Path(DIRECTORY)
      SOURCE = ROOT / 'owner.c'
      SOURCE.write_text('''#include "m2c/m2c_prelude.h"
#pragma force_active off
#pragma pool_strings on
#pragma readonly_strings on
static void SEED(const char **OUT) {
  OUT[0] = "alpha";
  OUT[1] = "beta";
}
extern const char EXPORTED_POOL[];
#pragma force_active on
__declspec(section ".data") const char *POINTER = EXPORTED_POOL + 6;
const char *USE_ALIAS(void) {
  return EXPORTED_POOL;
}
''')
      OBJECT = ROOT / 'owner.o'
      RESULT = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe'] + shlex.split(CFLAGS) + ['-c', str(SOURCE), '-o', str(OBJECT)], cwd=REPO, capture_output=True, text=True)
      SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
      BEFORE = Elf(str(OBJECT))
      RI, = BEFORE.sec_index('.rodata')
      SELF.assertEqual(BEFORE.sec_bytes(RI), b'alpha\0beta\0')
      ALIASED = ROOT / 'aliased.o'
      export_aliases(OBJECT, ALIASED, [dict(name='EXPORTED_POOL', section='.rodata', offset=0, bytes=BEFORE.sec_bytes(RI).hex(), retain=True)])
      AFTER = Elf(str(ALIASED))
      SELF.assertEqual(AFTER.syms[:len(BEFORE.syms)], BEFORE.syms)
      SELF.assertEqual(AFTER.rels, BEFORE.rels)
      ST, = [SECTION for SECTION in BEFORE.secs if SECTION['type'] == 2]
      NEW_ST, = [SECTION for SECTION in AFTER.secs if SECTION['type'] == 2]
      SELF.assertEqual(AFTER.D[NEW_ST['off']:NEW_ST['off'] + ST['size']], BEFORE.D[ST['off']:ST['off'] + ST['size']])
      for I, SECTION in enumerate(BEFORE.secs):
        if SECTION['name'] not in ('.symtab', '.strtab', '.comment'):
          SELF.assertEqual(AFTER.sec_bytes(I), BEFORE.sec_bytes(I))
      LCF = ROOT / 'fixture.lcf'
      LCF.write_text('''MEMORY
{
  code : origin = 0x80003100
}
SECTIONS
{
  GROUP:
  {
    .text ALIGN(4):{}
    .rodata ALIGN(4):{}
    .data ALIGN(8):{}
  } > code
}
FORCEACTIVE
{
  USE_ALIAS
}
''')
      OUTPUT = ROOT / 'final.elf'
      RESULT = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwldeppc.exe', '-fp', 'hardware', '-nodefaults', '-main', 'USE_ALIAS', '-lcf', str(LCF), '-o', str(OUTPUT), str(ALIASED)], cwd=REPO, capture_output=True, text=True)
      SELF.assertEqual(RESULT.returncode, 0, RESULT.stdout + RESULT.stderr)
      FINAL = Elf(str(OUTPUT))
      SHOFF = struct.unpack_from('>I', FINAL.D, 32)[0]
      ADDRESSES = {I: struct.unpack_from('>I', FINAL.D, SHOFF + I * 40 + 12)[0] for I in range(len(FINAL.secs))}
      RI, = FINAL.sec_index('.rodata')
      TI, = FINAL.sec_index('.text')
      DI, = FINAL.sec_index('.data')
      SELF.assertEqual(FINAL.sec_bytes(RI), b'alpha\0beta\0\0')
      SELF.assertNotIn('SEED', {SYMBOL['name'] for SYMBOL in FINAL.syms})
      HIGH, = [RELOCATION for RELOCATION in FINAL.rels[TI] if RELOCATION[1] == 6]
      LOW, = [RELOCATION for RELOCATION in FINAL.rels[TI] if RELOCATION[1] == 4]
      HWORD = struct.unpack_from('>I', FINAL.sec_bytes(TI), (HIGH[0] & ~3) - ADDRESSES[TI])[0]
      LWORD = struct.unpack_from('>I', FINAL.sec_bytes(TI), (LOW[0] & ~3) - ADDRESSES[TI])[0]
      TARGET = ((HWORD & 0xFFFF) << 16) + sext16(LWORD & 0xFFFF)
      SELF.assertEqual(TARGET, ADDRESSES[RI])
      POINTER, = [SYMBOL for SYMBOL in FINAL.syms if SYMBOL['name'] == 'POINTER']
      VALUE = struct.unpack_from('>I', FINAL.sec_bytes(DI), POINTER['value'] - ADDRESSES[DI])[0]
      SELF.assertEqual(VALUE, ADDRESSES[RI] + 6)


if __name__ == '__main__':
  unittest.main()
