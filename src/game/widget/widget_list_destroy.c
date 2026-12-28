#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/game_new.h"
#include "game/proto/widget_functions.h"
#pragma cplusplus on
#include "game/proto/widget_functions.h"
#include "game/widget/widget_list.h"

extern "C" {
#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);

// the destructor of the widget list
void *WidgetListDestroy(List800E0A14 *LIST, s16 FLAGS) {
  if (LIST != NULL) {
    ((List800E0A14Storage *)LIST)->VT = VTABLE_ADDRESS8028EBB8(lbl_80297F98);
    LIST->v9();
    if (LIST != NULL) {
      if (LIST != NULL) {
        if (LIST != NULL) {
          if (LIST->ITEMS != NULL) {
            __dl__FPv(LIST->ITEMS);
          }
        }
      }
    }
    if (FLAGS > 0) {
      __dl__FPv(LIST);
    }
  }
  return LIST;
}
#else
void *WidgetListDestroy(List800E0A14 *LIST, s16 FLAGS) {
  if (LIST != NULL) {
    if (FLAGS > 0) {
      delete LIST;
    } else {
      LIST->List800E0A14::~List800E0A14();
    }
  }
  return LIST;
}
#endif
}
