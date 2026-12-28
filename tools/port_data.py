#!/usr/bin/env python3
"""Generate the PC port's zero-initialized static data and runtime DOL load schema (no ISO needed)."""

import argparse
import collections
import csv
from dataclasses import dataclass, replace
import math
from pathlib import Path
import re
import struct
import sys
import tempfile

from libsync.elfdol import read_symbols
from unit_paths import game_sources

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / 'config/GFEP01/config.yml'
SYMBOLS_FILE = ROOT / 'config/GFEP01/symbols.txt'
SPLITS_FILE = ROOT / 'config/GFEP01/splits.txt'
SECTIONS = {'.rodata', '.data', '.bss', '.sdata', '.sbss', '.sdata2', '.sbss2'}
ZERO = {'.bss', '.sbss', '.sbss2'}
CODE = {'.text', '.init'}
IDENT = re.compile(r'[A-Za-z_]\w*\Z', re.ASCII)
QUALIFIERS = {'const', 'volatile', 'struct'}
INTEGER = {
  'char': (1, True), 'signed char': (1, True), 'unsigned char': (1, False),
  'short': (2, True), 'unsigned short': (2, False), 'signed short': (2, True),
  'int': (4, True), 'unsigned int': (4, False), 'signed int': (4, True),
  'long': (4, True), 'unsigned long': (4, False), 'signed long': (4, True),
  's8': (1, True), 'u8': (1, False), 's16': (2, True), 'u16': (2, False),
  's32': (4, True), 'u32': (4, False), 's64': (8, True), 'u64': (8, False),
  'sptr': (4, True), 'uptr': (4, False),
}
FLOAT = {'f32': 'f', 'f64': 'd', 'float': 'f', 'double': 'd'}
TYPES = set(INTEGER) | set(FLOAT) | {'void'}
TOKEN = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.S)
DECL = re.compile(
  r'(?P<base>(?:(?:const|volatile|struct|unsigned|signed|long|short)\s+)*\w+(?:\s*\*\s*(?:const\s*)?)*)'
  r'\s*(?<!\w)(?P<name>[A-Za-z_]\w*)(?P<dims>(?:\s*\[[^;\n\]]*\])*)\s*\Z'
)
BOUND = re.compile(r'(?:0[xX][\da-fA-F]+|\d+)(?:\s*[+*\-]\s*(?:0[xX][\da-fA-F]+|\d+))*\Z')
DECL_HEAD = re.compile(r'^ *(?:PORT_C_ENTRY +)?extern +(?:"C" +)?([^;\n]+);', re.M)
DEF_HEAD = re.compile(
  r'^(?:PORT_SECTION\([^\n]*?\)[ \t]+|(?:PORT_C_ENTRY|PORT_STATIC|PORT_WEAK|static)[ \t]+)*'
  r'([^\s;{}][^;\n{}]*?)[ \t]*(?==|;)', re.M
)
ALIGNED_DEF = re.compile(r'^PORT_ALIGNED\([^,\n]+,\s*([^;\n]+)\);', re.M)
RECORD = re.compile(r'(typedef\s+)?struct\s*(\w*)\s*\{([^{}]*)\}\s*(\w*)\s*;', re.S)
UNION = re.compile(r'(typedef\s+)?union\s*(\w*)\s*\{([^{}]*)\}\s*(\w*)\s*;', re.S)
BE_FIELD = re.compile(r'(PORT_(?:BE16|BE32|BP32)\(\w+\))\s+(\w+)(\s*(?:\[[^\]]*\])*)\Z')
ALIAS = re.compile(r'^\s*typedef\s+(\w+)\s+(\w+)\s*;', re.M)
FUNCTION_POINTER = re.compile(
  r'(?P<result>[\w *]+?)\s*\(\s*\*\s*(?P<name>\w+)(?P<dims>(?:\s*\[[^\]]*\])*)\s*\)'
  r'\s*\((?P<args>[^()]*)\)\Z'
)
INCLUDES = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
BYTE_SPAN = re.compile(r'\b([A-Za-z_]\w*)\s*\+\s*(0x[0-9a-fA-F]+|[0-9]+)\b')
CPP_HEADERS = {'game/menu/ui_constructors.h'}
NATIVE_SIZE = re.compile(
  r'PORT_LAYOUT\s*\(\s*\w+\s*,\s*\(?sizeof\((\w+)\)\s*==\s*(0x[0-9A-Fa-f]+|\d+)\b')
FUNCTION = re.compile(
  r'^ *(?P<link>(?:PORT_C_ENTRY|extern "C") +)?(?P<result>(?:\w+ +)+?\**[ \t]*|\w+[ \t]*\n+[ \t]*)(?P<name>\w+)\s*'
  r'\((?P<args>[^;{}\n]*)\)\s*(?P<end>[;{])', re.M
)
C_SCOPES = re.compile(r'extern\s+"C"\s*\{|\bPORT_C_BEGIN\b|\bPORT_C_END\b|[{}]')
SHARED_MACROS = {
  '__MWERKS__': False, 'PORT_AURORA': True, 'PORT_GAME_SDK': False,
  'PORT_HOST32': False, '__cplusplus': False, 'PORT_CPP_VIEW': False,
}
PRELUDE = 'm2c/m2c_prelude.h'
SDK_RECORDS = {
  (PRELUDE, 'GXColor'): 'u8 r, g, b, a;',
  (PRELUDE, 'Vec'): 'f32 x, y, z;',
  (PRELUDE, 'GXRenderModeObj'): (
    'u32 viTVmode; u16 fbWidth, efbHeight, xfbHeight, viXOrigin, viYOrigin, viWidth, viHeight;'
    'u32 xFBmode; u8 field_rendering, aa, sample_pattern[12][2], vfilter[7];'
  ),
  (PRELUDE, 'OSThreadQueue'): 'OSThread *head, *tail;',
}
SDK_ZERO_SIZES = {(PRELUDE, 'OSThread'): 0x318, (PRELUDE, 'GXTexObj'): 0x20}
SDK_OBJECTS = {'GXMpal480IntDf', 'GXNtsc480IntDf', 'GXPal528IntDf'}
# uc2: globals the linked musyx runtime defines that host code declares. a generated copy breaks the sanitizer link
MUSYX_OBJECTS = {'synthRealTime'}
STRING_TAIL_PREFIXES = {0x8027C2C0, 0x8027CEB0, 0x802832DC, 0x80375120}
# auto-gap symbol referenced by src/game/gfx/fade.c that is not listed in symbols.txt
SYNTHETIC_SYMBOLS = {
  'gap_06_80275B1A_rodata': ('.rodata', 0x80275B1A, 6, 1, 'auto_06_80275AF0_rodata', True),
}


@dataclass(frozen=True)
class Symbol:
  section: str
  address: int
  size: int
  kind: int
  unit: str
  automatic: bool


@dataclass(frozen=True)
class Declaration:
  base: str
  dimensions: tuple[str, ...] = ()
  header: str = ''

  def splice(self, NAME):
    DIMS = ''.join(f'[{N}]' for N in self.dimensions)
    if '(*)' in self.base:
      return self.base.replace('(*)', f'(*{NAME}{DIMS})', 1)
    return f'{self.base} {NAME}{DIMS}'


@dataclass(frozen=True)
class Layout:
  kind: str
  size: int
  alignment: int
  items: tuple = ()
  type_name: str = ''
  c_type: str = ''


@dataclass
class Catalog:
  symbols: dict
  hints: dict
  constructor_start: int
  rodata_start: int
  rodata_size: int
  dol_sha1: str


