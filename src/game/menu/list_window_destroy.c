#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/proto/menu_functions_apart.h"
#pragma cplusplus on
#include "game/menu/elem_list.h"
#include "game/menu/list_window_record.h"
extern "C" {
#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);
#endif
}
// the list functions take the 16 byte ElemList, the window only holds its first 12 bytes
#define CHILDREN(P) ((ElemList *)&(P)->COUNT)
// the destructors of the list classes, each with its own null check
inline void clear_nodes(ElemList *LIST) {
  if (LIST != NULL) {
    ElemNode *END = &LIST->END;
#ifdef __MWERKS__
    ListEraseRange(LIST, ElemIt(END->NEXT), ElemIt(END));
#else
    LIST->erase(ElemIt(END->NEXT), ElemIt(END));
#endif
  }
}
inline void destroy_base(ElemList *LIST) { if (LIST != NULL) clear_nodes(LIST); }
inline void destroy_list(ElemList *LIST) { if (LIST != NULL) destroy_base(LIST); }
// the destructor of a window with children, which lets go of them from the last to the first
extern "C" Win8029C270 *ListWindowDestroy(Win8029C270 *WINDOW, s16 FLAGS) {
  if (WINDOW) {
    WINDOW->BASE.VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C270);
    while (WINDOW->COUNT != 0) {
      Elem *CHILD = (Elem *)WINDOW->PREV->VAL;
      if (CHILD) {
        if (--CHILD->REFERENCES == 0) delete CHILD;
      }
      CHILDREN(WINDOW)->erase(ElemIt((ElemNode *)WINDOW->PREV));
    }
    destroy_list(CHILDREN(WINDOW));
    if (WINDOW) {
      WINDOW->BASE.VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
      if (WINDOW) WINDOW->BASE.VT = __vt__9V80299D84;
    }
    if (FLAGS > 0) __dl__FPv(WINDOW);
  }
  return WINDOW;
}
