#include "game/byte_pointer_vtbl.h"
#include "game/menu/framed_menu_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#pragma cplusplus on
#include "game/vslots.h"
#ifdef __MWERKS__
// the scroll bar with its two arrows
struct ScrollBar {
  void *VT;
  u8 PAD4[0x48];
  VSlots3 FIRST;
  u8 PAD50[0x24];
  VSlots3 LAST;
};
extern "C" {
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif
// the destructor of a scroll bar, each arrow gives up its texture
ScrollBar *ScrollBarDestroy(ScrollBar *BAR, s32 FLAGS) {
  if (BAR) {
    BAR->VT = STATIC_VTABLE(lbl_8029C218);
    if (BAR) {
      BAR->VT = STATIC_VTABLE(__vt__9V8029B91C);
      if (&BAR->LAST) {
        *(void **)&BAR->LAST = STATIC_VTABLE(__vt__9V8029B8E8);
        if (&BAR->LAST) {
          *(void **)&BAR->LAST = VTABLE_ADDRESS_8028E1BC(__vt__9V8029F5E0);
          BAR->LAST.v2();
        }
      }
      if (&BAR->FIRST) {
        *(void **)&BAR->FIRST = STATIC_VTABLE(__vt__9V8029B8E8);
        if (&BAR->FIRST) {
          *(void **)&BAR->FIRST = VTABLE_ADDRESS_8028E1BC(__vt__9V8029F5E0);
          BAR->FIRST.v2();
        }
      }
      if (BAR) {
        BAR->VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
        if (BAR) {
          BAR->VT = __vt__9V80299D84;
        }
      }
    }
    if ((s16)FLAGS > 0) __dl__FPv(BAR);
  }
  return BAR;
}
}
#else
#include "game/menu/window_scrollbar.h"

extern "C" WindowScrollBar *ScrollBarDestroy(WindowScrollBar *WINDOW, s32 FLAGS) {
  if (WINDOW != NULL) {
    if ((s16)FLAGS > 0) delete WINDOW;
    else WINDOW->~WindowScrollBar();
  }
  return WINDOW;
}
#endif
