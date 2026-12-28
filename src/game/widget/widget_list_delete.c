#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#ifndef __MWERKS__
#include "game/widget/pointer_list_erase.h"
#endif

#include "game/vslots.h"

#ifndef PORT_GAME_SDK
// aurora's sdk has its own Vec
#define Vec Vec800E0640
#endif
struct Vec {
  u8 pad[4];
  s32 count;
  VSlots5Pad **data;
};

extern "C" {
#ifdef __MWERKS__
s32 *WordVectorErase(void *VECTOR, s32 *AT);
#endif

#pragma opt_common_subs off
// slot 8: takes a widget out of the list and deletes it
void WidgetListDelete(Vec *LIST, VSlots5Pad *WIDGET) {
#ifdef __MWERKS__
  s32 OFFSET = 0;
  s32 i;
  for (i = 0; i < LIST->count; i++, OFFSET += 4) {
    VSlots5Pad **ITEMS = LIST->data;
    if (*(VSlots5Pad **)((u8 *)ITEMS + OFFSET) == WIDGET) {
      WordVectorErase(LIST, (s32 *)((VSlots5Pad **)((u8 *)ITEMS + OFFSET)));
      if (WIDGET != NULL) {
        WIDGET->v4(1);
      }
      return;
    }
  }
#else
  for (s32 i = 0; i < LIST->count; i++) {
    if (LIST->data[i] == WIDGET) {
      erase_pointer_item(LIST->data, LIST->count, i);
      if (WIDGET != NULL) {
        WIDGET->v4(1);
      }
      return;
    }
  }
#endif
}
}

#ifndef PORT_GAME_SDK
#undef Vec
#endif
