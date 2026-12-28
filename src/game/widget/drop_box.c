#include "m2c/m2c_prelude.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/proto/texture_cells.h"
#ifdef __MWERKS__
#include "game/widget/drop_box_record.h"
#else
#include "game/proto/drop_box.h"
#include "game/proto/list_box.h"
#include "game/proto/tex_db.h"
#include "game/game_new.h"
#ifdef PORT_GAME_SDK
PORT_C_ENTRY void abort(void);
#endif
PORT_C_ENTRY void StrVectorClear(VecStr800CA9F0 *VECTOR);
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027DE68(const char **P) {
  P[0] = "";
  P[1] = "parts";
  P[2] = "winbox";
  P[3] = "vector::assign length error\012";
  P[4] = "Memory allocation failure";
  P[5] = "string constructor: n > max_size\012";
  P[6] = "vector::insert length error\012";
  P[7] = "basic_string::assign pos out of range";
  P[8] = "basic_string::length error.  Resizing out of range\012";
  P[9] = "basic_string::replace pos out of range\012";
  P[10] = "basic_string::length error\012";
}

#include "game/strraw.h"
#include "game/proto/str_chars.h"
#ifdef __MWERKS__
typedef struct { u8 PAD; } ConstructTag;
void StrVectorClear(void *VECTOR);
void StrVectorAssign(void *VECTOR, StrRaw *FIRST, StrRaw *LAST, ConstructTag TAG);
void WordVectorInsert(void *VECTOR, u32 *POSITION, u32 COUNT, const u32 *VALUE);
void StrVectorInsert(void *VECTOR, void *POSITION, u32 COUNT, void *VALUE);
#endif

// the functions of a drop box (Widget8011DB70). the host has them as methods, the ones it calls by name stand beside them
#pragma push
#pragma force_active on
#ifdef __MWERKS__
// the name that is picked, "" without one
char *DropBoxGetName(Widget8011DB70 *LIST) {
  if ((u32)LIST->SELECTED < (u32)LIST->NAMES.size) {
    return StrChars(&LIST->NAMES.data[LIST->SELECTED]);
  }
  return "";
}

// takes the names of another list
void DropBoxSetNames(Widget8011DB70 *LIST, StrVec *NAMES) {
  ConstructTag TAG;
  StrVectorClear(&LIST->NAMES);
  LIST->VALS.size = 0;
  if (&LIST->NAMES != NAMES) {
    StrVectorAssign(&LIST->NAMES, NAMES->data, NAMES->data + NAMES->size, TAG);
  }
}

// adds a name with a value
void DropBoxAdd(Widget8011DB70 *LIST, StrRaw *NAME, uptr VALUE) {
  uptr WORD = VALUE;

  StrVectorInsert(&LIST->NAMES, LIST->NAMES.data + LIST->NAMES.size, 1, NAME);
  WordVectorInsert(&LIST->VALS, (u32 *)(LIST->VALS.data + LIST->VALS.size), 1, &WORD);
}

// the pointer has left it: it closes
void DropBoxPointerLeft(Widget8011DB70 *LIST) {
  LIST->OPEN = 0;
  COMBO_WIN(LIST)->H = LIST->CLOSED_H;
}

// the button was let go: it closes with the row under the pointer picked
void DropBoxRelease(Widget8011DB70 *LIST) {
  s32 (*ON_PICK)(void);

  LIST->OPEN = 0;
  COMBO_WIN(LIST)->H = LIST->CLOSED_H;
  ON_PICK = LIST->ON_PICK;
  if (ON_PICK != NULL) {
    ON_PICK();
  }
}

static inline void set_area(Rect8011DB70 *AREA, s32 LEFT, s32 TOP, s32 RIGHT, s32 BOTTOM) {
  AREA->LEFT = LEFT;
  AREA->TOP = TOP;
  AREA->RIGHT = RIGHT;
  AREA->BOTTOM = BOTTOM;
}

static inline u8 is_inside(Rect8011DB70 *AREA, s32 X, s32 Y) {
  u8 INSIDE = 0;
  if (X >= AREA->LEFT && X <= AREA->RIGHT && Y >= AREA->TOP && Y <= AREA->BOTTOM) INSIDE = 1;
  return INSIDE;
}

