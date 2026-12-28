#!/usr/bin/env python3
# record workflow, step 2: removes the local prototypes of the given functions from each file, includes their
# prototype header and adds the casts mwcc asks for at every call of them (shapes become plain calls too).
# the same fixer as tools/call_plain.py. a call that no cast resolves, or an argument count that differs from
# the header, fails the file, which is then left as it was (a file that is written is first saved under --orig)
# usage: tools/call_casts.py --protos fn_A,fn_B --include game/proto/UNIT.h[,game/proto/FOLDER_functions.h] [--dry] [--jobs N] [--log OUT.json] [--orig DIR] FILE.c ...
# a header with a c++ part is included a second time after #pragma cplusplus on. a prototype the old file declared with other types
# is remembered, and a call whose plain form changes the object gets casts to those old types (logged as typed)
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import call_plain

if __name__ == '__main__':
  sys.exit(call_plain.main(RECORD=True))
