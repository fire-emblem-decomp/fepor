#include "m2c/m2c_prelude.h"
#include "game/proto/units_place_models.h"
#include "game/proto/army.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_lookup.h"

// puts the models of all units on the map in the middle of their tiles, after the ground has got its heights
void UnitsPlaceModels(void) {
  u8 WANTED[8];
  s32 ID;
  Unit802BB9C4 *UNIT;

  FactionMaskForQuery(FACTIONS_ON_MAP, WANTED);
  for (ID = 1; ID <= UNIT_IDS; ID++) {
    UNIT = unit_by_id(ID);
    if (UNIT->KEY && WANTED[UNIT->GROUP->FACTION]) {
      UnitSetModelPosition((u8 *)UNIT, (0.5f) + (f32)(s32)UNIT->MODEL_X, (0.5f) + (f32)(s32)UNIT->MODEL_Y);
    }
  }
}
