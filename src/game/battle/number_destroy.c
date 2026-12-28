#include "m2c/m2c_prelude.h"
#include "game/battle/damage_number_vtbl.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"
#include "game/widget/strwin.h"
void __dt__3StrFv(void *STRING, s32 FLAGS);

#ifdef __MWERKS__
void __dl__FPv(StrWin *BLOCK);
#endif

// the destructor of the number a blow takes off (Number8012421C)
StrWin *NumberDestroy(StrWin *NUMBER, s16 FLAGS) {
  if (NUMBER != NULL) {
    NUMBER->vt = VTABLE_ADDRESS8028EBB8(lbl_8029A2B8);
    __dt__3StrFv(NUMBER->f54, -1);
    if (NUMBER != NULL) {
      NUMBER->vt = VTABLE_ADDRESS8028EBB8(lbl_80298040);
      WidgetDestroy(NUMBER, 0);
    }
    if (FLAGS > 0) {
      __dl__FPv(NUMBER);
    }
  }
  return NUMBER;
}
