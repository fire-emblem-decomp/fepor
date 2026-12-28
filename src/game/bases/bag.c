#include "m2c/m2c_prelude.h"
#include "game/proto/Prim2D.h"
#include "game/proto/text_color_get.h"
#include "game/proto/text_draw.h"
#include "game/proto/menu_functions_apart.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/event/face_work.h"
#include "game/proto/sound_manager.h"
#include "game/event/sprite.h"
#include "game/system/pad_record.h"
#include "game/proto/face.h"
#include "game/proto/unit_stats.h"
#include "game/bases/bag_ids.h"
#include "game/bases/bag_slots.h"
#include "game/event/event_pad.h"
#include "game/text/text_colors.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80280F80(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
}

/* tu file BagOutfitDraw */
#pragma push
// matching note: a by-reference cursor the caller never reads
// it changes no behaviour, plainer code compiles to different instructions
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma force_active off

#include "game/gxcolor.h"
#include "game/menu/ui_constructors.h"
#include "game/menu/window_client_position.h"
#include "game/bases/bases_work.h"

typedef struct Rect { s16 x0, y0, x1, y1; } Rect;

extern "C" {
void DrawArmyItemsPanel(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, u8 ARMY, u8 ALPHA);
void DrawUnitPanel(void *UNIT, s32 X, s32 Y);
void DrawNamePlate(Unit802BB9C4 *UNIT, s32 X, s32 Y, u8 ALIGN);
void DrawMovingHand(s32 X, s32 Y, s32 HAS_INPUT);
void PlainRectDraw(s16 X, s16 Y, s32 FLAGS, Rect *AREA, GXColor *COLOR, s32 MODE);

#ifdef __MWERKS__
static inline void set_rect(Rect *RECT, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  RECT->x0 = LEFT;
  RECT->y0 = TOP;
  RECT->x1 = RIGHT;
  RECT->y1 = BOTTOM;
}

// a face looks towards the middle of the screen
static inline void turn_face(FaceProc *FACE, s16 X) {
  s16 FLIP = X < 0x130 ? 1 : 0;
  FACE->W.FLAGS &= ~1;
  FACE->W.FLAGS |= (u16)FLIP;
}

static inline void draw_face(FaceProc *FACE, s16 WIDTH, s16 HEIGHT, s32 ALPHA) {
  StillFaceDraw((s16)(WIDTH >> 1), (s16)(HEIGHT + PORT_RD16(s16, FACE->W.INFO->LOWER)), ALPHA, FACE);
}

static inline void set_clip(V8029DCD8 *BAG, s16 WIDTH, s16 HEIGHT) {
  BAG->CLIP_START.X = 0;
  BAG->CLIP_START.Y = 0;
  BAG->CLIP_END.X = WIDTH;
  BAG->CLIP_END.Y = HEIGHT;
}

static inline s16 selected_slot(const V8029DCD8 *BAG) { return BAG->SELECTED; }
static inline s16 row_height(const V8029DCD8 *BAG) { return BAG->ROW_HEIGHT; }
static inline s16 margin_x(const V8029DCD8 *BAG) { return BAG->MARGIN_X; }
static inline ItemSlot *item_at(V8029DCD8 *BAG, s32 SLOT) { return UnitGetItemChecked(BAG->UNIT, SLOT); }
static inline s16 margin_y(V8029DCD8 *BAG) { return BAG->MARGIN_Y; }

static inline u8 takes_input(BasesListProc *OWNER) {
  u8 TAKES = 0;
  if (PROC_OF(OWNER)->HOLD == 0 && PROC_OF(OWNER)->FREEZE == 0) TAKES = 1;
  return TAKES;
}
static inline void *top_window(BasesListProc *OWNER) { return OWNER->W.LIST.COUNT ? ((LinkPtr *)OWNER->W.LIST.END.PREV)->VAL : 0; }

// what puts a line of text in the middle of a row
static inline s16 text_offset(s16 HEIGHT) { return (HEIGHT - TextLineHeight(-1, (1.0f))) >> 1; }

// the hand goes half of the way to its row in every frame
static inline void move_hand(V8029DCD8 *BAG, s16 X, s16 Y) {
  if (BAG->CURSOR_Y < 0) {
    BAG->CURSOR_X = X;
    BAG->CURSOR_Y = Y;
  } else {
    BAG->CURSOR_X = (BAG->CURSOR_X + X + 1) >> 1;
    BAG->CURSOR_Y = (BAG->CURSOR_Y + Y + 1) >> 1;
  }
}
#endif
}

