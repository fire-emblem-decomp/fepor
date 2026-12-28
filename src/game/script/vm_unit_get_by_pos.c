#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/army.h"
#include "game/unit/unit_lookup.h"

// script call UnitGetByPos: the unit on a tile, 0 for none
u8 vm_UnitGetByPos(s32 X, s32 Y) {
  u8 FACTIONS[8];
  Unit802BB9C4 *FOUND;
  Unit802BB9C4 *UNIT;
  s32 i;

  FOUND = NULL;
  FactionMaskForQuery(FACTIONS_ON_MAP, FACTIONS);
  for (i = 1; i <= UNIT_IDS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0 &&
        !(UNIT->FLAGS & (UNIT_CARRIED | UNIT_DEAD | UNIT_BENCHED)) && X == UNIT->X && Y == UNIT->Y) {
      FOUND = UNIT;
    }
  }
  if (FOUND == NULL) {
    return 0;
  }
  return FOUND->ID;
}
