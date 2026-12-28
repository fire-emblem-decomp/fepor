// how the small functions of a skill set (128 bits in four words) find the bit of a skill
#ifndef GAME_SKILL_BITS_H
#define GAME_SKILL_BITS_H

#include "game/system/database_tables.h"
#include "game/proto/system_functions.h"
#include "game/unit/skill_ids.h"

// the row of a skill that the set has, NULL without it
static inline Tbl80375488 *skill_in(u32 *BITS, u8 SKILL) {
  s32 BIT = SKILL;
  u32 *WORD;
  if (BIT < 0) {
    return NULL;
  }
  WORD = BITS;
  while (BIT >= 32) {
    WORD++;
    BIT -= 32;
  }
  if (!(*WORD & (1 << BIT))) {
    return NULL;
  }
  return SkillGet(SKILL);
}

#endif
