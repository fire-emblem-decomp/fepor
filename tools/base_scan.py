"""Where a record view's pointer starts: the global object and offset, for view_scan.py.

view_scan compares a view with the record its pointer comes from. A pointer made straight from a global (a table of the
game data, a pointer table with constants behind it) has no such record, so those rows were read by hand, and one read was
wrong: the view started at a table of 28 pointers and read the constants behind it, which a host puts anywhere (fz1).

bases() follows the pointer of every member read back through casts, additions, locals, parameters and return values to
the globals it can name. judge() lays the read over the object's own compiled layouts, 32 bits with the game's SDK and x64
as the port builds it, and calls a read wrong when it
- leaves the object on either width (what lies behind it is the linker's business on a host)
- lands at another x64 offset than the member at its native offset, because a pointer or a wider field lies ahead
- walks elements of another x64 size than the object has
"""

from collections import defaultdict
import re

WORD = re.compile(r"[A-Za-z_]\w*")
NUMBER = re.compile(r"(0[xX][0-9a-fA-F]+|\d+)[uUlL]*")
BYTES = re.compile(r"^(const |volatile |unsigned |signed )*(u8|s8|char|uint8_t|int8_t|unsigned char|signed char|void)( const| volatile)* \*( const)?$")
INTEGERS = {"u32", "s32", "sptr", "uptr", "int", "long", "unsigned", "uintptr_t", "intptr_t", "size_t", "unsigned int", "unsigned long"}
CASTS = {"reinterpret_cast", "static_cast", "const_cast"}
LIMIT = 12


