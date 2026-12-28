#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/map_effects.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"

// uses an elixir: it heals everything
s32 ItemUseElixir(void *PARENT) {
  BattleSetUpUnit(&lbl_8033AEAC, lbl_802F99A8.UNIT, -1);
  BattleUseHealingItem(&lbl_8033AEAC, lbl_802F99A8.SLOT, 127);
  ElixirEffectOpen(PARENT, 0);
  return 1;
}
