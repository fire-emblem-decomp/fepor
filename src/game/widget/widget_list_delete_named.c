#include "m2c/m2c_prelude.h"
#include "game/proto/interpolation.h"
#pragma cplusplus on
#ifndef __MWERKS__
#include "game/widget/pointer_list_erase.h"
#include "game/widget/widget_record.h"
#endif
#pragma use_lmw_stmw on

#ifdef __MWERKS__
struct Item {
  u8 pad[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual ~Item();
};
#else
typedef Widget800DFFEC Item;
#endif

struct List {
  u8 pad[4];
  s32 count;
  Item **items;
};

extern "C" {

#ifdef __MWERKS__
s32 *WordVectorErase(void *VECTOR, s32 *AT);
#endif

// slot 6: deletes the widgets with this class and name. both counters go on after one is gone, so the widget right
// behind it is skipped
void WidgetListDeleteNamed(List *LIST, void *KIND, void *NAME) {
  s32 i, j = 0;
  for (i = 0; i < LIST->count; i++, j++) {
    if ((u8)WidgetIsOfClass(LIST->items[j], (const char *)KIND) && (u8)WidgetHasName(LIST->items[j], (const char *)NAME)) {
      delete LIST->items[j];
#ifdef __MWERKS__
      WordVectorErase(LIST, (s32 *)&LIST->items[i]);
#else
      erase_pointer_item(LIST->items, LIST->count, i);
#endif
    }
  }
}
}
