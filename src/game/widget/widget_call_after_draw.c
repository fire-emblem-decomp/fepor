#include "m2c/m2c_prelude.h"
#pragma cplusplus on

struct WidgetCallAfterDrawView {
  s32 data[16];
  virtual void v0();
  virtual void v1();
  virtual void v2();
};

// calls slot 2 of a widget, which comes after the draw
extern "C" void WidgetCallAfterDraw(WidgetCallAfterDrawView *WIDGET) {
  WIDGET->v2();
}
