#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#ifndef __MWERKS__
#include "game/widget/pointer_list_erase.h"
#endif

#include "game/vslots.h"

struct Arr {
  u8 pad[4];
  s32 count;
  VSlots5Pad **items;
};

extern "C" {
#ifdef __MWERKS__
s32 *WordVectorErase(void *VECTOR, s32 *AT);
#endif

#pragma opt_common_subs off
// slot 7: takes the widget at INDEX out of the list and deletes it
void WidgetListDeleteAt(Arr *LIST, s32 INDEX) {
#ifdef __MWERKS__
  if (LIST->count == 0 || INDEX >= LIST->count) {
#else
  if (INDEX < 0 || INDEX >= LIST->count) {
#endif
    return;
  }
  if (LIST->items[INDEX] != NULL) {
    LIST->items[INDEX]->v4(1);
  }
#ifdef __MWERKS__
  WordVectorErase(LIST, (s32 *)&LIST->items[INDEX]);
#else
  erase_pointer_item(LIST->items, LIST->count, INDEX);
#endif
}
}
