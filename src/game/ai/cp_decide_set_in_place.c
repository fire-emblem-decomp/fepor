#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/ai/ai_state.h"
#include "game/unit/unit_record.h"
#define AI_UNIT_FLAGS(U) (((Unit802BB9C4 *)(U))->FLAGS2)

// notes whether the unit has to act from the tile it stands on
void CpDecideSetInPlace(void *STATE, void *UNIT) {
  if (AI_UNIT_FLAGS(UNIT) & UNIT_AI_IN_PLACE) {
    lbl_803353C0.flags |= AI_IN_PLACE;
    return;
  }
  lbl_803353C0.flags &= ~AI_IN_PLACE;
}
