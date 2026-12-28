#!/usr/bin/env python3
# turn complete tu_split groups that hold pooled functions into linkable multi-section units
# a group is complete when every function in it is either a single-function unit or in
# build/drafts/pool.json. its sources are concatenated in address order into the merged unit they extend, else into
# tu_<start>.c in the folder of the first one, for you to rename (config/GFEP01/splits.txt has the addresses, so any name works)
# and compiled. each data section the object emits is placed at the lowest address the group's
# asm references in that section, and must match the dol there (relocated words masked).
# the group's own functions must fill .text exactly, in address order. other functions in the object
# (string-pool pads, copies of inline helpers) are allowed when the linker will drop them: uncalled
# ones are wrapped in force_active off, and a called one must be a weak copy of a function defined
# elsewhere, so calls resolve to the real one.
# a tu's .data is contiguous and starts 8-aligned, so it can hold objects the group's sources only
# declare extern (or only neighbouring functions use): those are defined from the dol's bytes at their
# place in the source (define_gap_data). a group whose data overlaps a tu unit that already exists, or
# one that passed earlier in the same run, is merged into it
# passing groups replace their single-function units (and any tu unit they extend) in game.json and splits.txt
# usage: tools/tu_units.py [-n] [group start ...]   (-n: report only; run ninja and tools/tu_split.py first)
import sys, os, re, glob, json, bisect, shlex, struct, subprocess, tempfile, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'libsync'))
from codeonly import CFLAGS
from elfdol import Elf, Dol, SDA_BASE, SDA2_BASE, sext16
from ctors import ctor_names
from unit_paths import folder_at, is_merged, spans

def port_in(S):
  # sources spell mwcc's section and weak placement through the port.h macros, the merger works on the raw form
  return re.sub(r'\bPORT_WEAK\b', '__declspec(weak)', re.sub(r'\bPORT_SECTION\(("[^"]*")\)', r'__declspec(section \1)', S))

def port_out(S):
  return re.sub(r'__declspec\(weak\)', 'PORT_WEAK', re.sub(r'__declspec\(section ("[^"]*")\)', r'PORT_SECTION(\1)', S))
CTORS = ctor_names()

DRY = '-n' in sys.argv
ONLY = {A.upper() for A in sys.argv[1:] if not A.startswith('-')}
DATA_SECS = ('.data', '.rodata', '.bss', '.sdata', '.sbss', '.sdata2', '.sbss2')
KNOWN = {'', '.text', '.ctors', '.symtab', '.strtab', '.shstrtab', '.comment', '.mwcats.text'} | set(DATA_SECS)
DOL = Dol('orig/GFEP01/sys/main.dol')
GROUPS = json.load(open('build/tu_split.json'))
# an explicit START-END argument tries that range as one group (a widened range, for testing)
for A in [A for A in ONLY if '-' in A]:
  X, Y = A.split('-')
  # the proposed group with the same start would be applied a second time over the explicit range (r341)
  GROUPS = [G for G in GROUPS if G['start'] != int(X, 16)]
  GROUPS.insert(0, {'start': int(X, 16), 'end': int(Y, 16)}); ONLY.add(X)
GAME = json.load(open('config/GFEP01/game.json'))
# units go by their path under src/game without .c
UNITS = {E['name'][5:-2] for E in GAME}
POOL = json.load(open('build/drafts/pool.json'))

# symbols: name -> (section, address, comment); per-section sorted starts
SYM = {}; SYMSIZE = {}; STARTS = collections.defaultdict(list); TEXT = {}
for L in open('config/GFEP01/symbols.txt'):
  M = re.match(r'^(\S+) = (\S+):0x([0-9A-Fa-f]+);(.*)', L)
  if not M: continue
  A = int(M.group(3), 16)
  SYM[M.group(1)] = (M.group(2), A, M.group(4))
  MS = re.search(r'size:0x([0-9A-Fa-f]+)', M.group(4))
  if MS: SYMSIZE[M.group(1)] = int(MS.group(1), 16)
  if M.group(2) == '.text': TEXT[A] = M.group(1)
  else: STARTS[M.group(2)].append((A, M.group(1)))
for V in STARTS.values(): V.sort()
TADDRS = sorted(TEXT)
UNIT_FILES = {N: N for N in UNITS}
for PATH, (START, END) in spans().items():
  UNIT = PATH[9:-2]
  if UNIT in UNITS and not is_merged(PATH) and START in TEXT: UNIT_FILES[TEXT[START]] = UNIT
UNITS.update(UNIT_FILES)

# data symbols each function references, from dtk's asm
RE_REF = re.compile(r'([A-Za-z_@$.][\w@$.]*?)(?:\+0x[0-9A-Fa-f]+)?@(?:ha|h|l|sda21)\b')
REFS = collections.defaultdict(set); USERS = collections.defaultdict(set)
for PATH in glob.glob('build/GFEP01/asm/**/*.s', recursive=True):
  CUR = None
  for L in open(PATH):
    if L.startswith('.fn '): CUR = L.split()[1].rstrip(','); continue
    if L.startswith('.endfn'): CUR = None; continue
    if CUR:
      for N in RE_REF.findall(L):
        if N in SYM and SYM[N][0] in DATA_SECS:
          REFS[CUR].add(N); USERS[N].add(CUR)

# functions already linked inside a tu unit: a group whose data shares that tu is merged into it
INTU = {}; TU_RANGE = {}
for PATH, (START, END) in spans().items():
  if not is_merged(PATH): continue
  TU_RANGE[PATH[9:-2]] = (START, END)
  for A in TADDRS[bisect.bisect_left(TADDRS, START):bisect.bisect_left(TADDRS, END)]:
    INTU[TEXT[A]] = PATH[9:-2]

def group_unit(START, FNS):
  # the merged unit a group extends keeps its name, a new one waits for a name of its own
  OLD = next((INTU[F] for F in FNS if F in INTU), None)
  return 'game/%s.c' % OLD if OLD else '%s/tu_%08X.c' % (folder_at(START)[4:], START)

def source(F):
  if F in INTU: return 'src/game/%s.c' % INTU[F]
  return 'src/game/%s.c' % UNIT_FILES[F] if F in UNITS else 'build/drafts/%s.c' % F

def matched(F):
  return F in UNITS or F in POOL or F in INTU

EXTC = 'extern "C" {\n'

def unwrap(C):
  # a piece from inside an extern "C" block: (inner text, True)
  return (C[len(EXTC):-2], True) if C.startswith(EXTC) and C.endswith('\n}') else (C, False)

def code_mask(TEXT):
  return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
                lambda M: re.sub(r'[^\n]', ' ', M.group(0)), TEXT, flags=re.S)

def chunks(TEXT):
  # split a file into top-level pieces: preprocessor lines, declarations, definitions.
  # pieces inside an extern "C" { } block are split too, each wrapped in its own block
  OUT = []; CUR = []; DEPTH = 0; INEXT = False; CONT = False
  CLEAN = code_mask(TEXT)
  for L, CODE in zip(TEXT.splitlines(), CLEAN.splitlines()):
    # continuation lines of a multi-line #define belong to the directive (their braces don't count)
    if CONT:
      OUT[-1] += '\n' + L; CONT = L.rstrip().endswith('\\'); continue
    if DEPTH == 0 and not CUR and re.match(r'^extern "C"\s*\{\s*$', L) and not INEXT:
      INEXT = True; continue
    if DEPTH == 0 and not CUR and INEXT and L.strip() == '}':
      INEXT = False; continue
    # (a one-line /* */ comment too: glued to the next piece, it hid a typedef's name)
    if DEPTH == 0 and not CUR and (L.startswith('#') or not L.strip() or L.lstrip().startswith('//') or re.match(r'^\s*/\*.*\*/\s*$', L)):
      OUT.append(L); CONT = L.startswith('#') and L.rstrip().endswith('\\'); continue
    CUR.append(L)
    DEPTH += CODE.count('{') - CODE.count('}')
    if DEPTH == 0 and CODE.rstrip().endswith((';', '}')) and not re.match(r'^\s*(typedef|struct|union|enum|class)\b[^;]*\}\s*$', '\n'.join(CUR).replace('\n', ' ')):
      OUT.append((EXTC if INEXT else '') + '\n'.join(CUR) + ('\n}' if INEXT else '')); CUR = []
  if CUR: OUT.append((EXTC if INEXT else '') + '\n'.join(CUR) + ('\n}' if INEXT else ''))
  return OUT

def declaration_view(C):
  # attributes remain in emitted source, but are not declarator parentheses.
  C = unwrap(C)[0]
  CLEAN = code_mask(C); PARTS = []; LAST = 0
  for MATCH in re.finditer(r'\b(?:__declspec|__attribute__)\s*\(', CLEAN):
    if MATCH.start() < LAST: continue
    END = MATCH.end(); DEPTH = 1
    while END < len(CLEAN) and DEPTH:
      DEPTH += {'(': 1, ')': -1}.get(CLEAN[END], 0); END += 1
    if DEPTH: continue
    PARTS += [C[LAST:MATCH.start()], re.sub(r'[^\n]', ' ', C[MATCH.start():END])]
    LAST = END
  return (''.join(PARTS) + C[LAST:]).lstrip()

def initialized_name(C):
  MATCH = re.match(r'^[^(=;{]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)*=', declaration_view(C))
  return MATCH.group(1) if MATCH else None

def array_initializer(C):
  return re.match(r'^[^(=;{]*(?:\[[^\]\n]*\]\s*)?=\s*\{', code_mask(declaration_view(C)))

def chunk_names(C):
  # (kind, names): 'local' names (types, static helpers) can be renamed per file; 'decl' are externs
  # and prototypes; 'def' is a non-static function definition
  C = declaration_view(C)
  H = C.split('{')[0]
  if C.startswith('#') or not C.strip() or C.lstrip().startswith('//'): return 'other', []
  if C.startswith('typedef'):
    # function pointer 'typedef T (*N)(...)', or member function pointer 'typedef T (C::*N)(...)'
    M = re.search(r'\(\s*(?:\w+\s*::\s*)?\*\s*(\w+)\s*\)', C) if re.search(r'\((?:\w+::)?\*', C.replace(' ', '')) and '{' not in C else None
    NAMES = [M.group(1)] if M else re.findall(r'(\w+)\s*(?:\[[^\]]*\])?\s*;\s*$', C)
    NAMES += re.findall(r'^typedef\s+(?:struct|union|enum)\s+(\w+)\s*\{', C)
    return 'local', NAMES
  M = re.match(r'^(?:struct|union|enum|class)\s+(\w+)\s*[{:]', C)
  if M: return 'local', [M.group(1)]
  if C.startswith(('static', 'inline')):
    M = re.search(r'(\w+)\s*(?:\(|\[|=|;)', H)
    return 'local', [M.group(1)] if M else []
  if C.startswith('extern "C"') and '{' in C: return 'other', []
  # a data definition with an initialiser ('T *N[6] = {(void *)1, f};'): named by N, so an identical
  # copy in a later file is dropped like a repeated declaration
  NAME = initialized_name(C)
  if NAME: return 'decl', [NAME]
  # a function returning a pointer to an array, 'u8 (*N(char *))[4];': the name is the one after '(*' (r342 m4)
  M = re.match(r'^[^(=;{]*\(\s*\*+\s*(\w+)\s*\(', H)
  if not M: M = re.search(r'(\w+)\s*(?:\(|(?:\[[^\]]*\]\s*)+;|;)', H)
  if not M: return 'other', []
  return ('def' if C.rstrip().endswith('}') else 'decl'), [M.group(1)]

def called_before_definition(TEXT, C, N):
  # a c file's own prototype is dropped, but an inline helper above the definition that calls the function would
  # then get an implicit int declaration and clash with the definition
  # (the definition starts at column 0, an indented `if (... N(...)) {` line isn't it)
  M = re.search(r'(?m)^(?=\S)[^\n;]*\b%s\s*\([^;{]*\)\s*\{' % N, TEXT)
  # only a cplusplus pragma ahead of the definition makes it c++, and in a tu file an earlier merge made only
  # the definition's own file block counts (IllustRoomClipTitles is c, illust_room's IllustRoomClose block is c++;
  # tu_801D6D6C's pragma comes after FileIsFinishedGame)
  K = TEXT.rfind('/* tu file ', 0, M.start()) if M else -1
  if not M or 'cplusplus on' in TEXT[max(K, 0):M.start()]: return False
  HEAD = TEXT[:M.start()].replace(C, '', 1)
  # any use counts, also the function's address passed as an argument (Gfx2DStateSetCall(IllustRoomClipTitles, ...))
  return re.search(r'(?<![\w.>])%s\b' % N, code_mask(HEAD)) is not None

def used_in_class(TEXT, NAME):
  # a use inside a class body (an inline member): block-scope declarations can't reach it (r342 m3)
  CODE = code_mask(TEXT); STACK = []; START = 0
  for M in re.finditer(r'[{};]|\b%s\b' % re.escape(NAME), CODE):
    T = M.group()
    if T == '{':
      HEAD = CODE[START:M.start()]
      STACK.append(re.search(r'\b(?:struct|class)\b', HEAD) is not None and ')' not in HEAD); START = M.end()
    elif T == '}':
      if STACK: STACK.pop()
      START = M.end()
    elif T == ';': START = M.end()
    elif any(STACK): return True
  return False

def data_initializer_uses(TEXT, NAME):
  for CHUNK in chunks(TEXT):
    CODE = code_mask(declaration_view(CHUNK))
    MATCH = re.match(r'^[^(=;{]*(?:\[[^\]\n]*\]\s*)?=\s*\{', CODE)
    if MATCH and re.search(r'\b%s\b' % re.escape(NAME), CODE[MATCH.end():]): return True
  return False

def extern_of_definition(D, C):
  # D defines a plain data object (no initialiser) and C is the same text behind 'extern'
  D = unwrap(D)[0].strip(); C = unwrap(C)[0].strip()
  if D.startswith('static '): D = D[len('static '):]
  return not D.startswith('extern') and '=' not in D and C == 'extern ' + D

def cast_type(C, N):
  # 'extern T N[4];' -> 'T (*)[4]', so a use can be rewritten as (*(T (*)[4])&N)
  # a one-line c++ declaration 'extern "C" T N;' loses the linkage too
  T = re.sub(r'^\s*(?:extern\s+(?:"C"\s+)?|static\s+)', '', declaration_view(C).strip().rstrip(';'))
  # a definition's initialiser isn't part of its type
  T = re.split(r'\s*=\s*[{(\w"&-]', T, maxsplit=1)[0] if re.search(r'\]\s*=|\w\s*=\s', T) else T
  return re.sub(r'\b%s\b' % N, '(*)', T, count=1)

REALFN = set(TEXT.values())

CTX_PROTO = {}
if os.path.exists('build/m2c_context.h'):
  for L in open('build/m2c_context.h'):
    M = re.match(r'^[^#/(]*\b(fn_[0-9A-F]{8})\s*\([^;]*\);', L)
    if M: CTX_PROTO.setdefault(M.group(1), L.strip())

INTSIZE = {'s8': 1, 'u8': 1, 'char': 1, 's16': 2, 'u16': 2, 'short': 2, 's32': 4, 'u32': 4, 'int': 4, 'long': 4}
def int_scalar(CT):
  # 's8 (*)' (a cast type for a plain global) -> 's8'; anything else -> None
  M = re.match(r'^\s*(?:const\s+|volatile\s+)*(?:unsigned\s+|signed\s+)?(\w+)\s*\(\*\)\s*$', CT)
  return M.group(1) if M and M.group(1) in INTSIZE else None

def ptr_scalar(CT):
  # 'Obj *(*)' (a cast type for a plain object-pointer global) -> 'Obj *'; anything else -> None
  M = re.match(r'^\s*((?:const\s+|volatile\s+)*(?:struct\s+)?\w+\s*\*+)\s*\(\*\)\s*$', CT)
  return M.group(1) if M else None

def param_types(PL):
  # 'void *pv, s32 n' -> ['void *', 's32']: parameter names dropped, spacing normalised
  OUT = []
  for X in [X.strip() for X in PL.split(',')] if PL.strip() else []:
    if re.search(r'[\w\*]\s*\b[A-Za-z_]\w*$', X) and not re.fullmatch(r'(?:unsigned|signed|const|volatile|\s)*\w+', X):
      X = re.sub(r'\s*\b[A-Za-z_]\w*$', '', X)
    # a later file's types aren't renamed yet ('List' there is 'List__3' here)
    OUT.append(' '.join(re.sub(r'__\d+\b', '', X).replace('*', ' * ').split()))
  return OUT or ['void']

def type_body(TX, T):
  # the text of a file's own struct/class/typedef definition of T, or None
  M = re.search(r'(?ms)^(?:typedef\s+)?(?:struct|class|union)\s+%s\b[^;{]*\{.*?^\}[^\n]*\n' % T, TX)
  return M.group(0) if M else None