@dataclass
class Sources:
  shared: dict
  local: dict
  defined: dict
  c_defined_data: set
  c_defined_fns: set
  records: dict
  record_c_types: dict
  unions: set
  native_sizes: dict
  aliases: dict
  includes: dict
  bounds: dict
  spans: dict
  overrides: dict


class Unsupported(ValueError):
  pass


def load_catalog():
  CONFIG_TEXT = CONFIG.read_text(encoding='utf-8')
  HASH = re.search(r'^hash:\s*([0-9a-f]{40})\s*$', CONFIG_TEXT, re.M)
  if not HASH:
    raise ValueError(f'no valid SHA-1 in {CONFIG.relative_to(ROOT)}')
  SYMBOLS = {}
  HINTS = {}
  for _, MATCH in read_symbols(SYMBOLS_FILE):
    if not MATCH:
      continue
    NAME, SECTION, ADDRESS, METADATA = MATCH.groups()
    ADDR = int(ADDRESS, 16)
    SIZE_M = re.search(r'\bsize:0x([0-9a-fA-F]+)', METADATA)
    SIZE = int(SIZE_M[1], 16) if SIZE_M else 0
    KIND = 2 if SECTION in CODE else 1
    HINT = re.search(r'\bdata:([\w]+)', METADATA)
    if HINT:
      HINTS[NAME] = HINT[1]
    AUTO = NAME.startswith(('lbl_', 'fn_', 'gap_', 'jumptable_'))
    SYMBOLS[NAME] = Symbol(SECTION, ADDR, SIZE, KIND, '', AUTO)
  for NAME, ARGS in SYNTHETIC_SYMBOLS.items():
    SYMBOLS.setdefault(NAME, Symbol(*ARGS))
  if '_ctors' not in SYMBOLS or SYMBOLS['_ctors'].section != '.ctors':
    raise ValueError('missing _ctors symbol in symbols.txt')
  # compute the full .rodata span from splits.txt
  RODATA_MIN = None
  RODATA_MAX = None
  for LINE in SPLITS_FILE.read_text(encoding='utf-8').splitlines():
    M = re.match(r'^\s+\.rodata\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)', LINE)
    if M:
      START, END = int(M[1], 16), int(M[2], 16)
      RODATA_MIN = START if RODATA_MIN is None else min(RODATA_MIN, START)
      RODATA_MAX = END if RODATA_MAX is None else max(RODATA_MAX, END)
  if RODATA_MIN is None or RODATA_MAX is None or RODATA_MAX <= RODATA_MIN:
    raise ValueError('could not determine .rodata span from splits.txt')
  return Catalog(SYMBOLS, HINTS, SYMBOLS['_ctors'].address, RODATA_MIN, RODATA_MAX - RODATA_MIN, HASH[1])


def condition_value(TEXT, MACROS):
  DISJUNCTION = []
  for TERM in TEXT.split('||'):
    CONJUNCTION = []
    for FACTOR in TERM.split('&&'):
      FACTOR = FACTOR.strip()
      MATCH = re.fullmatch(r'(!?)\s*defined\s*\(\s*(\w+)\s*\)', FACTOR)
      VALUE = MACROS.get(MATCH[2] if MATCH else FACTOR)
      if MATCH and MATCH[1] and VALUE is not None:
        VALUE = not VALUE
      CONJUNCTION.append(VALUE)
    DISJUNCTION.append(False if False in CONJUNCTION else None if None in CONJUNCTION else True)
  return True if True in DISJUNCTION else None if None in DISJUNCTION else False


def host_text(SOURCE, CXX=False):
  TEXT = TOKEN.sub(lambda M: M[0] if M[0].startswith('"') and
    re.search(r'^\s*(?:#\s*include|extern)\s*$', SOURCE[SOURCE.rfind('\n', 0, M.start()) + 1:M.start()])
    else ' ' + '\n' * M[0].count('\n'), SOURCE)
  ACTIVE = True
  MACROS = dict(SHARED_MACROS, __cplusplus=CXX, PORT_CPP_VIEW=CXX)
  STACK = []
  LINES = []
  for LINE in TEXT.splitlines():
    MATCH = re.match(r'^\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b\s*(.*)', LINE)
    if not MATCH:
      LINES.append(LINE if ACTIVE else '')
      continue
    DIRECTIVE, CONDITION = MATCH.groups()
    if DIRECTIVE in ('ifdef', 'ifndef', 'if'):
      VALUE = condition_value(CONDITION, MACROS)
      if DIRECTIVE == 'ifndef' and VALUE is not None:
        VALUE = not VALUE
      STACK.append((ACTIVE, VALUE))
      ACTIVE = ACTIVE and VALUE is not False
    elif DIRECTIVE in ('else', 'elif'):
      PARENT, VALUE = STACK[-1]
      NEXT = True if DIRECTIVE == 'else' else condition_value(CONDITION, MACROS)
      ACTIVE = PARENT and VALUE is not True and NEXT is not False
      if NEXT is True:
        STACK[-1] = (PARENT, True)
    else:
      ACTIVE, _ = STACK.pop()
    LINES.append('')
  return '\n'.join(LINES)


def parse_declaration(TEXT, HEADER=''):
  BE = BE_FIELD.fullmatch(TEXT.strip())
  if BE:
    DIMS = tuple(re.findall(r'\[\s*([^\]]*?)\s*\]', BE[3]))
    return BE[2], Declaration(BE[1], DIMS, HEADER)
  CALLBACK = FUNCTION_POINTER.fullmatch(TEXT.strip())
  if CALLBACK:
    BASE = f'{CALLBACK["result"].strip()} (*)({CALLBACK["args"]})'
    DIMS = tuple(re.findall(r'\[\s*([^\]]*?)\s*\]', CALLBACK['dims']))
    return CALLBACK['name'], Declaration(BASE, DIMS, HEADER)
  MATCH = DECL.fullmatch(TEXT.strip())
  if not MATCH:
    return None
  BASE = ' '.join(MATCH['base'].replace('*', ' * ').split())
  DIMS = tuple(re.findall(r'\[\s*([^\]]*?)\s*\]', MATCH['dims']))
  return MATCH['name'], Declaration(BASE, DIMS, HEADER)


def include_closure(HEADERS, INCLUDES_BY_HEADER):
  SEEN = set()
  PENDING = list(HEADERS)
  while PENDING:
    HEADER = PENDING.pop()
    if HEADER not in SEEN:
      SEEN.add(HEADER)
      PENDING.extend(INCLUDES_BY_HEADER.get(HEADER, ()))
  return SEEN


def type_headers(BASE, HEADERS, RECORDS, NATIVE_SIZES, ALIASES):
  NAME = base_type(BASE).rstrip(' *')
  OWNERS = {HEADER for HEADER in HEADERS if (HEADER, NAME) in RECORDS or (HEADER, NAME) in ALIASES}
  return OWNERS or {HEADER for HEADER in HEADERS if (HEADER, NAME) in NATIVE_SIZES}


def c_scope_spans(TEXT):
  # returns intervals inside extern "C" { ... } or PORT_C_BEGIN .. PORT_C_END
  STACK = []
  SPANS = []
  C_START = None
  for MARK in C_SCOPES.finditer(TEXT):
    PART = MARK[0]
    if PART in {'}', 'PORT_C_END'}:
      if STACK:
        WAS_C = STACK.pop()
        if WAS_C and not any(STACK) and C_START is not None:
          SPANS.append((C_START, MARK.start()))
          C_START = None
    else:
      IS_C = (PART != '{') or (STACK[-1] if STACK else False)
      if IS_C and not any(STACK):
        C_START = MARK.end()
      STACK.append(IS_C)
  if C_START is not None:
    SPANS.append((C_START, len(TEXT)))
  return SPANS


