#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

// a point more in the support with a partner, after a conversation
void UnitAddSupportPoint(Unit802BB9C4 *UNIT, s32 PARTNER) {
  UNIT->SUPPORT[PARTNER]++;
}
