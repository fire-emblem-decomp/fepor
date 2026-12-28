#include "m2c/m2c_prelude.h"
#include "game/proto/battle_scenery.h"
#include "game/map/terrain_hashes.h"
#include "game/system/database_tables.h"
#include "game/map/terrain_ids.h"
#include "game/proto/system_functions.h"
#include "game/proto/ident_base.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_lbl_802740C8(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "BattleSkyData";
  P[5] = "BattleTerrData";
}

#ifdef PORT_GAME_SDK
s32 strcmp(const char *A, const char *B);
#endif

#pragma force_active on
#pragma defer_codegen on
#pragma use_lmw_stmw on

// the row of a terrain by its name, the same as TerrainFindByName
static inline u8 terrain_by_name(u8 *NAME) {
  u32 *ROW;
  s32 i;
  u32 HASH = 0;

  while ((s8)*NAME != 0) {
    HASH += *NAME;
    HASH <<= 4;
    NAME++;
  }
  for (i = 0, ROW = TerrainHashes; i < TERRAIN_ROWS; ROW++, i++) {
    if (HASH == *ROW) {
      switch (i) {
      case TERRAIN_GATE:
      case TERRAIN_BREAKABLE_DOOR:
        return TERRAIN_DOOR;
      default:
        return i;
      }
    }
  }
  return 0;
}

// the scenery of the battle scene for a terrain, out of a table with a line per map and a column per terrain. a map without a
// line of its own has the first one, and an empty place the first one of its line. with IS_EXACT neither, but 0
#pragma push
#pragma opt_strength_reduction off
char *BattleSceneryForTerrain(BATTLE_TERRAIN *TERRAIN, char *MAP_NAME, u8 IS_EXACT) {
  u32 *TABLE;
  u32 *NAME;
  u32 *PLACE;
  s32 LINE_START;
  s32 FIRST_PLACE;
  s32 COLUMN;
  s32 LINE;
  s32 COLUMNS;
  s32 LINES;
  s32 i;
  char *SCENERY;

  COLUMN = terrain_by_name(BATTLE_TERRAIN_NAME(TERRAIN));
  LINE = -1;
  TABLE = IdentFind2("BattleTerrData");
  COLUMNS = DataReadHalfword((u8 **)&TABLE);
  LINES = DataReadHalfword((u8 **)&TABLE);
  if (MAP_NAME == NULL || *MAP_NAME == 0) {
    LINE = 0;
  } else {
    for (i = 0, LINE_START = 0; i < LINES; i++, LINE_START = COLUMNS + LINE_START + 1) {
      NAME = TABLE + LINE_START;
      if (strcmp(PORT_GADDR(char *, DataReadWord((u8 **)&NAME)), MAP_NAME) == 0) {
        LINE = i;
        break;
      }
    }
  }
  if (LINE < 0) {
    if (IS_EXACT) {
      return NULL;
    }
    LINE = 0;
  }
  PLACE = TABLE + (COLUMN + (FIRST_PLACE = (COLUMNS + 1) * LINE + 1));
  SCENERY = PORT_GADDR(char *, DataReadWord((u8 **)&PLACE));
  if (SCENERY == NULL) {
    if (IS_EXACT) {
      return NULL;
    }
    PLACE = TABLE + FIRST_PLACE;
    SCENERY = PORT_GADDR(char *, DataReadWord((u8 **)&PLACE));
  }
  return SCENERY;
}
#pragma pop

// the sky of the battle scene for a kind of weather
#pragma push
#pragma opt_common_subs off
sptr BattleSkyForWeather(s32 WEATHER) {
  u8 *DATA;
  s32 i;

  if (IdentFind("BattleSkyData") != 0) {
    DATA = IdentFind2("BattleSkyData");
    DataReadByte(&DATA);
    DataReadByte(&DATA);
    DataReadByte(&DATA);
    DataReadByte(&DATA);
    for (i = 0; i < WEATHER; i++) {
      DataReadWord(&DATA);
    }
    return (sptr)PORT_GADDR(char *, DataReadWord(&DATA));
  }
  return 0;
}
#pragma pop
