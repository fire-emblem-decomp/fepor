#include "m2c/m2c_prelude.h"
#include "game/map/staff_pose_work.h"
#include "game/unit/unit_animation_ids.h"
#include "game/proto/unit_map_model.h"

// loads the animation of a unit that is about to use a staff
void StaffPoseLoad(void *PROC) {
  UnitRequestAnim(((MuRodProc *)PROC)->W.UNIT, UNIT_ANIM_STAFF);
}
