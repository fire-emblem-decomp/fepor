#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/proto/widget_functions.h"

#ifdef __MWERKS__
#include "game/widget/widget_list.h"
// the constructor of the widget list
void *WidgetListConstruct(void **SELF) {
  List800E0A14Storage *LIST = (List800E0A14Storage *)SELF;
  LIST->VT = VTABLE_ADDRESS8028EBB8(lbl_80297F98);
  LIST->CAPACITY = 0;
  LIST->COUNT = 0;
  LIST->ITEMS = 0;
  LIST->F0C = 0;
  return SELF;
}
#else
#pragma cplusplus on
#include "game/widget/widget_list.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif

PORT_C_ENTRY void *WidgetListConstruct(void **STORAGE) {
  return ::new (STORAGE) List800E0A14();
}
#endif