def in_spans(POS, SPANS):
  return any(START <= POS < END for START, END in SPANS)


def include_source_fragments(TEXT, DIRECTORY, CXX):
  def include(MATCH):
    NAME = MATCH[1]
    if NAME.endswith('.inc') and (DIRECTORY / NAME).is_file():
      return '\n' + host_text((DIRECTORY / NAME).read_text(encoding='utf-8'), CXX)
    return MATCH[0]
  return INCLUDES.sub(include, TEXT)


def is_static_def(TEXT, NAME):
  return bool(re.search(rf'^\s*(?:static|PORT_STATIC)\b[^\n;{{]*\b{re.escape(NAME)}\b', TEXT, re.M))


def read_types(CATALOG):
  SHARED = collections.defaultdict(list)
  LOCAL = collections.defaultdict(list)
  DEFINED = collections.defaultdict(set)
  C_DEFINED_DATA = set()
  C_DEFINED_FNS = set()
  RECORDS = dict(SDK_RECORDS)
  RECORD_C_TYPES = {KEY: KEY[1] for KEY in SDK_RECORDS}
  UNIONS = set()
  NATIVE_SIZES = dict(SDK_ZERO_SIZES)
  TYPE_ALIASES = {}
  INCLUDES_BY_HEADER = {}
  BOUNDS = {}
  SPANS = collections.defaultdict(set)
  LOCAL_SOURCES = []
  C_DECLARED_FNS_BY_HDR = collections.defaultdict(set)
  C_DECLARED_DATA_BY_HDR = collections.defaultdict(set)
  MW_ONLY_DEFS = set()
  HOST_USED_NAMES = set()
  SKIP = set((ROOT / 'port/skip_units.txt').read_text().splitlines())
  PATHS = sorted((ROOT / 'include/game').rglob('*.h'))
  PATHS += [ROOT / P for P in game_sources(ROOT=ROOT)]
  PATHS += sorted((ROOT / 'port/src/host').glob('*'))

  # first pass: collect headers, C-linked declarations, records, aliases, and source texts
  RAW_SOURCES = []
  for PATH in PATHS:
    RELATIVE = PATH.relative_to(ROOT).as_posix()
    if RELATIVE in SKIP or PATH.suffix not in {'.h', '.c', '.cpp'}:
      continue
    SOURCE = PATH.read_text(encoding='utf-8', errors='replace')
    HEADER = RELATIVE.removeprefix('include/') if PATH.suffix == '.h' else ''
    CXX = PATH.suffix == '.cpp' or (not HEADER and bool(
      re.search(r'^\s*#\s*pragma\s+cplusplus\s+on\b', SOURCE, re.M)))
    TEXT = host_text(SOURCE, CXX)
    if HEADER:
      INCLUDES_BY_HEADER[HEADER] = INCLUDES.findall(TEXT)
      # evaluate headers with __cplusplus=1 so #ifdef __cplusplus extern "C" { ... } scopes stay visible
      HDR_CXX_TEXT = host_text(SOURCE, CXX=True)
      HDR_C_SPANS = c_scope_spans(HDR_CXX_TEXT)
      for NAME, VALUE in re.findall(r'^\s*#\s*define\s+(\w+)[ \t]+([^\n]+)', TEXT, re.M):
        if BOUND.fullmatch(VALUE.strip()):
          BOUNDS[HEADER, NAME] = VALUE.strip()
      for MATCH in FUNCTION.finditer(HDR_CXX_TEXT):
        NAME = MATCH['name']
        SYMBOL = CATALOG.symbols.get(NAME)
        if SYMBOL and SYMBOL.section in CODE and MATCH['end'] == ';' and (
            MATCH['link'] or in_spans(MATCH.start(), HDR_C_SPANS)):
          C_DECLARED_FNS_BY_HDR[HEADER].add(NAME)
      for MATCH in DECL_HEAD.finditer(HDR_CXX_TEXT):
        RESULT = parse_declaration(MATCH[1], HEADER)
        if RESULT and RESULT[0] in CATALOG.symbols and (
            'extern "C"' in MATCH[0] or 'PORT_C_ENTRY' in MATCH[0] or in_spans(MATCH.start(), HDR_C_SPANS)):
          C_DECLARED_DATA_BY_HDR[HEADER].add(RESULT[0])
      for NAME, WIDTH in NATIVE_SIZE.findall(TEXT):
        NATIVE_SIZES[HEADER, NAME] = int(WIDTH, 0)
      for PATTERN, KW in ((RECORD, 'struct'), (UNION, 'union')):
        for MATCH in PATTERN.finditer(TEXT):
          IS_TYPEDEF = bool(MATCH[1])
          TAG, ALIAS_NAME = MATCH[2], MATCH[4]
          if IS_TYPEDEF and ALIAS_NAME:
            RECORDS[HEADER, ALIAS_NAME] = MATCH[3]
            RECORD_C_TYPES[HEADER, ALIAS_NAME] = ALIAS_NAME
            if PATTERN is UNION:
              UNIONS.add((HEADER, ALIAS_NAME))
          if TAG:
            RECORDS[HEADER, TAG] = MATCH[3]
            RECORD_C_TYPES[HEADER, TAG] = ALIAS_NAME if (IS_TYPEDEF and ALIAS_NAME == TAG) else f'{KW} {TAG}'
            if PATTERN is UNION:
              UNIONS.add((HEADER, TAG))
    else:
      TEXT = include_source_fragments(TEXT, PATH.parent, CXX)
      DIRECT = INCLUDES.findall(TEXT)
      LOCAL_SOURCES.append((RELATIVE, TEXT, DIRECT))
      RAW_SOURCES.append((RELATIVE, TEXT, CXX, DIRECT))
      # track names actually referenced in host code (outside bare extern declarations)
      HOST_BODY = DECL_HEAD.sub('', TEXT)
      HOST_USED_NAMES.update(re.findall(r'\b[A-Za-z_]\w*\b', HOST_BODY))
      if '__MWERKS__' in SOURCE:
        CLEAN_RAW = TOKEN.sub(lambda M: ' ' + '\n' * M[0].count('\n'), SOURCE)
        for HEAD in (*DEF_HEAD.findall(CLEAN_RAW), *ALIGNED_DEF.findall(CLEAN_RAW)):
          RES = parse_declaration(HEAD)
          if RES and RES[0] in CATALOG.symbols and CATALOG.symbols[RES[0]].section in SECTIONS:
            MW_ONLY_DEFS.add(RES[0])
    ALIASES = {ALIAS_NAME: TYPE for TYPE, ALIAS_NAME in ALIAS.findall(TEXT)}
    if HEADER:
      for NAME, BASE in ALIASES.items():
        TYPE_ALIASES[HEADER, NAME] = BASE
      for MATCH in re.finditer(r'\btypedef\s+([^;]+);', TEXT):
        TYPE = parse_declaration(MATCH[1], HEADER)
        if TYPE and not TYPE[1].dimensions:
          TYPE_ALIASES[HEADER, TYPE[0]] = TYPE[1].base
    for MATCH in DECL_HEAD.finditer(TEXT):
      RESULT = parse_declaration(MATCH[1], HEADER)
      if RESULT and RESULT[0] in CATALOG.symbols:
        NAME, ENTRY = RESULT
        if not HEADER and ENTRY.base in ALIASES:
          ENTRY = Declaration(ALIASES[ENTRY.base], ENTRY.dimensions)
        (SHARED if HEADER else LOCAL)[NAME].append((RELATIVE, ENTRY))

  for HEADER, HEADERS in INCLUDES_BY_HEADER.items():
    INCLUDES_BY_HEADER[HEADER] = include_closure(HEADERS, INCLUDES_BY_HEADER)

  # second pass: identify defined C-linkage functions and data in source files
  for RELATIVE, TEXT, CXX, DIRECT in RAW_SOURCES:
    C_SPANS = c_scope_spans(TEXT) if CXX else []
    FILE_HEADERS = include_closure(DIRECT, INCLUDES_BY_HEADER)
    FILE_C_FNS = set().union(*(C_DECLARED_FNS_BY_HDR.get(H, ()) for H in FILE_HEADERS)) if FILE_HEADERS else set()
    FILE_C_DATA = set().union(*(C_DECLARED_DATA_BY_HDR.get(H, ()) for H in FILE_HEADERS)) if FILE_HEADERS else set()
    CONST_TYPEDEFS = set()
    if CXX:
      for MATCH in re.finditer(r'\btypedef\s+([^;]+);', TEXT):
        TY = parse_declaration(MATCH[1])
        if TY and is_const_object(TY[1].base):
          CONST_TYPEDEFS.add(TY[0])
      for MATCH in FUNCTION.finditer(TEXT):
        if MATCH['end'] == ';' and (MATCH['link'] or in_spans(MATCH.start(), C_SPANS)):
          FILE_C_FNS.add(MATCH['name'])
      for MATCH in DECL_HEAD.finditer(TEXT):
        if 'extern "C"' in MATCH[0] or in_spans(MATCH.start(), C_SPANS):
          RES = parse_declaration(MATCH[1])
          if RES:
            FILE_C_DATA.add(RES[0])
    for MATCH in FUNCTION.finditer(TEXT):
      if MATCH['end'] != '{':
        continue
      NAME = MATCH['name']
      SYMBOL = CATALOG.symbols.get(NAME)
      if not SYMBOL or SYMBOL.section not in CODE:
        continue
      RES = MATCH['result'].strip()
      if (RES.startswith(('static ', 'PORT_STATIC ', 'inline '))
          or ' static ' in f' {RES} ' or ' inline ' in f' {RES} '):
        continue
      if not CXX or MATCH['link'] or in_spans(MATCH.start(), C_SPANS) or NAME in FILE_C_FNS:
        C_DEFINED_FNS.add(NAME)
    for MATCH in DEF_HEAD.finditer(TEXT):
      RESULT = parse_declaration(MATCH[1])
      if not RESULT or RESULT[0] not in CATALOG.symbols:
        continue
      NAME = RESULT[0]
      if CATALOG.symbols[NAME].section not in SECTIONS:
        continue
      DEFINED[NAME].add(RELATIVE)
      FULL = MATCH[0]
      if re.match(r'^\s*(?:static|PORT_STATIC)\b', FULL) or is_static_def(TEXT, NAME):
        continue
      # in c++, namespace-scope const (including via typedef) has internal linkage unless explicitly declared extern
      IS_CONST = is_const_object(RESULT[1].base) or base_type(RESULT[1].base) in CONST_TYPEDEFS
      if CXX and IS_CONST and NAME not in FILE_C_DATA:
        continue
      if not CXX or 'PORT_C_ENTRY' in FULL or in_spans(MATCH.start(), C_SPANS) or NAME in FILE_C_DATA:
        C_DEFINED_DATA.add(NAME)
    for MATCH in ALIGNED_DEF.finditer(TEXT):
      RESULT = parse_declaration(MATCH[1])
      if not RESULT or RESULT[0] not in CATALOG.symbols:
        continue
      NAME = RESULT[0]
      if CATALOG.symbols[NAME].section not in SECTIONS:
        continue
      DEFINED[NAME].add(RELATIVE)
      if not is_static_def(TEXT, NAME):
        if not CXX or in_spans(MATCH.start(), C_SPANS) or NAME in FILE_C_DATA:
          C_DEFINED_DATA.add(NAME)

  for NAME in SDK_OBJECTS & CATALOG.symbols.keys():
    DEFINED[NAME].add('aurora:dolphin/gx/GXFrameBuffer.cpp')
    C_DEFINED_DATA.add(NAME)
  for NAME in MUSYX_OBJECTS & CATALOG.symbols.keys():
    DEFINED[NAME].add('libs/musyx/src/musyx/runtime/synth.c')
    C_DEFINED_DATA.add(NAME)

  for RELATIVE, TEXT, DIRECT in LOCAL_SOURCES:
    HEADERS = include_closure(DIRECT, INCLUDES_BY_HEADER)
    PRIVATE = {NAME for MATCH in RECORD.finditer(TEXT) for NAME in (MATCH[2], MATCH[4]) if NAME}
    PRIVATE.update(re.findall(r'\b(?:struct|class)\s+(\w+)\s*:', TEXT))
    for MATCH in DECL_HEAD.finditer(TEXT):
      RESULT = parse_declaration(MATCH[1])
      if not RESULT or RESULT[0] not in LOCAL:
        continue
      NAME, ENTRY = RESULT
      BASE = base_type(ENTRY.base).rstrip(' *')
      if BASE in TYPES or BASE in PRIVATE:
        continue
      OWNERS = type_headers(ENTRY.base, HEADERS, RECORDS, NATIVE_SIZES, TYPE_ALIASES)
      if len(OWNERS) == 1:
        VIEWS = LOCAL[NAME]
        for i, (FILE, VIEW) in enumerate(VIEWS):
          if FILE == RELATIVE and VIEW == ENTRY:
            VIEWS[i] = (FILE, replace(VIEW, header=next(iter(OWNERS))))
    for NAME, OFFSET in BYTE_SPAN.findall(TEXT):
      if NAME not in CATALOG.symbols:
        continue
      VIEWS = [T for FILE, T in LOCAL[NAME] if FILE == RELATIVE]
      VIEWS += [T for _, T in SHARED[NAME] if T.header in HEADERS]
      if any(T.dimensions and base_type(T.base) in {'s8', 'u8', 'char'} for T in VIEWS):
        SPANS[NAME].add((int(OFFSET, 0), RELATIVE))

  OVERRIDES = {}
  with (ROOT / 'port/data_types.tsv').open(encoding='utf-8', newline='') as STREAM:
    READER = csv.DictReader(STREAM, delimiter='\t')
    if READER.fieldnames != ['name', 'type', 'header']:
      raise ValueError('data_types.tsv must have name, type and header columns')
    for ROW in READER:
      NAME = ROW['name']
      BASE, BRACKET, DIMENSIONS = ROW['type'].partition('[')
      TYPE = parse_declaration(f'{BASE.strip()} {NAME}{BRACKET}{DIMENSIONS}', ROW['header'])
      if not TYPE or TYPE[0] != NAME or NAME not in CATALOG.symbols or NAME in OVERRIDES:
        raise ValueError(f'invalid or duplicate type map entry for {NAME}')
      OVERRIDES[NAME] = TYPE[1]

  # symbols defined only under #ifdef __MWERKS__ (or native __vt__ tables) and never used in active host code
  for NAME in MW_ONLY_DEFS - DEFINED.keys():
    if NAME not in HOST_USED_NAMES:
      DEFINED[NAME].add('<mwcc-only>')
  for NAME in list(SHARED.keys()):
    if NAME.startswith('__vt__') and NAME not in HOST_USED_NAMES and NAME not in OVERRIDES and NAME not in DEFINED:
      DEFINED[NAME].add('<mwcc-only>')

  return Sources(SHARED, LOCAL, DEFINED, C_DEFINED_DATA, C_DEFINED_FNS, RECORDS, RECORD_C_TYPES,
    UNIONS, NATIVE_SIZES, TYPE_ALIASES, INCLUDES_BY_HEADER, BOUNDS, SPANS, OVERRIDES)


