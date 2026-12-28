#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/widget_functions.h"
#pragma cplusplus on
#include "game/proto/widget_functions.h"
#include "game/widget/rect_widget.h"
#define KEY_RECT lbl_8027B000        // "rect"
#define KEY_DEEP (lbl_8027B000 + 5)  // "deep"
#ifdef __MWERKS__
typedef struct { u8 b[0xC]; } Str;
typedef struct { Quad800E30D0 q; s32 e[4]; } Big;
extern "C" {
Str *__ct__3StrFPCcRC5Alloc(Str *STRING, char *TEXT, void *ALLOCATOR);
Big TexDbFind(void *CONFIG, Str *KEY);
void __dt__3StrFv(Str *STRING, s32 FLAGS);
extern char lbl_8027B000[];

Widget800E30D0 *RectWidgetConstruct(Widget800E30D0 *WIDGET, void *SOURCE, void *CONFIG) {
    Big BOUNDS;
    Str RECT_KEY;
    Str DEEP_KEY;
    u8 ALLOCATOR1[4];
    u8 ALLOCATOR2[4];

    PlacedWidgetConstruct(&WIDGET->BASE, SOURCE, CONFIG);
    WIDGET->BASE.BASE.VT = VTABLE_ADDRESS_8028EBE0(lbl_80298008);
    WIDGET->RECT.D = 0;
    WIDGET->RECT.C = 0;
    WIDGET->RECT.B = 0;
    WIDGET->RECT.A = 0;
    __ct__3StrFPCcRC5Alloc(&RECT_KEY, KEY_RECT, ALLOCATOR1);
    BOUNDS = TexDbFind(CONFIG, &RECT_KEY);
    __dt__3StrFv(&RECT_KEY, -1);
    __ct__3StrFPCcRC5Alloc(&DEEP_KEY, KEY_DEEP, ALLOCATOR2);

    WIDGET->DEEP = TexDbFind(CONFIG, &DEEP_KEY).q.A != 0;
    __dt__3StrFv(&DEEP_KEY, -1);
    WIDGET->RECT = BOUNDS.q;
    return WIDGET;
}
}
#else
PORT_C_BEGIN
extern char lbl_8027B000[];
PORT_C_END

Widget800E30D0::Widget800E30D0(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Widget800E3540(SOURCE, CONFIG), RECT(), DEEP(0) {
  const CfgVal BOUNDS = port_texdb_value(CONFIG, KEY_RECT);
  DEEP = port_texdb_value(CONFIG, KEY_DEEP).i != 0;
  RECT = {BOUNDS.w[0], BOUNDS.w[1], BOUNDS.w[2], BOUNDS.w[3]};
}

PORT_C_ENTRY Widget800E30D0 *RectWidgetConstruct(Widget800E30D0 *WIDGET, void *SOURCE, void *CONFIG) {
  return ::new (WIDGET) Widget800E30D0(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
