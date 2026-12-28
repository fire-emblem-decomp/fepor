#include "m2c/m2c_prelude.h"
#include "game/item/item_ids.h"
#include "game/item/item_slot.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"

static inline s32 kind_of(ItemSlot *SLOT) {
  if (SLOT->ITEM != NULL) {
    return SLOT->ITEM->TYPE;
  }
  return ITEM_KIND_NONE;
}

// whether an arms scroll is of use: the unit has a weapon in its hand, not a staff or a knife, and the rank can still rise. rank s is
// only for one kind of weapon
s32 ArmsScrollIsUseful(Unit802BB9C4 *UNIT) {
  ItemSlot *WEAPON;
  u8 RANK;
  u8 HIGHEST;

  WEAPON = (void *)UnitGetWeapon(UNIT);
  if (WEAPON == NULL || WEAPON->ITEM == NULL) {
    return 0;
  }
  if ((u8)kind_of(WEAPON) >= ITEM_KIND_KNIFE) {
    return 0;
  }
  RANK = UnitGetWeaponRank(UNIT, (u8)kind_of(WEAPON));
  HIGHEST = UnitLimitWeaponRank(UNIT, kind_of(WEAPON), 0xFF);
  RANK = RankGetStart(RANK);
  HIGHEST = RankGetStart(HIGHEST);
  if (RANK == HIGHEST) {
    return 0;
  }
  if (RANK == WEAPON_RANK_A && UnitFindSRank(UNIT) >= 0) {
    return 0;
  }
  return 1;
}
