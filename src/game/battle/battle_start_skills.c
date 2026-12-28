#include "m2c/m2c_prelude.h"
#include "game/proto/battle_log_events.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/battle_functions.h"
#include "game/proto/item.h"

#include "game/battle/battle_record.h"

void BattleLogBeginBlock(void *arg0, s32 arg1);
s32 BattleFindTrianglePartners(Battle8033AEAC *arg0);

// the skills that take place before the first blow: discipline and nihil switch skills off, gamble and triangle attacks are
// marked, parity puts terrain and skills aside, and ranged use of a magic sword or the storm sword has no skills
void BattleStartSkills(Battle8033AEAC *BATTLE, u8 COMMAND, u8 FORECAST) {
  u8 *DEFENDER_SKILLS;
  Battle8033AEAC *FIGHT = BATTLE;

  BattleLogBeginBlock(&FIGHT->log, EV_BLOCK_SKILLS);
  if (UnitTstSkill(FIGHT->sides[0].unit.SKILLS, SID_HANDI)) {
    UnitClearBattleSkills((Unit802BB9C4 *)&FIGHT->sides[0]);
  }
  DEFENDER_SKILLS = FIGHT->sides[1].unit.SKILLS;
  if (UnitTstSkill(DEFENDER_SKILLS, SID_HANDI)) {
    UnitClearBattleSkills((Unit802BB9C4 *)&FIGHT->sides[1]);
  }
  if (FIGHT->flagsS & BATTLE_SHOOTER) {
    UnitClearBattleSkills((Unit802BB9C4 *)&FIGHT->sides[0]);
    UnitClearBattleSkills((Unit802BB9C4 *)&FIGHT->sides[1]);
  }
  if (UnitTstSkill(FIGHT->sides[0].unit.SKILLS, SID_GRASP) && UnitClearBattleSkills((Unit802BB9C4 *)&FIGHT->sides[1])) {
    BattleLogAdd(&FIGHT->log, EV_DEFENDER_SKILLS_NEGATED, 0);
  }
  if (UnitTstSkill(DEFENDER_SKILLS, SID_GRASP) && UnitClearBattleSkills((Unit802BB9C4 *)&FIGHT->sides[0])) {
    BattleLogAdd(&FIGHT->log, EV_ATTACKER_SKILLS_NEGATED, 0);
  }
  if (COMMAND == 0xF) {
    UnitClrSkill((u32 *)FIGHT->sides[0].unit.SKILLS, SID_GAMBLE);
    FIGHT->sides[0].TRIANGLE_ATTACK = FORECAST ? 0 : BattleFindTrianglePartners(FIGHT);
  }
  UnitClrSkill((u32 *)DEFENDER_SKILLS, SID_GAMBLE);
  if (COMMAND == 0x15 && UnitTstSkill(FIGHT->sides[0].unit.SKILLS, SID_GAMBLE)) {
    BattleLogAdd(&FIGHT->log, EV_GAMBLE, 0);
  }
  if (UnitTstSkill(FIGHT->sides[0].unit.SKILLS, SID_FAIRNESS) || UnitTstSkill(DEFENDER_SKILLS, SID_FAIRNESS)) {
    if (UnitTstSkill(FIGHT->sides[0].unit.SKILLS, SID_FAIRNESS)) {
      BattleLogAdd(&FIGHT->log, EV_ATTACKER_FAIRNESS, 0);
    }
    if (UnitTstSkill(DEFENDER_SKILLS, SID_FAIRNESS)) {
      BattleLogAdd(&FIGHT->log, EV_DEFENDER_FAIRNESS, 0);
    }
    UnitClearBattleSkills((Unit802BB9C4 *)&FIGHT->sides[0]);
    UnitClearBattleSkills((Unit802BB9C4 *)&FIGHT->sides[1]);
    BattleSideClearTerrain(&FIGHT->sides[0]);
    BattleSideClearTerrain(&FIGHT->sides[1]);
    SkillSetAdd((u32 *)FIGHT->sides[0].unit.SKILLS, SID_FAIRNESS);
    SkillSetAdd((u32 *)DEFENDER_SKILLS, SID_FAIRNESS);
    BattleLogAdd(&FIGHT->log, EV_FAIRNESS, 0);
  }
  if (UnitTstSkill(DEFENDER_SKILLS, SID_AMBUSH) && *(void **)BattleSideGetWeapon(&FIGHT->sides[1]) != NULL) {
    BattleLogAdd(&FIGHT->log, EV_AMBUSH, 0);
  }
  if (FIGHT->dist >= 2) {
    if (*ItemGetFlags(BattleSideGetWeapon(&FIGHT->sides[0])) & (ITEM_MAGSW | ITEM_STORMSW)) {
      UnitClearMeleeSkills((sptr)&FIGHT->sides[0]);
    }
    if (*ItemGetFlags(BattleSideGetWeapon(&FIGHT->sides[1])) & (ITEM_MAGSW | ITEM_STORMSW)) {
      UnitClearMeleeSkills((sptr)&FIGHT->sides[1]);
    }
  }
  if (FIGHT->sides[0].TRIANGLE_ATTACK) {
    BattleLogAdd(&FIGHT->log, EV_TRIANGLE, 0);
  }
  BattleLogEndBlock(&FIGHT->log);
}
