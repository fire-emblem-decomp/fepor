#include "m2c/m2c_prelude.h"
#include "game/proto/army.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_lookup.h"

// makes the models of all units whose files are there, when E_DispLoadWhole ends
void UnitsModelLoadDone(void) {
  u8 WANTED[8];
  s32 ID;
  Unit802BB9C4 *UNIT;

  FactionMaskForQuery(FACTIONS_ALL, WANTED);
  for (ID = 1; ID <= UNIT_IDS; ID++) {
    UNIT = unit_by_id(ID);
    if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] != 0) {
      UnitLoadModel(UNIT, 0);
    }
  }
}
