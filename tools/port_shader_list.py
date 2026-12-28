#!/usr/bin/env python3
# merges the shader pipeline lists that runs of the port wrote (cache/pipeline_cache.db beside each exe) into one
# initial_pipeline_cache.db. aurora reads a file of that name beside fepor.exe at start and compiles its pipelines in the
# background, so the first visit to a map doesn't pause for them. a row is a gx state (blend, tev stages, vertex layout), it
# holds no game data
# usage: port_shader_list.py OUT.db RUN_CACHE_DIR...
#        port_shader_list.py --check LIST.db...    only names the rows aurora can't build, exit 1 when there are any
# such a row ends the program at every start, so none goes into the merged list. the exe looks for them too before it starts, with aurora's
# own types and all of its limits (port/src/aurora/port_shader_list.cpp, fepor --check-shaders)
import os
import shutil
import sqlite3
import struct
import sys
import tempfile

SCHEMA = 1
TABLE = ("CREATE TABLE pipeline_cache(type INTEGER NOT NULL, hash INTEGER NOT NULL, config_version INTEGER NOT NULL, "
  "config_size INTEGER NOT NULL, config BLOB NOT NULL, first_frame_used INTEGER NOT NULL, PRIMARY KEY(type, hash))")


# where a gx state of this version has the fields the check reads (PipelineConfig of aurora's lib/gx/pipeline.hpp)
GX_TYPE, GX_VERSION, GX_SIZE = 1, 13, 2772
ATTRIBUTES, STAGES, STAGE_SIZE, STAGE_COUNT = 12, 284, 132, 2396
COORDINATES, COORDINATE_SIZE, BENDS, BEND_COUNT = 2480, 20, 2660, 2724
NORMAL, TEXCOORD_0 = 10, 13
COLOR_TEXTURE, ALPHA_TEXTURE, NONE = (8, 9), 4, 0xFF


def word(CONFIG, AT):
  return struct.unpack_from("<I", CONFIG, AT)[0]


def bad_coordinates(CONFIG):
  """The texture coordinates of a GX state that a stage reads and no texture generator makes, as (number, reason)"""
  STAGE_TOTAL, BEND_TOTAL = word(CONFIG, STAGE_COUNT), word(CONFIG, BEND_COUNT)
  if STAGE_TOTAL > 16 or BEND_TOTAL > 4:
    return [(NONE, "too many stages")]
  READ = set()
  for i in range(STAGE_TOTAL):
    S = STAGES + i * STAGE_SIZE
    COLOR, ALPHA = struct.unpack_from("<4I", CONFIG, S), struct.unpack_from("<4I", CONFIG, S + 16)
    COORDINATE, TEXTURE = word(CONFIG, S + 80), word(CONFIG, S + 84)
    if TEXTURE != NONE and (any(ARG in COLOR_TEXTURE for ARG in COLOR) or ALPHA_TEXTURE in ALPHA):
      READ.add(COORDINATE)
    BEND = word(CONFIG, S + 100)
    MATRIX, WRAP_S, WRAP_T, ADDS = word(CONFIG, S + 116), word(CONFIG, S + 120), word(CONFIG, S + 124), CONFIG[S + 129]
    if BEND >= BEND_TOTAL:
      continue
    if (MATRIX or WRAP_S or WRAP_T or ADDS) and COORDINATE != NONE:
      READ.add(COORDINATE)
    if MATRIX or word(CONFIG, S + 88) in (7, 8):
      READ.add(word(CONFIG, BENDS + BEND * 16))
  FOUND = []
  for NUMBER in sorted(READ):
    if NUMBER > 7:
      FOUND.append((NUMBER, "no such coordinate"))
      continue
    KIND, SOURCE = struct.unpack_from("<2I", CONFIG, COORDINATES + NUMBER * COORDINATE_SIZE)
    HAS_TANGENTS = CONFIG[ATTRIBUTES + NORMAL * 8] != 0 and CONFIG[ATTRIBUTES + NORMAL * 8 + 1] == 9
    if 2 <= KIND <= 9:
      if not HAS_TANGENTS:
        FOUND.append((NUMBER, "needs tangents"))
    elif SOURCE >= 21:
      FOUND.append((NUMBER, "nothing makes it"))
    elif 4 <= SOURCE <= 11 and CONFIG[ATTRIBUTES + (TEXCOORD_0 + SOURCE - 4) * 8] == 0:
      FOUND.append((NUMBER, f"the vertices have no TEX{SOURCE - 4}"))
    elif 12 <= SOURCE <= 18 and (SOURCE - 12 >= NUMBER or SOURCE - 12 not in READ):
      FOUND.append((NUMBER, "made from one that is missing"))
    elif SOURCE in (2, 3) and not HAS_TANGENTS:
      FOUND.append((NUMBER, "needs tangents"))
  return FOUND