class Bases:
  """symbolic bases of pointer expressions in one unit: ('object', name, steps), ('param', function, index, steps),
  ('call', function, steps), ('slot', the global or member a pointer was loaded from, steps). a step is ('field', name), ('index', n or None), ('bytes', n or None), ('view', n or None, record, unit),
  ('decay', None)"""

  def __init__(SELF, S, UNIT, GLOBALS, PARAMS, TYPES, FIELD):
    # token of a . or -> to the record and members it reads, the name a pointer stored there goes by
    SELF.field = FIELD
    SELF.unit = UNIT
    SELF.s = S
    SELF.v = S.values
    SELF.globals = GLOBALS
    SELF.params = PARAMS
    # (function, local or parameter) -> the record it points to
    SELF.types = TYPES
    SELF.assigned = None
    SELF.returned = defaultdict(list)
    SELF.stored = []

  def index(SELF):
    V = SELF.v
    SELF.assigned = defaultdict(list)
    for i, T in enumerate(V):
      F = SELF.s.functions[i]
      if not F:
        continue
      if T == "=" and i and WORD.fullmatch(V[i - 1]) and (i < 2 or V[i - 2] not in (".", "->")):
        SELF.assigned[(F, V[i - 1])].append((i + 1, SELF.end(i + 1)))
      if T == "=" and i > 1:
        KEY = SELF.slot(i)
        if KEY:
          SELF.stored.append((KEY, i + 1, SELF.end(i + 1)))
      elif T == "return":
        END = SELF.end(i + 1)
        if END > i + 1:
          SELF.returned[F].append((i + 1, END))

  def slot(SELF, B):
    """the name of the pointer variable or member that ends at token B, '' for a local"""
    V, S = SELF.v, SELF.s
    while B > 1 and V[B - 1] == "]" and (B - 1) in S.open:
      B = S.open[B - 1]
    if B < 1 or not WORD.fullmatch(V[B - 1]):
      return ""
    if B > 1 and V[B - 2] in (".", "->"):
      return SELF.field(B - 2) or ""
    F = S.functions[B - 1]
    NAME = V[B - 1]
    if NAME in SELF.globals and NAME not in SELF.params.get(F, ()) and (B < 2 or not (WORD.fullmatch(V[B - 2]) or V[B - 2] == "*")):
      return "=" + NAME
    return ""

  def end(SELF, i):
    V = SELF.v
    while i < len(V):
      if V[i] in ("(", "[", "{") and i in SELF.s.close:
        i = SELF.s.close[i] + 1
        continue
      if V[i] in (";", ",", ")", "]", "}"):
        return i
      i += 1
    return i

  def reaching(SELF, A, LOCAL, LOOP=True):
    """the assignments of a local that can reach its use at token A: the last one ahead of it whose block holds the use,
    and those after that one inside other blocks. a use ahead of every assignment takes all of them (a loop)"""
    BLOCKS = set()
    P = SELF.s.parent.get(A)
    while P is not None:
      BLOCKS.add(P)
      P = SELF.s.parent.get(P)
    OUT = []
    for X, Y in reversed(LOCAL):
      if X > A:
        continue
      OUT.append((X, Y))
      P = SELF.s.parent.get(X)
      while P is not None and SELF.v[P] != "{":
        P = SELF.s.parent.get(P)
      if P is None or P in BLOCKS:
        break
    return OUT[:LIMIT] or (list(LOCAL[:LIMIT]) if LOOP else [])

  def find(SELF, A, B, DEPTH=0):
    """bases of the pointer value the tokens A..B give"""
    if DEPTH > 24:
      return []
    V, S = SELF.v, SELF.s
    A, B = S.unwrap(A, B)
    if A >= B:
      return []
    TOP = []
    i = A
    while i < B:
      if V[i] in ("(", "[", "{") and i in S.close:
        i = S.close[i] + 1
        continue
      TOP.append(i)
      i += 1
    ASSIGN = next((i for i in TOP if V[i] == "="), None)
    if ASSIGN is not None:
      return SELF.find(ASSIGN + 1, B, DEPTH + 1)
    COMMA = [i for i in TOP if V[i] == ","]
    if COMMA:
      return SELF.find(COMMA[-1] + 1, B, DEPTH + 1)
    ASK = next((i for i in TOP if V[i] == "?"), None)
    if ASK is not None:
      COLON = next((i for i in reversed(TOP) if V[i] == ":"), None)
      if COLON is None:
        return []
      return SELF.find(ASK + 1, COLON, DEPTH + 1) + SELF.find(COLON + 1, B, DEPTH + 1)
    if any(V[i] in ("==", "!=", "<", ">", "<=", ">=", "&&", "||") for i in TOP) and V[A] not in CASTS:
      return []
    # the last + or - that joins two operands
    for i in reversed(TOP):
      if V[i] in ("+", "-") and i > A and (WORD.fullmatch(V[i - 1]) or NUMBER.fullmatch(V[i - 1]) or V[i - 1] in (")", "]")):
        PREV = i - 1
        if V[PREV] == ")" and S.cast(S.open.get(PREV, PREV), i):
          continue
        LEFT, RIGHT = SELF.find(A, i, DEPTH + 1), SELF.find(i + 1, B, DEPTH + 1)
        if LEFT:
          return [SELF.add(X, SELF.number(i + 1, B, V[i])) for X in LEFT]
        if RIGHT and V[i] == "+":
          return [SELF.add(X, SELF.number(A, i, "+")) for X in RIGHT]
        return []
    if V[A] == "(" and A in S.close and S.close[A] < B - 1:
      TYPE = S.cast(A, S.close[A] + 1)
      if TYPE:
        return SELF.retype(SELF.find(S.close[A] + 1, B, DEPTH + 1), TYPE)
    if V[A] in CASTS and V[A + 1:A + 2] == ["<"]:
      GT = next((i for i in range(A + 2, B) if V[i] == ">" and V[i + 1:i + 2] == ["("]), None)
      if GT is not None and S.close.get(GT + 1) == B - 1:
        return SELF.retype(SELF.find(GT + 2, B - 1, DEPTH + 1), " ".join(V[A + 2:GT]))
    if V[A] == "&":
      return [X[:4] + ("own" if X[4] in ("own", "member") else "view:",) for X in SELF.place(A + 1, B, DEPTH + 1)]
    if V[A] == "*":
      # *(T **)&G is the pointer stored in the object, not the object
      return []
    KEY = SELF.slot(B)
    LOADED = [("slot", KEY, 0, (), "view:")] if KEY else []
    # a plain value: only an array gives its own address, anything else is loaded from the object
    return [X[:3] + (X[3] + (("decay", None),), X[4]) if X[4] in ("own", "member") else X for X in SELF.place(A, B, DEPTH + 1)
            if X[4] != "elem"] + LOADED

  def number(SELF, A, B, SIGN):
    A, B = SELF.s.unwrap(A, B)
    if B - A == 1 and NUMBER.fullmatch(SELF.v[A]):
      N = int(NUMBER.fullmatch(SELF.v[A])[1], 0)
      return -N if SIGN == "-" else N
    return None

  def add(SELF, X, N):
    UNIT = X[4]
    if UNIT in ("bytes", "own"):
      return (X[0], X[1], X[2], X[3] + (("bytes" if UNIT == "bytes" else "index", N),), UNIT)
    # a step of a typed pointer has the size of its record
    return (X[0], X[1], X[2], X[3] + (("view", N, UNIT[5:], SELF.unit),), UNIT)

  def retype(SELF, FOUND, TYPE):
    T = TYPE.replace("*", " * ")
    T = re.sub(r"\s+", " ", T).strip()
    if BYTES.match(T) or T in INTEGERS:
      return [X[:4] + ("bytes",) for X in FOUND]
    if "*" not in T:
      return []
    NAME = T[:-1].strip() if T.endswith("*") else ""
    NAME = " ".join(X for X in NAME.split() if X not in ("const", "volatile", "struct", "class", "union"))
    return [X[:4] + ("view:" + (NAME if WORD.fullmatch(NAME) else ""),) for X in FOUND]

  def place(SELF, A, B, DEPTH):
    """bases of an lvalue: NAME with members and subscripts"""
    V, S = SELF.v, SELF.s
    A, B = S.unwrap(A, B)
    if A >= B or DEPTH > 24:
      return []
    # postfix steps from the right
    if V[B - 1] == "]" and (B - 1) in S.open and S.open[B - 1] > A:
      OPEN = S.open[B - 1]
      N = SELF.number(OPEN + 1, B - 1, "+")
      # an element read through a typed pointer is a value unless the caller takes its address or a member
      return [X[:3] + (X[3] + (("index", N),), "own") if X[4] in ("own", "member") else SELF.add(X, N)[:4] + ("elem",)
              for X in SELF.find(A, OPEN, DEPTH + 1)]
    if B - A >= 3 and WORD.fullmatch(V[B - 1]) and V[B - 2] in (".", "->"):
      INNER = SELF.place(A, B - 2, DEPTH + 1) if V[B - 2] == "." else SELF.find(A, B - 2, DEPTH + 1)
      return [(X[0], X[1], X[2], X[3] + (("field", V[B - 1]),), "member") for X in INNER if X[4] in ("own", "member")]
    if V[A] == "*":
      return SELF.find(A + 1, B, DEPTH + 1)
    if V[A] == "(" and A in S.close and S.close[A] == B - 1:
      return SELF.place(A + 1, B - 1, DEPTH + 1)
    if WORD.fullmatch(V[A]) and V[A + 1:A + 2] == ["("] and S.close.get(A + 1) == B - 1:
      return [("call", V[A], len(S.arguments(A + 2, B - 1)), (), "view:")]
    if B - A == 1 and WORD.fullmatch(V[A]):
      F = S.functions[A]
      NAME = V[A]
      LOCAL = SELF.assigned.get((F, NAME), ())
      NAMES = SELF.params.get(F, ())
      KIND = "view:" + SELF.types.get((F, NAME), "")
      if NAME in NAMES:
        OUT = [("param", F, NAMES.index(NAME), (), KIND)]
        for X, Y in SELF.reaching(A, LOCAL, False):
          OUT += SELF.find(X, Y, DEPTH + 6)
        return OUT
      if NAME in SELF.globals:
        return [("object", NAME, 0, (), "own")]
      OUT = []
      for X, Y in SELF.reaching(A, LOCAL) if LOCAL else ():
        if not (X <= A < Y):
          OUT += SELF.find(X, Y, DEPTH + 4)
      return [X[:4] + ("bytes" if X[4] == "bytes" else KIND,) for X in OUT]
    return []


