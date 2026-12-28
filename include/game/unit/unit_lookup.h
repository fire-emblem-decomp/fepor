// a unit by its id, and how many ids there are
#ifndef GAME_UNIT_LOOKUP_H
#define GAME_UNIT_LOOKUP_H

#include "game/unit/unit_record.h"

// the ids run from 1 to this, 0 is no unit
#define UNIT_IDS 159

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return 0;
}

#endif
