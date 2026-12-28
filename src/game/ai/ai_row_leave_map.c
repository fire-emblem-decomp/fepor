#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

// row 211: from now on the unit makes for a tile where it can leave the map. on the way it still sings or steals
void AiRowLeaveMap(void *SELF) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
  u32 FLAGS;
  if (!(lbl_803353C0.flags & AI_IN_PLACE)) {
    FLAGS = UNIT->FLAGS2;
    if (!(FLAGS & UNIT_AI_IN_PLACE)) {
      UNIT->FLAGS2 = FLAGS | UNIT_AI_LEAVING;
      if (AiLeaveMap(SELF) && lbl_802F99A8.MODE == MIND_WAIT) {
        AiActWhileLeaving(SELF);
      }
    }
  }
  next_row(UNIT);
}
