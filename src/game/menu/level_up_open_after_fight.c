#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"
#include "game/proto/level_up.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"

// a level was gained. a unit that is to change its class shows that instead
static inline u8 gained_level(void) {
  u32 FLAGS = lbl_8033AEAC.flags;
  if ((FLAGS >> 4) & 1) return 0;
  if (FLAGS & BATTLE_LEVEL_UP) return 1;
  return 0;
}

// the player's unit of the fight, null when there is none
static inline Unit802BB9C4 *player_unit(void) {
  Unit802BB9C4 *UNIT = lbl_8033AEAC.sides[0].original;
  if (UNIT) {
    if (UNIT->GROUP->FACTION == FACTION_PLAYER || UNIT->GROUP->FACTION == FACTION_ABSENT) return UNIT;
  }
  UNIT = lbl_8033AEAC.sides[1].original;
  if (UNIT) {
    if (UNIT->GROUP->FACTION == FACTION_PLAYER || UNIT->GROUP->FACTION == FACTION_ABSENT) return UNIT;
  }
  return NULL;
}

// opens the level up panel after a fight when the unit gained a level
s32 LevelUpOpenAfterFight(void *PARENT) {
  if (!gained_level()) return 0;
  LevelUpOpen(player_unit(), PARENT);
  return 1;
}
