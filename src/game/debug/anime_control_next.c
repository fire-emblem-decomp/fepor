#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/widget/layout_items.h"
#include "game/debug/anime_control_window.h"

// the next button: one frame on
s32 AnimeControlNext(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  Slider800EE8FC *SLIDER;

  SLIDER = ANIME_CONTROL->SLIDER;
  SLIDER->VALUE++;
  if (SLIDER->VALUE > SLIDER->MAXIMUM) {
    SLIDER->VALUE = SLIDER->MAXIMUM;
  }
  ANIME_CONTROL->HOLD_TICKS = 8;
  return 0;
}
