#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"

// an antitoxin is only of use against poison
s32 AntitoxinIsUseful(void *UNIT) {
  return ((Unit802BB9C4 *)UNIT)->ST.POISON != 0;
}
