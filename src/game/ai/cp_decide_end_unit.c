#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/map/mind_record.h"
#include "game/unit/unit_record.h"

// the unit has had its turn
void CpDecideEndUnit(void) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  UNIT->FLAGS |= UNIT_ACTED;
}
