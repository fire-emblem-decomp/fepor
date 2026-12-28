#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/map/mind_record.h"

// lists the enemies that threaten the unit
void CpDecideListThreats(void) {
  AiListThreats(lbl_802F99A8.UNIT);
}
