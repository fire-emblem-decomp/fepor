#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/mind_record.h"
#include "game/unit/unit_record.h"

// script call MindGetTarget: the unit it acts on
u8 vm_MindGetTarget(void) {
  Unit802BB9C4 *TARGET = lbl_802F99A8.TARGET;
  if (TARGET != NULL) {
    return TARGET->ID;
  }
  return 0;
}
