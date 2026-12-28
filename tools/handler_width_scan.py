#!/usr/bin/env python3
"""Checks the functions that scripts and tables call through a cast, where no compiler compares the types.

On the console a pointer, a word and a leftover register all have one size. On x64 a parameter of 32 bits loses the upper half of an
address, and the result of a function that says void is whatever its register holds. The callers and what they pass:
  - a process script calls its handlers with the process, some commands with a number, and nine of them read the result
  - a command of a script is itself a function in a table, whose result says whether the script goes on
  - an item's effect is a question (unit, item), an optional target pick (process) and the use (process). the first and the last answer
Only the bodies a host compiles are read. The generated tables get their values from the dol (port_data_check.py). usage: handler_width_scan.py [--check]"""
import re
import sys
from port_data_check import native_text
from unit_paths import game_sources

ARRAY = re.compile(r'ProcWord\s+(?:const\s+)?(\w+)\s*(?:\[[^\]]*\])?\s*=\s*\{(.*?)\n?\};', re.S)
BODY = re.compile(r'^(?!\s)(?:PORT_C_ENTRY\s+)?(?:extern "C"\s+)?((?:static\s+|inline\s+)*\w[\w \*:]*?[\s\*])(\w+)\(([^;{)]*)\)\s*\{', re.M)
ADDRESS = re.compile(r'\((?:ProcWord|uptr|uintptr_t)\)\s*&?\s*\(?&?([A-Za-z_]\w+)')
WIDE = re.compile(r'\*|\b(?:sptr|uptr|ProcWord)\b')
NUMBER = re.compile(r'(?:0x[0-9A-Fa-f]+|\d+)[uU]?$')
# proc_commands.h: the commands that read their function's result, and how many arguments the others give besides the process
ANSWERS = {0x10, 0x11, 0x12, 0x13, 0x14, 0x15}
ARGUMENTS = {0x0F: 2, 0x16: 3, 0x18: 2, 0x19: 3}
# tables of functions by the type their slots are cast to. every one takes the process and answers whether the script goes on
COMMAND_SLOTS = re.compile(r'\((?:ProcCommandSlot8028D740|ProcHandler8028DFB0|MenuScriptHandler80292AE8)\)\s*\(?&?\s*([A-Za-z_]\w+)')
# the commands whose function starts a process that holds the script, so nobody reads what they leave (ProcCommandCallWithNumber and its neighbours)
SILENT_COMMANDS = {'ProcCommandCallWithBoth', 'ProcCommandCallWithWord', 'ProcCommandCallBroken', 'ProcCommandCallWithNumber'}
# the item effects: rows of four words in a script array from that word on, and the typed rows of BoosterEffects
EFFECT_ROWS = {'ITEM_EFFECT_TABLE': 6, 'HammerneSelectScript': 11}
EFFECT_TYPED = {'BoosterEffects': ('Handlers802A0828', 'FIRST', None, 'LAST'), 'KEY_ITEM_EFFECT': ('BattleAction80299298', 'QUERY', 'PREPARE', 'APPLY')}


def host_text(TEXT):
  # without the lines only mwcc reads
  LINES = []
  STACK = []
  for LINE in TEXT.split('\n'):
    DIRECTIVE = re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b\s*(\w*)', LINE)
    if not DIRECTIVE:
      LINES.append(LINE if all(KEEP for KEEP, _ in STACK) else '')
      continue
    KIND, NAME = DIRECTIVE.groups()
    MINE = NAME == '__MWERKS__'
    if KIND in ('if', 'ifdef', 'ifndef'):
      STACK.append((not (MINE and KIND == 'ifdef'), MINE))
    elif KIND == 'else' and STACK and STACK[-1][1]:
      STACK[-1] = (not STACK[-1][0], True)
    elif KIND == 'endif' and STACK:
      STACK.pop()
    LINES.append('')
  return '\n'.join(LINES)


def read(NAME):
  with open(NAME, encoding='latin1') as FILE:
    return host_text(FILE.read())


def words(ROWS):
  ROWS = re.sub(r'/\*.*?\*/', '', ROWS, flags=re.S)
  return [WORD.strip() for WORD in re.split(r',(?![^()]*\))', ROWS) if WORD.strip()]


