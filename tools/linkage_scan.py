#!/usr/bin/env python3
"""Finds globals a c++ unit declares without c linkage while their definition is c.

msvc puts the type into the name of such a global and the port doesn't link, gcc doesn't, so linux never sees it. Each c++ unit
is preprocessed as the port builds it, and every extern outside extern "C" is checked against the generated data and the c units.
the other way round, a global that a c++ unit defines without c linkage must not be used by a c unit or through extern "C".
usage: linkage_scan.py [--check] [--aurora DIR] [unit ...]   needs build/port_data"""
import argparse
import concurrent.futures
import glob
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from host_survey import AURORA_DEFS, DEFS
from unit_paths import game_sources

DECLARED = re.compile(r'\bextern\s+(?!"C")(?:const\s+|volatile\s+|struct\s+|union\s+|enum\s+)*[\w:]+(?:\s*[*&]\s*(?:const\s+)?|\s+)*?\s*(\w+)\s*((?:\[[^\]]*\]\s*)*);')

# a global with a value, a table is cut to {} by split
DEFINED = re.compile(r'^(?!\s*(?:static|extern|typedef|using|const|constexpr|inline|template|return|struct\s+\w+\s*\{))[^\n=;(){}]*?\b(\w+)\s*(?:\[[^\]\n]*\]\s*)*=', re.M)


def split(TEXT):
  """the text outside all braces, and the text directly inside extern "C" blocks. other bodies are left out of both"""
  PLAIN, C, STACK, i = [], [], [], 0
  TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[{}]')
  LAST = ''
  for MATCH in TOKEN.finditer(TEXT):
    PART = TEXT[i:MATCH.start()]
    i = MATCH.end()
    if all(STACK):
      (C if STACK else PLAIN).append(PART)
    if MATCH[0] == '{':
      STACK.append(LAST == '"C"' and not PART.strip())
      LAST = ''
    elif MATCH[0] == '}':
      if STACK:
        STACK.pop()
      if not STACK:
        PLAIN.append('{}')
      LAST = ''
    else:
      LAST = MATCH[0]
      if all(STACK):
        (C if STACK else PLAIN).append(MATCH[0])
  PLAIN.append(TEXT[i:])
  return ''.join(PLAIN), ''.join(C)


def scan(UNIT, AURORA):
  INCLUDES = ['-I' + I for I in (AURORA + '/include', 'include', 'src', AURORA + '/include/dolphin')]
  RUN = subprocess.run(['g++', '-x', 'c++', '-std=gnu++17', '-E', '-P', *INCLUDES, *('-D' + D for D in DEFS + AURORA_DEFS), UNIT],
                       capture_output=True, text=True, errors='replace')
  PLAIN, C = split(RUN.stdout)
  # an earlier declaration with c linkage counts for the later ones, and a global nobody uses is no problem of the linker
  KNOWN = {MATCH[1] for MATCH in DECLARED.finditer(C)} | set(re.findall(r'extern\s+"C"\s+[^;{}]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)*;', PLAIN))
  FOUND = {MATCH[1] for MATCH in DECLARED.finditer(PLAIN)} - KNOWN
  USES = {}
  for WORD in re.findall(r'\w+', RUN.stdout):
    if WORD in FOUND:
      USES[WORD] = USES.get(WORD, 0) + 1
  DECLARATIONS = {}
  for MATCH in DECLARED.finditer(PLAIN):
    DECLARATIONS[MATCH[1]] = DECLARATIONS.get(MATCH[1], 0) + 1
  # what the unit defines under a c++ name, and what it uses under a c name
  OWN = {MATCH[1] for MATCH in DEFINED.finditer(PLAIN)} - KNOWN
  WORDS = re.findall(r'\w+', RUN.stdout)
  NAMES = {MATCH[1]: 0 for MATCH in DECLARED.finditer(C)}
  for WORD in WORDS:
    if WORD in NAMES:
      NAMES[WORD] += 1
  return UNIT, {NAME for NAME in FOUND if USES.get(NAME, 0) > DECLARATIONS[NAME]}, OWN, {NAME for NAME, COUNT in NAMES.items() if COUNT > 1}


def main():
  PARSER = argparse.ArgumentParser()
  PARSER.add_argument('--check', action='store_true')
  PARSER.add_argument('--aurora', default='ref/ext/portres/aurora')
  PARSER.add_argument('units', nargs='*')
  ARGS = PARSER.parse_args()
  DATA = set()
  for NAME in glob.glob('build/port_data/data_*.c'):
    DATA.update(re.findall(r'^(?!\s|extern|typedef|#|//)[^\n=;(]*?\b(\w+)\s*(?:\[[^\]\n]*\]\s*)*(?:=|;)', open(NAME, encoding='latin1').read(), re.M))
  if not DATA:
    sys.exit('build/port_data is missing, run tools/port_data.py first')
  UNITS = ARGS.units or [U for U in game_sources() if re.search(r'#\s*pragma\s+cplusplus\s+on', open(U, encoding='latin1').read())]
  if not ARGS.units:
    UNITS += sorted(glob.glob('port/src/host/*.cpp'))
  FOUND, OWNERS, USERS = [], {}, {}
  with concurrent.futures.ThreadPoolExecutor(os.process_cpu_count()) as POOL:
    for UNIT, NAMES, OWN, USED in POOL.map(lambda U: scan(U, ARGS.aurora), UNITS):
      FOUND += [f'{UNIT}: {NAME}' for NAME in sorted(NAMES & DATA)]
      OWNERS.update({NAME: UNIT for NAME in OWN})
      for NAME in USED:
        USERS.setdefault(NAME, set()).add(UNIT)
  if not ARGS.units:
    for UNIT in [U for U in game_sources() + sorted(glob.glob('port/src/host/*.c')) if U not in UNITS]:
      for NAME in set(re.findall(r'\w+', open(UNIT, encoding='latin1').read())) & set(OWNERS):
        USERS.setdefault(NAME, set()).add(UNIT)
  FOUND += [f'{OWNERS[NAME]}: {NAME} is a c++ name, used as a c name by {", ".join(sorted(USERS[NAME]))}' for NAME in sorted(set(OWNERS) & set(USERS))]
  print('\n'.join(FOUND + [f'linkage_scan: {len(UNITS)} c++ units, {len(DATA)} objects, {len(FOUND)} findings']))
  return 1 if FOUND and ARGS.check else 0


if __name__ == '__main__':
  sys.exit(main())