#ifdef __MWERKS__
// items_gap and draw_item of the class, for the bag of the outfit, which only comes out the same with whole words in these calls
struct OutfitBagWords {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
  virtual void v6(); virtual void v7(); virtual void v8();
  virtual s32 items_gap();
  virtual void v10(); virtual void v11(); virtual void v12();
  virtual void draw_item(s16 X, s32 Y, s32 Z, ItemSlot *SLOT, s32 CAN_PICK);
};

static inline s32 row_top(Ctor8017B830 *BAG, s32 TOP) {
  return TOP + BAG->MARGIN_Y;
}

static inline void draw_items(Ctor8017B830 *BAG, s16 &SLOT) {
  s32 TOP;
  s32 Y;
  s16 CENTER;
  ItemSlot *ITEM;
  s16 X;
  s16 HEIGHT;

  X = BAG->MARGIN_X;
  HEIGHT = BAG->ROW_HEIGHT;
  CENTER = (HEIGHT - 0x18) >> 1;
  for (TOP = 0; SLOT < BAG_SLOTS; SLOT++, TOP += HEIGHT) {
    Y = (s16)(CENTER + row_top(BAG, TOP));
    if (SLOT >= 4 && SLOT <= 7) {
      Y += ((OutfitBagWords *)BAG)->items_gap();
    }
    ITEM = UnitGetItemChecked(BAG->UNIT, SLOT);
    if (ITEM->ITEM != NULL) {
      ((OutfitBagWords *)BAG)->draw_item(X, Y, 0, ITEM, BAG->can_pick(ITEM));
    }
  }
}

#pragma opt_dead_assignments off
// draws the bag of the outfit: its frame, what TITLE wants over it, the items with the face behind them, and a shade over the
// half
// the hand can't go to
extern "C" void BagOutfitDraw(Ctor8017B830 *BAG, BasesListProc *OWNER) {
  s16 SLOT;
  FaceProc *FACE;
  s16 CENTER;
  Rect SHADE;
  GXColor COLOR;

  BAG->V2(OWNER);
  DrawArmyItemsPanel(0, 0, (s16)(BAG->RIGHT - BAG->LEFT), (s16)(BAG->BOTTOM - BAG->TOP), 0, 0xFF);
  switch (BAG->TITLE) {
  case BAG_TITLE_FACE:
    DrawUnitPanel(BAG->UNIT, 0, -0x62);
    break;
  case BAG_TITLE_NAME:
    DrawNamePlate(BAG->UNIT, 0, -0x26, 1);
    break;
  }
  BAG->V3(OWNER);
  set_clip(BAG, BAG->CLIENT_RIGHT - BAG->CLIENT_LEFT, BAG->CLIENT_BOTTOM - BAG->CLIENT_TOP);
  window_client_point(BAG, &BAG->CLIP_START);
  window_client_point(BAG, &BAG->CLIP_END);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateSetCall(Gfx2DCallSetClip, &BAG->CLIP_START);
  Gfx2DStateEnd();
  SLOT = 0;
  draw_items(BAG, SLOT);
  if (BAG->SHOW_FACE) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(0.5f);
    Gfx2DStateEnd();
    FACE = PROC_VIEW_OF(FaceProc, StillFaceOpen(UnitGetLargePortrait(BAG->UNIT), 0x100));
    CENTER = BAG->LEFT + ((s16)(BAG->RIGHT - BAG->LEFT) >> 1);
    turn_face(FACE, CENTER);
    s16 WIDTH = BAG->CLIENT_RIGHT - BAG->CLIENT_LEFT;
    s32 HEIGHT = BAG->CLIENT_BOTTOM - BAG->CLIENT_TOP;
    draw_face(FACE, WIDTH, HEIGHT, 0x7F);
    StillFaceClose(FACE);
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  if (BAG->SHADES_HALF && BAG->HALVES != (BAG_WEAPONS | BAG_ITEMS)) {
    BAG->V2(OWNER);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-2.5f));
    Gfx2DStateEnd();
    set_rect(&SHADE, 0, 0, BAG->RIGHT - BAG->LEFT, (s16)(BAG->BOTTOM - BAG->TOP) >> 1);
    if (BAG->HALVES == BAG_WEAPONS) {
      s16 HALF = (s16)(BAG->BOTTOM - BAG->TOP) >> 1;
      SHADE.y0 = HALF;
      SHADE.y1 += HALF;
    }
    COLOR.r = 0;
    COLOR.g = 0;
    COLOR.b = 0;
    COLOR.a = 0x80;
    PlainRectDraw(SHADE.x0, SHADE.y0, 0x10, &SHADE, &COLOR, 0);
  }
}
#endif
#pragma pop

