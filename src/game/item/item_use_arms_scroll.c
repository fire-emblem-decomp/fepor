#include "m2c/m2c_prelude.h"
#include "game/battle/battle_ids.h"
#include "game/system/proc_record.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"
#include "game/item/item_ids.h"
#include "game/item/item_slot.h"
#include "game/proto/unit_stats.h"
#include "game/proto/popup.h"
#ifdef __MWERKS__
// the original hands the kind on as a byte
void UnitRaiseWeaponRank(void *UNIT, u8 KIND);
s32 UnitSpendItemUse(void *UNIT, s32 SLOT);
#else
#include "game/proto/unit_functions.h"
#endif

static inline u8 kind_of(ItemSlot *SLOT) {
  s32 KIND;
  if (SLOT->ITEM != NULL) {
    KIND = SLOT->ITEM->TYPE;
  } else {
    KIND = ITEM_KIND_NONE;
  }
  return KIND;
}

// uses an arms scroll: the rank for the kind of weapon the unit has in its hand goes up by a letter. PARENT waits for the message
s32 ItemUseArmsScroll(Proc802B0BB8 *PARENT) {
  Unit802BB9C4 *UNIT;
  ItemSlot *WEAPON;

  WEAPON = UnitGetWeapon(UNIT = lbl_802F99A8.UNIT);
  UnitRaiseWeaponRank((u8 *)UNIT, kind_of(WEAPON));
  UnitSpendItemUse(UNIT, lbl_802F99A8.SSLOT);
  lbl_8033AEAC.flags |= BATTLE_CLASS_CHANGE;
  SayWeaponLevelUp((s8)kind_of(WEAPON), PARENT, -1, -1, -1);
  return 1;
}
