#include "m2c/m2c_prelude.h"
#pragma cplusplus on

struct WidgetCallUpdateView {
  s32 data[16];
  virtual void v0();
};

// calls slot 0 of a widget, its update
extern "C" void WidgetCallUpdate(WidgetCallUpdateView *WIDGET, s32 UNUSED) {
  WIDGET->v0();
}
