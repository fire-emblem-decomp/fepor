#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"
#include "game/proto/unit_map_model.h"
#include "game/battle/battle_record.h"

#include "game/unit/unit_record.h"

// the player's unit of the fight, null when there is none
static inline Unit802BB9C4 *player_unit(void) {
  Unit802BB9C4 *UNIT = lbl_8033AEAC.sides[0].original;
  if (UNIT != NULL) {
    if (UNIT->GROUP->FACTION == FACTION_PLAYER || UNIT->GROUP->FACTION == FACTION_ABSENT) {
      return UNIT;
    }
  }
  UNIT = lbl_8033AEAC.sides[1].original;
  if (UNIT != NULL) {
    if (UNIT->GROUP->FACTION == FACTION_PLAYER || UNIT->GROUP->FACTION == FACTION_ABSENT) {
      return UNIT;
    }
  }
  return NULL;
}

// moves the cursor on the map to the player's unit of the fight. without a map to see the script goes to label 0
void GrowSeqMoveCursor(void *PROCESS) {
  if ((u8)MapViewIsShown()) {
    Unit802BB9C4 *UNIT = player_unit();
    if (UNIT != NULL) {
      UnitPutCursorOn(UNIT, 0);
    }
  } else {
    ProcGoto(PROCESS, 0);
  }
}
