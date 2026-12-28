#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"

// row -1: does nothing
void AiRowNothingMinus1(void *SELF) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
  next_row(UNIT);
}
