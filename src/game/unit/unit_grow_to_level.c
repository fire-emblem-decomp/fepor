#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"
#include "game/proto/bm_state.h"
#include "game/proto/system_functions_apart.h"
#include "game/port_rng_trace.h"
#include "game/proto/ident_base.h"
#include "game/map/game_state.h"
#include "game/unit/unit_record.h"
#pragma use_lmw_stmw on

#ifdef __MWERKS__
s32 ChapterBonusLevel(void *arg0);
#else
#include "game/proto/map_functions.h"
#endif

s8 DifficultyGetPromotedLevels(void);

// gives a generic unit the stats of its level: level times the class growth in percent, times 90 to 109 percent at random.
// a promoted unit first gets the levels of its unpromoted class. the enemy's level also rises with the difficulty
void UnitGrowToLevel(Unit802BB9C4 *UNIT) {
  Unit802BB9C4Class *BASE_CLASS;
  s16 RESISTANCE;
  s16 DEFENSE;
  s16 LUCK;
  s16 SPEED;
  s16 SKILL;
  s16 MAGIC;
  s16 STRENGTH;
  s16 HP;
  s32 BASE_LEVELS;
  Unit802BB9C4Class *CLASS;
  s32 LEVEL;
  s32 SPREAD;

  LEVEL = ChapterBonusLevel(BMGetChapterData(&lbl_8033A708));
  if (UNIT->GROUP->FACTION != FACTION_ENEMY) {
    LEVEL = 0;
  }
  LEVEL += UNIT->SLEVEL;
  if (LEVEL > LEVEL_CAP) {
    LEVEL = LEVEL_CAP;
  }
  if (LEVEL < 1) {
    LEVEL = 1;
  }
  UNIT->SLEVEL = LEVEL;
  CLASS = UNIT->CLASS;
  HP = LEVEL * CLASS->GROWTH[STAT_HP];
  STRENGTH = LEVEL * CLASS->GROWTH[STAT_STRENGTH];
  MAGIC = LEVEL * CLASS->GROWTH[STAT_MAGIC];
  SKILL = LEVEL * CLASS->GROWTH[STAT_SKILL];
  SPEED = LEVEL * CLASS->GROWTH[STAT_SPEED];
  LUCK = LEVEL * CLASS->GROWTH[STAT_LUCK];
  DEFENSE = LEVEL * CLASS->GROWTH[STAT_DEFENSE];
  RESISTANCE = LEVEL * CLASS->GROWTH[STAT_RESISTANCE];
  if (PORT_PTR(char, CLASS->COUNTERPART) != NULL) {
    BASE_CLASS = IdentFind(PORT_PTR(char, CLASS->COUNTERPART));
  } else {
    BASE_CLASS = NULL;
  }
  if (BASE_CLASS != NULL && UnitTstSkill(UNIT->SKILLS, SID_HIGHER) && !UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE) && !UnitTstSkill(BASE_CLASS->SKILL_BYTES, SID_HIGHER)) {
    BASE_LEVELS = DifficultyGetPromotedLevels();
    BASE_LEVELS += ChapterBonusLevel(BMGetChapterData(&lbl_8033A708));
    HP += BASE_LEVELS * BASE_CLASS->GROWTH[STAT_HP];
    STRENGTH += BASE_LEVELS * BASE_CLASS->GROWTH[STAT_STRENGTH];
    MAGIC += BASE_LEVELS * BASE_CLASS->GROWTH[STAT_MAGIC];
    SKILL += BASE_LEVELS * BASE_CLASS->GROWTH[STAT_SKILL];
    SPEED += BASE_LEVELS * BASE_CLASS->GROWTH[STAT_SPEED];
    LUCK += BASE_LEVELS * BASE_CLASS->GROWTH[STAT_LUCK];
    DEFENSE += BASE_LEVELS * BASE_CLASS->GROWTH[STAT_DEFENSE];
    RESISTANCE += BASE_LEVELS * BASE_CLASS->GROWTH[STAT_RESISTANCE];
  }
  SPREAD = 100 - (10 - FEPOR_RNG_RANGE(20, 0x8003DA78));
  UNIT->GAINS[STAT_HP] += HP * SPREAD / 10000;
  SPREAD = 100 - (10 - FEPOR_RNG_RANGE(20, 0x8003DAB4));
  UNIT->GAINS[STAT_STRENGTH] += STRENGTH * SPREAD / 10000;
  SPREAD = 100 - (10 - FEPOR_RNG_RANGE(20, 0x8003DAF0));
  UNIT->GAINS[STAT_MAGIC] += MAGIC * SPREAD / 10000;
  SPREAD = 100 - (10 - FEPOR_RNG_RANGE(20, 0x8003DB2C));
  UNIT->GAINS[STAT_SKILL] += SKILL * SPREAD / 10000;
  SPREAD = 100 - (10 - FEPOR_RNG_RANGE(20, 0x8003DB68));
  UNIT->GAINS[STAT_SPEED] += SPEED * SPREAD / 10000;
  SPREAD = 100 - (10 - FEPOR_RNG_RANGE(20, 0x8003DBA4));
  UNIT->GAINS[STAT_LUCK] += LUCK * SPREAD / 10000;
  SPREAD = 100 - (10 - FEPOR_RNG_RANGE(20, 0x8003DBE0));
  UNIT->GAINS[STAT_DEFENSE] += DEFENSE * SPREAD / 10000;
  SPREAD = 100 - (10 - FEPOR_RNG_RANGE(20, 0x8003DC1C));
  UNIT->GAINS[STAT_RESISTANCE] += RESISTANCE * SPREAD / 10000;
}
