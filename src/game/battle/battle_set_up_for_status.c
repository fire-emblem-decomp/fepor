#include "m2c/m2c_prelude.h"
#include "game/proto/battle_set_up_for_status.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/battle/battle_side_default.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
#include "game/proto/battle_functions.h"
#pragma force_active off

/* tu file BattleSetUpForStatus */
#pragma push
#include "game/battle/battle_reset.h"

#pragma force_active on
// sets up a unit alone with the weapon in a slot and works out its battle values, which the status screens show
void BattleSetUpForStatus(Battle8033AEAC *BATTLE, Unit802BB9C4 *UNIT, s32 SLOT) {
  Cmd80285220 SETUP = lbl_80285220;
  void *ITEM;

  SETUP.unit = UNIT;
  SETUP.x = UNIT->X;
  SETUP.y = UNIT->Y;
  SETUP.weapon_slot = SLOT;
  battle_reset(BATTLE);
  BattleSideSetUnit(BATTLE, SETUP.unit);
  UnitSetPosition((Unit802BB9C4 *)BATTLE, (s8)SETUP.x, (s8)SETUP.y);
  BATTLE->flagsS |= BATTLE_ONE_SIDE;
  ITEM = SETUP.item;
  if (ITEM == NULL) {
    if (SETUP.any_slot == 0) {
      BattleSideTakeWeapon((Battle8033AEACSide *)BATTLE, BATTLE->dist, (s8)SETUP.weapon_slot);
    } else {
      BattleSideTakeItem((Battle8033AEACSide *)BATTLE, (s8)SETUP.weapon_slot);
    }
  } else {
    BattleSideArmWithItem((Battle8033AEACSide *)BATTLE, ITEM);
    if (*ItemGetFlags(ITEM) & ITEM_SHOOTER) {
      if (*ItemGetFlags(BattleSideGetWeapon(&BATTLE->sides[0])) & (ITEM_WEAPON | ITEM_MAGIC | ITEM_STAFF | ITEM_TOOL | ITEM_MAGSW)) {
        BATTLE->flagsS |= BATTLE_SHOOTER;
        ItemSlotClear(BattleSideGetWeapon(&BATTLE->sides[1]));
      }
    }
  }
  if (SETUP.on_tile) {
    BattleSideSetTerrain((Battle8033AEACSide *)BATTLE);
  }
  BattleUpdateValues((Battle8033AEAC *)BATTLE, (Battle8033AEACSide *)BATTLE, NULL, 0);
}
#pragma pop
