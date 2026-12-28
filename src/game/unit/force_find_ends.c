#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"
#include "game/unit/unit_lookup.h"

// finds the ends of a list again after its units came out of a save, where they already have their neighbours. a unit that is
// alone in its list is not found here, UnitsLoad adds it
void ForceFindEnds(UnitList802D4744 *LIST) {
  s32 ID;
  Unit802BB9C4 *UNIT;

  LIST->first = NULL;
  LIST->last = NULL;
  for (ID = 1; ID <= UNIT_IDS; ID++) {
    UNIT = unit_by_id(ID);
    if (LIST->kind == UNIT->GROUP->FACTION && (UNIT->PREV != NULL || UNIT->NEXT != NULL)) {
      if (UNIT->PREV == NULL) {
        LIST->first = UNIT;
      } else if (UNIT->NEXT == NULL) {
        LIST->last = UNIT;
      }
      if (LIST->first != NULL && LIST->last != NULL) {
        return;
      }
    }
  }
}
