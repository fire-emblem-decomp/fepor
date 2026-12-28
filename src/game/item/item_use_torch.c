#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/battle_functions.h"
#include "game/proto/map_effects.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"

// uses a torch: the unit sees 4 tiles further, one less each turn
s32 ItemUseTorch(Proc802B0BB8 *PARENT) {
  BattleSetUpUnit(&lbl_8033AEAC, lbl_802F99A8.UNIT, -1);
  BattleUseItem((char *)&lbl_8033AEAC, lbl_802F99A8.SLOT);
  lbl_8033AEAC.sides[0].unit.ST.TORCH = 4;
  TorchEffectOpen((sptr)PARENT, 0);
  return 1;
}
