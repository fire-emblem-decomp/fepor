#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/proto/child_window.h"
#include "game/proto/tex_db.h"
// the destructor of a drop box, FREE above 0 gives its memory back too
#ifdef __MWERKS__
void __dl__FPv(void *);

#include "game/widget/drop_box_record.h"
void *DropBoxDestroy(u8 *OBJECT, s16 FREE) {
  Widget8011DB70 *LIST = (Widget8011DB70 *)OBJECT;
  if (OBJECT != NULL) {
    LIST->BASE.BASE.BASE.VT = VTABLE_ADDRESS_8028E1BC(DROP_BOX_VTABLE);
    // each layer of the vector class tests its own address
    if (&LIST->VALS != NULL) {
      if (&LIST->VALS != NULL) {
        if (&LIST->VALS != NULL) {
          if (LIST->VALS.data != NULL) {
            __dl__FPv(LIST->VALS.data);
          }
        }
      }
    }
    if (&LIST->NAMES != NULL) {
      if (&LIST->NAMES != NULL) {
        StrVectorDestroy(&LIST->NAMES, 0);
      }
    }
    ChildWindowDestroy(OBJECT, 0);
    if (FREE > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
#pragma cplusplus on
#include "game/widget/drop_box_record.h"

PORT_C_ENTRY void StrVectorClear(VecStr800CA9F0 *VECTOR);

Widget8011DB70::~Widget8011DB70() {
  __dl__FPv(VALS.DATA);
  StrVectorClear(&NAMES);
  __dl__FPv(NAMES.DATA);
}

PORT_C_ENTRY void *DropBoxDestroy(u8 *OBJECT, s16 FREE) {
  Widget8011DB70 *LIST = static_cast<Widget8011DB70 *>(static_cast<void *>(OBJECT));
  if (FREE > 0) {
    delete LIST;
  } else if (LIST != NULL) {
    LIST->~Widget8011DB70();
  }
  return OBJECT;
}
#endif
