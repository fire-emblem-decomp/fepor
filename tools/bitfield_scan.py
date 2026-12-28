#!/usr/bin/env python3
# bitfield audit. mwcc packs bitfields from the most significant bit of a big-endian unit, MSVC (and gcc) from the least
# significant bit of a little-endian one, so a bitfield reads the same on both only while every access goes through members
# of the same declaration. bytes that come from anywhere else (a save, a disc file, a mask or shift, a byte view) see the
# other bit order. this tool preprocesses every src/game unit twice (the host view with the aurora headers and the native view
# with __MWERKS__), finds every bitfield member, models both layouts and compares them.
#   --list [FILE]   write the table (default build/bitfields.tsv): file, line, record, member, width, native and msvc bit
#                   (native counts from the most significant bit of the run, msvc from the least significant bit of its
#                   unit), relation and the allow verdict
#   --check         fail on a bitfield that is not byte-identical on both compilers and has no row in tools/bitfield_allow.tsv,
#                   on an allow row that matches nothing, and on a byte view of the unit status that is not in the allow file
# relations: same-bytes (every byte holds the native bits, the BITS_BE_<N> macros in game/port_bitfield.h give this),
# same-value (a wider unit holds the native bits as a number but is stored little-endian), mirrored (the bits differ),
# native-only and host-only (declared on one compiler only)
# allow file rows: record, member (* for all), verdict, reason. verdicts: safe (the host keeps the msvc order, runtime state
# only, every access goes through the members, saves convert by member), native (declared only under __MWERKS__),
# unused (declared on the host and never read). view rows start with "view": a regex over the source text, the files that may
# match it and the reason
import os, re, sys, glob, argparse, subprocess, collections
from concurrent.futures import ThreadPoolExecutor
from unit_paths import game_sources

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
AURORA = 'ref/ext/portres/aurora'
HOST_INC = [AURORA + '/include', 'include', 'src', AURORA + '/include/dolphin']
HOST_DEFS = ['BUILD_VERSION=0', 'VERSION_GFEP01', 'VERSION=1', 'NDEBUG=1', 'PORT_AURORA', 'TARGET_PC=1', 'AURORA']
NATIVE_INC = ['include', 'build/GFEP01/include', 'src',
  'libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include',
  'libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Math/Include',
  'libs/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include',
  'libs/PowerPC_EABI_Support/MSL/MSL_C++/MSL_Common/Include',
  'libs/PowerPC_EABI_Support/Runtime/Inc', 'libs/dolphin/include', 'libs/dolphin/include/dolphin']
NATIVE_DEFS = ['BUILD_VERSION=0', 'VERSION_GFEP01', 'VERSION=1', 'NDEBUG=1', '__MWERKS__=0x4300']
ALLOW = 'tools/bitfield_allow.tsv'
VERDICTS = ('safe', 'native', 'unused')

SIZES = {'u8': 1, 's8': 1, 'char': 1, 'bool': 1, 'uint8_t': 1, 'int8_t': 1, 'u16': 2, 's16': 2, 'short': 2, 'uint16_t': 2,
  'int16_t': 2, 'u32': 4, 's32': 4, 'int': 4, 'unsigned': 4, 'uint32_t': 4, 'int32_t': 4, 'BOOL': 4}
TOKEN = re.compile(r'[A-Za-z_][A-Za-z_0-9]*|0[xX][0-9a-fA-F]+|\d+|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|::|\S')
MARK = re.compile(r'^#\s*(\d+)\s+"([^"]*)"')
# a bitfield in the text of a host file outside the game units
TEXT_BITFIELD = re.compile(r'^\s*(?:u8|s8|u16|s16|u32|s32|int|unsigned(?: int)?|char|short|bool)\s+\w*\s*:\s*\d+\s*;', re.M)


def preprocess(SRC, HOST):
  CPP = bool(re.search(r'#\s*pragma\s+cplusplus\s+on', open(os.path.join(ROOT, SRC), errors='replace').read()))
  if HOST:
    CC = ['g++', '-x', 'c++', '-std=gnu++17', '-fpermissive'] if CPP else ['gcc', '-x', 'c', '-std=gnu11']
    OPTS = ['-I' + I for I in HOST_INC] + ['-D' + D for D in HOST_DEFS]
    BITS = '-m64'
  else:
    CC = ['g++', '-x', 'c++', '-std=gnu++98', '-fpermissive'] if CPP else ['gcc', '-x', 'c', '-std=gnu99']
    OPTS = ['-nostdinc'] + ['-I' + I for I in NATIVE_INC] + ['-D' + D for D in NATIVE_DEFS]
    BITS = '-m32'
  R = subprocess.run(CC + [BITS, '-E', '-Wno-unknown-pragmas', '-Wno-builtin-macro-redefined'] + OPTS + [SRC],
    capture_output=True, text=True, errors='replace', cwd=ROOT)
  return R.stdout, R.returncode


