#include "m2c/m2c_prelude.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_lists.h"
#include "game/unit/unit_record.h"

// frees the models of the units off the map, the dead and the ones that only seemed to die, before SCENE_MAP
void UnitsFreeModelsOffMap(void) {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *NEXT;

  for (UNIT = lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    UnitFreeModel(UNIT, 0);
  }
  for (UNIT = lbl_802D4744[FACTION_DEAD].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    UnitFreeModel(UNIT, 0);
  }
  for (UNIT = lbl_802D4744[FACTION_FEIGNED_DEATH].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    UnitFreeModel(UNIT, 0);
  }
}
