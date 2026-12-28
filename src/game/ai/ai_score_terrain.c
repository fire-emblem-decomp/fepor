#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/system_functions.h"
#include "game/system/database_tables.h"
#include "game/map/map_grids.h"

// half of what a tile's terrain is worth to a unit: avoid, defense and resistance, and the healing of a fort
s32 AiScoreTerrain(Unit802BB9C4 *UNIT, s8 X, s8 Y) {
  Tbl8037548C *TERRAIN = TerrainGet(lbl_802D49F8.terrain[X + (Y << 6)]);
  s32 SCORE;

  if (UnitTstSkill(UNIT->SKILLS, SID_FLY)) {
    SCORE = PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->d + PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->e;
    SCORE += PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->f;
    SCORE += PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->g;
  } else {
    SCORE = PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->a + PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->b;
    SCORE += PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->c;
    SCORE += PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->g;
  }
  return SCORE >> 1;
}
