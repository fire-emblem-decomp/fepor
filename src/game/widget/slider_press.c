#include "m2c/m2c_prelude.h"

#ifdef __MWERKS__
#include "game/widget/layout_items.h"

// the value for the place the button goes down on
void SliderPress(void *OBJECT, s32 LEFT) {
  Slider800EE8FC *SLIDER = OBJECT;
  SLIDER->VALUE = (s32) ((s32) (SLIDER->MAXIMUM * (LEFT - SLIDER->BASE.BASE.X)) / (s32) SLIDER->BASE.W);
}
#else
#pragma cplusplus on
#include "game/widget/layout_items.h"

void Slider800EE8FC::v12(s32 LEFT, s32) {
  if (W != 0) VALUE = (s32)((s64)MAXIMUM * ((s64)LEFT - X) / W);
}

PORT_C_ENTRY void SliderPress(void *OBJECT, s32 LEFT) {
  static_cast<Slider800EE8FC *>(OBJECT)->Slider800EE8FC::v12(LEFT, 0);
}
#endif
