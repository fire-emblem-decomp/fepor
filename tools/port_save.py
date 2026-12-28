#!/usr/bin/env python3
"""Build and inspect PAL chapter saves and prepare Suspend replays."""

import os
import argparse
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re
import shutil
from struct import Struct, error as StructError
import subprocess
from tempfile import TemporaryDirectory
from zlib import crc32

from libsync.elfdol import Dol

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / "config/GFEP01/config.yml"


def dtk_binary():
  for PATH in (ROOT / 'build/tools/dtk', ROOT / 'build/tools/dtk.exe'):
    if PATH.is_file():
      return PATH
  FOUND = shutil.which('dtk')
  if FOUND:
    return Path(FOUND)
  raise ValueError('dtk is missing. Put dtk in build/tools/ or on PATH')


def run_dtk(*ARGS):
  CALL = subprocess.run([dtk_binary(), *ARGS], cwd=ROOT, text=True, capture_output=True)
  if CALL.returncode:
    raise ValueError(f'dtk {" ".join(map(str, ARGS[:2]))} failed\n{CALL.stderr.strip()}')


class Record:
  def __init__(self, ORDER, **FIELDS):
    self.fields = {}
    self.codec = Struct(ORDER + "".join(FIELDS.values()))
    for NAME, FORMAT in FIELDS.items():
      OFFSET = sum(FIELD.size for _, FIELD in self.fields.values())
      self.fields[NAME] = OFFSET, Struct(ORDER + FORMAT)

  @property
  def size(self):
    return self.codec.size

  def get(self, DATA, NAME, BASE=0):
    OFFSET, FIELD = self.fields[NAME]
    VALUES = FIELD.unpack_from(DATA, BASE + OFFSET)
    return VALUES[0] if len(VALUES) == 1 else VALUES

  def put(self, DATA, NAME, VALUE, BASE=0):
    OFFSET, FIELD = self.fields[NAME]
    VALUES = VALUE if isinstance(VALUE, tuple) else (VALUE,)
    FIELD.pack_into(DATA, BASE + OFFSET, *VALUES)

  def offset(self, NAME):
    return self.fields[NAME][0]


GCI = Record(">", game="6s", unused="B", banner="B", name="32s", modified="I",
  icon="I", formats="H", speeds="H", permissions="B", copied="B", first_block="H",
  blocks="H", reserved="H", comment="I")
CARD_BLOCK = 8192
NORMAL_SLOTS = 6
CARD_BLOCKS = 19
NATIVE_FIELDS = dict(text="64s", magic="I", version="I", serial="I", size="I", crc="I",
  reserved="4s", time="Q", state="B", identity="B", slot="B", extra="B", chapter="B",
  kind="B", difficulty="B", reserved_end="9s")
SYSTEM_FIELDS = dict(magic="I", version="I", identity="Q", counter="H", history="30s",
  skills="4I", settings="8s")
# a card holds the bytes the game writes, big-endian. the "<" records only read a card an older port wrote (upgrade-card)
NATIVE = ">"
HEADERS = {ORDER: Record(ORDER, **NATIVE_FIELDS) for ORDER in ("<", ">")}
SYSTEM = {ORDER: Record(ORDER, **SYSTEM_FIELDS) for ORDER in ("<", ">")}
SLOT_SIZE = CARD_BLOCK * 2
UNIT_SLOTS = 159
CONVOY_SLOTS = 200
# fn_8014d62c, fn_80048e34, and fn_8003cc34 write consecutive fields
BMST = Record(">", state="16s", chapter="B", phase="B", turn="H", phases="4s",
  gold="I", bexp="I", army_name="48s", state_bytes="8s", time="Q", elapsed="Q",
  profit="I", loss="I", exp="H", score="H", skills="32s", cursors="8s",
  options="12s", event_flags="12s", log="320s", map_name="24s", reserved="8s")
MDST = Record(">", state="32s")
UNIT = Record(">", person="H", job="H", faction="B", previous="B", next="B", link="B",
  mode="B", level="B", experience="B", gauge="B", state="B", x="B", y="B",
  flags="4s", status="4s", hp="B", status_a="B", status_b="B", gains="8b",
  growth="8s", skills="16s", items="32s", ranks="8s", counters="14s",
  support="10s", ai="6s", ai_flags="I", ai_counters="4s", allegiance="B",
  model="H", reserved="4s")
ITEM_SLOT = Struct(">HBB")
U16 = Struct(">H")
U32 = Struct(">I")

# fn_8001ad20, fn_8001a6ec, fn_8001a0cc and fn_8010832c read these disc records
MODULE = Record(">", length="I", body="I", relocations="I", symbols="I", extra="I", unused="12s")
MODULE_SYMBOL = Struct(">II")
PACK = Record(">", magic="4s", entries="H", unused="H")
PACK_ENTRY = Struct(">4I")
PERSON = Record(">", name="I", display="I", help="I", face="I", job="I", group="I",
  ranks="I", skills="3I", models="2I", body="2H", gauge="B", limit="B", level="B",
  reserved="2s", bases="8b", growth="8B", growth_state="8s", padding="3s")
JOB = Record(">", name="I", display="I", help="I", next="I", innate_weapon="I", ranks="I",
  skills="5I", attributes="3I", other="I", unused="8s", bases="8b", caps="8B",
  growth="8s", enemy_growth="8s")
ITEM = Record(">", name="I", display="I", extra="I", type="I", subtype="I", rank="I",
  flags="6I", attributes="2I", extra_names="2I", price="H", uses="B", power="B",
  combat="7s", bonuses="10b", growth="8b", effect="B", padding="2s")
CHAPTER = Record(">", title="I", map="I", script="I", other="84s")
SKILL = Record(">", name="I", other="36s")
EDUCATION_SKILL = Record(">", name="I", text="20s", id="B", flags="B", cost="B",
  required_count="B", any_count="B", reserved="3s", required="I", any="I")
SUPPORT_TABLE = Record(">", person="I", count="I")
SUPPORT_ENTRY = Record(">", partner="I", thresholds="3B", padding="B")
DISPOS = Record(">", person="I", job="I", unused="I", items="8I", skills="5I",
  reserved="3s", stats="8b", gauge="B", ai="4I", x="b", y="b", dx="b", dy="b",
  level="B", faction="B", flags="B", allegiance="B", item_flags="8B")
CMB_HEADER = Struct("<4s20sIIHHII")
CMB_FUNCTION = Struct("<IIIbbbBhh")
CMB_SLOT = Struct("<I")
SUSPEND_SIZE = 3 * CARD_BLOCK
SUSPEND_STARTS = (GCI.size + 0x1A000, GCI.size + 0x20000)
OP_WIDTH = {**{i: 1 if i % 2 else 2 for i in range(1, 0x19)},
  0x19: 1, 0x1A: 2, 0x1B: 4, 0x1C: 1, 0x1D: 2, 0x1E: 4, 0x37: 1, 0x38: 3,
  0x3A: 2, 0x3B: 2, 0x3C: 2, 0x3D: 2, 0x3E: 2, 0x40: 4, 0x41: 1}

# bytecode call sites in story order. arguments and disposition records are read at runtime.
RECRUIT_SITES = {
  1: (0xCCB, 0x1806, 0x1C93),
  2: (0x1305,),
  3: (0x14D9,),
  4: (0x11F9,),
  5: (0x1ED6, 0x205A),
  7: (0x1FC7, 0x1FD1, 0x264A),
  9: (0x1ED3, 0x1EDD),
  10: (0x20A8, 0x211F, 0x2299, 0x22A3),
  11: (0x1EAB, 0x1EBE),
  17: (0x1598,),
  19: (0x2026, 0x2206, 0x27C6),
  24: (0x1BED,),
  25: (0x2535, 0x2A1A, 0x3732),
  27: (0x14E0,),
  29: (0x13C3,),
  30: (0x1A53,),
}
UNIT_LOOKUP_SITES = {
  (1, 0x1806): 0x1781,
  (1, 0x1C93): 0x1C7F,
  (5, 0x1ED6): 0x1E9D,
  (7, 0x264A): 0x25EB,
  (19, 0x2026): 0x2011,
  (19, 0x27C6): 0x27BC,
  (29, 0x13C3): 0x139C,
}
PERSISTENT_SET_SITES = {1: (0x105B,), 25: (0x39A1,)}
CONVOY_SITES = {9: ((0x1E9B, 0x1EA8), (0x1EBC, 0x1EC9))}
ENGINE_GLOBAL_FLAG_COUNT = 8
RANK_VALUES = {"S": 251, "A": 181, "B": 121, "C": 71, "D": 31, "E": 1, "-": 0, "*": 0}
# the member widths of each of the four option bytes, in declaration order. the game keeps the first member in the top bits
OPTIONS_BITS = ((2, 1, 2, 1, 1, 1), (2, 1, 1, 2, 1, 1), (1, 1, 1, 1, 2, 1, 1), (1, 1, 1, 1, 1, 3))
# the option bytes of the fresh template card. a port before bo1 kept them in the msvc bit order (first member in the lowest
# bit), the port now saves the bytes the game does
TEMPLATE_OPTIONS_OLD = bytes.fromhex("080098001440000064640300")
# the sc1 fixture: every word and halfword of a card that is not a plain byte, with bytes that differ in both orders
SC1_VARS = Struct(">8h").pack(0, 0, 0, 0, 0, 0, 0x0A0B, 0x0102)
SC1_SETS = Struct(">8I").pack(0x01020304, 0x05060708, 0x090A0B0C, 0x0D0E0F10, 0x11121314, 0x15161718, 0x191A1B1C, 0x1D1E1F20)
SC1_LOG = (Struct(">BbHI").pack(1, 2, 0x0102, 0x01020304) + Struct(">BbHI").pack(2, -1, 0x0A0B, 0x0A0B0C0D)).ljust(320, b"\0")
SC1_SYS_SKILLS = (0x21222324, 0x25262728, 0x292A2B2C, 0x2D2E2F30)
SC1_SYS_FLAGS = 0x0105
SC1_EVENT = bytes((2, 1, 9, 0, 0, 0, 0, 0))

# the bo1 fixture: the defaults the game starts with and MODE 1, TUTORIAL 1, in the native bit order
BO1_OPTIONS = bytes.fromhex("480215001440000064640300")
# the status counters of the bo1 fixture's lead unit: only e is set (5), counters a to d, f and g tick when the player phase
# starts. a is the top three bits of the first halfword and e the bottom three, so the bytes are 00 05 00 00
BO1_STATUS = bytes((0x00, 0x05, 0x00, 0x00))


def cstring(DATA, OFFSET):
  END = DATA.index(0, OFFSET)
  return DATA[OFFSET:END].decode("cp932", errors="surrogateescape")


def unpack_archive(DATA):
  if DATA[0] != 0x10:
    raise ValueError("disposition archive lacks a type-10 header")
  SIZE = int.from_bytes(DATA[1:4], "little")
  OUT = bytearray()
  OFFSET = 4
  while len(OUT) < SIZE:
    FLAGS = DATA[OFFSET]
    OFFSET += 1
    for i in range(8):
      if len(OUT) == SIZE:
        break
      if FLAGS & (128 >> i):
        HIGH, LOW = DATA[OFFSET:OFFSET + 2]
        OFFSET += 2
        DISTANCE = ((HIGH & 15) << 8) + LOW + 1
        COUNT = (HIGH >> 4) + 3
        if DISTANCE > len(OUT) or COUNT > SIZE - len(OUT):
          raise ValueError("invalid disposition archive back-reference")
        for _ in range(COUNT):
          OUT.append(OUT[-DISTANCE])
      else:
        OUT.append(DATA[OFFSET])
        OFFSET += 1
  if PACK.get(OUT, "magic") != b"pack":
    raise ValueError("disposition archive lacks a pack table")
  for i in range(PACK.get(OUT, "entries")):
    _, NAME, START, LENGTH = PACK_ENTRY.unpack_from(OUT, PACK.size + i * PACK_ENTRY.size)
    yield cstring(OUT, NAME), OUT[START:START + LENGTH]


class Module:
  def __init__(self, DATA):
    self.data = DATA
    END_BODY = MODULE.size + (MODULE.get(DATA, "body") & ~3)
    END_REL = END_BODY + MODULE.get(DATA, "relocations") * U32.size
    END_SYM = END_REL + MODULE.get(DATA, "symbols") * MODULE_SYMBOL.size
    START_NAMES = END_SYM + MODULE.get(DATA, "extra") * MODULE_SYMBOL.size
    if START_NAMES > len(DATA) or MODULE.get(DATA, "length") != len(DATA):
      raise ValueError("invalid disc module tables")
    self.relocations = {MODULE.size + (VALUE & ~3)
      for VALUE, in U32.iter_unpack(DATA[END_BODY:END_REL])}
    self.symbols = {cstring(DATA, START_NAMES + NAME): MODULE.size + (VALUE & ~3)
      for VALUE, NAME in MODULE_SYMBOL.iter_unpack(DATA[END_REL:END_SYM])}

  def strings(self, LAYOUT, FIELD, BASE):
    VALUES = LAYOUT.get(self.data, FIELD, BASE)
    if not isinstance(VALUES, tuple):
      VALUES = (VALUES,)
    OFFSET = BASE + LAYOUT.offset(FIELD)
    return tuple(cstring(self.data, MODULE.size + VALUE) if OFFSET + i * U32.size in self.relocations else None
      for i, VALUE in enumerate(VALUES))

  def entries(self, NAME, LAYOUT):
    START = self.symbols[NAME]
    COUNT, = U32.unpack_from(self.data, START)
    return range(START + U32.size, START + U32.size + COUNT * LAYOUT.size, LAYOUT.size)


def script_functions(DATA):
  MAGIC, _, _, _, _, _, BASE, TABLE = CMB_HEADER.unpack_from(DATA)
  if MAGIC != b"cmb\0":
    raise ValueError("invalid chapter script header")
  OFFSETS = []
  while OFFSET := CMB_SLOT.unpack_from(DATA, TABLE)[0]:
    OFFSETS.append(OFFSET)
    TABLE += CMB_SLOT.size
  return BASE, OFFSETS


def script_calls(DATA):
  BASE, OFFSETS = script_functions(DATA)
  BOUNDS = sorted(set(OFFSETS + [CMB_FUNCTION.unpack_from(DATA, OFFSET)[1] for OFFSET in OFFSETS] + [len(DATA)]))
  for OFFSET in OFFSETS:
    _, PC, *_ = CMB_FUNCTION.unpack_from(DATA, OFFSET)
    END = next((BOUND for BOUND in BOUNDS if BOUND > PC), PC)
    LITERALS = []
    while PC < END:
      START = PC
      OPCODE = DATA[PC]
      PC += 1
      WIDTH = OP_WIDTH.get(OPCODE, 0)
      OPERAND = DATA[PC:PC + WIDTH]
      PC += WIDTH
      if OPCODE in (0x1C, 0x1D, 0x1E):
        LITERALS.append(cstring(DATA, BASE + int.from_bytes(OPERAND, "big", signed=True)))
        continue
      if OPCODE in (0x19, 0x1A, 0x1B):
        LITERALS.append(int.from_bytes(OPERAND, "big", signed=True))
        continue
      if OPCODE == 0x38:
        NAME = cstring(DATA, BASE + int.from_bytes(OPERAND[:2], "big", signed=True))
        COUNT = OPERAND[2]
        yield START, NAME, tuple(LITERALS[-COUNT:]) if COUNT else ()
      LITERALS.clear()
      if OPCODE == 0:
        break


@dataclass
class Recruit:
  name: str
  module: Module
  offset: int
  chapter: int
  site: int
  mode: int
  faction: int = 5
  replacement: str | None = None
  additional_items: tuple[str, ...] = ()
  promoted: bool = False
  convoy_at: tuple[int, int] | None = None


