#!/usr/bin/env python3
# add a library unit to libs.json and splits.txt, copying lib, flags and paths from an existing unit
# usage: tools/add_lib_unit.py <name> <template unit name> <section>:<start>-<end> [...] [--lib L] [--source S]
# the first range decides where the block goes, so list the code section first
# the name is relative to the template's source root, like the template's own name
import argparse, json, re

AP = argparse.ArgumentParser()
AP.add_argument('name')
AP.add_argument('template')
AP.add_argument('ranges', nargs='+')
AP.add_argument('--lib')
AP.add_argument('--source')
A = AP.parse_args()

LIBS = json.load(open('config/GFEP01/libs.json'))
assert not any(U['name'] == A.name for U in LIBS), 'unit exists'
T = next(U for U in LIBS if U['name'] == A.template)
U = dict(T)
U['name'] = A.name
# the template's source path drops the same prefix as its name (dolphin/exi/X.c -> exi/X.c)
PREFIX = T['name'][:len(T['name']) - len(T['source'])]
U['source'] = A.source or A.name[len(PREFIX):]
if 'ref_name' in U: U['ref_name'] = A.name
if A.lib: U['lib'] = A.lib
LIBS.insert(LIBS.index(T) + 1, U)

RANGES = []
for R in A.ranges:
  SEC, SPAN = R.split(':')
  START, END = (int(X, 16) for X in SPAN.split('-'))
  RANGES.append((SEC, START, END))

# insert the splits block before the first unit whose copy of our first section starts after ours
TXT = open('config/GFEP01/splits.txt').read()
BLOCKS = re.split(r'\n(?=\S[^\n]*:\n)', TXT)
TSEC, TSTART = RANGES[0][:2]
NEW = A.name + ':\n' + ''.join('\t%-11s start:0x%08X end:0x%08X\n' % (SEC, S, E) for SEC, S, E in RANGES)
AFTER = None
for I, B in enumerate(BLOCKS):
  M = re.search(r'^\t%s\s+start:0x([0-9A-F]+)' % re.escape(TSEC), B, re.M)
  if I > 0 and M and int(M.group(1), 16) > TSTART:
    BLOCKS.insert(I, NEW.rstrip('\n') + '\n')
    break
  if I > 0 and M: AFTER = I
else:
  # nothing starts later: go right after the unit that comes last in this section
  if AFTER is None: raise SystemExit('no insertion point')
  BLOCKS.insert(AFTER + 1, NEW.rstrip('\n') + '\n')
open('config/GFEP01/splits.txt', 'w').write('\n'.join(BLOCKS))
json.dump(LIBS, open('config/GFEP01/libs.json', 'w'), indent=1)
print('added', A.name, U['source'])
