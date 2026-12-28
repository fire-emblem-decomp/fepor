#ifndef GAME_AI_SIEGE_TARGET_H
#define GAME_AI_SIEGE_TARGET_H

#include "game/unit/unit_record.h"

// an attack the computer thinks about: the tile it comes from (for an onager the tile it is aimed at), the target and how
// good it is. WEAPON is a slot of the unit, or the item number of a shooter or of a weapon the unit doesn't carry
typedef struct AiSiegeTarget {
  u8 X;
  u8 Y;
  u16 WEAPON;
  Unit802BB9C4 *UNIT;
  s32 SCORE;
} AiSiegeTarget;

PORT_LAYOUT(AiSiegeTargetLayout, sizeof(AiSiegeTarget) == 0xC &&
  PORT_OFFSET(AiSiegeTarget, UNIT) == 4 && PORT_OFFSET(AiSiegeTarget, SCORE) == 8)

#endif
