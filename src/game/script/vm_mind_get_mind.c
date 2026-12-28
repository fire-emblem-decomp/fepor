#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/mind_record.h"

// script call MindGetMind: what the unit did, or is about to do (mind_ids.h)
u8 vm_MindGetMind(void) {
  return lbl_802F99A8.LAST_MODE;
}