/* tu file BagOutfitSetUnit */
#pragma push
#pragma force_active on
// gives the bag of the outfit a unit and puts the hand on the first slot it can go to
PORT_C_ENTRY void BagOutfitSetUnit(ItemMenu80164998 *BAG, Unit802BB9C4 *UNIT) {
  s16 i;

  BAG->UNIT = UNIT;
  for (i = 0; i < BAG_SLOTS; i++) {
    if (bag_takes_hand(BAG, i)) {
      break;
    }
  }
  BAG->SELECTED = i < BAG_SLOTS ? i : -1;
}
#pragma pop

/* tu file BagOutfitLayout */
#pragma push
#pragma cplusplus on
#pragma force_active on
// lays out the bag of the outfit
extern "C" void BagOutfitLayout(void *OBJECT) {
  V8029C298 *BAG = (V8029C298 *)OBJECT;
  BAG->CLIENT_LEFT = 2;
  BAG->CLIENT_TOP = 2;
  BAG->CLIENT_RIGHT = 0x106;
  BAG->CLIENT_BOTTOM = 0x10E;
}
#pragma pop

/* tu file BagShopDrawCursor */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#ifdef __MWERKS__
struct Selection { s32 VALUE; };

// the pad works on this window, the last one of its owner
static inline void has_input(BasesListProc *OWNER, V8029DCD8 *BAG, Selection &INPUT) {
  INPUT.VALUE = 0;
  if (takes_input(OWNER) && top_window(OWNER) == BAG) INPUT.VALUE = 1;
}