def same_params(C, N, TEXTS, DECLTEXT=None):
  # does declaration C give N the parameter types of its definition in one of the texts
  M = re.search(r'\b%s\s*\(([^)]*)\)\s*;' % N, C)
  if not M: return False
  for TX in TEXTS:
    D = re.search(r'(?m)^([^\n;]*)\b%s\s*\(([^)]*)\)\s*\{' % N, TX)
    if D:
      # a prototype whose return type differs from the definition's clashes with it (a draft m2c
      # definition returning s32 while the callers take a pointer)
      RT = lambda S: re.sub(r'\s+', '', re.sub(r'\b(?:extern|static|inline)\b|"C"', '', S))
      MR = re.search(r'([^;{}]*)\b%s\s*\(' % N, C)
      if MR and RT(MR.group(1)) != RT(D.group(1)): return False
      if param_types(D.group(2)) != param_types(M.group(1)): return False
      # same spelling is not the same type when each file defines its own class of that name
      if DECLTEXT is not None and TX is not DECLTEXT:
        for T in set(re.findall(r'\b([A-Za-z_]\w*)\s*[*&]', M.group(1))):
          T = re.sub(r'__\d+$', '', T)
          A, B = type_body(DECLTEXT, T), type_body(TX, T)
          if A is not None and B is not None and A != B: return False
      return True
  return False

def same_float_decl(LEFT, RIGHT):
  LEFT = unwrap(LEFT)[0].strip()
  RIGHT = unwrap(RIGHT)[0].strip()
  return LEFT == RIGHT and re.fullmatch(r'extern\s+(?:const\s+)?(?:f32|f64|float|double)\s+lbl_[0-9A-F]{8}\s*;', LEFT) is not None

def rename_word(TEXT, OLD, NEW):
  # a whole-word rename that leaves string literals and comments alone ("basic_string::assign pos out of range") (r342 m2)
  return re.sub(r'(//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')|\b%s\b' % re.escape(OLD), lambda M: M.group(1) if M.group(1) is not None else NEW, TEXT, flags=re.S)

def tu_blocks(X, DEFINED):
  # splits a tu file an earlier merge made into its '/* tu file NAMES */ #pragma push ... #pragma pop' blocks
  # (a block can hold a nested merge, split again). returns (head text, [(head text, names, body)])
  LINES = X.split('\n'); D = 0; HEAD = []; BLOCKS = []; PENDING = []; CUR = None
  for I, L in enumerate(LINES):
    M = re.match(r'/\* tu file (.*?) \*/$', L)
    if M and D == 0:
      NEXT = next((N for N in LINES[I + 1:] if N.strip()), '')
      if NEXT != '#pragma push': PENDING += M.group(1).split(); continue
      CUR = []; BLOCKS.append((PENDING + M.group(1).split(), CUR)); PENDING = []; continue
    (CUR if CUR is not None else HEAD).append(L)
    if L.startswith('#pragma push'): D += 1
    elif L.startswith('#pragma pop'): D = max(0, D - 1)
  OUT = []
  for NAMES, BODY in BLOCKS:
    while BODY and not BODY[-1].strip(): BODY.pop()
    assert BODY[0] == '#pragma push' and BODY[-1] == '#pragma pop', NAMES
    INNER = '\n'.join(BODY[1:-1])
    SUBHEAD, SUB = tu_blocks(INNER, DEFINED)
    if SUB:
      for K, (H, N, B) in enumerate(SUB): OUT.append((SUBHEAD + '\n' + H if K == 0 else H, N, B))
    else:
      # types and prototypes go to a head of their own: an earlier block of the original order may have been the
      # only one to declare them, and the blocks now run the other way
      DECLS = []; REST = []
      for C in chunks(INNER):
        KIND, CN = chunk_names(C)
        if (KIND == 'local' and (re.match(r'(?:typedef|struct|union|enum)\b', C.lstrip()) or (C.rstrip().endswith('}') and re.match(r'static\s+inline\b', C.lstrip())))) \
            or (KIND == 'decl' and CN and (CN[0] not in DEFINED or SYM[CN[0]][1] < min(SYM[F][1] for F in NAMES)) and not initialized_name(C) and not C.startswith('extern "C"')): DECLS.append(C)
        else: REST.append(C)
      OUT.append(('\n'.join(DECLS), NAMES, '\n'.join(REST)))
  return '\n'.join(HEAD), OUT

def concat(FNS):
  # one include of the prelude, then a prototype for every function the group defines, then each
  # file in its own pragma push/pop. per-file types and static helpers that clash with an earlier
  # file are dropped when identical and renamed otherwise. a later extern or prototype that differs
  # from the first one is dropped and that file's uses become casts (the byte checks catch any change)
  OUT = ['#include "m2c/m2c_prelude.h"']; LOCAL = {}; DECL = {}
  DEFINED = set(FNS); TEXTS = []; BLOCK = {}; WEAKCOPY = set(); EARLIER = set(); FORWARD = []
  # names an earlier file declared at file scope without parameters (see below)
  OPENDECL = set()
  # one block per source file: a tu unit being extended holds several of the functions
  FILES = []
  for F in FNS:
    if FILES and source(F) == FILES[-1][0]: FILES[-1][1].append(F)
    else: FILES.append((source(F), [F]))
  for P, _ in FILES:
    # m2c's trailing '/* extern */' comments glue onto the next chunk, which hides its prototype
    TEXTS.append(re.sub(r'[ \t]*/\* extern \*/', '', '\n'.join(L for L in port_in(open(P).read()).splitlines() if not L.startswith('#include "m2c/m2c_prelude.h"'))))
  # a '// tu hoist begin' ... '// tu hoist end' region becomes a file of its own, merged first: a c++
  # method the original defined in its class body is pooled where the class is parsed and emitted
  # after the last function (the rest of its file, with a pad as the first reference, stays in place)
  TOP = []
  for K in [K for K, X in enumerate(TEXTS) if '// tu hoist begin' in X]:
    M = re.search(r'(?ms)^// tu hoist begin\n(.*?)^// tu hoist end\n', TEXTS[K])
    HF = [F for F in FILES[K][1] if re.search(r'\b%s\s*\(' % F, M.group(1))]
    TEXTS[K] = TEXTS[K][:M.start()] + TEXTS[K][M.end():]
    TOP.append((M.group(1), (FILES[K][0], HF)))
    FILES[K] = (FILES[K][0], [F for F in FILES[K][1] if F not in HF])
  # '// tu hoist fns: a b c' lists functions of other files that the region defines (c++ methods
  # compiled under their mangled names): those files drop out, or lose just that function
  LISTED = {N for X, _ in TOP for L in re.findall(r'(?m)^// tu hoist fns:(.*)$', X) for N in L.split()}
  LISTED = {N for N in LISTED if N in DEFINED}
  HOISTED.clear(); HOISTED.update(LISTED)
  KEPT = [(T, (P, [F for F in FL if F not in LISTED])) for T, (P, FL) in zip(TEXTS, FILES) if not (FL and all(F in LISTED for F in FL))]
  TEXTS = [T for T, _ in KEPT]; FILES = [F for _, F in KEPT]
  TOP = [(T, (P, FL + [F for F in sorted(LISTED) if F not in FL] if I == 0 else FL)) for I, (T, (P, FL)) in enumerate(TOP)]
  TEXTS = [T for T, _ in TOP] + TEXTS; FILES = [F for _, F in TOP] + FILES
  # '// tu reverse' in a source: the original was written callee first and built with defer_codegen, which
  # emits functions in reverse source order while later functions still inline earlier ones (8005EB40). the
  # per-function blocks of the group (and of the tu files an earlier merge made) go in descending address
  # order, behind the hoisted and head parts. add '// tu pragma defer_codegen on' for the compiler side
  REVERSE = any(re.search(r'(?m)^// tu reverse\s*$', X) for X in TEXTS)
  if REVERSE:
    NTOP = len(TOP); HEADS = []; BLOCKS = []
    for X, (P, FL) in zip(TEXTS[NTOP:], FILES[NTOP:]):
      HEAD, PIECES = tu_blocks(X, DEFINED)
      if not PIECES: BLOCKS.append((X, (P, FL))); continue
      if HEAD.strip(): HEADS.append((HEAD, (P, [])))
      for H, NAMES, BODY in PIECES:
        if H.strip(): HEADS.append((H, (P, [])))
        BLOCKS.append((BODY, (P, NAMES)))
    BLOCKS.sort(key=lambda B: -min(SYM[F][1] for F in B[1][1]))
    # a function called before its definition (the callee is at a lower address) is declared in the caller's block
    for K in range(len(BLOCKS)):
      T, (P, FL) = BLOCKS[K]; ADD = []
      for F in sorted(DEFINED):
        J = next((J for J, (T2, (P2, FL2)) in enumerate(BLOCKS) if F in FL2), None)
        if F in FL or J is None or J <= K or not re.search(r'(?<![\w])%s\b' % F, code_mask(T)): continue
        M = re.search(r'(?m)^(?![ \t#/])[^\n;]*\b%s\s*\(([^;{]*)\)\s*\{' % F, BLOCKS[J][0])
        if M: ADD.append(M.group(0)[:-1].rstrip() + ';')
      if ADD: BLOCKS[K] = ('\n'.join(ADD) + '\n' + T, (P, FL))
    TEXTS = TEXTS[:NTOP] + [T for T, _ in HEADS + BLOCKS]; FILES = FILES[:NTOP] + [F for _, F in HEADS + BLOCKS]
  # '// tu pragma <text>' in a source puts '#pragma <text>' at the top of the merged unit, for a
  # setting the whole original TU was built with (801B5884: pool_data off, the data tables are read
  # with separate lis/addi instead of one section base)
  for X in TEXTS:
    for PR in re.findall(r'(?m)^// tu pragma (.+?)\s*$', X):
      if '#pragma ' + PR not in OUT: OUT.append('#pragma ' + PR)
  # a '// tu late begin' ... '// tu late end' region goes after the last file: an object defined there
  # is only an extern declaration to the functions above it (so the compiler doesn't know its size),
  # and it is emitted after them. the original's rodata tables behave like this (FootprintsTick)
  LATE = []
  for K, X in enumerate(TEXTS):
    M = re.search(r'(?ms)^// tu late begin\n(.*?)^// tu late end(?:\n|\Z)', X)
    if M: LATE.append(M.group(1)); TEXTS[K] = X[:M.start()] + X[M.end():]
  # a float constant in a read-only pool declared without const in one file and with it in another:
  # const everywhere, or the first (non-const) declaration makes mwcc keep its loads behind every
  # store. integers stay as they are (a const s32 changed an int-to-float conversion in HelpOpenNote)
  # only where the files disagree: when every file reads it non-const, the loads stay behind each
  # call like the original's (TerrainInfoDraw reloads its zero inside a loop)
  CONSTN = set(re.findall(r'(?m)^extern\s+const\s+(?:f32|f64|float|double)\s+(lbl_[0-9A-F]{8})\s*;', '\n'.join(TEXTS)))
  def RO_CONST(M):
    return M.group(1) + 'const ' + M.group(2) + M.group(3) + ';' if M.group(3) in CONSTN and SYM.get(M.group(3), ('',))[0] in ('.sdata2', '.rodata') else M.group(0)
  if len(FILES) > 1 and not NONCONST[0]:
    TEXTS = [re.sub(r'(?m)^(extern\s+)(?!const\b)((?:f32|f64|float|double)\s+)(lbl_[0-9A-F]{8})\s*;', RO_CONST, X) for X in TEXTS]
  elif len(FILES) > 1:
    # the retry: names the files disagree on lose their const everywhere instead
    NC = set(re.findall(r'(?m)^extern\s+(?!const\b)(?:f32|f64|float|double)\s+(lbl_[0-9A-F]{8})\s*;', '\n'.join(TEXTS))) & CONSTN
    TEXTS = [re.sub(r'(?m)^(extern\s+)const\s+((?:f32|f64|float|double)\s+)(lbl_[0-9A-F]{8})\s*;', lambda M: M.group(1) + M.group(2) + M.group(3) + ';' if M.group(3) in NC else M.group(0), X) for X in TEXTS]
  # functions a file calls without declaring them (m2c drafts rely on c's implicit int): a later
  # file's prototype would clash with that, so a declaration with the context header's return type
  # goes first
  IMPL = []
  for TEXT in TEXTS:
    for N in dict.fromkeys(re.findall(r'\b(fn_[0-9A-F]{8})\s*\(', TEXT)):
      if N not in IMPL and N not in DEFINED and N in CTX_PROTO and not re.search(r'(?m)^\S[^\n;]*\b%s\s*\([^;{]*\)(?:\s*\[[^\]\n]*\])*\s*;' % N, '\n'.join(TEXTS) if REVERSE else TEXT):
        IMPL.append(N)
  for N in IMPL:
    # unprototyped, since drafts also call these with other argument counts
    D = re.sub(r'\(.*\);$', '();', CTX_PROTO[N])
    OUT.append(D); DECL[N] = D
  for K, TEXT in enumerate(TEXTS):
    # renaming one type changes the text of types that use it, so repeat until nothing changes
    # one rename per pass: a type holding a renamed one (List holding Node) is compared once its
    # members have their new names. a copy equal to an earlier file's renamed variant takes that name
    while True:
      BEFORE = TEXT
      for C in chunks(TEXT):
        KIND, NAMES = chunk_names(C)
        for N in NAMES:
          if KIND == 'local' and N in LOCAL and LOCAL[N] != C and N not in DEFINED and not re.search(r'__\d+$', N):
            J = next((J for J in range(K) if LOCAL.get('%s__%d' % (N, J)) == rename_word(C, N, '%s__%d' % (N, J))), K)
            # a tu file an earlier merge made can already hold that name for another type (Ctl__6 in
            # tu_80023FAC, Obj__13 in item_list): take a suffix no file spells
            ALL = '\n'.join(TEXTS + [TEXT])
            while J == K and ('%s__%d' % (N, J) in LOCAL or re.search(r'\b%s__%d\b' % (N, J), ALL)): J += 1000
            TEXT = rename_word(TEXT, N, '%s__%d' % (N, J))
            break
        if TEXT != BEFORE: break
      if TEXT == BEFORE: break
    # a copy of another real function's definition (try_func only compares the target, so drafts keep
    # them, and mwcc inlines some of their calls): the real one is defined in its own file or unit, so
    # the copy becomes weak and the remaining calls resolve to the real one
    for C in chunks(TEXT):
      KIND, NAMES = chunk_names(C)
      if KIND == 'def' and NAMES and NAMES[0] in REALFN and NAMES[0] not in FILES[K][1] and '__declspec(weak)' not in C:
        IN, W = unwrap(C)
        # one weak copy per tu: a later file's copy is only a prototype
        NEWC = IN[:IN.index('{')].rstrip() + ';' if NAMES[0] in WEAKCOPY else '__declspec(weak) ' + IN
        WEAKCOPY.add(NAMES[0])
        TEXT = TEXT.replace(C, (EXTC + NEWC + '\n}') if W else NEWC, 1)
    OWN = {chunk_names(C)[1][0] for C in chunks(TEXT) if chunk_names(C)[0] == 'def'}
    # (an 'extern "C" T f(...) {' definition in a c++ file isn't a 'def' chunk)
    EARLIER_K = {N for N in FILES[K][1] if re.search(r'(?m)^[^\n;]*\b%s\s*\([^;{]*\)\s*\{' % N, TEXT)}
    # (and its own calls, recursion included, are not cast through an earlier file's prototype) (r342 m4)
    OWN |= EARLIER_K
    KEEP = []; CASTS = {}; LATER = {}
    for C in chunks(TEXT):
      KIND, NAMES = chunk_names(C)
      if KIND == 'local' and NAMES and all(LOCAL.get(N) == C for N in NAMES): continue
      # a data definition with an initialiser after an earlier file's extern: the definition stays
      # (dropping it left the object to define_gap_data, which sized and placed it from the dol)
      if KIND == 'decl' and NAMES and NAMES[0] in DECL and initialized_name(C) == NAMES[0] \
          and initialized_name(DECL[NAMES[0]]) != NAMES[0]:
        DECL[NAMES[0]] = C; KEEP.append(C); continue
      if KIND == 'decl' and NAMES and NAMES[0] in OWN and not unwrap(C)[1] and not C.startswith('extern "C"') \
          and called_before_definition(TEXT, C, NAMES[0]):
        # an inline helper above the definition calls the function: keep its prototype so the call isn't implicit
        KEEP.append(C); continue
      # a c++ file's extern "C" declaration with the definition's own parameter types, after a plain c file's
      # block-scope one: kept at file scope. the block-scope fallback below would declare a mangled c++ function
      if KIND == 'decl' and NAMES and NAMES[0] in DECL and NAMES[0] in BLOCK and NAMES[0] in DEFINED and NAMES[0] not in OWN \
          and 'cplusplus on' in TEXT and unwrap(C)[1] and same_params(C, NAMES[0], TEXTS, TEXTS[K]):
        KEEP.append(C); continue
      if KIND == 'decl' and NAMES and NAMES[0] in DECL:
        # the same declaration inside an extern "C" block isn't a different type (AttackTargetChanged)
        # (an extern of a data definition above it, spelled the same, isn't a different type)
        if unwrap(DECL[NAMES[0]])[0].strip() != unwrap(C)[0].strip() and NAMES[0] not in OWN and not same_float_decl(DECL[NAMES[0]], C) \
            and not extern_of_definition(DECL[NAMES[0]], C): CASTS[NAMES[0]] = cast_type(C, NAMES[0])
        # a group function an earlier file defines: this file was matched without seeing its body,
        # and a direct call could now be inlined (-inline auto). a call through a cast isn't
        elif NAMES[0] in EARLIER and NAMES[0] not in OWN and '(' in C: CASTS[NAMES[0]] = cast_type(C, NAMES[0])
        # an identical prototype dropped after that: c++ would see the call against 'f()'
        elif NAMES[0] in OPENDECL and NAMES[0] not in OWN and 'cplusplus on' in TEXT and '(' in C: CASTS[NAMES[0]] = cast_type(C, NAMES[0])
        if NAMES[0] in BLOCK and NAMES[0] not in OWN:
          # declared block-scope in an earlier file, so this file needs its own
          # (spelled with this file's own types: another file's class may not be nameable here)
          IN2 = unwrap(C)[0]
          LATER[NAMES[0]] = re.sub(r'^\s*extern\s+"C"\s+', '', IN2[:IN2.index(NAMES[0])]) + NAMES[0] + '();' if '(' in IN2 else BLOCK[NAMES[0]]
          CASTS[NAMES[0]] = cast_type(C, NAMES[0])
        continue
      if KIND == 'decl' and NAMES and NAMES[0] in DEFINED and NAMES[0] not in OWN and ('(' in C or data_initializer_uses(TEXT, NAMES[0])):
        # a group function defined in a later file, with the definition's own parameter types:
        # keep the declaration (in c++, 'f()' would be '(void)' and clash with the definition;
        # c files keep the old way, where two files' 'Obj *' can be different types)
        if 'cplusplus on' in TEXT and same_params(C, NAMES[0], TEXTS, TEXTS[K]):
          DECL[NAMES[0]] = C; KEEP.append(C); continue
        # an earlier file already defined it (an extern "C" definition has no DECL entry): a 'f();'
        # after it would overload in c++, so only the call goes through the cast
        if NAMES[0] in EARLIER:
          CASTS[NAMES[0]] = cast_type(C, NAMES[0]); continue
        # otherwise declare it without parameters so the definition doesn't clash, and call it
        # through this file's prototype
        DECL[NAMES[0]] = C; CASTS[NAMES[0]] = cast_type(C, NAMES[0])
        IN, W = unwrap(C)
        D = IN[:IN.index(NAMES[0])] + NAMES[0] + '();'
        # a one-line extern "C" declaration stays at file scope too: a linkage spec can't go in a block
        if not W and D.lstrip().startswith('extern "C"'):
          W = True; D = re.sub(r'^\s*extern\s+"C"\s+', '', D)
        # a c++ file's extern "C" declaration of a function a later plain c file defines with other
        # parameter types would clash at file scope (the c++ view is a prototype): block scope instead
        DEFTEXT = next((TX for TX in TEXTS if re.search(r'(?m)^[^\n;]*\b%s\s*\([^)]*\)\s*\{' % NAMES[0], TX)), None)
        if W and 'cplusplus on' in TEXT and DEFTEXT is not None: W = False
        if W: KEEP.append(EXTC + D + '\n}'); OPENDECL.add(NAMES[0])
        # a file-scope 'f();' clashes with a later extern "C" definition in a c++ file (illegal
        # overloading), so a plain c declaration goes inside each function body that uses it
        # data initialisers need the actual prototype, including narrow parameter types.
        # wait until local types have their final names before moving it to file scope.
        # (also a use inside a class body, and initialisers naming a function a c++ file defines, r342 m3)
        # (and a call in a c++ file: a block-scope extern there is a mangled c++ declaration, StrTreeInit__Fv, r344 m3)
        elif used_in_class(TEXT, NAMES[0]) or data_initializer_uses(TEXT, NAMES[0]) or 'cplusplus on' in TEXT:
          TOKEN = '/* 88776655%d */' % len(FORWARD)
          assert TOKEN not in TEXT
          FORWARD.append((TOKEN, NAMES[0])); KEEP.append(TOKEN)
        else: LATER[NAMES[0]] = BLOCK[NAMES[0]] = D
        continue
      # an own prototype goes, unless it's what gives the definition c linkage in a c++ file, or a data
      # initialiser above the definition names the function (weather_2d's process table)
      if KIND == 'decl' and NAMES and NAMES[0] in OWN and not unwrap(C)[1] and not C.startswith('extern "C"') \
          and not data_initializer_uses(TEXT, NAMES[0]) and not called_before_definition(TEXT, C, NAMES[0]): continue
      for N in NAMES:
        if KIND == 'local':
          LOCAL.setdefault(N, C)
          # a static data object: a later extern of it with another type becomes a cast
          if re.match(r'static\s+[^(=]*;', declaration_view(C).split('=')[0].rstrip() + ';') and '(' not in declaration_view(C).split('=')[0]:
            DECL.setdefault(N, C)
        elif KIND in ('decl', 'def'): DECL.setdefault(N, C)
      KEEP.append(C)
    BODY = '\n'.join(KEEP); EARLIER |= EARLIER_K
    INITIALIZERS = []
    for CHUNK in chunks(BODY):
      if not array_initializer(CHUNK): continue
      TOKEN = '/* 99887766%d */' % len(INITIALIZERS)
      assert TOKEN not in BODY
      INITIALIZERS.append((TOKEN, CHUNK)); BODY = BODY.replace(CHUNK, TOKEN, 1)
    for N, T in CASTS.items():
      VT = int_scalar(T), int_scalar(cast_type(DECL[N], N)) if N in DECL else None
      # object-pointer globals: the same, a value cast reads the same word
      PT = (ptr_scalar(T), ptr_scalar(cast_type(DECL[N], N))) if N in DECL else (None, None)
      if PT[0] and PT[1]: VT = PT
      if VT[0] and VT[1] and (PT[0] or INTSIZE[VT[0]] == INTSIZE[VT[1]]):
        # same-size integer globals: a value cast reads the same bytes, and unlike a cast through a
        # pointer it doesn't stop mwcc from reusing a load
        def VAL(M, N=N, TY=VT[0], PTR=bool(PT[0]), CAST=T):
          if M.group(1) is not None: return M.group(0)
          if re.search(r'(?<!&)&(?!&)\s*(?:\(\s*)*$', M.string[:M.start()]) and not re.match(r'\s*(?:->|\[)', M.string[M.end():]):
            return '(*(%s)&%s)' % (CAST, N)
          if M.string[max(0, M.start() - 2):M.start()] in ('++', '--') or re.match(r'\s*(?:(?:[-+*/%|&^]|<<|>>)?=(?!=)|\+\+|--)', M.string[M.end():]):
            return ('(*(%s)&%s)' % (CAST, N)) if PTR else N
          return '((%s)%s)' % (TY, N)
        NONCODE = '//[^\\n]*|/\\*.*?\\*/|"(?:\\\\.|[^"\\\\])*"|\'(?:\\\\.|[^\'\\\\])*\''
        BODY = re.sub(r'(%s)|(?<![\w.>])%s\b' % (NONCODE, re.escape(N)), VAL, BODY, flags=re.S)
        continue
      # every use becomes a cast, except a 'f();' declaration line
      # (and not inside a data definition's initialiser, where a cast isn't an address constant)
      BODY = re.sub(r'(?m)^(?!(?:extern\s+)?[A-Za-z_][\w \*]*\b%s\(\);\s*$)(?![^\n(]*\[[^\]\n]*\]\s*=\s*\{)(.*)$' % N,
                    lambda M: re.sub(r'(?<![\w&])%s\b' % N, '(*(%s)&%s)' % (T, N), M.group(1)), BODY)
      # (an '&N' that is already the tail of a '(*(type)&N)' cast, written by an earlier merge, keeps its own type)
      BAKED = re.compile(r'\(\*\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)&$')
      BODY = re.sub(r'(?<=&)%s\b' % N, lambda M, T=T, N=N: M.group(0) if BAKED.search(M.string[max(0, M.start() - 400):M.start()]) else '(*(%s)&%s)' % (T, N), BODY)
    for TOKEN, CHUNK in INITIALIZERS: BODY = BODY.replace(TOKEN, CHUNK, 1)
    for N, D in LATER.items():
      PARTS = re.split(r'(?m)(^[^\s#/}][^;{}\n]*\)\s*\{\n)', BODY)
      for I in range(1, len(PARTS) - 1, 2):
        FN = PARTS[I + 1].split('\n}', 1)[0]
        if re.search(r'\b%s\b' % N, FN): PARTS[I] += '  extern ' + D + '\n'
      BODY = ''.join(PARTS)
    OUT += [''] + ['/* tu file %s */' % X for X in FILES[K][1]] + ['#pragma push', BODY, '#pragma pop']
  OUT += LATE
  SRC = '\n'.join(OUT) + '\n'
  HEAD = []
  for TOKEN, NAME in FORWARD:
    MOVED = hoist(SRC, NAME, DEFINITION=True)
    if isinstance(MOVED, str): raise ValueError(MOVED)
    SRC, DECLARATIONS = MOVED
    HEAD += DECLARATIONS
    SRC = SRC.replace(TOKEN, '', 1)
  return SRC.replace('#include "m2c/m2c_prelude.h"\n', '#include "m2c/m2c_prelude.h"\n' + '\n'.join(HEAD) + '\n', 1) if HEAD else SRC

