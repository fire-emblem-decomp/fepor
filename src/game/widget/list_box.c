#include "m2c/m2c_prelude.h"
#include "game/widget/list_box_vtbl.h"
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/visitor_and_preview_vtbl.h"
#include "game/game_new.h"
#include "game/proto/tex_db.h"
#include "game/proto/texture_cells.h"
#include "game/system/pad_record.h"
#include "game/widget/list_box_record.h"
#ifndef __MWERKS__
#include "game/widget/str_assign.h"
#include "game/widget/res_iface.h"
#ifdef PORT_GAME_SDK
PORT_C_ENTRY void abort(void);
#endif
PORT_C_ENTRY void StrVectorClear(VecStr800CA9F0 *VECTOR);
#endif
#include "game/proto/layout.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027A9D8(const char **P) {
  P[0] = "";
  P[1] = "parts";
  P[2] = "scrollBarV";
  P[3] = "winbox";
  P[4] = "basic_string::assign pos out of range";
  P[5] = "vector::assign length error\012";
  P[6] = "Memory allocation failure";
  P[7] = "string constructor: n > max_size\012";
  P[8] = "vector::insert length error\012";
  P[9] = "basic_string::length error.  Resizing out of range\012";
  P[10] = "basic_string::replace pos out of range\012";
  P[11] = "basic_string::length error\012";
}

/* tu file ListBoxGetSelectedText */
#pragma push
#include "game/strraw.h"
#include "game/proto/str_chars.h"
#include "game/widget/str_assign.h"

#pragma force_active on
// the text of the selected row, empty without one
PORT_C_ENTRY char *ListBoxGetSelectedText(ListBox800DDC34 *LIST) {
  if ((u32)LIST->SELECTED < LIST->NAMES.SIZE) {
    return StrChars(&LIST->NAMES.DATA[LIST->SELECTED]);
  }
  return (char *)"";
}
#pragma pop

/* tu file ListBoxSetText */
#pragma push
#pragma force_active on
// gives a row another text
PORT_C_ENTRY void ListBoxSetText(void *OBJECT, sptr INDEX, void *NAME) {
  ListBox800DDC34 *LIST = (ListBox800DDC34 *)OBJECT;
  if ((uptr)INDEX < LIST->NAMES.SIZE) {
    port_str_assign(&LIST->NAMES.DATA[INDEX], (const StrRaw *)NAME);
  }
}
#pragma pop

/* tu file ListBoxGetCount */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ListBoxGetCount(void *LIST) {
  return ((ListBox800DDC34 *)LIST)->NAMES.SIZE;
}
#pragma pop

/* tu file ListBoxClear */
#pragma push
#ifdef __MWERKS__
void StrVectorClear(void *VECTOR);
#endif

#pragma force_active on
// removes all rows
PORT_C_ENTRY void ListBoxClear(char *OBJECT) {
  ListBox800DDC34 *LIST = (ListBox800DDC34 *)OBJECT;
  StrVectorClear(&LIST->NAMES);
  LIST->VALUES.COUNT = 0;
  LIST->SELECTED = -1;
}
#pragma pop

/* tu file ListBoxRemove */
#pragma push
#pragma force_active on
// removes a row
#ifdef __MWERKS__
void ListBoxRemove(ListBox800DDC34 *LIST, sptr INDEX) {
  extern s32 *WordVectorErase(void *VECTOR, s32 *AT);
  extern void StrVectorErase();
  if (INDEX >= 0 && INDEX < (s32)LIST->NAMES.SIZE) {
    (*(void (*)(void *, void *))&StrVectorErase)(&LIST->NAMES, LIST->NAMES.DATA + INDEX);
    WordVectorErase(&LIST->VALUES, (s32 *)(LIST->VALUES.DATA + INDEX));
    if (LIST->SELECTED >= (s32)LIST->NAMES.SIZE) {
      LIST->SELECTED = LIST->NAMES.SIZE - 1;
    }
  }
}
#else
PORT_C_ENTRY void ListBoxRemove(ListBox800DDC34 *LIST, sptr INDEX) {
  if (INDEX < 0 || (uptr)INDEX >= LIST->NAMES.SIZE) {
    return;
  }
  StrRaw *NAMES = LIST->NAMES.DATA;
  uptr *VALUES = LIST->VALUES.DATA;
  port_str_destroy(&NAMES[INDEX], -1);
  --LIST->NAMES.SIZE;
  --LIST->VALUES.COUNT;
  for (u32 i = (u32)INDEX; i < LIST->NAMES.SIZE; i++) {
    NAMES[i] = NAMES[i + 1];
    VALUES[i] = VALUES[i + 1];
  }
  if (LIST->NAMES.SIZE == 0 || (LIST->SELECTED >= 0 && (u32)LIST->SELECTED >= LIST->NAMES.SIZE)) {
    LIST->SELECTED = (s32)LIST->NAMES.SIZE - 1;
  }
}
#endif
#pragma pop