# --- offsets ---------------------------------------------------------------------------------------------

def walk(NT, HT, STEPS, SIZES):
  """(native offset, x64 offset, unknown index seen, variable index over elements) of the steps into the object, None when a
  step cannot be followed, "loaded" when the pointer is a value the object holds"""
  import view_scan as V
  N = H = 0
  ANY = False
  for KIND, X, *TYPE in STEPS:
    if KIND == "decay":
      if HT is None or HT[0] != "arr":
        return "loaded"
    elif KIND == "field":
      if NT is None or HT is None:
        return None
      A, B = V.find_member(NT, X), V.find_member(HT, X)
      if A is None or B is None:
        return None
      N, H, NT, HT = N + A[0], H + B[0], A[1], B[1]
    elif KIND == "index":
      if NT is None or HT is None:
        return None
      if NT[0] == "arr" and HT[0] == "arr":
        ES, EH = NT[3][1] or 0, HT[3][1] or 0
        NT, HT = NT[3], HT[3]
      else:
        # &G + n, or a subscript on the address of one object
        ES, EH = NT[1] or 0, HT[1] or 0
      ANY = ANY or X is None
      N, H = N + ES * (X or 0), H + EH * (X or 0)
    elif KIND == "bytes":
      ANY = ANY or X is None
      N, H = N + (X or 0), H + (X or 0)
      NT = HT = None
    elif KIND == "view":
      ANY = ANY or X is None
      if X:
        SIZE = SIZES(*TYPE)
        if not SIZE or not SIZE[0] or not SIZE[1]:
          return None
        N, H = N + SIZE[0] * X, H + SIZE[1] * X
      NT = HT = None
  return N, H, ANY


