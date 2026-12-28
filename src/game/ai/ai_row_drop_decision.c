#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_state.h"

// row 7: drops the decision of an earlier row
void AiRowDropDecision(void *SELF) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
  lbl_803353C0.done = 0;
  next_row(UNIT);
}