// the pointer moves over the open list with the button down, and picks the row it is on
void DropBoxDrag(Widget8011DB70 *LIST, s32 X, s32 Y) {
  s32 HEIGHT;
  s32 LEFT;
  LEFT = COMBO_WIN(LIST)->X;
  LEFT = X - LEFT;
  Y -= COMBO_WIN(LIST)->Y;
  HEIGHT = COMBO_WIN(LIST)->H;
  set_area(&LIST->LIST_AREA, 0, LIST->CLOSED_H, COMBO_WIN(LIST)->W, HEIGHT);
  if (is_inside(&LIST->LIST_AREA, LEFT, Y)) {
    LIST->SELECTED = Y / COMBO_ROW_HEIGHT - 1;
    if ((u32)LIST->SELECTED >= (u32)LIST->NAMES.size) LIST->SELECTED = LIST->NAMES.size - 1;
  }
}

// the button went down on it: it opens
void DropBoxPress(Widget8011DB70 *LIST) {
  s32 COUNT;
  s32 ROWS;
  LIST->OPEN = 1;
  COUNT = LIST->NAMES.size;
  ROWS = LIST->ROWS;
  if (COUNT > ROWS) {
    COUNT = ROWS;
  }
  COMBO_WIN(LIST)->H = LIST->CLOSED_H + COUNT * COMBO_ROW_HEIGHT + COMBO_PAD;
}
#else
PORT_C_BEGIN
char *DropBoxGetName(Widget8011DB70 *LIST) {
  static char EMPTY[] = "";
  if (LIST->SELECTED >= 0 && (u32)LIST->SELECTED < LIST->NAMES.SIZE) {
    char *NAME = LIST->NAMES.DATA[LIST->SELECTED].data;
    return NAME != NULL ? NAME : EMPTY;
  }
  return EMPTY;
}

void DropBoxSetNames(Widget8011DB70 *LIST, const VecStr800CA9F0 *NAMES) {
  StrVectorClear(&LIST->NAMES);
  LIST->VALS.SIZE = 0;
  if (NAMES == &LIST->NAMES) {
    return;
  }
  const StrRaw *FIRST = NAMES->DATA;
  const StrRaw *LAST = NAMES->SIZE != 0 ? FIRST + NAMES->SIZE : FIRST;
  StrVectorAssign(&LIST->NAMES, FIRST, LAST, 0);
}

void DropBoxAdd(Widget8011DB70 *LIST, StrRaw *NAME, uptr VALUE) {
  ComboValues8011DB70 *VALUES = &LIST->VALS;
  if (VALUES->SIZE == VALUES->CAP) {
    const u32 LIMIT = 0xFFFFFFFFu / (u32)sizeof(*VALUES->DATA);
    if (VALUES->CAP == LIMIT) {
      abort();
    }
    u32 CAPACITY = VALUES->CAP < LIMIT / 2 ? 2 * VALUES->CAP + 1 : LIMIT;
    uptr *DATA = (uptr *)__nw__FUl(CAPACITY * sizeof(*DATA));
    if (DATA == NULL) {
      abort();
    }
    for (u32 i = 0; i < VALUES->SIZE; ++i) {
      DATA[i] = VALUES->DATA[i];
    }
    __dl__FPv(VALUES->DATA);
    VALUES->DATA = DATA;
    VALUES->CAP = CAPACITY;
  }

  StrRaw *POSITION = LIST->NAMES.DATA;
  if (POSITION != NULL) {
    POSITION += LIST->NAMES.SIZE;
  }
  StrVectorInsert(&LIST->NAMES, POSITION, 1, NAME);
  VALUES->DATA[VALUES->SIZE++] = VALUE;
}

void DropBoxPointerLeft(Widget8011DB70 *LIST) {
  LIST->v16(0, 0);
}

void DropBoxRelease(Widget8011DB70 *LIST) {
  LIST->v14(0, 0);
}

void DropBoxDrag(Widget8011DB70 *LIST, s32 LEFT, s32 TOP) {
  LIST->v13(LEFT, TOP);
}

void DropBoxPress(Widget8011DB70 *LIST) {
  LIST->v12(0, 0);
}
PORT_C_END
#endif
#pragma pop

/* tu file DropBoxDraw */
#pragma push
// matching note: structs used as locals, a copying Rect__7 constructor, argument assignments and stacked optimiser pragmas
// it changes no behaviour, plainer code compiles to different instructions
#pragma cplusplus on
#include "game/str.h"
#pragma force_active off
#pragma use_lmw_stmw on

#ifdef __MWERKS__
struct Rect__7 {
  s32 X, Y, X2, Y2;
  Rect__7(const s32 &A, const s32 &B, const s32 &C) {
    s32 LEFT;
    s32 TOP;
    s32 RIGHT;
    s32 BOTTOM;
    LEFT = A;
    TOP = B;
    RIGHT = LEFT + C;
    BOTTOM = TOP + 16;
    X = LEFT;
    Y = TOP;
    X2 = RIGHT;
    Y2 = BOTTOM;
  }
};

