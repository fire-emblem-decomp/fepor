#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_ids.h"
#include "game/proto/ai_functions.h"

extern u8 lbl_802853E8[];
#define STR_IID_FLUTTER (lbl_802853E8 + 0x1D)

// a unit with vortex uses it, a weapon it doesn't carry
u8 AiUseVortex(Unit802BB9C4 *UNIT, StealTargetPredicate FILTER) {
  return AiAttackWithNewWeapon(FILTER, STR_IID_FLUTTER, MIND_VORTEX, lbl_802853E8);
}
