#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/proto/widget_functions.h"
#include "game/proto/widget.h"
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif
#pragma cplusplus on
#include "game/proto/widget.h"
#include "game/proto/widget_functions.h"
#include "game/widget/placed_widget.h"
#include "game/widget/layout_record.h"
#include "game/port_wide.h"
#define KEY_POSITION lbl_8027B058     // "pos"
#define KEY_COLOR (lbl_8027B058 + 4)  // "rgba"
#ifdef __MWERKS__
typedef struct { u8 b[0xC]; } Str;
typedef struct { u8 b; } Alloc;
#include "game/val8.h"
extern "C" {
void __ct__3StrFPCcRC5Alloc(Str *STRING, const char *TEXT, Alloc *ALLOCATOR);
Val TexDbFind(void *CONFIG, Str *KEY);
void __dt__3StrFv(Str *STRING, s16 FLAGS);
extern char lbl_8027B058[];

void *PlacedWidgetConstruct(Widget800E3540 *WIDGET, void *SOURCE, void *CONFIG) {
  Val VALUE;
  Str POSITION_KEY;
  Alloc ALLOCATOR1;
  Str COLOR_KEY;
  Alloc ALLOCATOR2;

  WidgetCreateFromConfig((Widget800DFFEC *)WIDGET, (struct ResIface *)SOURCE, CONFIG);
  WIDGET->BASE.VT = VTABLE_ADDRESS8028EBB8(lbl_80298040);
  __ct__3StrFPCcRC5Alloc(&POSITION_KEY, KEY_POSITION, &ALLOCATOR1);
  VALUE = TexDbFind(CONFIG, &POSITION_KEY);
  __dt__3StrFv(&POSITION_KEY, -1);
  WIDGET->X = VALUE.v[0];
  WIDGET->Y = VALUE.v[1];
  __ct__3StrFPCcRC5Alloc(&COLOR_KEY, KEY_COLOR, &ALLOCATOR2);
  VALUE = TexDbFind(CONFIG, &COLOR_KEY);
  __dt__3StrFv(&COLOR_KEY, -1);
  WIDGET->R = VALUE.v[0];
  WIDGET->G = VALUE.v[1];
  WIDGET->B = VALUE.v[2];
  WIDGET->A = VALUE.v[3];
  return WIDGET;
}
}
#else
PORT_C_BEGIN
extern char lbl_8027B058[];
PORT_C_END

Widget800E3540::Widget800E3540(ResIface *SOURCE, Rec800C9A50 *DB)
  : Widget800DFFEC(SOURCE, DB), F44(0) {
  const CfgVal POSITION = port_texdb_value(DB, KEY_POSITION);
  const CfgVal COLOR = port_texdb_value(DB, KEY_COLOR);
  X = POSITION.w[0];
  Y = POSITION.w[1];
  R = COLOR.w[0];
  G = COLOR.w[1];
  B = COLOR.w[2];
  A = COLOR.w[3];
}

PORT_C_ENTRY void *PlacedWidgetConstruct(Widget800E3540 *WIDGET, void *RESOURCE, void *CONFIG) {
  return ::new (WIDGET) Widget800E3540(static_cast<ResIface *>(RESOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}

// the widgets of the battle layouts that make up the left or right HP plate move out to the matching edge of a wide
// picture (graphics.widescreen_hud). they draw at their position plus the shift
void Widget800E3540::v5(void *CONTEXT) {
  const Layout800E8D50 *LAYOUT = static_cast<const Layout800E8D50 *>(RES);
  const s32 SHIFT = PORT_HUD_WIDGET_SHIFT(LAYOUT != NULL ? LAYOUT->PATH.data : NULL, NAME.data, SHOW);
  X += SHIFT;
  Widget800DFFEC::v5(CONTEXT);
  X -= SHIFT;
}

void Widget800E3540::v6(s32 LEFT, s32 TOP, const StrRaw *TEXT, u8 SHADOW, u8 FONT, f32 SIZE) {
  WidgetDrawText(this, LEFT, TOP, TEXT, SHADOW, FONT, SIZE);
}

void Widget800E3540::v7(Rect32 RECT, s32 RED, s32 GREEN, s32 BLUE, s32 ALPHA) {
  WidgetFillRect(this, RECT, RED, GREEN, BLUE, ALPHA);
}

void Widget800E3540::v8(const Point800E3540 *POSITION) {
  v9(POSITION->X, POSITION->Y);
}

void Widget800E3540::v9(s32 LEFT, s32 TOP) {
  X = LEFT;
  Y = TOP;
}

Point800E3540 Widget800E3540::v10() {
  const Point800E3540 POSITION = {X, Y};
  return POSITION;
}

void Widget800E3540::v11(s8 RED, s8 GREEN, s8 BLUE, s8 ALPHA) {
  R = RED;
  G = GREEN;
  B = BLUE;
  A = ALPHA;
}
#endif
