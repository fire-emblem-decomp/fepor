#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_motion.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

static inline void setF(ItemSlot *it, s32 v) { it->EQUIPPED = v; }

// script call UnitSetWeaponAway
s32 vm_UnitSetWeaponAway(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT;
  s32 I;
  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    return -1;
  }
  I = UnitGetEquipWepI(UNIT);
  if (I < 0) {
    return -1;
  }
  setF(UnitGetItem(UNIT, I), 0);
  if (I >= 0 && I <= 3) {
    MuBlendOpen(UNIT, 0, 4, 0);
  }
  return I;
}