#pragma force_active on
// draws the hand of the bag in the shops and the panel behind its item. the bag shows one half, so the items begin at the top too
extern "C" void BagShopDrawCursor(Ctor80195C0C *BAG, BasesListProc *OWNER) {
  Selection INPUT;
  s16 HEIGHT;
  s16 MARKED_Y;
  s16 OFFSET;
  s16 LEFT;
  s16 X;
  s16 Y;
  s16 MARKED_OFFSET;
  s16 ROW;
  s16 H;

  BAG->V3(OWNER);
  ROW = selected_slot(BAG);
  if (ROW >= 0) {
    H = row_height(BAG);
    HEIGHT = H;
    if (BAG->HALVES == BAG_ITEMS) {
      ROW -= BAG_HALF;
    }
    X = margin_x(BAG);
    LEFT = X;
    Y = ROW * H + margin_y(BAG);
    move_hand(BAG, X, Y);
    if (BAG->SHOW_CURSOR) {
      has_input(OWNER, BAG, INPUT);
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth((-2.0f));
      Gfx2DStateEnd();
      OFFSET = row_height(BAG);
      OFFSET = (OFFSET - TextLineHeight(-1, (1.0f))) >> 1;
      DrawMovingHand(BAG->CURSOR_X, BAG->CURSOR_Y + OFFSET, INPUT.VALUE);
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(1.0f);
      Gfx2DStateEnd();
      BAG->draw_row_panel(0, Y, BAG->CLIENT_RIGHT - BAG->CLIENT_LEFT, H, INPUT.VALUE);
    }
  }
  if (BAG->SHOW_MARKED) {
    BAG->V3(OWNER);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-1.0f));
    Gfx2DStateEnd();
    ROW = BAG->MARKED;
    if (BAG->HALVES == BAG_ITEMS) {
      ROW -= BAG_HALF;
    }
    MARKED_Y = ROW * HEIGHT + margin_y(BAG);
    MARKED_OFFSET = row_height(BAG);
    MARKED_OFFSET = (MARKED_OFFSET - TextLineHeight(-1, (1.0f))) >> 1;
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x40);
    Gfx2DStateEnd();
    DrawMovingHand(LEFT, MARKED_Y + MARKED_OFFSET, 0);
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x80);
    Gfx2DStateEnd();
  }
}
#endif
#pragma pop

/* tu file BagShopDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma force_active off
#ifdef __MWERKS__
// draws the bag of the shops: only the items the hand can go to, with the small face behind them
extern "C" void BagShopDraw(Ctor80195C0C *BAG, BasesListProc *OWNER) {
  s16 HEIGHT;
  s16 X;
  s16 Y;
  s16 i;

  BAG->V2(OWNER);
  DrawArmyItemsPanel(0, 0, (s16)(BAG->RIGHT - BAG->LEFT), (s16)(BAG->BOTTOM - BAG->TOP), 0, 0xFF);
  BAG->V3(OWNER);
  set_clip(BAG, BAG->CLIENT_RIGHT - BAG->CLIENT_LEFT, BAG->CLIENT_BOTTOM - BAG->CLIENT_TOP);
  window_client_point(BAG, &BAG->CLIP_START);
  window_client_point(BAG, &BAG->CLIP_END);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateSetCall(Gfx2DCallSetClip, &BAG->CLIP_START);
  Gfx2DStateEnd();
  HEIGHT = BAG->ROW_HEIGHT;
  X = BAG->MARGIN_X;
  Y = (s16)(((HEIGHT - 0x18) >> 1) + BAG->MARGIN_Y);
  for (i = 0; i < BAG_SLOTS; i++) {
    if (bag_takes_hand((ItemMenu80164998 *)BAG, i)) {
      ItemSlot *ITEM = item_at(BAG, i);
      if (ITEM->ITEM != NULL) {
        BAG->draw_item(X, Y, 0, ITEM, BAG->can_pick(ITEM));
        Y += HEIGHT;
      }
    }
  }
  if (BAG->SHOW_FACE) {
    FaceProc *FACE;
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(0.5f);
    Gfx2DStateEnd();
    FACE = PROC_VIEW_OF(FaceProc, StillFaceOpen(UnitGetSmallPortrait(BAG->UNIT), 0x100));
    turn_face(FACE, BAG->LEFT + ((s16)(BAG->RIGHT - BAG->LEFT) >> 1));
    draw_face(FACE, BAG->CLIENT_RIGHT - BAG->CLIENT_LEFT, BAG->CLIENT_BOTTOM - BAG->CLIENT_TOP, 0x7F);
    StillFaceClose(FACE);
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}
#endif
#pragma pop

/* tu file BagShopCursorPosition */
#pragma push
#pragma cplusplus on
#include "game/proto/bag.h"
#pragma force_active on
// where the help window points to on the screen, the item the hand is on
extern "C" void BagShopCursorPosition(Pos__10 *OUT, const Ctor80195C0C *BAG) {
  s16 X, Y;
  s16 SELECTED = BAG->SELECTED;
  if (SELECTED < 0) {
    Y = 0;
    X = 0;
  } else {
    s32 TOP = (s16)(SELECTED & 3) * BAG->ROW_HEIGHT;
    X = BAG->MARGIN_X;
    Y = TOP + BAG->MARGIN_Y;
  }
  window_client_position_out(OUT, BAG, X, Y);
}
#pragma pop

