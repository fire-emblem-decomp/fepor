#include "m2c/m2c_prelude.h"
#include "game/battle/battle_side_default.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/battle/battle_reset.h"
#include "game/proto/battle_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"

// sets up a unit alone with the weapon in a slot, -1 for its equipped one
void BattleSetUpUnit(Battle8033AEAC *BATTLE, Unit802BB9C4 *UNIT, s32 SLOT) {
  Cmd80285220 SETUP = lbl_80285220;

  SETUP.unit = UNIT;
  SETUP.x = UNIT->X;
  SETUP.y = UNIT->Y;
  SETUP.weapon_slot = SLOT;
  battle_reset(BATTLE);
  BattleSideSetUnit(BATTLE, SETUP.unit);
  UnitSetPosition((Unit802BB9C4 *)BATTLE, (s8)SETUP.x, (s8)SETUP.y);
  BATTLE->flags |= BATTLE_ONE_SIDE;
  if (SETUP.item == NULL) {
    if (SETUP.any_slot == 0) {
      BattleSideTakeWeapon(&BATTLE->sides[0], BATTLE->dist, (s8)SETUP.weapon_slot);
    } else {
      BattleSideTakeItem(&BATTLE->sides[0], (s8)SETUP.weapon_slot);
    }
  } else {
    BattleSideArmWithItem(&BATTLE->sides[0], SETUP.item);
    if (*ItemGetFlags(SETUP.item) & ITEM_SHOOTER) {
      if (*ItemGetFlags(BattleSideGetWeapon(&BATTLE->sides[0])) & (ITEM_WEAPON | ITEM_MAGIC | ITEM_STAFF | ITEM_TOOL | ITEM_MAGSW)) {
        BATTLE->flags |= BATTLE_SHOOTER;
        ItemSlotClear(BattleSideGetWeapon(&BATTLE->sides[1]));
      }
    }
  }
  if (SETUP.on_tile != 0) {
    BattleSideSetTerrain(&BATTLE->sides[0]);
  }
}
