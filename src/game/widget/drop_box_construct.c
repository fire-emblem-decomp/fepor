#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#pragma cplusplus on
#include "game/widget/tex_db_record.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/window_and_item_vtbl.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/tex_db.h"
#include "game/widget/drop_box_record.h"
#include "game/proto/drop_box.h"

void *ChildWindowConstruct(void *WIDGET, void *SOURCE, void *CONFIG);
StrRaw *__ct__3StrFPCcRC5Alloc(StrRaw *TEXT, const char *CHARACTERS, void *ALLOCATOR);
void __dt__3StrFv(StrRaw *TEXT, s16 FREE);

// the button with the arrow is a square
#define BUTTON_SIZE 16

static inline void make_text(StrRaw *TEXT, const char *CHARACTERS, void *ALLOCATOR) {
  __ct__3StrFPCcRC5Alloc(TEXT, CHARACTERS, ALLOCATOR);
}

static inline void clear_rect(Rect8011DB70 *RECT) {
  RECT->BOTTOM = 0;
  RECT->RIGHT = 0;
  RECT->TOP = 0;
  RECT->LEFT = 0;
}

static inline void set_rect(Rect8011DB70 *RECT, s32 LEFT, s32 TOP, s32 RIGHT, s32 BOTTOM) {
  RECT->LEFT = LEFT;
  RECT->TOP = TOP;
  RECT->RIGHT = RIGHT;
  RECT->BOTTOM = BOTTOM;
}

// the constructor of a drop box. each row of its section in the layout's file is a name, with 0 for its value
#ifdef __MWERKS__
Widget8011DB70 *DropBoxConstruct(Widget8011DB70 *BOX, void *SOURCE, void *CONFIG) {
  StrRaw NAME;
  s32 VALUE;
  u8 ALLOCATOR[4];

  ChildWindowConstruct(BOX, SOURCE, CONFIG);
  BOX->BASE.BASE.BASE.VT = VTABLE_ADDRESS_8028E1BC(DROP_BOX_VTABLE);
  BOX->NAMES.cap = 0;
  BOX->NAMES.size = 0;
  BOX->NAMES.data = NULL;
  BOX->VALS.cap = 0;
  BOX->VALS.size = 0;
  BOX->VALS.data = NULL;
  clear_rect(&BOX->LIST_AREA);
  clear_rect(&BOX->BUTTON_AREA);
  while ((u8)TexDbNextRow(CONFIG)) {
    make_text(&NAME, TexDbGetValue(CONFIG).s, ALLOCATOR);
    VALUE = 0;
    StrVectorInsert((VecStr800CA9F0 *)&BOX->NAMES, BOX->NAMES.data + BOX->NAMES.size, 1, &NAME);
    WordVectorInsert((VecU800CA428 *)&BOX->VALS, (u32 *)(BOX->VALS.data + BOX->VALS.size), 1, (const u32 *)&VALUE);
    __dt__3StrFv(&NAME, -1);
  }
  BOX->BASE.TEXTX = 8;
  BOX->BASE.TEXTY = 1;
  BOX->CLOSED_W = BOX->BASE.W;
  BOX->CLOSED_H = BOX->BASE.H;
  BOX->ON_PICK = 0;
  set_rect(&BOX->LIST_AREA, 0, BOX->CLOSED_H, BOX->BASE.W, BOX->CLOSED_H + BOX->NAMES.size * COMBO_ROW_HEIGHT + COMBO_PAD);
  set_rect(&BOX->BUTTON_AREA, BOX->BASE.W - BUTTON_SIZE, 0, BOX->BASE.W, BUTTON_SIZE);
  BOX->SELECTED = 0;
  BOX->OPEN = 0;
  BOX->FIRST = 0;
  BOX->ROWS = 10;
  return BOX;
}
#else
Widget8011DB70::Widget8011DB70(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Win800E4ED4(SOURCE, CONFIG), NAMES(), VALS(), CLOSED_W(W), CLOSED_H(H), LIST_AREA(), BUTTON_AREA(),
    SELECTED(0), OPEN(0), FIRST(0), ROWS(10), ON_PICK(NULL) {
  while ((u8)TexDbNextRow(CONFIG)) {
    StrRaw NAME;
    port_str_init(&NAME, TexDbGetValue(CONFIG).s);
    DropBoxAdd(this, &NAME, 0);
    port_str_destroy(&NAME, -1);
  }
  TEXTX = 8;
  TEXTY = 1;
  set_rect(&LIST_AREA, 0, CLOSED_H, W, CLOSED_H + NAMES.SIZE * COMBO_ROW_HEIGHT + COMBO_PAD);
  set_rect(&BUTTON_AREA, W - BUTTON_SIZE, 0, W, BUTTON_SIZE);
}

PORT_C_ENTRY Widget8011DB70 *DropBoxConstruct(Widget8011DB70 *WIDGET, void *SOURCE, void *CONFIG) {
  return ::new (WIDGET) Widget8011DB70(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
