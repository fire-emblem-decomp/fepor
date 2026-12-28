#include "m2c/m2c_prelude.h"
#pragma cplusplus on

struct Cmp {};

#ifndef PORT_GAME_SDK
// aurora's sdk has its own Vec
#define Vec Vec800E0478
#endif
struct Vec {
  u8 pad[4];
  s32 count;
  s32 *data;
  s32 *begin() { return data; }
  s32 *end() { return data + count; }
};

extern "C" void SortWidgets(s32 *FIRST, s32 *LAST, Cmp COMPARE);

inline void sort(Vec *LIST) {
  Cmp COMPARE;
  SortWidgets(LIST->begin(), LIST->end(), COMPARE);
}

extern "C" {
// slot 0 of the widget list: sorts it by layer, widgets of one layer keep their order
void WidgetListSort(Vec *LIST) {
  sort(LIST);
}
}

#ifndef PORT_GAME_SDK
#undef Vec
#endif
