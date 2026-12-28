#include "m2c/m2c_prelude.h"
#pragma cplusplus on

struct WidgetCallPlaceView {
  s32 data[16];
  virtual void v0();
  virtual void v1();
};

// calls slot 1 of a widget, which puts it in place
extern "C" void WidgetCallPlace(WidgetCallPlaceView *WIDGET) {
  WIDGET->v1();
}
