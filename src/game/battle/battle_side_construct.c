#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/item/item_slot.h"
#include "game/proto/unit_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/item.h"
#include "game/proto/battle_side_clear.h"

// the constructor of a side
Battle8033AEACSide *BattleSideConstruct(Battle8033AEACSide *SIDE) {
  UnitConstruct(&SIDE->unit);
  ItemSlotConstruct(&SIDE->WEAPON);
  ItemSlotConstruct(&SIDE->HELD);
  SIDE->EFFECTIVE_AGAINST = 0;
  BattleSideClear(SIDE);
  return SIDE;
}
