#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_stats.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/system_functions.h"
#include "game/battle/battle_record.h"
#pragma use_lmw_stmw on
typedef struct { s16 v[8]; } Gr;

// gains of one stat for a growth in percent: one for each full 100 and the rest as a chance. with blossom the rest gets a
// second try
static inline u8 roll(s16 GROWTH, u8 BLOSSOM) {
  u8 GAINS = 0;
  if (GROWTH >= 100) {
    GROWTH -= 100;
    GAINS++;
  }
  if (GROWTH >= 100) {
    GROWTH -= 100;
    GAINS++;
  }
  if (BLOSSOM) {
    if (RollPercent(GROWTH) || RollPercent(GROWTH)) {
      GAINS++;
    }
  } else if (RollPercent(GROWTH)) {
    GAINS++;
  }
  return GAINS;
}

// a level up with random gains, for the growth mode that rolls. the person's growths and the equipped accessory's are added,
// and no gain goes over the class limits
void BattleGainRandomStats(Battle8033AEACSide *SIDE, Battle8033AEACLog *LOG) {
  Gr GROWTH;
  u8 BLOSSOM;
  Unit802BB9C4Person *PERSON;
  ItemSlot *ACCESSORY;
  s8 OVER;
  s32 i;

  BLOSSOM = UnitTstSkill(SIDE->unit.SKILLS, SID_FRAC90);
  PERSON = SIDE->unit.PERSON;
  for (i = 0; i < 8; i++) {
    GROWTH.v[i] = PERSON->GROWTH[i];
  }
  ACCESSORY = UnitGetAccessory(&SIDE->unit);
  if (ACCESSORY != NULL && ACCESSORY->ITEM != NULL) {
    for (i = 0; i < 8; i++) {
      GROWTH.v[i] += ACCESSORY->ITEM->GROWTH[i];
    }
  }
  SIDE->LV[STAT_RESISTANCE] = 0;
  SIDE->LV[STAT_DEFENSE] = 0;
  SIDE->LV[STAT_LUCK] = 0;
  SIDE->LV[STAT_SPEED] = 0;
  SIDE->LV[STAT_SKILL] = 0;
  SIDE->LV[STAT_MAGIC] = 0;
  SIDE->LV[STAT_STRENGTH] = 0;
  SIDE->LV[STAT_HP] = 0;
  SIDE->LV[STAT_HP] = roll(GROWTH.v[0], BLOSSOM);
  SIDE->LV[STAT_STRENGTH] = roll(GROWTH.v[1], BLOSSOM);
  SIDE->LV[STAT_MAGIC] = roll(GROWTH.v[2], BLOSSOM);
  SIDE->LV[STAT_SKILL] = roll(GROWTH.v[3], BLOSSOM);
  SIDE->LV[STAT_SPEED] = roll(GROWTH.v[4], BLOSSOM);
  SIDE->LV[STAT_LUCK] = roll(GROWTH.v[5], BLOSSOM);
  SIDE->LV[STAT_DEFENSE] = roll(GROWTH.v[6], BLOSSOM);
  SIDE->LV[STAT_RESISTANCE] = roll(GROWTH.v[7], BLOSSOM);
  // cut what goes over a class limit
  OVER = SIDE->LV[STAT_HP] + UnitGetBaseMaxHP(&SIDE->unit) - SIDE->unit.CLASS->CAPS[STAT_HP];
  if (OVER >= 0) SIDE->LV[STAT_HP] -= OVER;
  OVER = SIDE->LV[STAT_STRENGTH] + UnitGetBaseStr(&SIDE->unit) - SIDE->unit.CLASS->CAPS[STAT_STRENGTH];
  if (OVER >= 0) SIDE->LV[STAT_STRENGTH] -= OVER;
  OVER = SIDE->LV[STAT_MAGIC] + UnitGetBaseMpow(&SIDE->unit) - SIDE->unit.CLASS->CAPS[STAT_MAGIC];
  if (OVER >= 0) SIDE->LV[STAT_MAGIC] -= OVER;
  OVER = SIDE->LV[STAT_SKILL] + UnitGetBaseTech(&SIDE->unit) - SIDE->unit.CLASS->CAPS[STAT_SKILL];
  if (OVER >= 0) SIDE->LV[STAT_SKILL] -= OVER;
  OVER = SIDE->LV[STAT_SPEED] + UnitGetBaseQuick(&SIDE->unit) - SIDE->unit.CLASS->CAPS[STAT_SPEED];
  if (OVER >= 0) SIDE->LV[STAT_SPEED] -= OVER;
  OVER = SIDE->LV[STAT_LUCK] + UnitGetBaseLuck(&SIDE->unit) - LUCK_CAP;
  if (OVER >= 0) SIDE->LV[STAT_LUCK] -= OVER;
  OVER = SIDE->LV[STAT_DEFENSE] + UnitGetBaseDef(&SIDE->unit) - SIDE->unit.CLASS->CAPS[STAT_DEFENSE];
  if (OVER >= 0) SIDE->LV[STAT_DEFENSE] -= OVER;
  OVER = SIDE->LV[STAT_RESISTANCE] + UnitGetBaseMdef(&SIDE->unit) - SIDE->unit.CLASS->CAPS[STAT_RESISTANCE];
  if (OVER >= 0) SIDE->LV[STAT_RESISTANCE] -= OVER;
  if ((s8)SIDE->LV[STAT_HP] != 0) (*(void (*)(Battle8033AEACLog *, s32, u8))&BattleLogAdd)(LOG, EV_GAIN_HP, SIDE->LV[STAT_HP]);
  if ((s8)SIDE->LV[STAT_STRENGTH] != 0) (*(void (*)(Battle8033AEACLog *, s32, u8))&BattleLogAdd)(LOG, EV_GAIN_STRENGTH, SIDE->LV[STAT_STRENGTH]);
  if ((s8)SIDE->LV[STAT_MAGIC] != 0) (*(void (*)(Battle8033AEACLog *, s32, u8))&BattleLogAdd)(LOG, EV_GAIN_MAGIC, SIDE->LV[STAT_MAGIC]);
  if ((s8)SIDE->LV[STAT_SKILL] != 0) (*(void (*)(Battle8033AEACLog *, s32, u8))&BattleLogAdd)(LOG, EV_GAIN_SKILL, SIDE->LV[STAT_SKILL]);
  if ((s8)SIDE->LV[STAT_SPEED] != 0) (*(void (*)(Battle8033AEACLog *, s32, u8))&BattleLogAdd)(LOG, EV_GAIN_SPEED, SIDE->LV[STAT_SPEED]);
  if ((s8)SIDE->LV[STAT_LUCK] != 0) (*(void (*)(Battle8033AEACLog *, s32, u8))&BattleLogAdd)(LOG, EV_GAIN_LUCK, SIDE->LV[STAT_LUCK]);
  if ((s8)SIDE->LV[STAT_DEFENSE] != 0) (*(void (*)(Battle8033AEACLog *, s32, u8))&BattleLogAdd)(LOG, EV_GAIN_DEFENSE, SIDE->LV[STAT_DEFENSE]);
  if ((s8)SIDE->LV[STAT_RESISTANCE] != 0) (*(void (*)(Battle8033AEACLog *, s32, u8))&BattleLogAdd)(LOG, EV_GAIN_RESISTANCE, SIDE->LV[STAT_RESISTANCE]);
}
