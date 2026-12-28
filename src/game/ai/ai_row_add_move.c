#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_functions_apart.h"

// row 600: adds x10 to the movement of the unit for good and writes its new movement as result x4
void AiRowAddMove(Unit802BB9C4 *UNIT) {
  AiEnt80375BA0 *ROW;

  ROW = lbl_80375BA0;
  UNIT->MOVE_GAIN = PORT_RD32(s32, ROW->x10) + UNIT->MOVE_GAIN;
  ((s32 *)(lbl_803353C0.state))[PORT_RD32(s32, ROW->x4)] = UnitGetMove(UNIT);
  next_row(UNIT);
}