def inline_literals(SRC, NAMES):
  # an extern float/double literal that now lives in this unit's pool is written as its value
  for N in NAMES:
    if not re.search(r'\b%s\b' % N, SRC): continue
    SEC, A, CMT = SYM[N]
    if 'data:float' in CMT: V = '%.9gf' % struct.unpack('>f', DOL.read(A, 4))[0]
    elif 'data:double' in CMT: V = '%.17g' % struct.unpack('>d', DOL.read(A, 8))[0]
    else: return None
    if re.search(r'(?<!&)&\s*%s\b' % N, SRC): return None
    if re.match(r'^-?[\d.]+(e[-+]?\d+)?f?$', V) is None: return None
    if '.' not in V and 'e' not in V: V = V.replace('f', '.0f') if V.endswith('f') else V + '.0'
    # one-line c++ form first: extern "C" { extern const f32 N; }
    SRC = re.sub(r'(?m)^[ \t]*extern "C" \{ *extern [^;\n{}]*\b%s\b[^;\n{}]*; *\}[ \t]*\n' % N, '', SRC)
    SRC = re.sub(r'(?m)^[ \t]*extern [^;\n]*\b%s\b[^;\n]*;\n' % N, '', SRC)
    SRC = re.sub(r'\b%s\b' % N, '(%s)' % V, SRC)
  return SRC

def early_names(NAMES):
  # the named entries at the bottom of the pool, below its first compiler-made one (a conversion
  # double the source doesn't name). a late definition would be emitted after that double
  EARLY = []
  for SEC in {SYM[N][0] for N in NAMES}:
    S = STARTS[SEC]; K = bisect.bisect_left(S, (min(SYM[N][1] for N in NAMES if SYM[N][0] == SEC), ''))
    while K < len(S) and S[K][1] in NAMES: EARLY.append(S[K][1]); K += 1
  return EARLY

def define_statics(SRC, NAMES):
  # the pool holds the same value twice, so the source used named constants: define each one
  # as a static const, in address order, instead of an extern
  DEFS = []; LATE = []
  for N in sorted(NAMES, key=lambda N: SYM[N][1]):
    SEC, A, CMT = SYM[N]
    # raw bits read through a cast: mwcc folds a const f32 with a known value into the code
    # (x * 1.0f disappears), and reloads a non-const one after every store
    if 'data:float' in CMT and STATICS[0] in (2, 6):
      # declared first and given its value after every function: no function sees the value, so
      # none can fold it, and it stays a real const object (no pointer-cast aliasing)
      DEFS.append('extern const f32 %s;' % N)
      LATE.append('__declspec(section "%s") const f32 %s = %.9gf;' % (SEC, N, struct.unpack('>f', DOL.read(A, 4))[0]))
    elif 'data:double' in CMT and STATICS[0] in (2, 6):
      DEFS.append('extern const f64 %s;' % N)
      LATE.append('__declspec(section "%s") const f64 %s = %.17g;' % (SEC, N, struct.unpack('>d', DOL.read(A, 8))[0]))
    elif 'data:float' in CMT:
      DEFS.append('static const u32 %s__raw = 0x%08X;' % (N, struct.unpack('>I', DOL.read(A, 4))[0]))
      DEFS.append('#define %s (*(const f32 *)&%s__raw)' % (N, N))
    elif 'data:double' in CMT:
      DEFS.append('static const u64 %s__raw = 0x%016XULL;' % (N, struct.unpack('>Q', DOL.read(A, 8))[0]))
      DEFS.append('#define %s (*(const f64 *)&%s__raw)' % (N, N))
    elif SYMSIZE.get(N) in (1, 2, 4):
      # any other 4-byte constant (a colour, a packed struct): its raw word, read through the declared type
      M = re.search(r'(?m)^(?:extern "C" \{\n)?(extern [^;\n]*\b%s\b[^;\n]*;)' % N, SRC)
      if not M: return None
      # modes 3/4: a global, which mwcc emits where it's defined; a static is emitted at its first use,
      # like a literal (a colour table the original defined at the top of the file comes first)
      CAST = cast_type(M.group(1), N)
      GLOBAL = STATICS[0] in (3, 4) or STATICS[0] == 5 and not (int_scalar(CAST) or ptr_scalar(CAST))
      # TU_MUTABLE=1: global objects are not const, so the compiler can't hoist their loads above calls
      # TU_MUTABLE=declared: only objects the source declares without const (a zero one would land in .sbss2)
      WORD = int.from_bytes(DOL.read(A, SYMSIZE[N]), 'big')
      MUTABLE = os.environ.get('TU_MUTABLE') == 'declared' and WORD != 0 and not re.search(r'\bconst\b', M.group(1).split(N)[0]) or os.environ.get('TU_MUTABLE') not in (None, '', 'declared')
      DEFS.append('%s%s%s %s__raw = 0x%0*X;' % ('__declspec(section "%s") ' % SEC if GLOBAL else 'static ', '' if GLOBAL and MUTABLE else 'const ', {1: 'u8', 2: 'u16', 4: 'u32'}[SYMSIZE[N]], N, SYMSIZE[N] * 2, WORD))
      DEFS.append('#define %s (*(%s)&%s__raw)' % (N, cast_type(M.group(1), N), N))
    else: return None
    SRC = re.sub(r'(?m)^(extern "C" \{\n)?extern [^;\n]*\b%s\b[^;\n]*;(\n\})?\n' % N, '', SRC)
  DEFS = [re.sub(r'= (-?\d+)f;', r'= \1.0f;', D) for D in DEFS]
  LATE = [re.sub(r'= (-?\d+)f;', r'= \1.0f;', D) for D in LATE]
  SRC = SRC.replace('#pragma force_active off\n', '#pragma force_active off\n' + '\n'.join(DEFS) + '\n', 1)
  return sort_defs(SRC + ('\n' + '\n'.join(LATE) + '\n' if LATE else ''))

def sort_defs(SRC):
  # each literal pass adds the names it found ahead of the last pass's (and late definitions after
  # them); mwcc lays the pool out in definition order, so both blocks go back to address order
  HEAD, SEP, REST = SRC.partition('#pragma force_active off\n')
  L = REST.split('\n'); K = 0; ENT = []
  while K < len(L):
    M = re.match(r'(?:(?:static |__declspec\(section "[^"]+"\) )const u(?:32|64) (\w+)__raw = |extern const f(?:32|64) (\w+);$)', L[K])
    N = M and (M.group(1) or M.group(2))
    if N not in SYM: break
    E = [L[K]]; K += 1
    if K < len(L) and L[K].startswith('#define %s ' % N): E.append(L[K]); K += 1
    ENT.append((SYM[N][1], E))
  ENT.sort(key=lambda X: X[0])
  L = [X for _, E in ENT for X in E] + L[K:]
  LATE = re.compile(r'__declspec\(section "[^"]+"\) const f(?:32|64) (\w+) = [^;]*;$')
  K = len(L)
  while K and (L[K - 1] == '' or LATE.match(L[K - 1])): K -= 1
  TAIL = sorted((X for X in L[K:] if X), key=lambda X: SYM[LATE.match(X).group(1)][1])
  if TAIL: L = L[:K] + [''] + TAIL + ['']
  return HEAD + SEP + '\n'.join(L)