/* tu file ListBoxAdd */
#pragma push
#pragma force_active on
// adds a row, VALUE is the caller's own
#ifdef __MWERKS__
PORT_C_ENTRY void ListBoxAdd(char *OBJECT, void *NAME, uptr VALUE) {
    ListBox800DDC34 *LIST = (ListBox800DDC34 *)OBJECT;
    sptr ITEM;

    ITEM = VALUE;
    StrVectorInsert(&LIST->NAMES, &LIST->NAMES.DATA[LIST->NAMES.SIZE], 1, (StrRaw *)NAME);
    WordVectorInsert((VecU800CA428 *)&LIST->VALUES, &LIST->VALUES.DATA[LIST->VALUES.COUNT], 1, (const u32 *)&ITEM);
    if (LIST->SELECTED < 0) {
        LIST->SELECTED = 0;
    }
}
#else
PORT_C_ENTRY void ListBoxAdd(char *OBJECT, void *NAME, uptr VALUE) {
  ListBox800DDC34 *LIST = (ListBox800DDC34 *)OBJECT;
  ListBoxValues800DDC34 *VALUES = &LIST->VALUES;
  if (VALUES->COUNT == VALUES->CAPACITY) {
    const u32 LIMIT = 0xFFFFFFFFu / (u32)sizeof(uptr);
    if (VALUES->CAPACITY == LIMIT) {
      abort();
    }
    u32 CAPACITY = VALUES->CAPACITY < LIMIT / 2 ? 2 * VALUES->CAPACITY + 1 : LIMIT;
    uptr *DATA = (uptr *)__nw__FUl(CAPACITY * sizeof(*DATA));
    if (DATA == NULL) {
      abort();
    }
    for (u32 i = 0; i < VALUES->COUNT; i++) {
      DATA[i] = VALUES->DATA[i];
    }
    __dl__FPv(VALUES->DATA);
    VALUES->DATA = DATA;
    VALUES->CAPACITY = CAPACITY;
  }
  StrRaw *POSITION = LIST->NAMES.DATA;
  if (POSITION != NULL) {
    POSITION += LIST->NAMES.SIZE;
  }
  StrVectorInsert(&LIST->NAMES, POSITION, 1, (StrRaw *)NAME);
  VALUES->DATA[VALUES->COUNT++] = VALUE;
  if (LIST->SELECTED < 0) {
    LIST->SELECTED = 0;
  }
}
#endif
#pragma pop

/* tu file ListBoxRelease */
#pragma push
#pragma force_active on
// the button is up again
PORT_C_ENTRY void ListBoxRelease(void *OBJECT) {
  ListBox800DDC34 *LIST = (ListBox800DDC34 *)OBJECT;
  LIST->PRESS_UP = 0;
  LIST->PRESS_DOWN = 0;
  LIST->OVER = 0;
}
#pragma pop

/* tu file ListBoxDrag */
#pragma push
#include "game/port_divw.h"

static inline u8 inRect(Rect32 *RECT, s32 X, s32 Y) {
    u8 INSIDE = 0;
    if (X >= RECT->x0 && X <= RECT->x1 && Y >= RECT->y0 && Y <= RECT->y1) {
        INSIDE = 1;
    }
    return INSIDE;
}

#pragma force_active on
// the button is held: the arrows go on scrolling and the thumb can be dragged
PORT_C_ENTRY void ListBoxDrag(ListBox800DDC34 *LIST, s32 POINTER_X, s32 POINTER_Y) {
    s32 X;
    s32 Y;
    s32 LOWEST;

    X = POINTER_X - LIST->X;
    Y = POINTER_Y - LIST->Y;
    if (LIST->PRESS_UP && inRect(&LIST->UP, X, Y)) {
        LIST->TOP--;
        if (LIST->TOP < 0) {
            LIST->TOP = 0;
        }
        LIST->THUMB_Y = PORT_DIVW((LIST->H - 0x20) * LIST->TOP, (s32)LIST->NAMES.SIZE);
    } else if (LIST->PRESS_DOWN && inRect(&LIST->DOWN, X, Y)) {
        LIST->TOP++;
        if (LIST->TOP > (s32)LIST->NAMES.SIZE - LIST->VISIBLE) {
            LIST->TOP = (s32)LIST->NAMES.SIZE - LIST->VISIBLE;
        }
        LIST->THUMB_Y = PORT_DIVW((LIST->H - 0x20) * LIST->TOP, (s32)LIST->NAMES.SIZE);
    } else if (inRect(&LIST->THUMB, X, Y)) {
        // the rows follow the thumb
        LIST->THUMB_Y = LIST->PRESS_SCROLL_Y + (POINTER_Y - LIST->PRESS_Y);
        LOWEST = (LIST->H - (LIST->THUMB.y1 - LIST->THUMB.y0)) - 0x20;
        if (LIST->THUMB_Y < 0) {
            LIST->THUMB_Y = 0;
        }
        if (LIST->THUMB_Y > LOWEST) {
            LIST->THUMB_Y = LOWEST;
        }
        LIST->TOP = PORT_DIVW(LIST->THUMB_Y * (s32)LIST->NAMES.SIZE, LIST->H - 0x20);
    }
    // the selected row stays in sight
    if (LIST->SELECTED - LIST->TOP >= LIST->VISIBLE) {
        LIST->SELECTED--;
    }
    if (LIST->SELECTED - LIST->TOP < 0) {
        LIST->SELECTED++;
    }
}
#pragma pop

