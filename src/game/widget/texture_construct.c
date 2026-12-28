#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#pragma cplusplus on
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/window_and_item_vtbl.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/battle_scene.h"
#include "game/strraw.h"
#include "game/proto/tex_db.h"
#include "game/proto/widget_functions.h"
#include "game/widget/texture_widget.h"
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#include "game/str_lifecycle.h"
#include "game/port_divw.h"
#endif
void *WidgetCreateFromConfig(void *WIDGET, void *SOURCE, void *CONFIG);

#ifdef __MWERKS__
void __dt__3StrFv(StrRaw *STRING, s32 FLAGS);
StrRaw *__ct__3StrFPCcRC5Alloc(StrRaw *STRING, char *TEXT, void *ALLOCATOR);
#endif
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif
PORT_C_BEGIN
extern char lbl_8027B0A0[];
PORT_C_END
#define KEY_FILE_NAME (lbl_8027B0A0 + 8)    // "fileName"
#define KEY_CELL_SIZE (lbl_8027B0A0 + 0x11) // "cellSize"
#define KEY_SOURCE (lbl_8027B0A0 + 0x1A)    // "srcPos"
#define KEY_ADD (lbl_8027B0A0 + 0x21)       // "add"
#define NO_FOLDER (lbl_8027B0A0 + 0x25)     // ""
#define TPL (lbl_8027B0A0 + 0x26)           // ".tpl"

static inline StrRaw *assign(StrRaw *STRING, const char *WORD) {
  return PORT_CAST(StrRaw *, StrAssignChars(STRING, (sptr) WORD, strlen(WORD)));
}

static inline void clear(StrRaw *STRING) {
  STRING->cap = 0;
  STRING->size = 0;
  STRING->data = 0;
  STRING->cap = 0;
}

#ifdef __MWERKS__
#pragma opt_common_subs off
// the constructor of the texture widget: loads "fileName" and cuts the image into cells
Widget800E4084 *TextureConstruct(Widget800E4084 *TEXTURE, void *LAYOUT, void *CONFIG) {
  StrRaw FILE;
  StrRaw PATH;
  s32 ADDS;

  WidgetCreateFromConfig(TEXTURE, LAYOUT, CONFIG);
  TEXTURE->BASE.VT = VTABLE_ADDRESS_8028E1BC(lbl_80298078);
  clear(&FILE);
  clear(&PATH);
#ifdef __MWERKS__
  TEXTURE->BASE.LAYER = -0x2F;
#else
  LAYER = -0x2F;
#endif
  TEXTURE->TEX = NULL;
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, KEY_FILE_NAME, ALLOCATOR);
    assign(&FILE, TexDbFind(CONFIG, (u32 *)&KEY).s);
    __dt__3StrFv(&KEY, -1);
  }
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, KEY_CELL_SIZE, ALLOCATOR);
    TEXTURE->CELLW = TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY).w[0];
    __dt__3StrFv(&KEY, -1);
  }
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, KEY_CELL_SIZE, ALLOCATOR);
    TEXTURE->CELLH = TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY).w[1];
    __dt__3StrFv(&KEY, -1);
  }
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, KEY_SOURCE, ALLOCATOR);
    TEXTURE->SRCX = TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY).w[0];
    __dt__3StrFv(&KEY, -1);
  }
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, KEY_SOURCE, ALLOCATOR);
    TEXTURE->SRCY = TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY).w[1];
    __dt__3StrFv(&KEY, -1);
  }
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, KEY_ADD, ALLOCATOR);
    ADDS = TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY).w[0];
    __dt__3StrFv(&KEY, -1);
  }
#else
Widget800E4084::Widget800E4084(ResIface *RES, Rec800C9A50 *CONFIG)
  : Widget800DFFEC(RES, CONFIG), TEX(NULL), W(0), H(0), CELLW(0), CELLH(0), COLS(0), CELLS(0), SRCX(0), SRCY(0), F6C(0) {
  Widget800E4084 *TEXTURE = this;
  StrRaw FILE = {0};
  StrRaw PATH = {0};
  s32 ADDS;
  CfgVal CELL;
  CfgVal SOURCE;

#ifdef __MWERKS__
  TEXTURE->BASE.LAYER = -0x2F;
#else
  LAYER = -0x2F;
#endif
  TEXTURE->TEX = NULL;
  assign(&FILE, port_texdb_value(CONFIG, KEY_FILE_NAME).s);
  CELL = port_texdb_value(CONFIG, KEY_CELL_SIZE);
  SOURCE = port_texdb_value(CONFIG, KEY_SOURCE);
  TEXTURE->CELLW = CELL.i;
  TEXTURE->CELLH = CELL.w[1];
  TEXTURE->SRCX = SOURCE.i;
  TEXTURE->SRCY = SOURCE.w[1];
  ADDS = port_texdb_value(CONFIG, KEY_ADD).i;
#endif
  {
    StrRaw FILE_PATH;
    StrRaw FULL_PATH;
    StrConcatToChars(&FILE_PATH, NO_FOLDER, &FILE);
    StrConcatChars(&FULL_PATH, &FILE_PATH, TPL);
    StrAssign((StrBytes *)&PATH, (const StrBytes *)&FULL_PATH, 0, -1);
    __dt__3StrFv(&FULL_PATH, -1);
    __dt__3StrFv(&FILE_PATH, -1);
  }
  {
    StrRaw PATH_COPY;
    StrCopy((StrBytes *)&PATH_COPY, (const StrBytes *)&PATH);
    TextureLoadImage(TEXTURE, &PATH_COPY);
    __dt__3StrFv(&PATH_COPY, -1);
  }
  if (TEXTURE->TEX != NULL) {
    ResFixPair *IMAGE = TexturesGet(TEXTURE->TEX, 0);
    TEXTURE->W = PORT_PTR(ResFixA, IMAGE->a)->width;
    TEXTURE->H = PORT_PTR(ResFixA, IMAGE->a)->height;
  }
  // how it is mixed with what is below it
  if (ADDS != 0) {
    TEXTURE->F6C = 0x21;
  } else {
    TEXTURE->F6C = 0x11;
  }
  if (TEXTURE->CELLW == 0) {
    TEXTURE->CELLW = TEXTURE->W;
  }
  if (TEXTURE->CELLH == 0) {
    TEXTURE->CELLH = TEXTURE->H;
  }
#ifdef __MWERKS__
  TEXTURE->COLS = TEXTURE->W / TEXTURE->CELLW;
  TEXTURE->CELLS = (TEXTURE->W / TEXTURE->CELLW) * (TEXTURE->H / TEXTURE->CELLH);
#else
  COLS = PORT_DIVW(W, CELLW);
  CELLS = COLS * PORT_DIVW(H, CELLH);
#endif
  __dt__3StrFv(&PATH, -1);
  __dt__3StrFv(&FILE, -1);
#ifdef __MWERKS__
  return TEXTURE;
#endif
}

#ifndef __MWERKS__
PORT_C_ENTRY Widget800E4084 *TextureConstruct(Widget800E4084 *WIDGET, void *SOURCE, void *CONFIG) {
  return ::new (WIDGET) Widget800E4084(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}

PORT_C_ENTRY void CacheRelease(void *RESOURCE);

Widget800E4084::~Widget800E4084() {
  if (TEX != NULL) CacheRelease(TEX);
}
#endif
