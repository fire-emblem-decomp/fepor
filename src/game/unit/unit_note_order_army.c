#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"

// notes the army whose orders a unit follows (BMGetOrder). ike gives them, so he gets the enemy army, which has none
void UnitNoteOrderArmy(u8 *ARMY, char *MEMBER) {
  if (UnitTstSkill(((Unit802BB9C4 *)MEMBER)->SKILLS, SID_HERO) != 0) {
    *ARMY = FACTION_ENEMY;
    return;
  }
  *ARMY = ((Unit802BB9C4 *)MEMBER)->GROUP->FACTION;
}
