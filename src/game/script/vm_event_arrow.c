#include "m2c/m2c_prelude.h"
#include "game/gfx/display_flags.h"
#include "game/map/map_grids.h"
#include "game/proto/map_route.h"
#include "game/proto/event_arrows.h"
#include "game/proto/vm_event_arrow.h"
#pragma force_active off

// (X & A) != 0 && (X & B) == 0 as written, with !(X & B) mwcc shares the stack slots of the conversions
static inline u8 is_50_hz(void) {
  u8 IS = 0;
  if ((lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) != 0 && (lbl_80376554 & DISPLAY_PAL_60) == 0) IS = 1;
  return IS;
}

static inline f32 tick_length(void) {
  if (is_50_hz()) {
    return 20.0f;
  }
  return 16.666666f;
}

static inline s32 ticks_of(s32 MILLISECONDS, f32 TICK) {
  return MILLISECONDS / TICK;
}

#pragma push
#pragma optimization_level 2
#pragma force_active on
// script call EventArrowStart. the arrow grows to the point it has at this time
s32 vm_EventArrowStart(void *ID, s32 MILLISECONDS) {
  EventArrow *ARROW = EventArrowGet((sptr)ID);
  EventArrowGrowTo(ARROW, ticks_of(MILLISECONDS, tick_length()));
  return 1;
}
#pragma pop

extern Vec lbl_80284818;

static inline Vec tile_center(s32 X, s32 Y, s32 Z) {
  Vec POINT = lbl_80284818;
  POINT.x = 0.5f + X;
  POINT.y = 0.5f + Y;
  POINT.z = Z;
  return POINT;
}

#pragma use_lmw_stmw on
#pragma force_active on
// script call EventArrowAppend: the arrow, the time in milliseconds, the tile and the height. -1000 for the height is the
// ground
s32 vm_EventArrowAppend(s32 ID, s32 MILLISECONDS, s32 TILE_X, s32 TILE_Y, s32 HEIGHT) {
  EventArrow *ARROW;
  Vec POSITION;
  Vec *POINT;

  ARROW = EventArrowGet(ID);
  if (HEIGHT <= -1000) {
    HEIGHT = MapGetCursorHeight(&lbl_802D49F8, 0.5f + TILE_X, 0.5f + TILE_Y) - 1.0f;
  }
  POSITION = tile_center(TILE_X, TILE_Y, HEIGHT);
  POINT = &POSITION;
  EventArrowAddPoint(ARROW, ticks_of(MILLISECONDS, tick_length()), POINT);
  return 1;
}
