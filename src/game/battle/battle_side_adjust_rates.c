#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"

// skills, states and items that change the finished rates: deadeye doubles hit, gamble halves hit and doubles critical, a
// paralysed target is always hit, and sealcrit on the target's weapon or the unit's own accessory ends critical hits. a
// target with SID_WEAK_A only takes damage from weapons made for it
void BattleSideAdjustRates(Battle8033AEACSide *SIDE, Battle8033AEACSide *TARGET) {
  ItemSlot *ACCESSORY;

  if (UnitTstSkill(SIDE->unit.SKILLS, SID_SNIPE)) SIDE->hit *= 2;
  if (UnitTstSkill(SIDE->unit.SKILLS, SID_GAMBLE)) {
    SIDE->hit /= 2;
    SIDE->CRITICAL_RATE *= 2;
  }
  if (TARGET->unit.ST.PARALYSE) SIDE->hit = 100;
  if (TARGET->HELD.ITEM != NULL && (*ItemGetFlags(&TARGET->HELD) & ITEM_SEALCRIT)) SIDE->CRITICAL_RATE = 0;
  ACCESSORY = UnitGetAccessory(&SIDE->unit);
  if (ACCESSORY != NULL && ACCESSORY->ITEM != NULL && (*ItemGetFlags(ACCESSORY) & ITEM_SEALCRIT)) SIDE->CRITICAL_RATE = 0;
  if (UnitTstSkill(TARGET->unit.SKILLS, SID_WEAK_A) && !(*ItemGetFlags(&SIDE->HELD) & ITEM_WEAKA)) {
    SIDE->attack = 0;
  }
}
