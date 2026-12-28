#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#include "game/widget/layout_items.h"
#include "game/widget/tex_db_record.h"
#include "game/widget/res_iface.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/proto/child_window.h"
#include "game/proto/tex_db.h"
#include "game/proto/texture_cells.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027B1D0(const char **P) {
  P[0] = "parts";
  P[1] = "head";
  P[2] = "window";
  P[3] = "Desktop";
  P[4] = "desktop";
  P[5] = "title";
  P[6] = "string constructor: n > max_size\012";
  P[7] = "basic_string::length error.  Resizing out of range\012";
  P[8] = "Memory allocation failure";
}

/* tu file WindowDraw */
#pragma push
/* tu file WindowDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#include "game/alloc.h"
struct Str;
extern "C" {
void *LayoutFindTexture(void *LAYOUT, Str *NAME);

void __ct__3StrFPCcRC5Alloc(Str *STRING, char *TEXT, Alloc *ALLOCATOR);
void __dt__3StrFv(Str *STRING, s32 FLAGS);
extern const f32 lbl_803782C0;
}
#include "game/strinl.h"

#ifdef __MWERKS__
#include "game/widget/layout_items.h"
#endif

#pragma force_active on
// the draw slot: the title, the button at its right, the bar behind them, brighter with the focus, and the window
#ifdef __MWERKS__
extern "C" void WindowDraw(Window800E4638 *WINDOW, sptr CONTEXT) {
  s32 SHADE;
  void *LAYOUT;
  void *TEXTURE;

  SHADE = 0x80;
  LAYOUT = WINDOW->BASE.BASE.BASE.RES;
  if (WINDOW->BASE.FOCUSED) {
    SHADE = 0xFF;
  }
  ((Win800E4ED4Input *)WINDOW)->v6(WINDOW->BASE.BASE.X + WINDOW->BASE.TEXTX, WINDOW->BASE.BASE.Y + WINDOW->BASE.TEXTY, &WINDOW->TITLE, 1, 0xFF, lbl_803782C0);
  {
    Str NAME("parts");
    TEXTURE = LayoutFindTexture(LAYOUT, &NAME);
  }
  TextureDrawCellSized(TEXTURE, (void *)CONTEXT, 3, WINDOW->BASE.BASE.X + WINDOW->BASE.W - 0x14, WINDOW->BASE.BASE.Y, WINDOW->BASE.BASE.F44, 0x10, 0x10, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  {
    Str NAME("head");
    TEXTURE = LayoutFindTexture(LAYOUT, &NAME);
  }
  TextureDrawCellSized(TEXTURE, (void *)CONTEXT, 0, WINDOW->BASE.BASE.X, WINDOW->BASE.BASE.Y, WINDOW->BASE.BASE.F44, WINDOW->BASE.W, 0x10, SHADE, SHADE, SHADE, 0xFF, 0);
  {
    Str NAME("window");
    TEXTURE = LayoutFindTexture(LAYOUT, &NAME);
  }
  TextureDrawCellSized(TEXTURE, (void *)CONTEXT, 0, WINDOW->BASE.BASE.X, WINDOW->BASE.BASE.Y, WINDOW->BASE.BASE.F44, WINDOW->BASE.W, WINDOW->BASE.H, 0xFF, 0xFF, 0xFF, 0xFF, 0);
}
#else
PORT_C_ENTRY void WindowDraw(Window800E4638 *WINDOW, sptr CONTEXT) {
  WINDOW->Window800E4638::v3((void *)CONTEXT);
}
#endif
#pragma pop
#pragma pop

/* tu file TitleWindowConstruct */
#pragma push
/* tu file TitleWindowConstruct */
#pragma push
#pragma opt_common_subs off

#pragma cplusplus on

#pragma pool_strings on
#include "game/strraw.h"
typedef struct { u8 b; } Alloc__1;
typedef struct { char buf[0x20]; } Val;
#include "game/widget/res_iface.h"
extern "C" {
void *ChildWindowConstruct(void *STORAGE, void *SOURCE, void *CONFIG);

#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif

static inline void clear(StrRaw *STRING) {
  STRING->size = 0;
  STRING->cap = 0;
  STRING->data = 0;
  STRING->cap = 0;
}

static inline void set_text(StrRaw *STRING, const char *WORD) {
  StrAssignChars(STRING, (sptr)WORD, strlen(WORD));
}
}