/* tu file ListBoxPress */
#pragma push
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma force_active on
// the button goes down: on a row it selects it, on an arrow it scrolls by one
PORT_C_ENTRY void ListBoxPress(ListBox800DDC34 *LIST, s32 POINTER_X, s32 POINTER_Y) {
    u8 INSIDE;
    s32 ORIGIN;
    s32 X;
    s32 Y;

    INSIDE = 0;
    LIST->PRESS_SCROLL_Y = LIST->THUMB_Y;
    ORIGIN = LIST->X;
    X = POINTER_X - ORIGIN;
    ORIGIN = LIST->Y;
    Y = POINTER_Y - ORIGIN;
    if (X >= LIST->LIST.x0 && X <= LIST->LIST.x1 && Y >= LIST->LIST.y0 && Y <= LIST->LIST.y1) {
        INSIDE = 1;
    }
    if (INSIDE) {
        LIST->SELECTED = LIST->TOP + Y / 16;
        if ((u32)LIST->SELECTED >= LIST->NAMES.SIZE) {
            LIST->SELECTED = LIST->NAMES.SIZE - 1;
        }
        if (LIST->ON_SELECT != NULL) {
            LIST->ON_SELECT(LIST, X, Y);
        }
    } else if (inRect(&LIST->UP, X, Y)) {
        LIST->TOP--;
        if (LIST->TOP < 0) {
            LIST->TOP = 0;
        }
        if ((s32)(LIST->SELECTED - LIST->TOP) >= LIST->VISIBLE) {
            LIST->SELECTED--;
        }
        LIST->THUMB_Y = PORT_DIVW((LIST->H - 0x20) * LIST->TOP, (s32)LIST->NAMES.SIZE);
        LIST->PRESS_UP = 1;
    } else if (inRect(&LIST->DOWN, X, Y)) {
        LIST->TOP++;
        if (LIST->TOP > (s32)(LIST->NAMES.SIZE - LIST->VISIBLE)) {
            LIST->TOP = LIST->NAMES.SIZE - LIST->VISIBLE;
        }
        if ((s32)(LIST->SELECTED - LIST->TOP) < 0) {
            LIST->SELECTED++;
        }
        LIST->PRESS_DOWN = 1;
        LIST->THUMB_Y = PORT_DIVW((LIST->H - 0x20) * LIST->TOP, (s32)LIST->NAMES.SIZE);
    }
    LIST->OVER = 1;
}
#pragma pop

/* tu file ListBoxDraw */
#pragma push
// matching note: an absoluteCoordinate + wrapper, assignments inside call arguments and global_optimizer off
// it changes no behaviour, plainer code compiles to different instructions
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma force_active off

#include "game/str.h"
struct Rect__9 {
  s32 X0, Y0, X1, Y1;
  Rect__9(s32 X, s32 Y, s32 W, s32 H) : X0(X), Y0(Y), X1(X + W), Y1(Y + H) {}
};

// the list box with its slots for text and rectangles
struct Win {
  void *LAYOUT;
  u8 pad4[0x40 - 4];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void text(s32 X, s32 Y, const Str &TEXT, u8 SHADOW, u8 FONT, f32 SIZE);
  virtual void fill(Rect__9 RECT, s32 R, s32 G, s32 B, s32 A);
  s32 DEPTH;
  s32 X;
  s32 Y;
  u8 pad50[0x60 - 0x50];
  s32 W;
  s32 H;
  s32 TEXTX;
  s32 TEXTY;
  u8 pad70[0x9C - 0x70];
  u8 FOCUSED;
  u8 pad9D[0xB0 - 0x9D];
  s32 COUNT;
  StrRaw *NAMES;
  u8 padB8[0xC4 - 0xB8];
  Rect32 LIST;
  u8 padD4[0xF4 - 0xD4];
  Rect32 THUMB;
  u8 pad104[0x108 - 0x104];
  s32 TOP;
  s32 VISIBLE;
  s32 SELECTED;
};