def tokens(TEXT):
  # yields (token, file, line) with the preprocessor's line markers tracked
  FILE, LINE = '', 0
  for L in TEXT.split('\n'):
    M = MARK.match(L)
    if M:
      LINE, FILE = int(M.group(1)), M.group(2)
      continue
    for T in TOKEN.finditer(L):
      yield T.group(0), FILE, LINE
    LINE += 1


def parse(TEXT):
  # returns the struct and union bodies that hold bitfields: dict(name, alias, file, line, runs), a run is the list of
  # adjacent bitfield members of one body
  OUT = []
  STACK = []
  PREV = []
  AFTER = None
  for TOK, FILE, LINE in tokens(TEXT):
    if AFTER is not None:
      # the declarators after a closing brace name an anonymous struct
      if TOK == ';':
        IDS = [T for T in AFTER['after'] if re.match(r'[A-Za-z_]', T)]
        if IDS and not AFTER['rec']['alias']:
          AFTER['rec']['alias'] = IDS[0]
        AFTER = None
      else:
        AFTER['after'].append(TOK)
      continue
    if TOK == '{':
      WORDS = [T for T, _, _ in PREV]
      KIND, TAG = 'other', ''
      for i, W in enumerate(WORDS):
        if W in ('struct', 'union', 'class'):
          REST = WORDS[i + 1:]
          # a body is the keyword, an optional tag and optional base classes, nothing else
          if not REST or REST == [REST[0]] or REST[1:2] == [':'] or REST[0] == ':':
            KIND = 'struct'
            TAG = REST[0] if REST and REST[0] != ':' else ''
      STACK.append({'kind': KIND, 'rec': {'name': TAG, 'alias': '', 'file': FILE, 'line': LINE, 'runs': [], 'run': None}})
      PREV = []
      continue
    if TOK == '}':
      FR = STACK.pop() if STACK else None
      if FR and FR['kind'] == 'struct':
        REC = FR['rec']
        if REC['run']:
          REC['runs'].append(REC['run'])
          REC['run'] = None
        if REC['runs']:
          OUT.append(REC)
        AFTER = {'rec': REC, 'after': []}
      PREV = []
      # a nested body breaks the parent's run
      if STACK and STACK[-1]['kind'] == 'struct':
        P = STACK[-1]['rec']
        if P['run']:
          P['runs'].append(P['run'])
          P['run'] = None
      continue
    if TOK == ';':
      FR = STACK[-1] if STACK else None
      if FR and FR['kind'] == 'struct':
        REC = FR['rec']
        WORDS = [T for T, _, _ in PREV]
        BF = None
        if len(WORDS) >= 3 and WORDS[-2] == ':' and re.fullmatch(r'\d+|0[xX][0-9a-fA-F]+', WORDS[-1]):
          HEAD = WORDS[:-2]
          NAME = ''
          if len(HEAD) > 1 and re.match(r'[A-Za-z_]', HEAD[-1]) and HEAD[-1] not in SIZES and \
              HEAD[-1] not in ('int', 'char', 'short', 'long', 'unsigned', 'signed'):
            NAME = HEAD[-1]
            HEAD = HEAD[:-1]
          SIZE = next((SIZES[W] for W in reversed(HEAD) if W in SIZES), 4)
          BF = {'name': NAME, 'width': int(WORDS[-1], 0), 'type': ' '.join(HEAD), 'size': SIZE, 'file': PREV[0][1],
            'line': PREV[0][2]}
        if BF:
          if REC['run'] is None:
            REC['run'] = []
          REC['run'].append(BF)
        elif WORDS and REC['run']:
          REC['runs'].append(REC['run'])
          REC['run'] = None
      PREV = []
      continue
    PREV.append((TOK, FILE, LINE))
  return OUT


def native_layout(RUN):
  # mwcc: bits from the most significant bit of the run, packed one after the other whatever the member type
  POS = 0
  for M in RUN:
    M['nat'] = POS
    POS += M['width']


