#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"

#include "game/unit/rhythm_table.h"
#include "game/unit/skill_ids.h"
#include "game/system/game_settings.h"

extern const f32 lbl_80378C60;
#define K_MINUS_0_8 lbl_80378C60
extern const f32 lbl_80378C64;
#define K_MINUS_0_4 lbl_80378C64
extern const f32 lbl_80378C68;
#define K_0_4 lbl_80378C68
extern const f32 lbl_80378C6C;
#define K_0_8 lbl_80378C6C

// what the biorhythm adds in a battle
typedef struct BattleBonuses8016725C {
  s8 POWER;
  s8 DEFENSE;
  s8 HIT;
  s8 AVOID;
  s8 CRITICAL;
} BattleBonuses8016725C;

PORT_LAYOUT(BattleBonuses8016725CLayout,
  sizeof(BattleBonuses8016725C) == 5 &&
  PORT_OFFSET(BattleBonuses8016725C, POWER) == 0 &&
  PORT_OFFSET(BattleBonuses8016725C, DEFENSE) == 1 &&
  PORT_OFFSET(BattleBonuses8016725C, HIT) == 2 &&
  PORT_OFFSET(BattleBonuses8016725C, AVOID) == 3 &&
  PORT_OFFSET(BattleBonuses8016725C, CRITICAL) == 4)

// the battle bonuses of a biorhythm, one row of lbl_80281110 for each of its five bands from the best to the worst. tempest
// doubles
// them, serenity halves them
void RhythmBonuses(s8 BONUS[5], void *SKILLS, f32 RHYTHM) {
  BattleBonuses8016725C *TOTAL = (BattleBonuses8016725C *)BONUS;
  Tbl80281110 BANDS;
  u8 BAND;

  BAND = 0;
  BANDS = lbl_80281110;
  TOTAL->CRITICAL = 0;
  TOTAL->AVOID = 0;
  TOTAL->HIT = 0;
  TOTAL->DEFENSE = 0;
  TOTAL->POWER = 0;
  if (RHYTHM <= K_MINUS_0_8) {
    BAND = 1;
  }
  if (RHYTHM <= K_MINUS_0_4) {
    BAND++;
  }
  if (RHYTHM <= K_0_4) {
    BAND++;
  }
  if (RHYTHM <= K_0_8) {
    BAND++;
  }
  TOTAL->POWER = BANDS.v[BAND][0];
  TOTAL->DEFENSE = BANDS.v[BAND][1];
  TOTAL->HIT = BANDS.v[BAND][2];
  TOTAL->AVOID = BANDS.v[BAND][3];
  TOTAL->CRITICAL = BANDS.v[BAND][4];
  if (UnitTstSkill(SKILLS, SID_TEMPER)) {
    TOTAL->POWER *= 2;
    TOTAL->DEFENSE *= 2;
    TOTAL->HIT *= 2;
    TOTAL->AVOID *= 2;
    TOTAL->CRITICAL *= 2;
  }
  if (UnitTstSkill(SKILLS, SID_CALM)) {
    TOTAL->POWER /= 2;
    TOTAL->DEFENSE /= 2;
    TOTAL->HIT /= 2;
    TOTAL->AVOID /= 2;
    TOTAL->CRITICAL /= 2;
  }
}