extern "C" {
void *LayoutFindTexture(void *LAYOUT, const Str &NAME);
extern const f32 lbl_80378228;

static inline u8 in_list(Win *W, s32 X, s32 Y, s32 LEFT) {
  u8 INSIDE = 0;
  if (X >= LEFT && X <= W->LIST.x1 && Y >= W->LIST.y0 && Y <= W->LIST.y1) {
    INSIDE = 1;
  }
  return INSIDE;
}

static inline void *texture(void *LAYOUT, char *NAME) {
  Str TEXT(NAME);
  return LayoutFindTexture(LAYOUT, TEXT);
}

static inline s32 absoluteCoordinate(s32 ORIGIN, s32 OFFSET) { OFFSET = ORIGIN + OFFSET; return OFFSET; }

static inline void draw_thumb(Win *W, sptr CONTEXT, void *LAYOUT, void **PARTS) {
  s32 X, Y, HEIGHT, WIDTH;
  X = W->X + W->THUMB.x0;
  WIDTH = W->THUMB.x1 - W->THUMB.x0;
  Y = W->Y + W->THUMB.y0;
  HEIGHT = W->THUMB.y1 - W->THUMB.y0;
  *PARTS = LayoutFindTexture(LAYOUT, Str("parts"));
  if (W->FOCUSED) {
    TextureDrawCellSized(*PARTS, (void *)CONTEXT, 2, X, Y, W->DEPTH, WIDTH, HEIGHT, 0, 0xFF, 0xFF, 0xFF, 0);
  } else {
    TextureDrawCellSized(*PARTS, (void *)CONTEXT, 2, X, Y, W->DEPTH, WIDTH, HEIGHT, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  }
}
}

#pragma global_optimizer off
extern "C" {
#pragma push
#pragma force_active on
// the draw slot
#ifdef __MWERKS__
void ListBoxDraw(Win *W, sptr CONTEXT) {
  s32 BOTTOM_Y;
  s32 X;
  s32 Y;
  void *SCROLL_BAR;
  s32 BASE_Y;
  void *LAYOUT;
  s32 BASE_X;
  s32 OFFSET;
  s32 ROWS_W;
  s32 CLIP_X;
  s32 LEFT;
  void *PARTS;
  s32 i;
  s32 DEPTH;
  s32 ARROW_Y;
  s32 ARROW_X;
  s32 ROWS_H;
  s32 CLIP_Y;
  s32 ROW_X;
  s32 ROW_Y;

  i = W->TOP;

  X = W->X + W->TEXTX;
  LAYOUT = W->LAYOUT;
  Y = W->Y + W->TEXTY;
  // the rows in sight
  for (; i < W->TOP + W->VISIBLE; i++) {
    if (i < W->COUNT) {
      {
        StrRaw *NAME=&W->NAMES[i];
        Str TEXT(StrChars(NAME));
        W->text(X, Y, TEXT, 1, 0xFF, lbl_80378228);
      }
      Y += 0x10;
    }
  }
  // a light bar over the selected one
  if (W->SELECTED >= 0) {
    BASE_X = W->X;
    ROW_X = BASE_X + 4;
    ROW_Y = W->TEXTY + (W->SELECTED - W->TOP) * 16;
    BASE_Y = W->Y;
    ROW_Y = BASE_Y + ROW_Y;
    CLIP_X = ROW_X - BASE_X;
    CLIP_Y = ROW_Y - BASE_Y;
    LEFT = W->LIST.x0;
    if (in_list(W, CLIP_X, CLIP_Y, LEFT)) {
      BOTTOM_Y = CLIP_Y + 0x10;
      if (in_list(W, CLIP_X, BOTTOM_Y, LEFT)) {
      W->fill(Rect__9(ROW_X, ROW_Y, W->W - 0x1A, 0x10), 0, 0xFF, 0xFF, 0x80);
    }
  }
    }
  // the thumb, the two arrows, the bar behind them and the frame
  draw_thumb(W, CONTEXT, LAYOUT, &PARTS);
  TextureDrawCellSized(PARTS, (void *)CONTEXT, 0, absoluteCoordinate(W->X, W->W - 0xE), W->Y, W->DEPTH, 0x10, 0x10, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  TextureDrawCellSized(PARTS, (void *)CONTEXT, 1, absoluteCoordinate((ARROW_X = W->X), W->W - 0xE), absoluteCoordinate((ARROW_Y = W->Y), W->H - 0x10), (DEPTH = W->DEPTH), 0x10, 0x10, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  SCROLL_BAR = texture(LAYOUT, "scrollBarV");
  TextureDrawCellSized(SCROLL_BAR, (void *)CONTEXT, 0, absoluteCoordinate(W->X, W->W - 0x10), W->Y, W->DEPTH, 0x10, W->H, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  ROWS_W = W->W - 0x10;
  ROWS_H = W->H;
  TextureDrawCellSized(texture(LAYOUT, "winbox"), (void *)CONTEXT, 0, W->X, W->Y, W->DEPTH, ROWS_W, ROWS_H, 0xFF, 0xFF, 0xFF, 0xFF, 0);
}
#else
void ListBoxDraw(ListBox800DDC34 *LIST, sptr CONTEXT) {
  Win800E4ED4 *WINDOW = LIST;
  Widget800E3540 *WIDGET = WINDOW;
  struct ResIface *RES = WIDGET->RES;
  void *DEST = (void *)CONTEXT;
  s32 Y = WIDGET->Y + WINDOW->TEXTY;
  const s32 X = WIDGET->X + WINDOW->TEXTX;
  // the rows in sight
  for (s32 i = LIST->TOP; i >= 0 && i < LIST->TOP + LIST->VISIBLE && (u32)i < LIST->NAMES.SIZE; ++i) {
    WidgetDrawText(WIDGET, X, Y, &LIST->NAMES.DATA[i], 1, 0xFF, lbl_80378228);
    Y += 16;
  }
  // a light bar over the selected one
  if (LIST->SELECTED >= 0) {
    const s32 ROW = WINDOW->TEXTY + (LIST->SELECTED - LIST->TOP) * 16;
    if (LIST->LIST.x0 <= 4 && LIST->LIST.x1 >= 4 && ROW >= LIST->LIST.y0 &&
        ROW + 16 <= LIST->LIST.y1) {
      const Rect32 HIGHLIGHT = {WIDGET->X + 4, WIDGET->Y + ROW, WIDGET->X + WINDOW->W - 0x16, WIDGET->Y + ROW + 16};
      WidgetFillRect(WIDGET, HIGHLIGHT, 0, 0xFF, 0xFF, 0x80);
    }
  }
  // the thumb, the two arrows, the bar behind them and the frame
  void *PARTS = RES->v2("Texture", "parts");
  const Rect32 *THUMB = &LIST->THUMB;
  const s32 RED = WINDOW->FOCUSED ? 0 : 0xFF;
  TextureDrawCellSized(PARTS, DEST, 2, WIDGET->X + THUMB->x0, WIDGET->Y + THUMB->y0,
              WIDGET->F44, THUMB->x1 - THUMB->x0, THUMB->y1 - THUMB->y0, RED, 0xFF, 0xFF, 0xFF, 0);
  const s32 ARROW_X = WIDGET->X + WINDOW->W - 0xE;
  TextureDrawCellSized(PARTS, DEST, 0, ARROW_X, WIDGET->Y, WIDGET->F44, 16, 16, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  TextureDrawCellSized(PARTS, DEST, 1, ARROW_X, WIDGET->Y + WINDOW->H - 16, WIDGET->F44, 16, 16, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  TextureDrawCellSized(RES->v2("Texture", "scrollBarV"), DEST, 0, WIDGET->X + WINDOW->W - 16,
              WIDGET->Y, WIDGET->F44, 16, WINDOW->H, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  TextureDrawCellSized(RES->v2("Texture", "winbox"), DEST, 0, WIDGET->X, WIDGET->Y,
              WIDGET->F44, WINDOW->W - 16, WINDOW->H, 0xFF, 0xFF, 0xFF, 0xFF, 0);
}
#endif
#pragma pop
}
#pragma pop

/* tu file ListBoxPadInput */
#pragma push
#pragma force_active on
// the pad moves the selection by one row, or by ten with left and right
PORT_C_ENTRY void ListBoxPadInput(ListBox800DDC34 *LIST, s32 X, s32 Y, u32 KEYS) {
  if (KEYS & PAD_KEY_UP) {
    LIST->SELECTED = LIST->SELECTED - 1;
    if (LIST->SELECTED < 0) {
      LIST->SELECTED = 0;
    }
    if (LIST->SELECTED < LIST->TOP) {
      LIST->TOP = LIST->TOP - 1;
      if (LIST->TOP < 0) {
        LIST->TOP = 0;
      }
    }
    LIST->THUMB_Y = PORT_DIVW((LIST->H - 0x20) * LIST->TOP, (s32) LIST->NAMES.SIZE);
    if (LIST->ON_SELECT != NULL) {
      LIST->ON_SELECT(LIST, 0, 0);
    }
  } else if (KEYS & PAD_KEY_DOWN) {
    if (LIST->NAMES.SIZE != 0) {
      LIST->SELECTED = LIST->SELECTED + 1;
      if (LIST->SELECTED >= LIST->NAMES.SIZE) {
        LIST->SELECTED = LIST->NAMES.SIZE - 1;
      }
      if (LIST->SELECTED >= LIST->TOP + LIST->VISIBLE) {
        LIST->TOP++;
      }
      LIST->THUMB_Y = PORT_DIVW((LIST->H - 0x20) * LIST->TOP, (s32) LIST->NAMES.SIZE);
    }
    if (LIST->ON_SELECT != NULL) {
      LIST->ON_SELECT(LIST, 0, 0);
    }
  } else if (KEYS & PAD_KEY_LEFT) {
    LIST->SELECTED = LIST->SELECTED - 0xA;
    if (LIST->SELECTED < 0) {
      LIST->SELECTED = 0;
    }
    if (LIST->SELECTED < LIST->TOP) {
      LIST->TOP = LIST->TOP - 0xA;
      if (LIST->TOP < 0) {
        LIST->TOP = 0;
      }
    }
    LIST->THUMB_Y = PORT_DIVW((LIST->H - 0x20) * LIST->TOP, (s32) LIST->NAMES.SIZE);
    if (LIST->ON_SELECT != NULL) {
      LIST->ON_SELECT(LIST, 0, 0);
    }
  } else if (KEYS & PAD_KEY_RIGHT) {
    if (LIST->NAMES.SIZE != 0) {
      LIST->SELECTED = LIST->SELECTED + 0xA;
      if (LIST->SELECTED >= LIST->NAMES.SIZE) {
        LIST->SELECTED = LIST->NAMES.SIZE - 1;
      }
      if (LIST->SELECTED >= LIST->TOP + LIST->VISIBLE) {
        LIST->TOP += 0xA;
      }
      LIST->THUMB_Y = PORT_DIVW((LIST->H - 0x20) * LIST->TOP, (s32) LIST->NAMES.SIZE);
    }
    if (LIST->ON_SELECT != NULL) {
      LIST->ON_SELECT(LIST, 0, 0);
    }
  }
}
#pragma pop

/* tu file ListBoxUpdate */
#pragma push
PORT_C_ENTRY void ChildWindowUpdate(Win800E4ED4 *WINDOW);

static inline void move_up(ListBox800DDC34 *LIST, s32 ROWS) {
  LIST->SELECTED -= ROWS;
  if (LIST->SELECTED < 0) {
    LIST->SELECTED = 0;
  }
  if (LIST->SELECTED < LIST->TOP) {
    LIST->TOP -= ROWS;
    if (LIST->TOP < 0) {
      LIST->TOP = 0;
    }
  }
  LIST->THUMB_Y = PORT_DIVW((LIST->H - 0x20) * LIST->TOP, (s32)LIST->NAMES.SIZE);
  if (LIST->ON_SELECT) {
    LIST->ON_SELECT(LIST, 0, 0);
  }
}

static inline void move_down(ListBox800DDC34 *LIST, s32 ROWS) {
  if (LIST->NAMES.SIZE) {
    LIST->SELECTED += ROWS;
    if ((u32)LIST->SELECTED >= LIST->NAMES.SIZE) {
      LIST->SELECTED = LIST->NAMES.SIZE - 1;
    }
    if (LIST->SELECTED >= LIST->TOP + LIST->VISIBLE) {
      LIST->TOP += ROWS;
    }
    LIST->THUMB_Y = PORT_DIVW((LIST->H - 0x20) * LIST->TOP, (s32)LIST->NAMES.SIZE);
  }
  if (LIST->ON_SELECT) {
    LIST->ON_SELECT(LIST, 0, 0);
  }
}

#pragma force_active on
// the update slot. the pad works while the pointer is over the box
PORT_C_ENTRY void ListBoxUpdate(ListBox800DDC34 *LIST) {
  void *OWNER;
  s32 VISIBLE;
  s32 COUNT;
  s32 LENGTH;

  ChildWindowUpdate(WIN800E4ED4_BASE_OF(LIST));
  OWNER = LIST->RES;
  if (LIST->OVER) {
    s32 KEYS = PLAYER_PAD->trig;
    if (KEYS & PAD_KEY_UP) {
      move_up(LIST, 1);
      LayoutUsePad(OWNER);
    } else if (KEYS & PAD_KEY_DOWN) {
      move_down(LIST, 1);
      LayoutUsePad(OWNER);
    } else if (KEYS & PAD_KEY_LEFT) {
      move_up(LIST, 10);
      LayoutUsePad(OWNER);
    } else if (KEYS & PAD_KEY_RIGHT) {
      move_down(LIST, 10);
      LayoutUsePad(OWNER);
    }
  }
  // the thumb is as long as the part of the rows that is in sight
  LIST->VISIBLE = LIST->H / 16;
  if (LIST->VISIBLE > (s32)LIST->NAMES.SIZE) {
    LIST->VISIBLE = LIST->NAMES.SIZE;
  }
  LIST->THUMB.x0 = LIST->W - 0xE;
  LIST->THUMB.y0 = LIST->THUMB_Y + 0x10;
  VISIBLE = LIST->VISIBLE;
  COUNT = LIST->NAMES.SIZE;
  LENGTH = LIST->H - 0x20;
  if (VISIBLE < COUNT) {
    LENGTH = LENGTH * VISIBLE / COUNT;
  }
  LIST->THUMB.x1 = LIST->THUMB.x0 + 0x10;
  LIST->THUMB.y1 = LIST->THUMB.y0 + LENGTH;
}
#pragma pop

/* tu file ListBoxConstruct */
#pragma push
#ifdef __MWERKS__
void *ChildWindowConstruct(void *STORAGE, void *SOURCE, void *CONFIG);
#else
PORT_C_ENTRY Win800E4ED4 *ChildWindowConstruct(Win800E4ED4 *WINDOW, struct ResIface *RESOURCES, void *CONFIG);
#endif

StrRaw *__ct__3StrFPCcRC5Alloc(StrRaw *STRING, const char *TEXT, void *ALLOCATOR);
void __dt__3StrFv(StrRaw *STRING, s16 FLAGS);

static inline void make(StrRaw *STRING, const char *TEXT, void *ALLOCATOR) {
  __ct__3StrFPCcRC5Alloc(STRING, TEXT, ALLOCATOR);
}

static inline void clear_rect(Rect32 *RECT) {
  RECT->y1 = 0;
  RECT->x1 = 0;
  RECT->y0 = 0;
  RECT->x0 = 0;
}

static inline void set_rect(Rect32 *RECT, s32 LEFT, s32 TOP, s32 RIGHT, s32 BOTTOM) {
  RECT->x0 = LEFT;
  RECT->y0 = TOP;
  RECT->x1 = RIGHT;
  RECT->y1 = BOTTOM;
}

#pragma force_active on
// the constructor. every text value of the entry becomes a row
#ifdef __MWERKS__
ListBox800DDC34 *ListBoxConstruct(ListBox800DDC34 *LIST, void *SOURCE, void *CONFIG) {
  StrRaw LABEL;
  u8 ALLOCATOR[4];

  ChildWindowConstruct(LIST, SOURCE, CONFIG);
  LIST->VT = VTABLE_ADDRESS_8028EBE0(LIST_BOX_VTABLE);
  LIST->NAMES.CAP = 0;
  LIST->NAMES.SIZE = 0;
  LIST->NAMES.DATA = NULL;
  LIST->VALUES.CAPACITY = 0;
  LIST->VALUES.COUNT = 0;
  LIST->VALUES.DATA = NULL;
  clear_rect(&LIST->LIST);
  clear_rect(&LIST->UP);
  clear_rect(&LIST->DOWN);
  clear_rect(&LIST->THUMB);
  LIST->SELECTED = -1;
  while ((u8)TexDbNextRow(CONFIG)) {
    make(&LABEL, TexDbGetValue((Rec800C9A50 *)CONFIG).s, ALLOCATOR);
    (*(void (*)(ListBox800DDC34 *, StrRaw *, sptr))&ListBoxAdd)(LIST, &LABEL, 0);
    __dt__3StrFv(&LABEL, -1);
  }
  LIST->ON_SELECT = 0;
  set_rect(&LIST->LIST, 0, 0, LIST->W - 0x10, LIST->H);
  set_rect(&LIST->UP, LIST->W - 0x10, 0, LIST->W, 0x10);
  set_rect(&LIST->DOWN, LIST->W - 0x10, LIST->H - 0x10, LIST->W, LIST->H);
  LIST->TOP = 0;
  LIST->VISIBLE = LIST->H / 16;
  set_rect(&LIST->THUMB, 0, 0, 0x10, 0x10);
  LIST->THUMB_Y = 0x10;
  LIST->PRESS_UP = 0;
  LIST->PRESS_DOWN = 0;
  LIST->THUMB_Y = (LIST->H - 0x20) * LIST->TOP / (s32)LIST->NAMES.SIZE;
  return LIST;
}
#else
ListBox800DDC34::ListBox800DDC34(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Win800E4ED4(SOURCE, CONFIG), NAMES(), VALUES(), LIST(), UP(), DOWN(), THUMB(),
    THUMB_Y(0), TOP(0), VISIBLE(H / 16), SELECTED(-1), PRESS_UP(0), PRESS_DOWN(0), ON_SELECT(NULL) {
  while ((u8)TexDbNextRow(CONFIG)) {
    StrRaw LABEL;
    port_str_init(&LABEL, TexDbGetValue(CONFIG).s);
    ListBoxAdd(static_cast<char *>(static_cast<void *>(this)), &LABEL, 0);
    port_str_destroy(&LABEL, -1);
  }
  LIST = {0, 0, W - 0x10, H};
  UP = {W - 0x10, 0, W, 0x10};
  DOWN = {W - 0x10, H - 0x10, W, H};
  THUMB = {0, 0, 0x10, 0x10};
}

PORT_C_ENTRY ListBox800DDC34 *ListBoxConstruct(ListBox800DDC34 *LIST, ResIface *SOURCE, void *CONFIG) {
  return ::new (LIST) ListBox800DDC34(SOURCE, static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
#pragma pop

/* tu file StrVectorAssign */
#pragma push
#pragma use_lmw_stmw on
#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);
void *__nw__FUl(u32 SIZE);
#endif
#ifdef PORT_GAME_SDK
void abort(void);
s32 fprintf(void *, const char *, ...);
void *memcpy(void *, const void *, u32);
#include <ansi_files.h>
#endif

static inline char *messageAddress(u32 OFFSET) {
  char *MESSAGE = "";
  MESSAGE += OFFSET;
  return MESSAGE;
}

static inline const u32 *min(const u32 *A, const u32 *B) {
  return (*B < *A) ? B : A;
}

static inline void assign(StrRaw *DEST, const StrRaw *SOURCE, u32 POSITION, u32 COUNT) {
  u32 LENGTH;
  u32 REST;
  if (POSITION > SOURCE->size) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "basic_string::assign pos out of range");
    abort();
  }
  REST = SOURCE->size - POSITION;
  LENGTH = *min(&COUNT, &REST);
  if (DEST == SOURCE) {
    StrReplace(DEST, 0, 0, 0, 0);
    StrResize((StrBytes *)DEST, LENGTH, 1);
  } else {
    StrResize((StrBytes *)DEST, LENGTH, 0);
    memcpy(DEST->data, SOURCE->data, LENGTH);
  }
}

static inline void destroy(StrRaw *SOURCE) {
  if (SOURCE != NULL && SOURCE->data != NULL) {
    __dl__FPv(SOURCE->data);
  }
}

static inline void destroyRangeCursor(StrRaw **FIRST, StrRaw *LAST) {
  while (*FIRST < LAST) {
    destroy(*FIRST);
    ++*FIRST;
  }
}
static inline void destroyReverseCursor(const VecStr800CA9F0 *VECTOR, StrRaw **LAST) {
  StrRaw *BEGIN = VECTOR->DATA;
  *LAST = BEGIN + VECTOR->SIZE;
  while (*LAST > BEGIN) {
    destroy(--*LAST);
  }
}

#pragma opt_lifetimes off
#pragma force_active on
// vector::assign for strings, the copies of FIRST up to LAST
PORT_C_ENTRY void StrVectorAssign(VecStr800CA9F0 *VECTOR, const StrRaw *FIRST, const StrRaw *LAST, s32 TAG) {
  u32 COUNT = LAST - FIRST;
  StrRaw *DEST;
  StrRaw *END;
  StrRaw *CONSTRUCT;

  if (COUNT <= VECTOR->CAP) {
    END = VECTOR->DATA + *min(&COUNT, &VECTOR->SIZE);
    DEST = VECTOR->DATA;
    for (; DEST < END; ++DEST, ++FIRST) {
      assign(DEST, FIRST, 0, -1);
    }
    if (COUNT < VECTOR->SIZE) {
      destroyRangeCursor(&DEST, VECTOR->DATA + VECTOR->SIZE);
      VECTOR->SIZE = COUNT;
    } else if (VECTOR->SIZE < COUNT) {
      for (; FIRST != LAST; ++FIRST, ++DEST, ++VECTOR->SIZE) {
        if (DEST != NULL) {
          StrCopy((StrBytes *)DEST, (const StrBytes *)FIRST);
        }
      }
    }
  } else {
    if (COUNT > 0x15555555) {
      fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "vector::assign length error\n");
      abort();
    }
    destroyReverseCursor(VECTOR, &DEST);
    VECTOR->SIZE = 0;
    if (VECTOR->DATA != NULL) {
      __dl__FPv(VECTOR->DATA);
      VECTOR->DATA = NULL;
      VECTOR->CAP = 0;
    }
    DEST = (StrRaw *)__nw__FUl(COUNT * sizeof(StrRaw));
    if (DEST == NULL) {
      fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "Memory allocation failure");
      abort();
    }
    VECTOR->DATA = DEST;
    VECTOR->CAP = COUNT;
    CONSTRUCT = VECTOR->DATA;
    for (; FIRST != LAST; ++FIRST, ++CONSTRUCT, ++VECTOR->SIZE) {
      if (CONSTRUCT != NULL) {
        StrCopy((StrBytes *)CONSTRUCT, (const StrBytes *)FIRST);
      }
    }
  }
}
#pragma pop

/* tu file WordVectorErase */
#pragma push
typedef struct {
  u32 CAPACITY;
  s32 SIZE;
  s32 *DATA;
} Vec__14;

static inline void copy_down(s32 *FIRST, s32 *LAST, s32 *RESULT) {
  for (; FIRST < LAST; FIRST++, RESULT++) {
    *RESULT = *FIRST;
  }
}

#pragma force_active on
// vector::erase for words
s32 *WordVectorErase(Vec__14 *VECTOR, s32 *AT) {
  s32 *END = VECTOR->DATA + VECTOR->SIZE;
  if (END - AT - 1 != 0) {
    copy_down(AT + 1, END, AT);
  }
  VECTOR->SIZE--;
  return AT;
}
#pragma pop

/* tu file StrVectorErase */
#pragma push
#pragma use_lmw_stmw on
typedef struct { u32 CAPACITY; s32 SIZE; StrRaw *DATA; } Vec__15;

static void SEED_NATIVE_STRINGS(const char **OUT) {
  OUT[0] = "";
  OUT[1] = "parts";
  OUT[2] = "scrollBarV";
  OUT[3] = "winbox";
  OUT[4] = "basic_string::assign pos out of range";
  OUT[5] = "vector::assign length error\n";
  OUT[6] = "Memory allocation failure";
  OUT[7] = "string constructor: n > max_size\n";
  OUT[8] = "vector::insert length error\n";
  OUT[9] = "basic_string::length error.  Resizing out of range\n";
  OUT[10] = "basic_string::replace pos out of range\n";
  OUT[11] = "basic_string::length error\n";
}
#pragma force_active on

static inline const u32 *min__15(const u32 *LEFT, const u32 *RIGHT) {
  return (*RIGHT < *LEFT) ? RIGHT : LEFT;
}

static inline void assign__15(StrRaw *TO, StrRaw *FROM, u32 POSITION, u32 COUNT) {
  u32 LENGTH;
  u32 REST;
  if (POSITION > FROM->size) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "basic_string::assign pos out of range");
    abort();
  }
  REST = FROM->size - POSITION;
  LENGTH = *min__15(&COUNT, &REST);
  if (TO == FROM) {
    StrReplace(TO, 0, 0, 0, 0);
    StrResize((StrBytes *)TO, LENGTH, 1);
  } else {
    StrResize((StrBytes *)TO, LENGTH, 0);
    memcpy(TO->data, FROM->data, LENGTH);
  }
}

static inline StrRaw *copy(StrRaw *FIRST, StrRaw *LAST, StrRaw *RESULT) {
  for (; FIRST < LAST; ++FIRST, ++RESULT) {
    assign__15(RESULT, FIRST, 0, -1);
  }
  return RESULT;
}

// vector::erase for strings
PORT_C_ENTRY StrRaw *StrVectorErase(Vec__15 *VECTOR, StrRaw *AT) {
  StrRaw *END;
  StrRaw *LAST;

  END = VECTOR->DATA + VECTOR->SIZE;
  if ((END - AT) - 1 != 0) {
    copy(AT + 1, END, AT);
  }
  LAST = VECTOR->DATA + --VECTOR->SIZE;
  if (LAST != NULL && LAST->data != NULL) {
    (*(void (*)(void *))&__dl__FPv)(LAST->data);
  }
  return AT;
}
#pragma pop

#ifndef __MWERKS__
#include "game/proto/list_box_and_window_slots.h"

void ListBox800DDC34::v3(void *CONTEXT) {
  ListBoxDraw(this, (sptr)CONTEXT);
}

void ListBox800DDC34::v0() {
  ListBoxUpdate(this);
}

void ListBox800DDC34::v12(s32 LEFT, s32 TOP) {
  ListBoxPress(this, LEFT, TOP);
}

void ListBox800DDC34::v13(s32 LEFT, s32 TOP) {
  ListBoxDrag(this, LEFT, TOP);
}

void ListBox800DDC34::v14(s32, s32) {
  ListBoxRelease(this);
}

void ListBox800DDC34::v20(s32 LEFT, s32 TOP, u32 KEY) {
  ListBoxPadInput(this, LEFT, TOP, KEY);
}
#endif
