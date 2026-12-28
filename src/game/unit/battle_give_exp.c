#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/battle_exp.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/map/game_state.h"
#include "game/proto/unit_stats.h"

// gives a unit experience outside of a fight and shows it. SKILLS_COUNT applies paragon and blossom first
void BattleGiveExp(Battle8033AEAC *BATTLE, sptr UNIT, u8 EXP, sptr PARENT, u8 SKILLS_COUNT) {
  if (SKILLS_COUNT != 0) {
    EXP = UnitApplyExpSkills(UNIT, EXP);
  }
  if (EXP > UnitGetExpRoom((void *) UNIT)) {
    EXP = UnitGetExpRoom((void *) UNIT);
  }
  if (EXP != 0) {
    BattleSetUpUnit(BATTLE, (void *) UNIT, -1);
    BattleLogAdd(&BATTLE->log, EV_EXP_BEFORE, UnitGetExp((void *) UNIT));
    if (EXP > UnitGetExpRoom((void *) UNIT)) {
      EXP = UnitGetExpRoom((void *) UNIT);
    }
    BattleLogAdd(&BATTLE->log, EV_EXP_GAINED, EXP);
    BATTLE->sides[0].EXP_GAINED = EXP;
    BMAddReportExp(&lbl_8033A708, EXP);
    BattleGainExp(&BATTLE->sides[0], EXP, NULL, &BATTLE->log);
    GrowSeqOpen((uptr) PARENT);
  }
}