def c_string(B):
  OUT = ''
  for C in B:
    OUT += chr(C) if 0x20 <= C < 0x7F and chr(C) not in '"\\?' else '\\%03o' % C
  return '"%s"' % OUT

def c_bytes(S):
  # the bytes of a C string literal body (octal and simple escapes)
  OUT = bytearray(); I = 0
  while I < len(S):
    if S[I] == '\\' and I + 1 < len(S):
      M = re.match(r'[0-7]{1,3}', S[I + 1:])
      if M: OUT.append(int(M.group(0), 8) & 0xFF); I += 1 + len(M.group(0)); continue
      OUT += {'n': b'\n', 't': b'\t', '0': b'\0'}.get(S[I + 1], S[I + 1].encode('latin1')); I += 2; continue
    OUT += S[I].encode('latin1'); I += 1
  return bytes(OUT)

def strings_for(SRC, N):
  # every use of N as 'N' or 'N + off' (through any casts) rewritten as the string at that address,
  # or None when a use isn't one of those or doesn't start a string
  A = SYM[N][1]
  DECL = re.search(r'(?m)^extern\s+((?:const\s+)?(?:char|s8|u8))\s+%s\s*\[[^\]]*\]\s*;' % re.escape(N), SRC)
  if not DECL: return None
  if auto_relocs(N): return None
  # a word table whose first byte is zero reads as "" (CombatWindowDraw's uv table): a pool holds only text
  SZ = sym_size(SYM[N][0], A, N)
  if SZ and any(C and C < 0x20 and C not in (9, 10, 13) for C in DOL.read(A, SZ)): return None
  # a table the source defines itself isn't a pool to read strings from
  if defined_in(SRC, N) or re.search(r'(?m)^[^\n;(]*\b%s\s*\[[^\]]*\]\s*;' % N, SRC) and not re.search(r'(?m)^extern[^\n;]*\b%s\b' % N, SRC): return None
  TYPES = {N: DECL.group(1)}
  def VIEW(M):
    TYPE = re.fullmatch(r'\s*((?:const\s+)?(?:char|s8|u8))\s*\(\s*\*\s*\)\s*\[[^\]]*\]\s*', M.group(1))
    NAME = '%s__string_view_%d' % (N, len(TYPES))
    while re.search(r'\b%s\b' % NAME, SRC) or NAME in TYPES: NAME += '_'
    TYPES[NAME] = TYPE.group(1) if TYPE else TYPES[M.group(2)]
    return NAME
  while True:
    NAMES = '|'.join(re.escape(NAME) for NAME in TYPES)
    S2 = re.sub(r'\(\*\(((?:[^()]|\([^()]*\))*)\)&(%s)\)' % NAMES, VIEW, SRC)
    if S2 == SRC: break
    SRC = S2
  SRC = re.sub(r'(?m)^(extern "C" \{\n)?extern [^;\n]*\b%s\b[^;\n]*;(\n\})?\n' % N, '', SRC)
  BAD = []
  def LIT(M):
    TYPE = TYPES[M.group(1)]
    OFF = int(M.group(2), 0) if M.group(2) else 0
    if OFF and DOL.read(A + OFF - 1, 1) != b'\0': BAD.append(OFF); return M.group(0)
    B = DOL.read(A + OFF, 0x200)
    if b'\0' not in B: BAD.append(OFF); return M.group(0)
    # text (ascii or shift-jis), not words of a table
    if any(C < 0x20 and C not in (9, 10, 13) for C in B[:B.index(b'\0')]): BAD.append(OFF); return M.group(0)
    STRING = c_string(B[:B.index(b'\0')])
    return '((%s *)%s)' % (TYPE, STRING) if TYPE.split()[-1] != 'char' else STRING
  SRC = re.sub(r'(?<![\w&])(%s)\b(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?' % NAMES, LIT, SRC)
  return None if BAD or re.search(r'\b(?:%s)\b' % NAMES, SRC) else SRC

LAST_SRC = [None]; DUMPS = [0]
def dump(G, R):
  # TU_DUMP=dir: print each attempt and keep the last source a failed one compiled
  # (<dir>/tu_<start>-<end>.<pad>.<mode>.c), for try_func.py
  if not os.environ.get('TU_DUMP'): return
  print('  try %08X-%08X pad=%d statics=%d: %s' % (G['start'], G['end'], PADTOP[0], STATICS[0], R if isinstance(R, str) else 'ok'))
  if not isinstance(R, str):
    os.makedirs(os.environ['TU_DUMP'], exist_ok=True)
    open(os.path.join(os.environ['TU_DUMP'], 'tu_%08X-%08X.ok.c' % (G['start'], G['end'])), 'w').write(R[0])
  if isinstance(R, str) and LAST_SRC[0]:
    os.makedirs(os.environ['TU_DUMP'], exist_ok=True)
    DUMPS[0] += 1
    open(os.path.join(os.environ['TU_DUMP'], 'tu_%08X-%08X.%d.%d.c' % (G['start'], G['end'], PADTOP[0], STATICS[0])), 'w').write(LAST_SRC[0])
    open(os.path.join(os.environ['TU_DUMP'], 'tu_%08X-%08X.n%02d.%d.%d.c' % (G['start'], G['end'], DUMPS[0], PADTOP[0], STATICS[0])), 'w').write(LAST_SRC[0])

def compile_obj(SRC, BASENAME='tu.c'):
  LAST_SRC[0] = SRC
  D = tempfile.mkdtemp(prefix='tu_')
  C = os.path.join(D, BASENAME); O = os.path.join(D, 'tu.o')
  open(C, 'w').write(SRC)
  P = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe'] + shlex.split(CFLAGS) + ['-c', C, '-o', O], capture_output=True, text=True)
  E = None if P.returncode else Elf(O)
  subprocess.run(['rm', '-rf', D])
  return E, P.stdout + P.stderr

def place(SEC, FNS, SIZE, ALIGN, OBJSYMS=(), PINS=(), SHARED=None):
  # range for one data section. candidates: an object symbol whose size equals a referenced symbol's
  # (a jump table or literal the group owns), then the group's lowest reference in the section
  REFD = [N for F in FNS for N in REFS[F] if SYM[N][0] == SEC]
  # a section of tables the sources define but no code reads (event script tables) is pinned by the defined names
  if not REFD and not PINS: return 'emits %s but references none' % SEC
  CANDS = list(dict.fromkeys(PINS)) + ([SPAN_START[SEC]] if SEC in SPAN_START else [])
  for OFF, SZ in OBJSYMS:
    CANDS += [SYM[N][1] - OFF for N in REFD if SYMSIZE.get(N) == SZ and SYM[N][1] >= OFF]
  if REFD: CANDS.append(min(SYM[N][1] for N in REFD))
  # a small-data literal only this group uses belongs to its tu: a start above it is wrong (a size
  # match on the magic int-to-float double while the named literals before it are still externs)
  if SEC in ('.sdata2', '.sdata'):
    OWN = [SYM[N][1] for N in REFD if USERS[N] <= set(FNS)]
    if OWN: CANDS = [C for C in CANDS if C <= min(OWN)] + [C for C in CANDS if C > min(OWN)]
  WHY = None
  for LO in dict.fromkeys(CANDS):
    R = place_at(SEC, FNS, SIZE, ALIGN, LO, SHARED)
    if os.environ.get('TU_PLACE'): print('    place %s size %#x at %#x: %s' % (SEC, SIZE, LO, R if isinstance(R, str) else 'ok'))
    if not isinstance(R, str): return R
    WHY = WHY or R
  return WHY

def own_after(RANGES, FNS):
  # small-data literals right after a range that only the group uses: still extern in the sources,
  # so nothing emits them yet and the range would never grow over them
  OUT = []
  for SEC in ('.sdata2', '.sdata'):
    if SEC not in RANGES: continue
    S = STARTS[SEC]
    for _, N in S[bisect.bisect_left(S, (RANGES[SEC][1][1], '')):]:
      if not USERS[N] or not USERS[N] <= set(FNS): break
      OUT.append(N)
  return OUT

def place_at(SEC, FNS, SIZE, ALIGN, LO, SHARED=None):
  HI = LO + SIZE
  # an object section starts on its own alignment; an unaligned start means the tu begins earlier
  if LO % ALIGN: return '%s start %#x not %d-aligned' % (SEC, LO, ALIGN)
  S = STARTS[SEC]
  # a start inside an object can't be a unit boundary (dtk rejects the split)
  K0 = bisect.bisect_left(S, (LO, ''))
  if K0 > 0 and S[K0 - 1][0] < LO < S[K0 - 1][0] + sym_size(SEC, S[K0 - 1][0], S[K0 - 1][1]):
    return '%s start %#x inside %s' % (SEC, LO, S[K0 - 1][1])
  K = bisect.bisect_left(S, (HI, ''))
  if K == len(S): return '%s range runs past the last symbol' % SEC
  if S[K][0] != HI and SEC in ('.sdata2', '.sdata') and K > 0 and S[K - 1][0] < HI:
    # the end falls inside a literal only the group uses: take the whole object, and the next pass
    # names it (a pool still being built from the first-use literals)
    N0 = S[K - 1][1]; END = S[K - 1][0] + sym_size(SEC, S[K - 1][0], N0)
    if S[K - 1][0] >= LO and USERS[N0] and USERS[N0] <= set(FNS) and END > HI and (K == len(S) or END <= S[K][0]):
      HI = END; K = bisect.bisect_left(S, (HI, ''))
      if K == len(S): return '%s range runs past the last symbol' % SEC
  if S[K][0] != HI:
    if S[K][0] - HI >= 8 or (SEC not in ('.bss', '.sbss', '.sbss2') and any(DOL.read(HI, S[K][0] - HI))):
      # a pool shared with functions outside the group (a string pool of a bigger file): report its users
      # so the caller can widen the group over them
      SPAN = [N for A, N in S[bisect.bisect_left(S, (LO, '')):K]]
      OUTSIDE = sorted({U for N in SPAN if N not in GAPDEF for U in USERS[N]} - set(FNS))
      if OUTSIDE: return '%s range also used by %s (ends inside a symbol at %#x)' % (SEC, OUTSIDE, HI)
      return '%s range ends inside a symbol at %#x' % (SEC, HI)
    HI = S[K][0]
  INSIDE = [N for A, N in S[bisect.bisect_left(S, (LO, '')):K]]
  if SEC in ('.bss', '.sbss'):
    OWN_UNITS = {'game/%s.c' % INTU.get(FUNCTION, UNIT_FILES.get(FUNCTION, FUNCTION)) for FUNCTION in FNS}
    for START, END, UNIT in SPLIT_RANGES[SEC]:
      if UNIT.startswith('game/') and UNIT not in OWN_UNITS and START < HI and LO < END:
        return '%s span %#x-%#x overlaps %s' % (SEC, LO, HI, UNIT)
  OUTSIDE = sorted({U for N in INSIDE if N not in GAPDEF for U in USERS[N]} - set(FNS))
  if OUTSIDE and not (SEC in ('.data', '.bss', '.sbss', '.rodata') and SHARED and SHARED(LO, HI, INSIDE)):
    return '%s range also used by %s' % (SEC, OUTSIDE)
  return (LO, HI, INSIDE)

def exports_shared_sbss(E, I, LO, HI, NAMES):
  SECTION = E.secs[I]
  if SECTION['name'] != '.sbss' or SECTION['type'] != 8 or E.rels[I]: return False
  SIZE = SECTION['size']
  if not NAMES or not 0 <= HI - LO - SIZE < max(SECTION['align'], 1): return False
  OBJECTS = [S for S in E.syms if S['shndx'] == I and S['type'] == 1 and S['size']]
  EXPORTS = {S['name']: S for S in OBJECTS if S['bind'] == 1}
  if not EXPORTS or not set(EXPORTS) <= set(NAMES): return False
  OWNED = [(J, F) for J in E.sec_index('.text') for F in E.funcs(J) if F['bind'] == 1 and F['name'] in SYM and SYM[F['name']][0] == '.text' and F['size'] == SYMSIZE.get(F['name'])]
  OWNED_NAMES = {F['name'] for J, F in OWNED}
  MATCHED_OBJECTS = set()
  for NAME in NAMES:
    if SYM[NAME][0] != '.sbss': return False
    OFFSET = SYM[NAME][1] - LO
    LENGTH = SYMSIZE.get(NAME, 0)
    if LENGTH <= 0: return False
    if NAME in EXPORTS:
      OBJECT = EXPORTS[NAME]
      if OBJECT['value'] != OFFSET or OBJECT['size'] != LENGTH: return False
    else:
      # a private compiler guard may serve only functions defined in this object.
      if LENGTH != 1 or not USERS[NAME] or not USERS[NAME] <= OWNED_NAMES: return False
      GUARDS = [S for S in OBJECTS if S['bind'] == 0 and S['name'].startswith('init$') and S['value'] == OFFSET and S['size'] == 1]
      if len(GUARDS) != 1: return False
      OBJECT = GUARDS[0]
      READ = WRITE = False
      for J, RELOCATIONS in E.rels.items():
        for ADDRESS, KIND, SYMBOL, ADDEND in RELOCATIONS:
          TARGET = E.syms[SYMBOL]
          if TARGET['shndx'] != I or not OFFSET <= TARGET['value'] + ADDEND < OFFSET + LENGTH: continue
          FUNCTIONS = [F for K, F in OWNED if K == J and F['value'] <= ADDRESS < F['value'] + F['size']]
          if KIND != 109 or ADDRESS % 4 or len(FUNCTIONS) != 1: return False
          FUNCTION = FUNCTIONS[0]
          if FUNCTION['name'] not in USERS[NAME]: return False
          ORIGINAL = SYM[FUNCTION['name']][1] + ((ADDRESS - FUNCTION['value']) & ~3)
          WORD = DOL.word(ORIGINAL)
          if (WORD >> 16) & 31 != 13 or SDA_BASE + sext16(WORD & 0xffff) != SYM[NAME][1]: return False
          ACTUAL = int.from_bytes(E.sec_bytes(J)[ADDRESS & ~3:(ADDRESS & ~3) + 4], 'big')
          if ACTUAL >> 21 != WORD >> 21: return False
          if WORD >> 26 == 34: READ = True
          elif WORD >> 26 == 38: WRITE = True
          else: return False
      if not READ or not WRITE: return False
    if id(OBJECT) in MATCHED_OBJECTS: return False
    MATCHED_OBJECTS.add(id(OBJECT))
  if len(MATCHED_OBJECTS) != len(OBJECTS): return False
  CURSOR = 0
  for OBJECT in sorted(OBJECTS, key=lambda S: S['value']):
    if OBJECT['value'] != CURSOR: return False
    CURSOR += OBJECT['size']
  return CURSOR == SIZE

def exports_shared_rodata(E, I, LO, HI, NAMES):
  # a string pool other units reach by base + offset: the object defines the pool as a named array and
  # exports every symbol an outside user names, at its original offset (the byte compare checks the rest)
  if E.secs[I]['size'] > HI - LO: return False
  EXPORTS = {Y['name']: Y['value'] for Y in E.syms if Y['shndx'] == I and Y['bind'] == 1 and Y['type'] == 1}
  OWNED_NAMES = {F['name'] for J in E.sec_index('.text') for F in E.funcs(J) if F['bind'] == 1}
  USED = [N for N in NAMES if USERS[N] - OWNED_NAMES]
  return bool(USED) and all(N in EXPORTS and LO + EXPORTS[N] == SYM[N][1] for N in USED)

