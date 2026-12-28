#include "m2c/m2c_prelude.h"
#include "game/map/mind_record.h"
#include "game/proto/unit_motion.h"
#include "game/unit/unit_animation_ids.h"

// the unit stands still again
void UnitStandStill(void) {
  MuBlendOpen(lbl_802F99A8.UNIT, UNIT_ANIM_WAIT, 4, 0);
}