def judge(PATH_NATIVE, PATH_HOST, BASE, DEF, VIEW, VARIABLE):
  """one read: PATH_* are (offset, node) of the member in the view, BASE (native, x64) of the view in the object, DEF
  (native tree, x64 tree, native size) of the object. returns '' or what is wrong"""
  import view_scan as V
  NT, HT, NSIZE = DEF
  HSIZE = HT[1]
  HOFF, HNODE = BASE[1] + PATH_HOST[0], PATH_HOST[1]
  HBYTES = 1 if HNODE[0] in ("rec", "arr") else HNODE[1] or 1
  if HSIZE and HOFF + HBYTES > HSIZE and not VARIABLE:
    return f"x64 {HOFF:#x} leaves the object ({HSIZE:#x} bytes)"
  if PATH_NATIVE is None or NT is None:
    return ""
  NOFF, NNODE = BASE[0] + PATH_NATIVE[0], PATH_NATIVE[1]
  WHOLE = NNODE[0] in ("rec", "arr")
  # a member that is itself a record or an array is checked where it starts
  NBYTES = 1 if WHOLE else NNODE[1] or 1
  if VARIABLE and VIEW and NT[0] == "arr" and NT[3][1]:
    # elements of the object walked as elements of the view
    if VIEW[0] and VIEW[0] % NT[3][1] == 0 and VIEW[0] // NT[3][1] * (HT[3][1] or 0) != VIEW[1]:
      return f"elements of {VIEW[1]:#x} bytes on x64, the object's are {HT[3][1]:#x}"
  if NSIZE and NOFF + NBYTES > NSIZE:
    if VARIABLE:
      return ""
    return f"native {NOFF:#x} leaves the object ({NSIZE:#x} bytes)"
  STATUS, MOFF, MPATH, MN, MH, MSTART = V.map_tree(NT, HT, NOFF, None if WHOLE else NNODE[1])
  AT = ".".join(MPATH) or "<start>"
  if STATUS == "pointer":
    return f"native {NOFF:#x} is part of the pointer {AT}"
  if STATUS == "ok":
    if MOFF != HOFF:
      return f"reads x64 {HOFF:#x}, {AT} is at {MOFF:#x}"
    if not WHOLE and V.pointerish(MN) != V.pointerish(NNODE) and (MH[1] or 0) != (HNODE[1] or 0):
      return f"reads {HNODE[1]} bytes at {HOFF:#x}, {AT} has {MH[1]}"
  # a process's work area is written and read through the same host record, it only has to fit
  if STATUS == "storage" and MPATH and MPATH[-1] == "WORK" and MSTART <= HOFF and HOFF + HBYTES <= MSTART + (MH[1] or 0):
    return ""
  if STATUS == "storage" and MOFF != HOFF:
    return f"reads x64 {HOFF:#x}, the bytes {AT} are at {MOFF:#x}"
  return ""