#pragma force_active on
extern "C" {
// the constructor. every window is a child of the desktop
#ifdef __MWERKS__
Window800E4638 *TitleWindowConstruct(Window800E4638 *WINDOW, ResIface *SOURCE, void *CONFIG) {
  StrRaw KEY;
  Alloc__1 ALLOCATOR;

  ChildWindowConstruct(WINDOW, SOURCE, CONFIG);
  WINDOW->BASE.BASE.BASE.VT = STATIC_VTABLE(lbl_80298098);
  clear(&WINDOW->TITLE);
  if (WINDOW->BASE.W == 0) WINDOW->BASE.W = 0x80;
  if (WINDOW->BASE.H == 0) WINDOW->BASE.H = 0x80;
  WINDOW->BASE.PARENT = (Win800E4ED4 *)SOURCE->v2(("Desktop"), ("desktop"));
  ChildWindowAddChild(WINDOW->BASE.PARENT, WINDOW);
  set_text(&WINDOW->BASE.BASE.BASE.LAYERNAME, ("desktop"));
  (*(void (*)(StrRaw *, const char *, Alloc__1 *))&__ct__3StrFPCcRC5Alloc)(&KEY, ("title"), &ALLOCATOR);
  set_text(&WINDOW->TITLE, (*(Val (*)(void *, StrRaw *))&TexDbFind)(CONFIG, &KEY).buf);
  (*(void (*)(StrRaw *, s16))&__dt__3StrFv)(&KEY, -1);
  WINDOW->BASE.PRESS_LEFT = WINDOW->BASE.HOMEX;
  WINDOW->BASE.PRESS_SCROLL_Y = WINDOW->BASE.HOMEY;
  WINDOW->BASE.TEXTX = 0x10;
  WINDOW->BASE.TEXTY = 1;
  return WINDOW;
}
#else
Window800E4638::Window800E4638(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Win800E4ED4(SOURCE, CONFIG), TITLE() {
  if (W == 0) W = 0x80;
  if (H == 0) H = 0x80;
  Win800E4ED4 *DESKTOP = SOURCE != NULL ? static_cast<Win800E4ED4 *>(SOURCE->v2("Desktop", "desktop")) : NULL;
  if (DESKTOP != NULL) DESKTOP->add_child(this);
  StrAssignChars(&LAYERNAME, (sptr)"desktop", 7);
  port_str_init(&TITLE, port_texdb_value(CONFIG, "title").s);
  PRESS_LEFT = HOMEX;
  PRESS_SCROLL_Y = HOMEY;
  TEXTX = 0x10;
  TEXTY = 1;
}

Window800E4638::~Window800E4638() {
  port_str_destroy(&TITLE, -1);
}

void Window800E4638::v3(void *CONTEXT) {
  v6(X + TEXTX, Y + TEXTY, &TITLE, 1, 0xFF, lbl_803782C0);
  if (RES == NULL) return;
  const s32 COLOR = FOCUSED ? 0xFF : 0x80;
  TextureDrawCellSized(RES->v2("Texture", "parts"), CONTEXT, 3, X + W - 0x14, Y, F44, 0x10, 0x10,
    0xFF, 0xFF, 0xFF, 0xFF, 0);
  TextureDrawCellSized(RES->v2("Texture", "head"), CONTEXT, 0, X, Y, F44, W, 0x10, COLOR, COLOR, COLOR, 0xFF, 0);
  TextureDrawCellSized(RES->v2("Texture", "window"), CONTEXT, 0, X, Y, F44, W, H, 0xFF, 0xFF, 0xFF, 0xFF, 0);
}

void *TitleWindowConstruct(void *STORAGE, void *SOURCE, void *CONFIG) {
  return ::new (STORAGE) Window800E4638(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
#pragma force_active off
}
#pragma pop
#pragma pop
