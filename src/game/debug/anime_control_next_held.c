#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/widget/layout_items.h"
#include "game/debug/anime_control_window.h"

// for the next button while it is held, as AnimeControlPreviousHeld
s32 AnimeControlNextHeld(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  G80375B70 *MENU = ANIME_CONTROL;
  Slider800EE8FC *SLIDER = MENU->SLIDER;
  if (--MENU->HOLD_TICKS > 0) {
    return 0;
  }
  SLIDER->VALUE++;
  if (SLIDER->VALUE > SLIDER->MAXIMUM) {
    SLIDER->VALUE = SLIDER->MAXIMUM;
  }
  return 0;
}