def host_layout(RUN):
  # msvc: a unit of the member type's size, bits from its least significant bit, a new unit when the size changes or the
  # member does not fit
  USIZE, USED, NEXT, UNIT = 0, 0, 0, -1
  for M in RUN:
    S = M['size']
    if UNIT < 0 or S != USIZE or USED + M['width'] > S * 8:
      NEXT = (NEXT + S - 1) // S * S
      UNIT, USIZE, USED = NEXT, S, 0
      NEXT += S
    M['unit'], M['usize'], M['hbit'] = UNIT, S, USED
    USED += M['width']


def relation(NAT, H, WIDTH):
  # where the host member sits in the run counted from its most significant bit, as if the unit were big-endian
  POS = H['unit'] * 8 + (H['usize'] * 8 - H['hbit'] - WIDTH)
  if POS != NAT:
    return 'mirrored'
  return 'same-bytes' if H['usize'] == 1 else 'same-value'


def scan_unit(SRC):
  OUT = {}
  for HOST in (True, False):
    TEXT, RC = preprocess(SRC, HOST)
    RECS = parse(TEXT)
    for REC in RECS:
      for RUN in REC['runs']:
        (host_layout if HOST else native_layout)(RUN)
    OUT[HOST] = (RECS, RC, bool(TEXT))
  return SRC, OUT


def collect(FILES, JOBS):
  with ThreadPoolExecutor(JOBS) as P:
    RES = list(P.map(scan_unit, FILES))
  TABLE = {}
  FAILED = []
  for SRC, OUT in RES:
    for HOST, (RECS, RC, ANY) in OUT.items():
      if RC != 0 and not ANY:
        FAILED.append((SRC, 'host' if HOST else 'native'))
      for REC in RECS:
        if REC['file'].startswith(('/', 'ref/', 'libs/')):
          continue
        for RUN in REC['runs']:
          for M in RUN:
            K = (M['file'], M['line'], M['name'])
            E = TABLE.setdefault(K, {'file': M['file'], 'line': M['line'], 'member': M['name'], 'width': M['width'],
              'record': '', 'host': None, 'native': None, 'units': set()})
            E['record'] = E['record'] or (REC['alias'] or REC['name'] or '<anon>')
            if HOST:
              E['host'] = {'unit': M['unit'], 'usize': M['usize'], 'hbit': M['hbit']}
            else:
              E['native'] = {'nat': M['nat']}
            E['units'].add(SRC)
  return TABLE, FAILED


def rows(TABLE):
  ROWS = []
  for K, E in sorted(TABLE.items()):
    H, N = E['host'], E['native']
    if H and N:
      REL = relation(N['nat'], H, E['width'])
    else:
      REL = 'host-only' if H else 'native-only'
    ROWS.append({'file': E['file'], 'line': E['line'], 'record': E['record'], 'member': E['member'], 'width': E['width'],
      'nat': N['nat'] if N else '', 'msvc': H['unit'] * 8 + H['hbit'] if H else '', 'rel': REL, 'units': len(E['units'])})
  return ROWS


def load_allow():
  PATH = os.path.join(ROOT, ALLOW)
  BITS, VIEWS = [], []
  for N, L in enumerate(open(PATH).read().split('\n'), 1):
    if not L.strip() or L.startswith('#'):
      continue
    F = L.split('\t')
    if F[0] == 'view':
      if len(F) != 4:
        raise SystemExit('%s:%d: a view row needs regex, files and reason' % (ALLOW, N))
      VIEWS.append({'line': N, 'regex': re.compile(F[1]), 'text': F[1], 'files': set(X for X in F[2].split(',') if X), 'reason': F[3]})
    else:
      if len(F) != 4 or F[2] not in VERDICTS or not F[3].strip():
        raise SystemExit('%s:%d: a row needs record, member, verdict (%s) and a reason' % (ALLOW, N, ', '.join(VERDICTS)))
      BITS.append({'line': N, 'record': F[0], 'member': F[1], 'verdict': F[2], 'reason': F[3]})
  return BITS, VIEWS


def allowed(ROW, BITS):
  # a record name that two files use for different types is written record@file
  for A in BITS:
    if A['record'] in (ROW['record'], '%s@%s' % (ROW['record'], os.path.basename(ROW['file']))) and A['member'] in ('*', ROW['member']):
      return A
  return None


def source_files():
  # the text the host build compiles, for the view rows and for bitfields outside the units
  OUT = []
  for D in ('src', 'include', 'port/src', 'port/include'):
    for P, _, FS in os.walk(os.path.join(ROOT, D)):
      for F in FS:
        if F.endswith(('.c', '.cpp', '.h', '.hpp', '.inc')):
          OUT.append(os.path.relpath(os.path.join(P, F), ROOT))
  return sorted(OUT)