def base_type(BASE):
  return ' '.join(WORD for WORD in BASE.split() if WORD not in QUALIFIERS)


def is_const_object(BASE):
  if '(*)' in BASE:
    return False
  if '*' in BASE:
    TAIL = BASE.rsplit('*', 1)[1]
    return 'const' in TAIL.split()
  return 'const' in BASE.split()


def bound(TEXT):
  if not BOUND.fullmatch(TEXT):
    raise Unsupported(f'private type: unsupported array bound {TEXT!r}')
  TERMS = re.split(r'([+-])', TEXT.replace(' ', ''))
  VALUE = 0
  OPERATOR = '+'
  for TERM in TERMS:
    if TERM in {'+', '-'}:
      OPERATOR = TERM
      continue
    PRODUCT = math.prod(int(NUMBER, 0) for NUMBER in TERM.split('*'))
    VALUE += PRODUCT if OPERATOR == '+' else -PRODUCT
  if VALUE < 1:
    raise Unsupported(f'private type: invalid array bound {TEXT!r}')
  return VALUE


def array_bound(TEXT, HEADER, SOURCES):
  if IDENT.fullmatch(TEXT):
    HEADERS = {HEADER} | SOURCES.includes.get(HEADER, set())
    VALUES = {SOURCES.bounds[H, TEXT] for H in HEADERS if (H, TEXT) in SOURCES.bounds}
    if len(VALUES) == 1:
      return bound(next(iter(VALUES)))
  return bound(TEXT)


