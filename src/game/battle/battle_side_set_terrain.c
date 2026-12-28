#include "m2c/m2c_prelude.h"
#include "game/battle/battle_side_strings.h"
#include "game/proto/battle_functions.h"
#include "game/proto/debug_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/person_get_name.h"
#include "game/map/map_grids.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/battle/battle_record.h"

// sets the terrain bonuses of the tile a side stands on. fliers have a row of their own
void BattleSideSetTerrain(Battle8033AEACSide *SIDE) {
  void *PERSON;

  SIDE->TERRAIN = TerrainGet(lbl_802D49F8.terrain[SIDE->unit.X + (SIDE->unit.Y << 6)]);
  if (SIDE->TERRAIN == NULL) {
    DebugPrint(lbl_80285230 + 0x175);
    return;
  }
  if (UnitTstSkill(SIDE->unit.SKILLS, SID_FLY)) {
    SIDE->TILE_DEFENSE = PORT_BPTR(Tbl8037548CStats, SIDE->TERRAIN->STATS)->e;
    SIDE->TILE_RESISTANCE = PORT_BPTR(Tbl8037548CStats, SIDE->TERRAIN->STATS)->f;
    SIDE->TILE_AVOID = PORT_BPTR(Tbl8037548CStats, SIDE->TERRAIN->STATS)->d;
  } else {
    SIDE->TILE_DEFENSE = PORT_BPTR(Tbl8037548CStats, SIDE->TERRAIN->STATS)->b;
    SIDE->TILE_RESISTANCE = PORT_BPTR(Tbl8037548CStats, SIDE->TERRAIN->STATS)->c;
    SIDE->TILE_AVOID = PORT_BPTR(Tbl8037548CStats, SIDE->TERRAIN->STATS)->a;
  }
  PERSON = SIDE->unit.PERSON;
  DebugPrint(lbl_80285230 + 0x18D, PersonGetName(PERSON), TerrainGetMessage(SIDE->TERRAIN), SIDE->TILE_DEFENSE, SIDE->TILE_RESISTANCE, SIDE->TILE_AVOID);
}
