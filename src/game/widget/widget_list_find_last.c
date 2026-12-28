#include "m2c/m2c_prelude.h"
#include "game/proto/interpolation.h"
#include "game/widget/pointer_list.h"
#pragma opt_strength_reduction off
#pragma use_lmw_stmw on

// slot 3: the last widget with this class and name
void *WidgetListFindLast(PtrList800E086C *LIST, void *KIND, void *NAME) {
  s32 i;

  for (i = LIST->n - 1; i >= 0; i--) {
    if ((u8)WidgetIsOfClass(LIST->arr[i], KIND) && (u8)WidgetHasName(LIST->arr[i], NAME)) {
      return LIST->arr[i];
    }
  }
  return NULL;
}