def align(OFFSET, ALIGNMENT):
  return (OFFSET + ALIGNMENT - 1) // ALIGNMENT * ALIGNMENT


def record_members(TEXT, HEADER):
  for FIELD in TEXT.split(';'):
    if not FIELD.strip():
      continue
    PARSED = parse_declaration(FIELD, HEADER)
    if PARSED:
      yield PARSED
      continue
    if ',' not in FIELD or '(' in FIELD:
      raise Unsupported('a field without a supported native layout')
    FIRST, *REST = FIELD.split(',')
    PARSED = parse_declaration(FIRST, HEADER)
    if not PARSED:
      raise Unsupported('a field without a supported native layout')
    yield PARSED
    SPECIFIER = PARSED[1].base.split('*', 1)[0].strip()
    for FIELD in REST:
      PARSED = parse_declaration(f'{SPECIFIER} {FIELD}', HEADER)
      if not PARSED:
        raise Unsupported('a field without a supported native layout')
      yield PARSED


def layout(DECLARATION, SOURCES, SIZE=None, DEPTH=0, ZEROED=False):
  BASE = base_type(DECLARATION.base)
  HEADER = DECLARATION.header
  KEY = HEADER, BASE
  if BASE.endswith('*') or '(*)' in BASE:
    VALUE = Layout('pointer', 4, 4, type_name=DECLARATION.base)
  elif BASE.startswith(('PORT_BE16(', 'PORT_BE32(', 'PORT_BP32(')):
    WIDTH = 2 if BASE.startswith('PORT_BE16(') else 4
    VALUE = Layout('big-endian', WIDTH, WIDTH)
  elif BASE == 'ProcWord':
    VALUE = Layout('proc word', 4, 4, type_name=BASE)
  elif BASE in INTEGER:
    WIDTH, SIGNED = INTEGER[BASE]
    VALUE = Layout('signed' if SIGNED else 'unsigned', WIDTH, WIDTH, type_name=BASE)
  elif BASE in FLOAT:
    FORMAT = FLOAT[BASE]
    WIDTH = struct.calcsize(FORMAT)
    VALUE = Layout(FORMAT, WIDTH, WIDTH, type_name=BASE)
  elif ZEROED and KEY in SOURCES.native_sizes:
    VALUE = Layout('zero record', SOURCES.native_sizes[KEY], 1)
  elif KEY in SOURCES.aliases and DEPTH < 16:
    VALUE = layout(Declaration(SOURCES.aliases[KEY], header=HEADER), SOURCES, DEPTH=DEPTH + 1, ZEROED=ZEROED)
    if VALUE.kind == 'pointer':
      VALUE = replace(VALUE, type_name=DECLARATION.base)
  elif KEY in SOURCES.records and DEPTH < 16:
    OFFSET = 0
    ALIGNMENT = 1
    FIELDS = []
    try:
      MEMBERS = list(record_members(SOURCES.records[KEY], HEADER))
    except Unsupported as ERROR:
      raise Unsupported(f'private type: {BASE} has {ERROR}') from ERROR
    for NAME, MEMBER in MEMBERS:
      CHILD = layout(MEMBER, SOURCES, DEPTH=DEPTH + 1)
      START = align(OFFSET, CHILD.alignment)
      FIELDS.append((NAME, START, CHILD))
      OFFSET = START + CHILD.size
      ALIGNMENT = max(ALIGNMENT, CHILD.alignment)
    if not FIELDS:
      raise Unsupported(f'private type: {BASE} has no fields')
    C_TYPE = SOURCES.record_c_types.get(KEY, BASE)
    if KEY in SOURCES.unions:
      KINDS = {(CHILD.kind, CHILD.size) for _, _, CHILD in FIELDS}
      if len(KINDS) != 1 or FIELDS[0][2].kind != 'big-endian':
        raise Unsupported(f'private type: {BASE} needs an unambiguous union initializer')
      NAME, _, CHILD = FIELDS[0]
      VALUE = Layout('record', CHILD.size, CHILD.alignment, ((NAME, 0, CHILD),), BASE, C_TYPE)
    else:
      VALUE = Layout('record', align(OFFSET, ALIGNMENT), ALIGNMENT, tuple(FIELDS), BASE, C_TYPE)
  elif HEADER and DEPTH < 16:
    OWNERS = type_headers(BASE, {PRELUDE} | SOURCES.includes.get(HEADER, set()),
      SOURCES.records, SOURCES.native_sizes, SOURCES.aliases) - {HEADER}
    if len(OWNERS) == 1:
      return layout(replace(DECLARATION, header=next(iter(OWNERS))), SOURCES, SIZE, DEPTH + 1, ZEROED)
    raise Unsupported(f'private type: {BASE} needs a shared native layout')
  else:
    raise Unsupported(f'private type: {BASE} needs a shared native layout')
  for i, DIMENSION in reversed(list(enumerate(DECLARATION.dimensions))):
    if DIMENSION:
      COUNT = array_bound(DIMENSION, HEADER, SOURCES)
    elif i == 0 and SIZE is not None and SIZE % VALUE.size == 0 and SIZE:
      COUNT = SIZE // VALUE.size
    else:
      raise Unsupported('private type: incomplete array has no proven element count')
    VALUE = Layout('array', COUNT * VALUE.size, VALUE.alignment, (COUNT, VALUE))
  return VALUE


def is_data(CATALOG, NAME):
  return NAME in CATALOG.symbols and CATALOG.symbols[NAME].section in SECTIONS