def main():
  SOURCES = game_sources('.c', '.inc')
  DATA = 'generated data'
  TEXTS = {**{NAME: read(NAME) for NAME in SOURCES}, DATA: native_text()}
  # what each function is called with: (parameters by position, 'P' for one as wide as a pointer), and whether its result is read
  CALLS = {}

  def called(FUNCTION, WIDE_ARGUMENTS, COUNT, ANSWER, WHERE):
    CALLS.setdefault(FUNCTION, set()).add((WIDE_ARGUMENTS, COUNT, ANSWER, WHERE))

  EFFECTS = 0
  for NAME, TEXT in TEXTS.items():
    for ARRAY_NAME, ROWS in ARRAY.findall(TEXT):
      WORDS = words(ROWS)
      EFFECT = EFFECT_ROWS.get(ARRAY_NAME, len(WORDS))
      for i, WORD in enumerate(WORDS):
        FOUND = ADDRESS.match(WORD)
        if not FOUND:
          continue
        if i >= EFFECT:
          PLACE = (i - EFFECT) % 4
          EFFECTS += PLACE == 0
          called(FOUND[1], 2 if PLACE == 0 else 1, 2 if PLACE == 0 else 1, PLACE != 2, ARRAY_NAME)
          continue
        COMMAND = int(WORDS[i - 1].rstrip('uU'), 0) & 0x7FF if i and NUMBER.match(WORDS[i - 1]) else 0x0F
        called(FOUND[1], 1, ARGUMENTS.get(COMMAND, 1), COMMAND in ANSWERS, ARRAY_NAME)
    for FUNCTION in COMMAND_SLOTS.findall(TEXT):
      called(FUNCTION, 1, 1, FUNCTION not in SILENT_COMMANDS, 'commands')
    for TABLE, (TYPE, *FIELDS) in EFFECT_TYPED.items():
      for ROWS in re.findall(rf'\b{TYPE} {TABLE}\s*=\s*\{{(.*?)\n?\}};', TEXT, re.S):
        for i, FIELD in enumerate(FIELDS):
          for FUNCTION in re.findall(rf'\.{FIELD} = [^&;.]*&(\w+)', ROWS) if FIELD else ():
            EFFECTS += i == 0
            called(FUNCTION, 2 if i == 0 else 1, 2 if i == 0 else 1, i != 1, TABLE)
    if NAME == DATA:
      for FUNCTION in re.findall(r'\(void \(\*\)\(void\)\)\s*\(?&?\s*([A-Za-z_]\w+)', TEXT):
        if FUNCTION not in CALLS:
          called(FUNCTION, 1, 9, False, 'data')
  COUNT = 0
  FOUND = set()
  for NAME in SOURCES:
    for RESULT, FUNCTION, PARAMETERS in BODY.findall(TEXTS[NAME]):
      if FUNCTION not in CALLS:
        continue
      COUNT += 1
      LIST = [PART.strip() for PART in PARAMETERS.split(',') if PART.strip() not in ('', 'void')]
      TEXT = f'{NAME}: {" ".join(RESULT.split())} {FUNCTION}({" ".join(PARAMETERS.split())})'
      for WIDE_ARGUMENTS, GIVEN, ANSWER, WHERE in CALLS[FUNCTION]:
        for i, PART in enumerate(LIST[:WIDE_ARGUMENTS]):
          if not WIDE.search(PART) and not PART.endswith(' UNUSED'):
            FOUND.add(f'narrow\t{TEXT}\tparameter {i + 1} gets a pointer in {WHERE}')
        if len(LIST) > GIVEN:
          FOUND.add(f'missing\t{TEXT}\t{WHERE} gives {GIVEN}')
        if ANSWER and RESULT.split()[-1] == 'void':
          FOUND.add(f'void\t{TEXT}\t{WHERE} reads the result')
  for ROW in sorted(FOUND):
    print(ROW)
  print(f'handler_width_scan: {len(CALLS)} names in scripts and tables, {EFFECTS} item effects, {COUNT} bodies read, {len(FOUND)} findings')
  return 1 if FOUND and '--check' in sys.argv else 0


sys.exit(main())
