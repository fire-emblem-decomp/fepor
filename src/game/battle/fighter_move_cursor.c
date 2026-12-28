#include "m2c/m2c_prelude.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_record.h"

// moves the cursor of the map to the unit of a fighter
void FighterMoveCursor(void **FIGHTER) {
  Battle8033AEACSide *SIDE = (Battle8033AEACSide *)*FIGHTER;
  Unit802BB9C4 *UNIT = SIDE != NULL ? (Unit802BB9C4 *)SIDE->original : NULL;
  if (UNIT != NULL) {
    UnitPutCursorOn(UNIT, 0);
  }
}