PLACED_BASE = {}
def exports_shared_data(E, I, LO, HI, NAMES):
  if E.secs[I]['name'] == '.sbss': return exports_shared_sbss(E, I, LO, HI, NAMES)
  if E.secs[I]['name'] == '.rodata': return exports_shared_rodata(E, I, LO, HI, NAMES)
  if E.secs[I]['name'] not in ('.data', '.bss') or E.secs[I]['size'] != HI - LO: return False
  EXPORTS = {Y['name']: Y['value'] for Y in E.syms if Y['shndx'] == I and Y['bind'] == 1 and Y['type'] == 1}
  if not NAMES or any(N in EXPORTS and LO + EXPORTS[N] != SYM[N][1] for N in NAMES): return False
  MISSING = [N for N in NAMES if N not in EXPORTS]
  if E.secs[I]['name'] == '.bss':
    if MISSING: return False
    SIZES = {SYMBOL['name']: SYMBOL['size'] for SYMBOL in E.syms if SYMBOL['shndx'] == I and SYMBOL['bind'] == 1 and SYMBOL['type'] == 1}
    if E.secs[I]['type'] != 8 or E.rels[I] or set(EXPORTS) != set(NAMES): return False
    if not all(SYM[NAME][0] == '.bss' and 0 < SIZES[NAME] <= SYMSIZE.get(NAME, 0) for NAME in NAMES): return False
    CURSOR = 0
    for SYMBOL in sorted((SYMBOL for SYMBOL in E.syms if SYMBOL['shndx'] == I and SYMBOL['type'] == 1 and SYMBOL['size']), key=lambda SYMBOL: SYMBOL['value']):
      if SYMBOL['value'] != CURSOR: return False
      CURSOR += SYMBOL['size']
    return CURSOR == HI - LO
  OWNED = [(J, F) for J in E.sec_index('.text') for F in E.funcs(J) if F['bind'] == 1 and F['name'] in SYM and SYM[F['name']][0] == '.text' and F['size'] == SYMSIZE.get(F['name'])]
  OWNED_NAMES = {F['name'] for J, F in OWNED}
  for N in MISSING:
    SIZE = SYMSIZE.get(N, 0)
    if not N.startswith('jumptable_') or 'scope:local' not in SYM[N][2].split() or SIZE <= 0 or SIZE % 4: return False
    if not USERS[N] or not USERS[N] <= OWNED_NAMES: return False
    LOCAL = [Y for Y in E.syms if Y['shndx'] == I and Y['type'] == 1 and Y['bind'] == 0 and Y['name'].startswith('@') and LO + Y['value'] == SYM[N][1] and Y['size'] == SIZE]
    if len(LOCAL) != 1 or auto_relocs(N) != [(OFF, 1) for OFF in range(0, SIZE, 4)]: return False
    if any(not any(SYM[F][1] <= DOL.word(SYM[N][1] + OFF) < SYM[F][1] + SYMSIZE[F] for F in USERS[N]) for OFF in range(0, SIZE, 4)): return False
  B = bytearray(E.sec_bytes(I)); ACTUAL = set(); EXPECTED = set()
  for OFF, TYP, SI, ADD in E.rels[I]:
    if TYP != 1 or OFF % 4 or not 0 <= OFF <= len(B) - 4 or OFF in ACTUAL: return False
    Y = E.syms[SI]
    if Y['shndx'] == I: A = LO + Y['value'] + ADD
    elif not Y['shndx'] and Y['name'] in SYM: A = SYM[Y['name']][1] + ADD
    # a string of this object's own pool (a table entry pointing at a literal): the pool is placed already
    elif Y['shndx'] in PLACED_BASE: A = PLACED_BASE[Y['shndx']] + Y['value'] + ADD
    elif Y['shndx'] and E.secs[Y['shndx']]['name'] == '.rodata':
      # a pointer into the unit's own string pool: the dol word must start the same string (r343 m3)
      STR = bytes(E.sec_bytes(Y['shndx']))[Y['value'] + ADD:].split(b'\0', 1)[0]
      A = DOL.word(LO + OFF)
      if not STR or DOL.read(A, len(STR) + 1) != STR + b'\0': return False
    else:
      MATCHES = [SYM[F['name']][1] + Y['value'] + ADD - F['value'] for J, F in OWNED if Y['shndx'] == J and F['value'] <= Y['value'] + ADD < F['value'] + F['size']]
      if len(MATCHES) != 1: return False
      A = MATCHES[0]
    if A != DOL.word(LO + OFF): return False
    B[OFF:OFF + 4] = A.to_bytes(4, 'big'); ACTUAL.add(OFF)
  for N in NAMES:
    RELS = auto_relocs(N)
    if RELS is None or any(TYP != 1 for _, TYP in RELS): return False
    EXPECTED.update(SYM[N][1] - LO + OFF for OFF, _ in RELS)
  return ACTUAL == EXPECTED and B == DOL.read(LO, HI - LO)

# data a group's tu must define itself. the tu's .data starts 8-aligned and is contiguous, so it can
# hold objects the group's sources only declare extern, or that only neighbouring functions use. each
# one is defined from the dol's bytes (relocated words as addresses of their targets), placed in the
# source before the file whose function emits the next compiler-made object (jump tables are emitted
# with their function, in definition order)
SPAN_START = {}; GAPDEF = set()
GAP_SECS = ('.data',)
ALLSYMS = sorted((A, N, SYMSIZE.get(N, 0)) for N, (S, A, _) in SYM.items())
ALLADDRS = [A for A, _, _ in ALLSYMS]
SPLIT_RANGES = collections.defaultdict(list)
for M in re.finditer(r'(?m)^(\S+):\n((?:\t[^\n]*\n)+)', open('config/GFEP01/splits.txt').read()):
  for S, A, B in re.findall(r'\t(\.\w+)\s+start:0x(\w+) end:0x(\w+)', M.group(2)):
    SPLIT_RANGES[S].append((int(A, 16), int(B, 16), M.group(1)))
AUTO = {}
def auto_relocs(N):
  # offsets of relocated words inside data symbol N, from dtk's assembled data objects
  if not AUTO:
    for UNIT in json.load(open('build/GFEP01/config.json'))['units']:
      P = UNIT['object']
      if not os.path.exists(P): continue
      E = Elf(P)
      for Y in E.syms:
        if Y['name'] and Y['shndx'] and Y['shndx'] < len(E.secs) and E.secs[Y['shndx']]['name'] in DATA_SECS:
          AUTO[Y['name']] = (E, Y)
  if N not in AUTO: return None
  E, Y = AUTO[N]
  return sorted((OFF - Y['value'], TYP) for OFF, TYP, _, _ in E.rels[Y['shndx']] if Y['value'] <= OFF < Y['value'] + Y['size'])

def sym_size(SEC, A, N):
  if SYMSIZE.get(N): return SYMSIZE[N]
  S = STARTS[SEC]; K = bisect.bisect_right(S, (A, N))
  return S[K][0] - A if K < len(S) else 0

def target(W):
  # name (and offset) of the symbol a relocated word points into
  K = bisect.bisect_right(ALLADDRS, W) - 1
  while K >= 0 and ALLADDRS[K] == W and K > 0 and ALLADDRS[K - 1] == W: K -= 1
  if K < 0: return None
  A, N, SZ = ALLSYMS[K]
  if W != A and not (A <= W < A + SZ): return None
  return N, W - A

def src_defines(SRC, N):
  # a raw-word static written by an earlier merge: 'static const u32 N__raw = ...;' behind '#define N (...N__raw)'
  # (video, tu_8017C6D0, tu_801E7BB8)
  if re.search(r'(?m)^(?:__declspec\(section "[^"]*"\)\s*)?(?:static\s+)?(?:const\s+)?u(?:8|16|32|64)\s+%s__raw\b' % N, SRC) and re.search(r'(?m)^#define\s+%s\b' % N, SRC): return True
  if defined_in(SRC, N) or re.search(r'(?m)^static\b[^\n;(]*\b%s\s*(\[[^\]]*\])*\s*;' % N, SRC): return True
  TENTATIVE = r'(?m)^(?!extern\b)(?:[A-Za-z_]\w*[ \t]+)+(?:\*[ \t]*)*%s\s*(?:\[[^\]\n]*\]\s*)*;[ \t]*$' % N
  return any(chunk_names(CHUNK) == ('decl', [N]) and re.fullmatch(TENTATIVE, declaration_view(CHUNK)) for CHUNK in chunks(SRC))

def defined_in(SRC, N):
  return re.search(r'(?m)^[^\n;(]*(?<!extern )\b%s\s*(\[[^\]]*\])?\s*=(?!=)' % N, declaration_view(SRC)) is not None

DATAREF = {}
def data_refs(N):
  # data objects whose original relocations point at N (from dtk's assembled objects, like auto_relocs)
  if not DATAREF:
    auto_relocs('')
    BYSEC = collections.defaultdict(list)
    for NAME, (E, Y) in AUTO.items(): BYSEC[(id(E), Y['shndx'])].append((Y['value'], Y['value'] + Y['size'], NAME, E))
    for (_, SH), OBJS in BYSEC.items():
      OBJS.sort(key=lambda X: X[0]); STARTS_ = [X[0] for X in OBJS]; E = OBJS[0][3]
      for OFF, _, SI, _ in E.rels[SH]:
        K = bisect.bisect_right(STARTS_, OFF) - 1
        if K >= 0 and OFF < OBJS[K][1] and E.syms[SI]['name']: DATAREF.setdefault(E.syms[SI]['name'], set()).add(OBJS[K][2])
  return DATAREF.get(N, set())

def pool_text(N):
  # a .rodata object holding one string (any non-NUL bytes count, message strings carry control codes)
  if N not in SYM or SYM[N][0] != '.rodata' or re.search(r'data:(?!string)', SYM[N][2]): return False
  B = DOL.read(SYM[N][1], 0x200)
  return b'\0' in B and B.index(b'\0') > 0

def pool_span(FNS):
  # the group's own .rodata pool span: from its lowest .rodata object no outside code reads, up to the
  # first one outside code reads
  OWN = [SYM[X][1] for F in FNS for X in REFS[F] if SYM[X][0] == '.rodata' and USERS[X] <= set(FNS)]
  if not OWN: return None
  S = STARTS['.rodata']; K = bisect.bisect_left(S, (min(OWN), ''))
  while K < len(S) and USERS[S[K][1]] <= set(FNS): K += 1
  return min(OWN), (S[K][0] if K < len(S) else min(OWN))

def table_targets(N):
  # (name, offset) of each relocated word of a plain pointer table, or None
  RL = auto_relocs(N)
  if not RL or any(TY != 1 for _, TY in RL): return None
  return [target(DOL.word(SYM[N][1] + OFF)) for OFF, _ in RL]

def pool_table(N, FNS):
  # N points at a pool string no code reads, inside the group's own pool span
  SP = pool_span(FNS); TG = table_targets(N)
  if not SP or not TG: return False
  # (code may read the string too when that code is the group's, 801BA3EC's E_Report)
  return any(X and not X[1] and USERS[X[0]] <= set(FNS) and SP[0] <= SYM[X[0]][1] < SP[1] and pool_text(X[0]) for X in TG)

def pool_ptr_table(N, FNS):
  # a .data table only the group's code reads whose string pointers land inside a pool object only the group reads:
  # mwcc pools a table's literals where the table is defined, so the table is this unit's (800D887C, r344 m3)
  if not USERS[N] or not USERS[N] <= set(FNS): return False
  TG = table_targets(N)
  return bool(TG) and any(X and X[1] and X[0] in SYM and SYM[X[0]][0] == '.rodata' and USERS[X[0]] and USERS[X[0]] <= set(FNS) and pool_text(X[0]) for X in TG)

def pool_tables(FNS):
  # .data tables no group code reads that point at a string of the group's pool no code reads and at a
  # group function: event tables only other units' code walks (lbl_8028E9E8, E_BMapPlph)
  SP = pool_span(FNS)
  if not SP: return []
  S = STARTS['.rodata']; OUT = set()
  for A, X in S[bisect.bisect_left(S, (SP[0], '')):bisect.bisect_left(S, (SP[1], ''))]:
    if USERS[X] or not pool_text(X): continue
    for T in data_refs(X):
      if T not in SYM or SYM[T][0] != '.data': continue
      TG = table_targets(T)
      if TG and any(Y and not Y[1] and Y[0] in FNS for Y in TG): OUT.add(T)
  return sorted(OUT, key=lambda T: SYM[T][1])

def string_tables(SRC, FNS):
  # a .data table that points at strings of this unit's own pool held them as string literals: mwcc
  # pools them where the table is defined (0x801AC568's script tables put E_ConfigMode before
  # E_BackDraw), and the original pool is in address order. so the pool span is found (from the
  # lowest text object the group owns up to the double NUL that ends a pool), table entries pointing
  # at exact string starts inside it become literals in place, and one pad above everything lists the
  # span's strings in address order (-str reuse shares them; the linker drops the unreferenced pad).
  # only strings whose every code user is in the group and every data user is defined here, or
  # another unit's extern would dangle
  # (a .rodata pointer table that '// tu gap rodata' defines holds pool strings too, 80133B2C's lbl_8027FA1C)
  BLK = re.compile(r'(?m)^(__declspec\(section "\.(?:ro)?data"\) [^\n]*?(\w+)\[\d+\] = \{[^\n]*\};)$')
  # message strings carry control codes (0x07 colour switches), so any non-NUL byte counts as text
  def text(B): return b'\0' not in B
  def ok(N):
    if N not in SYM or SYM[N][0] != '.rodata' or not USERS[N] <= set(FNS): return False
    if any(not defined_in(SRC, D) for D in data_refs(N)): return False
    B = DOL.read(SYM[N][1], 0x200)
    return b'\0' in B and text(B[:B.index(b'\0')])
  CAND = {N for M in BLK.finditer(SRC) for N in re.findall(r'\(void \*\)&(lbl_[0-9A-F]{8})(?=[,}])', M.group(1)) if ok(N)}
  if not CAND: return [SRC]
  # an object the sources define with a non-character type is a table, not pool text (CombatWindowDraw's uv table)
  def table_def(N): return re.search(r'(?m)^(?:static\s+)?(?:const\s+)?(?!char\b|s8\b|u8\b)\w+\s+%s\s*\[[^\]]*\]\s*=' % N, SRC)
  OWN = [N for F in FNS for N in REFS[F] if SYM[N][0] == '.rodata' and USERS[N] <= set(FNS) and SYMSIZE.get(N) and text(DOL.read(SYM[N][1], SYMSIZE[N]).replace(b'\0', b'')) and not table_def(N) and not re.search(r'data:(?!string)', SYM[N][2])]
  LO = min([SYM[N][1] for N in OWN] + [SYM[N][1] for N in CAND])
  # the span runs over the symbols the group owns (code users all in the group, data users all
  # defined here) and ends where one isn't: the next file's pool (each starts with the same 0x69
  # bytes of language names, lbl_80285910 after lbl_80285418)
  S = STARTS['.rodata']; K = bisect.bisect_left(S, (LO, ''))
  def owned(N): return USERS[N] <= set(FNS) and all(defined_in(SRC, D) for D in data_refs(N)) and (USERS[N] or data_refs(N))
  while K < len(S) and owned(S[K][1]): K += 1
  HI = S[K][0] if K < len(S) else LO
  # alignment padding before the next object isn't part of the pool
  while HI > LO and DOL.read(HI - 2, 2) == b'\0\0': HI -= 1
  if HI <= LO: return 'string tables: no pool after %#x' % LO
  if os.environ.get('TU_PLACE'): print('    string pool span %#x-%#x, %d table strings, own %s' % (LO, HI, len(CAND), sorted((hex(SYM[N][1]), N) for N in OWN)[:4]))
  USED = {}
  def LIT(X):
    N = X.group(1)
    if N not in CAND or not LO <= SYM[N][1] < HI: return X.group(0)
    S = c_string(DOL.read(SYM[N][1], 0x200).split(b'\0', 1)[0]); USED[N] = S
    return '(void *)' + S
  SRC = BLK.sub(lambda M: re.sub(r'\(void \*\)&(lbl_[0-9A-F]{8})(?=[,}])', LIT, M.group(1)), SRC)
  if not USED: return [SRC]
  PAD = 'static void tu_pool_strings(const char **P) {\n%s}\n' % ''.join('  P[%d] = %s;\n' % (J, c_string(S)) for J, S in enumerate(DOL.read(LO, HI - LO).split(b'\0')[:-1]))
  # an existing tu being extended already carries its pad (weather_2d): don't define a second one
  if 'static void tu_pool_strings(' not in SRC:
    # ahead of everything, data definitions included (it names nothing, so it can go first)
    P = SRC.index('#pragma force_active off\n') + len('#pragma force_active off\n')
    SRC = SRC[:P] + PAD + SRC[P:]
  for PR in ('#pragma readonly_strings on\n', '#pragma pool_strings on\n'):
    if PR not in SRC.split('#pragma force_active off', 1)[0]: SRC = SRC.replace('#pragma force_active off\n', PR + '#pragma force_active off\n', 1)
  return [SRC]

HOISTED = set()

def vt_emitted(SRC, N):
  # a vtable the object emits: the source defines the class's key function out of class
  # (Class::f() {) or an inline virtual body in the class. `new` alone only refers to it
  M = re.match(r'__vt__\d+(\w+)$', N)
  if not M: return False
  C = M.group(1)
  if re.search(r'(?m)^[^\n;]*\b%s::\w+\s*\([^;{]*\)\s*\{' % C, SRC): return True
  B = re.search(r'(?ms)^\s*(?:struct|class)\s+%s\b[^;{]*\{(.*?)^\};' % C, SRC)
  return bool(B and re.search(r'virtual\b[^;{}]*\)\s*\{', B.group(1)))

