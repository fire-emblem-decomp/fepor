#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/item_functions.h"
#include "game/unit/unit_record.h"
#ifdef PORT_GAME_SDK
s32 abs(s32 arg0);
#endif

static inline u8 min_range(void *item) {
  if (item != NULL) {
    return ((const ItemRec *)item)->COMBAT[5];
  }
  return 0;
}

static inline u8 max_range(void *item, Unit802BB9C4 *unit) {
  if (item != NULL) {
    return (s32)ItemGetMaxRangeFor(item, unit);
  }
  return 0;
}

// 1 when a unit's weapon reaches another unit
s32 AiWeaponReachesUnit(Unit802BB9C4 *UNIT, Unit802BB9C4 *TARGET, ItemSlot *WEAPON) {
  s8 X1 = TARGET->X;
  s8 X0 = UNIT->X;
  s32 DISTANCE;
  s32 MIN;
  s32 MAX;

  DISTANCE = (abs)(X0 - X1) + (abs)(UNIT->Y - TARGET->Y);
  MIN = min_range(WEAPON->ITEM);
  MAX = max_range(WEAPON->ITEM, UNIT);
  return MIN <= DISTANCE && DISTANCE <= MAX;
}
