#include "m2c/m2c_prelude.h"
#include "game/map/mind_record.h"
#include "game/proto/unit_motion.h"
#include "game/unit/unit_animation_ids.h"

// the target stands still again
void TargetStandStill(void) {
  MuBlendOpen(lbl_802F99A8.TARGET, UNIT_ANIM_WAIT, 4, 0);
}
