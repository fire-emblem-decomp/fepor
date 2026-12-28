#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/map_effects.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"

void UnitStatesCurePoison(void *);

// uses an antitoxin
s32 ItemUseAntitoxin(void *PARENT) {
  BattleSetUpUnit(&lbl_8033AEAC, lbl_802F99A8.UNIT, -1);
  BattleUseItem((char *)&lbl_8033AEAC, lbl_802F99A8.SLOT);
  UnitStatesCurePoison(lbl_8033AEAC.sides[0].unit.STATUS);
  AntitoxinEffectOpen(PARENT, 0);
  return 1;
}