def required_objects(CATALOG, SOURCES):
  REQUIRED = set()
  for NAME in SOURCES.shared.keys() | SOURCES.local.keys() | SOURCES.overrides.keys():
    if not is_data(CATALOG, NAME) or not IDENT.fullmatch(NAME) or NAME in SOURCES.defined:
      continue
    REQUIRED.add(NAME)
  return REQUIRED


def choose_declaration(NAME, CATALOG, SOURCES):
  KNOWN = SOURCES.shared[NAME] + SOURCES.local[NAME]
  BASES = {base_type(T.base) for _, T in KNOWN}
  if len(BASES) > 1:
    raise Unsupported('conflicting declaration: ' + ', '.join(sorted(BASES)))
  EXTENTS = {T.dimensions for _, T in KNOWN if all(T.dimensions)}
  SHAPES = {len(T.dimensions) for _, T in KNOWN}
  if len(EXTENTS) > 1 or len(SHAPES) > 1:
    raise Unsupported('conflicting declaration: scalar and array views or different array bounds')
  if NAME in SOURCES.overrides:
    return SOURCES.overrides[NAME], 'type map'
  if KNOWN:
    ORDERED = sorted(KNOWN, key=lambda ITEM: (not ITEM[1].header, '' in ITEM[1].dimensions))
    _, DECLARATION = ORDERED[0]
    if not SOURCES.shared[NAME]:
      HEADERS = {T.header for _, T in KNOWN if T.header}
      if len(HEADERS) > 1:
        raise Unsupported('conflicting declaration: type is defined in ' + ', '.join(sorted(HEADERS)))
    if DECLARATION.dimensions and DECLARATION.dimensions[0] == '' and EXTENTS:
      DECLARATION = replace(DECLARATION, dimensions=next(iter(EXTENTS)))
    return DECLARATION, 'shared header' if DECLARATION.header else 'unit local'
  raise Unsupported('no type: no declaration')


def explicit_string_prefix(NAME, DECLARATION, CATALOG, SOURCES):
  return (NAME in SOURCES.overrides and CATALOG.symbols[NAME].section == '.rodata'
    and base_type(DECLARATION.base) == 'char' and len(DECLARATION.dimensions) == 1)


def object_layout(NAME, DECLARATION, CATALOG, SOURCES):
  SYMBOL = CATALOG.symbols[NAME]
  if DECLARATION.header in CPP_HEADERS:
    if base_type(DECLARATION.base).rstrip(' *') not in TYPES:
      raise Unsupported(f'private type: {DECLARATION.header} requires c++')
  if not DECLARATION.header and not base_type(DECLARATION.base).rstrip(' *') in TYPES:
    if not (DECLARATION.base.startswith('struct ') and base_type(DECLARATION.base).endswith('*')):
      raise Unsupported(f'private type: {DECLARATION.base} needs a shared declaration')
  SHAPE = layout(DECLARATION, SOURCES, SYMBOL.size, ZEROED=SYMBOL.section in ZERO)
  STRING_PREFIX = explicit_string_prefix(NAME, DECLARATION, CATALOG, SOURCES)
  GROWS_IN_ZERO_STORAGE = (SYMBOL.section in ZERO and SYMBOL.automatic
    and SHAPE.kind in {'record', 'zero record', 'array'} and SYMBOL.address % SHAPE.alignment == 0
    and 0 < SHAPE.size - SYMBOL.size < 8
    and not any(SYMBOL.address < OTHER.address < SYMBOL.address + SHAPE.size
      for LABEL, OTHER in CATALOG.symbols.items()
      if OTHER.section in SECTIONS and not LABEL.startswith('gap_')))
  if (SHAPE.size > SYMBOL.size and not GROWS_IN_ZERO_STORAGE) or (
      SYMBOL.size - SHAPE.size >= 8 and SYMBOL.address not in STRING_TAIL_PREFIXES and not STRING_PREFIX):
    raise Unsupported(f'conflicting declaration: native extent {SHAPE.size:#x}, dtk extent {SYMBOL.size:#x}')
  return SHAPE


def flatten_array(SHAPE):
  COUNT = 1
  CUR = SHAPE
  while CUR.kind == 'array':
    N, CUR = CUR.items
    COUNT *= N
  return COUNT, CUR


def leaf_op(ELEM, COUNT, DOL_OFF, HOST_OFF_EXPR):
  if ELEM.kind == 'big-endian':
    return f'{{ FEPOR_FIELD_BYTES, 0, {DOL_OFF}U, (u32)({HOST_OFF_EXPR}), {COUNT}U, {ELEM.size}U, {ELEM.size}U }}'
  if ELEM.kind in {'signed', 'unsigned'}:
    if ELEM.size == 1:
      return f'{{ FEPOR_FIELD_BYTES, 0, {DOL_OFF}U, (u32)({HOST_OFF_EXPR}), {COUNT}U, 1U, 1U }}'
    KIND = {2: 'FEPOR_FIELD_U16', 4: 'FEPOR_FIELD_U32', 8: 'FEPOR_FIELD_U64'}[ELEM.size]
    return f'{{ {KIND}, 0, {DOL_OFF}U, (u32)({HOST_OFF_EXPR}), {COUNT}U, 0U, 0U }}'
  if ELEM.kind == 'f':
    return f'{{ FEPOR_FIELD_U32, 0, {DOL_OFF}U, (u32)({HOST_OFF_EXPR}), {COUNT}U, 0U, 0U }}'
  if ELEM.kind == 'd':
    return f'{{ FEPOR_FIELD_U64, 0, {DOL_OFF}U, (u32)({HOST_OFF_EXPR}), {COUNT}U, 0U, 0U }}'
  if ELEM.kind == 'pointer':
    return f'{{ FEPOR_FIELD_PTR, 0, {DOL_OFF}U, (u32)({HOST_OFF_EXPR}), {COUNT}U, 0U, 0U }}'
  if ELEM.kind == 'proc word':
    return f'{{ FEPOR_FIELD_PROCWORD, 0, {DOL_OFF}U, (u32)({HOST_OFF_EXPR}), {COUNT}U, 0U, 0U }}'
  raise Unsupported(f'unsupported runtime field layout kind {ELEM.kind}')


def emit_fields(SHAPE, DOL_OFF=0, HOST_OFF_EXPR='0U', RECORD_C_TYPE='', FIELD_PREFIX=''):
  if SHAPE.kind == 'array':
    COUNT, ELEM = flatten_array(SHAPE)
    if ELEM.kind != 'record':
      return [leaf_op(ELEM, COUNT, DOL_OFF, HOST_OFF_EXPR)]
    SUB = emit_fields(ELEM, 0, '0U', ELEM.c_type, '')
    if len(SUB) > 65535:
      raise Unsupported(f'too many sub-fields in {ELEM.c_type}')
    HEAD = (f'{{ FEPOR_FIELD_REPEAT, {len(SUB)}U, {DOL_OFF}U, (u32)({HOST_OFF_EXPR}), '
            f'{COUNT}U, {ELEM.size}U, (u32)sizeof({ELEM.c_type}) }}')
    return [HEAD, *SUB]
  if SHAPE.kind == 'record':
    C_TYPE = RECORD_C_TYPE or SHAPE.c_type
    OPS = []
    for FIELD, START, CHILD in SHAPE.items:
      SUB_PREFIX = f'{FIELD_PREFIX}{FIELD}'
      if CHILD.kind == 'record':
        OPS.extend(emit_fields(CHILD, DOL_OFF + START, HOST_OFF_EXPR, C_TYPE, f'{SUB_PREFIX}.'))
      else:
        OPS.extend(emit_fields(CHILD, DOL_OFF + START, f'offsetof({C_TYPE}, {SUB_PREFIX})', C_TYPE, ''))
    return OPS
  return [leaf_op(SHAPE, 1, DOL_OFF, HOST_OFF_EXPR)]


