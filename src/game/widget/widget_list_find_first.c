#include "m2c/m2c_prelude.h"
#include "game/proto/interpolation.h"
#include "game/widget/pointer_list.h"
#pragma opt_strength_reduction off
#pragma use_lmw_stmw on

// slot 2: the first widget with this class and name
void *WidgetListFindFirst(PtrList800E086C *LIST, void *KIND, void *NAME) {
  s32 i;

  for (i = 0; i < LIST->n; i++) {
    if ((u8)WidgetIsOfClass(LIST->arr[i], KIND) && (u8)WidgetHasName(LIST->arr[i], NAME)) {
      return LIST->arr[i];
    }
  }
  return NULL;
}
