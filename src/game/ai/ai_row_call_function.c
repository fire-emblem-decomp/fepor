#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/ident_base.h"
#include "game/ai/ai_row_record.h"
typedef s8 (*Fn)(void *);

// row 2: calls the function x14 with x18, its result says whether the behaviour is done for this turn
void AiRowCallFunction(void *SELF) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
  AiEnt80375BA0 *ROW = lbl_80375BA0;

  {
    Fn FUNCTION = IdentFind2(PORT_BPTR(void, ROW->x14.ptr));
    lbl_80375B98 = FUNCTION(PORT_BPTR(void, ROW->x18.ptr));
  }
  next_row(UNIT);
}