/* tu file BagShopSetUnit */
#pragma push
#pragma force_active on
// gives the bag of the shops a unit and puts the hand on the first slot it can go to
PORT_C_ENTRY void BagShopSetUnit(ItemMenu80164998 *BAG, Unit802BB9C4 *UNIT) {
  s16 i;

  BAG->UNIT = UNIT;
  for (i = 0; i < BAG_SLOTS; i++) {
    if (bag_takes_hand(BAG, i)) {
      break;
    }
  }
  BAG->SELECTED = i < BAG_SLOTS ? i : -1;
}
#pragma pop

/* tu file BagShopLayout */
#pragma push
#pragma cplusplus on
#pragma force_active on
// lays out the bag of the shops, half as high as the others
extern "C" void BagShopLayout(void *OBJECT) {
  V8029C298 *BAG = (V8029C298 *)OBJECT;
  BAG->CLIENT_LEFT = 2;
  BAG->CLIENT_TOP = 2;
  BAG->CLIENT_RIGHT = 0x106;
  BAG->CLIENT_BOTTOM = 0x86;
}
#pragma pop

/* tu file BagInput */
#pragma push
#pragma cplusplus on
#include "game/menu/vslots7.h"
#pragma force_active on
// the input of the bag, its hand
extern "C" void BagInput(VSlots7 *BAG) {
  BAG->v6();
}
#pragma pop

/* tu file BagMoveCursor */
#pragma push
#pragma use_lmw_stmw on

static inline s16 slot_above(ItemMenu80164998 *BAG, s16 SLOT) {
  for (; SLOT >= 0; SLOT--) {
    if (bag_takes_hand(BAG, SLOT)) {
      break;
    }
  }
  return SLOT;
}

static inline s32 slot_below(ItemMenu80164998 *BAG, s16 SLOT) {
  if (SLOT < 0) {
    SLOT = 0;
  }
  for (; SLOT < BAG_SLOTS; SLOT++) {
    if (bag_takes_hand(BAG, SLOT)) {
      break;
    }
  }
  return (SLOT < BAG_SLOTS) ? SLOT : -1;
}

static inline s16 selected(ItemMenu80164998 *BAG) {
  return BAG->SELECTED;
}

static inline u32 pressed_buttons(Pad802F9918 *INPUT) {
  return INPUT->held & (INPUT->prev ^ INPUT->held);
}

#pragma force_active on
// moves the hand of the bag up and down over the slots it can go to. past the ends it only goes on at the other end with a fresh
// press, a held button stops there
PORT_C_ENTRY void BagMoveCursor(ItemMenu80164998 *BAG) {
  u32 PRESSED;
  s16 BEFORE;
  s16 NEXT;
  Pad802F9918 *INPUT;

  if (event_has_input()) {
    return;
  }
  INPUT = PLAYER_PAD;
  PRESSED = pressed_buttons(INPUT);
  // the native code reads the cursor twice
  BEFORE = selected(BAG);
  NEXT = selected(BAG);
  if (INPUT->trig & PAD_ANY_UP) {
    NEXT = slot_above(BAG, BEFORE - 1);
    if (NEXT < 0) {
      if (PRESSED & PAD_ANY_UP) {
        NEXT = slot_above(BAG, BAG_SLOTS - 1);
      } else {
        NEXT = BEFORE;
      }
    }
  } else if (INPUT->trig & PAD_ANY_DOWN) {
    NEXT = slot_below(BAG, BEFORE + 1);
    if (NEXT < 0) {
      if (PRESSED & PAD_ANY_DOWN) {
        NEXT = slot_below(BAG, 0);
      } else {
        NEXT = BEFORE;
      }
    }
  }
  if (BEFORE != NEXT) {
    BAG->SELECTED = NEXT;
    SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 0x64);
  }
}
#pragma pop

