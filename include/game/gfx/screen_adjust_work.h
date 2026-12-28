#ifndef GAME_SCREEN_ADJUST_WORK_H
#define GAME_SCREEN_ADJUST_WORK_H

#include "game/system/proc_view.h"

struct ResFixHdr;
#ifdef __MWERKS__
#pragma push
#pragma cplusplus on
#endif
struct V8029F5E0;
#ifdef __MWERKS__
#pragma pop
#endif

// BUTTONS, the arrows of the screen settings
typedef enum VIAdjustmentArrow {
  ARROW_UP,
  ARROW_DOWN,
  ARROW_LEFT,
  ARROW_RIGHT,
  ARROW_BRIGHTER,
  ARROW_DARKER,
  VI_ADJUSTMENT_ARROWS
} VIAdjustmentArrow;

typedef struct VIAdjustmentWork {
  struct ResFixHdr *PALETTE;
  // a setting has changed and the display doesn't have it yet
  u8 DIRTY;
  struct V8029F5E0 *BUTTONS[VI_ADJUSTMENT_ARROWS];
} VIAdjustmentWork;

PROC_VIEW(VIAdjustmentProc, VIAdjustmentWork)

#endif
