#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/item.h"

// the kind of weapon the unit has rank s in, below 0 without one
s8 UnitFindSRank(Unit802BB9C4 *UNIT) {
  return RanksFindS(UNIT->RANK);
}