def strip_comments(TEXT):
  # blank the comments and keep the line numbers
  return re.sub(r'/\*.*?\*/|//[^\n]*', lambda M: re.sub(r'[^\n]', ' ', M.group(0)), TEXT, flags=re.S)


def check_views(VIEWS, FILES):
  PROBLEMS = []
  SEEN = [set() for _ in VIEWS]
  for F in FILES:
    TEXT = strip_comments(open(os.path.join(ROOT, F), errors='replace').read())
    for I, V in enumerate(VIEWS):
      M = V['regex'].search(TEXT)
      if M:
        SEEN[I].add(os.path.basename(F))
        if os.path.basename(F) not in V['files']:
          PROBLEMS.append('%s:%d: matches the view row "%s" (%s) and is not one of its files' % (
            F, TEXT[:M.start()].count('\n') + 1, V['text'], V['reason']))
  for I, V in enumerate(VIEWS):
    for F in sorted(V['files'] - SEEN[I]):
      PROBLEMS.append('%s:%d: view row "%s" lists %s, which no longer matches' % (ALLOW, V['line'], V['text'], F))
  return PROBLEMS


def main():
  A = argparse.ArgumentParser()
  A.add_argument('--list', nargs='?', const='build/bitfields.tsv')
  A.add_argument('--check', action='store_true')
  A.add_argument('--jobs', type=int, default=4)
  A.add_argument('files', nargs='*', help='scan these units only (stale allow rows are not reported then)')
  O = A.parse_args()
  os.chdir(ROOT)
  PART = bool(O.files)
  FILES = O.files or game_sources()
  TABLE, FAILED = collect(FILES, O.jobs)
  ROWS = rows(TABLE)
  BITS, VIEWS = load_allow()
  for R in ROWS:
    R['allow'] = allowed(R, BITS)
  if O.list:
    os.makedirs(os.path.dirname(O.list) or '.', exist_ok=True)
    with open(O.list, 'w') as F:
      F.write('file\tline\trecord\tmember\twidth\tnative_bit\tmsvc_bit\trelation\tverdict\tunits\n')
      for R in ROWS:
        VERDICT = R['allow']['verdict'] if R['allow'] else ('ok' if R['rel'] == 'same-bytes' else 'open')
        F.write('\t'.join(str(X) for X in (R['file'], R['line'], R['record'], R['member'], R['width'], R['nat'], R['msvc'],
          R['rel'], VERDICT, R['units'])) + '\n')
    print('%d bitfield members, written to %s' % (len(ROWS), O.list))
  CNT = collections.Counter(R['rel'] for R in ROWS)
  print('bitfield members: ' + ', '.join('%s %d' % KV for KV in sorted(CNT.items())))
  if not O.check:
    return
  PROBLEMS = []
  for R in ROWS:
    WHO = '%s:%d: %s.%s (%d bits)' % (R['file'], R['line'], R['record'], R['member'], R['width'])
    if R['rel'] != 'same-bytes' and not R['allow']:
      PROBLEMS.append('%s is %s on the host and has no row in %s' % (WHO, R['rel'], ALLOW))
    if R['allow'] and R['allow']['verdict'] == 'native' and R['rel'] != 'native-only':
      PROBLEMS.append('%s is allowed as native-only but is %s' % (WHO, R['rel']))
    if R['allow'] and R['allow']['verdict'] == 'safe' and R['rel'] in ('same-bytes', 'native-only', 'host-only'):
      PROBLEMS.append('%s is allowed as safe but is %s' % (WHO, R['rel']))
  if not PART:
    USED = {id(R['allow']) for R in ROWS if R['allow']}
    for A in BITS:
      if id(A) not in USED:
        PROBLEMS.append('%s:%d: allow row %s.%s matches no bitfield' % (ALLOW, A['line'], A['record'], A['member']))
  ALL = source_files()
  for F in ALL:
    if F.startswith('port/') and TEXT_BITFIELD.search(strip_comments(open(os.path.join(ROOT, F), errors='replace').read())):
      PROBLEMS.append('%s: a bitfield outside the game units, the scan does not model it' % F)
  PROBLEMS += check_views(VIEWS, ALL)
  for S, W in FAILED:
    PROBLEMS.append('%s: the %s preprocessor run failed' % (S, W))
  for P in PROBLEMS:
    print(P)
  print('bitfield_scan --check: %d findings' % len(PROBLEMS))
  sys.exit(1 if PROBLEMS else 0)


if __name__ == '__main__':
  main()