struct FrameSize { s32 WIDTH; };

struct TextPosition { s32 X; s32 Y; TextPosition(s32 A, s32 B) : X(A), Y(B) {} };

struct Textures { void *CLOSED; void *OPEN; };

// the box as the drawing sees it, the members of Widget8011DB70
struct DropBox {
  void *RES;
  u8 PAD4[0x3C];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6(s32 X, s32 Y, const Str &TEXT, u8 SHADOW, u8 FONT, f32 SIZE);
  virtual void v7(const Rect__7 &AREA, s32 RED, s32 GREEN, s32 BLUE, s32 ALPHA);
  s32 DEPTH;
  s32 X;
  s32 Y;
  u8 PAD50[0x10];
  s32 W;
  u8 PAD64[4];
  s32 TEXTX;
  s32 TEXTY;
  u8 PAD70[0x2C];
  u8 FOCUSED;
  u8 PAD9D[0x13];
  s32 NAME_COUNT;
  StrRaw *NAMES;
  u8 PADB8[0xC];
  s32 CLOSED_W;
  s32 CLOSED_H;
  u8 PADCC[0x20];
  s32 SELECTED;
  u8 OPEN;
  u8 PADF1[3];
  s32 FIRST;
  s32 ROWS;
};

static inline void draw_selection(DropBox *BOX, Rect__7 AREA) {
  BOX->v7(AREA, 0, 0xFF, 0xFF, 0x80);
}

extern "C" {
void *LayoutFindTexture(void *, const Str &);
}
#endif
extern "C" {
extern const f32 lbl_803785D8;
}

