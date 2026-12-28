#include "m2c/m2c_prelude.h"
#pragma opt_strength_reduction off
#pragma cplusplus on

struct WidgetList;

struct ListWidget {
  WidgetList *OWNER;
  u8 PAD[0x3C];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual ~ListWidget();
};

struct WidgetList {
  u8 PAD[4];
  s32 COUNT;
  ListWidget **ITEMS;
};

extern "C" {
// slot 9: empties the list and deletes the widgets that were made for it
void WidgetListDeleteAll(WidgetList *LIST) {
  s32 i;

  for (i = LIST->COUNT - 1; i >= 0; i--) {
    ListWidget *WIDGET = LIST->ITEMS[i];
    if (WIDGET->OWNER == LIST) {
      delete WIDGET;
    }
  }
  LIST->COUNT = 0;
}
}
