#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_lookup.h"

// writes all units into a save
void UnitsSave(sptr SAVE) {
  s32 i;
  for (i = 0; i < UNIT_IDS; i++) {
    UnitSave(&lbl_802BB9C4[i], (void *)SAVE);
  }
}
