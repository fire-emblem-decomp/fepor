#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/menu/battle_gains.h"
#include "game/proto/battle_functions.h"

// the player's unit of the fight, null when there is none
static inline Unit802BB9C4 *player_unit(void) {
  Unit802BB9C4 *UNIT = lbl_8033AEAC.sides[0].original;
  if (UNIT != NULL) {
    if (UNIT->GROUP->FACTION == FACTION_PLAYER || UNIT->GROUP->FACTION == FACTION_ABSENT) {
      return UNIT;
    }
  }
  UNIT = lbl_8033AEAC.sides[1].original;
  if (UNIT != NULL) {
    if (UNIT->GROUP->FACTION == FACTION_PLAYER || UNIT->GROUP->FACTION == FACTION_ABSENT) {
      return UNIT;
    }
  }
  return NULL;
}

// how many levels the battle log has
static inline s8 count_levels(Battle8033AEACLog *LOG, u8 EVENT) {
  s16 POSITION = LOG->pos;
  s8 COUNT = 0;
  BattleLogReset((s16 *)LOG);
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_LEVEL_UP:
      COUNT++;
      break;
    case 0:
      goto end;
    }
    LOG->pos++;
  }
end:
  LOG->pos = POSITION;
  return COUNT;
}

static inline s16 exp_before(Battle8033AEACLog *LOG, u8 EVENT) {
  s16 POSITION = LOG->pos;
  s16 VALUE = 0;
  BattleLogReset((s16 *)LOG);
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_EXP_BEFORE:
      VALUE = (s8)LOG->events[LOG->pos].ARGUMENT;
      break;
    case 0:
      goto end;
    }
    LOG->pos++;
  }
end:
  LOG->pos = POSITION;
  return VALUE;
}

static inline s16 exp_gained(Battle8033AEACLog *LOG, u8 EVENT) {
  s16 POSITION = LOG->pos;
  s16 VALUE = 0;
  BattleLogReset((s16 *)LOG);
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_EXP_GAINED:
      VALUE = (s8)LOG->events[LOG->pos].ARGUMENT;
      break;
    case 0:
      goto end;
    }
    LOG->pos++;
  }
end:
  LOG->pos = POSITION;
  return VALUE;
}

// what the battle log says about the experience and the levels of the player's unit
void BattleLogReadGrowth(Rec801B9630 *RESULT) {
  Battle8033AEACLog *LOG;
  RESULT->u = player_unit();
  LOG = &lbl_8033AEAC.log;
  RESULT->f8 = count_levels(LOG, EV_LEVEL_UP);
  RESULT->f4 = exp_before(LOG, EV_EXP_BEFORE);
  RESULT->f6 = exp_gained(LOG, EV_EXP_GAINED);
  BattleLogReadStatGains(RESULT->GAINS);
}
