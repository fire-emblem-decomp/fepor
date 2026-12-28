#include "m2c/m2c_prelude.h"
typedef struct MenuArg800E3238 { u32 a, b; } MenuArg800E3238;
typedef struct S_800E3238 { u8 pad[0x48]; MenuArg800E3238 v; } S_800E3238;

PORT_C_ENTRY void PlacedWidgetSetPositionPoint(S_800E3238 *WIDGET, MenuArg800E3238 *POSITION) {
  WIDGET->v = *POSITION;
}

#include "game/proto/list_box_and_window_slots.h"
