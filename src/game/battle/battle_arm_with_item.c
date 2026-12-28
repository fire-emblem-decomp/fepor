#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"
#include "game/proto/battle_functions.h"

#ifdef __MWERKS__
// puts a shooter or another item without a slot into the attacker's hands. against a shooter the defender has no weapon
void BattleArmWithItem(u8 *P, void *A1) {
  Battle8033AEAC *BATTLE = (Battle8033AEAC *)P;
  BattleSideArmWithItem(&BATTLE->sides[0], A1);
  if (*ItemGetFlags(A1) & ITEM_SHOOTER) {
    if (*ItemGetFlags(BattleSideGetWeapon(&BATTLE->sides[0])) & (ITEM_WEAPON | ITEM_MAGIC | ITEM_STAFF | ITEM_TOOL | ITEM_MAGSW)) {
      BATTLE->flags |= BATTLE_SHOOTER;
      ItemSlotClear(BattleSideGetWeapon(&BATTLE->sides[1]));
    }
  }
}
#else
void BattleArmWithItem(Battle8033AEAC *BATTLE, ItemSlot *ITEM) {
  Battle8033AEACSide *ATTACK = &BATTLE->sides[0];
  Battle8033AEACSide *DEFEND = &BATTLE->sides[1];
  BattleSideArmWithItem(ATTACK, (u8 *)ITEM);
  if ((*ItemGetFlags(ITEM) & ITEM_SHOOTER) != 0 &&
      (*ItemGetFlags(BattleSideGetWeapon(ATTACK)) & (ITEM_WEAPON | ITEM_MAGIC | ITEM_STAFF | ITEM_TOOL | ITEM_MAGSW)) != 0) {
    BATTLE->flags |= BATTLE_SHOOTER;
    ItemSlotClear(BattleSideGetWeapon(DEFEND));
  }
}
#endif
