#include "m2c/m2c_prelude.h"
#include "game/battle/battle_ids.h"
#include "game/proto/unit_functions.h"
#include "game/proto/proc.h"
#include "game/item/item_effect_table.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"

// uses a laguz stone or a laguz gem: the laguz takes its beast form (ITEM_EFFECT_TABLE)
s32 ItemUseLaguzStone(Proc802B0BB8 *PARENT) {
  UnitSpendItemUse(lbl_802F99A8.UNIT, lbl_802F99A8.SSLOT);
  lbl_8033AEAC.flagsS |= BATTLE_CLASS_CHANGE;
  ProcStartBlocking(ITEM_EFFECT_TABLE, PARENT);
  return 1;
}