/* tu file BagDrawCursor */
#pragma push
// matching note: two reference outputs the caller never reads, plus type tricks on the idle flag
// it changes no behaviour, plainer code compiles to different instructions
#pragma cplusplus on
#pragma force_active off
#pragma use_lmw_stmw on
#ifdef __MWERKS__
// draw_row_panel of the class with whole words
struct BagPanelWords {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
  virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13();
  virtual void draw_row_panel(s32 X, s16 Y, s16 WIDTH, s32 HEIGHT, s32 HAS_INPUT);
};

static inline void draw_hand(V8029DCD8 *BAG, BasesListProc *OWNER, s32 SLOT, int HEIGHT, s16 X, s16 &Y, s32 &HAS_INPUT) {
  s16 ROW_HEIGHT;
  s32 TAKES_INPUT;

  Y = SLOT * HEIGHT + margin_y(BAG);
  if (SLOT >= 4 && SLOT <= 7) {
    Y += BAG->items_gap();
  }
  move_hand(BAG, X, Y);
  if (BAG->SHOW_CURSOR) {
    TAKES_INPUT = HAS_INPUT = 0;
    if (PROC_OF(OWNER)->HOLD == 0 && PROC_OF(OWNER)->FREEZE == 0) {
      TAKES_INPUT = 1;
    }
    if ((u8)TAKES_INPUT) {
      if (top_window(OWNER) == BAG) {
        HAS_INPUT = 1;
      }
    }
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-2.0f));
    Gfx2DStateEnd();
    ROW_HEIGHT = BAG->ROW_HEIGHT;
    DrawMovingHand(BAG->CURSOR_X, BAG->CURSOR_Y + text_offset(ROW_HEIGHT), HAS_INPUT);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(1.0f);
    Gfx2DStateEnd();
    ((BagPanelWords *)BAG)->draw_row_panel(0, Y, BAG->CLIENT_RIGHT - BAG->CLIENT_LEFT, HEIGHT, HAS_INPUT);
  }
}

#pragma optimization_level 2
#pragma force_active on
// draws the hand of the bag and the panel behind its item, then a fainter hand on the slot that was picked first
extern "C" void BagDrawCursor(V8029DCD8 *BAG, BasesListProc *OWNER) {
  s32 HAS_INPUT;
  int HEIGHT;
  s16 X;
  s16 HAND_Y;
  s16 Y;
  s16 ROW_HEIGHT;
  s16 MARKED;
  s32 OFFSET;
  s32 SELECTED;

  BAG->V3(OWNER);
  SELECTED = (s16)BAG->SELECTED;
  if (SELECTED >= 0) {
    HEIGHT = BAG->ROW_HEIGHT;
    X = BAG->MARGIN_X;
    draw_hand(BAG, OWNER, SELECTED, BAG->ROW_HEIGHT, BAG->MARGIN_X, HAND_Y, HAS_INPUT);
  }
  if (BAG->SHOW_MARKED) {
    BAG->V3(OWNER);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-1.0f));
    Gfx2DStateEnd();
    MARKED = BAG->MARKED;
    Y = MARKED * HEIGHT + (s16)margin_y(BAG);
    ROW_HEIGHT = BAG->ROW_HEIGHT;
    OFFSET = (s16)((ROW_HEIGHT - TextLineHeight(-1, (1.0f))) >> 1);
    if (MARKED >= 4 && MARKED <= 7) {
      Y += BAG->items_gap();
    }
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x40);
    Gfx2DStateEnd();
    DrawMovingHand(X, Y + OFFSET, 0);
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x80);
    Gfx2DStateEnd();
  }
}
#endif
#pragma pop

