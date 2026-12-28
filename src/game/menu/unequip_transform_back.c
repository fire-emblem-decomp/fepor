#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/proc.h"
#include "game/proto/unit_has_beast_accessory.h"
#include "game/proto/menu_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_motion.h"
#include "game/map/mind_record.h"

// plays the change of form on the map. a unit that is a lycanthrope and still wears such an accessory stays as it is
void UnequipTransformBack(void *PROC) {
  u8 KEEPS = 0;

  if (UnitTstSkill(lbl_802F99A8.UNIT->SKILLS, SID_LYCANTHROPE)) {
    KEEPS |= 1;
  }
  if ((u8)UnitHasBeastAccessory(lbl_802F99A8.UNIT)) {
    KEEPS |= 2;
  }
  switch (KEEPS) {
  case 3:
    UnitChangeBack(lbl_802F99A8.UNIT);
    ProcEnd(PROC);
    break;
  case 0:
  case 1:
  case 2:
  default:
    MuTransformOpenHurried(lbl_802F99A8.UNIT, PROC);
    break;
  }
}
