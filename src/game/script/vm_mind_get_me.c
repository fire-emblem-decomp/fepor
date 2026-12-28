#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/mind_record.h"
#include "game/unit/unit_record.h"

// script call MindGetMe: the unit that acts
u8 vm_MindGetMe(void) {
  const Unit802BB9C4 *UNIT = (const Unit802BB9C4 *)lbl_802F99A8.UNIT;
  if (UNIT != NULL) {
    return UNIT->ID;
  }
  return 0;
}
