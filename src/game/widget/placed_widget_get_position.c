#include "m2c/m2c_prelude.h"
typedef struct PointPair800E3218 { u32 a, b; } P8;
typedef struct S_800E3218 { u8 pad[0x48]; P8 v; } S_800E3218;
// where the widget is
void PlacedWidgetGetPosition(P8 *RESULT, S_800E3218 *WIDGET) {
  u32 TOP = WIDGET->v.b;
  RESULT->a = WIDGET->v.a;
  RESULT->b = TOP;
}
