#include "m2c/m2c_prelude.h"
#include "game/proto/widget_list_slots.h"
typedef struct List800E0840 {
  s32 unk0;
  s32 count;
  void **items;
} List;

// slot 4: a widget by its place
void *WidgetListGetAt(List *LIST, s32 INDEX) {
  if (LIST->count == 0 || INDEX >= LIST->count) return NULL;
  return LIST->items[INDEX];
}