class GameData:
  def __init__(self, ISO, WORK):
    self.iso = ISO
    self.work = WORK
    self.extract("sys/main.dol", "files/FE8Data.bin", "files/Scripts")
    HASH = re.search(r"^hash:\s*([0-9a-f]{40})\s*$", CONFIG.read_text(), re.M)
    DOL_PATH = WORK / "main.dol"
    if HASH is None or hashlib.sha1(DOL_PATH.read_bytes()).hexdigest() != HASH[1]:
      raise ValueError("ISO main.dol does not match the GFEP01 build SHA-1")
    self.dol = Dol(DOL_PATH)
    ITEM_STRINGS = self.dol.read(0x80271598, 0x4D0)
    self.item_types = {cstring(ITEM_STRINGS, OFFSET): i for i, OFFSET in enumerate(
      (0x490, 0x496, 0x49C, 0x4A0, 0x4A4, 0x4AA, 0x4B2, 0x4B7, 0x4BB, 0x1A0, 0x4C1, 0x4C6))}
    self.db = Module((WORK / "FE8Data.bin").read_bytes())
    self.chapters = [(self.db.strings(CHAPTER, "map", ROW)[0], self.db.strings(CHAPTER, "script", ROW)[0])
      for i, ROW in enumerate(list(self.db.entries("ChapterData", CHAPTER))[1:], 1)
      if self.db.strings(CHAPTER, "title", ROW)[0] and self.db.strings(CHAPTER, "script", ROW)[0] == f"C{i:02}"]
    self.groups = {}
    self.map_archives = set()
    self.scripts = {}
    self.people = self.index("PersonData", PERSON)
    self.jobs = self.index("JobData", JOB)
    self.items = self.index("ItemData", ITEM)
    self.skills = {self.db.strings(SKILL, "name", OFFSET)[0]: i
      for i, OFFSET in enumerate(self.db.entries("SkillData", SKILL))}
    STARTUP = self.calls("startup")
    self.global_flags = {ARGS[0]: ENGINE_GLOBAL_FLAG_COUNT + i for i, ARGS in enumerate(
      ARGS for _, (FN, ARGS) in STARTUP.items() if FN == "global")}

  def extract(self, *NAMES):
    run_dtk("vfs", "cp", "-q", *(f"{self.iso}:{NAME}" for NAME in NAMES), self.work)

  def index(self, NAME, LAYOUT):
    return {self.db.strings(LAYOUT, "name", OFFSET)[0]: (i, OFFSET)
      for i, OFFSET in enumerate(self.db.entries(NAME, LAYOUT), 1)}

  def calls(self, SCRIPT):
    if SCRIPT not in self.scripts:
      DATA = (self.work / (SCRIPT + ".cmb")).read_bytes()
      self.scripts[SCRIPT] = {SITE: (FN, ARGS) for SITE, FN, ARGS in script_calls(DATA)}
    return self.scripts[SCRIPT]

  def action_events(self, CHAPTER, TYPE, *STRINGS):
    SCRIPT = self.chapters[CHAPTER - 1][1]
    DATA = (self.work / (SCRIPT + ".cmb")).read_bytes()
    BASE, OFFSETS = script_functions(DATA)
    for OFFSET in OFFSETS:
      _, _, _, KIND, _, COUNT, _, _, _ = CMB_FUNCTION.unpack_from(DATA, OFFSET)
      if KIND != TYPE:
        continue
      ARGS = Struct("<" + "H" * COUNT).unpack_from(DATA, OFFSET + CMB_FUNCTION.size)
      yield tuple(cstring(DATA, BASE + VALUE) if i in STRINGS else VALUE for i, VALUE in enumerate(ARGS))

  def ready_support(self, ROSTER, PAIR=None):
    START = self.db.symbols["RelianceData"]
    COUNT, = U32.unpack_from(self.db.data, START)
    OFFSET = START + U32.size
    PARTNERS = {}
    for _ in range(COUNT):
      PERSON_NAME, = self.db.strings(SUPPORT_TABLE, "person", OFFSET)
      SLOTS = SUPPORT_TABLE.get(self.db.data, "count", OFFSET)
      OFFSET += SUPPORT_TABLE.size
      ENTRIES = {}
      for i in range(SLOTS):
        NAME, = self.db.strings(SUPPORT_ENTRY, "partner", OFFSET)
        THRESHOLD, *_ = SUPPORT_ENTRY.get(self.db.data, "thresholds", OFFSET)
        if NAME is not None:
          ENTRIES[NAME] = i, THRESHOLD
        OFFSET += SUPPORT_ENTRY.size
      PARTNERS[PERSON_NAME] = ENTRIES
    NAMES = [ENTRY.name for ENTRY in ROSTER if ENTRY.faction in (0, 5) and (PAIR is None or ENTRY.name in PAIR)]
    WIDTH = UNIT.fields["support"][1].size
    for i, FIRST in enumerate(NAMES):
      for SECOND in NAMES[i + 1:]:
        A = PARTNERS.get(FIRST, {}).get(SECOND)
        B = PARTNERS.get(SECOND, {}).get(FIRST)
        if A and B and A[0] < WIDTH and B[0] < WIDTH and 0 < A[1] == B[1] < 255:
          return {FIRST: A, SECOND: B}
    raise ValueError("the roster has no mutual support pair with a shared first threshold")

  def archive(self, MAP):
    if MAP in self.map_archives:
      return
    self.map_archives.add(MAP)
    PATH = self.work / (MAP + ".cmp")
    run_dtk("vfs", "cp", "-q", f"{self.iso}:files/zmap/{MAP}/dispos.cmp", PATH)
    for NAME, DATA in unpack_archive(PATH.read_bytes()):
      if not NAME.startswith("dispos_"):
        continue
      MOD = Module(DATA)
      for GROUP, OFFSET in MOD.symbols.items():
        if MOD.data[OFFSET + 1] in (2, 3, 4):
          COUNT = MOD.data[OFFSET]
          START = OFFSET + (8 if MOD.data[OFFSET + 1] == 3 else 4)
          MODE = MOD.data[OFFSET + 3] if MOD.data[OFFSET + 1] in (3, 4) else 0
          self.groups[GROUP] = (MOD, MODE, range(START, START + COUNT * DISPOS.size, DISPOS.size))

  def group(self, NAME):
    MAP = re.match(r"^(always|bmap\d\d(?:_\d)?)(?:_|$)", NAME)
    if MAP is None:
      raise ValueError(f"unknown disposition path for {NAME}")
    OPTIONS = [MAP[1]]
    if re.match(r"^bmap\d\d_\d$", MAP[1]):
      OPTIONS.append(MAP[1][:6])
    for MAP_NAME in OPTIONS:
      if NAME in self.groups:
        break
      self.archive(MAP_NAME)
    return self.groups[NAME]

  def convoy_transfers(self, CHAPTER):
    for TARGET, DEPOSIT in CONVOY_SITES.get(CHAPTER, ()):
      CALLS = self.calls(self.chapters[CHAPTER - 1][1])
      LOOKUP, (PERSON_KEY,) = CALLS[TARGET]
      TRANSFER, _ = CALLS[DEPOSIT]
      if LOOKUP != "UnitGetByPID" or TRANSFER != "UnitPutToWarehouse":
        raise ValueError(f"chapter {CHAPTER} convoy transfer has changed")
      yield DEPOSIT, PERSON_KEY

  def class_changes(self, CHAPTER):
    # units the chapter's own opening promotes, so the map shows them in a later class than the save
    CALLS = self.calls(self.chapters[CHAPTER - 1][1])
    for SITE in RECRUIT_SITES.get(CHAPTER, ()):
      FN, _ = CALLS[SITE]
      if FN != "UnitClassChange":
        continue
      LOOKUP, PID_ARGS = CALLS[UNIT_LOOKUP_SITES[CHAPTER, SITE]]
      if LOOKUP != "UnitGetByPID" or len(PID_ARGS) != 1:
        raise ValueError("expected the event's stored unit target")
      yield PID_ARGS[0]

  def roster(self, CHAPTER, DIFFICULTY):
    ROSTER = {}
    for i in range(1, CHAPTER):
      _, SCRIPT = self.chapters[i - 1]
      CALLS = self.calls(SCRIPT)
      PLACED = {}
      for SITE in RECRUIT_SITES.get(i, ()):
        FN, ARGS = CALLS[SITE]
        if FN in ("UnitTransferToForceByPID", "UnitTransferToForce"):
          if FN == "UnitTransferToForce":
            LOOKUP, PID_ARGS = CALLS[0x3722]
            if LOOKUP != "UnitCheckExistsByPID2":
              raise ValueError("expected the stored unit in the chapter 25 exit event")
            PID, = PID_ARGS
            FACTION = 0
          else:
            PID, FACTION = ARGS
          if PID in ROSTER:
            ROSTER[PID].faction = 5 if FACTION == 0 else FACTION
          elif FACTION in (0, 5):
            ROSTER[PID] = PLACED[PID]
          continue
        if FN in ("UnitAddItem", "UnitGetItemShowing", "UnitGetItemShowingSub", "UnitClassChange"):
          LOOKUP, PID_ARGS = CALLS[UNIT_LOOKUP_SITES[i, SITE]]
          if LOOKUP != "UnitGetByPID" or len(PID_ARGS) != 1:
            raise ValueError("expected the event's stored unit target")
          ENTRY = ROSTER[PID_ARGS[0]]
          if FN == "UnitClassChange":
            ENTRY.promoted = True
          elif (i, SITE) == (1, 0x1C93):
            ENTRY.replacement = ARGS[-1]
          else:
            ENTRY.additional_items += (ARGS[-1],)
          continue
        if "Dispos" not in FN and FN != "Join":
          raise ValueError(f"unknown roster operation {FN} at {SCRIPT}:{SITE:x}")
        GROUP = ARGS[0]
        if FN.endswith("SetMode"):
          GROUP = ARGS[0 if DIFFICULTY == 3 else DIFFICULTY]
        if FN == "InstantDisposRank":
          GROUP += "_" + "nhm"[min(DIFFICULTY, 2)]
        MOD, MODE, ROWS = self.group(GROUP)
        for OFFSET in ROWS:
          PID, = MOD.strings(DISPOS, "person", OFFSET)
          FACTION = DISPOS.get(MOD.data, "faction", OFFSET)
          ENTRY = Recruit(PID, MOD, OFFSET, i, SITE, MODE)
          PLACED[PID] = ENTRY
          if (FN == "Join" or FACTION in (0, 5)) and PID in self.people and PID not in ROSTER:
            ROSTER[PID] = ENTRY
      for SITE, PID in self.convoy_transfers(i):
        ROSTER[PID].convoy_at = (i, SITE)
    return tuple(ROSTER.values())

  def flags(self, CHAPTER, TEMPLATE):
    FLAGS = bytearray(TEMPLATE)
    for i in range(1, CHAPTER):
      _, SCRIPT = self.chapters[i - 1]
      CALLS = self.calls(SCRIPT)
      for SITE in PERSISTENT_SET_SITES.get(i, ()):
        FN, (NAME,) = CALLS[SITE]
        if FN != "set":
          raise ValueError(f"expected a global flag assignment at {SCRIPT}:{SITE:x}")
        BIT = self.global_flags[NAME]
        FLAGS[BIT // 8] |= 1 << (BIT % 8)
    return bytes(FLAGS)


class GrowthRng:
  def __init__(self, DOL, SEED):
    TABLE = Struct(">8H").unpack(DOL.read(0x80270AA8, 16))
    START = SEED % 7
    self.words = tuple(TABLE[(START + i) & 7] for i in range(3))
    for _ in range(SEED % 23):
      self.next()

  def next(self):
    A, B, C = self.words
    VALUE = (((B << 11) + (A >> 5)) ^ ((C << 1) + (B >> 15))) & 65535
    self.words = VALUE, A, B
    return VALUE

  def check(self, CHANCE):
    return self.next() * 100 // 65536 < CHANCE


def player_level(RNG, LEVEL, TARGET, GROWTH, BASES, CAPS, GAINS, DOUBLE):
  # fn_8003539c and fn_800342d0, random growth mode
  while LEVEL < TARGET:
    for i, RATE in enumerate(GROWTH):
      GUARANTEED = min(max(RATE // 100, 0), 2)
      REMAINDER = RATE - 100 * GUARANTEED
      GAIN = GUARANTEED + (RNG.check(REMAINDER) or (DOUBLE and RNG.check(REMAINDER)))
      BEFORE = min(CAPS[i], max(0, BASES[i] + GAINS[i]))
      GAINS[i] += min(GAIN, CAPS[i] - BEFORE)
    LEVEL += 1
  return LEVEL


def unit_inventory(GAME, ENTRY, JOB_ROW, SKILLS, RANKS):
  MOD, ROW = ENTRY.module, ENTRY.offset
  DB = GAME.db
  FLAGS = DISPOS.get(MOD.data, "item_flags", ROW)
  NAMES = MOD.strings(DISPOS, "items", ROW)
  if ENTRY.replacement:
    NAMES = (ENTRY.replacement,) + NAMES[1:]
  if 8 in SKILLS:
    WEAPON, = DB.strings(JOB, "innate_weapon", JOB_ROW)
    if WEAPON is None:
      OTHER, = DB.strings(JOB, "next", JOB_ROW)
      _, OTHER_ROW = GAME.jobs[OTHER]
      WEAPON, = DB.strings(JOB, "innate_weapon", OTHER_ROW)
    NAMES = (WEAPON, None, None, None) + NAMES[4:]
    FLAGS = (0, 0, 0, 0) + FLAGS[4:]
  NAMES += ENTRY.additional_items
  FLAGS += (0,) * len(ENTRY.additional_items)
  INVENTORY = bytearray(UNIT.fields["items"][1].size)
  ITEMS = []
  COUNTS = [0, 0]
  EQUIPPED = [None, None]
  for NAME, ITEM_FLAG in zip(NAMES, FLAGS):
    if not NAME:
      continue
    IID, OFFSET = GAME.items[NAME]
    TYPE_NAME, = DB.strings(ITEM, "type", OFFSET)
    RANK_NAME, = DB.strings(ITEM, "rank", OFFSET)
    KIND = GAME.item_types.get(TYPE_NAME, 0)
    WEAPON = KIND < 7 or (KIND == 7 and ITEM.get(DB.data, "power", OFFSET))
    BANK = int(KIND >= 10)
    if COUNTS[BANK] == 4:
      continue
    INDEX = BANK * 4 + COUNTS[BANK]
    COUNTS[BANK] += 1
    BASE_FLAGS = 0x40 if ITEM_FLAG & 1 else 0
    CAN_USE = WEAPON and max(1, RANK_VALUES.get(RANK_NAME, 0)) <= RANKS[KIND]
    CAN_EQUIP = CAN_USE or (8 in SKILLS and INDEX == 0) or KIND == 11
    if CAN_EQUIP and EQUIPPED[BANK] is None:
      EQUIPPED[BANK] = OFFSET
      BASE_FLAGS |= 0x80
    ITEM_SLOT.pack_into(INVENTORY, INDEX * ITEM_SLOT.size, IID, ITEM.get(DB.data, "uses", OFFSET), BASE_FLAGS)
    ITEMS.append(NAME)
  return INVENTORY, ITEMS, EQUIPPED


def make_unit(GAME, ENTRY, PREVIOUS, NEXT, INDEX, TARGET, RNG):
  MOD, ROW = ENTRY.module, ENTRY.offset
  DB = GAME.db
  PID, P = GAME.people[ENTRY.name]
  JOB_NAME, = MOD.strings(DISPOS, "job", ROW)
  if not JOB_NAME:
    JOB_NAME, = DB.strings(PERSON, "job", P)
  if ENTRY.promoted:
    _, OLD_JOB = GAME.jobs[JOB_NAME]
    JOB_NAME, = DB.strings(JOB, "next", OLD_JOB)
  JID, J = GAME.jobs[JOB_NAME]
  SKILL_NAMES = set(DB.strings(PERSON, "skills", P) + DB.strings(JOB, "skills", J) + MOD.strings(DISPOS, "skills", ROW))
  if "/F" in JOB_NAME:
    SKILL_NAMES.add("SID_FEMALE")
  SKILLS = {GAME.skills[NAME] for NAME in SKILL_NAMES if NAME in GAME.skills}
  if 3 not in SKILLS:
    SKILLS.add(0x44)
  SKILL_WORDS = tuple(sum(1 << (SKILL % 32) for SKILL in SKILLS if SKILL // 32 == i) for i in range(4))
  JOB_RANKS, = DB.strings(JOB, "ranks", J)
  PERSON_RANKS, = DB.strings(PERSON, "ranks", P)
  RANK = bytearray(RANK_VALUES[CLS] for CLS in JOB_RANKS)
  for j, RANK_TYPE in enumerate((0, 1, 2, 3, 7), 0x24):
    if j in SKILLS:
      RANK[RANK_TYPE] = max(1, RANK[RANK_TYPE])
  for i, PER in enumerate(PERSON_RANKS):
    if RANK[i] and PER not in "-*":
      RANK[i] = max(RANK[i], RANK_VALUES[PER]) if ENTRY.promoted else RANK_VALUES[PER]
  INVENTORY, ITEMS, EQUIPPED = unit_inventory(GAME, ENTRY, J, SKILLS, RANK)
  BASES = tuple(X + Y for X, Y in zip(PERSON.get(DB.data, "bases", P), JOB.get(DB.data, "bases", J)))
  GAINS = list(DISPOS.get(MOD.data, "stats", ROW))
  CAPS = list(JOB.get(DB.data, "caps", J))
  CAPS[5] = 40
  GROWTH_STATE = PERSON.get(DB.data, "growth_state", P)
  if ENTRY.promoted:
    GROWTH_STATE = bytes(VALUE // 2 for VALUE in GROWTH_STATE)
  LEVEL = 1 if ENTRY.promoted else PERSON.get(DB.data, "level", P)
  if TARGET is not None and 0x4E not in SKILLS:
    RATES = PERSON.get(DB.data, "growth", P)
    if EQUIPPED[1] is not None:
      RATES = tuple(A + B for A, B in zip(RATES, ITEM.get(DB.data, "growth", EQUIPPED[1])))
    LEVEL = player_level(RNG, LEVEL, TARGET, RATES, BASES, CAPS, GAINS, 0x4B in SKILLS)
  if 0x4E in SKILLS:
    LEVEL = 1 if 2 in SKILLS else 10
  GAUGE = DISPOS.get(MOD.data, "gauge", ROW)
  if not 0 < GAUGE < 20:
    GAUGE = (20 if 9 in SKILLS else PERSON.get(DB.data, "gauge", P)) if 8 in SKILLS else 0
  HP = min(CAPS[0], max(0, BASES[0] + GAINS[0]))
  HP += sum(ITEM.get(DB.data, "bonuses", ITEM_ROW)[0] for ITEM_ROW in EQUIPPED if ITEM_ROW is not None)
  DEPOSIT = []
  if ENTRY.convoy_at is not None:
    DEPOSIT = [(IID, USES, FLAGS & ~0x80) for IID, USES, FLAGS in ITEM_SLOT.iter_unpack(INVENTORY) if IID]
    INVENTORY = bytes(len(INVENTORY))
    ITEMS = []
  FLAGS = DISPOS.get(MOD.data, "flags", ROW)
  FLAGS2 = sum(VALUE for BIT, VALUE in ((2, 0x2000000), (0x10, 0x10000000), (0x20, 0x20000000), (0x40, 0x20000)) if FLAGS & BIT)
  NATIVE_U32 = Struct(NATIVE + "I")
  VALUES = dict(person=PID, job=JID, faction=ENTRY.faction, previous=PREVIOUS, next=NEXT,
    mode=ENTRY.mode, level=LEVEL, experience=0, gauge=GAUGE,
    x=INDEX % 16 * 4 + 1, y=INDEX // 16 * 4 + 65, gains=tuple(GAINS), growth=GROWTH_STATE,
    hp=HP, flags=NATIVE_U32.pack(0x80000 | (0x100 if FLAGS & 4 else 0)),
    skills=Struct(NATIVE + "4I").pack(*SKILL_WORDS), items=bytes(INVENTORY), ranks=bytes(RANK),
    ai_flags=FLAGS2, allegiance=DISPOS.get(MOD.data, "allegiance", ROW))
  DATA = bytearray(UNIT.size)
  for NAME, VALUE in VALUES.items():
    UNIT.put(DATA, NAME, VALUE)
  return bytes(DATA), dict(person=ENTRY.name, person_index=PID, job=JOB_NAME, job_index=JID,
    level=LEVEL, hp=HP, stats=[min(CAP, max(0, BASE + GAIN)) for BASE, GAIN, CAP in zip(BASES, GAINS, CAPS)],
    items=ITEMS, slots=[list(SLOT) for SLOT in ITEM_SLOT.iter_unpack(INVENTORY) if SLOT[0]],
    faction=ENTRY.faction, recruited_in=ENTRY.chapter, script_offset=hex(ENTRY.site)), DEPOSIT


def game_slot(CARD, ORDER=NATIVE):
  if GCI.get(CARD, "game") != b"GFEP01" or GCI.get(CARD, "name").split(b"\0", 1)[0] != b"FIREEMBLEM8":
    raise ValueError("expected a GFEP01 FIREEMBLEM8 GCI")
  if GCI.get(CARD, "blocks") != CARD_BLOCKS or len(CARD) != GCI.size + CARD_BLOCKS * CARD_BLOCK:
    raise ValueError("invalid GCI block count or size")
  HEADER = HEADERS[ORDER]
  STARTS = [GCI.size + CARD_BLOCK + SLOT_SIZE * i for i in range(NORMAL_SLOTS)]
  FOUND = [START for START in STARTS if HEADER.get(CARD, "magic", START) == 0x46453858]
  if len(FOUND) != 1:
    raise ValueError("expected one complete game save slot")
  START = FOUND[0]
  SLOT = CARD[START:START + SLOT_SIZE]
  if HEADER.get(SLOT, "version") != 0x20050801 or HEADER.get(SLOT, "size") != SLOT_SIZE:
    raise ValueError("invalid game save version or size")
  SYS_OFFSET = HEADER.size
  if (SYSTEM[ORDER].get(SLOT, "magic", SYS_OFFSET), SYSTEM[ORDER].get(SLOT, "version", SYS_OFFSET)) != (0x53595346, 0x20050201):
    raise ValueError("invalid save system record")
  if HEADER.get(SLOT, "crc") != crc32(SLOT[SYS_OFFSET:]):
    raise ValueError("invalid game save checksum")
  return START, SLOT


def stream_offsets(SLOT, ORDER=NATIVE):
  BM_START = HEADERS[ORDER].size + SYSTEM[ORDER].size
  MD_START = BM_START + 4 + BMST.size
  UN_START = MD_START + 4 + MDST.size
  for OFFSET, TAG in ((BM_START, b"BMST"), (MD_START, b"MDST"), (UN_START, b"UNIP")):
    if SLOT[OFFSET:OFFSET + len(TAG)] != TAG:
      raise ValueError(f"missing {TAG.decode()} stream record")
  return BM_START + 4, UN_START + 4


def inspect_units(SLOT, ORDER=NATIVE):
  _, CURSOR = stream_offsets(SLOT, ORDER)
  RECORDS = []
  for i in range(1, UNIT_SLOTS + 1):
    PID, = U16.unpack_from(SLOT, CURSOR)
    if PID:
      FIELDS = ("person", "job", "faction", "previous", "next", "level", "hp", "items")
      RECORDS.append({"slot": i, **{NAME: UNIT.get(SLOT, NAME, CURSOR) for NAME in FIELDS}})
      CURSOR += UNIT.size
    else:
      CURSOR += U16.size
  if SLOT[CURSOR:CURSOR + 4] != b"SOKO":
    raise ValueError("unit stream does not end at SOKO")
  return RECORDS, CURSOR


def convoy_slots(SLOT, TAG):
  # fn_800c39bc writes 200 fixed-width item records before the forge table
  START = TAG + 4
  END = START + CONVOY_SLOTS * ITEM_SLOT.size
  if SLOT[END:END + 4] != b"FWEP":
    raise ValueError("convoy stream does not end at FWEP")
  return list(ITEM_SLOT.iter_unpack(SLOT[START:END])), END


def options_from_msvc_order(OPTIONS):
  # the first four bytes with each byte's members moved from the lowest bit up to the top bit down
  OUT = bytearray(OPTIONS)
  for i, WIDTHS in enumerate(OPTIONS_BITS):
    OFFSET = 0
    VALUE = 0
    for WIDTH in WIDTHS:
      FIELD = OPTIONS[i] >> OFFSET & ((1 << WIDTH) - 1)
      OFFSET += WIDTH
      VALUE |= FIELD << (8 - OFFSET)
    OUT[i] = VALUE
  return bytes(OUT)


def swap_words(DATA, OFFSET, COUNT, SIZE):
  # reverse each SIZE-byte unit of COUNT units in place
  for i in range(COUNT):
    START = OFFSET + i * SIZE
    DATA[START:START + SIZE] = DATA[START:START + SIZE][::-1]


def upgrade_slot(SLOT):
  # a slot an earlier port wrote holds host-order words in the block header, the system record and the stream fields
  # that the game copies as raw native bytes. returns True when the slot was a game save
  LE, BE = HEADERS["<"], HEADERS[NATIVE]
  SYS_OFFSET = LE.size
  SYS_LE, SYS_BE = SYSTEM["<"], SYSTEM[NATIVE]
  VALID = LE.get(SLOT, "magic") == 0x46453858 and LE.get(SLOT, "version") == 0x20050801
  if SYS_LE.get(SLOT, "magic", SYS_OFFSET) == 0x53595346:
    for NAME in SYS_LE.fields:
      SYS_BE.put(SLOT, NAME, SYS_LE.get(SLOT, NAME, SYS_OFFSET), SYS_OFFSET)
  for NAME in ("magic", "version", "serial", "size", "crc", "time"):
    BE.put(SLOT, NAME, LE.get(SLOT, NAME))
  if not VALID:
    return False
  BM, CURSOR = stream_offsets(SLOT)
  # the script variables, the two bit sets and the event log in the BMST record
  swap_words(SLOT, BM + BMST.offset("state"), 8, 2)
  swap_words(SLOT, BM + BMST.offset("skills"), 8, 4)
  for i in range(40):
    swap_words(SLOT, BM + BMST.offset("log") + i * 8 + 2, 1, 2)
    swap_words(SLOT, BM + BMST.offset("log") + i * 8 + 4, 1, 4)
  OPTIONS = BMST.get(SLOT, "options", BM)
  if OPTIONS == TEMPLATE_OPTIONS_OLD:
    BMST.put(SLOT, "options", options_from_msvc_order(OPTIONS), BM)
  for i in range(UNIT_SLOTS):
    if U16.unpack_from(SLOT, CURSOR)[0]:
      swap_words(SLOT, CURSOR + UNIT.offset("flags"), 1, 4)
      swap_words(SLOT, CURSOR + UNIT.offset("skills"), 4, 4)
      CURSOR += UNIT.size
    else:
      CURSOR += U16.size
  if SLOT[CURSOR:CURSOR + 4] != b"SOKO":
    raise ValueError("unit stream does not end at SOKO")
  _, END = convoy_slots(SLOT, CURSOR)
  EV = END + 4 + 0x480
  if SLOT[EV:EV + 4] != b"T  T":
    raise ValueError("forge table does not end at T  T")
  swap_words(SLOT, EV + 4 + 0x200, 1, 4)
  BE.put(SLOT, "crc", crc32(SLOT[BE.size:BE.get(SLOT, "size")]))
  return True


def card_slots(CARD):
  # the game saves of a card: where each starts, its kind and chapter, and whether the checksum holds
  HEADER = HEADERS[NATIVE]
  OUT = []
  for START, SIZE in [(GCI.size + CARD_BLOCK + SLOT_SIZE * i, SLOT_SIZE) for i in range(NORMAL_SLOTS)] + [(S, SUSPEND_SIZE) for S in SUSPEND_STARTS]:
    SLOT = CARD[START:START + SIZE]
    if HEADER.get(SLOT, "magic") == 0x46453858 and HEADER.get(SLOT, "version") == 0x20050801:
      OUT.append(dict(offset=START, kind=HEADER.get(SLOT, "kind"), chapter=HEADER.get(SLOT, "chapter"),
        checksum_ok=HEADER.get(SLOT, "crc") == crc32(SLOT[HEADER.size:HEADER.get(SLOT, "size")])))
  return OUT


def upgrade_card(OLD):
  # the card an earlier port wrote, as the bytes the game writes
  CARD = bytearray(OLD)
  if GCI.get(CARD, "game") != b"GFEP01" or len(CARD) != GCI.size + CARD_BLOCKS * CARD_BLOCK:
    raise ValueError("expected a GFEP01 GCI")
  FOUND = 0
  for START, SIZE in [(GCI.size + CARD_BLOCK + SLOT_SIZE * i, SLOT_SIZE) for i in range(NORMAL_SLOTS)] + [(S, SUSPEND_SIZE) for S in SUSPEND_STARTS]:
    SLOT = bytearray(CARD[START:START + SIZE])
    if upgrade_slot(SLOT):
      FOUND += 1
    CARD[START:START + SIZE] = SLOT
  if not FOUND:
    raise ValueError("the card holds no game save")
  if not all(SLOT["checksum_ok"] for SLOT in card_slots(CARD)):
    raise ValueError("a slot of the upgraded card has a wrong checksum")
  return bytes(CARD)


def seed_item_actions(RECORD, DETAIL):
  DATA = bytearray(RECORD)
  ITEMS = bytearray(UNIT.get(DATA, "items"))
  SLOTS = list(ITEM_SLOT.iter_unpack(ITEMS))
  WEAPON, USES, FLAGS = SLOTS[0]
  SPARE = next((i for i in range(1, 4) if not SLOTS[i][0]), None)
  HP = UNIT.get(DATA, "hp")
  if not WEAPON or not FLAGS & 0x80 or USES < 2 or SPARE is None or HP < 2:
    raise ValueError("item actions need a usable equipped weapon, a spare slot and at least 2 HP")
  FLAGS &= ~0x80
  USES -= 1
  ITEM_SLOT.pack_into(ITEMS, SPARE * ITEM_SLOT.size, WEAPON, USES, FLAGS)
  HP //= 2
  UNIT.put(DATA, "items", ITEMS)
  UNIT.put(DATA, "hp", HP)
  DETAIL["items"].insert(SPARE, DETAIL["items"][0])
  DETAIL["slots"].insert(SPARE, [WEAPON, USES, FLAGS])
  DETAIL["hp"] = HP
  return DATA


def seed_outfit_items(GAME, RECORD, DETAIL):
  # cc1: a stat booster in the lead unit's first free supply slot, so the Base Outfit Use command has an item to use
  DATA = bytearray(RECORD)
  ITEMS = bytearray(UNIT.get(DATA, "items"))
  FREE = next((i for i in range(4, 8) if not ITEM_SLOT.unpack_from(ITEMS, i * ITEM_SLOT.size)[0]), None)
  if FREE is None:
    raise ValueError("the outfit fixture needs a free supply slot")
  IID, ROW = GAME.items["IID_POWERDROP"]
  USES = ITEM.get(GAME.db.data, "uses", ROW)
  ITEM_SLOT.pack_into(ITEMS, FREE * ITEM_SLOT.size, IID, USES, 0)
  UNIT.put(DATA, "items", ITEMS)
  DETAIL["items"].append("IID_POWERDROP")
  DETAIL["slots"].append([IID, USES, 0])
  return DATA


# it1: the whole bag of the first three units, so every item the Base can use is used once
IT1_BASE = ("HPDROP:POWERDROP:MAGICDROP:TECHDROP", "SPEEDDROP:LUCKDROP:DEFDROP:MDDROP", "IRONAXE:MASTERPROOF:BOOTS:BODYRING:WEAPONDROP")


def seed_full_weapons(GAME, RECORD, DETAIL):
  # cc4: the lead unit's four weapon slots all hold a weapon, so the forge cannot give it another one
  DATA = bytearray(RECORD)
  ITEMS = bytearray(UNIT.get(DATA, "items"))
  IID, ROW = GAME.items["IID_IRONSWORD"]
  USES = item_uses(GAME, ROW)
  for i in range(4):
    if not ITEM_SLOT.unpack_from(ITEMS, i * ITEM_SLOT.size)[0]:
      ITEM_SLOT.pack_into(ITEMS, i * ITEM_SLOT.size, IID, USES, 0)
      DETAIL["items"].append("IID_IRONSWORD")
      DETAIL["slots"].append([IID, USES, 0])
  UNIT.put(DATA, "items", ITEMS)
  return DATA


def seed_education_skills(GAME, RECORD, DETAIL, CONVOY):
  WORDS = Struct(NATIVE + "4I")
  SKILLS = list(WORDS.unpack(UNIT.get(RECORD, "skills")))
  _, JOB_ROW = GAME.jobs[DETAIL["job"]]
  INNATE = {GAME.skills[NAME] for NAME in GAME.db.strings(JOB, "skills", JOB_ROW) if NAME in GAME.skills}
  CAPACITY = JOB.get(GAME.db.data, "unused", JOB_ROW)[4]
  SCROLLS = []
  for i, ROW in enumerate(GAME.db.entries("SkillData", EDUCATION_SKILL)):
    SKILL = EDUCATION_SKILL.get(GAME.db.data, "id", ROW)
    if SKILL != i or not EDUCATION_SKILL.get(GAME.db.data, "flags", ROW):
      continue
    COST = EDUCATION_SKILL.get(GAME.db.data, "cost", ROW)
    if SKILLS[SKILL // 32] & (1 << (SKILL % 32)):
      if SKILL not in INNATE:
        CAPACITY -= COST
      continue
    if not COST or EDUCATION_SKILL.get(GAME.db.data, "required_count", ROW) != 1 or EDUCATION_SKILL.get(GAME.db.data, "any_count", ROW):
      continue
    POINTER = EDUCATION_SKILL.get(GAME.db.data, "required", ROW)
    ITEM_NAME = cstring(GAME.db.data, MODULE.size + U32.unpack_from(GAME.db.data, MODULE.size + POINTER)[0])
    if ITEM_NAME not in GAME.items:
      continue
    IID, ITEM_ROW = GAME.items[ITEM_NAME]
    SCROLLS.append((SKILL, IID, ITEM.get(GAME.db.data, "uses", ITEM_ROW), COST))
  PAIR = next(((FIRST, SECOND) for i, FIRST in enumerate(SCROLLS)
    for SECOND in SCROLLS[i + 1:] if FIRST[3] + SECOND[3] <= CAPACITY), None)
  if PAIR is None:
    raise ValueError("education fixture needs two compatible skills within the lead unit's capacity")
  (EQUIP, _, _, _), (EQUIPPED, _, _, _) = PAIR
  SKILLS[EQUIPPED // 32] |= 1 << (EQUIPPED % 32)
  UPDATED = bytearray(RECORD)
  UNIT.put(UPDATED, "skills", WORDS.pack(*SKILLS))
  DETAIL["education_skills"] = {"equip": EQUIP, "equipped": EQUIPPED}
  for _, IID, USES, _ in PAIR:
    INDEX = next((i for i, SLOT in enumerate(CONVOY) if not SLOT[0]), None)
    if INDEX is None:
      raise ValueError("education fixture needs room for skill scrolls")
    CONVOY[INDEX] = (IID, USES, 0)
  return UPDATED


def seed_skill_scrolls(GAME, CONVOY, COUNT):
  # hc1: scrolls of COUNT different skills in the convoy, so the skill list of Education is longer than its window
  LEFT = COUNT
  for i, ROW in enumerate(GAME.db.entries("SkillData", EDUCATION_SKILL)):
    if not LEFT:
      return
    if EDUCATION_SKILL.get(GAME.db.data, "id", ROW) != i or not EDUCATION_SKILL.get(GAME.db.data, "flags", ROW):
      continue
    if EDUCATION_SKILL.get(GAME.db.data, "required_count", ROW) != 1 or EDUCATION_SKILL.get(GAME.db.data, "any_count", ROW):
      continue
    POINTER = EDUCATION_SKILL.get(GAME.db.data, "required", ROW)
    ITEM_NAME = cstring(GAME.db.data, MODULE.size + U32.unpack_from(GAME.db.data, MODULE.size + POINTER)[0])
    if ITEM_NAME not in GAME.items:
      continue
    IID, ITEM_ROW = GAME.items[ITEM_NAME]
    INDEX = next((j for j, SLOT in enumerate(CONVOY) if not SLOT[0]), None)
    if INDEX is None:
      break
    CONVOY[INDEX] = (IID, ITEM.get(GAME.db.data, "uses", ITEM_ROW), 0)
    LEFT -= 1
  if LEFT:
    raise ValueError("the skill scroll fixture needs more scrolls or convoy room")


def seed_education_exp(RECORD, FIXTURE):
  UPDATED = bytearray(RECORD)
  if FIXTURE == "discount":
    WORDS = Struct(NATIVE + "4I")
    SKILLS = list(WORDS.unpack(UNIT.get(RECORD, "skills")))
    for SKILL in (0xB, 0x4B):
      SKILLS[SKILL // 32] |= 1 << (SKILL % 32)
    UNIT.put(UPDATED, "skills", WORDS.pack(*SKILLS))
  elif FIXTURE == "capped":
    UNIT.put(UPDATED, "experience", 0xFF)
  return UPDATED


def item_uses(GAME, ROW):
  return ITEM.get(GAME.db.data, "uses", ROW)


def make_card(TEMPLATE, GAME, CHAPTER, TARGET, SEED, SKIP_TUTORIALS,
              BONUS_EXP=None, SUPPORT_READY=False, ITEM_READY=False, EDUCATION=None,
              REPLAY_FIXTURE=None, FAST_TEXT=False):
  START, SLOT = game_slot(TEMPLATE)
  HDR = HEADERS[NATIVE]
  if (HDR.get(SLOT, "state"), HDR.get(SLOT, "chapter"), HDR.get(SLOT, "kind")) != (2, 1, 3):
    raise ValueError("expected a fresh Aurora chapter 1 new-game save")
  BM_START, CURSOR = stream_offsets(SLOT)
  OLD_ARMY, TAIL = inspect_units(SLOT)
  if OLD_ARMY or BMST.get(SLOT, "chapter", BM_START) != 1:
    raise ValueError("the fresh save has a populated army or inconsistent chapter")
  DIFFICULTY = HDR.get(SLOT, "difficulty")
  ROSTER = GAME.roster(CHAPTER, DIFFICULTY)
  if REPLAY_FIXTURE == "steal":
    MAP, _ = GAME.chapters[CHAPTER - 1]
    GAME.archive(MAP)
    for NAME, (MOD, MODE, ROWS) in GAME.groups.items():
      if NAME.startswith(MAP + "_mikata_"):
        ROW = next((R for R in ROWS if MOD.strings(DISPOS, "person", R)[0] == "PID_VOKE"), None)
        if ROW is not None:
          break
    else:
      raise ValueError("chapter has no deployment entry for the thief")
    if not any(ENTRY.name == "PID_VOKE" for ENTRY in ROSTER):
      ROSTER = ROSTER[:1] + (Recruit("PID_VOKE", MOD, ROW, CHAPTER, 0, MODE),) + ROSTER[1:]
  if not ROSTER and (CHAPTER > 1 or EDUCATION):
    raise ValueError(f"chapter {CHAPTER} has an empty army")
  RNG = GrowthRng(GAME.dol, SEED)
  # uc4: "PID_MIST:PID_TIAMAT" in place of the first pair there is
  SUPPORTS = GAME.ready_support(ROSTER, SUPPORT_READY.split(":") if isinstance(SUPPORT_READY, str) else None) if SUPPORT_READY else {}
  BODY = bytearray(SLOT)
  if SKIP_TUTORIALS:
    OPTIONS = bytearray(BMST.get(BODY, "options", BM_START))
    OPTIONS[1] |= 1 << 1
    BMST.put(BODY, "options", bytes(OPTIONS), BM_START)
  if FAST_TEXT:
    # wn1: the text speed at its maximum, where no text holds up the menus
    OPTIONS = bytearray(BMST.get(BODY, "options", BM_START))
    OPTIONS[0] |= 0x18
    BMST.put(BODY, "options", bytes(OPTIONS), BM_START)
  if REPLAY_FIXTURE == "fixed":
    # uc3: the growth mode without chance, the first bit of the last options byte
    OPTIONS = bytearray(BMST.get(BODY, "options", BM_START))
    OPTIONS[3] |= 0x80
    BMST.put(BODY, "options", bytes(OPTIONS), BM_START)
  if REPLAY_FIXTURE == "bo1":
    BMST.put(BODY, "options", BO1_OPTIONS, BM_START)
  if REPLAY_FIXTURE == "sc1":
    BMST.put(BODY, "state", SC1_VARS, BM_START)
    BMST.put(BODY, "skills", SC1_SETS, BM_START)
    BMST.put(BODY, "log", SC1_LOG, BM_START)
    SYS = SYSTEM[NATIVE]
    SYS.put(BODY, "skills", SC1_SYS_SKILLS, HDR.size)
    SYS.put(BODY, "counter", SYS.get(BODY, "counter", HDR.size) | SC1_SYS_FLAGS, HDR.size)
  if REPLAY_FIXTURE in ("extras", "clear"):
    # every unlock the system record holds: cleared and bonus flags, the cleared chapter list and all seen characters
    SYS = SYSTEM[NATIVE]
    OFFSET = HDR.size
    SYS.put(BODY, "counter", SYS.get(BODY, "counter", OFFSET) | 0x3F, OFFSET)
    SYS.put(BODY, "history", bytes(range(1, 31)), OFFSET)
    SYS.put(BODY, "skills", (0xFFFFFFFF,) * 4, OFFSET)
  if REPLAY_FIXTURE in ("achievements", "archive"):
    SYS = SYSTEM[NATIVE]
    OFFSET = HDR.size
    SYS.put(BODY, "counter", SYS.get(BODY, "counter", OFFSET) | 1, OFFSET)
  if REPLAY_FIXTURE == "archive":
    # cc4: the achievements display is on (OPT_S clear, the game's default sets it). the bit is the last bitfield of the
    # third options byte, the least significant
    OPTIONS = bytearray(BMST.get(BODY, "options", BM_START))
    OPTIONS[2] &= ~0x01
    BMST.put(BODY, "options", bytes(OPTIONS), BM_START)
  # a cleared-game slot carries chapter 0x20 in its header
  HDR.put(BODY, "chapter", 0x20 if REPLAY_FIXTURE == "clear" else CHAPTER)
  HDR.put(BODY, "kind", 4)
  BMST.put(BODY, "chapter", 0x20 if REPLAY_FIXTURE == "clear" else CHAPTER, BM_START)
  BMST.put(BODY, "event_flags", GAME.flags(CHAPTER, BMST.get(SLOT, "event_flags", BM_START)), BM_START)
  if CHAPTER > 1 and DIFFICULTY in (0, 3):
    FN, (GOLD,) = GAME.calls(GAME.chapters[0][1])[0x1071]
    if FN != "BMSetMoney":
      raise ValueError("expected the prologue's starting gold")
    BMST.put(BODY, "gold", GOLD, BM_START)
  if BONUS_EXP is not None:
    BMST.put(BODY, "bexp", BONUS_EXP, BM_START)
  if REPLAY_FIXTURE == "poor":
    # cc4: no gold, so a forge or shop price is more than the army holds
    BMST.put(BODY, "gold", 0, BM_START)
  FLAGS = bytearray(BMST.get(BODY, "state_bytes", BM_START))
  FLAGS[4] = 4
  BMST.put(BODY, "state_bytes", bytes(FLAGS), BM_START)

  MODEL = []
  ARMY = bytearray()
  CONVOY, REMAINDER = convoy_slots(SLOT, TAIL)
  DEPOSITS = []
  for i, ENTRY in enumerate(ROSTER, 1):
    PREVIOUS = next((j for j in range(i - 1, 0, -1) if ROSTER[j - 1].faction == ENTRY.faction), 0)
    NEXT = next((j for j in range(i + 1, len(ROSTER) + 1) if ROSTER[j - 1].faction == ENTRY.faction), 0)
    RECORD, DETAIL, DEPOSIT = make_unit(GAME, ENTRY, PREVIOUS, NEXT, i - 1, TARGET, RNG)
    if ENTRY.name in SUPPORTS:
      SLOT_INDEX, POINTS = SUPPORTS[ENTRY.name]
      COUNTERS = bytearray(UNIT.fields["support"][1].size)
      COUNTERS[SLOT_INDEX] = POINTS
      RECORD = bytearray(RECORD)
      UNIT.put(RECORD, "support", COUNTERS)
      DETAIL["ready_support"] = dict(index=SLOT_INDEX, points=POINTS)
    if ITEM_READY and i == 1:
      RECORD = seed_item_actions(RECORD, DETAIL)
    if REPLAY_FIXTURE == "outfit" and i == 1:
      RECORD = seed_outfit_items(GAME, RECORD, DETAIL)
    if REPLAY_FIXTURE == "bo1" and i == 1:
      RECORD = bytearray(RECORD)
      UNIT.put(RECORD, "status", BO1_STATUS)
    if REPLAY_FIXTURE == "it1base" and i <= len(IT1_BASE):
      RECORD = bytearray(RECORD)
      it1_inventory(RECORD, GAME, 0, IT1_BASE[i - 1])
    if REPLAY_FIXTURE == "twoskills" and i == 1:
      # uc4: two skills of its own, so the second moves up when the first is taken off
      WORDS = Struct(NATIVE + "4I")
      SKILLS = list(WORDS.unpack(UNIT.get(RECORD, "skills")))
      for NAME in ("SID_PRAY", "SID_COUNTER"):
        SKILLS[GAME.skills[NAME] // 32] |= 1 << (GAME.skills[NAME] % 32)
      RECORD = bytearray(RECORD)
      UNIT.put(RECORD, "skills", WORDS.pack(*SKILLS))
    if REPLAY_FIXTURE == "it1scroll" and i == 1:
      # it1: the lead unit as a Lord and an Occult Scroll in the convoy, which teaches each advanced class a skill of its own
      RECORD = bytearray(RECORD)
      change_class(RECORD, GAME, 0, DETAIL["job"], "JID_HERO")
      IID, ROW = GAME.items["IID_ESOTERIC"]
      CONVOY[next(j for j, OLD in enumerate(CONVOY) if not OLD[0])] = (IID, item_uses(GAME, ROW), 0)
    if REPLAY_FIXTURE == "fullweapons" and i == 1 or REPLAY_FIXTURE == "noroom":
      RECORD = seed_full_weapons(GAME, RECORD, DETAIL)
    if i == 1 and EDUCATION == "skills":
      RECORD = seed_education_skills(GAME, RECORD, DETAIL, CONVOY)
    if i == 1 and EDUCATION in ("discount", "capped"):
      RECORD = seed_education_exp(RECORD, EDUCATION)
    ARMY.extend(RECORD)
    MODEL.append(DETAIL)
    if DEPOSIT:
      DEPOSITS.append((ENTRY.convoy_at, DEPOSIT))
  ARMY.extend(bytes(U16.size * (UNIT_SLOTS - len(ROSTER))))
  if REPLAY_FIXTURE == "scrolls":
    seed_skill_scrolls(GAME, CONVOY, 6)
  if REPLAY_FIXTURE == "fullconvoy":
    # cc4: every free convoy slot holds an Iron Sword, so a forged item has nowhere to go
    FILL_ID, FILL_ROW = GAME.items["IID_IRONSWORD"]
    FILL = (FILL_ID, item_uses(GAME, FILL_ROW), 0)
    CONVOY = [SLOT_ITEM if SLOT_ITEM[0] else FILL for SLOT_ITEM in CONVOY]
  FREE = iter(i for i, (IID, _, _) in enumerate(CONVOY) if not IID)
  for _, DEPOSIT in sorted(DEPOSITS):
    for ITEM in DEPOSIT:
      INDEX = next(FREE, None)
      if INDEX is None:
        raise ValueError("the scripted transfers exceed the fresh convoy's capacity")
      CONVOY[INDEX] = ITEM
  if REPLAY_FIXTURE == "noroom":
    # uc4: full bags for the whole army and, after what units left behind, a full convoy
    FILL_ID, FILL_ROW = GAME.items["IID_IRONSWORD"]
    CONVOY = [SLOT_ITEM if SLOT_ITEM[0] else (FILL_ID, item_uses(GAME, FILL_ROW), 0) for SLOT_ITEM in CONVOY]
  TAIL_BYTES = bytearray(SLOT[REMAINDER:])
  if REPLAY_FIXTURE == "sc1":
    EVENTS = 4 + 0x480 + 4
    if TAIL_BYTES[EVENTS - 4:EVENTS] != b"T  T":
      raise ValueError("forge table does not end at T  T")
    TAIL_BYTES[EVENTS:EVENTS + len(SC1_EVENT)] = SC1_EVENT
    U32.pack_into(TAIL_BYTES, EVENTS + 0x200, 1)
  STREAM = ARMY + b"SOKO" + b"".join(ITEM_SLOT.pack(*ITEM) for ITEM in CONVOY) + bytes(TAIL_BYTES).rstrip(b"\0")
  if len(STREAM) > SLOT_SIZE - CURSOR:
    raise ValueError("army and remaining stream do not fit in the game slot")
  BODY[CURSOR:] = STREAM.ljust(SLOT_SIZE - CURSOR, b"\0")
  HDR.put(BODY, "crc", crc32(BODY[HDR.size:]))
  return TEMPLATE[:START] + BODY + TEMPLATE[START + SLOT_SIZE:], MODEL


def inspect_card(CARD, ORDER=NATIVE):
  _, SLOT = game_slot(CARD, ORDER)
  HDR = HEADERS[ORDER]
  CHAPTER = HDR.get(SLOT, "chapter")
  BM_START, _ = stream_offsets(SLOT, ORDER)
  if HDR.get(SLOT, "kind") != 4 or BMST.get(SLOT, "chapter", BM_START) != CHAPTER:
    raise ValueError("game header and BMST disagree on chapter-start state")
  ROWS, TAIL = inspect_units(SLOT, ORDER)
  CONVOY, _ = convoy_slots(SLOT, TAIL)
  for ROW in ROWS:
    ROW["items"] = [list(ITEM) for ITEM in ITEM_SLOT.iter_unpack(ROW["items"]) if ITEM[0]]
  TUTORIAL_MASK = 1 << 1
  return dict(chapter=CHAPTER, checksum=f"{HDR.get(SLOT, 'crc'):08x}",
    event_flags=BMST.get(SLOT, "event_flags", BM_START).hex(),
    tutorials=not bool(BMST.get(SLOT, "options", BM_START)[1] & TUTORIAL_MASK), army=ROWS,
    convoy=[list(ITEM) for ITEM in CONVOY if ITEM[0]])


def chapter_end_objective(GAME, CHAPTER, MODE):
  MAP, SCRIPT = GAME.chapters[CHAPTER - 1]
  DATA = (GAME.work / (SCRIPT + ".cmb")).read_bytes()
  BASE, OFFSETS = script_functions(DATA)
  FUNCTIONS = sorted((CMB_FUNCTION.unpack_from(DATA, OFFSET)[1], OFFSET) for OFFSET in OFFSETS)
  CALLS = list(GAME.calls(SCRIPT).items())
  COMMANDS = {"seize": 13, "escape": 14, "arrive": 41}
  if MODE in COMMANDS:
    POINTS = [(X, Y) for X, Y, COMMAND, _ in GAME.action_events(CHAPTER, 5, 3)
      if COMMAND == COMMANDS[MODE]]
    if not POINTS:
      raise ValueError(f"{SCRIPT}: no {MODE} action event")
    return POINTS

  EVENTS = []
  for (PC, OFFSET), (END, _) in zip(FUNCTIONS, FUNCTIONS[1:] + [(len(DATA), 0)]):
    _, _, _, KIND, _, COUNT, _, _, _ = CMB_FUNCTION.unpack_from(DATA, OFFSET)
    BODY = [(SITE, FN, ARGS) for SITE, (FN, ARGS) in CALLS if PC <= SITE < END]
    FLAGS = {ARGS[0] for _, FN, ARGS in BODY if FN == "set" and len(ARGS) == 1}
    if MODE == "training":
      if KIND != 11 or FLAGS & {"gf_complete", "gf_gameover"}:
        continue
    elif "gf_complete" not in FLAGS:
      continue
    TAGS = Struct("<" + "H" * COUNT).unpack_from(DATA, OFFSET + CMB_FUNCTION.size)
    EVENTS.append((KIND, TAGS, BODY))
  if MODE in ("boss", "training"):
    GAME.archive(MAP)
    TARGETS = [cstring(DATA, BASE + TAGS[0]) for KIND, TAGS, _ in EVENTS if KIND == 11 and len(TAGS) == 1]
    if MODE == "training" and (CHAPTER != 1 or len(TARGETS) != 1):
      raise ValueError("expected the first training battle's defeat event")
    return TARGETS
  if MODE == "rout":
    if not any(KIND == 7 and any(FN == "ForceGetCount" and ARGS == (1,)
        for _, FN, ARGS in BODY) for KIND, _, BODY in EVENTS):
      raise ValueError(f"{SCRIPT}: no enemy-count completion event")
    return None
  for KIND, TAGS, BODY in EVENTS:
    if KIND != 3 or len(TAGS) != 3 or TAGS[2] != 2:
      continue
    FIRST, LAST, _ = TAGS
    if FIRST and FIRST == LAST:
      return FIRST
    for SITE, FN, _ in BODY:
      if FN == "BMGetTurn" and DATA[SITE + 4] == 0x19 and DATA[SITE + 6] == 0x2F:
        return DATA[SITE + 5]
  raise ValueError(f"{SCRIPT}: no turn threshold for the completion event")


def remove_suspend_units(SLOT, STREAM, REMOVED):
  ROWS = [None]
  CURSOR = STREAM
  for i in range(UNIT_SLOTS):
    SIZE = UNIT.size if U16.unpack_from(SLOT, CURSOR)[0] else U16.size
    ROWS.append((CURSOR, SIZE))
    CURSOR += SIZE
  ARMY = bytearray()
  for OFF, SIZE in ROWS[1:]:
    if OFF in REMOVED:
      ARMY.extend(bytes(U16.size))
      continue
    RECORD = bytearray(SLOT[OFF:OFF + SIZE])
    if SIZE == UNIT.size:
      for FIELD in ("previous", "next", "link"):
        INDEX = UNIT.get(RECORD, FIELD)
        while INDEX and ROWS[INDEX][0] in REMOVED:
          INDEX = UNIT.get(SLOT, FIELD, ROWS[INDEX][0]) if FIELD != "link" else 0
        UNIT.put(RECORD, FIELD, INDEX)
    ARMY.extend(RECORD)
  SLOT[STREAM:] = (ARMY + SLOT[CURSOR:]).ljust(len(SLOT) - STREAM, b"\0")
  inspect_units(SLOT)


def suspend_units(SLOT, STREAM):
  for i in range(UNIT_SLOTS):
    if U16.unpack_from(SLOT, STREAM)[0]:
      yield STREAM
      STREAM += UNIT.size
    else:
      STREAM += U16.size


def chapter_end_suspend(SLOT, GAME, CHAPTER, MODE, STATE, BM, STREAM, ACTIVE):
  OBJECTIVE = chapter_end_objective(GAME, CHAPTER, MODE)
  LORD_ID, PERSON_ROW = GAME.people["PID_IKE"]
  LORDS = [OFF for OFF, (_, PID, _, _, FACTION) in ACTIVE.items() if PID == LORD_ID and FACTION == 0]
  if len(LORDS) != 1:
    raise ValueError("expected one active player Ike")
  LORD, = LORDS
  KEY, _, X, Y, _ = ACTIVE[LORD]
  CARRIED = None
  if CHAPTER == 18:
    PASSENGER = chapter_eighteen_passenger(GAME, CHAPTER)
    PID, _ = GAME.people[PASSENGER.name]
    LINK = UNIT.get(SLOT, "link", LORD)
    CARRIED = next((OFF for OFF, (NAME, PERSON_ID, *_) in ACTIVE.items()
      if NAME == f"unit.{LINK:03}" and PERSON_ID == PID), None)
    if CARRIED is None or UNIT.get(SLOT, "link", CARRIED) != int(KEY.split(".")[1]):
      raise ValueError("part-four player phase must retain the opening's story pair")
  POS = X, Y
  TEAM = {OFF for OFF, (*_, FACTION) in ACTIVE.items() if FACTION == 1}
  META = dict(chapter=CHAPTER, next_chapter=CHAPTER + 1, mode=MODE, actor=KEY)
  META["start_turn"] = BMST.get(SLOT, "turn", BM)
  if CHAPTER < len(GAME.chapters):
    META["next_map"] = GAME.chapters[CHAPTER][0]
  REMOVED = set()

  def place(OFF, XY):
    UNIT.put(SLOT, "x", XY[0], OFF)
    UNIT.put(SLOT, "y", XY[1], OFF)

  if MODE in ("turn", "boss", "rout", "training"):
    OPTIONS = bytearray(BMST.get(SLOT, "options", BM))
    OPTIONS[0] = (OPTIONS[0] & 0x3F) | 0x40
    BMST.put(SLOT, "options", bytes(OPTIONS), BM)

  if MODE == "turn":
    BMST.put(SLOT, "turn", OBJECTIVE, BM)
    META["trigger_turn"] = OBJECTIVE
    META["start_turn"] = OBJECTIVE
  elif MODE in ("seize", "escape", "arrive"):
    POS = min(OBJECTIVE, key=lambda XY: abs(XY[0] - X) + abs(XY[1] - Y))
    for OFF, (_, _, OX, OY, _) in ACTIVE.items():
      if OFF != LORD and (OX, OY) == POS:
        place(OFF, (X, Y))
    place(LORD, POS)
  else:
    BOSS_IDS = {GAME.people[NAME][0] for NAME in OBJECTIVE} if MODE in ("boss", "training") else None
    TARGETS = sorted((OFF for OFF in TEAM if BOSS_IDS is None or ACTIVE[OFF][1] in BOSS_IDS),
      key=lambda OFF: (abs(ACTIVE[OFF][2] - X) + abs(ACTIVE[OFF][3] - Y), OFF))
    if not TARGETS:
      raise ValueError("the completion target is not deployed at the setup checkpoint")
    TARGET = TARGETS[0]
    TKEY, _, TX, TY, _ = ACTIVE[TARGET]
    if MODE == "rout":
      REMOVED = TEAM - {TARGET}
    OCCUPIED = {(AX, AY) for OFF, (_, _, AX, AY, _) in ACTIVE.items()
      if OFF not in REMOVED and OFF not in (LORD, CARRIED)}
    INVENTORY = bytearray(UNIT.get(SLOT, "items", LORD))
    if CHAPTER == len(GAME.chapters):
      GRANTS = []
      for _, SCRIPT in GAME.chapters:
        CALLS = list(GAME.calls(SCRIPT).values())
        GRANTS.extend(NEXT[1][0] for CALL, NEXT in zip(CALLS, CALLS[1:])
          if CALL == ("UnitItemSendToHouseByPID", ("PID_IKE",))
          and NEXT[0] == "UnitAddItem" and len(NEXT[1]) == 1)
      WEAPON, = GRANTS
      IID, WEAPON_ROW = GAME.items[WEAPON]
      ITEM_SLOT.pack_into(INVENTORY, 0, IID, ITEM.get(GAME.db.data, "uses", WEAPON_ROW), 0x80)
      UNIT.put(SLOT, "items", INVENTORY, LORD)
    else:
      EQUIPPED, = [IID for IID, _, FLAGS in ITEM_SLOT.iter_unpack(INVENTORY[:4 * ITEM_SLOT.size])
        if IID and FLAGS & 0x80]
      WEAPON_ROW, = [ROW for IID, ROW in GAME.items.values() if IID == EQUIPPED]
    # fn_8001df04 reads the last byte of b18
    RANGE = ITEM.get(GAME.db.data, "combat", WEAPON_ROW)[4]

    def neighboring_cells(OFF):
      UNIT_KEY, _, UX, UY, _ = ACTIVE[OFF]
      MASK = int(STATE[UNIT_KEY + ".adjacency"])
      return [(UX + DX, UY + DY) for BIT, DX, DY in ((1, -1, 0), (2, 1, 0), (4, 0, 1), (8, 0, -1))
        if MASK & BIT]

    def distance(FROM, TO):
      return abs(FROM[0] - TO[0]) + abs(FROM[1] - TO[1])

    RIVALS = TEAM - {TARGET} - REMOVED

    def competing_units(XY):
      return sorted(OFF for OFF in RIVALS if distance(ACTIVE[OFF][2:4], XY) <= RANGE)

    ADJACENT = neighboring_cells(TARGET)
    CELLS = [XY for XY in ADJACENT if XY not in OCCUPIED]
    if not CELLS:
      RIVAL_TILES = {ACTIVE[OFF][2:4] for OFF in RIVALS}
      CELLS = [XY for XY in ADJACENT if XY in RIVAL_TILES]
    if not CELLS:
      raise ValueError(f"{TKEY}: no adjacent tile Ike can occupy")
    POS = min(CELLS, key=lambda XY: (len(competing_units(XY)), distance((X, Y), XY)))
    place(LORD, POS)
    if CARRIED is not None:
      place(CARRIED, POS)
    OCCUPIED.add(POS)
    for OFF in competing_units(POS):
      DEST = next((XY for XY in [(X, Y)] + neighboring_cells(OFF)
        if XY not in OCCUPIED and distance(XY, POS) > RANGE), None)
      if DEST is None:
        raise ValueError(f"{ACTIVE[OFF][0]}: no free tile beyond Ike's attack range")
      place(OFF, DEST)
      OCCUPIED.add(DEST)
    UNIT.put(SLOT, "hp", 1, TARGET)
    JOB_ID = UNIT.get(SLOT, "job", LORD)
    JOB_ROW, = [ROW for ID, ROW in GAME.jobs.values() if ID == JOB_ID]
    BASES = tuple(A + B for A, B in zip(PERSON.get(GAME.db.data, "bases", PERSON_ROW),
      JOB.get(GAME.db.data, "bases", JOB_ROW)))
    CAPS = JOB.get(GAME.db.data, "caps", JOB_ROW)
    GAINS = list(UNIT.get(SLOT, "gains", LORD))
    for i in (1, 3, 4, 5):
      GAINS[i] = (40 if i == 5 else CAPS[i]) - BASES[i]
    UNIT.put(SLOT, "gains", tuple(GAINS), LORD)
    META.update(target=TKEY, target_person=ACTIVE[TARGET][1], target_x=TX, target_y=TY,
      removed_enemies=len(REMOVED))

  BYTES = bytearray(BMST.get(SLOT, "state_bytes", BM))
  BYTES[2:4] = bytes(POS)
  BMST.put(SLOT, "state_bytes", bytes(BYTES), BM)
  META["goal_x"], META["goal_y"] = POS
  if MODE == "rout":
    REMOVED = {OFF for OFF in suspend_units(SLOT, STREAM)
      if OFF != TARGET and UNIT.get(SLOT, "faction", OFF) == 1}
    remove_suspend_units(SLOT, STREAM, REMOVED)
    META["removed_enemies"] = len(REMOVED)
  inspect_units(SLOT)
  return META


def chapter_eighteen_passenger(GAME, CHAPTER):
  CALLS = list(GAME.calls(GAME.chapters[CHAPTER - 1][1]).items())
  PASSENGER, = {ARGS[0] for (_, LORD), (_, (LOOKUP, ARGS)), (_, (PAIR, _)) in zip(CALLS, CALLS[1:], CALLS[2:])
    if LORD == ("UnitGetByPID", ("PID_IKE",)) and LOOKUP == "UnitGetByPID"
    and len(ARGS) == 1 and PAIR == "UnitPairup"}
  ENTRIES = {}
  for SITE, (FN, ARGS) in CALLS:
    if FN != "InstantDispos" or len(ARGS) != 1 or ARGS[0] in ENTRIES:
      continue
    MOD, MODE, OFFSETS = GAME.group(ARGS[0])
    for OFF in OFFSETS:
      if MOD.strings(DISPOS, "person", OFF) == (PASSENGER,):
        FACTION = DISPOS.get(MOD.data, "faction", OFF)
        ENTRIES[ARGS[0]] = Recruit(PASSENGER, MOD, OFF, CHAPTER, SITE, MODE, faction=FACTION)
  ENTRY, = ENTRIES.values()
  return ENTRY


def chapter_eighteen_part_four(CARD, SLOT, GAME, CHAPTER, BM, STREAM):
  if CHAPTER != 18:
    raise ValueError("the part-four fixture is for chapter 18")
  HDR = HEADERS[NATIVE]
  START, ORIGINAL = game_slot(CARD)
  REMOVED = {OFF for OFF in suspend_units(SLOT, STREAM) if UNIT.get(SLOT, "faction", OFF) in (1, 2, 3, 4)}
  remove_suspend_units(SLOT, STREAM, REMOVED)
  PASSENGER = chapter_eighteen_passenger(GAME, CHAPTER)
  EMPTY = STREAM
  for INDEX in range(1, UNIT_SLOTS + 1):
    if not U16.unpack_from(SLOT, EMPTY)[0]:
      break
    EMPTY += UNIT.size
  else:
    raise ValueError("part-four Suspend has no slot for the story passenger")
  RECORD, _, _ = make_unit(GAME, PASSENGER, 0, 0, INDEX, None, None)
  GROWTH = UNIT.size - U16.size
  if any(SLOT[-GROWTH:]):
    raise ValueError("story passenger would overwrite save data")
  SLOT[EMPTY:] = RECORD + SLOT[EMPTY + U16.size:-GROWTH]
  inspect_units(SLOT)
  BYTES = bytearray(BMST.get(SLOT, "state_bytes", BM))
  PART_FOUR = 7
  BYTES[4] = PART_FOUR
  BMST.put(SLOT, "state_bytes", bytes(BYTES), BM)
  BODY = SLOT[HDR.size:].rstrip(b"\0")
  if len(BODY) > SLOT_SIZE - HDR.size:
    raise ValueError("part-four state does not fit in a normal save slot")
  NORMAL = bytearray(ORIGINAL[:HDR.size] + BODY.ljust(SLOT_SIZE - HDR.size, b"\0"))
  HDR.put(NORMAL, "kind", PART_FOUR)
  HDR.put(NORMAL, "crc", crc32(NORMAL[HDR.size:]))
  RESULT = bytearray(CARD)
  RESULT[START:START + SLOT_SIZE] = NORMAL
  for OFFSET in SUSPEND_STARTS:
    RESULT[OFFSET:OFFSET + SUSPEND_SIZE] = bytes(SUSPEND_SIZE)
  _, CHECK = game_slot(RESULT)
  inspect_units(CHECK)
  return RESULT, dict(chapter=CHAPTER, part=4)


def suspend_checkpoint(PATH):
  STATE = {}
  MARK = ""
  for LINE in PATH.read_text().splitlines():
    TYPE, KEY, *REST = LINE.split("\t")
    if TYPE == "checkpoint":
      MARK = KEY
    elif MARK == "ts2_setup":
      STATE[KEY] = REST[0]
  if not STATE:
    raise ValueError("missing ts2_setup checkpoint")
  return STATE


TS3_BATTLES = {
  "critical", "triangle", "effective", "break", "kill", "death", "gameover",
  "level", "exp", "paragon", "promotion", "map", "counter", "adept", "miracle", "laguz", "transform",
  "bf1", "knight", "dc2", "it1",
}

# the bf1 fixture options, written as key=value pairs joined by commas (one token in a case row)
BF1_KEYS = {
  "unit": "PID of the attacking player unit (default PID_IKE)",
  "job": "JID the attacker is changed to",
  "weapon": "IID the attacker holds (a laguz class without one keeps its innate weapon)",
  "target": "PID of the defending enemy (default the enemy nearest the attacker)",
  "tjob": "JID the defender is changed to",
  "person": "PID the attacker's record is given, for a class whose battle model belongs to one person",
  "tperson": "PID the defender's record is given",
  "tweapon": "IID the defender holds",
  "tile": "attacker tile as X.Y, the defender takes a free neighbour",
  "arena": "battle arena name, both units are placed on tiles that select it",
  "hp": "attacker HP",
  "thp": "defender HP",
  "dist": "tiles between the two fighters on a straight line (default 1, a bow needs 2)",
  "combat_window": "the Combat Window option: 0 Simple, 1 Detailed, 2 Off (the forecast window)",
  "drop": "IID of an item (no weapon) the defender leaves behind",
  "full": "IID of the item that fills the attacker's four item slots",
}


def parse_bf1(TEXT):
  SPEC = {}
  for PAIR in filter(None, TEXT.split(",")):
    KEY, _, VALUE = PAIR.partition("=")
    if KEY not in BF1_KEYS or not VALUE:
      raise ValueError(f"bad bf1 option {PAIR!r}, keys are {', '.join(BF1_KEYS)}")
    SPEC[KEY] = VALUE
  return SPEC


# dc2: several battles in one player phase. a ts3-dc2 text is <global options>~<pair>~<pair>..., the parts are bf1 options without unit
# and target. the deployed player units after the lord attack in list order, each its own enemy
DC2_KEYS = {
  "difficulty": "difficulty number of the save (the maps of chapters 6 and 15 have fog of war at 1 only)",
  "fog": "fog kind the save holds for the map (1 in chapter 6, 2 in chapter 15)",
  "combat_window": BF1_KEYS["combat_window"],
}
DC2_PAIR_KEYS = {
  **{KEY: BF1_KEYS[KEY] for KEY in ("job", "weapon", "tjob", "tweapon", "tile", "arena", "hp", "thp", "dist")},
  "skills": "SIDs the attacker gets, joined by a colon",
  "tskills": "SIDs the defender gets",
  "exp": "experience of the attacker",
  "lv": "level of the attacker",
  "skl": "points added to the attacker's skill, most battle skills roll against it",
  "gauge": "laguz gauge of the attacker (20 is full)",
  "heal": "1: the partner is a wounded player unit and the weapon a staff",
  "unit": "PID of the attacker, who keeps his name and model. named attackers stand in list order",
}


def parse_dc2(TEXT):
  PARTS = []
  for i, PART in enumerate(TEXT.split("~")):
    SPEC = {}
    for PAIR in filter(lambda V: V and V != "-", PART.split(",")):
      KEY, _, VALUE = PAIR.partition("=")
      if KEY not in (DC2_PAIR_KEYS if i else DC2_KEYS) or not VALUE:
        raise ValueError(f"bad dc2 option {PAIR!r}")
      PREFIX = {"job": "JID_", "tjob": "JID_", "weapon": "IID_", "tweapon": "IID_", "unit": "PID_"}.get(KEY, "")
      SPEC[KEY] = VALUE if VALUE.startswith(PREFIX) else PREFIX + VALUE
    PARTS.append(SPEC)
  return PARTS


# it1: units with chosen items on chosen tiles, to use every item once. a ts3-it1 text is <map options>~<unit>~<unit>..., the first unit is
# the one under the cursor
IT1_MAP_KEYS = {
  "difficulty": DC2_KEYS["difficulty"],
  "fog": DC2_KEYS["fog"],
}
IT1_KEYS = {
  "unit": "PID of a deployed unit",
  "foe": "number of an enemy in list order, in place of a PID, or the PID of an enemy",
  "job": BF1_KEYS["job"],
  "items": "the whole inventory, IIDs joined by a colon, IID.n has n uses left",
  "at": "X.Y, free (away from everybody), by.N (N tiles from the first unit), beside.N (from the last one), door or chest (beside the nearest one), "
    "siege.IID (the tile of a siege weapon) or aim.N (N tiles in front of it)",
  "worn": "IID of an accessory it wears, in the place behind its other things",
  "hp": "hit points",
  "exp": DC2_PAIR_KEYS["exp"],
  "lv": DC2_PAIR_KEYS["lv"],
  "mag": "points added to the unit's magic, the reach and the hit of a staff",
  "skl": "points added to its skill, most battle skills roll against it",
  "lck": "points added to its luck",
  "str": "points added to its strength, a thief takes nothing as heavy as that",
  "mhp": "points added to its most hit points, hp fills them",
  "def": "points added to its defence",
  "res": "points added to its resistance",
  "spd": "points added to its speed, a thief takes nothing from a unit as fast as itself",
  "gauge": DC2_PAIR_KEYS["gauge"],
  "status": "states joined by a colon, NAME.n lasts n turns (IT1_STATES)",
  "skills": DC2_PAIR_KEYS["skills"],
  "ai": "the four AI keys as numbers joined by a colon",
  "opens": "1 for doors, 2 for chests, 3 for both: what the AI may use a key on",
}
# the states in the bits of the status word (unit_status_wire)
IT1_STATES = {"poison": 29, "shock": 26, "sleep": 23, "silence": 20, "paralyse": 16, "mshield": 13, "torch": 10}
# unit_ids.h, set by a chapter for its thieves and key bearers
UNIT_AI_OPENS_DOORS = 0x10000000
UNIT_AI_OPENS_CHESTS = 0x20000000


def parse_it1(TEXT):
  PARTS = []
  for i, PART in enumerate(TEXT.split("~")):
    SPEC = {}
    for PAIR in filter(lambda V: V and V != "-", PART.split(",")):
      KEY, _, VALUE = PAIR.partition("=")
      if KEY not in (IT1_KEYS if i else IT1_MAP_KEYS) or not VALUE:
        raise ValueError(f"bad it1 option {PAIR!r}")
      SPEC[KEY] = VALUE
    PARTS.append(SPEC)
  if len(PARTS) < 2:
    raise ValueError("an it1 fixture needs a unit")
  return PARTS


def bf1_tiles(PATH):
  # the bf1_tiles checkpoint of a staging run: (x, y) -> (terrain id, terrain name, arena)
  TILES = {}
  MARK = ""
  for LINE in PATH.read_text().splitlines():
    TYPE, KEY, *REST = LINE.split("\t")
    if TYPE == "checkpoint":
      MARK = KEY
    elif MARK == "bf1_tiles" and KEY.startswith("bf1.tile."):
      X, Y = map(int, KEY.removeprefix("bf1.tile.").split("."))
      ID, NAME, ARENA = REST[0].split(",")
      TILES[X, Y] = (int(ID), NAME, ARENA)
  return TILES


def bf1_arena_pair(TILES, ACTIVE, ARENA, TILE, ANCHOR, ACTOR, TARGET, DIST=1):
  # an attacker tile and a free tile DIST steps away on a straight line for the defender, both selecting the arena when it is asked for
  W = 1 + max(X for X, _ in TILES)
  H = 1 + max(Y for _, Y in TILES)
  OCCUPIED = {(UX, UY): OFF for OFF, (_, _, UX, UY, _) in ACTIVE.items() if OFF not in (ACTOR, TARGET)}

  def free(XY):
    return XY in TILES and XY not in OCCUPIED

  def neighbours(XY):
    X, Y = XY
    return [N for N in ((X + DIST, Y), (X - DIST, Y), (X, Y + DIST), (X, Y - DIST)) if 0 <= N[0] < W and 0 <= N[1] < H]

  if TILE is not None:
    CANDIDATES = [TILE]
  else:
    CANDIDATES = sorted((XY for XY, (_, _, NAME) in TILES.items() if NAME == ARENA),
      key=lambda XY: abs(XY[0] - ANCHOR[0]) + abs(XY[1] - ANCHOR[1]))
  for XY in CANDIDATES:
    if not free(XY):
      continue
    NEXT = [N for N in neighbours(XY) if free(N) and (ARENA is None or TILES[N][2] == ARENA)]
    if NEXT:
      return XY, NEXT[0]
  raise ValueError(f"no free pair of tiles for arena {ARENA} tile {TILE}")


def bf1_battle(SLOT, GAME, SPEC, TILES, ACTIVE, ACTOR, META, PUT, DISARM, equip, set_job, job_name):
  # a battle fixture with a chosen class, weapon and place for both fighters (the outcome comes from the replay seed)
  BY_PERSON = {ID: (NAME, ROW) for NAME, (ID, ROW) in GAME.people.items()}
  if ACTOR is None:
    raise ValueError(f"no deployed player unit {SPEC.get('unit', 'PID_IKE')}")
  X, Y = ACTIVE[ACTOR][2:4]
  ENEMIES = [OFF for OFF, (*_, FACTION) in ACTIVE.items() if FACTION == 1
    and ("target" not in SPEC or BY_PERSON[ACTIVE[OFF][1]][0] == SPEC["target"])]
  # dc2: the partner of a pair is picked by its record
  if "_target" in SPEC:
    ENEMIES = [SPEC["_target"]]
  if not ENEMIES:
    raise ValueError(f"no enemy {SPEC.get('target', '')} in the chapter")
  TARGET = min(ENEMIES, key=lambda OFF: abs(ACTIVE[OFF][2] - X) + abs(ACTIVE[OFF][3] - Y))
  if "arena" in SPEC or "tile" in SPEC:
    if not TILES:
      raise ValueError("the staging run has no bf1_tiles checkpoint")
    TILE = tuple(map(int, SPEC["tile"].split("."))) if "tile" in SPEC else None
    ARENA = SPEC.get("arena")
    if ARENA is not None and not any(NAME == ARENA for _, _, NAME in TILES.values()):
      raise ValueError(f"arena {ARENA} is not selected by any tile of chapter {META['chapter']}")
    A, D = bf1_arena_pair(TILES, ACTIVE, ARENA, TILE, (X, Y), ACTOR, TARGET, int(SPEC.get("dist", 1)))
    PUT(ACTOR, A)
    PUT(TARGET, D)
    X, Y = A
    META["tile_arena"] = TILES[A][2]
    META["target_tile_arena"] = TILES[D][2]
  elif abs(ACTIVE[TARGET][2] - X) + abs(ACTIVE[TARGET][3] - Y) != int(SPEC.get("dist", 1)):
    raise ValueError("without tile or arena the defender must already be the given distance from the attacker")

  for KEY, OFFSET in (("person", ACTOR), ("tperson", TARGET)):
    if KEY in SPEC:
      UNIT.put(SLOT, "person", GAME.people[SPEC[KEY]][0], OFFSET)

  def arm(OFFSET, CLASS_NAME, WEAPON):
    if CLASS_NAME:
      set_job(OFFSET, CLASS_NAME)
    INNATE, = GAME.db.strings(JOB, "innate_weapon", GAME.jobs[job_name(OFFSET)][1])
    if INNATE:
      UNIT.put(SLOT, "gauge", 20, OFFSET)
    DISARM(OFFSET)
    NAME = WEAPON or INNATE
    return (NAME, *equip(OFFSET, NAME)) if NAME else ("", 0, 0)

  META["weapon"], META["weapon_id"], META["uses"] = arm(ACTOR, SPEC.get("job"), SPEC.get("weapon"))
  META["target_weapon"], META["target_weapon_id"], META["target_uses"] = arm(TARGET, SPEC.get("tjob"), SPEC.get("tweapon"))
  for KEY, OFFSET in (("hp", ACTOR), ("thp", TARGET)):
    if KEY in SPEC:
      UNIT.put(SLOT, "hp", int(SPEC[KEY]), OFFSET)
  for KEY, OFFSET, FIRST, LAST, FLAGS in (("drop", TARGET, 4, 5, 0x40), ("full", ACTOR, 4, 8, 0)):
    if KEY in SPEC:
      ID, ROW = GAME.items[SPEC[KEY]]
      INVENTORY = bytearray(UNIT.get(SLOT, "items", OFFSET))
      for i in range(FIRST, LAST):
        ITEM_SLOT.pack_into(INVENTORY, i * ITEM_SLOT.size, ID, ITEM.get(GAME.db.data, "uses", ROW), FLAGS)
      UNIT.put(SLOT, "items", bytes(INVENTORY), OFFSET)
  META.update(target=ACTIVE[TARGET][0], target_name=BY_PERSON[ACTIVE[TARGET][1]][0],
    actor_hp=UNIT.get(SLOT, "hp", ACTOR), target_hp=UNIT.get(SLOT, "hp", TARGET),
    actor_class=UNIT.get(SLOT, "job", ACTOR), target_class=UNIT.get(SLOT, "job", TARGET),
    target_level=UNIT.get(SLOT, "level", TARGET), next_level=UNIT.get(SLOT, "level", ACTOR) + 1)
  return META, ACTOR, TARGET, (X, Y)


def change_class(SLOT, GAME, OFFSET, OLD, NAME):
  # another class, with its skills in place of the old one's
  ID, NEW = GAME.jobs[NAME]
  WORDS = Struct(">4I")
  SKILLS = list(WORDS.unpack(UNIT.get(SLOT, "skills", OFFSET)))
  for ROW, OWNS in ((GAME.jobs[OLD][1], False), (NEW, True)):
    for KEY in GAME.db.strings(JOB, "skills", ROW):
      if KEY in GAME.skills:
        BIT = GAME.skills[KEY]
        SKILLS[BIT // 32] = SKILLS[BIT // 32] & ~(1 << (BIT % 32)) | OWNS << (BIT % 32)
  UNIT.put(SLOT, "skills", WORDS.pack(*SKILLS), OFFSET)
  UNIT.put(SLOT, "job", ID, OFFSET)
  return ID


def it1_inventory(SLOT, GAME, OFFSET, TEXT):
  # weapons and staves go into the first four places, the rest into the others, with the rank each one asks for
  INVENTORY = bytearray(8 * ITEM_SLOT.size)
  RANKS = bytearray(UNIT.get(SLOT, "ranks", OFFSET))
  NEXT = [0, 4]
  EQUIPPED = False
  for PART in filter(lambda V: V and V != "-", TEXT.split(":")):
    NAME, _, USES = PART.partition(".")
    ID, ROW = GAME.items["IID_" + NAME.removeprefix("IID_")]
    KIND = GAME.item_types[GAME.db.strings(ITEM, "type", ROW)[0]]
    RANK, = GAME.db.strings(ITEM, "rank", ROW)
    if KIND < 8 and RANK in RANK_VALUES:
      RANKS[KIND] = max(RANKS[KIND], RANK_VALUES[RANK])
    TOOL = KIND >= 10
    if NEXT[TOOL] == (8 if TOOL else 4):
      raise ValueError(f"no place left for {NAME}")
    HELD = (KIND < 7 or KIND == 9) and not EQUIPPED
    EQUIPPED = EQUIPPED or HELD
    ITEM_SLOT.pack_into(INVENTORY, NEXT[TOOL] * ITEM_SLOT.size, ID, int(USES or item_uses(GAME, ROW)), 0x80 if HELD else 0)
    NEXT[TOOL] += 1
  UNIT.put(SLOT, "items", bytes(INVENTORY), OFFSET)
  UNIT.put(SLOT, "ranks", bytes(RANKS), OFFSET)


def it1_units(SLOT, GAME, PARTS, CHAPTER, ACTIVE, STATE, PUT, BM):
  MAP_SPEC, *SPECS = PARTS
  if "difficulty" in MAP_SPEC:
    HEADERS[NATIVE].put(SLOT, "difficulty", int(MAP_SPEC["difficulty"]))
  if "fog" in MAP_SPEC:
    MAP = bytearray(MDST.get(SLOT, "state", BM + BMST.size + 4))
    MAP[1] = int(MAP_SPEC["fog"])
    MDST.put(SLOT, "state", bytes(MAP), BM + BMST.size + 4)
  PEOPLE = {ID: NAME for NAME, (ID, _) in GAME.people.items()}
  JOBS = {ID: NAME for NAME, (ID, _) in GAME.jobs.items()}
  NOW = {OFF: (X, Y) for OFF, (_, _, X, Y, _) in ACTIVE.items()}
  XS, YS = zip(*NOW.values())
  SIDES = ((1, -1, 0, 2), (2, 1, 0, 1), (4, 0, 1, 8), (8, 0, -1, 4))
  OPEN = {}
  for Y in range(64):
    for X in range(64):
      MASK = STATE.get(f"cc3.adj.{X}.{Y}")
      if MASK is not None:
        OPEN[X, Y] = [(X + DX, Y + DY) for BIT, DX, DY, _ in SIDES if int(MASK) & BIT]
  # a tile some passable neighbour reports as passable, away from the map's edge, which the cursor doesn't reach
  GROUND = {N for XY in OPEN for N in OPEN[XY] if min(XS) <= N[0] <= max(XS) and min(YS) <= N[1] <= max(YS)}

  def far(A, B):
    return abs(A[0] - B[0]) + abs(A[1] - B[1])

  def objects(COMMAND):
    return [EVENT[:2] for EVENT in GAME.action_events(CHAPTER, 5, 3) if EVENT[2] == COMMAND]

  CHOSEN = []
  for SPEC in SPECS:
    if SPEC.get("foe", "0").isdigit() and "foe" in SPEC:
      OFF = [OFF for OFF, (*_, FACTION) in ACTIVE.items() if FACTION == 1][int(SPEC["foe"])]
    elif "foe" in SPEC:
      # uc4: the first enemy of this name that no other part of the text has taken
      WANTED = "PID_" + SPEC["foe"].removeprefix("PID_")
      OFF = next((OFF for OFF, (_, PID, _, _, FACTION) in ACTIVE.items() if FACTION == 1 and PEOPLE[PID] == WANTED and OFF not in CHOSEN), None)
      if OFF is None:
        raise ValueError(f"no enemy {WANTED}, there are " + " ".join(sorted({PEOPLE[PID] for _, PID, _, _, FACTION in ACTIVE.values() if FACTION == 1})))
    else:
      OFF = next((OFF for OFF, (_, PID, _, _, _) in ACTIVE.items() if PEOPLE[PID] == "PID_" + SPEC["unit"].removeprefix("PID_")), None)
      if OFF is None:
        raise ValueError(f"{SPEC['unit']} is not deployed, there are " + " ".join(sorted(PEOPLE[PID] for _, PID, *_ in ACTIVE.values())))
    CHOSEN.append(OFF)
  META = {"units": []}
  FIRST = None
  for OFF, SPEC in zip(CHOSEN, SPECS):
    AT, _, REST = SPEC.get("at", "stay").partition(".")
    OTHERS = {XY for O, XY in NOW.items() if O != OFF}
    STRANGERS = [XY for O, XY in NOW.items() if O not in CHOSEN]
    if AT == "stay":
      XY = NOW[OFF]
    elif AT == "free":
      XY = max((XY for XY in GROUND if XY not in OTHERS and len(OPEN.get(XY, ())) == 4),
        key=lambda XY: (min(min(far(XY, O) for O in OTHERS), 5), -far(XY, NOW[OFF]), XY))
    elif AT in ("by", "beside"):
      # on a straight line when there is one, and away from units that have no part in the case
      BASE = FIRST if AT == "by" else LAST
      XY = max((XY for XY in GROUND if XY not in OTHERS and far(XY, BASE) == int(REST)),
        key=lambda XY: (min((far(XY, O) for O in STRANGERS), default=9) > 1, XY[0] == BASE[0] or XY[1] == BASE[1], XY))
    elif AT == "siege":
      # the shot goes straight out of the weapon over open tiles
      WEAPONS = [ARGS for FN, ARGS in GAME.calls(GAME.chapters[CHAPTER - 1][1]).values() if FN == "SetShooter" and ARGS[3] == "IID_" + REST]
      RUNS = {}
      for X, Y, FACING, _ in WEAPONS:
        DX, DY = next((DX, DY) for BIT, DX, DY, _ in SIDES if BIT == FACING)
        RUNS[X, Y] = [(X + DX * i, Y + DY * i) for i in range(1, 11)]
      if not RUNS:
        raise ValueError(f"no {REST} on the map")
      XY = max(RUNS, key=lambda XY: next((i for i, N in enumerate(RUNS[XY]) if N not in GROUND), 10))
      AIM = RUNS[XY]
      # whoever is there or in the way changes places with the unit
      for O, AT_NOW in list(NOW.items()):
        if AT_NOW == XY and O != OFF:
          PUT(O, NOW[OFF])
          NOW[O] = NOW[OFF]
    elif AT == "aim":
      XY = AIM[int(REST) - 1]
      if XY in OTHERS:
        raise ValueError(f"somebody stands {REST} tiles in front of the siege weapon")
    elif AT in ("door", "chest"):
      GOALS = {}
      for GOAL in objects({"door": 11, "chest": 12}[AT]):
        for N in [N for N in OPEN if GOAL in OPEN[N]] + OPEN.get(GOAL, []):
          if N not in OTHERS and N in GROUND:
            GOALS[N] = GOAL
      if not GOALS:
        raise ValueError(f"no tile for {AT}")
      XY = max(GOALS, key=lambda XY: (min(min(far(XY, O) for O in OTHERS), 5), XY))
      META["goal"] = GOALS[XY]
    else:
      XY = (int(AT), int(REST))
      if XY in OTHERS:
        raise ValueError(f"somebody stands at {XY[0]}.{XY[1]}")
    PUT(OFF, XY)
    NOW[OFF] = XY
    FIRST = FIRST or XY
    LAST = XY
    if "job" in SPEC:
      change_class(SLOT, GAME, OFF, JOBS[UNIT.get(SLOT, "job", OFF)], "JID_" + SPEC["job"].removeprefix("JID_"))
    if "items" in SPEC:
      it1_inventory(SLOT, GAME, OFF, SPEC["items"])
    if "worn" in SPEC:
      ID, ROW = GAME.items["IID_" + SPEC["worn"].removeprefix("IID_")]
      INVENTORY = bytearray(UNIT.get(SLOT, "items", OFF))
      PLACE = next(i for i in range(4, 8) if not ITEM_SLOT.unpack_from(INVENTORY, i * ITEM_SLOT.size)[0])
      ITEM_SLOT.pack_into(INVENTORY, PLACE * ITEM_SLOT.size, ID, item_uses(GAME, ROW), 0x80)
      UNIT.put(SLOT, "items", bytes(INVENTORY), OFF)
    for KEY, FIELD in (("hp", "hp"), ("exp", "experience"), ("lv", "level"), ("gauge", "gauge")):
      if KEY in SPEC:
        UNIT.put(SLOT, FIELD, int(SPEC[KEY]), OFF)
    for KEY, i in (("mhp", 0), ("str", 1), ("mag", 2), ("skl", 3), ("spd", 4), ("lck", 5), ("def", 6), ("res", 7)):
      if KEY in SPEC:
        GAINS = list(UNIT.get(SLOT, "gains", OFF))
        GAINS[i] = min(127, GAINS[i] + int(SPEC[KEY]))
        UNIT.put(SLOT, "gains", tuple(GAINS), OFF)
    if "status" in SPEC:
      WORD = 0
      for PART in SPEC["status"].split(":"):
        NAME, _, TURNS = PART.partition(".")
        WORD |= int(TURNS or 1) << IT1_STATES[NAME]
      UNIT.put(SLOT, "status", U32.pack(WORD), OFF)
    if "skills" in SPEC:
      WORDS = list(Struct(">4I").unpack(UNIT.get(SLOT, "skills", OFF)))
      for NAME in SPEC["skills"].split(":"):
        BIT = GAME.skills["SID_" + NAME.removeprefix("SID_")]
        WORDS[BIT // 32] |= 1 << (BIT % 32)
      UNIT.put(SLOT, "skills", Struct(">4I").pack(*WORDS), OFF)
    if "ai" in SPEC:
      AI = bytearray(UNIT.get(SLOT, "ai", OFF))
      for i, VALUE in enumerate(SPEC["ai"].split(":")):
        AI[i] = int(VALUE)
      UNIT.put(SLOT, "ai", bytes(AI), OFF)
    if "opens" in SPEC:
      FLAGS = UNIT.get(SLOT, "ai_flags", OFF) | (int(SPEC["opens"]) & 1) * UNIT_AI_OPENS_DOORS | (int(SPEC["opens"]) >> 1) * UNIT_AI_OPENS_CHESTS
      UNIT.put(SLOT, "ai_flags", FLAGS, OFF)
    META["units"].append(dict(key=ACTIVE[OFF][0], person=PEOPLE[ACTIVE[OFF][1]], x=XY[0], y=XY[1]))
  CURSORS = bytearray(BMST.get(SLOT, "cursors", BM))
  CURSORS[0:2] = bytes(FIRST)
  BMST.put(SLOT, "cursors", bytes(CURSORS), BM)
  return META, CHOSEN[0], FIRST


def dc2_place(TILES, STATE, ACTIVE, ACTOR, TARGET, SPEC):
  # tiles for a pair of the ts3-dc2 fixture: the arena (the defender's tile picks it) or the attacker's tile it asks for, away from every other unit, on ground a unit can stand on
  DIST = int(SPEC.get("dist", 1))
  OTHERS = [(X, Y) for OFF, (_, _, X, Y, _) in ACTIVE.items() if OFF not in (ACTOR, TARGET)]

  def standable(XY):
    MASK = [STATE.get(f"cc3.adj.{XY[0] + DX}.{XY[1] + DY}") for DX, DY in ((-1, 0), (1, 0), (0, 1), (0, -1))]
    return any(V is not None and int(V) & BIT for V, BIT in zip(MASK, (2, 1, 8, 4)))

  def open_line(A, D):
    # an attack passes no wall, so every step from the attacker to the defender has to be open
    DX, DY = (D[0] > A[0]) - (D[0] < A[0]), (D[1] > A[1]) - (D[1] < A[1])
    BIT = {(-1, 0): 1, (1, 0): 2, (0, 1): 4, (0, -1): 8}[DX, DY]
    return all(int(STATE.get(f"cc3.adj.{A[0] + DX * i}.{A[1] + DY * i}", 0)) & BIT for i in range(DIST))

  # the map's edge rows are out of the cursor's reach, the units the chapter placed itself are inside
  XS, YS = zip(*((X, Y) for _, _, X, Y, FACTION in ACTIVE.values() if FACTION < 4))
  inside = lambda XY: min(XS) <= XY[0] <= max(XS) and min(YS) <= XY[1] <= max(YS)

  BEST = None
  for A, (_, _, ARENA) in TILES.items():
    if "tile" in SPEC and A != tuple(map(int, SPEC["tile"].split("."))) or A in OTHERS:
      continue
    for D in ((A[0] + DIST, A[1]), (A[0] - DIST, A[1]), (A[0], A[1] + DIST), (A[0], A[1] - DIST)):
      if D not in TILES or "arena" in SPEC and TILES[D][2] != SPEC["arena"]:
        continue
      NEAR = min((abs(A[0] - X) + abs(A[1] - Y) for X, Y in OTHERS), default=99)
      SCORE = (D not in OTHERS, open_line(A, D), inside(A) + inside(D), "arena" not in SPEC or ARENA == SPEC["arena"], standable(A) + standable(D), min(NEAR, 4), -abs(A[0] - ACTIVE[ACTOR][2]) - abs(A[1] - ACTIVE[ACTOR][3]))
      if BEST is None or SCORE > BEST[0]:
        BEST = SCORE, A, D
  if BEST is None:
    raise ValueError(f"no tiles for {SPEC}")
  return BEST


def dc2_battles(SLOT, GAME, PARTS, ACTIVE, STATE, LORD, PUT, DISARM, BM, TILES):
  GLOBAL, *PAIRS = PARTS
  if "difficulty" in GLOBAL:
    HEADERS[NATIVE].put(SLOT, "difficulty", int(GLOBAL["difficulty"]))
  if "fog" in GLOBAL:
    MAP = bytearray(MDST.get(SLOT, "state", BM + BMST.size + 4))
    MAP[1] = int(GLOBAL["fog"])
    MDST.put(SLOT, "state", bytes(MAP), BM + BMST.size + 4)
  BY_PERSON = {ID: (NAME, ROW) for NAME, (ID, ROW) in GAME.people.items()}

  def skill_words(OFFSET, NAMES=()):
    WORDS = list(Struct(">4I").unpack(UNIT.get(SLOT, "skills", OFFSET)))
    for NAME in NAMES:
      BIT = GAME.skills[NAME if NAME.startswith("SID_") else "SID_" + NAME]
      WORDS[BIT // 32] |= 1 << (BIT % 32)
    UNIT.put(SLOT, "skills", Struct(">4I").pack(*WORDS), OFFSET)
    return WORDS

  PLAYERS = [OFF for OFF, (*_, FACTION) in ACTIVE.items() if FACTION == 0]
  NAMED = [OFF for SPEC in PAIRS if "unit" in SPEC for OFF in PLAYERS if BY_PERSON[ACTIVE[OFF][1]][0] == SPEC["unit"]]
  # the lord fights only when there are not enough others, events look for him and he brings his own model
  PLAYERS.remove(LORD)
  if len(PLAYERS) < len(PAIRS) + sum("heal" in SPEC for SPEC in PAIRS):
    PLAYERS.insert(0, LORD)
  if NAMED:
    if len(NAMED) != len(PAIRS) or NAMED != sorted(NAMED):
      raise ValueError("either every attacker is named, in list order, or none")
    PLAYERS = NAMED
  PLAIN, _ = GAME.people["PID_ZAKO"]
  # no boss, a chapter's named enemies talk before they fight
  ENEMIES = [OFF for OFF, (*_, FACTION) in ACTIVE.items() if FACTION == 1 and not skill_words(OFF)[0] & 0xC0]
  ENEMIES += [OFF for OFF, (*_, FACTION) in ACTIVE.items() if FACTION == 1 and OFF not in ENEMIES]
  META = {"pairs": []}
  FIRST = None
  FIGHTERS = []
  for i, SPEC in enumerate(PAIRS):
    ACTOR = PLAYERS[i]
    FIGHTERS.append(ACTOR)
    TARGET = PLAYERS[-1 - i] if "heal" in SPEC else ENEMIES.pop(0)
    if "job" not in SPEC and "weapon" not in SPEC:
      # a unit as it is, with its first weapon at that weapon's shortest range
      HELD = ITEM_SLOT.unpack_from(UNIT.get(SLOT, "items", ACTOR))[0]
      NAME, ROW = next(((N, R) for N, (ID, R) in GAME.items.items() if ID == HELD), (None, None))
      if NAME:
        SPEC = dict(SPEC, weapon=NAME, dist=SPEC.get("dist", max(1, ITEM.get(GAME.db.data, "combat", ROW)[3])))
    SCORE, A, D = dc2_place(TILES, STATE, ACTIVE, ACTOR, TARGET, SPEC)
    # whoever holds the only tile of an arena changes places with the defender
    HOLDER = next((OFF for OFF, (_, _, X, Y, _) in ACTIVE.items() if (X, Y) == D and OFF not in (ACTOR, TARGET)), None)
    if HOLDER is not None:
      PUT(HOLDER, ACTIVE[TARGET][2:4])
      ACTIVE[HOLDER] = ACTIVE[HOLDER][:2] + ACTIVE[TARGET][2:4] + ACTIVE[HOLDER][4:]
    for OFF, XY in ((ACTOR, A), (TARGET, D)):
      PUT(OFF, XY)
      ACTIVE[OFF] = ACTIVE[OFF][:2] + XY + ACTIVE[OFF][4:]
    CALL = {KEY: SPEC[KEY] for KEY in ("job", "weapon", "tjob", "tweapon", "hp", "thp", "dist") if KEY in SPEC}
    CALL.update(_actor=ACTOR, _target=TARGET)
    if "combat_window" in GLOBAL:
      CALL["combat_window"] = GLOBAL["combat_window"]
    ROW, *_ = seed_battle_fixture(SLOT, GAME, "bf1", ACTIVE, STATE, LORD, PUT, DISARM, BM, CALL, TILES)
    skill_words(ACTOR, SPEC["skills"].split(":") if "skills" in SPEC else ())
    skill_words(TARGET, SPEC["tskills"].split(":") if "tskills" in SPEC else ())
    for KEY, FIELD in (("exp", "experience"), ("lv", "level"), ("gauge", "gauge")):
      if KEY in SPEC:
        UNIT.put(SLOT, FIELD, int(SPEC[KEY]), ACTOR)
    if "skl" in SPEC:
      GAINS = list(UNIT.get(SLOT, "gains", ACTOR))
      GAINS[3] = min(127, GAINS[3] + int(SPEC["skl"]))
      UNIT.put(SLOT, "gains", tuple(GAINS), ACTOR)
    # a named person keeps the model of its own class, so a fighter with a chosen class becomes a nameless soldier
    for KEY, OFF in (("job", ACTOR), ("tjob", TARGET)):
      if KEY in SPEC and OFF != LORD and not (KEY == "job" and "unit" in SPEC):
        UNIT.put(SLOT, "person", PLAIN, OFF)
    META["pairs"].append(dict(actor=ROW["actor_name"], target=ROW["target_name"], a=A, d=D, arena=TILES[D][2], score=SCORE[:6], weapon=ROW["weapon"]))
    FIRST = FIRST or (ACTOR, TARGET, A)
  if FIRST is None:
    return META, LORD, None, ACTIVE[LORD][2:4]
  # the others have moved already, so X only stops at the fighters
  for OFF, (*_, FACTION) in ACTIVE.items():
    if FACTION == 0 and OFF not in FIGHTERS:
      FLAGS, = U32.unpack(UNIT.get(SLOT, "flags", OFF))
      UNIT.put(SLOT, "flags", U32.pack(FLAGS | 0x21), OFF)
  META["target"] = ACTIVE[FIRST[1]][0]
  return META, *FIRST


def seed_battle_fixture(SLOT, GAME, VARIANT, ACTIVE, STATE, LORD, PUT, DISARM, BM, SPEC=None, TILES=None):
  BY_PERSON = {ID: (NAME, ROW) for NAME, (ID, ROW) in GAME.people.items()}
  BY_JOB = {ID: ROW for ID, ROW in GAME.jobs.values()}
  BY_ITEM = {ID: ROW for ID, ROW in GAME.items.values()}
  PLAYERS = [OFF for OFF, (*_, FACTION) in ACTIVE.items() if FACTION == 0]

  def has_skill(OFFSET, BIT):
    WORDS = Struct(">4I").unpack(UNIT.get(SLOT, "skills", OFFSET))
    return bool(WORDS[BIT // 32] & (1 << (BIT % 32)))

  SKILL = {"counter": 0x37, "adept": 0x32, "miracle": 0x2E, "laguz": 8, "transform": 8}.get(VARIANT)
  RANK_TYPE = {"death": 1, "promotion": 2, "effective": 2}.get(VARIANT)
  ACTOR = LORD
  if VARIANT == "bf1":
    ACTOR = (SPEC or {}).get("_actor") or next((OFF for OFF in PLAYERS if BY_PERSON[ACTIVE[OFF][1]][0] == (SPEC or {}).get("unit", "PID_IKE")), None)
  elif SKILL is not None:
    ELIGIBLE = [OFF for OFF in PLAYERS if has_skill(OFF, SKILL)]
    if VARIANT in ("laguz", "transform"):
      ELIGIBLE.sort(key=lambda OFF: PERSON.get(GAME.db.data, "gauge", BY_PERSON[ACTIVE[OFF][1]][1]),
        reverse=VARIANT == "laguz")
    ACTOR = next(iter(ELIGIBLE), None)
  elif RANK_TYPE is not None:
    ACTOR = next((OFF for OFF in PLAYERS if UNIT.get(SLOT, "ranks", OFF)[RANK_TYPE]
      and not has_skill(OFF, 2)), None)
  if VARIANT == "knight":
    # uc2: the cavalier oscar, whose next class leaves a weapon type to the player
    ACTOR = next((OFF for OFF in PLAYERS if BY_PERSON[ACTIVE[OFF][1]][0] == "PID_OSCAR"), None)
  if ACTOR is None:
    raise ValueError(f"no deployed actor for {VARIANT}")
  ACTOR_NAME, _ = BY_PERSON[ACTIVE[ACTOR][1]]
  META = dict(variant=VARIANT, actor=ACTIVE[ACTOR][0], actor_name=ACTOR_NAME,
    actor_slot=int(ACTIVE[ACTOR][0].rsplit(".", 1)[1]),
    actor_hp=UNIT.get(SLOT, "hp", ACTOR), actor_level=UNIT.get(SLOT, "level", ACTOR),
    actor_class=UNIT.get(SLOT, "job", ACTOR))
  X, Y = ACTIVE[ACTOR][2:4]
  OCCUPIED = {(UX, UY): OFF for OFF, (_, _, UX, UY, _) in ACTIVE.items()}

  def equip(OFFSET, NAME, USES=None):
    ID, ROW = GAME.items[NAME]
    ITEM_TYPE = GAME.item_types[GAME.db.strings(ITEM, "type", ROW)[0]]
    RANK, = GAME.db.strings(ITEM, "rank", ROW)
    if USES is None:
      USES = ITEM.get(GAME.db.data, "uses", ROW)
    INVENTORY = bytearray(UNIT.get(SLOT, "items", OFFSET))
    if RANK in RANK_VALUES and ITEM_TYPE < 8:
      RANKS = bytearray(UNIT.get(SLOT, "ranks", OFFSET))
      RANKS[ITEM_TYPE] = max(RANKS[ITEM_TYPE], RANK_VALUES[RANK])
      UNIT.put(SLOT, "ranks", bytes(RANKS), OFFSET)
    INDEX = 4 if ITEM_TYPE >= 10 else 0
    EQUIPPED = ITEM_TYPE < 7 or (INDEX == 0 and has_skill(OFFSET, 8))
    ITEM_SLOT.pack_into(INVENTORY, INDEX * ITEM_SLOT.size, ID, USES, 0x80 if EQUIPPED else 0)
    UNIT.put(SLOT, "items", bytes(INVENTORY), OFFSET)
    return ID, USES

  def job_name(OFFSET):
    ROW = BY_JOB[UNIT.get(SLOT, "job", OFFSET)]
    return GAME.db.strings(JOB, "name", ROW)[0]

  def set_job(OFFSET, NAME):
    ID = change_class(SLOT, GAME, OFFSET, job_name(OFFSET), NAME)
    META["actor_class"] = ID

  if VARIANT == "bf1":
    if "combat_window" in (SPEC or {}):
      # the second option byte holds the combat window in its top two bits
      OPTIONS = bytearray(BMST.get(SLOT, "options", BM))
      OPTIONS[1] = (OPTIONS[1] & 0x3F) | (int(SPEC["combat_window"]) & 3) << 6
      BMST.put(SLOT, "options", bytes(OPTIONS), BM)
    return bf1_battle(SLOT, GAME, SPEC or {}, TILES or {}, ACTIVE, ACTOR, META, PUT, DISARM, equip, set_job, job_name)

  if VARIANT in ("promotion", "knight"):
    # fn_801983cc registers the class-change item effect
    PROMOTE_EFFECT = cstring(GAME.dol.read(0x80284285, 0x3C - 0x1D), 0x28 - 0x1D)
    ITEM_NAME = PROMOTE_EFFECT.removesuffix("_UFX")
    META["weapon_id"], META["uses"] = equip(ACTOR, ITEM_NAME)
    META["weapon"] = ITEM_NAME
    NEXT, = GAME.db.strings(JOB, "next", GAME.jobs[job_name(ACTOR)][1])
    META["next_class"] = GAME.jobs[NEXT][0]
    return META, ACTOR, None, (X, Y)

  if VARIANT in ("transform", "laguz"):
    BASE, = GAME.db.strings(PERSON, "job", BY_PERSON[ACTIVE[ACTOR][1]][1])
    NEXT, = GAME.db.strings(JOB, "next", GAME.jobs[BASE][1])
    if VARIANT == "transform":
      set_job(ACTOR, BASE)
      UNIT.put(SLOT, "gauge", 16, ACTOR)
      META["next_class"] = GAME.jobs[NEXT][0]
      return META, ACTOR, None, (X, Y)
    set_job(ACTOR, NEXT)
    UNIT.put(SLOT, "gauge", 20, ACTOR)
    ITEM_NAME, = GAME.db.strings(JOB, "innate_weapon", GAME.jobs[NEXT][1])
    META["weapon_id"], META["uses"] = equip(ACTOR, ITEM_NAME)
    META["weapon"] = ITEM_NAME

  ENEMIES = [OFF for OFF, (*_, FACTION) in ACTIVE.items() if FACTION == 1]
  ENEMY_WEAPON = None
  if VARIANT in ("death", "gameover", "counter", "triangle", "miracle"):
    ENEMY_WEAPON = "IID_IRONAXE" if VARIANT == "triangle" else "IID_SILVERAXE"
    if VARIANT == "miracle":
      ENEMY_WEAPON = "IID_SILVERLANCE"
    TYPE = GAME.db.strings(ITEM, "type", GAME.items[ENEMY_WEAPON][1])
    ENEMIES = [OFF for OFF in ENEMIES if any(
      ID and GAME.db.strings(ITEM, "type", BY_ITEM[ID]) == TYPE
      for ID, _, _ in ITEM_SLOT.iter_unpack(UNIT.get(SLOT, "items", OFF)))]
  if VARIANT == "effective":
    # fn_8001dbdc maps this tag to the armor effectiveness bit
    ARMOR = cstring(GAME.dol.read(0x80271598 + 0x13B, 0x141 - 0x13B), 0)
    ENEMIES = [OFF for OFF in ENEMIES if ARMOR in GAME.db.strings(
      JOB, "attributes", GAME.jobs[job_name(OFF)][1])]
  if not ENEMIES:
    raise ValueError(f"no eligible enemy for {VARIANT}")
  TARGET = min(ENEMIES, key=lambda OFF: abs(ACTIVE[OFF][2] - X) + abs(ACTIVE[OFF][3] - Y))

  def adjacent_tile(ANCHOR, MOVER):
    KEY, _, AX, AY, _ = ACTIVE[ANCHOR]
    MASK = int(STATE[KEY + ".adjacency"])
    NEIGHBORS = [(AX + DX, AY + DY) for BIT, DX, DY in ((2, 1, 0), (1, -1, 0), (4, 0, 1), (8, 0, -1))
      if MASK & BIT]
    return next((XY for XY in NEIGHBORS if OCCUPIED.get(XY, MOVER) == MOVER), None)

  DEST = adjacent_tile(ACTOR, TARGET)
  if DEST is not None:
    PUT(TARGET, DEST)
  else:
    DEST = adjacent_tile(TARGET, ACTOR)
    if DEST is None:
      raise ValueError(f"no free tile for a fight with {ACTOR_NAME}")
    PUT(ACTOR, DEST)
    X, Y = DEST
  ITEM_NAME = {"adept": "IID_WIND",
    "death": "IID_IRONLANCE", "counter": "IID_IRONAXE",
  }.get(VARIANT, "IID_IRONSWORD")
  if VARIANT == "critical":
    ITEM_NAME = max((NAME for NAME, (_, ROW) in GAME.items.items()
      if GAME.item_types.get(GAME.db.strings(ITEM, "type", ROW)[0]) == 0
      and GAME.db.strings(ITEM, "rank", ROW)[0] in ("E", "D", "C")),
      key=lambda NAME: ITEM.get(GAME.db.data, "combat", GAME.items[NAME][1])[2])
  elif VARIANT == "effective":
    ITEM_NAME = next(NAME for NAME, (_, ROW) in GAME.items.items()
      if GAME.item_types.get(GAME.db.strings(ITEM, "type", ROW)[0]) == 2
      and ARMOR in GAME.db.strings(ITEM, "attributes", ROW))
  if VARIANT != "laguz":
    if VARIANT == "miracle":
      NEXT, = GAME.db.strings(JOB, "next", GAME.jobs[job_name(ACTOR)][1])
      if NEXT:
        set_job(ACTOR, NEXT)
    DISARM(ACTOR)
    META["weapon_id"], META["uses"] = equip(ACTOR, ITEM_NAME, 1 if VARIANT == "break" else None)
    META["weapon"] = ITEM_NAME

  DISARM(TARGET)
  if ENEMY_WEAPON:
    META["target_weapon_id"], META["target_uses"] = equip(TARGET, ENEMY_WEAPON)
    META["target_weapon"] = ENEMY_WEAPON
  if VARIANT == "triangle":
    # the signed hit and might deltas used by fn_801a8454
    A, D = (GAME.item_types[GAME.db.strings(ITEM, "subtype", GAME.items[NAME][1])[0]]
      for NAME in (ITEM_NAME, ENEMY_WEAPON))
    TRIANGLE = Struct(">4b")
    MODIFIERS = {}
    for FIRST, SECOND, HIT, MIGHT in TRIANGLE.iter_unpack(GAME.dol.read(0x802A1368, 14 * TRIANGLE.size)):
      if FIRST < 0:
        break
      MODIFIERS[FIRST, SECOND] = (HIT, MIGHT)
    META["triangle_actor_hit"], META["triangle_actor_damage"] = MODIFIERS[A, D]
    META["triangle_target_hit"], META["triangle_target_damage"] = MODIFIERS[D, A]

  if VARIANT in ("kill", "level"):
    UNIT.put(SLOT, "hp", 1, TARGET)
  if VARIANT in ("death", "gameover", "miracle"):
    UNIT.put(SLOT, "hp", 1 if VARIANT != "miracle" else 2, ACTOR)
  if VARIANT == "level":
    UNIT.put(SLOT, "experience", 99, ACTOR)
  if VARIANT == "paragon":
    WORDS = Struct(">4I")
    SKILLS = list(WORDS.unpack(UNIT.get(SLOT, "skills", ACTOR)))
    SKILLS[0] |= 1 << 0xB
    UNIT.put(SLOT, "skills", WORDS.pack(*SKILLS), ACTOR)
    # fn_800363e8 uses the difficulty base and promoted-level adjustment
    DIFFICULTY = HEADERS[NATIVE].get(SLOT, "difficulty")
    BASE, = Struct(">b").unpack_from(GAME.db.data, GAME.db.symbols["GameData"] + 4 + DIFFICULTY)
    ACTOR_LV = UNIT.get(SLOT, "level", ACTOR) + 20 * has_skill(ACTOR, 2)
    TARGET_LV = UNIT.get(SLOT, "level", TARGET) + 20 * has_skill(TARGET, 2)
    META["paragon_gain"] = min(100, 2 * max(1, (BASE + TARGET_LV - ACTOR_LV + 1) // 2))
  if VARIANT == "map":
    OPTIONS = bytearray(BMST.get(SLOT, "options", BM))
    OPTIONS[0] = (OPTIONS[0] & 0x3F) | 0x40
    BMST.put(SLOT, "options", bytes(OPTIONS), BM)

  META.update(target=ACTIVE[TARGET][0], target_name=BY_PERSON[ACTIVE[TARGET][1]][0],
    actor_hp=UNIT.get(SLOT, "hp", ACTOR), target_hp=UNIT.get(SLOT, "hp", TARGET),
    actor_class=UNIT.get(SLOT, "job", ACTOR), target_class=UNIT.get(SLOT, "job", TARGET),
    target_level=UNIT.get(SLOT, "level", TARGET), next_level=UNIT.get(SLOT, "level", ACTOR) + 1)
  return META, ACTOR, TARGET, (X, Y)


def replay_suspend(CARD, GAME, CHAPTER, FIXTURE, STATE, SPEC=None, TILES=None, ENGINE="port"):
  HDR = HEADERS[NATIVE]
  game_slot(CARD)
  SLOTS = [START for START in SUSPEND_STARTS if HDR.get(CARD, "state", START) == 3
    and HDR.get(CARD, "kind", START) == 8 and HDR.get(CARD, "chapter", START) == CHAPTER]
  if len(SLOTS) != 1:
    raise ValueError("expected one game-written Suspend for the requested chapter")
  START, = SLOTS
  SLOT = bytearray(CARD[START:START + SUSPEND_SIZE])
  if tuple(HDR.get(SLOT, N) for N in ("magic", "version", "size", "crc")) != (
      0x46453858, 0x20050801, SUSPEND_SIZE, crc32(SLOT[HDR.size:])):
    raise ValueError("invalid Suspend signature, version, size or checksum")
  BM, CURSOR = stream_offsets(SLOT)
  inspect_units(SLOT)
  if (STATE.get("map.chapter") != str(CHAPTER) or BMST.get(SLOT, "chapter", BM) != CHAPTER
      or BMST.get(SLOT, "phase", BM) != 0):
    raise ValueError("Suspend must be from the requested chapter in player phase")
  ACTIVE = {}
  STREAM = CURSOR
  for i in range(1, UNIT_SLOTS + 1):
    PID, = U16.unpack_from(SLOT, CURSOR)
    if PID:
      X, Y, HP, FACTION = (UNIT.get(SLOT, N, CURSOR) for N in ("x", "y", "hp", "faction"))
      KEY = f"unit.{i:03}"
      if X < 64 and Y < 64 and HP > 0 and FACTION < 4:
        # df5: enemy hit points come from the random state, which the game seeds from the clock when a chapter loads, so a card
        # the original wrote only has to agree on the person, the tile and the side
        FIELDS = ("person", "x", "y", "faction") if ENGINE == "dolphin" else ("person", "x", "y", "hp", "faction")
        VALUES = (PID, X, Y, FACTION) if ENGINE == "dolphin" else (PID, X, Y, HP, FACTION)
        if tuple(int(STATE[KEY + "." + N]) for N in FIELDS) != VALUES:
          raise ValueError(f"{KEY}: Suspend differs from the setup checkpoint")
        ACTIVE[CURSOR] = (KEY, PID, X, Y, FACTION)
    CURSOR += UNIT.size if PID else U16.size

  if FIXTURE == "ce1-part-four":
    return chapter_eighteen_part_four(CARD, SLOT, GAME, CHAPTER, BM, STREAM)
  if FIXTURE.startswith("ce1-"):
    META = chapter_end_suspend(SLOT, GAME, CHAPTER, FIXTURE[4:], STATE, BM, STREAM, ACTIVE)
    HDR.put(SLOT, "crc", crc32(SLOT[HDR.size:]))
    return CARD[:START] + SLOT + CARD[START + SUSPEND_SIZE:], META

  def unit(NAME):
    ID, _ = GAME.people[NAME]
    FOUND = [OFF for OFF, (_, PID, _, _, _) in ACTIVE.items() if PID == ID]
    if len(FOUND) != 1:
      raise ValueError(f"expected one active {NAME}")
    return FOUND[0]

  def items(OFFSET):
    return list(ITEM_SLOT.iter_unpack(UNIT.get(SLOT, "items", OFFSET)))

  def disarm(OFFSET):
    INVENTORY = UNIT.get(SLOT, "items", OFFSET)
    WEAPONS = 4 * ITEM_SLOT.size
    UNIT.put(SLOT, "items", bytes(WEAPONS) + INVENTORY[WEAPONS:], OFFSET)

  def put(OFFSET, XY):
    UNIT.put(SLOT, "x", XY[0], OFFSET)
    UNIT.put(SLOT, "y", XY[1], OFFSET)

  OCCUPIED = {(X, Y): OFF for OFF, (_, _, X, Y, _) in ACTIVE.items()}

  def move(OFFSET, DEST):
    OLD_XY = ACTIVE[OFFSET][2:4]
    OTHER = OCCUPIED.get(DEST)
    if OTHER is not None and OTHER != OFFSET:
      put(OTHER, OLD_XY)
    put(OFFSET, DEST)
    return DEST

  def beside(OFFSET, ANCHOR):
    KEY, _, X, Y, _ = ACTIVE[ANCHOR]
    MASK = int(STATE[KEY + ".adjacency"])
    NEIGHBORS = [(X + DX, Y + DY) for BIT, DX, DY in ((1, -1, 0), (2, 1, 0), (4, 0, 1), (8, 0, -1))
      if MASK & BIT]
    OLD_XY = ACTIVE[OFFSET][2:4]
    if OLD_XY in NEIGHBORS:
      return OLD_XY
    DEST = next((XY for XY in NEIGHBORS if XY in OCCUPIED and ACTIVE[OCCUPIED[XY]][4] == ACTIVE[ANCHOR][4]), None)
    if DEST is None:
      DEST = next((XY for XY in NEIGHBORS if XY not in OCCUPIED), None)
    if DEST is None:
      raise ValueError(f"{KEY}: no tile for an adjacent replay unit")
    return move(OFFSET, DEST)

  def standable(X, Y):
    # cc3: a tile some passable neighbour reports as passable, from the setup checkpoint's cc3.adj rows
    for BIT, OX, OY in ((1, -1, 0), (2, 1, 0), (4, 0, 1), (8, 0, -1)):
      MASK = STATE.get(f"cc3.adj.{X + OX}.{Y + OY}")
      if MASK is not None and int(MASK) & {1: 2, 2: 1, 4: 8, 8: 4}[BIT]:
        return True
    return False

  def free_tile(CX, CY, DISTANCE, AVOID):
    # cc3: a free standable tile at this Manhattan distance of (CX, CY), farthest from the AVOID tiles
    FOUND = []
    for X in range(64):
      for Y in range(64):
        if (X, Y) in OCCUPIED or f"cc3.adj.{X}.{Y}" not in STATE or abs(X - CX) + abs(Y - CY) != DISTANCE:
          continue
        if standable(X, Y):
          FOUND.append((min((abs(X - EX) + abs(Y - EY) for EX, EY in AVOID), default=99), X, Y))
    if not FOUND:
      raise ValueError(f"no free tile at distance {DISTANCE} of {CX},{CY}")
    return max(FOUND)[1:]

  def flag_event(FLAG):
    return "event." + "".join(chr(B) if 32 <= B < 127 and B != 37 else f"%{B:02X}"
      for B in FLAG.encode("cp932", errors="surrogateescape"))

  META = {"chapter": CHAPTER, "next_chapter": CHAPTER + 1}
  LORD = unit("PID_IKE")
  ACTOR = LORD
  if FIXTURE == "ts3-dc2":
    BATTLE_META, ACTOR, TARGET, POS = dc2_battles(SLOT, GAME, SPEC, ACTIVE, STATE, LORD, put, disarm, BM, TILES)
    META.update(BATTLE_META)
  elif FIXTURE == "ts3-it1":
    ITEM_META, ACTOR, POS = it1_units(SLOT, GAME, SPEC, CHAPTER, ACTIVE, STATE, put, BM)
    META.update(ITEM_META)
  elif FIXTURE.startswith("ts3-"):
    VARIANT = FIXTURE.removeprefix("ts3-")
    BATTLE_META, ACTOR, TARGET, POS = seed_battle_fixture(
      SLOT, GAME, VARIANT, ACTIVE, STATE, LORD, put, disarm, BM, SPEC, TILES)
    META.update(BATTLE_META)
  elif FIXTURE in ("visit", "seize", "fz1-convoy"):
    COMMAND = 13 if FIXTURE == "seize" else 9
    EVENTS = [EVENT for EVENT in GAME.action_events(CHAPTER, 5, 3) if EVENT[2] == COMMAND]
    if not EVENTS:
      raise ValueError(f"chapter {CHAPTER} has no {FIXTURE} event")
    _, _, AX, AY, _ = ACTIVE[ACTOR]
    # fz1: the first village of chapter 10 gives a supply item, the nearest one a staff
    X, Y, _, FLAG = EVENTS[0] if FIXTURE == "fz1-convoy" else min(EVENTS, key=lambda EVENT: abs(EVENT[0] - AX) + abs(EVENT[1] - AY))
    POS = move(ACTOR, (X, Y))
    META["goal_x"], META["goal_y"] = POS
    if FIXTURE == "fz1-convoy":
      # fz1: the visitor's four supply slots and the convoy are full. the convoy holds one Ragnell among full Brave Swords, so the item
      # it has to throw away shows which value it gave the unique sword
      IID, ROW = GAME.items["IID_VULNERARY"]
      SUPPLIES = bytearray(UNIT.get(SLOT, "items", ACTOR))
      for i in range(4, 8):
        ITEM_SLOT.pack_into(SUPPLIES, i * ITEM_SLOT.size, IID, item_uses(GAME, ROW), 0)
      UNIT.put(SLOT, "items", bytes(SUPPLIES), ACTOR)
      TAG = SLOT.index(b"SOKO", STREAM)
      convoy_slots(SLOT, TAG)
      COMMON, UNIQUE = ((GAME.items[NAME][0], item_uses(GAME, GAME.items[NAME][1]), 0) for NAME in ("IID_BRAVESWORD", "IID_RAGNELL"))
      for i in range(CONVOY_SLOTS):
        ITEM_SLOT.pack_into(SLOT, TAG + 4 + i * ITEM_SLOT.size, *(UNIQUE if i == 100 else COMMON))
      META.update(common_item=COMMON[0], unique_item=UNIQUE[0], sent_item=GAME.items["IID_MDDROP"][0])
    if FIXTURE != "seize":
      disarm(ACTOR)
      META["event"] = "event." + "".join(
        chr(BYTE) if 32 <= BYTE < 127 and BYTE != 37 else f"%{BYTE:02X}"
        for BYTE in FLAG.encode("cp932", errors="surrogateescape"))
  elif FIXTURE == "cc3-door":
    # cc3: the lord holds a door key and stands on a passable tile beside the nearest door (command 11, flag Fxxyy)
    DOORS = [EVENT for EVENT in GAME.action_events(CHAPTER, 5, 3) if EVENT[2] == 11]
    if not DOORS:
      raise ValueError(f"chapter {CHAPTER} has no door event")
    _, _, AX, AY, _ = ACTIVE[ACTOR]
    DX, DY, _, FLAG = min(DOORS, key=lambda EVENT: abs(EVENT[0] - AX) + abs(EVENT[1] - AY))
    MASK = int(STATE[f"cc3.adj.{DX}.{DY}"])
    TILES = [(DX + OX, DY + OY) for BIT, OX, OY in ((1, -1, 0), (2, 1, 0), (4, 0, 1), (8, 0, -1)) if MASK & BIT]
    TILES = [XY for XY in TILES if XY not in OCCUPIED or OCCUPIED[XY] == ACTOR]
    if not TILES:
      raise ValueError(f"door {FLAG} has no free passable neighbour")
    disarm(ACTOR)
    KEY_ID, KEY_ROW = GAME.items["IID_DOORKEY"]
    KEY_ITEMS = bytearray(UNIT.get(SLOT, "items", ACTOR))
    FREE = next((i for i, (IID, _, _) in enumerate(items(ACTOR)) if IID == 0), None)
    if FREE is None:
      raise ValueError("the lord has no free item slot")
    ITEM_SLOT.pack_into(KEY_ITEMS, FREE * ITEM_SLOT.size, KEY_ID, ITEM.get(GAME.db.data, "uses", KEY_ROW), 0)
    UNIT.put(SLOT, "items", bytes(KEY_ITEMS), ACTOR)
    POS = move(ACTOR, TILES[0])
    META.update(goal_x=POS[0], goal_y=POS[1], door_x=DX, door_y=DY, door_item=KEY_ID,
      key_slot=f"{ACTIVE[ACTOR][0]}.item.{FREE}",
      event=flag_event(FLAG))
  elif FIXTURE in ("fz1-fragile", "fz1-fragile-strong"):
    # fz1: the lord stands beside the breakable wall (SetFragile x, y, hp) with the fewest enemies near it, strong with more strength
    if FIXTURE == "fz1-fragile-strong":
      GAINS = list(UNIT.get(SLOT, "gains", ACTOR))
      GAINS[1] += 5
      UNIT.put(SLOT, "gains", tuple(GAINS), ACTOR)
    WALLS = [ARGS for FN, ARGS in GAME.calls(GAME.chapters[CHAPTER - 1][1]).values() if FN == "SetFragile"]
    if not WALLS:
      raise ValueError(f"chapter {CHAPTER} has no breakable object")
    ENEMIES = [(X, Y) for _, _, X, Y, FACTION in ACTIVE.values() if FACTION == 1]
    PLACES = []
    for X, Y, WALL_HP in WALLS:
      try:
        TX, TY = free_tile(X, Y, 1, ENEMIES)
      except ValueError:
        continue
      PLACES.append((min((abs(TX - EX) + abs(TY - EY) for EX, EY in ENEMIES), default=99), TX, TY, X, Y, WALL_HP))
    if not PLACES:
      raise ValueError(f"chapter {CHAPTER} has no free tile beside a breakable object")
    _, TX, TY, X, Y, WALL_HP = max(PLACES)
    POS = move(ACTOR, (TX, TY))
    META.update(goal_x=TX, goal_y=TY, wall=f"{X}.{Y}", wall_hp=WALL_HP)
  elif FIXTURE in ("cc3-siege", "cc3-onager", "cc3-silence", "cc3-bk", "fz1-sleep"):
    # cc3: the lord stands on a free passable tile in range of an enemy that holds a siege weapon tile or a Silence staff
    if FIXTURE == "cc3-bk":
      # the Black Knight's attack AI (key 116) is the only user of AiAttackRanged and its minimum range check
      BK_ID = GAME.people["PID_BLACKKNIGHT"][0]
      SHOOTERS = [(OFF, "PID_BLACKKNIGHT") for OFF, (_, PID, _, _, FACTION) in ACTIVE.items() if FACTION == 1 and PID == BK_ID]
      DEFAULT_RANGE = "4"
    elif FIXTURE not in ("cc3-silence", "fz1-sleep"):
      SCRIPT = GAME.chapters[CHAPTER - 1][1]
      TILE_ITEMS = {(ARGS[0], ARGS[1]): (ARGS[3], ARGS[2]) for FN, ARGS in GAME.calls(SCRIPT).values() if FN == "SetShooter"}
      # AiAttackWithOnager takes the onager tile, AiAttackWithShooter every other siege weapon
      SHOOTERS = [(OFF, TILE_ITEMS[(X, Y)][0]) for OFF, (_, _, X, Y, FACTION) in ACTIVE.items()
        if FACTION == 1 and (X, Y) in TILE_ITEMS and (TILE_ITEMS[(X, Y)][0] == "IID_ONAGER") == (FIXTURE == "cc3-onager")]
      DEFAULT_RANGE = "4"
    else:
      STAFF_NAME = "IID_SLEEP" if FIXTURE == "fz1-sleep" else "IID_SILENCE"
      STAFF_ID = GAME.items[STAFF_NAME][0]
      SHOOTERS = [(OFF, STAFF_NAME) for OFF, (_, _, _, _, FACTION) in ACTIVE.items()
        if FACTION == 1 and any(IID == STAFF_ID and USES for IID, USES, _ in items(OFF))]
      DEFAULT_RANGE = "2"
    if not SHOOTERS:
      raise ValueError(f"chapter {CHAPTER} has no enemy for {FIXTURE}")
    RANGE = int(os.environ.get("FEPOR_CC3_RANGE", DEFAULT_RANGE))
    FACING = {1: (-1, 0), 2: (1, 0), 4: (0, 1), 8: (0, -1)}
    BEST = None
    for SHOOTER, SOURCE_ITEM in SHOOTERS:
      _, _, SX, SY, _ = ACTIVE[SHOOTER]
      ENEMIES = [(X, Y) for OFF, (_, _, X, Y, FACTION) in ACTIVE.items() if FACTION == 1 and OFF != SHOOTER]
      if FIXTURE in ("cc3-silence", "cc3-bk", "fz1-sleep"):
        try:
          TX, TY = free_tile(SX, SY, RANGE, ENEMIES)
        except ValueError:
          continue
      else:
        # the siege weapon reaches along its facing in a straight run of passable tiles (MapMarkWeaponRange costs two per step)
        FX, FY = FACING[TILE_ITEMS[(SX, SY)][1]]
        RUN = [(SX + FX * K, SY + FY * K) for K in range(1, RANGE + 1)]
        if any(XY in OCCUPIED or not standable(*XY) for XY in RUN):
          continue
        TX, TY = RUN[-1]
      SCORE = min((abs(TX - EX) + abs(TY - EY) for EX, EY in ENEMIES), default=99)
      # fz1: the first staff in the list takes any target, the last one only the units its ai names
      if BEST is None or (SCORE > BEST[0] and FIXTURE != "fz1-sleep"):
        BEST = (SCORE, SHOOTER, SOURCE_ITEM, SX, SY, TX, TY)
    if BEST is None:
      raise ValueError(f"no tile in range for {FIXTURE}")
    _, SHOOTER, SOURCE_ITEM, SX, SY, TX, TY = BEST
    if FIXTURE == "fz1-sleep":
      # fz1: the staff's ai passes over a unit that cannot attack, so a mage stands there instead of the lord
      MAGIC_IDS = {IID for IID, ROW in GAME.items.values()
        if GAME.item_types.get(GAME.db.strings(ITEM, "type", ROW)[0]) in (4, 5, 6)}
      ACTOR = next(OFF for OFF, (*_, FACTION) in ACTIVE.items() if OFF != LORD and FACTION == ACTIVE[LORD][4]
        and any(USES and IID in MAGIC_IDS for IID, USES, _ in items(OFF)))
    # the lord survives every other attack, so the enemy phase reaches the shooter
    UNIT.put(SLOT, "hp", 127, ACTOR)
    POS = move(ACTOR, (TX, TY))
    META.update(goal_x=TX, goal_y=TY, shooter=ACTIVE[SHOOTER][0], shooter_x=SX, shooter_y=SY, siege_item=SOURCE_ITEM)
  elif FIXTURE == "ws8-ballista":
    # ws8: an unarmed player bow user stands on a siege weapon tile with the cursor on them, the enemies already in range are the targets
    SCRIPT = GAME.chapters[CHAPTER - 1][1]
    TILE_ITEMS = {(ARGS[0], ARGS[1]): (ARGS[3], ARGS[2]) for FN, ARGS in GAME.calls(SCRIPT).values() if FN == "SetShooter"}
    BOW = GAME.item_types[GAME.db.strings(ITEM, "type", GAME.items["IID_IRONBOW"][1])[0]]
    BOWS = {IID for IID, ROW in GAME.items.values() if GAME.item_types.get(GAME.db.strings(ITEM, "type", ROW)[0]) == BOW}
    SIDE = ACTIVE[LORD][4]
    ARCHERS = [OFF for OFF, (_, _, _, _, FACTION) in ACTIVE.items()
      if FACTION == SIDE and any(IID in BOWS and USES for IID, USES, _ in items(OFF))]
    FACING = {1: (-1, 0), 2: (1, 0), 4: (0, 1), 8: (0, -1)}
    BEST = None
    for (SX, SY), (SOURCE_ITEM, DIRECTION) in TILE_ITEMS.items():
      FX, FY = FACING[DIRECTION]
      RUN = [(SX + FX * K, SY + FY * K) for K in range(1, 5)]
      if SOURCE_ITEM != "IID_ONAGER" and not any(XY in OCCUPIED or not standable(*XY) for XY in RUN):
        BEST = (SX, SY, SOURCE_ITEM)
        break
    if BEST is None or not ARCHERS:
      raise ValueError(f"chapter {CHAPTER} has no tile or bow user for {FIXTURE}")
    SX, SY, SOURCE_ITEM = BEST
    ACTOR = ARCHERS[0]
    disarm(ACTOR)
    POS = move(ACTOR, (SX, SY))
    CURSORS = bytearray(BMST.get(SLOT, "cursors", BM))
    CURSORS[0:2] = bytes(POS)
    BMST.put(SLOT, "cursors", bytes(CURSORS), BM)
    META.update(goal_x=SX, goal_y=SY, siege_item=SOURCE_ITEM)
  elif FIXTURE == "uc2-onager":
    # uc2: a player bow user stands on the onager tile and an enemy is moved into the middle of its straight run
    SCRIPT = GAME.chapters[CHAPTER - 1][1]
    TILE_ITEMS = {(ARGS[0], ARGS[1]): (ARGS[3], ARGS[2]) for FN, ARGS in GAME.calls(SCRIPT).values() if FN == "SetShooter"}
    BOW = GAME.item_types[GAME.db.strings(ITEM, "type", GAME.items["IID_IRONBOW"][1])[0]]
    BOWS = {IID for IID, ROW in GAME.items.values() if GAME.item_types.get(GAME.db.strings(ITEM, "type", ROW)[0]) == BOW}
    ARCHERS = [OFF for OFF, (_, _, _, _, FACTION) in ACTIVE.items()
      if FACTION == ACTIVE[LORD][4] and any(IID in BOWS and USES for IID, USES, _ in items(OFF))]
    ONAGER = next(((XY, DIRECTION) for XY, (NAME, DIRECTION) in TILE_ITEMS.items() if NAME == "IID_ONAGER"), None)
    if ONAGER is None or not ARCHERS:
      raise ValueError(f"chapter {CHAPTER} has no onager tile or bow user")
    (SX, SY), DIRECTION = ONAGER
    FX, FY = {1: (-1, 0), 2: (1, 0), 4: (0, 1), 8: (0, -1)}[DIRECTION]
    ACTOR = ARCHERS[0]
    disarm(ACTOR)
    POS = move(ACTOR, (SX, SY))
    CANDIDATES = [(SX + FX * K, SY + FY * K) for K in range(4, 11)]
    SPOT = next((XY for XY in CANDIDATES if XY not in OCCUPIED and standable(*XY)), None)
    ENEMY = next(OFF for OFF, (*_, FACTION) in ACTIVE.items() if FACTION == 1 and OFF != ACTOR)
    if SPOT is None:
      raise ValueError("no free tile in the onager's run")
    move(ENEMY, SPOT)
    CURSORS = bytearray(BMST.get(SLOT, "cursors", BM))
    CURSORS[0:2] = bytes(POS)
    BMST.put(SLOT, "cursors", bytes(CURSORS), BM)
    META.update(goal_x=SX, goal_y=SY, victim=ACTIVE[ENEMY][0], victim_x=SPOT[0], victim_y=SPOT[1])
  elif FIXTURE == "uc2-carry":
    # uc2: a mounted unit has a light one and a second rider beside it, so it can rescue and the rider can take over
    ACTOR, LIGHT, OTHER = unit("PID_TIAMAT"), unit("PID_KILROY"), unit("PID_OSCAR")
    POS = ACTIVE[ACTOR][2:4]
    # the light unit goes left and the second rider right of the rescuer, whoever stands there changes places
    NOW = {OFF: (X, Y) for OFF, (_, _, X, Y, _) in ACTIVE.items()}
    for MOVER, XY in ((LIGHT, (POS[0] - 1, POS[1])), (OTHER, (POS[0] + 1, POS[1]))):
      if not standable(*XY):
        raise ValueError("no tile beside the rider")
      for WHO, AT in list(NOW.items()):
        if AT == XY and WHO != MOVER:
          put(WHO, NOW[MOVER])
          NOW[WHO] = NOW[MOVER]
      put(MOVER, XY)
      NOW[MOVER] = XY
    CURSORS = bytearray(BMST.get(SLOT, "cursors", BM))
    CURSORS[0:2] = bytes(POS)
    BMST.put(SLOT, "cursors", bytes(CURSORS), BM)
    META.update(carried=ACTIVE[LIGHT][0], taker=ACTIVE[OTHER][0])
  elif FIXTURE == "uc2-sleep":
    # uc2: the healer's first item is a sleep staff and an enemy stands two tiles off. the raised magic widens the range, so
    # the staff's first target may be another enemy
    ACTOR = unit("PID_KILROY")
    IID, ROW = GAME.items["IID_SLEEP"]
    KIND = GAME.item_types[GAME.db.strings(ITEM, "type", ROW)[0]]
    RANK, = GAME.db.strings(ITEM, "rank", ROW)
    RANKS = bytearray(UNIT.get(SLOT, "ranks", ACTOR))
    RANKS[KIND] = max(RANKS[KIND], RANK_VALUES[RANK])
    UNIT.put(SLOT, "ranks", bytes(RANKS), ACTOR)
    INVENTORY = bytearray(UNIT.get(SLOT, "items", ACTOR))
    ITEM_SLOT.pack_into(INVENTORY, 0, IID, ITEM.get(GAME.db.data, "uses", ROW), 0)
    UNIT.put(SLOT, "items", bytes(INVENTORY), ACTOR)
    # magic high enough that the staff cannot miss
    GAINS = list(UNIT.get(SLOT, "gains", ACTOR))
    GAINS[2] = 40
    UNIT.put(SLOT, "gains", tuple(GAINS), ACTOR)
    POS = ACTIVE[ACTOR][2:4]
    SPOT = next((XY for XY in ((POS[0], POS[1] - 2), (POS[0] + 2, POS[1]), (POS[0] - 2, POS[1]), (POS[0], POS[1] + 2))
      if XY not in OCCUPIED and standable(*XY)), None)
    ENEMY = next((OFF for OFF, (*_, FACTION) in ACTIVE.items() if FACTION == 1), None)
    if SPOT is None or ENEMY is None:
      raise ValueError("no tile or enemy for the sleep fixture")
    put(ENEMY, SPOT)
    CURSORS = bytearray(BMST.get(SLOT, "cursors", BM))
    CURSORS[0:2] = bytes(POS)
    BMST.put(SLOT, "cursors", bytes(CURSORS), BM)
  elif FIXTURE == "uc2-rock":
    # uc2: the lord stands on the tile a boulder is pushed from
    SCRIPT = GAME.chapters[CHAPTER - 1][1]
    ACTOR = LORD
    POS = None
    # an enemy may stand there, it changes places with the lord
    for FN, ARGS in GAME.calls(SCRIPT).values():
      if FN == "SetRock":
        POS = move(ACTOR, (ARGS[0], ARGS[1]))
        META.update(rock=f"{ARGS[0]}.{ARGS[1]}", direction=ARGS[2])
        break
    if POS is None:
      raise ValueError(f"chapter {CHAPTER} has no free boulder tile")
  elif FIXTURE == "cc3-looter":
    # cc3: the enemy looter (PID_12_THIEF) stands a few tiles from the nearest chest
    CHESTS = [EVENT for EVENT in GAME.action_events(CHAPTER, 5, 3) if EVENT[2] == 12]
    LOOT_ID = GAME.people["PID_12_THIEF"][0]
    LOOTERS = [OFF for OFF, (_, PID, _, _, FACTION) in ACTIVE.items() if FACTION == 1 and PID == LOOT_ID]
    if not CHESTS or not LOOTERS:
      raise ValueError(f"chapter {CHAPTER} has no chest or no looter")
    LOOTER = LOOTERS[0]
    _, _, LX, LY, _ = ACTIVE[LOOTER]
    CX, CY, _, FLAG = min(CHESTS, key=lambda EVENT: abs(EVENT[0] - LX) + abs(EVENT[1] - LY))
    ENEMIES = [(X, Y) for OFF, (_, _, X, Y, FACTION) in ACTIVE.items() if FACTION == 1 and OFF != LOOTER]
    TX, TY = free_tile(CX, CY, int(os.environ.get("FEPOR_CC3_RANGE", "3")), ENEMIES)
    POS = move(LOOTER, (TX, TY))
    META.update(looter=ACTIVE[LOOTER][0], looter_x=TX, looter_y=TY, chest_x=CX, chest_y=CY, event=flag_event(FLAG))
  elif FIXTURE == "talk":
    EVENT = next(GAME.action_events(CHAPTER, 8, 0, 1, 3), None)
    if EVENT is None:
      raise ValueError(f"chapter {CHAPTER} has no Talk event")
    FIRST, SECOND, _, _ = EVENT
    ACTOR, TARGET = unit(FIRST), unit(SECOND)
    POS = ACTIVE[ACTOR][2:4]
    beside(TARGET, ACTOR)
    META["target"] = ACTIVE[TARGET][0]
  elif FIXTURE in ("staff", "staff-recover", "staff-rescue", "staff-warp", "staff-rest", "staff-hammerne", "fz1-staff-class"):
    STAFF_IDS = {IID for IID, ROW in GAME.items.values()
      if GAME.item_types.get(GAME.db.strings(ITEM, "type", ROW)[0]) == 7
      and ITEM.get(GAME.db.data, "power", ROW) == 0}
    SELECTION = next(((OFF, i) for OFF, (*_, FACTION) in ACTIVE.items()
      if OFF != LORD and FACTION == ACTIVE[LORD][4]
      for i, (IID, USES, _) in enumerate(items(OFF)) if USES and IID in STAFF_IDS), None)
    if SELECTION is None:
      raise ValueError("no deployed player unit is carrying a usable staff")
    ACTOR, STAFF = SELECTION
    if FIXTURE == "fz1-staff-class":
      # fz1: the healer is one point short of a level, at level 20 the staff changes its class
      UNIT.put(SLOT, "experience", 99, ACTOR)
      META["healer"] = ACTIVE[ACTOR][0]
    elif FIXTURE != "staff":
      # cc1: the unit's staff becomes the Recover, Rescue, Warp or Rest staff, the rest of the fixture is the Heal one
      STAFF_NAME = {"staff-recover": "IID_RECOVER", "staff-warp": "IID_WARP", "staff-rest": "IID_REST",
        "staff-hammerne": "IID_HAMMERNE"}.get(FIXTURE, "IID_RESCUE")
      NEW_ID, NEW_ROW = GAME.items[STAFF_NAME]
      NEW_TYPE = GAME.item_types[GAME.db.strings(ITEM, "type", NEW_ROW)[0]]
      NEW_RANK, = GAME.db.strings(ITEM, "rank", NEW_ROW)
      if NEW_RANK in RANK_VALUES and NEW_TYPE < 8:
        NEW_RANKS = bytearray(UNIT.get(SLOT, "ranks", ACTOR))
        NEW_RANKS[NEW_TYPE] = max(NEW_RANKS[NEW_TYPE], RANK_VALUES[NEW_RANK])
        UNIT.put(SLOT, "ranks", bytes(NEW_RANKS), ACTOR)
      NEW_ITEMS = bytearray(UNIT.get(SLOT, "items", ACTOR))
      _, _, OLD_FLAGS = ITEM_SLOT.unpack_from(NEW_ITEMS, STAFF * ITEM_SLOT.size)
      ITEM_SLOT.pack_into(NEW_ITEMS, STAFF * ITEM_SLOT.size, NEW_ID, ITEM.get(GAME.db.data, "uses", NEW_ROW), OLD_FLAGS)
      UNIT.put(SLOT, "items", bytes(NEW_ITEMS), ACTOR)
      META["staff_item"] = STAFF_NAME
    if FIXTURE == "staff-hammerne":
      # cc2: the target's first item is worn down to 10 uses so the Hammerne has something to repair
      LORD_ITEMS = bytearray(UNIT.get(SLOT, "items", LORD))
      WORN_ID, _, WORN_FLAGS = ITEM_SLOT.unpack_from(LORD_ITEMS, 0)
      if not WORN_ID:
        raise ValueError("the hammerne fixture needs a lead unit with an item in slot 0")
      ITEM_SLOT.pack_into(LORD_ITEMS, 0, WORN_ID, 10, WORN_FLAGS)
      UNIT.put(SLOT, "items", bytes(LORD_ITEMS), LORD)
      META["worn"] = f"{ACTIVE[LORD][0]}.item.0"
      META["worn_uses"] = 10
    if FIXTURE == "staff-rest":
      # status counter d (bits 12 to 10 of the first halfword, native order) set to 4 on the target, the Rest staff cures it.
      # before bo1 the bytes were 20 00 00 00, which the host read as d 4 through its own bit order and the game as a 1
      UNIT.put(SLOT, "status", bytes((0x10, 0, 0, 0)), LORD)
    HP = UNIT.get(SLOT, "hp", LORD) // 2
    if HP == 0:
      raise ValueError("staff fixture needs a lead unit with at least 2 HP")
    UNIT.put(SLOT, "hp", HP, LORD)
    POS = beside(ACTOR, LORD)
    META["target"] = ACTIVE[LORD][0]
    META["wounded_hp"] = HP
    META["staff"] = f"{ACTIVE[ACTOR][0]}.item.{STAFF}"
  else:
    ACTOR = unit("PID_VOKE")
    disarm(ACTOR)
    FREE = next((i for i, (IID, _, _) in enumerate(items(ACTOR)) if i >= 4 and not IID), None)
    if FREE is None:
      raise ValueError("the thief has no free supply slot")
    TARGET = next((OFF for OFF, (*_, FACTION) in ACTIVE.items() if FACTION == 1), None)
    if TARGET is None:
      raise ValueError("the fixture has no active enemy")
    ITEM_INDEX = 4
    IID, ROW = GAME.items["IID_VULNERARY"]
    SUPPLIES = bytearray(UNIT.fields["items"][1].size)
    ITEM_SLOT.pack_into(SUPPLIES, ITEM_INDEX * ITEM_SLOT.size, IID, ITEM.get(GAME.db.data, "uses", ROW), 0)
    UNIT.put(SLOT, "items", bytes(SUPPLIES), TARGET)
    POS = ACTIVE[ACTOR][2:4]
    beside(TARGET, ACTOR)
    META.update(target=ACTIVE[TARGET][0], stolen_from=f"{ACTIVE[TARGET][0]}.item.{ITEM_INDEX}",
      stolen_to=f"{ACTIVE[ACTOR][0]}.item.{FREE}", stolen_item=IID)

  if "target" in META:
    TARGET_OFFSET = LORD if FIXTURE.startswith(("staff", "fz1-staff")) else TARGET
    META["target_x"] = UNIT.get(SLOT, "x", TARGET_OFFSET)
    META["target_y"] = UNIT.get(SLOT, "y", TARGET_OFFSET)
  META["actor"] = ACTIVE[ACTOR][0]
  META["x"], META["y"] = POS
  BYTES = bytearray(BMST.get(SLOT, "state_bytes", BM))
  BYTES[2:4] = bytes(POS)
  BMST.put(SLOT, "state_bytes", BYTES, BM)
  HDR.put(SLOT, "crc", crc32(SLOT[HDR.size:]))
  return CARD[:START] + SLOT + CARD[START + SUSPEND_SIZE:], META


def battle_seeds(TABLE, HIT, CRIT, COUNTER_HIT, COUNTER_CRIT, LIMIT=4):
  # the outcome of the first attacks for every replay seed, 'c' crit, 'h' hit and 'm' miss. the rolls are RollAverage
  # (two rolls averaged against hit) then RollPercent (one roll against crit), attacker and defender alternating.
  # the replay seed only takes 161 states, SeedRnd uses seed % 7 and seed % 23
  RESULTS = {}
  for SEED in range(7 * 23):
    S = [TABLE[SEED % 7 & 7], TABLE[(SEED % 7 + 1) & 7], TABLE[(SEED % 7 + 2) & 7]]

    def step():
      X = ((S[1] << 11) + (S[0] >> 5)) & 0xFFFF
      S[2] = (S[2] << 1) & 0xFFFF
      if S[1] & 0x8000:
        S[2] += 1
      X ^= S[2]
      S[2], S[1], S[0] = S[1], S[0], X
      return X

    for _ in range(SEED % 23):
      step()
    OUT = ""
    for i in range(LIMIT):
      H, C = (HIT, CRIT) if i % 2 == 0 else (COUNTER_HIT, COUNTER_CRIT)
      AVG = ((step() * 100) // 65536 + (step() * 100) // 65536) // 2
      if AVG >= H:
        OUT += "m"
      else:
        OUT += "c" if (step() * 100) // 65536 < C else "h"
    RESULTS[SEED] = OUT
  return RESULTS


def main():
  PARSER = argparse.ArgumentParser(description=__doc__)
  COMMANDS = PARSER.add_subparsers(dest="command", required=True)
  BUILD = COMMANDS.add_parser("build")
  BUILD.add_argument("--iso", type=Path, required=True)
  BUILD.add_argument("--template", type=Path, required=True)
  BUILD.add_argument("--chapter", type=int, required=True)
  BUILD.add_argument("--output", type=Path, required=True)
  BUILD.add_argument("--level", type=int, choices=range(1, 21), metavar="1..20")
  BUILD.add_argument("--bonus-exp", type=int, help="set bonus experience for a Base replay fixture")
  BUILD.add_argument("--support-ready", nargs="?", const=True, default=False, metavar="PID:PID", help="make one roster pair eligible for its first Base support, this one or the first there is")
  BUILD.add_argument("--item-ready", action="store_true", help="give the lead unit a spare weapon and reduced HP")
  BUILD.add_argument("--education", choices=("skills", "discount", "capped"), help="seed a Base Education replay fixture")
  BUILD.add_argument("--replay-fixture", choices=("achievements", "steal", "extras", "clear", "outfit", "fullconvoy", "fullweapons", "poor", "archive", "bo1", "sc1", "scrolls", "it1base", "it1scroll", "fixed", "noroom", "twoskills"),
    help="seed the cleared-game Options row, the optional thief, every Extras unlock, a cleared-game slot or a stat booster for the lead unit")
  BUILD.add_argument("--seed", type=lambda VALUE: int(VALUE, 0), default=16843009)
  BUILD.add_argument("--skip-tutorials", action="store_true", help="turn off optional tutorials in the save settings")
  BUILD.add_argument("--fast-text", action="store_true", help="set the text speed to its maximum in the save settings")
  SEEDS = COMMANDS.add_parser("battle-seeds", help="list the first attack outcomes of every replay seed")
  SEEDS.add_argument("--iso", type=Path, required=True)
  SEEDS.add_argument("--hit", type=int, required=True, help="attacker hit chance from the forecast")
  SEEDS.add_argument("--crit", type=int, required=True, help="attacker critical chance")
  SEEDS.add_argument("--counter-hit", type=int, default=0)
  SEEDS.add_argument("--counter-crit", type=int, default=0)
  SEEDS.add_argument("--pattern", help="only seeds whose outcomes start with this, for example cm")
  RNG_STATE = COMMANDS.add_parser("rng-state")
  RNG_STATE.add_argument("--iso", type=Path, required=True)
  RNG_STATE.add_argument("--seed", type=int, required=True)
  INSPECT = COMMANDS.add_parser("inspect")
  INSPECT.add_argument("card", type=Path)
  INSPECT.add_argument("--engine", choices=("dolphin", "port"), help="unused, a port card and an original card have the same bytes")
  UPGRADE = COMMANDS.add_parser("upgrade-card", help="rewrite a card an earlier port wrote with host-order words as the bytes the game writes")
  UPGRADE.add_argument("card", type=Path)
  UPGRADE.add_argument("--output", type=Path, required=True)
  REPLAY = COMMANDS.add_parser("replay-suspend")
  REPLAY.add_argument("--iso", type=Path, required=True)
  REPLAY.add_argument("--card", type=Path, required=True)
  REPLAY.add_argument("--state", type=Path, required=True)
  REPLAY.add_argument("--chapter", type=int, required=True)
  REPLAY.add_argument("--fixture", choices=("visit", "fz1-convoy", "fz1-staff-class", "fz1-sleep", "fz1-fragile", "fz1-fragile-strong", "talk", "steal", "cc3-door", "cc3-siege", "cc3-onager", "cc3-silence", "cc3-looter", "cc3-bk", "ws8-ballista", "uc2-onager", "uc2-carry", "uc2-rock", "uc2-sleep", "staff", "staff-recover", "staff-rescue", "staff-warp", "staff-rest", "staff-hammerne", "seize",
    "ce1-seize", "ce1-arrive", "ce1-escape", "ce1-boss", "ce1-rout", "ce1-turn", "ce1-part-four",
    "ce1-training") + tuple(f"ts3-{NAME}" for NAME in sorted(TS3_BATTLES)), required=True)
  REPLAY.add_argument("--output", type=Path, required=True)
  REPLAY.add_argument("--engine", choices=("dolphin", "port"), default="port", help="whose card --card is (df5: enemy hit points on a Dolphin card come from its own random state)")
  REPLAY.add_argument("--bf1", default="", help="options of the ts3-bf1 fixture: " + "; ".join(
    f"{KEY} ({TEXT})" for KEY, TEXT in BF1_KEYS.items()))
  ARGS = PARSER.parse_args()
  try:
    if ARGS.command == "battle-seeds":
      with TemporaryDirectory(prefix=".fepor-seeds-") as DIRECTORY:
        DOL = GameData(ARGS.iso.resolve(), Path(DIRECTORY)).dol
        TABLE = Struct(">8H").unpack(DOL.read(0x80270AA8, 16))
      for SEED, OUT in battle_seeds(TABLE, ARGS.hit, ARGS.crit, ARGS.counter_hit, ARGS.counter_crit).items():
        if ARGS.pattern is None or OUT.startswith(ARGS.pattern):
          print(SEED, OUT)
      return
    if ARGS.command == "rng-state":
      # df5: the three random words and the auxiliary word that the ts3 seed event leaves (SeedRnd and SetVisualRnd), for the Dolphin driver
      with TemporaryDirectory(prefix=".fepor-seeds-") as DIRECTORY:
        DOL = GameData(ARGS.iso.resolve(), Path(DIRECTORY)).dol
        TABLE = Struct(">8H").unpack(DOL.read(0x80270AA8, 16))
      S = [TABLE[ARGS.seed % 7 & 7], TABLE[(ARGS.seed % 7 + 1) & 7], TABLE[(ARGS.seed % 7 + 2) & 7]]
      for _ in range(ARGS.seed % 23):
        X = ((S[1] << 11) + (S[0] >> 5)) & 0xFFFF
        HIGH = S[1] & 0x8000
        S[2] = ((S[2] << 1) & 0xFFFF) + (1 if HIGH else 0)
        X ^= S[2] & 0xFFFF
        S[2], S[1], S[0] = S[1], S[0], X
      print(S[0], S[1], S[2], ARGS.seed)
      return
    if ARGS.command == "inspect":
      print(json.dumps(inspect_card(ARGS.card.read_bytes()), indent=2))
      return
    if ARGS.command == "upgrade-card":
      if ARGS.card.resolve() == ARGS.output.resolve():
        raise ValueError("output card would overwrite the input")
      NEW = upgrade_card(ARGS.card.read_bytes())
      ARGS.output.write_bytes(NEW)
      print(json.dumps(card_slots(NEW), indent=2))
      return
    if ARGS.command == "replay-suspend":
      if ARGS.card.resolve() == ARGS.output.resolve():
        raise ValueError("output card would overwrite the original Suspend")
      with TemporaryDirectory(prefix=".fepor-suspend-", dir=ARGS.output.parent) as DIRECTORY:
        GAME = GameData(ARGS.iso.resolve(), Path(DIRECTORY))
        if not 1 <= ARGS.chapter <= len(GAME.chapters):
          raise ValueError(f"chapter must be in 1..{len(GAME.chapters)}")
        CARD, META = replay_suspend(ARGS.card.read_bytes(), GAME, ARGS.chapter, ARGS.fixture,
          suspend_checkpoint(ARGS.state), {"ts3-dc2": parse_dc2, "ts3-it1": parse_it1}.get(ARGS.fixture, parse_bf1)(ARGS.bf1), bf1_tiles(ARGS.state), ARGS.engine)
      ARGS.output.write_bytes(CARD)
      print(json.dumps(META, indent=2))
      return
    if not 0 <= ARGS.seed <= 0xFFFFFFFF:
      raise ValueError("level seed must be an unsigned 32-bit integer")
    if ARGS.bonus_exp is not None and not 0 <= ARGS.bonus_exp <= 0x7FFFFFFF:
      raise ValueError("bonus experience must be a nonnegative signed 32-bit integer")
    OUTPUT = ARGS.output.resolve()
    PORT_PATH = OUTPUT / "port.gci"
    DOLPHIN_PATH = OUTPUT / "dolphin.gci"
    if ARGS.template.resolve() in (PORT_PATH, DOLPHIN_PATH):
      raise ValueError("output cards would overwrite the input template")
    OUTPUT.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(prefix=".fepor-save-", dir=OUTPUT) as DIRECTORY:
      GAME = GameData(ARGS.iso.resolve(), Path(DIRECTORY))
      if not 1 <= ARGS.chapter <= len(GAME.chapters):
        raise ValueError(f"chapter must be in 1..{len(GAME.chapters)}")
      TEMPLATE = ARGS.template.read_bytes()
      OPTIONS = (ARGS.level, ARGS.seed, ARGS.skip_tutorials, ARGS.bonus_exp, ARGS.support_ready,
        ARGS.item_ready, ARGS.education, ARGS.replay_fixture, ARGS.fast_text)
      # the port and the original read the same bytes, so one card is written under both names
      PORT, ROSTER = make_card(TEMPLATE, GAME, ARGS.chapter, *OPTIONS)
      DOLPHIN = PORT
      PORT_INFO = inspect_card(PORT)
      for PATH, BYTES in ((PORT_PATH, PORT), (DOLPHIN_PATH, DOLPHIN)):
        TEMP_CARD = Path(DIRECTORY) / PATH.name
        TEMP_CARD.write_bytes(BYTES)
        TEMP_CARD.replace(PATH)
      REPORT = dict(chapter=ARGS.chapter, map=GAME.chapters[ARGS.chapter - 1][0], army=ROSTER,
        event_flags=PORT_INFO["event_flags"], tutorials=PORT_INFO["tutorials"], convoy=PORT_INFO["convoy"],
        opening_convoy_transfers=[GAME.people[PID][0] for _, PID in GAME.convoy_transfers(ARGS.chapter)],
        opening_class_changes=[GAME.people[PID][0] for PID in GAME.class_changes(ARGS.chapter)])
      print(json.dumps(REPORT, indent=2))
  except (OSError, StructError, IndexError, KeyError, ValueError) as ERROR:
    PARSER.exit(1, f"port_save: {ERROR}\n")


if __name__ == "__main__":
  main()
