#include "m2c/m2c_prelude.h"
#include "game/proto/unit_motion.h"
#include "game/map/mind_record.h"

// the first step of a laguz stone, the change that the player sees
void LaguzStoneShow(void *PROC) {
  MuTransformOpenHurried(lbl_802F99A8.UNIT, PROC);
}