def define_gap_data(SRC, FNS):
  SPAN_START.clear(); GAPDEF.clear()
  FILEPOS = {F: SRC.index('/* tu file %s */' % F) for F in FNS}
  INSERTS = []; FWD = []; HOIST = set()
  # '// tu gap rodata' in a source: readonly objects the compiler doesn't make are defined too
  # (non-const, so the compiler can't fold their loads), between the ones it does
  GAPRO = '// tu gap rodata' in SRC
  for SEC in GAP_SECS + (('.rodata',) if GAPRO else ()):
    REFD = [N for F in FNS for N in REFS[F] if SYM[N][0] == SEC]
    # (r342) unread event tables that own pool strings are defined too, never compiler-made
    TBL = [N for N in pool_tables(FNS) if N not in REFD] if SEC == '.data' else []
    REFD += TBL
    if not REFD: continue
    S = STARTS[SEC]
    # anchors: objects this object will emit (jump tables, string pools, data the source defines).
    # the span grows from them over neighbours the group uses, then to 8-aligned tu boundaries;
    # a far-away reference is another tu's global
    # a vtable a `new` refers to isn't named in the text either, but mwcc only emits it where the
    # class's virtual functions are defined, so it isn't this object's (ForgeMakeColors). this assumes no
    # group defines a class's virtual functions; revisit when one does
    ANCH = [N for N in REFD if (not re.search(r'\b%s\b' % N, SRC) and (not N.startswith('__vt__') or vt_emitted(SRC, N))) or defined_in(SRC, N)]
    # a .data table the sources only declare extern is this unit's when it points at a string of the
    # group's own pool that no code reads: mwcc pools a table's string literals where the table is
    # defined (event process tables, file name lists), so the string proves the definition (r342)
    if SEC == '.data': ANCH += [N for N in REFD if N not in ANCH and (N in TBL or pool_table(N, FNS) or pool_ptr_table(N, FNS))]
    if not ANCH: continue
    K = bisect.bisect_left(S, (min(SYM[N][1] for N in ANCH), ''))
    J = bisect.bisect_left(S, (max(SYM[N][1] for N in ANCH), '')) + 1
    # a vtable that functions outside the group also use belongs to the unit defining its class, not to this span (r343 m3)
    def walks(N): return bool(USERS[N] & set(FNS)) and not (N.startswith('__vt__') and USERS[N] - set(FNS))
    while K > 0 and walks(S[K - 1][1]): K -= 1
    while K > 0 and S[K][0] % 8: K -= 1
    while J < len(S) and walks(S[J][1]): J += 1
    while J < len(S) and S[J][0] % 8: J += 1
    HI = S[J - 1][0] + sym_size(SEC, S[J - 1][0], S[J - 1][1])
    SPAN = S[K:J]
    if not SPAN: continue
    A0 = SPAN[0][0]; A1 = HI
    for A, B, U in SPLIT_RANGES[SEC]:
      if A < A1 and A0 < B and not (U.startswith('game/rodata_') and U.endswith('.s') and A0 <= A and B <= A1) and U not in ['game/%s.c' % UNIT_FILES.get(F, F) for F in FNS] + ['game/%s.c' % INTU[F] for F in FNS if F in INTU]:
        if os.environ.get('TU_PLACE'): print('    gap anchors', SEC, sorted((hex(SYM[N][1]), N) for N in ANCH))
        return '%s span %#x-%#x overlaps %s' % (SEC, A0, A1, U)
    # an object the compiler emits: referenced by the group and not named in its source (jump
    # tables, string pools), or defined by the source itself
    EMIT = {N for A, N in SPAN if (N in REFD and N not in TBL and not re.search(r'\b%s\b' % N, SRC) and (not N.startswith('__vt__') or vt_emitted(SRC, N))) or defined_in(SRC, N)}
    # (rodata text objects belong to the string pool, which the pad and the literals emit)
    DEFS = [(A, N) for A, N in SPAN if N not in EMIT and not (SEC == '.rodata' and ('data:' not in SYM[N][2] or 'data:string' in SYM[N][2]))]
    if not DEFS: continue
    SPAN_START[SEC] = A0
    # where each emitted object comes from: the earliest group function that uses it
    def emitter(N):
      # an object the source defines comes from the file block holding its definition (mwcc lays
      # data out in definition order); a compiler-made one from the first function that uses it
      if src_defines(SRC, N):
        # (not a use like 'o->f4C = N;': the declarator part has no '=' or '>', r342 m3)
        M = re.search(r'(?m)^(?!\s*extern\b)(?:__declspec\(section "[^"]*"\)\s*)?[^\n;(=>]*\b%s\s*(\[[^\]]*\])*\s*[=;]' % N, SRC)
        # a multi-function file starts with one marker per function: a definition before its first body
        # belongs to the first marker of that run (r342 m2, m3)
        RUNS = re.findall(r'(?:/\* tu file \w+ \*/\n)+', SRC[:M.start()]) if M else []
        B = re.findall(r'/\* tu file (\w+) \*/', RUNS[-1])[:1] if RUNS else []
        if B and B[-1] in FNS: return B[-1]
        # defined ahead of every file (a '// tu hoist' region): emitted before any function's data (r342 m4)
        if M and not RUNS: return FNS[0]
      US = [F for F in FNS if F in USERS[N]]
      # an object only hoisted class bodies use is pooled where the classes are parsed
      if US and HOISTED and all(F in HOISTED for F in US): return next(F for F in FNS if F in HOISTED)
      return US[0] if US else None
    LAST = -1
    # (a rodata text object belongs to the string pool, which is emitted after everything else)
    def pooltext(N): return SEC == '.rodata' and ('data:' not in SYM[N][2] or 'data:string' in SYM[N][2])
    for I, (A, N) in enumerate(SPAN):
      if N in EMIT and not pooltext(N):
        F = emitter(N)
        if F is None: return '%s object %s emitted by no group function' % (SEC, N)
        if FNS.index(F) < LAST: return '%s objects out of function order at %s' % (SEC, N)
        LAST = FNS.index(F); continue
      if pooltext(N): continue
      NXT = next((M for _, M in SPAN[I + 1:] if M in EMIT and not pooltext(M)), None)
      POS = FILEPOS[emitter(NXT)] if NXT else len(SRC)
      if NXT and FNS.index(emitter(NXT)) < max(LAST, 0): return '%s objects out of function order at %s' % (SEC, N)
      SZ = sym_size(SEC, A, N)
      if not SZ: return '%s object %s has no size' % (SEC, N)
      B = DOL.read(A, SZ)
      RL = auto_relocs(N)
      if RL is None: return '%s object %s not in the data objects' % (SEC, N)
      DECLS = []
      if RL:
        if A % 4 or SZ % 4 or any(O % 4 or TY != 1 for O, TY in RL): return '%s object %s has unaligned relocations' % (SEC, N)
        RO = {O for O, _ in RL}; ITEMS = []
        for O in range(0, SZ, 4):
          W = struct.unpack('>I', B[O:O + 4])[0]
          if O not in RO: ITEMS.append('(void *)0x%08X' % W); continue
          TG = target(W)
          if not TG: return '%s object %s points at %#x, no symbol there' % (SEC, N, W)
          TN, TO = TG
          # a pointer into the middle of a string pool only the group reads (lbl_8027A458 + 0xB9) is the literal itself
          if TO and TN in SYM and SYM[TN][0] == '.rodata' and USERS[TN] and USERS[TN] <= set(FNS) and pool_text(TN) \
              and DOL.read(SYM[TN][1] + TO - 1, 1) == b'\0' and b'\0' in DOL.read(SYM[TN][1] + TO, 0x200):
            LB = DOL.read(SYM[TN][1] + TO, 0x200)
            ITEMS.append('(void *)' + c_string(LB[:LB.index(b'\0')])); continue
          # (a file marker or comment naming it is no declaration, GbaLinkClose in tu_801F91D4)
          if TN not in [X for _, X in DEFS] and not re.search(r'(?m)^(?!/[*/])\S[^\n]*\b%s\b' % re.escape(TN), SRC[:POS]):
            if re.search(r'\b%s\b' % re.escape(TN), SRC): HOIST.add(TN)
            elif TN not in FWD: DECLS.append('extern char %s[];' % TN); FWD.append(TN)
          ITEMS.append('(void *)&%s' % TN if not TO else '(void *)((char *)&%s + 0x%X)' % (TN, TO))
        TY, BODY = 'void *', ITEMS
      elif A % 4 == 0 and SZ % 4 == 0:
        TY, BODY = 'u32', ['0x%08X' % W for W in struct.unpack('>%dI' % (SZ // 4), B)]
      elif A % 2 == 0 and SZ % 2 == 0:
        TY, BODY = 'u16', ['0x%04X' % W for W in struct.unpack('>%dH' % (SZ // 2), B)]
      else:
        TY, BODY = 'u8', ['0x%02X' % W for W in B]
      CONST = 'const ' if SEC == '.rodata' and not GAPRO else ''
      FWD.append(N)
      INSERTS.append((emitter(NXT) if NXT else None, A, '\n'.join(DECLS + ['#pragma push', '#pragma force_active on',
        '__declspec(section "%s") %s%s %s[%d] = {%s};' % (SEC, CONST, TY, N, len(BODY), ', '.join(BODY)), '#pragma pop', ''])))
      GAPDEF.add(N)
  if not GAPDEF: return [SRC]
  # the group's own externs of these become casts to their declared type, and one forward
  # declaration of the defined type goes to the top
  TOP = []
  for _, _, TXT in INSERTS:
    M = re.search(r'\) (const )?([\w *]+?) (\w+)\[(\d+)\] =', TXT)
    TOP.append('extern %s%s %s[];' % (M.group(1) or '', M.group(2), M.group(3)))
  for N in GAPDEF:
    D = re.search(r'(?m)^(?:extern "C" \{\n)?(extern [^;\n]*\b%s\b[^;\n]*;)' % N, SRC)
    if D:
      CT = cast_type(D.group(1), N)
      # the line stays as a redeclaration with the defined type: a top-level declaration between a c++
      # function and the next c one flushes mwcc's deferred c++ code there, so deleting it changes the
      # function order (80133B2C, ForgeFamilyDraw and ForgeFamilyGetHelpText)
      # (spelled with a placeholder until the uses below are rewritten)
      TD = next(X for X in TOP if re.search(r'\b%s\[\];$' % N, X)).replace(N + '[', N + '__tu_keep[')
      SRC = re.sub(r'(?m)^(extern "C" \{\n)?extern [^;\n]*\b%s\b[^;\n]*;(\n\})?\n' % N, lambda M: (M.group(1) or '') + TD + (M.group(2) or '') + '\n', SRC)
      SRC = re.sub(r'(?<![\w&])%s\b' % N, '(*(%s)&%s)' % (CT, N), SRC)
      SRC = re.sub(r'(?<=&)%s\b' % N, '(*(%s)&%s)' % (CT, N), SRC).replace(N + '__tu_keep[', N + '[')
  # targets declared only later in the file get a prototype at the top, with the types it needs
  HEAD = []
  for TN in sorted(HOIST):
    R = hoist(SRC, TN)
    if isinstance(R, str) and R.startswith('no declaration'): R = hoist(SRC, TN, DEFINITION=True)
    if isinstance(R, str): return R
    SRC, H = R; HEAD += H
  TOP = HEAD + TOP
  # each definition goes before its file marker (or at the end), in address order
  for KEY in dict.fromkeys(K for K, _, _ in sorted(INSERTS, key=lambda X: X[1])):
    TXT = '\n'.join(X[2] for X in sorted(INSERTS, key=lambda X: X[1]) if X[0] == KEY)
    P = SRC.index('/* tu file %s */' % KEY) if KEY else len(SRC)
    SRC = SRC[:P] + TXT + '\n' + SRC[P:]
  return [SRC.replace('#pragma force_active off\n', '#pragma force_active off\n' + '\n'.join(TOP) + '\n', 1)]

def type_chunks(SRC):
  # name -> full text of each top-level typedef/struct/union/enum definition
  OUT = {}
  for M in re.finditer(r'(?m)^(typedef\b|struct\b|union\b|enum\b)', SRC):
    I = M.start(); D = 0; J = I
    while J < len(SRC):
      C = SRC[J]
      if C == '{': D += 1
      elif C == '}': D -= 1
      elif C == ';' and D == 0: break
      J += 1
    C = SRC[I:J + 1]
    NAMES = re.findall(r'^(?:typedef\s+)?(?:struct|union|enum)\s+(\w+)\s*\{', C)
    if C.startswith('typedef'):
      MP = re.search(r'\(\s*\*\s*(\w+)\s*\)', C) if '{' not in C else None
      NAMES += [MP.group(1)] if MP else re.findall(r'(\w+)\s*(?:\[[^\]]*\])?\s*;$', C)
    for N in NAMES: OUT.setdefault(N, C)
  return OUT

def hoist(SRC, TN, DEFINITION=False):
  # (SRC with the type chunks TN's declaration needs removed, [those chunks..., prototype]) or a reason
  M = re.search(r'(?m)^(?:static )?(?!extern "C")([^\s#/][^\n;{}()]*?\b%s\s*\([^;{}]*\))\s*' % re.escape(TN) + (r'\{' if DEFINITION else r'[;{]'), SRC)
  ONELINE = None
  if not M and DEFINITION:
    # 'extern "C" T f(...) {' in a c++ file
    ONELINE = re.search(r'(?m)^extern "C"\s+([^\n;{}()]*?\b%s\s*\([^;{}]*\))\s*\{' % re.escape(TN), SRC)
    if ONELINE: M = ONELINE
  if M: PROTO = M.group(1).strip() + ';'
  else:
    if DEFINITION: return 'no definition of %s to move up' % TN
    M = re.search(r'(?m)^(extern [^\n;(]*\b%s\b[^\n;]*;)' % re.escape(TN), SRC)
    if not M: return 'no declaration of %s to move up' % TN
    PROTO = M.group(1)
  BLOCK = SRC[:M.start()].rsplit('/* tu file ', 1)[-1]
  # a plain `extern char NAME[];` (the table-target idiom) names no type and has no linkage to get wrong in a c++ file (r342 m3)
  if re.fullmatch(r'extern (?:const )?(?:char|u8|s8|u16|s16|u32|s32|void \*) ?\*?%s\[\];' % re.escape(TN), PROTO):
    return SRC, [PROTO]
  if '#pragma cplusplus on' in BLOCK:
    # a function with c linkage in a c++ file: its prototype goes up as c++ too, with the classes
    # its parameters name forward-declared (a c declaration would clash with the definition)
    if ('extern "C" {' not in BLOCK and not ONELINE) or 'virtual' in PROTO: return '%s is declared in a c++ file' % TN
    FWD = [X for X in dict.fromkeys(re.findall(r'\b(\w+)\b', PROTO)) if re.search(r'(?m)^(?:typedef\s+)?(?:struct|class) %s\b' % X, BLOCK)]
    return SRC, ['#pragma push', '#pragma cplusplus on'] + ['struct %s;' % X for X in FWD] + ['extern "C" {', PROTO, '}', '#pragma pop']
  TYPES = type_chunks(SRC)
  NEED = []; TODO = [PROTO]
  while TODO:
    for W in re.findall(r'\b\w+\b', TODO.pop()):
      C = TYPES.get(W)
      if C and C not in NEED and C != PROTO: NEED.append(C); TODO.append(C)
  NEED.sort(key=SRC.index)
  for C in NEED:
    if '#pragma cplusplus on' in SRC[:SRC.index(C)].rsplit('/* tu file ', 1)[-1]: return 'type for %s is in a c++ file' % TN
    SRC = SRC.replace(C, '', 1)
  return SRC, NEED + [PROTO]

def fn_span(TEXT, NAME):
  TEXT = code_mask(TEXT)
  M = re.search(r'^[^\n;#/]*\b%s\s*\([^;{]*\)\s*\{' % re.escape(NAME), TEXT, re.M)
  if not M: return None
  D = 0
  for I in range(M.end() - 1, len(TEXT)):
    D += {'{': 1, '}': -1}.get(TEXT[I], 0)
    if D == 0: return M.start(), I + 1
  return None

def extras(E, T, G, FNS):
  # functions in the object that the group doesn't define. returns (uncalled names, reason or None)
  FS = E.funcs(T)
  SPANS = [(S['value'], S['value'] + S['size']) for S in FS if S['name'] in FNS]
  UNUSED = []
  # the .comment section keeps 8 bytes per symbol, a force_active one has 0x08 in byte 5. a weak copy the
  # compiler emits while force_active is on (an extern "C" block closing before the pragma pops) stays in the link
  CM = E.sec_index('.comment'); FLAGS = {}
  if CM:
    B = E.sec_bytes(CM[0])
    FLAGS = {Y['name']: B[0x2c + 8 * I + 5] for I, Y in enumerate(E.syms) if 0x2c + 8 * I + 6 <= len(B)}
  for S in FS:
    if S['name'] in FNS: continue
    if FLAGS.get(S['name'], 0) & 8 and not (S['bind'] == 2 and S['name'] in SYM):
      return UNUSED, '%s is force_active outside the group and would stay in the link' % S['name']
    IDX = {I for I, Y in enumerate(E.syms) if Y['name'] == S['name']}
    CALLED = any(SI in IDX and any(A <= OFF < B for A, B in SPANS) for OFF, _, SI, _ in E.rels.get(T, []))
    if S['bind'] == 2 and S['name'] in SYM and not G['start'] <= SYM[S['name']][1] < G['end']: continue
    if CALLED: return UNUSED, 'calls its own copy of %s' % S['name']
    # the linker resolves every reference before it strips anything
    for OFF, _, SI, _ in E.rels.get(T, []):
      Y = E.syms[SI]
      if S['value'] <= OFF < S['value'] + S['size'] and Y['name'] and not Y['shndx'] and Y['name'] not in SYM:
        return UNUSED, '%s references undefined %s' % (S['name'], Y['name'])
    UNUSED.append(S['name'])
  return UNUSED, None

STATICS = [False]; PADTOP = [False]
def small_data_targets(ELF, TEXT, FUNCTIONS, RANGES):
  ORIGINS = {INDEX: SPAN[0] for INDEX, SPAN in RANGES.values()}
  for FUNCTION in FUNCTIONS:
    for OFFSET, KIND, TARGET, ADDEND in ELF.rels[TEXT]:
      if KIND != 109 or not FUNCTION['value'] <= OFFSET < FUNCTION['value'] + FUNCTION['size']: continue
      SYMBOL = ELF.syms[TARGET]
      if SYMBOL['shndx'] not in ORIGINS: continue
      ADDRESS = ORIGINS[SYMBOL['shndx']] + SYMBOL['value'] + ADDEND
      ORIGINAL = SYM[FUNCTION['name']][1] + ((OFFSET - FUNCTION['value']) & ~3)
      WORD = DOL.word(ORIGINAL); REGISTER = (WORD >> 16) & 31
      if REGISTER not in (2, 13): return '.text small-data base differs at %#x' % ORIGINAL
      EXPECTED = (SDA2_BASE if REGISTER == 2 else SDA_BASE) + sext16(WORD & 0xffff)
      if ADDRESS != EXPECTED: return '.text small-data target differs at %#x (%#x != %#x)' % (ORIGINAL, ADDRESS, EXPECTED)
  return None

def hoist_pads(SRC):
  # a string-pool pad (a '*_pad' function that only passes literals to strcpy/strlen/...) lists the
  # pool in the original order; when the original defined those strings before everything else (a
  # table at the top of the file), the pad has to come first in the merged source too
  PADS = []
  for M in re.finditer(r'(?m)^\w[\w \*]*\b(\w+_pad)\s*\(void\)\s*\{', SRC):
    SP = fn_span(SRC, M.group(1))
    if not SP: continue
    BODY = SRC[SP[0]:SP[1]]
    CALLS = set(re.findall(r'\b(\w+)\s*\(', BODY.split('{', 1)[1]))
    if '"' in BODY and CALLS <= {'strcpy', 'strlen', 'fprintf', 'sprintf', 'printf', 'strcmp'}:
      PADS.append((SP, BODY, CALLS))
  if not PADS: return None
  DECLS = []
  for C in sorted(set().union(*[X[2] for X in PADS])):
    D = re.search(r'(?m)^[^\n;(]*\b%s\s*\([^;{]*\)\s*;' % C, SRC)
    if D and D.group(0) not in DECLS: DECLS.append(D.group(0))
  # fprintf(__files, ...) pads also need the stream object declared
  if any('fprintf' in X[2] for X in PADS):
    D = re.search(r'(?m)^extern [^\n;(]*\b__files\b[^\n;(]*;', SRC)
    if D and D.group(0) not in DECLS: DECLS.append(D.group(0))
  for SP, BODY, _ in reversed(PADS): SRC = SRC[:SP[0]] + SRC[SP[1]:]
  TOP = '\n'.join(DECLS + [B for _, B, _ in PADS]) + '\n'
  # the pad's strings in order, found in the dol's .rodata: the original had readonly strings
  LITS = [S for B in [X[1] for X in PADS] for S in re.findall(r'"((?:[^"\\]|\\.)*)"', B)]
  RAW = b'\0'.join(c_bytes(S) for S in LITS) + b'\0'
  RO = sorted(A for A, _ in STARTS['.rodata'])
  if RO and DOL.read(RO[0], RO[-1] - RO[0]).find(RAW) >= 0 and '#pragma readonly_strings on' not in SRC.split('#pragma force_active off', 1)[0]:
    SRC = SRC.replace('#pragma force_active off\n', '#pragma readonly_strings on\n#pragma force_active off\n', 1)
  # a pad orders a pooled string table, so pooling has to be on where it now sits
  if '#pragma pool_strings on' not in SRC.split('#pragma force_active off', 1)[0]:
    SRC = SRC.replace('#pragma force_active off\n', '#pragma pool_strings on\n#pragma force_active off\n', 1)
  return SRC.replace('#pragma force_active off\n', '#pragma force_active off\n' + TOP, 1)

def constructor_range(ELF, FUNCTIONS):
  ADDRESSES = {SYM[NAME][1] for NAME in FUNCTIONS}
  EXPECTED = []
  for INDEX in range(256):
    ADDRESS = 0x802707E0 + 4 * INDEX
    TARGET = DOL.word(ADDRESS)
    if not TARGET: break
    if TARGET in ADDRESSES: EXPECTED.append(ADDRESS)
  SECTIONS = [INDEX for INDEX in ELF.sec_index('.ctors') if ELF.secs[INDEX]['size']]
  if not EXPECTED:
    return '.ctors entry has no owning function' if SECTIONS else None
  if len(SECTIONS) != 1: return '.ctors section missing or duplicated'
  START = EXPECTED[0]
  END = EXPECTED[-1] + 4
  if EXPECTED != list(range(START, END, 4)): return '.ctors native entries are not contiguous'
  INDEX, = SECTIONS
  SECTION = ELF.secs[INDEX]
  if SECTION['size'] != END - START: return '.ctors size differs'
  DATA = bytearray(ELF.sec_bytes(INDEX))
  SEEN = set()
  for OFFSET, KIND, SYMBOL, ADDEND in ELF.rels.get(INDEX, []):
    if KIND != 1 or OFFSET % 4 or not 0 <= OFFSET <= len(DATA) - 4 or OFFSET in SEEN:
      return '.ctors relocation differs'
    SEEN.add(OFFSET)
    ENTRY = ELF.syms[SYMBOL]
    if ENTRY['name'] in SYM:
      TARGET = SYM[ENTRY['name']][1] + ADDEND
    else:
      MATCHES = [SYM[FUNCTION['name']][1] for TEXT in ELF.sec_index('.text')
                 for FUNCTION in ELF.funcs(TEXT) if FUNCTION['name'] in FUNCTIONS
                 and ENTRY['shndx'] == TEXT and ENTRY['value'] + ADDEND == FUNCTION['value']]
      if len(MATCHES) != 1: return '.ctors unresolved target'
      TARGET, = MATCHES
    DATA[OFFSET:OFFSET + 4] = TARGET.to_bytes(4, 'big')
  if DATA != DOL.read(START, END - START): return '.ctors pointer differs'
  return INDEX, (START, END, [])

def check(G, FNS):
  try: SRC = concat(FNS)
  except ValueError as ERROR: return 'source declaration hoist: ' + str(ERROR)
  BASENAME = os.path.basename(group_unit(G['start'], FNS))
  LOCALDEF = set()
  # only the group's own functions stay force-active, so the linker can drop everything else
  # (string-pool pads, compiler-generated weak destructors)
  SRC = SRC.replace('#include "m2c/m2c_prelude.h"\n', '#include "m2c/m2c_prelude.h"\n#pragma force_active off\n', 1)
  for F in FNS:
    SP = fn_span(SRC, F)
    if SP:
      # the chunk is re-wrapped in its own extern "C" block, which closes after the function: a weak copy the
      # compiler emits there (an inline destructor) takes the pragma state at that point, so force_active
      # goes off before the brace (the source's own `off` before its `}` was split off the block, ActorWidgetReadTags)
      TAIL = '\n#pragma pop' + ('\n#pragma force_active off' if SRC[SP[1]:].startswith('\n}') and SRC[:SP[0]].endswith(EXTC) else '')
      SRC = SRC[:SP[0]] + '#pragma push\n#pragma force_active on\n' + SRC[SP[0]:SP[1]] + TAIL + SRC[SP[1]:]
  # a .ctors entry a source already carries has to stay force-active too (the tu turns it off)
  SRC = re.sub(r'(?m)^((?:__declspec\(section "\.ctors"\)|PORT_CTOR_ENTRY)[^\n]*;)$', r'#pragma push\n#pragma force_active on\n\1\n#pragma pop', SRC)
  for F in FNS:
    # dtk gives a static initialiser's .ctors entry to the unit holding the function
    # compiler-generated initializers already emit their constructor entry
    GENERATED = F.startswith('__sinit_') and fn_span(SRC, F) is None
    if F in CTORS and not GENERATED and not re.search(r'(?:section "\.ctors"\)|PORT_CTOR_ENTRY)[^;]*\b%s\b' % F, SRC):
      # force_active, or the linker strips it (the tu turns force_active off)
      SRC += '\n#pragma push\n#pragma force_active on\nPORT_CTOR_ENTRY static void *const %s__ctor = (void *)%s;\n#pragma pop\n' % (F, F)
  if PADTOP[0]:
    SRC = hoist_pads(SRC)
    if SRC is None: return 'no string pad to move'
  # a string pool only the group reads, named as 'pool + offset': literals up front, so the object
  # emits the whole pool and placement sees its real size (neighbouring units of a widened group)
  SEEDS = []
  for N in sorted({N for F in FNS for N in REFS[F]}) if STRPRE[0] else ():
    if N in SYM and SYM[N][0] in ('.rodata', '.data') and USERS[N] and USERS[N] <= set(FNS) and re.search(r'(?m)^extern[^\n;]*\b%s\b' % N, SRC):
      R = strings_for(SRC, N)
      if R is None: continue
      SRC = R if '#pragma pool_strings on' in R.split('#pragma force_active off', 1)[0] else R.replace('#pragma force_active off\n', '#pragma pool_strings on\n#pragma force_active off\n', 1)
      if SYM[N][0] == '.rodata' and '#pragma readonly_strings on' not in SRC.split('#pragma force_active off', 1)[0]:
        SRC = SRC.replace('#pragma force_active off\n', '#pragma readonly_strings on\n#pragma force_active off\n', 1)
      # strings the code never names (and the pool's first-use order) come from a seed function listing
      # the whole pool; the linker drops it. needed when the used strings don't start at the pool's base
      if SYM[N][0] == '.rodata' and SYMSIZE.get(N):
        STR = DOL.read(SYM[N][1], SYMSIZE[N]).rstrip(b'\0').split(b'\0')
        if len(STR) > 1: SEEDS.append((SYM[N][1], N, STR))
  if SEEDS:
    TEXT = ''.join('static void tu_pool_%s(const char **P) {\n%s}\n' % (N, ''.join('  P[%d] = %s;\n' % (J, c_string(S)) for J, S in enumerate(STR))) for _, N, STR in sorted(SEEDS))
    P = SRC.index('#pragma force_active off\n') + len('#pragma force_active off\n')
    SRC = SRC[:P] + TEXT + SRC[P:]
  R = define_gap_data(SRC, FNS)
  if isinstance(R, str): return R
  SRC = R[0]; LOCALDEF |= GAPDEF
  R = string_tables(SRC, FNS)
  if isinstance(R, str): return R
  SRC = R[0]
  # wrap uncalled extra functions so the linker can drop them
  E, ERR = compile_obj(SRC, BASENAME)
  if E is None: return 'compile failed: ' + ' '.join(ERR.split())[:200]
  # a string pool in .data while the group only references .rodata: the original had readonly strings
  SECS_REFD = {SYM[N][0] for F in FNS for N in REFS[F]}
  POOL = [Y for Y in E.syms if Y['name'] == '@stringBase0' and Y['shndx'] and Y['shndx'] < len(E.secs) and E.secs[Y['shndx']]['name'] == '.data']
  # also when the group has .data tables of its own: the pool's bytes sitting in the dol's .rodata decide it
  RAWPOOL = bytes(E.sec_bytes(POOL[0]['shndx'])[POOL[0]['value']:POOL[0]['value'] + min(POOL[0]['size'], 0x40)]) if POOL else b''
  if POOL and (('.data' not in SECS_REFD and '.rodata' in SECS_REFD) or (len(RAWPOOL) >= 8 and DOL.read(min(A for A, _ in STARTS['.rodata']), max(A for A, _ in STARTS['.rodata']) - min(A for A, _ in STARTS['.rodata'])).find(RAWPOOL) >= 0)):
    SRC = SRC.replace('#pragma force_active off\n', '#pragma force_active off\n#pragma readonly_strings on\n', 1)
    E, ERR = compile_obj(SRC, BASENAME)
    if E is None: return 'compile failed: ' + ' '.join(ERR.split())[:200]
  T = E.sec_index('.text')
  if T:
    UNUSED, WHY = extras(E, T[0], G, FNS)
    if WHY: return WHY
    for N in UNUSED:
      SP = fn_span(SRC, N)
      if SP: SRC = SRC[:SP[0]] + '#pragma push\n#pragma force_active off\n' + SRC[SP[0]:SP[1]] + '\n#pragma pop' + SRC[SP[1]:]
  # each pass can grow the pool range, which brings more named literals into it
  for _ in range(40):
    E, ERR = compile_obj(SRC, BASENAME)
    if E is None: return 'compile failed: ' + ' '.join(ERR.split())[:200]
    EXTRA = [S['name'] for S in E.secs if S['size'] and S['name'] not in KNOWN and not S['name'].startswith('.rela')]
    if EXTRA: return 'object has %s' % EXTRA
    T = E.sec_index('.text')
    if not T: return 'no .text'
    OWN = [S for S in E.funcs(T[0]) if S['name'] in FNS]
    if [S['name'] for S in OWN] != FNS:
      if os.environ.get('TU_DUMP'): print('    order', [(A, B) for A, B in zip([S['name'] for S in OWN], FNS) if A != B][:4], len(OWN), len(FNS), sorted(set(FNS) - {S['name'] for S in OWN})[:5])
      return 'function order differs'
    SIZEBAD = None
    if sum(S['size'] for S in OWN) != G['end'] - G['start']:
      # the pass before the literals are inlined may differ in size (a local holding a pool constant
      # loads it from the pool, a literal folds it): judge the pass that has the literals instead
      SIZEBAD = '.text size %#x, range %#x' % (sum(S['size'] for S in OWN), G['end'] - G['start'])
    if extras(E, T[0], G, FNS)[1]: return extras(E, T[0], G, FNS)[1]
    RANGES = {}
    for I, S in enumerate(E.secs):
      if S['name'] not in DATA_SECS or not S['size']: continue
      OBJSYMS = [(Y['value'], Y['size']) for Y in E.syms if Y['shndx'] == I and Y['size']]
      # an object symbol with a dol name pins the section's address exactly
      # (compiler names like @stringBase0 repeat in every tu, so they don't count)
      # (a raw-word literal static N__raw stands for N)
      PN = [(Y['name'][:-5] if Y['name'].endswith('__raw') else Y['name'], Y['value']) for Y in E.syms if Y['shndx'] == I]
      PINS = [SYM[N][1] - V for N, V in PN if N in SYM and not N.startswith('@') and SYM[N][0] == S['name'] and SYM[N][1] >= V]
      SHARED = lambda LO, HI, NAMES: exports_shared_data(E, I, LO, HI, NAMES)
      R = place(S['name'], FNS, S['size'], max(S['align'], 1), OBJSYMS, PINS, SHARED)
      if isinstance(R, str): return R
      PLACED_BASE[I] = R[0]
      RANGES[S['name']] = (I, R)
    # symbols the source defines itself are emitted in place: only externs need handling
    NAMED_SOURCE = code_mask(SRC)
    NAMED = [N for _, (_, _, INS) in RANGES.values() for N in INS + own_after(RANGES, FNS) if re.search(r'\b%s\b' % N, NAMED_SOURCE) and N not in LOCALDEF and not src_defines(SRC, N)]
    NAMED = list(dict.fromkeys(NAMED))
    if not NAMED:
      if SIZEBAD: return SIZEBAD
      break
    # the source names a symbol this unit now defines; retry once with literals inlined.
    # not when the pool holds the same value twice: mwcc would merge the two into one
    DUP = False
    for N in NAMED:
      SEC, A, _ = SYM[N]; LO, HI, _ = RANGES[SEC][1]
      W = DOL.read(A, 8 if 'data:double' in SYM[N][2] else 4); POOLB = DOL.read(LO, HI - LO)
      # (.bss has no bytes in the dol)
      # (two named entries of the same size and bytes: a zero word inside a conversion double
      # isn't a second literal)
      if W is not None and POOLB is not None and POOLB.count(W) > 1 and sum(
          SYMSIZE.get(N2) == len(W) and DOL.read(A2, len(W)) == W for A2, N2 in STARTS[SEC] if LO <= A2 < HI) > 1: DUP = True
    # a string pool the object emits itself, named as 'pool + offset' by some sources: those become
    # the string literals (-str reuse shares them, and the pool keeps first-use order)
    for N in [N for N in NAMED if SYM[N][0] in ('.rodata', '.data')]:
      R = strings_for(SRC, N)
      if R is not None:
        # the original addressed them as pool base + offset, which pooled literals reproduce
        SRC = R if '#pragma pool_strings on' in R.split('#pragma force_active off', 1)[0] else R.replace('#pragma force_active off\n', '#pragma pool_strings on\n#pragma force_active off\n', 1)
        if SYM[N][0] == '.rodata' and '#pragma readonly_strings on' not in SRC.split('#pragma force_active off', 1)[0]:
          SRC = SRC.replace('#pragma force_active off\n', '#pragma readonly_strings on\n#pragma force_active off\n', 1)
        NAMED.remove(N)
    if not NAMED: continue
    if STATICS[0] in (4, 5):
      # floats as literals and other objects (a colour) as globals (two equal colours are two
      # objects, so the duplicate check above doesn't apply; the byte compare catches a merged float)
      # '// tu opaque lbl_X' in a source keeps that float out of the literals: a raw word the compiler can't fold
      # (TutorialDrawHand multiplies by a conversion result and the original loads the constant opaquely)
      OPAQUE = set(re.findall(r'(?m)^// tu opaque (\w+)', SRC))
      LIT = [N for N in NAMED if N not in OPAQUE and inline_literals(SRC, [N]) is not None]
      OBJ = [N for N in NAMED if N not in LIT]
      R = inline_literals(SRC, LIT)
      if R is not None and OBJ:
        R = define_statics(R, OBJ); LOCALDEF.update(OBJ)
      SRC = R
      if SRC is None: return 'source names a non-literal symbol in its own range: %s' % OBJ[:3]
      continue
    if STATICS[0] == 6:
      # mode 2 for the pool, except that the entries below the first conversion double are literals
      LIT = [N for N in early_names(NAMED) if SYM[N][0] == '.sdata2' and ('data:float' in SYM[N][2] or 'data:double' in SYM[N][2])]
      R = inline_literals(SRC, LIT) if LIT else SRC
      if R is not None and len(LIT) < len(NAMED):
        R = define_statics(R, [N for N in NAMED if N not in LIT]); LOCALDEF.update(NAMED)
      SRC = R
      if SRC is None: return 'source names a non-literal symbol in its own range: %s' % NAMED[:3]
      continue
    if DUP or STATICS[0]: LOCALDEF.update(NAMED)
    R = define_statics(SRC, NAMED) if DUP or STATICS[0] else inline_literals(SRC, NAMED)
    if R is None and not (DUP or STATICS[0]):
      # not all of them are float literals (a u32 mask): define them all as raw words instead
      R = define_statics(SRC, NAMED)
      if R is not None: LOCALDEF.update(NAMED)
    SRC = R
    if SRC is None: return 'source names a non-literal symbol in its own range: %s' % NAMED[:3]
  else:
    return 'source still names symbols in its own range: %s' % NAMED[:4]
  # a name the object still leaves undefined (a header inline's extern, ui_constructors.h's lbl_803791E0)
  # can't link once its address is in a range this unit claims: nothing else defines it any more (r342)
  # (an extern the same object also defines static, tu_80068CB4's lbl_8028FDA8, links today: mwld resolves it in the object)
  USEDSYMS = {SI for RL in E.rels.values() for _, _, SI, _ in RL}
  LOCALDEFS = {Y['name'] for Y in E.syms if Y['name'] and Y['shndx']}
  for I, Y in enumerate(E.syms):
    N = Y['name']
    if I in USEDSYMS and N and not Y['shndx'] and N not in LOCALDEFS and N in SYM and SYM[N][0] in RANGES:
      LO, HI, _ = RANGES[SYM[N][0]][1]
      if LO <= SYM[N][1] < HI: return '%s object %s stays undefined in its own range' % (SYM[N][0], N)
  # a relocated name no unit defines can't link: a block-scope extern inside c++ code is mangled
  # (StrCompare__Fv from 800C85A0's inline cmp(), RosterEraseEntries() in r342's 80139D04)
  for I, Y in enumerate(E.syms):
    N = Y['name']
    if I in USEDSYMS and N and not Y['shndx'] and N not in LOCALDEFS and N not in SYM and '__' in N:
      return '.text references %s, which no unit defines' % N
  # a symbol of a claimed range that a data object outside the unit points at must be exported by name
  # (place() only counts code readers; 801BA3EC's E_Report and 8014B36C's lbl_80280600 had table readers)
  GLOBALS = {Y['name'] for Y in E.syms if Y['name'] and Y['shndx'] and Y['bind'] in (1, 2)}
  OWNSPAN = [(SYM_SEC, LO, HI) for SYM_SEC, (_, (LO, HI, _)) in RANGES.items()]
  def owned(N): return N in SYM and any(SYM[N][0] == X and LO <= SYM[N][1] < HI for X, LO, HI in OWNSPAN)
  for SEC, (_, (LO, HI, INSIDE)) in RANGES.items():
    for N in INSIDE:
      if N in GLOBALS: continue
      OUT = sorted(D for D in data_refs(N) if D in SYM and not owned(D))
      if OUT: return '%s %s is read by outside data %s but not exported' % (SEC, N, OUT[:2])
  CONSTRUCTOR_RANGE = constructor_range(E, FNS)
  if isinstance(CONSTRUCTOR_RANGE, str): return CONSTRUCTOR_RANGE
  if CONSTRUCTOR_RANGE is not None: RANGES['.ctors'] = CONSTRUCTOR_RANGE
  RELOCATION_ERROR = small_data_targets(E, T[0], OWN, RANGES)
  if RELOCATION_ERROR: return RELOCATION_ERROR
  # code bytes of the group's own functions laid out back to back, with every relocated word masked
  T = T[0]; SB = E.sec_bytes(T); B = bytearray(); MASKW = []
  for S in OWN:
    BASE = len(B); B += SB[S['value']:S['value'] + S['size']]
    MASKW += [BASE + ((OFF - S['value']) & ~3) for OFF, _, _, _ in E.rels[T] if S['value'] <= OFF < S['value'] + S['size']]
  O = bytearray(DOL.read(G['start'], len(B)))
  for W in MASKW: B[W:W + 4] = O[W:W + 4] = bytes(4)
  if B != O: return '.text bytes differ at %#x' % (G['start'] + next(i for i in range(len(B)) if B[i] != O[i]))
  for SEC, (I, (LO, HI, _)) in RANGES.items():
    if SEC in ('.bss', '.sbss', '.sbss2'): continue
    B = bytearray(E.sec_bytes(I)); O = bytearray(DOL.read(LO, len(B)))
    for OFF, TYP, _, _ in E.rels[I]:
      W = 4 if TYP == 1 else 2
      B[OFF:OFF + W] = O[OFF:OFF + W] = bytes(W)
    if B != O: return '%s bytes differ at %#x' % (SEC, LO)
  return (SRC, {SEC: R[:2] for SEC, (_, R) in RANGES.items()})

STRPRE = [True]; NONCONST = [False]
def try_group(G, FNS):
  # the string pre-pass turns 'pool + offset' into literals, which can save an instruction the
  # original keeps (base + offset addressing, SandStartLight): on a .text failure retry without it
  R = try_group1(G, FNS)
  # and once with the float pool externs the files disagree on made non-const (TerrainInfoDraw)
  for FLAG in (STRPRE, NONCONST):
    if not (isinstance(R, str) and R.startswith('.text')): break
    FLAG[0] = not FLAG[0]
    try: R2 = try_group1(G, FNS)
    finally: FLAG[0] = not FLAG[0]
    if not isinstance(R2, str): return R2
  return R

def try_group1(G, FNS):
  R = None
  for PADTOP[0] in (False, True):
    STATICS[0] = False
    LAST_SRC[0] = None; R1 = check(G, FNS); dump(G, R1)
    # also when the pool's bytes are right but in the wrong order (defined entries keep address
    # order), or don't fit (each mode emits a different pool)
    RETRY = isinstance(R1, str) and (R1.startswith(('.text', '.sdata2 ', '.sdata ')))
    for MODE in (1, 2, 3, 4, 5, 6) if RETRY else ():
      # inlining a named literal can let mwcc fold it (x * 1.0f): try defining the pool entries
      # instead, as raw words (1), as consts whose value comes after every function (2), or as raw
      # words with the non-float ones global (3), or float literals inlined and the rest global (4).
      # every mode is tried: one that stops on the data placement says nothing about the others
      STATICS[0] = MODE
      LAST_SRC[0] = None; R2 = check(G, FNS); dump(G, R2)
      if not isinstance(R2, str): R1 = R2; break
      if not R2.startswith(('compile failed', 'source')) and 'range also used by' not in R1: R1 = R2
    if not isinstance(R1, str): return R1
    # the first attempt's reason is the one to report, unless a later one got as far as the data
    # placement (widening the group acts on that); a group without a pad stops here
    if R is None or 'range also used by' in R1: R = R1
    if not R1.startswith(('.text', '.rodata', '.data')): break
  return R

def claim(G, R, ON=True):
  # data ranges a passing group takes, so a later group can't take them again
  U = group_unit(G['start'], fns_in(G['start'], G['end']))
  for SEC in list(SPLIT_RANGES): SPLIT_RANGES[SEC] = [X for X in SPLIT_RANGES[SEC] if X[2] != U]
  if ON:
    for SEC, (LO, HI) in R[1].items(): SPLIT_RANGES[SEC].append((LO, HI, U))

def fns_in(A, B):
  return [TEXT[X] for X in TADDRS[bisect.bisect_left(TADDRS, A):bisect.bisect_left(TADDRS, B)]]

def initial_group_ready(G, FNS):
  # an existing unit must be included in full, even when every function in a slice matches.
  return all(matched(F) for F in FNS) and not any(
    F in INTU and not (G['start'] <= TU_RANGE[INTU[F]][0] and TU_RANGE[INTU[F]][1] <= G['end']) for F in FNS)

DONE = []
for G in GROUPS:
  FNS = fns_in(G['start'], G['end'])
  if ONLY and '%08X' % G['start'] not in ONLY: continue
  # TU_ALL=1 also merges groups whose functions are all linked already, unless one tu unit covers the group (r340)
  if os.environ.get('TU_ALL'):
    if len(FNS) < 2 or len({INTU.get(F, F) for F in FNS}) < 2: continue
  elif not any(F in POOL for F in FNS): continue
  if not initial_group_ready(G, FNS): continue
  R = try_group(G, FNS)
  OUTS = re.findall(r"'(\w+)'", R.split('range also used by', 1)[1].split(']')[0]) if isinstance(R, str) and 'range also used by' in R else []
  if OUTS:
    # the group's pool is shared with nearby functions outside it: the original file is bigger.
    # widen the group over them (and their groups) when everything in between is matched
    AS = [SYM[F][1] for F in OUTS if F in SYM]
    NEAR = [A for A in AS if G['start'] - int(os.environ.get('TU_WIDEN', '0x4000'), 16) <= A < G['end'] + int(os.environ.get('TU_WIDEN', '0x4000'), 16)]
    if NEAR and len(NEAR) == len(AS):
      LO = min([G['start']] + [X['start'] for X in GROUPS if any(X['start'] <= A < X['end'] for A in NEAR)])
      HI = max([G['end']] + [X['end'] for X in GROUPS if any(X['start'] <= A < X['end'] for A in NEAR)])
      G2 = {'start': LO, 'end': HI}; F2 = fns_in(LO, HI)
      if any(D['start'] <= LO < D['end'] or LO <= D['start'] < HI for D, _, _ in DONE):
        # an earlier group in this run already widened over this range (the whole tu is in DONE)
        print('ok   %08X (%d fns) already in a widened group' % (G['start'], len(FNS))); continue
      # a tu unit lying wholly inside the widened range is absorbed (read as one block, replaced)
      if all(matched(F) for F in F2) and not any(F in INTU and not (LO <= TU_RANGE[INTU[F]][0] and TU_RANGE[INTU[F]][1] <= HI) for F in F2):
        R2 = try_group(G2, F2)
        if not isinstance(R2, str):
          DONE.append((G2, F2, R2)); claim(G2, R2)
          print('ok   %08X (%d fns) widened to %08X-%08X' % (G['start'], len(FNS), LO, HI)); continue
        R += ' (widened to %08X-%08X: %s)' % (LO, HI, R2[:120])
      else:
        R += ' (widening to %08X-%08X needs %s)' % (LO, HI, [F for F in F2 if not matched(F)][:3])
  M = re.search(r'overlaps game/([\w/]+)\.c', R) if isinstance(R, str) else None
  if M and M.group(1) in TU_RANGE and not any(D['start'] <= TU_RANGE[M.group(1)][0] < D['end'] for D, _, _ in DONE):
    # the data belongs to an existing tu unit: extend that unit over this group
    G2 = {'start': TU_RANGE[M.group(1)][0], 'end': max(G['end'], TU_RANGE[M.group(1)][1])}
    G2['start'] = min(G2['start'], G['start']); F2 = fns_in(G2['start'], G2['end'])
    if all(matched(F) for F in F2):
      R2 = try_group(G2, F2)
      if not isinstance(R2, str):
        DONE.append((G2, F2, R2)); claim(G2, R2)
        print('ok   %08X (%d fns) extends %s to %08X-%08X' % (G['start'], len(FNS), M.group(1), G2['start'], G2['end'])); continue
      R += ' (extending %s: %s)' % (M.group(1), R2[:150])
  M = re.search(r'overlaps (game/[\w/]+\.c)', R) if isinstance(R, str) else None
  K = next((I for I, (D, DF, _) in enumerate(DONE) if M and group_unit(D['start'], DF) == M.group(1)), None)
  if K is not None:
    # this group's data shares a tu with one that passed earlier in this run: they are one tu
    D, DF, DR = DONE[K]
    G2 = {'start': D['start'], 'end': G['end']}; F2 = fns_in(G2['start'], G2['end'])
    if all(matched(F) for F in F2):
      claim(D, DR, False)
      R2 = try_group(G2, F2)
      if isinstance(R2, str):
        claim(D, DR); R = R + ' (merged with %08X: %s)' % (D['start'], R2)
      else:
        DONE[K] = (G2, F2, R2); claim(G2, R2)
        print('ok   %08X (%d fns) merged into %08X-%08X' % (G['start'], len(FNS), G2['start'], G2['end'])); continue
  if isinstance(R, str):
    print('skip %08X (%d fns): %s' % (G['start'], len(FNS), R)); continue
  print('ok   %08X (%d fns) %s' % (G['start'], len(FNS), ' '.join('%s %08X-%08X' % (S, LO, HI) for S, (LO, HI) in R[1].items())))
  DONE.append((G, FNS, R)); claim(G, R)

print('groups ok', len(DONE), 'pooled functions linked', sum(sum(F in POOL for F in FNS) for _, FNS, _ in DONE))
if DRY or not DONE: sys.exit()

ORDER = ['.text', '.ctors', '.dtors', '.rodata', '.data', '.bss', '.sdata', '.sbss', '.sdata2', '.sbss2']
SPLITS = open('config/GFEP01/splits.txt').read()
for G, FNS, (SRC, RANGES) in DONE:
  NAME = group_unit(G['start'], FNS)
  for TU in dict.fromkeys(INTU[F] for F in FNS if F in INTU):
    # the tu unit this one extends
    SPLITS = re.sub(r'\ngame/%s\.c:\n(\t[^\n]*\n)+' % TU, '\n', SPLITS)
    GAME = [E for E in GAME if E['name'] != 'game/%s.c' % TU]
    OLD = 'src/game/%s.c' % TU
    if 'src/' + NAME != OLD: os.remove(OLD)
  open('src/' + NAME, 'w').write(port_out(SRC))
  for F in FNS:
    if F in INTU: continue
    if F in UNITS:
      UNIT = UNIT_FILES[F]
      # drop the single-function unit this tu replaces
      SPLITS = re.sub(r'\ngame/%s\.c:\n(\t[^\n]*\n)+' % re.escape(UNIT), '\n', SPLITS)
      GAME = [E for E in GAME if E['name'] != 'game/%s.c' % UNIT]
      if os.path.exists('src/game/%s.c' % UNIT): os.remove('src/game/%s.c' % UNIT)
    else:
      POOL.remove(F)
  RANGES['.text'] = (G['start'], G['end'])
  LINES = ''.join('\t%-11s start:0x%08X end:0x%08X\n' % (S, *RANGES[S]) for S in ORDER if S in RANGES)
  SPLITS = SPLITS.rstrip('\n') + '\n\n%s:\n%s' % (NAME, LINES)
  GAME.append({'name': NAME, 'matching': True})
open('config/GFEP01/splits.txt', 'w').write(SPLITS)
json.dump(GAME, open('config/GFEP01/game.json', 'w'), indent=0)
json.dump(POOL, open('build/drafts/pool.json', 'w'), indent=0)
