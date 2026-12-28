#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_record_names.h"
#include "game/map/game_state.h"
#include "game/unit/unit_lists.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_tst_skill.h"

// what happens to a unit that has no hp left: an immortal one stays with 1, the player's joins the dead with its chapter and
// loses its support points, and the record of any other becomes free unless it only pretends to be dead
void UnitBury(Unit802BB9C4 *UNIT) {
  if (UNIT->HP != 0) return;
  if (UnitTstSkill(UNIT->SKILLS, SID_IMMORTAL)) {
    UnitSetHP(UNIT, 1);
    UNIT->FLAGS &= ~0x800;
    return;
  }
  UNIT->FLAGS |= UNIT_DEAD;
  UnitFreeModel((Anim_8004B3D8 *)UNIT, 1);
  if (UNIT->GROUP->FACTION == FACTION_PLAYER) {
    ForceRemoveUnit(UNIT->GROUP, UNIT);
    ForceAddUnitFirst(lbl_802D4744 + FACTION_DEAD, UNIT);
    UNIT->FLAGS |= 0x8000;
    UNIT->F228.LAST_CHAPTER = lbl_8033A708.CHAPTER;
    UnitEndSupports(UNIT);
    return;
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_TEMP_ON_DIE)) {
    ForceRemoveUnit(UNIT->GROUP, UNIT);
    ForceAddUnitFirst(lbl_802D4744 + FACTION_FEIGNED_DEATH, UNIT);
    UnitSetHP(UNIT, UnitGetMaxHP(UNIT));
    return;
  }
  ForceRemoveUnit(UNIT->GROUP, UNIT);
  UnitClear(UNIT, -1);
  ForceAddUnit(lbl_802D4744 + FACTION_FREE, UNIT);
}
