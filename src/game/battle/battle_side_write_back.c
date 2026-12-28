#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/unit/unit_ids.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_equip_weapon.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"

#define UNIT_OF(SIDE) ((Unit802BB9C4 *)(SIDE)->original)

// writes a side back to its unit: hp, states, the weapon with its uses left and the weapon ranks. a unit without hp is
// marked to fall
PORT_C_ENTRY void BattleSideWriteBack(Battle8033AEACSide *SIDE) {
  Unit802BB9C4 *UNIT;
  UnitSetHP(UNIT_OF(SIDE), SIDE->unit.HP);
  UNIT = UNIT_OF(SIDE);
  UNIT->STATUS_HALVES[0] = SIDE->unit.STATUS_HALVES[0];
  UNIT->STATUS_HALVES[1] = SIDE->unit.STATUS_HALVES[1];
  if (SIDE->unit.HP == 0 && !UnitTstSkill(SIDE->unit.SKILLS, SID_IMMORTAL)) {
    UNIT_OF(SIDE)->FLAGS |= UNIT_BEATEN;
  }
  if (SIDE->WEAPON_SLOT >= 0) {
    ItemAssign(&SIDE->WEAPON, &SIDE->HELD);
    ItemSlotSetUses(&SIDE->WEAPON, SIDE->USES_LEFT);
    UnitSetSlot(UNIT_OF(SIDE), SIDE->WEAPON_SLOT, &SIDE->WEAPON);
    UnitCloseItemGaps(UNIT_OF(SIDE));
    UNIT = UNIT_OF(SIDE);
    UNIT->RANK[0] = SIDE->unit.RANK[0];
    UNIT->RANK[1] = SIDE->unit.RANK[1];
    UNIT->RANK[2] = SIDE->unit.RANK[2];
    UNIT->RANK[3] = SIDE->unit.RANK[3];
    UNIT->RANK[4] = SIDE->unit.RANK[4];
    UNIT->RANK[5] = SIDE->unit.RANK[5];
    UNIT->RANK[6] = SIDE->unit.RANK[6];
    UNIT->RANK[7] = SIDE->unit.RANK[7];
    if (SIDE->USES_LEFT <= 0) {
      UnitEquipWeapon(UNIT_OF(SIDE), -1);
    }
  }
}
