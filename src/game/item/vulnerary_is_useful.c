#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_get_max_hp.h"

// a vulnerary is for a unit that is hurt
s32 VulneraryIsUseful(void *USER) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)USER;
  s8 HP = UNIT->HP;

  return HP < UnitGetMaxHP(UNIT);
}
