#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/widget/list_box_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/game_new.h"
#include "game/proto/child_window.h"
#include "game/proto/tex_db.h"
#include "game/widget/list_box_record.h"
#ifndef __MWERKS__
PORT_C_ENTRY void StrVectorClear(VecStr800CA9F0 *VECTOR);
#else
extern "C" void __dl__FPv(void *OBJECT);

// the vectors of the original, one class on the other. of their destructors only the last does something
struct ValueStorage : ListBoxValues800DDC34 {
  ~ValueStorage() { if (DATA != NULL) __dl__FPv(DATA); }
};
struct ValueBase : ValueStorage { ~ValueBase() {} };
struct ValueVector : ValueBase { ~ValueVector() {} };
struct NameStorage : VecStr800CA9F0 {
  ~NameStorage() { StrVectorDestroy(this, 0); }
};
struct NameVector : NameStorage { ~NameVector() {} };
#endif

// the destructor of a list box
extern "C" void *ListBoxDestroy(u8 *OBJECT, s16 FLAGS) {
#ifdef __MWERKS__
  ListBox800DDC34 *LIST = (ListBox800DDC34 *)OBJECT;
  if (OBJECT != NULL) {
    LIST->BASE.BASE.BASE.VT = VTABLE_ADDRESS_8028EBE0(LIST_BOX_VTABLE);
    ((ValueVector *)&LIST->VALUES)->~ValueVector();
    ((NameVector *)&LIST->NAMES)->~NameVector();
    ChildWindowDestroy(OBJECT, 0);
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
#else
  ListBox800DDC34 *LIST = static_cast<ListBox800DDC34 *>(static_cast<void *>(OBJECT));
  if (FLAGS > 0) {
    delete LIST;
  } else if (LIST != NULL) {
    LIST->~ListBox800DDC34();
  }
#endif
  return OBJECT;
}

#ifndef __MWERKS__
ListBox800DDC34::~ListBox800DDC34() {
  __dl__FPv(VALUES.DATA);
  StrVectorClear(&NAMES);
  __dl__FPv(NAMES.DATA);
}
#endif
