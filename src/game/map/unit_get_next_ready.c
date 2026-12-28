#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"

static inline Unit802BB9C4 *first_unit(UnitList802D4744 *ARMY) {
  return ARMY->first;
}

static inline u8 can_act(Unit802BB9C4 *UNIT) {
  if (UNIT->FLAGS & (UNIT_ACTED | UNIT_CARRIED)) {
    return 0;
  }
  if (UNIT->ST.SLEEP) {
    return 0;
  }
  if (UNIT->ST.PARALYSE) {
    return 0;
  }
  return 1;
}

// the player's next unit after this one that can still act, or the first one without a unit of the player. NULL when all have acted
Unit802BB9C4 *UnitGetNextReady(Unit802BB9C4 *AFTER) {
  Unit802BB9C4 *HEAD = first_unit(lbl_802D4744);
  Unit802BB9C4 *START;
  Unit802BB9C4 *UNIT;

  if (HEAD == NULL) {
    return NULL;
  }
  if (AFTER != NULL && AFTER->GROUP->FACTION != FACTION_PLAYER) {
    AFTER = NULL;
  }
  if (AFTER != NULL) {
    START = AFTER->NEXT;
    if (AFTER->NEXT == NULL) {
      START = HEAD;
    }
    for (UNIT = START; UNIT != NULL; UNIT = UNIT->NEXT) {
      if (can_act(UNIT)) {
        return UNIT;
      }
    }
    for (UNIT = HEAD; UNIT != START; UNIT = UNIT->NEXT) {
      if (can_act(UNIT)) {
        return UNIT;
      }
    }
  } else {
    for (UNIT = HEAD; UNIT != NULL; UNIT = UNIT->NEXT) {
      if (can_act(UNIT)) {
        return UNIT;
      }
    }
  }
  return NULL;
}
