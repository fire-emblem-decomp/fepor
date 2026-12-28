#include "game/byte_pointer_vtbl.h"
#include "game/widget/button_vtbl.h"
#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#include "game/widget/res_iface.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/proto/button.h"
#include "game/proto/texture_cells.h"
#include "game/proto/tex_db.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027B690(const char **P) {
  P[0] = "button";
  P[1] = "text";
  P[2] = "current";
  P[3] = "string constructor: n > max_size\012";
  P[4] = "basic_string::length error.  Resizing out of range\012";
  P[5] = "Memory allocation failure";
}

/* tu file ButtonDraw */
#pragma push
#pragma cplusplus on
#include "game/proto/button.h"

extern "C" {
void __ct__3StrFPCcRC5Alloc(void *STRING, void *TEXT, void *ALLOCATOR);
void *LayoutFindTexture(void *LAYOUT, void *NAME);
void __dt__3StrFv(void *STRING, s32 FLAGS);
extern const f32 lbl_80378300;

#pragma push
#pragma force_active on
// the draw slot. a pressed button has another cell and its text moves by 2, the one with the focus is tinted
#ifdef __MWERKS__
void ButtonDraw(void *OBJECT, sptr CONTEXT) {
  u8 NAME[0xC];
  u8 ALLOCATOR[4];
  void *LAYOUT;
  void *TEXTURE;
  s32 SHIFT_X;
  s32 SHIFT_Y;
  s32 CELL;
  Widget800E90F4 *BUTTON = (Widget800E90F4 *)OBJECT;

  SHIFT_X = 0;
  SHIFT_Y = 0;
  CELL = 0;
  if (BUTTON->BASE.PRESSED != 0) {
    CELL = 1;
    SHIFT_Y = 2;
    SHIFT_X = 2;
  }
  ((Win800E4ED4Input *)OBJECT)->v6(BUTTON->BASE.BASE.X + BUTTON->BASE.TEXTX + SHIFT_X,
           BUTTON->BASE.BASE.Y + BUTTON->BASE.TEXTY + SHIFT_Y,
           &BUTTON->TEXT, 1, 0xFF, lbl_80378300);
  LAYOUT = BUTTON->BASE.BASE.BASE.RES;
  __ct__3StrFPCcRC5Alloc(NAME, "button", ALLOCATOR);
  TEXTURE = LayoutFindTexture(LAYOUT, NAME);
  __dt__3StrFv(NAME, -1);
  if (BUTTON->BASE.FOCUSED != 0) {
    TextureDrawCellSized(TEXTURE, (void *)CONTEXT, CELL, BUTTON->BASE.BASE.X, BUTTON->BASE.BASE.Y, BUTTON->BASE.BASE.F44,
                BUTTON->BASE.W, BUTTON->BASE.H, 0, 0xFF, 0xFF, 0xFF, 0);
  } else {
    TextureDrawCellSized(TEXTURE, (void *)CONTEXT, CELL, BUTTON->BASE.BASE.X, BUTTON->BASE.BASE.Y, BUTTON->BASE.BASE.F44,
                BUTTON->BASE.W, BUTTON->BASE.H, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  }
}
#else
void ButtonDraw(void *OBJECT, sptr CONTEXT) {
  static_cast<Widget800E90F4 *>(OBJECT)->Widget800E90F4::v3((void *)CONTEXT);
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ButtonUpdate */
#pragma push
struct Self__2;
PORT_C_BEGIN
void ChildWindowUpdate(Win800E4ED4 *WINDOW);
PORT_C_END

#pragma force_active on
// the update slot, follows the parent
PORT_C_ENTRY void ButtonUpdate(struct Self__2 *BUTTON) {
    ChildWindowUpdate((Win800E4ED4 *)BUTTON);
}
#pragma pop

/* tu file ButtonConstruct */
#pragma push
#include "game/val8.h"
#include "game/widget/button_widget.h"
#ifdef __MWERKS__
void *ChildWindowConstruct(void *STORAGE, void *SOURCE, void *CONFIG);
#else
PORT_C_ENTRY Win800E4ED4 *ChildWindowConstruct(Win800E4ED4 *WINDOW, struct ResIface *RESOURCES, void *CONFIG);
#endif
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif

static inline StrRaw *assign(StrRaw *STRING, const char *WORD) {
  return (StrRaw *)StrAssignChars(STRING, (sptr) WORD, strlen(WORD));
}

#pragma force_active on
// the constructor, with "text" in the middle of the button
#ifdef __MWERKS__
Widget800E90F4 *ButtonConstruct(Widget800E90F4 *BUTTON, void *SOURCE, void *CONFIG) {
  StrRaw TEXT_KEY;
  StrRaw CURRENT_KEY;
  u8 ALLOCATOR1[4];
  u8 ALLOCATOR2[4];

  ChildWindowConstruct(BUTTON, SOURCE, CONFIG);
  BUTTON->BASE.BASE.BASE.VT = STATIC_VTABLE(lbl_80298200);
  BUTTON->TEXT.size = 0;
  BUTTON->TEXT.cap = 0;
  BUTTON->TEXT.data = 0;
  BUTTON->TEXT.cap = 0;
  if (BUTTON->BASE.W == 0) BUTTON->BASE.W = 0x40;
  if (BUTTON->BASE.H == 0) BUTTON->BASE.H = 0x20;
  BUTTON->BASE.TEXTX = 6;
  BUTTON->BASE.TEXTY = BUTTON->BASE.H / 2 - 8;
  (*(StrRaw *(*)(StrRaw *, char *, void *))&__ct__3StrFPCcRC5Alloc)(&TEXT_KEY, "text", ALLOCATOR1);
  assign(&BUTTON->TEXT, TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&TEXT_KEY).s);
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&TEXT_KEY, -1);
  (*(StrRaw *(*)(StrRaw *, char *, void *))&__ct__3StrFPCcRC5Alloc)(&CURRENT_KEY, "current", ALLOCATOR2);
  BUTTON->CURRENT = ((Val (*)(void *, StrRaw *))TexDbFind)(CONFIG, &CURRENT_KEY).v[0] != 0;
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&CURRENT_KEY, -1);
  return BUTTON;
}
#else
Widget800E90F4::Widget800E90F4(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Win800E4ED4(SOURCE, CONFIG), TEXT(), CURRENT(0) {
  if (W == 0) W = 0x40;
  if (H == 0) H = 0x20;
  TEXTX = 6;
  TEXTY = H / 2 - 8;
  port_str_init(&TEXT, port_texdb_value(CONFIG, "text").s);
  CURRENT = port_texdb_value(CONFIG, "current").i != 0;
}

Widget800E90F4::~Widget800E90F4() {
  port_str_destroy(&TEXT, -1);
}

void Widget800E90F4::v3(void *CONTEXT) {
  const s32 SHIFT = PRESSED ? 2 : 0;
  v6(X + TEXTX + SHIFT, Y + TEXTY + SHIFT, &TEXT, 1, 0xFF, lbl_80378300);
  if (RES != NULL) {
    TextureDrawCellSized(RES->v2("Texture", "button"), CONTEXT, PRESSED != 0, X, Y, F44,
      W, H, FOCUSED ? 0 : 0xFF, 0xFF, 0xFF, 0xFF, 0);
  }
}

PORT_C_ENTRY Widget800E90F4 *ButtonConstruct(Widget800E90F4 *WIDGET, void *SOURCE, void *CONFIG) {
  return ::new (WIDGET) Widget800E90F4(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
#pragma pop