#pragma opt_common_subs off
#pragma opt_dead_assignments off
#pragma opt_lifetimes off
#pragma opt_propagation off
extern "C" {
#pragma push
#pragma force_active on
#ifdef __MWERKS__
// the box with the picked name and the arrow, and when it is open the list under it
void DropBoxDraw(DropBox *BOX, void *CONTEXT) {
  s32 BASE_Y;
  s32 OFFSET_X;
  s32 BASE_X;
  Textures TEXTURES;
  void *LAYOUT;
  s32 WIDTH;
  s32 LIST_Y;
  s32 HEIGHT;
  s32 ROW_Y;
  s32 OFFSET;
  s32 X;
  s32 COUNT;
  s32 LIMIT;
  s32 LIST_X;
  s32 SHOWN;
  s32 Y;
  void *PARTS;
  FrameSize FRAME;
  s32 i;
  s32 ROW_X;

  BASE_X = BOX->X;
  BASE_Y = BOX->Y;
  OFFSET_X = BOX->TEXTX;
  TextPosition CURSOR(OFFSET_X, BOX->TEXTY);
  X = BASE_X + CURSOR.X;
  LAYOUT = BOX->RES;
  WIDTH = BOX->CLOSED_W;
  Y = BASE_Y + CURSOR.Y;
  HEIGHT = BOX->CLOSED_H;
  if (BOX->NAME_COUNT != 0) {
    BOX->v6(X, Y, Str(StrChars(&BOX->NAMES[BOX->SELECTED])), 1, 0xFF, lbl_803785D8);
  }
  PARTS = LayoutFindTexture(LAYOUT, Str("parts"));
  TextureDrawCellSized(PARTS, CONTEXT, 1, BOX->X + (OFFSET = BOX->W - 0xE), BOX->Y, BOX->DEPTH, 0x10, 0x10, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  if (BOX->FOCUSED != 0 && BOX->OPEN == 0) {
    draw_selection(BOX, Rect__7(BOX->X, BOX->Y, BOX->W - 8));
  }
  TEXTURES.CLOSED = LayoutFindTexture(LAYOUT, Str("winbox"));
  TextureDrawCellSized(TEXTURES.CLOSED, CONTEXT, 0, BOX->X, BOX->Y, BOX->DEPTH, WIDTH, HEIGHT, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  if (BOX->OPEN != 0) {
    COUNT = BOX->NAME_COUNT;
    LIMIT = BOX->ROWS;
    LIST_Y = BOX->Y + BOX->CLOSED_H + 2;
    LIST_X = BOX->X;
    SHOWN = COUNT;
    if (COUNT > LIMIT) {
      SHOWN = LIMIT;
    }
    CURSOR.X = LIST_X + BOX->TEXTX;
    CURSOR.Y = LIST_Y + BOX->TEXTY;
    for (i = 0; i < SHOWN; i++) {
      BOX->v6(CURSOR.X, CURSOR.Y, Str(StrChars(&BOX->NAMES[i + BOX->FIRST])), 1, 0xFF, lbl_803785D8);
      CURSOR.Y += 0x10;
    }
    {
      ROW_X = LIST_X + 4;
      ROW_Y = LIST_Y + BOX->TEXTY + (BOX->SELECTED - BOX->FIRST) * 16;
      draw_selection(BOX, Rect__7(ROW_X, ROW_Y, BOX->W - 8));
    }
    FRAME.WIDTH = BOX->CLOSED_W;
    TEXTURES.OPEN = LayoutFindTexture(LAYOUT, Str("winbox"));
    TextureDrawCellSized(TEXTURES.OPEN, CONTEXT, 0, LIST_X, LIST_Y, BOX->DEPTH, FRAME.WIDTH, (SHOWN << 4) + 2, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  }
}
#else
void DropBoxDraw(Widget8011DB70 *LIST, void *CONTEXT) {
  LIST->Widget8011DB70::v3(CONTEXT);
}
#endif
#pragma pop
}
#pragma pop

#ifndef __MWERKS__
#include "game/widget/res_iface.h"

void Widget8011DB70::v3(void *CONTEXT) {
  if (SELECTED >= 0 && (u32)SELECTED < NAMES.SIZE) {
    v6(X + TEXTX, Y + TEXTY, &NAMES.DATA[SELECTED], 1, 0xFF, lbl_803785D8);
  }
  if (RES == NULL) return;
  Widget800DFFEC *PARTS = RES->v2("Texture", "parts");
  Widget800DFFEC *BACKGROUND = RES->v2("Texture", "winbox");
  TextureDrawCellSized(PARTS, CONTEXT, 1, X + W - 0xE, Y, F44, 16, 16, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  if (FOCUSED && !OPEN) {
    const Rect32 CLOSED_AREA = {X, Y, X + W - 8, Y + 16};
    v7(CLOSED_AREA, 0, 0xFF, 0xFF, 0x80);
  }
  TextureDrawCellSized(BACKGROUND, CONTEXT, 0, X, Y, F44, CLOSED_W, CLOSED_H, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  if (!OPEN) return;
  const s32 TOP = Y + CLOSED_H + 2;
  const s32 TOP_ROW = FIRST >= 0 ? FIRST : 0;
  const s32 REMAINING = (s32)NAMES.SIZE - TOP_ROW;
  const s32 VISIBLE = REMAINING > ROWS ? ROWS : REMAINING;
  for (s32 i = 0; i < VISIBLE; ++i) {
    v6(X + TEXTX, TOP + TEXTY + i * 16, &NAMES.DATA[TOP_ROW + i], 1, 0xFF, lbl_803785D8);
  }
  if (SELECTED >= TOP_ROW && SELECTED < TOP_ROW + VISIBLE) {
    const s32 ROW_Y = TOP + TEXTY + (SELECTED - TOP_ROW) * 16;
    const Rect32 ROW_AREA = {X + 4, ROW_Y, X + W - 4, ROW_Y + 16};
    v7(ROW_AREA, 0, 0xFF, 0xFF, 0x80);
  }
  TextureDrawCellSized(BACKGROUND, CONTEXT, 0, X, TOP, F44, CLOSED_W, VISIBLE * 16 + 2, 0xFF, 0xFF, 0xFF, 0xFF, 0);
}

void Widget8011DB70::v12(s32, s32) {
  OPEN = 1;
  const s32 COUNT = (s32)NAMES.SIZE > ROWS ? ROWS : (s32)NAMES.SIZE;
  H = CLOSED_H + COUNT * COMBO_ROW_HEIGHT + COMBO_PAD;
}

void Widget8011DB70::v13(s32 LEFT, s32 TOP) {
  LEFT -= X;
  TOP -= Y;
  LIST_AREA = {0, CLOSED_H, W, H};
  if (LEFT >= LIST_AREA.LEFT && LEFT <= LIST_AREA.RIGHT && TOP >= LIST_AREA.TOP && TOP <= LIST_AREA.BOTTOM && NAMES.SIZE != 0) {
    SELECTED = TOP / COMBO_ROW_HEIGHT - 1;
    if ((u32)SELECTED >= NAMES.SIZE) SELECTED = (s32)NAMES.SIZE - 1;
  }
}

void Widget8011DB70::v14(s32, s32) {
  v16(0, 0);
  if (ON_PICK != NULL) ON_PICK();
}

void Widget8011DB70::v16(s32, s32) {
  OPEN = 0;
  H = CLOSED_H;
}
#endif