def prepare_objects(REQUIRED, CATALOG, SOURCES):
  REASONS = {}
  DECLARATIONS = {}
  SHAPES = {}
  for NAME in sorted(REQUIRED):
    SYMBOL = CATALOG.symbols[NAME]
    try:
      if not IDENT.fullmatch(NAME):
        raise Unsupported('private type: local symbol has no external C name')
      SPANS = sorted((OFFSET, UNIT) for OFFSET, UNIT in SOURCES.spans[NAME] if OFFSET >= SYMBOL.size)
      if SPANS:
        OFFSET, UNIT = SPANS[0]
        raise Unsupported(f'span: {UNIT} uses {NAME}+{OFFSET:#x} beyond the dtk object')
      DECLARATION, _ = choose_declaration(NAME, CATALOG, SOURCES)
      SHAPE = object_layout(NAME, DECLARATION, CATALOG, SOURCES)
      if DECLARATION.header in CPP_HEADERS:
        DECLARATION = replace(DECLARATION, header='')
      TAIL = [OFFSET for OFFSET, UNIT in SOURCES.spans[NAME] if OFFSET >= SHAPE.size]
      if TAIL:
        raise Unsupported(f'span: {NAME}+{min(TAIL):#x} reads the padding after the native extent {SHAPE.size:#x}')
      DIMS = DECLARATION.dimensions
      if DIMS and DIMS[0] == '':
        DECLARATION = replace(DECLARATION, dimensions=(str(SHAPE.items[0]), *DIMS[1:]))
      DECLARATIONS[NAME] = DECLARATION
      SHAPES[NAME] = SHAPE
    except Unsupported as ERROR:
      REASONS[NAME] = str(ERROR)
  return DECLARATIONS, SHAPES, REASONS


def render_sources(CATALOG, DECLARATIONS, SHAPES, SOURCES):
  # one file per header set, ordered by address so names never change link order
  GROUPS = collections.defaultdict(list)
  for NAME in sorted(DECLARATIONS, key=lambda N: (CATALOG.symbols[N].address, N)):
    DECLARATION = DECLARATIONS[NAME]
    HEADERS = tuple(sorted({DECLARATION.header} - {''}))
    GROUPS[HEADERS].append(NAME)

  OUTPUT = {}
  GROUP_NAMES = []
  for i, (HEADERS, NAMES) in enumerate(GROUPS.items()):
    LINES = [f'#include "{PRELUDE}"', '#include "game/port_dol_data.h"', '#include <stddef.h>']
    LINES += [f'#include "{HEADER}"' for HEADER in HEADERS if HEADER != PRELUDE]
    LINES += ['']

    FIELD_LINES = []
    OBJ_LINES = []
    for NAME in NAMES:
      DECL_OBJ = DECLARATIONS[NAME]
      SHAPE = SHAPES[NAME]
      SYMBOL = CATALOG.symbols[NAME]
      ZERO_INIT = '{0}' if SHAPE.kind in {'array', 'record', 'zero record'} else '0'
      CONST_OBJ = is_const_object(DECL_OBJ.base)
      PREFIX = 'FEPOR_RODATA_DEF ' if CONST_OBJ else ''
      LINES.append(f'{PREFIX}{DECL_OBJ.splice(NAME)} = {ZERO_INIT};')

      FLAGS = 'FEPOR_OBJ_CONST' if CONST_OBJ else '0U'
      if SYMBOL.section in ZERO:
        OBJ_LINES.append(
          f'  {{ "{NAME}", (void *)&{NAME}, {SYMBOL.address:#x}U, {SHAPE.size:#x}U, '
          f'(u32)sizeof({NAME}), {FLAGS}, 0, 0U }},')
      else:
        OPS = emit_fields(SHAPE)
        F_NAME = f'FEPOR_FIELDS_{i:03d}_{len(FIELD_LINES)}'
        FIELD_LINES.append(f'static const FeporDolField {F_NAME}[] = {{\n  ' + ',\n  '.join(OPS) + '\n};')
        OBJ_LINES.append(
          f'  {{ "{NAME}", (void *)&{NAME}, {SYMBOL.address:#x}U, {SHAPE.size:#x}U, '
          f'(u32)sizeof({NAME}), {FLAGS}, {F_NAME}, {len(OPS)}U }},')

    LINES += ['']
    LINES.extend(FIELD_LINES)
    LINES += ['']
    G_SYM = f'FEPOR_DOL_GROUP_{i:03d}'
    GROUP_NAMES.append((G_SYM, len(OBJ_LINES)))
    LINES.append(f'const FeporDolObject {G_SYM}[{len(OBJ_LINES)}] = {{')
    LINES.extend(OBJ_LINES)
    LINES.append('};')
    LINES.append('')
    OUTPUT[f'data_{i:03d}.c'] = '\n'.join(LINES)

  # unit model string pool tail (0x802738F5 + prefix)
  POOL_SYM_NAME, = (N for N, ITEM in CATALOG.symbols.items()
                    if ITEM.section == '.rodata' and ITEM.address == 0x802738F5 and N in DECLARATIONS)
  POOL_SYMBOL = CATALOG.symbols[POOL_SYM_NAME]
  POOL_PREFIX = SHAPES[POOL_SYM_NAME].size
  POOL_TAIL_ADDR = POOL_SYMBOL.address + POOL_PREFIX
  POOL_TAIL_SIZE = POOL_SYMBOL.size - POOL_PREFIX
  OUTPUT['data_unit_model_strings.c'] = '\n'.join([
    '#include "game/port_dol_data.h"',
    '',
    f'char fepor_unit_model_strings[{POOL_TAIL_SIZE}] = {{0}};',
    '',
    'static const FeporDolField FEPOR_FIELDS_UNIT_MODEL_STRINGS[] = {',
    f'  {{ FEPOR_FIELD_BYTES, 0, 0U, 0U, {POOL_TAIL_SIZE}U, 1U, 1U }}',
    '};',
    '',
    'const FeporDolObject FEPOR_DOL_GROUP_UNIT_MODEL_STRINGS[1] = {',
    f'  {{ "fepor_unit_model_strings", (void *)fepor_unit_model_strings, {POOL_TAIL_ADDR:#x}U, '
    f'{POOL_TAIL_SIZE:#x}U, {POOL_TAIL_SIZE}U, 0U, FEPOR_FIELDS_UNIT_MODEL_STRINGS, 1U }}',
    '};',
    '',
  ])
  GROUP_NAMES.append(('FEPOR_DOL_GROUP_UNIT_MODEL_STRINGS', 1))

  # registry: group list + sorted address table for all source-defined data and functions
  REG = ['#include "game/port_dol_data.h"', '#include "game/port_boot.h"', '#include <stdint.h>', '']
  REG.append(f'const char FEPOR_DOL_SHA1[] = "{CATALOG.dol_sha1}";')
  REG.append(f'const u32 FEPOR_DOL_CTORS_ADDR = {CATALOG.constructor_start:#x}U;')
  REG.append(f'const u32 FEPOR_DOL_RODATA_ADDR = {CATALOG.rodata_start:#x}U;')
  REG.append(f'const u32 FEPOR_DOL_RODATA_SIZE = {CATALOG.rodata_size:#x}U;')
  REG.append('')
  for G_SYM, G_COUNT in GROUP_NAMES:
    REG.append(f'extern const FeporDolObject {G_SYM}[{G_COUNT}];')
  REG.append('')
  REG.append('const FeporDolGroup FEPOR_DOL_GROUPS[] = {')
  for G_SYM, G_COUNT in GROUP_NAMES:
    REG.append(f'  {{ {G_SYM}, {G_COUNT}U }},')
  REG.append('};')
  REG.append(f'const u32 FEPOR_DOL_GROUP_COUNT = {len(GROUP_NAMES)}U;')
  REG.append('')

  # collect source-defined C-linkage symbols (functions + data) for runtime pointer resolution
  SYM_ENTRIES = []
  SEEN_ADDR = set()
  # __init_cpp_exceptions maps to fepor_init_cpp_exceptions for .ctors
  if '__init_cpp_exceptions' in CATALOG.symbols:
    EXC_ADDR = CATALOG.symbols['__init_cpp_exceptions'].address
    SYM_ENTRIES.append((EXC_ADDR, 'fepor_init_cpp_exceptions', True))
    SEEN_ADDR.add(EXC_ADDR)

  for NAME in sorted(SOURCES.c_defined_fns):
    ADDR = CATALOG.symbols[NAME].address
    if ADDR and ADDR not in SEEN_ADDR:
      SYM_ENTRIES.append((ADDR, NAME, True))
      SEEN_ADDR.add(ADDR)

  for NAME in sorted(SOURCES.c_defined_data):
    ADDR = CATALOG.symbols[NAME].address
    if ADDR and ADDR not in SEEN_ADDR:
      SYM_ENTRIES.append((ADDR, NAME, False))
      SEEN_ADDR.add(ADDR)

  SYM_ENTRIES.sort(key=lambda ITEM: (ITEM[0], ITEM[1]))
  for _, NAME, IS_FN in SYM_ENTRIES:
    if NAME == 'fepor_init_cpp_exceptions':
      continue
    if IS_FN:
      REG.append(f'extern void {NAME}(void);')
    else:
      REG.append(f'extern unsigned char {NAME}[];')
  REG.append('')
  REG.append('const FeporDolSymbol FEPOR_DOL_SYMBOLS[] = {')
  for ADDR, NAME, IS_FN in SYM_ENTRIES:
    EXPR = f'(void *)(uintptr_t)&{NAME}' if IS_FN else f'(void *){NAME}'
    REG.append(f'  {{ {ADDR:#x}U, {EXPR} }},')
  REG.append('};')
  REG.append(f'const u32 FEPOR_DOL_SYMBOL_COUNT = {len(SYM_ENTRIES)}U;')
  REG.append('')
  OUTPUT['data_registry.c'] = '\n'.join(REG)
  return OUTPUT