/* tu file BagDraw */
#pragma push
#pragma cplusplus on
#pragma force_active off
#pragma use_lmw_stmw on
extern "C" {
// the native caller passes the width and height as halfwords, the definition reads whole words
#ifdef __MWERKS__
void BagFrameDraw(s32 X, s32 Y, s16 WIDTH, s16 HEIGHT, s32 ALPHA, s32 FLAGS);
#else
void BagFrameDraw(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 ALPHA, s32 FLAGS);
#endif
char *PersonGetName(void *PERSON);
}

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#ifdef __MWERKS__
// draws the bag of the unit screens: the unit's name in a line of its own, then the weapons and staves, a gap and the rest, with
// the face behind them
extern "C" void BagDraw(V8029DCD8 *BAG, BasesListProc *OWNER) {
  s32 HEIGHT;
  s16 LEFT;
  s16 WIDTH;
  ItemSlot *ITEM;
  s32 TOP;
  char *NAME;
  s16 X;
  s16 Y;
  s16 CENTER;
  s16 i;
  s16 ROW;
  FaceProc *FACE;

  BAG->V2(OWNER);
  BagFrameDraw(0, 0, BAG->RIGHT - BAG->LEFT, BAG->BOTTOM - BAG->TOP, 0xB3, 0x10);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateTexture(0, BAG->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  NAME = PersonGetName(BAG->UNIT->PERSON);
  WIDTH = BAG->RIGHT - BAG->LEFT;
  X = (WIDTH - TextWidth(NAME, -1, (1.0f))) >> 1;
  Y = (0x1A - TextLineHeight(-1, (1.0f))) >> 1;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetGXColor(*TextColorGet(TEXT_BLACK));
  Gfx2DSetText(NAME);
  Gfx2DEndDraw();
  BAG->V3(OWNER);
  set_clip(BAG, BAG->CLIENT_RIGHT - BAG->CLIENT_LEFT, BAG->CLIENT_BOTTOM - BAG->CLIENT_TOP);
  window_client_point(BAG, &BAG->CLIP_START);
  window_client_point(BAG, &BAG->CLIP_END);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateSetCall(Gfx2DCallSetClip, &BAG->CLIP_START);
  Gfx2DStateEnd();
  HEIGHT = BAG->ROW_HEIGHT;
  LEFT = BAG->MARGIN_X;
  CENTER = (HEIGHT - 0x18) >> 1;
  for (i = 0, TOP = 0; i < BAG_SLOTS; i++) {
    ROW = CENTER + TOP + BAG->MARGIN_Y;
    if (i >= 4 && i <= 7) {
      ROW += BAG->items_gap();
    }
    ITEM = UnitGetItemChecked(BAG->UNIT, i);
    if (ITEM->ITEM != NULL) {
      BAG->draw_item(LEFT, ROW, 0, ITEM, BAG->can_pick(ITEM));
    }
    TOP += HEIGHT;
  }
  if (BAG->SHOW_FACE != 0) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(3.0f);
    Gfx2DStateEnd();
    FACE = PROC_VIEW_OF(FaceProc, StillFaceOpen(UnitGetLargePortrait(BAG->UNIT), 0x100));
    turn_face(FACE, BAG->LEFT + ((s16)(BAG->RIGHT - BAG->LEFT) >> 1));
    draw_face(FACE, BAG->CLIENT_RIGHT - BAG->CLIENT_LEFT, BAG->CLIENT_BOTTOM - BAG->CLIENT_TOP, 0xFF);
    StillFaceClose(FACE);
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}
#endif
#pragma pop

#include "game/proto/list_box_and_window_slots.h"

#include "game/proto/bag_outfit_slots.h"
