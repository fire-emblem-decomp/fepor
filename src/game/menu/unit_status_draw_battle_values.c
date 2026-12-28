#include "m2c/m2c_prelude.h"
#include "game/menu/unit_status_literals.h"
#include "game/battle/battle_record.h"
#include "game/menu/unit_status_display.h"
#include "game/proto/menu_functions.h"

#pragma opt_propagation off
// the first page's panel with the battle values, which UnitStatusInit has worked out for the unit alone
void UnitStatusDrawBattleValues(Disp8008A00C *WINDOW) {
  Battle8033AEACSide *SIDE = &lbl_8033AEAC.sides[0];
  f32 X = K_1 + WINDOW->PAGE_X;
  f32 Y = K_133 + WINDOW->PAGE_Y;
  DrawBattleValues(SIDE, 1, X, Y);
}
