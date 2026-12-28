#include "m2c/m2c_prelude.h"
#include "game/port_wide.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/proto/menu_functions.h"
#include "game/rect_xywh.h"
#ifdef PORT_GAME_SDK
#include "dolphin/gx/GXCull.h"
#endif

// a state of the flat layer: nothing is drawn outside of the rectangle CONTEXT points to. the unit window cuts off the face with it
void UnitStatusCutOffFace(void *STATE, void *CONTEXT) {
  const RectXYWH16 *RECT = CONTEXT;
  PORT_SCISSOR_2D(RECT->x, RECT->y, RECT->w, RECT->h);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_8008662C(void *ARGUMENT) {
  UnitStatusCutOffFace(NULL, ARGUMENT);
}
#endif