def bad_rows(ROWS):
  """The rows that end the program: {(type, hash): reasons}. The game takes only this version and size, so any other is an error here"""
  BAD = {}
  for TYPE, HASH, VERSION, SIZE, CONFIG, _ in ROWS:
    if TYPE != GX_TYPE:
      continue
    if VERSION != GX_VERSION or SIZE != GX_SIZE or len(CONFIG) != GX_SIZE:
      sys.exit(f"a gx state of version {VERSION} and {SIZE} bytes, the check knows version {GX_VERSION} with {GX_SIZE}. aurora changed, read "
               "its lib/gx/pipeline.hpp and gx.hpp again")
    FOUND = bad_coordinates(CONFIG)
    if FOUND:
      BAD[(TYPE, HASH)] = FOUND
  return BAD


def print_bad(BAD):
  for (_, HASH), FOUND in BAD.items():
    print(f"  bad {HASH & 0xFFFFFFFFFFFFFFFF:016x} " + ", ".join(f"coordinate {NUMBER}: {REASON}" for NUMBER, REASON in FOUND))


def rows(PATH):
  # a copy, with the write-ahead log beside it, so a running game's database is never opened
  with tempfile.TemporaryDirectory() as TMP:
    for END in ("", "-wal"):
      if os.path.exists(PATH + END):
        shutil.copy(PATH + END, os.path.join(TMP, "list.db" + END))
    DB = sqlite3.connect(os.path.join(TMP, "list.db"))
    try:
      if DB.execute("SELECT count(*) FROM aurora_schema WHERE value = ?", (SCHEMA,)).fetchone()[0] == 0:
        sys.exit(f"{PATH}: not a schema {SCHEMA} pipeline cache")
      return DB.execute("SELECT type, hash, config_version, config_size, config, first_frame_used FROM pipeline_cache").fetchall()
    finally:
      DB.close()


def check(PATHS):
  TOTAL = 0
  for PATH in PATHS:
    FOUND = rows(PATH)
    BAD = bad_rows(FOUND)
    TOTAL += len(BAD)
    print(f"{PATH}: {len(FOUND)} pipelines, {len(BAD)} bad")
    print_bad(BAD)
  return 1 if TOTAL else 0


def main():
  if len(sys.argv) > 2 and sys.argv[1] == "--check":
    sys.exit(check(sys.argv[2:]))
  if len(sys.argv) < 3 or sys.argv[1].startswith("-"):
    sys.exit("usage: port_shader_list.py OUT.db RUN_CACHE_DIR... | --check LIST.db...")
  OUT, DIRS = sys.argv[1], sys.argv[2:]
  MERGED = {}
  SEEN = {}
  for DIR in DIRS:
    FOUND = rows(os.path.join(DIR, "pipeline_cache.db"))
    BAD = bad_rows(FOUND)
    print(f"{DIR}: {len(FOUND)} pipelines" + (f", {len(BAD)} bad ones left out" if BAD else ""))
    print_bad(BAD)
    for ROW in FOUND:
      KEY = ROW[:2]
      if KEY in BAD:
        continue
      SEEN[KEY] = SEEN.get(KEY, 0) + 1
      if KEY not in MERGED or ROW[5] < MERGED[KEY][5]:
        MERGED[KEY] = ROW
  # aurora compiles in the order of the first frame field, one at a time, which takes most of a minute on a first launch. what most run
  # folders needed goes first (every map, every battle), so a player who is quick into a battle finds it ready
  ORDER = sorted(MERGED, key=lambda KEY: (-SEEN[KEY], MERGED[KEY][5]))
  MERGED = {KEY: (*MERGED[KEY][:5], RANK) for RANK, KEY in enumerate(ORDER, 1)}
  TMP = OUT + ".new"
  if os.path.exists(TMP):
    os.remove(TMP)
  DB = sqlite3.connect(TMP)
  with DB:
    DB.execute("CREATE TABLE aurora_schema(value INTEGER)")
    DB.execute("INSERT INTO aurora_schema VALUES (?)", (SCHEMA,))
    DB.execute(TABLE)
    DB.executemany("INSERT INTO pipeline_cache VALUES (?, ?, ?, ?, ?, ?)", MERGED.values())
  DB.close()
  os.replace(TMP, OUT)
  print(f"{OUT}: {len(MERGED)} pipelines")


if __name__ == "__main__":
  main()