def tsv(HEADERS, ROWS):
  return '\n'.join('\t'.join(map(str, ROW)) for ROW in (HEADERS, *ROWS)) + '\n'


def inventory(CATALOG, SOURCES, REQUIRED):
  for NAME in sorted(REQUIRED, key=lambda N: (CATALOG.symbols[N].section, CATALOG.symbols[N].address, N)):
    SYMBOL = CATALOG.symbols[NAME]
    try:
      _, ORIGIN = choose_declaration(NAME, CATALOG, SOURCES)
    except Unsupported as ERROR:
      ORIGIN = str(ERROR).split(':', 1)[0]
    YIELDS = SOURCES.shared[NAME] + SOURCES.local[NAME]
    yield (NAME, SYMBOL.section, hex(SYMBOL.size), 0, ORIGIN, SYMBOL.unit,
      ','.join(sorted({FILE for FILE, _ in YIELDS})),
      ','.join(f'{OFFSET:#x} ({UNIT})' for OFFSET, UNIT in sorted(SOURCES.spans[NAME]) if OFFSET >= SYMBOL.size))


def publish(OUT, OUTPUT, CHECK):
  SOURCES = {NAME for NAME in OUTPUT if NAME.endswith('.c')}
  OLD = {PATH.name for PATH in OUT.glob('data_*.c')}
  CHANGED = {}
  for NAME, CONTENT in OUTPUT.items():
    PATH = OUT / NAME
    if not PATH.is_file() or PATH.read_text(encoding='utf-8') != CONTENT:
      CHANGED[NAME] = CONTENT
  if CHECK:
    if OLD != SOURCES:
      raise ValueError(f'generated source list is stale in {OUT}. Run tools/port_data.py')
    if CHANGED:
      raise ValueError(f'{OUT / next(iter(CHANGED))} is missing or stale. Run tools/port_data.py')
    return
  if not CHANGED and OLD == SOURCES:
    return
  OUT.mkdir(parents=True, exist_ok=True)
  (OUT / 'stamp').unlink(missing_ok=True)
  for NAME in OLD - SOURCES:
    (OUT / NAME).unlink(missing_ok=True)
  CHANGED.pop('stamp', None)
  CHANGED['stamp'] = OUTPUT['stamp']
  for NAME, CONTENT in CHANGED.items():
    with tempfile.NamedTemporaryFile(dir=OUT, mode='w', encoding='utf-8', newline='\n', delete=False) as FILE:
      FILE.write(CONTENT)
    Path(FILE.name).replace(OUT / NAME)


def main():
  PARSER = argparse.ArgumentParser(description=__doc__)
  # kept optional for backwards compatibility with older scripts that pass --iso or --dol
  INPUT = PARSER.add_mutually_exclusive_group()
  INPUT.add_argument('--iso', type=Path, help='unused (runtime loader reads main.dol from the ISO at startup)')
  INPUT.add_argument('--dol', type=Path, help='unused (runtime loader reads main.dol from the ISO at startup)')
  PARSER.add_argument('--out', type=Path, default=ROOT / 'build/port_data')
  PARSER.add_argument('--check', action='store_true')
  ARGS = PARSER.parse_args()
  WORK = ROOT / 'build'
  OUT = ARGS.out.resolve()
  if OUT.is_relative_to(ROOT) and not OUT.is_relative_to(WORK):
    PARSER.error('--out must be in the build tree, outside the source directories')
  WORK.mkdir(exist_ok=True)
  CATALOG = load_catalog()
  SOURCES = read_types(CATALOG)
  REQUIRED = required_objects(CATALOG, SOURCES)
  DECLARATIONS, SHAPES, REASONS = prepare_objects(REQUIRED, CATALOG, SOURCES)
  OUTPUT = render_sources(CATALOG, DECLARATIONS, SHAPES, SOURCES)
  OUTPUT['LEFT.tsv'] = tsv(('symbol', 'section', 'reason'),
    ((NAME, CATALOG.symbols[NAME].section, WHY) for NAME, WHY in sorted(REASONS.items())))
  OUTPUT['inventory.tsv'] = tsv(('symbol', 'section', 'size', 'relocations', 'type source', 'dtk unit', 'declarations', 'spans'),
    inventory(CATALOG, SOURCES, REQUIRED))
  OUTPUT['stamp'] = f'GFEP01 runtime {CATALOG.dol_sha1}\n'
  publish(OUT, OUTPUT, ARGS.check)
  ACTION = 'checked' if ARGS.check else 'generated'
  print(f'{ACTION} {len(DECLARATIONS)} objects, {len(REASONS)} left, {len(OUTPUT) - 3} C files (zero-ISO schema)')
  return 0


if __name__ == '__main__':
  try:
    sys.exit(main())
  except (OSError, ValueError) as ERROR:
    sys.exit(f'port_data.py: {ERROR}')
