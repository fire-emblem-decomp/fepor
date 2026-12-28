#include "m2c/m2c_prelude.h"
#include "game/proto/army.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_lookup.h"

// works out where the units on the map are on the screen, and which part of it they take up together
void UnitsUpdateScreenPos(void) {
  u8 WANTED[8];
  s32 ID;
  Unit802BB9C4 *UNIT;

  UnitScreenAreaReset();
  FactionMaskForQuery(FACTIONS_ON_MAP, WANTED);
  for (ID = 1; ID <= UNIT_IDS; ID++) {
    UNIT = unit_by_id(ID);
    if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] != 0) {
      UnitUpdateScreenPos(UNIT);
    }
  }
}
