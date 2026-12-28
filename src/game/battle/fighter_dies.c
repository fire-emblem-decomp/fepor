#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_ids.h"
#include "game/battle/battle_record.h"

static inline void *map_unit(Battle8033AEACSide *SIDE) {
  return SIDE != NULL ? SIDE->original : NULL;
}

// 1 when a fighter dies in this battle. the log of the battle knows it before the scene shows it
s32 FighterDies(void **FIGHTER) {
  s32 DIES = 0;
  s16 SAVED_POSITION;
  Battle8033AEACLog *LOG;

  if (map_unit((Battle8033AEACSide *)*FIGHTER) == NULL) {
    return 0;
  }
  LOG = &lbl_8033AEAC.log;
  SAVED_POSITION = LOG->pos;
  BattleLogReset((s16 *)LOG);
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_ATTACKER_DIED:
      if ((void *)&lbl_8033AEAC == *FIGHTER) DIES = 1;
      break;
    case EV_DEFENDER_DIED:
      if ((void *)&lbl_8033AEAC.sides[1] == *FIGHTER) DIES = 1;
      break;
    case 0:
      goto done;
    }
    LOG->pos++;
  }
done:
  LOG->pos = SAVED_POSITION;
  return DIES;
}
