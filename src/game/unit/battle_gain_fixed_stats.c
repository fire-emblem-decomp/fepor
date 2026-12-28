#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_tst_skill.h"
#include "game/battle/battle_record.h"

#define RAISE(i) if (SIDE->unit.GROW[i] >= PRICE) { SIDE->unit.GROW[i] -= PRICE; SIDE->GAIN[i]++; }

// a level up in the growth mode without chance: each stat whose counter has reached 100 (90 with blossom) goes up and pays
// that much, at most twice
void BattleGainFixedStats(Battle8033AEACSide *SIDE, Battle8033AEACLog *LOG) {
  s32 PRICE;
  s32 ROUND;
  s32 i;
  s8 OVER;

  for (i = 7; i >= 0; i--) {
    SIDE->GAIN[i] = 0;
  }
  PRICE = UnitTstSkill(SIDE->unit.SKILLS, SID_FRAC90) ? 90 : 100;
  for (ROUND = 0; ROUND < 2; ROUND++) {
    RAISE(0);
    RAISE(1);
    RAISE(2);
    RAISE(3);
    RAISE(4);
    RAISE(5);
    RAISE(6);
    RAISE(7);
  }
  OVER = SIDE->GAIN[STAT_HP] + UnitGetBaseMaxHP(&SIDE->unit) - SIDE->unit.CLASS->UCAPS[STAT_HP];
  if (OVER >= 0) {
    SIDE->GAIN[STAT_HP] -= OVER;
  }
  OVER = SIDE->GAIN[STAT_STRENGTH] + UnitGetBaseStr(&SIDE->unit) - SIDE->unit.CLASS->UCAPS[STAT_STRENGTH];
  if (OVER >= 0) {
    SIDE->GAIN[STAT_STRENGTH] -= OVER;
  }
  OVER = SIDE->GAIN[STAT_MAGIC] + UnitGetBaseMpow(&SIDE->unit) - SIDE->unit.CLASS->UCAPS[STAT_MAGIC];
  if (OVER >= 0) {
    SIDE->GAIN[STAT_MAGIC] -= OVER;
  }
  OVER = SIDE->GAIN[STAT_SKILL] + UnitGetBaseTech(&SIDE->unit) - SIDE->unit.CLASS->UCAPS[STAT_SKILL];
  if (OVER >= 0) {
    SIDE->GAIN[STAT_SKILL] -= OVER;
  }
  OVER = SIDE->GAIN[STAT_SPEED] + UnitGetBaseQuick(&SIDE->unit) - SIDE->unit.CLASS->UCAPS[STAT_SPEED];
  if (OVER >= 0) {
    SIDE->GAIN[STAT_SPEED] -= OVER;
  }
  OVER = SIDE->GAIN[STAT_LUCK] + UnitGetBaseLuck(&SIDE->unit) - LUCK_CAP;
  if (OVER >= 0) {
    SIDE->GAIN[STAT_LUCK] -= OVER;
  }
  OVER = SIDE->GAIN[STAT_DEFENSE] + UnitGetBaseDef(&SIDE->unit) - SIDE->unit.CLASS->UCAPS[STAT_DEFENSE];
  if (OVER >= 0) {
    SIDE->GAIN[STAT_DEFENSE] -= OVER;
  }
  OVER = SIDE->GAIN[STAT_RESISTANCE] + UnitGetBaseMdef(&SIDE->unit) - SIDE->unit.CLASS->UCAPS[STAT_RESISTANCE];
  if (OVER >= 0) {
    SIDE->GAIN[STAT_RESISTANCE] -= OVER;
  }
  if (SIDE->GAIN[STAT_HP] != 0) BattleLogAdd(LOG, EV_GAIN_HP, SIDE->GAIN[STAT_HP]);
  if (SIDE->GAIN[STAT_STRENGTH] != 0) BattleLogAdd(LOG, EV_GAIN_STRENGTH, SIDE->GAIN[STAT_STRENGTH]);
  if (SIDE->GAIN[STAT_MAGIC] != 0) BattleLogAdd(LOG, EV_GAIN_MAGIC, SIDE->GAIN[STAT_MAGIC]);
  if (SIDE->GAIN[STAT_SKILL] != 0) BattleLogAdd(LOG, EV_GAIN_SKILL, SIDE->GAIN[STAT_SKILL]);
  if (SIDE->GAIN[STAT_SPEED] != 0) BattleLogAdd(LOG, EV_GAIN_SPEED, SIDE->GAIN[STAT_SPEED]);
  if (SIDE->GAIN[STAT_LUCK] != 0) BattleLogAdd(LOG, EV_GAIN_LUCK, SIDE->GAIN[STAT_LUCK]);
  if (SIDE->GAIN[STAT_DEFENSE] != 0) BattleLogAdd(LOG, EV_GAIN_DEFENSE, SIDE->GAIN[STAT_DEFENSE]);
  if (SIDE->GAIN[STAT_RESISTANCE] != 0) BattleLogAdd(LOG, EV_GAIN_RESISTANCE, SIDE->GAIN[STAT_RESISTANCE]);
}
