#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/game_new.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

extern "C" {
void __dt__3StrFv(void *STRING, s32 DELETES);
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

// destroys a title with a picture
void **TitlePictureDestroy(V8029DDA4 *TITLE, s16 DELETES) {
  if (TITLE != NULL) {
    *(void **)TITLE = VTABLE_ADDRESS_8028EBE0(__vt__9V8029DD20);
    if (TITLE != NULL) {
      *(void **)TITLE = VTABLE_ADDRESS_8028EBE0(__vt__9V8029DD4C);
      if (TITLE != NULL) {
        *(void **)TITLE = VTABLE_ADDRESS_8028EBE0(__vt__9V8029DDA4);
        __dt__3StrFv(&TITLE->LABEL, -1);
        if (TITLE != NULL) {
          *(void **)TITLE = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
          if (TITLE != NULL) {
            *(void **)TITLE = __vt__9V80299D84;
          }
        }
      }
    }
    if (DELETES > 0) {
      __dl__FPv(TITLE);
    }
  }
  return (void **)TITLE;
}
}
