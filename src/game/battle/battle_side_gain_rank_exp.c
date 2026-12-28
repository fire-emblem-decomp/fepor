#include "m2c/m2c_prelude.h"
#include "game/battle/battle_side_strings.h"
#include "game/proto/unit_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/debug_functions.h"

#include "game/item/item_record.h"

static inline s16 item_kind(ItemRec *ITEM) {
  return ITEM ? ITEM->TYPE : 0xc;
}

#pragma push
#pragma opt_propagation off
// gives the user of a weapon or staff its rank experience. knives and fangs have no rank
void BattleSideGainRankExp(Battle8033AEACSide *SIDE, ItemSlot *WEAPON) {
  if (WEAPON->ITEM == NULL) return;
  if ((u8)item_kind(WEAPON->ITEM) == ITEM_KIND_KNIFE) return;
  if ((u8)item_kind(WEAPON->ITEM) == ITEM_KIND_FANG) return;
  SIDE->RANK_UP |= UnitAddWeaponExp(&SIDE->unit, WEAPON->ITEM);
  DebugPrint(lbl_80285230 + 0x16a, UnitGetWeaponRank(&SIDE->unit, (u8)item_kind(WEAPON->ITEM)));
}
#pragma pop
