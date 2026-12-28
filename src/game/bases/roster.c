#include "game/byte_pointer_vtbl.h"
#include "game/port_wide.h"
#include "m2c/m2c_prelude.h"
#include "game/float_consts.h"
#include "game/bases/bases_window_vtbl.h"
#include "game/native_vtbl.h"
#include "game/proto/roster_support_slots.h"
#include "game/window_and_item_vtbl.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/proto/GAnim.h"
#ifndef __MWERKS__
#include "game/bases/support_unit_window.h"
#include "game/menu/window_member_actions.h"
#include "game/menu/window_scrollbar.h"
#include "game/bases/bases_work.h"
#endif
#include "game/game_new.h"
#include "game/unit/unit_record.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#ifndef __MWERKS__
#include "game/unit/unit_lists.h"
#include "game/proto/text_draw.h"
#include "game/proto/menu_frames.h"
#endif
PORT_C_BEGIN
#include "game/proto/roster.h"
#include "game/rect16.h"
#include "game/proto/Prim2D.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bases_draw.h"
#include "game/model/node.h"
#include "game/map/game_state.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/bases/roster_vtbl.h"
#include "game/item/convoy_items.h"
#include "game/proto/GActor.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027FF80(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[8] = "#E%s";
  P[9] = "MMM_YUSO";
  P[10] = "Memory allocation failure";
}

// the numbers of this file, each named by its value
extern const f32 lbl_80378A30;
#define K_MINUS_0_5 lbl_80378A30
extern const f32 lbl_80378A34;
#define K_2 lbl_80378A34
extern const f32 lbl_80378A38;
#define K_MINUS_1 lbl_80378A38
extern const f32 lbl_80378A3C;
#define K_MINUS_52 lbl_80378A3C
extern const f32 lbl_80378A40;
#define K_53 lbl_80378A40
extern const f32 lbl_80378A44;
#define K_0_25 lbl_80378A44
extern const f32 lbl_80378A48;
#define K_1_8 lbl_80378A48
extern const f32 lbl_80378A4C;
#define K_MINUS_1_8 lbl_80378A4C

/* tu file RosterSupportDrawCursor */
#pragma push
// matching note: copy-then-multiply BASE = QUOT; BASE *= COLS and a single-use OFFSET in cell_rect
// it changes no behaviour, plainer code compiles to different instructions
#pragma use_lmw_stmw on
PORT_C_END
#pragma cplusplus on
#pragma force_active off
#ifdef PORT_GAME_SDK
extern "C" {
void PSMTXTransApply(f32 *SOURCE, f32 *TARGET, f32 X, f32 Y, f32 Z);
void PSMTXRotRad(f32 (*MATRIX)[4], s32 AXIS, f32 ANGLE);
void PSMTXConcat(f32 (*LEFT)[4], f32 (*RIGHT)[4], f32 (*TARGET)[4]);
void PSMTXScaleApply(f32 (*SOURCE)[4], f32 (*TARGET)[4], f32 X, f32 Y, f32 Z);
}
#endif
#ifdef __MWERKS__
#include "game/bases/roster_window.h"
#include "game/bases/support_unit_window.h"
#include "game/menu/window_scrollbar.h"
#include "game/menu/window_record_view.h"
#include "game/bases/bases_work.h"

// column_width and draw_row_panel of the class, for the two functions that only come out the same with whole words in these calls
struct WordWidthList {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
  virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
  virtual s32 column_width();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
};
struct SupportListWords : WordWidthList { virtual void draw_row_panel(s16 X, s16 Y, s32 WIDTH, s16 HEIGHT, u8 HAS_INPUT); };
struct MarkedListWords : WordWidthList { virtual void draw_row_panel(s16 X, s16 Y, s32 WIDTH, s32 HEIGHT, s32 HAS_INPUT); };

struct CellRect {
  s32 X;
  s32 Y;
  s32 WIDTH;
  s16 HEIGHT;
};
extern "C" {
void DrawMovingHand(s32 X, s32 Y, u8 HAS_INPUT);
s32 TextLineHeight(s32 FONT, f32 SCALE);
void TextQueue(s16 X, s16 Y, u8 COLOR, char *FORMAT, ...);

static inline u8 takes_input(BasesListProc *OWNER) {
  u8 TAKES = 0;
  if (PROC_OF(OWNER)->HOLD == 0 && PROC_OF(OWNER)->FREEZE == 0) TAKES = 1;
  return TAKES;
}
static inline void *top_window(BasesListProc *OWNER) { return OWNER->W.LIST.COUNT ? ((LinkPtr *)OWNER->W.LIST.END.PREV)->VAL : 0; }
// the pad works on this window, the last one of its owner
static inline u8 has_input(BasesListProc *OWNER, Ctor8016A5D8 *WINDOW) { u8 HAS = 0; if (takes_input(OWNER) && top_window(OWNER) == WINDOW) HAS = 1; return HAS; }
// what puts a line of text in the middle of a row
static inline s16 text_offset(s16 HEIGHT) { return (HEIGHT - TextLineHeight(-1, (1.0f))) >> 1; }

static inline const s16 &selected_entry(const Ctor8016A5D8 *WINDOW) { return WINDOW->SELECTED; }
static inline s32 hand_x(const Ctor8016A5D8 *WINDOW) { return WINDOW->CURSOR_X; }
static inline s32 row_height(const Ctor8016A5D8 *WINDOW) { return WINDOW->ROW_HEIGHT; }
// the cell of the support roster, whose hand is kept 0x20 left of where it is drawn
static inline void cell_rect(const Ctor8016A5D8 *WINDOW, CellRect &RECT, s16 ROW, s16 COLUMN, s32 WIDTH, s16 HEIGHT) {
  RECT.X = WINDOW->MARGIN_X - 0x20;
  s32 OFFSET = WIDTH * COLUMN;
  RECT.X = OFFSET + RECT.X;
  RECT.HEIGHT = HEIGHT;
  s32 DOWN = HEIGHT * (s16)(ROW - WINDOW->TOP_ROW);
  RECT.Y = DOWN + WINDOW->MARGIN_Y;
  RECT.WIDTH = WIDTH;
}
}
#pragma force_active on
extern "C" {
// draws the hand of the support roster, which goes half of the way to its unit in every frame, and the panel behind the unit. all of it
// is 50 nearer than the roster, over the map models
void RosterSupportDrawCursor(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER) {
  f32 TMP[2];
  u8 HAS_INPUT;
  s32 WIDTH;
  s16 X;
  s16 Y;
  f32 *MATRIX;

  WINDOW->V3(OWNER);
  MATRIX = (f32 *)Gfx2DGetMatrix(TMP);
  PSMTXTransApply(MATRIX, MATRIX, (0.0f), (0.0f), (-50.0f));
  WIDTH = ((SupportListWords *)WINDOW)->column_width();
  int BASE;
  int SELECTED = selected_entry(WINDOW);
  int QUOT;
  int COLS = WINDOW->COLUMNS;
  QUOT = SELECTED / COLS;
  BASE = QUOT;
  BASE *= COLS;
  s16 ROW = QUOT;
  s16 COLUMN = SELECTED - BASE;

  CellRect CELL;
  cell_rect(WINDOW, CELL, ROW, COLUMN, WIDTH, row_height(WINDOW));
  X = CELL.X;
  Y = CELL.Y;
  int HAND_X = hand_x(WINDOW);
  if ((s16)HAND_X < 0 || WINDOW->CURSOR_Y < 0) {
    WINDOW->CURSOR_X = X;
    WINDOW->CURSOR_Y = Y;
  } else {
    WINDOW->CURSOR_X = ((s16)HAND_X + X + 1) >> 1;
    WINDOW->CURSOR_Y = (WINDOW->CURSOR_Y + Y + 1) >> 1;
  }
  if (WINDOW->SHOW_CURSOR && WINDOW->ENTRIES.COUNT) {
    HAS_INPUT = has_input(OWNER, WINDOW);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-2.0f));
    Gfx2DStateEnd();
    DrawMovingHand(WINDOW->CURSOR_X + 0x20, WINDOW->CURSOR_Y + text_offset(row_height(WINDOW)), HAS_INPUT);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(3.0f);
    Gfx2DStateEnd();
    ((SupportListWords *)WINDOW)->draw_row_panel(X - WINDOW->MARGIN_X + 0x20, Y, CELL.WIDTH, CELL.HEIGHT, HAS_INPUT);
  }
  WINDOW->draw_marked(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterSupportDraw */
#pragma push
// matching note: a ScrollPosition struct local and WIDTH/HEIGHT copy locals
// it changes no behaviour, plainer code compiles to different instructions
PORT_C_END
#pragma cplusplus on
#pragma force_active off
#pragma use_lmw_stmw on
#include "game/vec3.h"
#include "game/proto/menu_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/person_get_name.h"

#ifdef __MWERKS__
struct UnitEntry : Link {
  Unit802BB9C4 *UNIT;
  GNode *MODEL;
};

struct Iter { Link *N; };

extern "C" {
void Gfx2DCallSetClip(void *RECT, void *ARGUMENT);
void ActorDrawNow(void *MODEL);
// the drawing function goes in as a pointer, as the word of the prototype it changes the registers
#define DRAW_LATER(DRAW, ARGUMENT) ((*(void (*)(void (*)(void *), void *))&Gfx2DSetCall)(DRAW, ARGUMENT))

static inline void set_client_rect(Ctor8016A5D8 *WINDOW, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  WINDOW->CLIENT_LEFT = LEFT;
  WINDOW->CLIENT_TOP = TOP;
  WINDOW->CLIENT_RIGHT = RIGHT;
  WINDOW->CLIENT_BOTTOM = BOTTOM;
}

static inline void advance_by(Link **ENTRY, s16 COUNT) {
  if (COUNT >= 0) {
    while (COUNT > 0) {
      *ENTRY = (*ENTRY)->NEXT;
      COUNT--;
    }
  } else {
    while (COUNT < 0) {
      *ENTRY = (*ENTRY)->PREV;
      COUNT++;
    }
  }
}

struct ScrollPosition {
  s32 RAW;
  ScrollPosition(f32 OFFSET) : RAW((s32)OFFSET) {}
  s32 direction() const {
    if ((s16)RAW < 0) {
      return -1;
    }
    return (s16)RAW > 0;
  }
};

static inline int first_entry(const Ctor8016A5D8 *WINDOW) {
  int INDEX = WINDOW->TOP_ROW;
  INDEX = WINDOW->COLUMNS * INDEX;
  return INDEX;
}
static inline int model_x(const Ctor8016A5D8 *WINDOW, s32 X) {
  s32 INSIDE = WINDOW->MARGIN_X + 0x10;
  INSIDE = X + INSIDE;
  return (s16)INSIDE + WINDOW->LEFT;
}

// a unit's map model at the left of its name, half as bright when the unit can't be picked
static inline void draw_model(Ctor8016A5D8 *WINDOW, UnitEntry *ENTRY, GNode *MODEL, f32 (*MATRIX)[4], s32 X, s16 Y) {
  Vec OFFSET;
  f32 AT_Y, AT_X;
  AT_X = model_x(WINDOW, X);
  AT_Y = Y + WINDOW->TOP;
  UnitGetModelShift(ENTRY->UNIT, &OFFSET, (2.5f));
  AT_X += OFFSET.x;
  AT_Y += OFFSET.y;
  PSMTXTransApply(MATRIX[0], MODEL->m10[0], AT_X, AT_Y, WINDOW->DEPTH);
  if ((u8)WINDOW->can_pick(ENTRY->UNIT)) {
    ActorSetColor(MODEL, 0x80, 0x80, 0x80);
  } else {
    ActorSetColor(MODEL, 0x40, 0x40, 0x40);
  }
  ActorSetAlpha(MODEL, 0xFF);
  ActorSetOpaqueAlpha(MODEL, 0xFF);
  ActorAdvance(MODEL);
  ActorUpdate(MODEL);
}
}
#endif

#pragma opt_dead_assignments off
#pragma force_active on
#ifdef __MWERKS__
extern "C" void RosterDraw(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER);
// draws the support roster: the names 0x20 further right, then every unit's map model beside its name
extern "C" void RosterSupportDraw(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER) {
  extern void RosterFillAlpha();
  f32 MATRIX[3][4];
  f32 TURN[3][4];
  Rect16 CLIENT;
  GNode *MODEL;
  int X;
  int BASE;
  s16 SCROLL;
  int WIDTH;
  int HEIGHT;
  s16 INDEX;
  s16 DIRECTION;
  s32 ROW_LIMIT;
  s32 ROW_TOP;
  s16 ROW;
  s16 LIMIT;
  Iter ENTRY;
  s16 COLUMN;

  CLIENT = WINDOW->client_rect();
  set_client_rect(WINDOW, CLIENT.x0 + 0x20, CLIENT.y0, CLIENT.x1, CLIENT.y1);
  RosterDraw(WINDOW, OWNER);
  set_client_rect(WINDOW, CLIENT.x0, CLIENT.y0, CLIENT.x1, CLIENT.y1);
  WINDOW->V3(OWNER);
  {
    s16 H = WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP;
    s16 W = WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT;
    WINDOW->CLIP_START.X = 0;
    WINDOW->CLIP_START.Y = 0;
    WINDOW->CLIP_END.X = W;
    WINDOW->CLIP_END.Y = H;
  }
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_START, &WINDOW->CLIP_START);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_END, &WINDOW->CLIP_END);
  const s16 COLUMNS = WINDOW->COLUMNS;
  const s16 ROWS = WINDOW->visible_rows();
  INDEX = first_entry(WINDOW);
  const s16 COLUMN_WIDTH = WINDOW->column_width();
  const s16 ROW_HEIGHT = WINDOW->ROW_HEIGHT;
  // a slide shows a part of one more row, above the first one or below the last
  ScrollPosition POSITION(WINDOW->SLIDE);
  DIRECTION = POSITION.direction();
  if (DIRECTION > 0 && INDEX - (s16)COLUMNS >= 0) {
    INDEX -= COLUMNS;
  }
  ENTRY.N = WINDOW->ENTRIES.END.NEXT;
  advance_by(&ENTRY.N, INDEX);
  // the models are turned 30 degrees to the side and tilted by 30, the other 180 are because y goes down here
  PSMTXRotRad(TURN, 0x79, (-0.52359879f));
  PSMTXRotRad(MATRIX, 0x78, (3.66519141f));
  PSMTXConcat(MATRIX, TURN, MATRIX);
  PSMTXScaleApply(MATRIX, MATRIX, (2.5f), (2.5f), (2.5f));
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, (0.0f), (0.100000001f) + WINDOW->DEPTH, (1.0f));
  Gfx2DStateTexture(0, 0x410);
  Gfx2DStateAlpha(0xFF);
  if ((s16)WINDOW->SLIDE != 0) {
    Gfx2DStateSetCall((Gfx2DStateCall)Gfx2DCallSetClip, &WINDOW->CLIP_START);
  }
  Gfx2DStateEnd();
  Gfx2DBeginDraw(0xB);
  DRAW_LATER((*(void (*)(void *))&RosterFillAlpha), 0);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-0.100000001f));
  Gfx2DStateEnd();
  ROW_LIMIT = ROWS;

  ROW = -(DIRECTION > 0);
  if (DIRECTION < 0) {
    ROW_LIMIT++;
  }
  LIMIT = (s16)ROW_LIMIT;
  SCROLL = (s16)POSITION.RAW;
  WIDTH = COLUMN_WIDTH;
  HEIGHT = ROW_HEIGHT;
  BASE = ROW * HEIGHT;
  for (; ROW < LIMIT; ROW++) {
    ROW_TOP = BASE + WINDOW->MARGIN_Y;
    int BOTTOM = ROW_TOP + WINDOW->ROW_HEIGHT;
    for (COLUMN = 0, X = 0; COLUMN < COLUMNS; COLUMN++, INDEX++, X += WIDTH) {

      if ((u32)INDEX >= WINDOW->ENTRIES.COUNT) {
        goto GRID_DONE;
      }
      MODEL = static_cast<UnitEntry *>(ENTRY.N)->MODEL;
      draw_model(WINDOW, static_cast<UnitEntry *>(ENTRY.N), MODEL, MATRIX, X, (s16)(SCROLL + BOTTOM));
      Gfx2DBeginDraw(0xB);
      DRAW_LATER(ActorDrawNow, MODEL);
      Gfx2DEndDraw();

      ENTRY.N = ENTRY.N->NEXT;
    }
    BASE += HEIGHT;
  }
GRID_DONE:
  UnitOutlinesDrawFlat(WINDOW->DEPTH - 1);
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}
#else
extern "C" void RosterSupportDraw(SupportUnitWindow *WINDOW, BasesListProc *OWNER) {
  WINDOW->V4(OWNER);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterConvoyMoveCursor */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
// while an event plays the pad belongs to its script
static inline u8 event_has_input(u32 FLAGS) {
  u8 HAS = 0;
  if ((FLAGS & 0x10) && !(FLAGS & 0x20)) HAS = 1;
  return HAS;
}

#pragma force_active on
// the original keeps these copies in their own registers, copy propagation would fold them
#pragma opt_propagation off
extern "C" void RosterMoveCursor(Ctor8016A5D8 *WINDOW);
// the cursor of the roster with the convoy below it: down from the last row goes to the convoy, a fresh up from the first one too
extern "C" void RosterConvoyMoveCursor(Ctor8016A5D8 *WINDOW, s32 OWNER) {
  s16 SHOWN;
  s16 SELECTED;
  register Pad802F9918 *P;
  s32 RAW;
  s32 PER_ROW;
  s32 QUOTIENT;
  u32 FLAGS;
  s16 ROW;
  s16 BEFORE;
  u32 REPEATED;
  u32 HELD;
  u32 PRESSED;
  s16 ROWS;
  s32 LAST;

  SHOWN = WINDOW->visible_rows();
  PER_ROW = WINDOW->COLUMNS;
  ROWS = (PER_ROW - 1 + (s16)WINDOW->ENTRIES.COUNT) / PER_ROW;
  if (SHOWN > ROWS) SHOWN = ROWS;
  RAW = selected_entry(WINDOW);
  SELECTED = (s16)RAW;
  QUOTIENT = SELECTED / PER_ROW;
  ROW = (s16)QUOTIENT;
  FLAGS = lbl_803753B0;
  if (!event_has_input(FLAGS)) {
    asm { lwz P, PLAYER_PAD(r13) }
    HELD = P->held;
    PRESSED = HELD & (P->prev ^ HELD);
    REPEATED = P->trig;
    BEFORE = WINDOW->SELECTED;
    if (SELECTED == ROSTER_CONVOY) {
      LAST = (ROWS - 1) * PER_ROW;
      if (PRESSED & PAD_ANY_UP) WINDOW->SELECTED = LAST;
      else if (PRESSED & PAD_ANY_DOWN) { WINDOW->SELECTED = 0; WINDOW->TOP_ROW = 0; }
      goto SOUND;
    } else if (ROW == ROWS - 1 && (REPEATED & PAD_ANY_DOWN)) {
      WINDOW->SELECTED = ROSTER_CONVOY;
      goto SOUND;
    } else if (ROW == 0 && (PRESSED & PAD_ANY_UP)) {
      WINDOW->TOP_ROW = ROWS - SHOWN;
      WINDOW->SELECTED = ROSTER_CONVOY;
      goto SOUND;
    }
  }
  (*(void (*)(Ctor8016A5D8 *, s32))&(*(void (*)(Ctor8016A5D8 *, s32))&RosterMoveCursor))(WINDOW, OWNER);
  return;
SOUND:
  if (BEFORE != WINDOW->SELECTED) SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterConvoyDrawCursor */
#pragma push
PORT_C_END
#pragma cplusplus on

#ifdef __MWERKS__
#pragma use_lmw_stmw on
#pragma opt_propagation off
static inline s16 half(s16 WHOLE, s32 PART) {
  return (WHOLE - PART) >> 1;
}

// the hand and the panel on the convoy row, which is right below the content
static inline void draw_convoy_cursor(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER, s16 WIDTH) {
  s16 Y;
  s16 HEIGHT;
  s16 X;
  u8 HAS_INPUT;

  Y = WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP;
  HEIGHT = WINDOW->ROW_HEIGHT;
  X = WINDOW->MARGIN_X + 0;
  if (WINDOW->CURSOR_X < 0 || WINDOW->CURSOR_Y < 0) {
    WINDOW->CURSOR_X = X;
    WINDOW->CURSOR_Y = Y;
  } else {
    WINDOW->CURSOR_X = (WINDOW->CURSOR_X + X + 1) >> 1;
    WINDOW->CURSOR_Y = (WINDOW->CURSOR_Y + Y + 1) >> 1;
  }
  if (WINDOW->SHOW_CURSOR != 0) {
    HAS_INPUT = has_input(OWNER, WINDOW);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-2.0f));
    Gfx2DStateEnd();
    { s16 T = WINDOW->ROW_HEIGHT + 0; DrawMovingHand(WINDOW->CURSOR_X, WINDOW->CURSOR_Y + half(T, TextLineHeight(-1, (1.0f))), HAS_INPUT); }
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(3.0f);
    Gfx2DStateEnd();
    WINDOW->draw_row_panel(X - WINDOW->MARGIN_X, Y, WIDTH, HEIGHT, HAS_INPUT);
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma push
#pragma force_active on
extern "C" {
void RosterDrawCursor(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER);
// draws the hand of the roster with the convoy
void RosterConvoyDrawCursor(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER) {
  s16 WIDTH;
  if (WINDOW->SELECTED != ROSTER_CONVOY) {
    RosterDrawCursor(WINDOW, OWNER);
    return;
  }
  WINDOW->V3(OWNER);
  WIDTH = WINDOW->column_width();
  draw_convoy_cursor(WINDOW, OWNER, WIDTH);
}
#pragma force_active off
}
#pragma pop
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterConvoyDrawFrame */
#pragma push
// the casts through s64 leave sign extensions that become no code but order the schedule
PORT_C_END
#pragma cplusplus on

#include "game/gxcolor.h"

extern "C" u8 BMHasConvoy(void *arg0);
extern "C" s32 ConvoyFindFree(void *arg0);

#ifdef __MWERKS__
#pragma opt_common_subs off
#pragma force_active on
// draws the frame of the roster with the convoy: the box, a line below the units and the word for the convoy, grey while there is no
// convoy or it is full
extern "C" void RosterConvoyDrawFrame(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER) {
  s16 WIDTH;
  s32 X;
  s16 Y;
  s16 LENGTH;
  u8 CLOSED;
  s16 OFFSET;
  s32 COLOR;
  GXColor LINE;

  WINDOW->V2(OWNER);
  RosterFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xFF, 0x10);
  WINDOW->V3(OWNER);
  WIDTH = WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT;
  Y = WINDOW->CLIENT_BOTTOM - (s32)(s64)(WINDOW->CLIENT_TOP);
  X = (s32)(s64)(WINDOW->MARGIN_X);
  LENGTH = WIDTH - X * 2;
  LINE.r = 0xFF;
  LINE.g = 0xFF;
  LINE.b = 0xFF;
  LINE.a = 0x33;
  LineDraw((s16)X, Y, (s16)(X + LENGTH), Y, 0x10, &LINE);
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
  { s16 HEIGHT = WINDOW->ROW_HEIGHT + 0; OFFSET = (HEIGHT - TextLineHeight(-1, (1.0f))) >> 1; }
  CLOSED = 0;
  if (!BMHasConvoy(&lbl_8033A708) || ConvoyFindFree(CONVOY_ITEMS) < 0) {
    CLOSED = 1;
  }
  COLOR = TEXT_YELLOW;
  if (CLOSED) {
    COLOR = TEXT_GREY;
  }
  TextQueue(X, (s32)(s64)(Y + OFFSET), COLOR, "#E%s", MessageGet("MMM_YUSO"));
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterConvoyCursorPosition */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
struct Point : Pt8014071C {
  Point(s16 LEFT, s16 TOP) {
    X = LEFT;
    Y = TOP;
  }
  Point() {
    X = 0;
    Y = 0;
  }
  const s16 &getX() const { return X; }
  const s16 &getY() const { return Y; }
};

static inline s16 selected_row(const Ctor8016A5D8 *WINDOW) {
  return (s16)((s16)(WINDOW->SELECTED / WINDOW->COLUMNS) - WINDOW->TOP_ROW);
}
static inline s32 row_y(s16 ROW, const Ctor8016A5D8 *WINDOW) {
  s32 Y = ROW;
  Y = WINDOW->ROW_HEIGHT * Y;
  return Y;
}

#pragma push
#pragma force_active on
extern "C" {
// where the help window points to on the screen, the unit the hand is on or the convoy row
void RosterConvoyCursorPosition(Pos__10 *OUT, const Ctor8016A5D8 *WINDOW) {
  Pt8014071C CONVOY_ON_SCREEN;
  Pt8014071C CONVOY;
  Pt8014071C UNIT;
  Pt8014071C UNIT_ON_SCREEN;
  s16 X;
  s16 Y;

  if (WINDOW->SELECTED != ROSTER_CONVOY) {
    s16 LEFT = WINDOW->column_width();
    LEFT = LEFT * (s16)(WINDOW->SELECTED % WINDOW->COLUMNS) - -WINDOW->MARGIN_X;
    s32 TOP = row_y(selected_row(WINDOW), WINDOW);
    TOP += WINDOW->MARGIN_Y;
    UNIT.X = LEFT;
    UNIT.Y = TOP;
    *OUT = *WindowToScreen(window_record(WINDOW), &UNIT_ON_SCREEN, &UNIT);
    return;
  }
  X = WINDOW->MARGIN_X;
  Y = WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP;
  CONVOY.X = X;
  CONVOY.Y = Y;
  *OUT = *WindowToScreen(window_record(WINDOW), &CONVOY_ON_SCREEN, &CONVOY);
}
#pragma force_active off
}
#pragma pop
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterOutfitDrawCursor */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
#pragma use_lmw_stmw on
static inline void draw_cursor(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER, s16 WIDTH, s16 X, s16 &Y) {
  s16 HEIGHT;
  u8 HAS_INPUT;
  HEIGHT = WINDOW->ROW_HEIGHT;
  Y = HEIGHT * (s16)((s16)(WINDOW->SELECTED / WINDOW->COLUMNS) - WINDOW->TOP_ROW) - -WINDOW->MARGIN_Y;
  if (WINDOW->CURSOR_X < 0 || WINDOW->CURSOR_Y < 0) {
    WINDOW->CURSOR_X = X;
    WINDOW->CURSOR_Y = Y;
  } else {
    WINDOW->CURSOR_X = (WINDOW->CURSOR_X + X + 1) >> 1;
    WINDOW->CURSOR_Y = (WINDOW->CURSOR_Y + Y + 1) >> 1;
  }
  if (WINDOW->SHOW_CURSOR != 0 && WINDOW->ENTRIES.COUNT != 0) {
    // 50 nearer while it has the input, over the windows beside it
    HAS_INPUT = has_input(OWNER, WINDOW);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(HAS_INPUT ? K_MINUS_52 : (-2.0f));
    Gfx2DStateEnd();
    { s16 T = WINDOW->ROW_HEIGHT + 0; DrawMovingHand(WINDOW->CURSOR_X, WINDOW->CURSOR_Y + text_offset(T), HAS_INPUT); }
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(HAS_INPUT ? K_53 : (3.0f));
    Gfx2DStateEnd();
    WINDOW->draw_row_panel(X - WINDOW->MARGIN_X, Y, WIDTH, HEIGHT, HAS_INPUT);
  }
  WINDOW->draw_marked(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

#pragma force_active on
extern "C" {
// draws the hand of the roster with the thinner frame
void RosterOutfitDrawCursor(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER) {
  s16 WIDTH;
  s16 X;
  s16 Y;
  s32 ROW;

  WINDOW->V3(OWNER);
  WIDTH = WINDOW->column_width();
  ROW = WINDOW->SELECTED / WINDOW->COLUMNS;
  X = WIDTH * (s16)(WINDOW->SELECTED - ROW * WINDOW->COLUMNS) - -WINDOW->MARGIN_X;
  draw_cursor(WINDOW, OWNER, WIDTH, X, Y);
}
#pragma force_active off
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterOutfitDrawFrame */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
#pragma force_active on
// draws the thinner frame, and brings the arrows 50 nearer with the hand
extern "C" void RosterOutfitDrawFrame(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER) {
  u8 HAS_INPUT;

  WINDOW->V2(OWNER);
  OutfitRosterFrameDraw(0, 0, (s16)(WINDOW->RIGHT - WINDOW->LEFT), (s16)(WINDOW->BOTTOM - WINDOW->TOP), 0xFF, 0x10);
  HAS_INPUT = has_input(OWNER, WINDOW);
  WINDOW->UP_ARROW.DEPTH = HAS_INPUT ? (-50.0f) : (0.0f);
  WINDOW->DOWN_ARROW.DEPTH = HAS_INPUT ? (-50.0f) : (0.0f);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterInput */
#pragma push
PORT_C_END
#pragma cplusplus on

#include "game/vslots.h"

#pragma force_active on
// the input of the roster, its cursor
extern "C" void RosterInput(Ctor8016A5D8 *WINDOW) {
  WINDOW->V6();
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file RosterMoveCursor */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active off

#ifdef __MWERKS__
#pragma always_inline on
#endif
// left and right within a row, up and down through the rows with a slide where the next one isn't shown yet. a fresh press goes
// round at the ends, a held one stops there
static inline void step(Ctor8016A5D8 *WINDOW, s16 COLUMNS, s16 COUNT, s16 ROW, s16 ROWS, s16 COLUMN, s16 SHOWN, s16 BEFORE) {
  s32 IN_ROW;
  s32 LAST_TOP;
  s32 PRESSED;
  s32 REPEATED;
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  REPEATED = PLAYER_PAD->trig;
  if (COLUMNS > 1) {
    IN_ROW = COUNT - ROW * COLUMNS;
    if (IN_ROW > COLUMNS) {
      IN_ROW = COLUMNS;
    }
    if (REPEATED & PAD_ANY_LEFT) {
      if (COLUMN > 0) {
        WINDOW->SELECTED--;
      } else if (REPEATED == PRESSED) {
        WINDOW->SELECTED += IN_ROW - 1;
      }
    } else if (REPEATED & PAD_ANY_RIGHT) {
      if (COLUMN < IN_ROW - 1) {
        WINDOW->SELECTED++;
      } else if (REPEATED == PRESSED) {
        WINDOW->SELECTED -= IN_ROW - 1;
      }
    }
  }
  if ((s16) WINDOW->SLIDE == 0) {
    if (REPEATED & PAD_ANY_UP) {
      if (ROW == 0) {
        if (REPEATED == PRESSED) {
          WINDOW->SELECTED += (ROWS - 1) * COLUMNS;
          LAST_TOP = ROWS - SHOWN;
          WINDOW->TOP_ROW = LAST_TOP > 0 ? LAST_TOP : 0;
          if (WINDOW->SELECTED > COUNT - 1) {
            WINDOW->SELECTED = COUNT - 1;
          }
        }
      } else {
        WINDOW->SELECTED -= COLUMNS;
        // the first row shown is above the hand, unless it is the first of all
        if (WINDOW->SELECTED > COLUMNS - 1) {
          if ((s16) (WINDOW->SELECTED / COLUMNS) - WINDOW->TOP_ROW == 0) {
            WINDOW->TOP_ROW--;
            WINDOW->SLIDE = -WINDOW->ROW_HEIGHT;
          }
        }
      }
      if (BEFORE != WINDOW->SELECTED) {
        WINDOW->UP_ARROW.JUMP_TICK = 1;
        WINDOW->UP_ARROW.JUMPS = 1;
      }
    } else if (REPEATED & PAD_ANY_DOWN) {
      if (ROW == ROWS - 1) {
        if (REPEATED == PRESSED) {
          WINDOW->SELECTED -= (ROWS - 1) * COLUMNS;
          WINDOW->TOP_ROW = 0;
        }
      } else {
        WINDOW->SELECTED += COLUMNS;
        if (WINDOW->SELECTED > COUNT - 1) {
          WINDOW->SELECTED = COUNT - 1;
        }
        // and the last one shown below it, unless it is the last of all
        if ((s16) (WINDOW->SELECTED / COLUMNS) < ROWS - 1) {
          if (SHOWN - 1 == (s16) (WINDOW->SELECTED / COLUMNS) - WINDOW->TOP_ROW) {
            WINDOW->TOP_ROW++;
            WINDOW->SLIDE = WINDOW->ROW_HEIGHT;
          }
        }
      }
      if (BEFORE != WINDOW->SELECTED) {
        WINDOW->DOWN_ARROW.JUMP_TICK = 1;
        WINDOW->DOWN_ARROW.JUMPS = 1;
      }
    }
  }
}

static inline u8 event_has_input(void) {
  u8 HAS = 0;
  if ((lbl_803753B0 & 0x10) && !(lbl_803753B0 & 0x20)) HAS = 1;
  return HAS;
}

#ifdef __MWERKS__
static inline s32 columns_of(const Ctor8016A5D8 *WINDOW) { return WINDOW->COLUMNS; }
static inline s16 top_row(const Ctor8016A5D8 *WINDOW) { return WINDOW->TOP_ROW; }
static inline s16 height_of(const Ctor8016A5D8 *WINDOW) { return WINDOW->ROW_HEIGHT; }

#pragma opt_lifetimes off
#pragma force_active on
// moves the hand of the roster, and the scroll bar with it
extern "C" void RosterMoveCursor(Ctor8016A5D8 *WINDOW) {
  s16 SHOWN;
  s16 COLUMNS;
  s16 COUNT;
  s16 ROWS;
  s16 COLUMN;
  s16 ROW;
  s32 SELECTED;
  u8 BLOCKED;

  SHOWN = WINDOW->visible_rows();
  COLUMNS = columns_of(WINDOW);
  COUNT = WINDOW->ENTRIES.COUNT;
  ROWS = (COUNT + (COLUMNS - 1)) / COLUMNS;
  if (SHOWN > ROWS) {
    SHOWN = ROWS;
  }
  s32 QUOTIENT;
  SELECTED = selected_entry(WINDOW);
  QUOTIENT = SELECTED / COLUMNS;
  ROW = QUOTIENT;
  COLUMN = SELECTED - QUOTIENT * COLUMNS;

  BLOCKED = event_has_input();
  if (BLOCKED == 0) {
    SELECTED = WINDOW->SELECTED;
    step(WINDOW, COLUMNS, COUNT, ROW, ROWS, COLUMN, SHOWN, SELECTED);
    if (SELECTED != WINDOW->SELECTED) {
      SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
    }
  }
  ScrollBarMove(WINDOW->SCROLLBAR, top_row(WINDOW) * height_of(WINDOW) - (s32) WINDOW->SLIDE);
}
#endif
#pragma pop
PORT_C_BEGIN

#ifndef __MWERKS__
PORT_C_END
PORT_C_ENTRY s32 UnitHasTalkDue(void *UNIT);

SupportUnitWindow::SupportUnitWindow(s32 X, s32 Y, s32 HEIGHT, s32 LAYER)
  : Ctor8016A5D8(X, Y, HEIGHT, LAYER) {
  V8();
}

void SupportUnitWindow::V8() {
  MARGIN_Y += 8;
  UP_ARROW.set_position(((s16)(CLIENT_RIGHT - CLIENT_LEFT) >> 1) - 0x20, 0, 0);
  DOWN_ARROW.set_position(((s16)(CLIENT_RIGHT - CLIENT_LEFT) >> 1) - 0x20, CLIENT_BOTTOM - CLIENT_TOP, 0);
  if (SCROLLBAR != NULL) {
    SCROLLBAR->STYLE = 0;
    SCROLLBAR->LEFT -= 0x20;
    SCROLLBAR->RIGHT -= 0x20;
  }
}

s16 SupportUnitWindow::visible_rows() const {
  return ((s16)(CLIENT_BOTTOM - CLIENT_TOP) - MARGIN_Y * 2) / ROW_HEIGHT;
}

CtorSize SupportUnitWindow::position() const {
  const CtorSize POSITION = {(s16)(column_width() * (SELECTED % COLUMNS) + MARGIN_X),
    (s16)(ROW_HEIGHT * (SELECTED / COLUMNS - TOP_ROW) + MARGIN_Y)};
  return client_position(POSITION);
}

bool SupportUnitWindow::eligible(Unit802BB9C4 *UNIT) const { return UnitHasTalkDue(UNIT) != 0; }

// ends the roster with a unit, and makes a node for its map model
void Ctor8016A5D8::append(Unit802BB9C4 *UNIT) {
  ModelMenuEntry *ENTRY = new ModelMenuEntry();
  if (ENTRY == NULL) return;
  ENTRY->UNIT = UNIT;
  ENTRY->MODEL = GActorCreate();
  if (ENTRY->MODEL != NULL) {
    ENTRY->MODEL->parent = &UNIT->SPR.NODE;
    ENTRY->MODEL->flags |= 0x50028400;
    ENTRY->MODEL->ANIMATION = AnimLoad(UnitGetAnimPath(UNIT, 0));
    port_gnode_prepare(ENTRY->MODEL);
  }

  Link *END = &ENTRIES.END;
  ENTRY->LINKS.PREV = END->PREV;
  ENTRY->LINKS.NEXT = END;
  END->PREV->NEXT = &ENTRY->LINKS;
  END->PREV = &ENTRY->LINKS;
  ENTRIES.COUNT++;
}

void Ctor8016A5D8::append_group(s32 GROUP) {
  for (Unit802BB9C4 *UNIT = static_cast<Unit802BB9C4 *>(lbl_802D4744[GROUP].first);
       UNIT != NULL; UNIT = UNIT->NEXT) {
    append(UNIT);
  }
}

Unit802BB9C4 *Ctor8016A5D8::selected_unit() const {
  if (SELECTED < 0 || (u32)SELECTED >= ENTRIES.COUNT) return NULL;
  const Link *NODE = ENTRIES.END.NEXT;
  for (s16 i = 0; i < SELECTED; i++) NODE = NODE->NEXT;
  return ModelMenuEntry::from_link(NODE)->UNIT;
}

PORT_C_ENTRY Unit802BB9C4 *RosterSelectedUnit(const Ctor8016A5D8 *WINDOW) {
  return WINDOW->selected_unit();
}

PORT_C_ENTRY void RosterSelectUnit(Ctor8016A5D8 *WINDOW, const Unit802BB9C4 *UNIT) {
  WINDOW->select_unit(UNIT);
}

void Ctor8016A5D8::select_unit(const Unit802BB9C4 *UNIT) {
  Ctor8016A5D8 *WINDOW = this;
  const Link *END = &WINDOW->ENTRIES.END;
  const s16 COUNT = WINDOW->ENTRIES.COUNT;
  const s16 COLUMNS = WINDOW->COLUMNS;
  const s16 ALL_ROWS = (COUNT + COLUMNS - 1) / COLUMNS;
  const s16 ROWS = WINDOW->visible_rows();
  const s16 SHOWN = ROWS < ALL_ROWS ? ROWS : ALL_ROWS;
  s16 INDEX = 0;
  const Link *NODE = END->NEXT;
  while (NODE != END && ModelMenuEntry::from_link(NODE)->UNIT != UNIT) {
    NODE = NODE->NEXT;
    INDEX++;
  }
  if (NODE == END || INDEX == WINDOW->SELECTED) return;
  while (INDEX < WINDOW->SELECTED) {
    WINDOW->SELECTED--;
    if (WINDOW->SELECTED >= COLUMNS && WINDOW->SELECTED / COLUMNS == WINDOW->TOP_ROW) WINDOW->TOP_ROW--;
  }
  while (INDEX > WINDOW->SELECTED) {
    WINDOW->SELECTED++;
    const s16 ROW = WINDOW->SELECTED / COLUMNS;
    if (ROW < ALL_ROWS - 1 && ROW - WINDOW->TOP_ROW == SHOWN - 1) WINDOW->TOP_ROW++;
  }
  WINDOW->CURSOR_X = -1;
  WINDOW->CURSOR_Y = -1;
}

// RosterMoveCursor, the cursor of the roster
void Ctor8016A5D8::V6() {
  s16 ROWS = visible_rows();
  const s16 PER_ROW = COLUMNS;
  const s16 COUNT = ENTRIES.COUNT;
  const s16 ALL_ROWS = (COUNT + (PER_ROW - 1)) / PER_ROW;
  if (ROWS > ALL_ROWS) ROWS = ALL_ROWS;
  if (!event_has_input()) {
    const s16 BEFORE = SELECTED;
    step(this, PER_ROW, COUNT, BEFORE / PER_ROW, ALL_ROWS, BEFORE % PER_ROW, ROWS, BEFORE);
    if (BEFORE != SELECTED) SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
  }
  if (SCROLLBAR != NULL) SCROLLBAR->move(TOP_ROW * ROW_HEIGHT - (s32)SLIDE);
}

// RosterInput
void Ctor8016A5D8::V7(BasesListProc *) { V6(); }

// RosterConvoyMoveCursor, the cursor of the roster with the convoy row below it
void V8029BAD0::V6() {
  s16 SHOWN = visible_rows();
  const s16 PER_ROW = COLUMNS;
  const s16 ALL_ROWS = (PER_ROW - 1 + (s16)ENTRIES.COUNT) / PER_ROW;
  if (SHOWN > ALL_ROWS) SHOWN = ALL_ROWS;
  const s16 BEFORE = SELECTED;
  const s16 ROW = BEFORE / PER_ROW;
  if (!event_has_input()) {
    const Pad802F9918 &PAD = *PLAYER_PAD;
    const u32 PRESSED = PAD.held & (PAD.prev ^ PAD.held);
    const u32 REPEATED = PAD.trig;
    bool MOVED = true;
    if (BEFORE == ROSTER_CONVOY) {
      if (PRESSED & PAD_ANY_UP) {
        SELECTED = (ALL_ROWS - 1) * PER_ROW;
      } else if (PRESSED & PAD_ANY_DOWN) {
        SELECTED = 0;
        TOP_ROW = 0;
      }
    } else if (ROW == ALL_ROWS - 1 && (REPEATED & PAD_ANY_DOWN)) {
      SELECTED = ROSTER_CONVOY;
    } else if (ROW == 0 && (PRESSED & PAD_ANY_UP)) {
      TOP_ROW = ALL_ROWS - SHOWN;
      SELECTED = ROSTER_CONVOY;
    } else {
      MOVED = false;
    }
    if (MOVED) {
      if (BEFORE != SELECTED) SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
      return;
    }
  }
  Ctor8016A5D8::V6();
}

PORT_C_BEGIN
#endif

/* tu file RosterDrawMarked */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
#pragma use_lmw_stmw on
struct HeightState {
  s16 STEP;
  s32 HEIGHT;
  HeightState(Ctor8016A5D8 *WINDOW) {
    STEP = WINDOW->ROW_HEIGHT + 0;
    HEIGHT = WINDOW->ROW_HEIGHT;
  }
};

#pragma opt_lifetimes off
#pragma force_active on
extern "C" {
// draws the hand that stays on the first pick of a trade, half transparent and only while its row is in the content
void RosterDrawMarked(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER) {
  int DRAWN_SLIDE;
  s32 TEXT_Y;
  s32 Y;
  s16 OFFSET;
  s32 WIDTH;
  s16 X;

  if (WINDOW->SHOW_MARKED != 0) {
    WINDOW->V3(OWNER);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_0_5);
    Gfx2DStateEnd();
    WIDTH = ((MarkedListWords *)WINDOW)->column_width();
    HeightState HEIGHT_STATE(WINDOW);
    s32 LEFT = WIDTH * (s16)(WINDOW->MARKED % WINDOW->COLUMNS);
    X = LEFT + WINDOW->MARGIN_X;
    s32 TOP = HEIGHT_STATE.STEP * (s16)((s16)(WINDOW->MARKED / WINDOW->COLUMNS) - WINDOW->TOP_ROW);
    Y = (s16)(TOP + WINDOW->MARGIN_Y);
    {
    s32 TEMP = HEIGHT_STATE.STEP;
    OFFSET = (TEMP - TextLineHeight(-1, (1.0f))) >> 1;
    }
    DRAWN_SLIDE = WINDOW->DRAWN_SLIDE;
    TEXT_Y = OFFSET + DRAWN_SLIDE;
    TEXT_Y = Y + TEXT_Y;
    if (TEXT_Y >= WINDOW->MARGIN_Y) {
      Y = Y + DRAWN_SLIDE;
      if ((s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP) - WINDOW->MARGIN_Y >= HEIGHT_STATE.STEP + Y - OFFSET) {
        Gfx2DStateBegin();
        Gfx2DStateBrightness(0x40);
        Gfx2DStateEnd();
        DrawMovingHand(X, TEXT_Y, 0);
        Gfx2DStateBegin();
        Gfx2DStateMoveDepth(K_2);
        Gfx2DStateEnd();
        ((MarkedListWords *)WINDOW)->draw_row_panel(X - WINDOW->MARGIN_X, Y, WIDTH, HEIGHT_STATE.HEIGHT, 0);
      }
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterDrawCursor */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
#pragma use_lmw_stmw on
static inline void draw_plain_cursor(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER, s16 WIDTH, s16 X, s16 &Y) {
  s16 HEIGHT;
  u8 HAS_INPUT;
  HEIGHT = WINDOW->ROW_HEIGHT;
  Y = HEIGHT * (s16)((s16)(WINDOW->SELECTED / WINDOW->COLUMNS) - WINDOW->TOP_ROW) - -WINDOW->MARGIN_Y;
  if (WINDOW->CURSOR_X < 0 || WINDOW->CURSOR_Y < 0) {
    WINDOW->CURSOR_X = X;
    WINDOW->CURSOR_Y = Y;
  } else {
    WINDOW->CURSOR_X = (WINDOW->CURSOR_X + X + 1) >> 1;
    WINDOW->CURSOR_Y = (WINDOW->CURSOR_Y + Y + 1) >> 1;
  }
  if (WINDOW->SHOW_CURSOR != 0 && WINDOW->ENTRIES.COUNT != 0) {
    HAS_INPUT = has_input(OWNER, WINDOW);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-2.0f));
    Gfx2DStateEnd();
    { s16 T = WINDOW->ROW_HEIGHT + 0; DrawMovingHand(WINDOW->CURSOR_X, WINDOW->CURSOR_Y + text_offset(T), HAS_INPUT); }
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(3.0f);
    Gfx2DStateEnd();
    WINDOW->draw_row_panel(X - WINDOW->MARGIN_X, Y, WIDTH, HEIGHT, HAS_INPUT);
  }
  WINDOW->draw_marked(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

#pragma push
#pragma force_active on
extern "C" {
// draws the hand of the roster, which goes half of the way to its unit in every frame, and the panel behind the unit
void RosterDrawCursor(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER) {
  s16 WIDTH;
  s16 X;
  s16 Y;
  s32 ROW;

  WINDOW->V3(OWNER);
  WIDTH = WINDOW->column_width();
  ROW = WINDOW->SELECTED / WINDOW->COLUMNS;
  X = WIDTH * (s16)(WINDOW->SELECTED - ROW * WINDOW->COLUMNS) - -WINDOW->MARGIN_X;
  draw_plain_cursor(WINDOW, OWNER, WIDTH, X, Y);
}
#pragma force_active off
}
#pragma pop
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterDraw */
#pragma push
#pragma use_lmw_stmw on
PORT_C_END
#pragma cplusplus on
#pragma force_active off

#ifdef __MWERKS__
// what draws a child of the window
struct Child {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4(BasesListProc *OWNER);
};
typedef void (Child::*DrawMethod)(BasesListProc *);
struct DrawChild {
  void (Child::*METHOD)(BasesListProc *);
  BasesListProc *OWNER;
  DrawChild(const DrawMethod &DRAW, BasesListProc *ARGUMENT) : METHOD(DRAW), OWNER(ARGUMENT) {}
  void operator()(Child *CHILD) { (CHILD->*METHOD)(OWNER); }
};
struct ChildNode : Link { Child *CHILD; };

extern "C" {
extern void (Child::* const lbl_8029BA70)(BasesListProc *);

static inline void set_corners(Pt8014071C *START, Pt8014071C *END, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  START->X = LEFT;
  START->Y = TOP;
  END->X = RIGHT;
  END->Y = BOTTOM;
}

static inline s32 sign(s16 VALUE) {
  if (VALUE < 0) {
    return -1;
  }
  return VALUE > 0;
}

template<class Action> static inline Action each(Link *FIRST, Link *LAST, Action ACTION) {
  for (; FIRST != LAST; FIRST = FIRST->NEXT) {
    ACTION(static_cast<ChildNode *>(FIRST)->CHILD);
  }
  return ACTION;
}

struct UnitCell {
  Point POSITION;
  Unit802BB9C4 *UNIT;
  UnitCell(const UnitEntry &ENTRY, s16 X, s16 Y) : POSITION(X, Y), UNIT(ENTRY.UNIT) {}
};

static inline void draw_cell(Ctor8016A5D8 *WINDOW, const Point &POSITION, Unit802BB9C4 *UNIT) {
  WINDOW->draw_unit(POSITION.getX(), POSITION.getY(), -1, UNIT, WINDOW->can_pick(UNIT));
}

static inline s32 row_limit(s32 SHOWN, s16 DIRECTION) {
  if (DIRECTION < 0) { return SHOWN + 1; }
  return SHOWN;
}
}

#pragma opt_propagation off
extern "C" {
struct EntryIterator {
  Link *NODE;
  EntryIterator(Link *FIRST) : NODE(FIRST) {}
  EntryIterator &operator++() { NODE = NODE->NEXT; return *this; }
  EntryIterator &operator--() { NODE = NODE->PREV; return *this; }
  const UnitEntry &operator*() const { return *static_cast<UnitEntry *>(NODE); }
};

// where the cells are, X and Y without the margins
struct UnitGrid {
  s32 X, Y;
  Point PITCH;
  s16 SLIDE;
  UnitGrid(const s16 &WIDTH, const s32 &HEIGHT, const s16 &OFFSET) : X(0), Y(0), SLIDE(OFFSET) { PITCH.X = WIDTH; PITCH.Y = HEIGHT; }
  void seek(s16 ROW) { Y = ROW * PITCH.getY(); }
  void begin_row() { X = 0; }
  void next_column() { X += PITCH.getX(); }
  void next_row() { Y += PITCH.getY(); }
  s32 cell_x(s16 MARGIN) const { return X + MARGIN; }
  s32 row_top(s16 MARGIN) const { return Y + MARGIN; }
  s32 cell_y(s16 MARGIN) const { return SLIDE + row_top(MARGIN); }
};

// the arrows that say there is more, and the scroll bar
static inline void draw_arrows(Ctor8016A5D8 *WINDOW, s32 COLUMNS, s32 SHOWN, s32 HEIGHT, s32 SLIDE) {
    s16 ROWS;
    s16 TOP_ROW;
    s32 LAST_TOP;
    ROWS = (COLUMNS - 1 + WINDOW->ENTRIES.COUNT) / COLUMNS;
    WINDOW->UP_ARROW.SHOWN = WINDOW->TOP_ROW > 0;
    TOP_ROW = top_row(WINDOW);
    LAST_TOP = ROWS - WINDOW->visible_rows();
    WINDOW->DOWN_ARROW.SHOWN = TOP_ROW < LAST_TOP;
    WINDOW->UP_ARROW.draw_arrow(0x10);
    WINDOW->DOWN_ARROW.draw_arrow(0x10);
    WINDOW->SCROLLBAR->set((s16)HEIGHT * ((COLUMNS - 1 + WINDOW->ENTRIES.COUNT) / COLUMNS), SHOWN * (s16)HEIGHT, (s16)HEIGHT * WINDOW->TOP_ROW - SLIDE);
}
static inline s32 first_shown(const Ctor8016A5D8 *WINDOW) { return top_row(WINDOW) * WINDOW->COLUMNS; }
}

#pragma push
#pragma force_active on
extern "C" {
// draws the roster: the frame, the units in rows, the arrows and the scroll bar. a row takes four frames to slide away
void RosterDraw(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER) {
  s16 SHOWN;
  s16 INDEX;
  s16 COLUMNS;
  s16 ROW;
  s16 i;
  s16 SLIDE;
  s16 WIDTH;
  s16 DIRECTION;
  s16 LIMIT;
  s16 Y;
  s16 COLUMN;
  s16 X;
  s32 HEIGHT;
  f32 LEFT_TO_GO;

  WINDOW->draw_frame(OWNER);
  WINDOW->V3(OWNER);
  set_corners(&WINDOW->CLIP_START, &WINDOW->CLIP_END, 0, 0, WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_START, &WINDOW->CLIP_START);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_END, &WINDOW->CLIP_END);
  Gfx2DStateBegin();
  Gfx2DStateSetCall((Gfx2DStateCall)Gfx2DCallSetClip, &WINDOW->CLIP_START);
  Gfx2DStateEnd();
  COLUMNS = columns_of(WINDOW);
  SHOWN = WINDOW->visible_rows();
  INDEX = first_shown(WINDOW);
  WIDTH = WINDOW->column_width();
  HEIGHT = height_of(WINDOW);
  SLIDE = WINDOW->DRAWN_SLIDE = WINDOW->SLIDE;
  LEFT_TO_GO = WINDOW->SLIDE;
  if (LEFT_TO_GO < (0.0f)) {
    f32 NEXT = (f32)WINDOW->ROW_HEIGHT * K_0_25 + LEFT_TO_GO;
    WINDOW->SLIDE = NEXT;
    if (NEXT >= -__float_epsilon[0]) {
      WINDOW->SLIDE = (0.0f);
    }
  } else if (LEFT_TO_GO > (0.0f)) {
    f32 NEXT = LEFT_TO_GO - (f32)WINDOW->ROW_HEIGHT * K_0_25;
    WINDOW->SLIDE = NEXT;
    if (NEXT <= __float_epsilon[0]) {
      WINDOW->SLIDE = (0.0f);
    }
  }
  // a slide shows a part of one more row, above the first one or below the last
  DIRECTION = sign(SLIDE);
  if (DIRECTION > 0 && INDEX - COLUMNS >= 0) {
    INDEX -= COLUMNS;
  }
  EntryIterator ENTRY(WINDOW->ENTRIES.END.NEXT);
  i = INDEX;
  if (i >= 0) {
    while (i > 0) {
      ++ENTRY;
      i--;
    }
  } else {
    while (i < 0) {
      --ENTRY;
      i++;
    }
  }
  ROW = -(DIRECTION > 0);
  LIMIT = row_limit(SHOWN, DIRECTION);
  UnitGrid GRID(WIDTH, HEIGHT, SLIDE);
  GRID.seek(ROW);
  for (; ROW < LIMIT; ROW++, GRID.next_row()) {
    Y = GRID.cell_y(WINDOW->MARGIN_Y);
    for (COLUMN = 0, GRID.begin_row(); COLUMN < COLUMNS; COLUMN++, INDEX++, GRID.next_column()) {
      if ((u32)INDEX >= WINDOW->ENTRIES.COUNT) {
        goto GRID_DONE;
      }
      X = GRID.cell_x(WINDOW->MARGIN_X);
      UnitCell CELL(*ENTRY, X, Y);
      draw_cell(WINDOW, CELL.POSITION, CELL.UNIT);
      ++ENTRY;
    }
  }
GRID_DONE:
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-2.0f));
  Gfx2DStateEnd();
  draw_arrows(WINDOW, COLUMNS, SHOWN, GRID.PITCH.getY(), GRID.SLIDE);
  {
    DrawChild DRAW(lbl_8029BA70, OWNER);
    Link *END = &((LinkList *)WINDOW->F3C)->END;
    each(END->NEXT, END, DRAW);
  }
}
#pragma force_active off
}

#else
PORT_C_ENTRY void RosterDrawRowPanel(void *WINDOW, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 HAS_INPUT);

// the pad works on this window, the last one of its owner
static bool list_has_input(const BasesListProc *OWNER, const V8029C298 *WINDOW) {
  // the owner is a view of the process, and the nodes of its list hold windows
  const Proc802B0BB8 *PROCESS = reinterpret_cast<const Proc802B0BB8 *>(OWNER);
  return PROCESS != NULL && !PROCESS->HOLD && !PROCESS->FREEZE &&
    OWNER->W.LIST.COUNT != 0 && reinterpret_cast<const LinkPtr *>(OWNER->W.LIST.END.PREV)->VAL == WINDOW;
}

void Ctor8016A5D8::draw_panel(BasesListProc *OWNER) {
  V2(OWNER);
  RosterFrameDraw(0, 0, RIGHT - LEFT, BOTTOM - TOP, 0xFF, 0x10);
}

void Ctor8016A5D8::draw_rows(BasesListProc *OWNER) {
  draw_panel(OWNER);
  V3(OWNER);
  const CtorSize CORNER = client_position(CtorSize{0, 0});
  const CtorSize END = client_position(CtorSize{(s16)(CLIENT_RIGHT - CLIENT_LEFT), (s16)(CLIENT_BOTTOM - CLIENT_TOP)});
  CLIP = Rect16{CORNER.x, CORNER.y, END.x, END.y};
  Gfx2DStateBegin();
  port_gfx2d_clip(&CLIP);
  Gfx2DStateEnd();

  const s16 SHOWN = visible_rows();
  const s16 WIDTH = column_width();
  DRAWN_SLIDE = (s16)SLIDE;
  if (SLIDE < 0.0f) {
    SLIDE += ROW_HEIGHT * K_0_25;
    if (SLIDE >= -__float_epsilon[0]) SLIDE = 0.0f;
  } else if (SLIDE > 0.0f) {
    SLIDE -= ROW_HEIGHT * K_0_25;
    if (SLIDE <= __float_epsilon[0]) SLIDE = 0.0f;
  }
  const s32 FIRST = (TOP_ROW - (DRAWN_SLIDE > 0 && TOP_ROW > 0)) * COLUMNS;
  const s32 ROW_START = -(DRAWN_SLIDE > 0);
  const s32 LAST = FIRST + (SHOWN + (DRAWN_SLIDE < 0) - ROW_START) * COLUMNS;
  const Link *LINK = ENTRIES.END.NEXT;
  for (s32 i = 0; i < FIRST && LINK != &ENTRIES.END; ++i) LINK = LINK->NEXT;
  for (s32 i = FIRST; i < LAST && LINK != &ENTRIES.END; ++i, LINK = LINK->NEXT) {
    Unit802BB9C4 *UNIT = ModelMenuEntry::from_link(LINK)->UNIT;
    const s16 X = MARGIN_X + WIDTH * (i % COLUMNS);
    const s16 Y = MARGIN_Y + DRAWN_SLIDE + ROW_HEIGHT * ((i - FIRST) / COLUMNS + ROW_START);
    const bool ACTIVE = (ALLOWS == NULL || ALLOWS(UNIT, ALLOWS_ARGUMENT) != 0) && (UNIT->FLAGS & UNIT_NOT_SHOWN) != UNIT_NOT_SHOWN;
    Gfx2DStateBegin();
    Gfx2DStateTexture(NULL, DRAW_FLAGS | 0x13);
    Gfx2DStateEnd();
    TextQueue(X, Y + ((ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1), ACTIVE, "#E%s", PersonGetName(UNIT->PERSON));
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_1_8);
    Gfx2DStateEnd();
    BraceDraw(X - 6, Y + (ROW_HEIGHT >> 1), WIDTH - MARGIN_X * 2 + 6, 0xFF, 0x10);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_1_8);
    Gfx2DStateEnd();
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-2.0f);
  Gfx2DStateEnd();
  const s16 ROWS = (ENTRIES.COUNT + COLUMNS - 1) / COLUMNS;
  UP_ARROW.SHOWN = TOP_ROW > 0;
  DOWN_ARROW.SHOWN = TOP_ROW < ROWS - SHOWN;
  UP_ARROW.draw_arrow(0x10, false);
  DOWN_ARROW.draw_arrow(0x10, false);
  if (SCROLLBAR != NULL) SCROLLBAR->set_range(ROW_HEIGHT * ROWS, ROW_HEIGHT * SHOWN, TOP_ROW * ROW_HEIGHT - DRAWN_SLIDE);
  port_apply_window_action(ELEMENTS, WindowDrawAction(OWNER));
}

void Ctor8016A5D8::V4(BasesListProc *OWNER) {
  draw_rows(OWNER);
}

void SupportUnitWindow::V4(BasesListProc *OWNER) {
  const s16 BEFORE = CLIENT_LEFT;
  CLIENT_LEFT += 0x20;
  draw_rows(OWNER);
  CLIENT_LEFT = BEFORE;
  V3(OWNER);

  Mtx MODEL;
  Mtx ROTATION;
  PSMTXRotRad(ROTATION, 'y', -0.52359879f);
  PSMTXRotRad(MODEL, 'x', 3.66519141f);
  PSMTXConcat(MODEL, ROTATION, MODEL);
  PSMTXScaleApply(MODEL, MODEL, 2.5f, 2.5f, 2.5f);
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, DEPTH + 0.1f, 1.0f);
  Gfx2DStateTexture(NULL, 0x410);
  Gfx2DStateAlpha(0xFF);
  const s16 SCROLL = SLIDE;
  if (SCROLL != 0) {
    const CtorSize CORNER = client_position(CtorSize{0, 0});
    const CtorSize END = client_position(CtorSize{(s16)(CLIENT_RIGHT - CLIENT_LEFT), (s16)(CLIENT_BOTTOM - CLIENT_TOP)});
    CLIP = Rect16{CORNER.x, CORNER.y, END.x, END.y};
    port_gfx2d_clip(&CLIP);
  }
  Gfx2DStateEnd();
  Gfx2DBeginDraw(0xB);
  port_gfx2d_draw_action(port_gfx2d_8013BFCC, NULL);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-0.1f);
  Gfx2DStateEnd();
  const s32 FIRST = (TOP_ROW - (SCROLL > 0 && TOP_ROW > 0)) * COLUMNS;
  const s32 ROW_START = -(SCROLL > 0);
  const s32 LAST = FIRST + (visible_rows() + (SCROLL < 0) - ROW_START) * COLUMNS;
  const s16 WIDTH = column_width();
  const Link *END = &ENTRIES.END;
  Link *LINK = END->NEXT;
  s32 INDEX = 0;
  while (LINK != END && INDEX < FIRST) {
    LINK = LINK->NEXT;
    INDEX++;
  }
  for (; LINK != END && INDEX < LAST; LINK = LINK->NEXT, INDEX++) {
    const ModelMenuEntry *ENTRY = ModelMenuEntry::from_link(LINK);
    GNode *NODE = ENTRY->MODEL;
    if (NODE == NULL) continue;
    Vec OFFSET;
    UnitGetModelShift(ENTRY->UNIT, &OFFSET, 2.5f);
    const f32 X = LEFT + MARGIN_X + 0x10 + WIDTH * (INDEX % COLUMNS) + OFFSET.x;
    const f32 Y = TOP + MARGIN_Y + ROW_HEIGHT * ((INDEX - FIRST) / COLUMNS + ROW_START + 1) + SCROLL + OFFSET.y;
#ifdef PORT_AURORA
    PSMTXTransApply(MODEL, NODE->m10, X, Y, DEPTH);
#else
    PSMTXTransApply(MODEL[0], NODE->m10[0], X, Y, DEPTH);
#endif
    const u8 SHADE = eligible(ENTRY->UNIT) ? 0x80 : 0x40;
    ActorSetColor(NODE, SHADE, SHADE, SHADE);
    ActorSetAlpha(NODE, 0xFF);
    ActorSetOpaqueAlpha(NODE, 0xFF);
    ActorAdvance(NODE);
    ActorUpdate(NODE);
    Gfx2DBeginDraw(0xB);
    port_gfx2d_draw_action(port_gfx2d_80069E24, NODE);
    Gfx2DEndDraw();
  }
  UnitOutlinesDrawFlat(DEPTH - 1);
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}

void Ctor8016A5D8::draw_cursor(BasesListProc *OWNER, s16 X, s16 Y, s16 ROW_X, f32 FRONT_Z, f32 ROW_Z, s16 SHIFT, f32 Z_SHIFT) {
  V3(OWNER);
  if (Z_SHIFT != 0.0f) {
    f32 DEPTH[2];
    f32 *MATRIX = (f32 *)Gfx2DGetMatrix(DEPTH);
#ifdef PORT_AURORA
    Mtx *CURRENT = (Mtx *)MATRIX;
    PSMTXTransApply(*CURRENT, *CURRENT, 0.0f, 0.0f, Z_SHIFT);
#else
    PSMTXTransApply(MATRIX, MATRIX, 0.0f, 0.0f, Z_SHIFT);
#endif
  }
  if (CURSOR_X < 0 || CURSOR_Y < 0) {
    CURSOR_X = X;
    CURSOR_Y = Y;
  } else {
    CURSOR_X = (CURSOR_X + X + 1) >> 1;
    CURSOR_Y = (CURSOR_Y + Y + 1) >> 1;
  }
  if (SHOW_CURSOR && (ENTRIES.COUNT != 0 || SELECTED == ROSTER_CONVOY)) {
    const u8 HAS_INPUT = list_has_input(OWNER, this);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(HAS_INPUT ? FRONT_Z : -2.0f);
    Gfx2DStateEnd();
    DrawMovingHand(CURSOR_X + SHIFT, CURSOR_Y + ((ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1), HAS_INPUT);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(HAS_INPUT ? ROW_Z : 3.0f);
    Gfx2DStateEnd();
    RosterDrawRowPanel(this, ROW_X, Y, column_width(), ROW_HEIGHT, HAS_INPUT);
  }
  // RosterConvoyDrawCursor draws no hand on the first pick while the other one is on the convoy row
  if (SHOW_MARKED && MARKED >= 0 && SELECTED != ROSTER_CONVOY) {
    const s16 X = MARGIN_X + column_width() * (MARKED % COLUMNS);
    const s16 Y = MARGIN_Y + DRAWN_SLIDE + ROW_HEIGHT * (MARKED / COLUMNS - TOP_ROW);
    const s16 TEXT_Y = Y + ((ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1);
    if (TEXT_Y >= MARGIN_Y && CLIENT_BOTTOM - CLIENT_TOP - MARGIN_Y >= ROW_HEIGHT + Y - (TEXT_Y - Y)) {
      V3(OWNER);
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(K_MINUS_0_5);
      Gfx2DStateBrightness(0x40);
      Gfx2DStateEnd();
      DrawMovingHand(X, TEXT_Y, 0);
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(K_2);
      Gfx2DStateEnd();
      RosterDrawRowPanel(this, X - MARGIN_X, Y, column_width(), ROW_HEIGHT, 0);
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

void Ctor8016A5D8::V5(BasesListProc *OWNER) {
  const s16 X = column_width() * (SELECTED % COLUMNS);
  draw_cursor(OWNER, X + MARGIN_X, MARGIN_Y + ROW_HEIGHT * (SELECTED / COLUMNS - TOP_ROW), X, -2.0f, 3.0f);
}

// the hand is kept 0x20 left of where it is drawn and all of it is 50 nearer, as RosterSupportDrawCursor does
void SupportUnitWindow::V5(BasesListProc *OWNER) {
  const s16 X = column_width() * (SELECTED % COLUMNS);
  draw_cursor(OWNER, X + MARGIN_X - 0x20, MARGIN_Y + ROW_HEIGHT * (SELECTED / COLUMNS - TOP_ROW), X, -2.0f, 3.0f, 0x20, -50.0f);
}

void V8029BAD0::V5(BasesListProc *OWNER) {
  if (SELECTED == ROSTER_CONVOY) draw_cursor(OWNER, MARGIN_X, CLIENT_BOTTOM - CLIENT_TOP, 0, -2.0f, 3.0f);
  else Ctor8016A5D8::V5(OWNER);
}

void Ctor8017B9D0::V5(BasesListProc *OWNER) {
  const s16 X = column_width() * (SELECTED % COLUMNS);
  draw_cursor(OWNER, X + MARGIN_X, MARGIN_Y + ROW_HEIGHT * (SELECTED / COLUMNS - TOP_ROW), X, K_MINUS_52, K_53);
}

void V8029BAD0::draw_panel(BasesListProc *OWNER) {
  Ctor8016A5D8::draw_panel(OWNER);
  V3(OWNER);
  const s16 Y = CLIENT_BOTTOM - CLIENT_TOP;
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x12);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(4);
  Gfx2DSetCorners(MARGIN_X + 0.5f, Y + 0.5f, CLIENT_RIGHT - CLIENT_LEFT - MARGIN_X + 0.5f, Y + 0.5f);
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0x33);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, DRAW_FLAGS | 0x13);
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
  const s32 TEXT_COLOR = BMHasConvoy(&lbl_8033A708) && ConvoyFindFree(CONVOY_ITEMS) >= 0 ? TEXT_YELLOW : TEXT_GREY;
  TextQueue(MARGIN_X, Y + ((ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1), TEXT_COLOR, "#E%s", MessageGet("MMM_YUSO"));
}

void Ctor8017B9D0::draw_panel(BasesListProc *OWNER) {
  V2(OWNER);
  OutfitRosterFrameDraw(0, 0, RIGHT - LEFT, BOTTOM - TOP, 0xFF, 0x10);
  UP_ARROW.DEPTH = DOWN_ARROW.DEPTH = list_has_input(OWNER, this) ? -50.0f : 0.0f;
}

PORT_C_ENTRY void RosterDraw(Ctor8016A5D8 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V4(OWNER);
}
#endif
#pragma pop
#pragma pop
PORT_C_BEGIN

/* tu file RosterDrawFrame */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// draws the frame of the roster
extern "C" void RosterDrawFrame(V8029C298 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  RosterFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xFF, 0x10);
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file RosterDrawRowPanel */
#pragma push
#ifdef __MWERKS__
void DrawMenuGlow(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 ALPHA, s32 PULSE_ALPHA, s32 PULSES);
#endif

#pragma force_active on
// draws the panel behind the unit the hand is on, X and Y are the corner of the cell
void RosterDrawRowPanel(void *WINDOW, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 HAS_INPUT) {
  DrawMenuGlow(X + (WIDTH >> 1), Y + (HEIGHT >> 1), WIDTH, 0x18, 0x19, 0x4C, HAS_INPUT);
}
#pragma pop

/* tu file RosterDrawUnit */
#pragma push
// the asm loads keep FLAGS, HIGH and NOT_SHOWN as named values, so the mask and the load take their registers in the original order
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
#pragma use_lmw_stmw on
static inline s32 height_word(Ctor8016A5D8 *WINDOW) { return WINDOW->ROW_HEIGHT; }

static inline void draw_unit_name(s16 X, s16 Y, s16 HEIGHT, u8 COLOR, const char *FORMAT, sptr NAME) {
  s32 TEXT_Y = Y + (s16)((HEIGHT - TextLineHeight(-1, (1.0f))) >> 1);
  TextQueue(X, TEXT_Y, COLOR, (char *)FORMAT, NAME);
}

static inline void draw_bar(Ctor8016A5D8 *WINDOW, s16 X, s16 Y, s16 HEIGHT) {
  BraceDraw(X - 6, Y + (HEIGHT >> 1), WINDOW->column_width() - WINDOW->MARGIN_X * 2 + 6, 0xFF, 0x10);
}

#pragma force_active on
// draws a unit of the roster: the name on a bar, grey when it can't be picked. a unit that isn't on the map was to be grey too, but the
// test wants all of those flags at once
extern "C" void RosterDrawUnit(Ctor8016A5D8 *WINDOW, s16 X, s32 Y, s32 Z, register Unit802BB9C4 *UNIT, s32 CAN_PICK) {
  u8 COLOR;
  sptr NAME;
  u32 NOT_SHOWN;
  register u32 FLAGS;
  register u32 HIGH;

  COLOR = (u8)CAN_PICK != 0;
  asm { lwz FLAGS, 0x1a0(UNIT) }
  asm { lis HIGH, 0x100 }
  NOT_SHOWN = HIGH + 0xdc;
  if ((FLAGS & NOT_SHOWN) == UNIT_NOT_SHOWN) {
    COLOR = TEXT_GREY;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  NAME = (sptr)PersonGetName(UNIT->PERSON);
  draw_unit_name(X, Y, height_word(WINDOW), COLOR, "#E%s", NAME);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_1_8);
  Gfx2DStateEnd();
  draw_bar(WINDOW, X, Y, height_word(WINDOW));
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1_8);
  Gfx2DStateEnd();
}
#endif
#pragma pop
PORT_C_BEGIN

PORT_SECTION(".sdata2") const f32 lbl_80378A30 = -0.5f;
PORT_SECTION(".sdata2") const f32 lbl_80378A34 = 2.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378A38 = -1.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378A3C = -52.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378A40 = 53.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378A44 = 0.25f;
PORT_SECTION(".sdata2") const f32 lbl_80378A48 = 1.79999995f;
PORT_SECTION(".sdata2") const f32 lbl_80378A4C = -1.79999995f;

/* tu file RosterCanPick */
#pragma push
#pragma force_active on
// whether a unit can be picked
s32 RosterCanPick(void *OBJECT, sptr UNIT) {
#ifdef __MWERKS__
    ModelMenuNative *WINDOW = (ModelMenuNative *)OBJECT;
    ModelMenuFilterNative FILTER = WINDOW->CALLBACK;

    if (FILTER != NULL) {
        return (u8)FILTER(UNIT, (uptr)WINDOW->CONTEXT) != 0;
    }
    return 1;
#else
  Ctor8016A5D8 *WINDOW = static_cast<Ctor8016A5D8 *>(OBJECT);
  return WINDOW->ALLOWS == NULL || WINDOW->ALLOWS(reinterpret_cast<void *>(UNIT), WINDOW->ALLOWS_ARGUMENT) != 0;
#endif
}
#pragma pop

/* tu file RosterSelectedUnit */
#pragma push
#ifdef __MWERKS__
// an entry of the roster as one word
static inline s32 entry_at(ModelMenuNative *WINDOW, s32 INDEX) {
  s16 i = INDEX;
  LinkS32 *ENTRY;
  if (i < 0 || !(WINDOW->ENTRIES.COUNT > i)) {
    return 0;
  }
  ENTRY = (LinkS32 *)WINDOW->ENTRIES.END.NEXT;
  if (i >= 0) {
    while (i > 0) {
      ENTRY = ENTRY->NEXT;
      i--;
    }
  } else {
    while (i < 0) {
      ENTRY = ENTRY->PREV;
      i++;
    }
  }
  return ENTRY->VAL;
}

#pragma force_active on
// the unit the hand is on, NULL for the convoy row
Unit802BB9C4 *RosterSelectedUnit(const struct Ctor8016A5D8 *OBJECT) {
  ModelMenuNative *WINDOW = (ModelMenuNative *)OBJECT;
  if (WINDOW->ENTRIES.COUNT == 0) {
    return 0;
  }
  return (Unit802BB9C4 *)entry_at(WINDOW, WINDOW->SELECTED);
}
#endif
#pragma pop

/* tu file RosterCursorPosition */
#pragma push
PORT_C_END
#pragma cplusplus on

#ifdef __MWERKS__
// plain member reads allocate registers differently in RosterCursorPosition, reference getters give the native allocation
static inline const s16 &entry_ref(const Ctor8016A5D8 *WINDOW) { return WINDOW->SELECTED; }
static inline const s16 &top_row_ref(const Ctor8016A5D8 *WINDOW) { return WINDOW->TOP_ROW; }
static inline const s16 &columns_ref(const Ctor8016A5D8 *WINDOW) { return WINDOW->COLUMNS; }
static inline const s16 &row_height_ref(const Ctor8016A5D8 *WINDOW) { return WINDOW->ROW_HEIGHT; }
static inline const s16 &margin_x_ref(const Ctor8016A5D8 *WINDOW) { return WINDOW->MARGIN_X; }
static inline const s16 &margin_y_ref(const Ctor8016A5D8 *WINDOW) { return WINDOW->MARGIN_Y; }

extern "C" {
#pragma push
#pragma force_active on
// where the help window points to on the screen, the unit the hand is on
void RosterCursorPosition(Pos__10 *OUT, const Ctor8016A5D8 *WINDOW) {
  Pt8014071C ON_SCREEN;
  s16 WIDTH = WINDOW->column_width();
  s16 SELECTED = entry_ref(WINDOW);
  s16 COLUMNS = columns_ref(WINDOW);
  s32 DOWN = top_row_ref(WINDOW);
  s16 HEIGHT = row_height_ref(WINDOW);
  s16 ROW = SELECTED / COLUMNS;
  DOWN = (s16)(ROW - DOWN);
  s16 COLUMN = SELECTED % COLUMNS;
  s32 TOP = HEIGHT;
  TOP *= DOWN;
  Point POINT(WIDTH * COLUMN + margin_x_ref(WINDOW), TOP + margin_y_ref(WINDOW));
  *OUT = *WindowToScreen(window_record(WINDOW), &ON_SCREEN, &POINT);
}
#pragma pop
#pragma force_active off
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterSelectUnit */
#pragma push
PORT_C_END
#pragma cplusplus on

#ifdef __MWERKS__
static inline void find_unit(Link **ENTRY, Link *END, const Unit802BB9C4 *UNIT) {
  while (*ENTRY != END && static_cast<UnitEntry *>(*ENTRY)->UNIT != UNIT) {
    *ENTRY = (*ENTRY)->NEXT;
  }
}

static inline s32 distance(Link **FIRST, Link *LAST) {
  s32 COUNT = 0;
  while (*FIRST != LAST) {
    *FIRST = (*FIRST)->NEXT;
    COUNT++;
  }
  return COUNT;
}

static inline s16 rows_of(Ctor8016A5D8 *WINDOW, s16 *COUNT, s16 *COLUMNS, s32 *LAST_COLUMN) {
  *COUNT = WINDOW->ENTRIES.COUNT;
  *COLUMNS = WINDOW->COLUMNS;
  *LAST_COLUMN = *COLUMNS - 1;
  return (*COUNT + *LAST_COLUMN) / *COLUMNS;
}

extern "C" {
#pragma push
#pragma force_active on
// puts the hand on a unit, one entry after the other so the rows scroll as they do with the pad
void RosterSelectUnit(Ctor8016A5D8 *WINDOW, const Unit802BB9C4 *UNIT) {
    Link *ENTRY;
    Link *BEGIN;
    Link *END;
    s16 INDEX;
    s16 SHOWN;
    s16 COUNT;
    s16 COLUMNS;
    s16 ROWS;
    s32 LAST_COLUMN;

    END = &WINDOW->ENTRIES.END;
    BEGIN = END->NEXT;
    ENTRY = BEGIN;
    find_unit(&ENTRY, END, UNIT);
    if (ENTRY == END) {
        return;
    }
    INDEX = distance(&BEGIN, ENTRY);
    if (INDEX == WINDOW->SELECTED) {
        return;
    }
    SHOWN = WINDOW->visible_rows();
    ROWS = rows_of(WINDOW, &COUNT, &COLUMNS, &LAST_COLUMN);
    if (INDEX >= 0 && COUNT > INDEX) {
    if (SHOWN > ROWS) {
        SHOWN = ROWS;
    }
    if (INDEX < WINDOW->SELECTED) {
        do {
            WINDOW->SELECTED--;
            if (WINDOW->SELECTED > LAST_COLUMN) {
                if ((s16)(WINDOW->SELECTED / COLUMNS) - WINDOW->TOP_ROW == 0) {
                    WINDOW->TOP_ROW--;
                }
            }
        } while (INDEX < WINDOW->SELECTED);
    } else {
        do {
            WINDOW->SELECTED++;
            if (WINDOW->SELECTED > COUNT - 1) {
                WINDOW->SELECTED = COUNT - 1;
            }
            if ((s16)(WINDOW->SELECTED / COLUMNS) < ROWS - 1) {
                if (SHOWN - 1 == (s16)(WINDOW->SELECTED / COLUMNS) - WINDOW->TOP_ROW) {
                    WINDOW->TOP_ROW++;
                }
            }
        } while (WINDOW->SELECTED < INDEX);
    }
    WINDOW->CURSOR_X = -1;
    WINDOW->CURSOR_Y = -1;
    }
}
#pragma pop
#pragma force_active off
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterSelect */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma push
#pragma force_active on
// puts the hand on an entry, as RosterSelectUnit does
extern "C" void RosterSelect(Ctor8016A5D8 *WINDOW, s16 INDEX) {
  if (INDEX == WINDOW->SELECTED) {
    return;
  }
  s16 SHOWN = WINDOW->visible_rows();
  s16 COUNT = WINDOW->ENTRIES.COUNT;
  s16 COLUMNS = WINDOW->COLUMNS;
  s16 ROWS = (COUNT + (COLUMNS - 1)) / COLUMNS;
  if (INDEX < 0 || COUNT <= INDEX) {
    return;
  }
  if (SHOWN > ROWS) {
    SHOWN = ROWS;
  }
  if (INDEX < WINDOW->SELECTED) {
    do {
      WINDOW->SELECTED--;
      if (WINDOW->SELECTED > COLUMNS - 1) {
        if ((s16)(WINDOW->SELECTED / COLUMNS) - WINDOW->TOP_ROW == 0) {
          WINDOW->TOP_ROW--;
        }
      }
    } while (INDEX < WINDOW->SELECTED);
  } else {
    do {
      WINDOW->SELECTED++;
      if (WINDOW->SELECTED > COUNT - 1) {
        WINDOW->SELECTED = COUNT - 1;
      }
      if ((s16)(WINDOW->SELECTED / COLUMNS) < ROWS - 1) {
        if (SHOWN - 1 == (s16)(WINDOW->SELECTED / COLUMNS) - WINDOW->TOP_ROW) {
          WINDOW->TOP_ROW++;
        }
      }
    } while (WINDOW->SELECTED < INDEX);
  }
  WINDOW->CURSOR_X = -1;
  WINDOW->CURSOR_Y = -1;
}
#pragma pop
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file RosterAddUnit */
#pragma push
// a unit of the roster and the node that draws its map model
typedef struct UnitModel {
  void *UNIT;
  GNode *MODEL;
} UnitModel;
#pragma force_active on
// ends the roster with a unit, and makes a node for its map model
void RosterAddUnit(u8 *OBJECT, u8 *UNIT) {
#ifdef __MWERKS__
  extern void RosterInsertEntry(void *OUT, void *LIST, void *POSITION, u8 *const *UNIT);
  UnitModel ADDED;
  void *POSITION;
  u8 OUT[4];
  ModelMenuNative *WINDOW = (ModelMenuNative *)OBJECT;

  ADDED.UNIT = UNIT;
  ADDED.MODEL = NULL;
  if (ADDED.MODEL) {
    ActorDelete(ADDED.MODEL);
  }
  ADDED.MODEL = (GNode *)GActorCreate();
  ADDED.MODEL->parent = (GNode *)&((Unit802BB9C4 *)UNIT)->SPR;
  ADDED.MODEL->flags |= 0x50028400;
  ADDED.MODEL->ANIMATION = AnimLoad(UnitGetAnimPath((Unit802BB9C4 *)UNIT, 0));
  ActorPrepare((Obj__34_8005EB40 *)ADDED.MODEL);
  POSITION = &WINDOW->ENTRIES.END;
  RosterInsertEntry(OUT, &WINDOW->ENTRIES, &POSITION, (u8 *const *)&ADDED);
  if (ADDED.MODEL) {
    ActorDelete(ADDED.MODEL);
  }
#else
  reinterpret_cast<Ctor8016A5D8 *>(OBJECT)->append(reinterpret_cast<Unit802BB9C4 *>(UNIT));
#endif
}
#pragma pop

/* tu file RosterFillAlpha */
#pragma push
#pragma force_active on
// fills the alpha of the whole screen before the models are drawn, the colours stay
void RosterFillAlpha(void) {
    GfxFillAlpha(PORT_2D_LEFT_INT(0), 0, PORT_SCREEN_W(0x260), 0x1C0, 0);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_8013BFCC(void *ARGUMENT) {
  (void)ARGUMENT;
  RosterFillAlpha();
}
#endif
#pragma pop

/* tu file RosterSupportDestroy */
#pragma push
PORT_C_END
#pragma cplusplus on

struct EntryArgument {
  Link *NODE;
  EntryArgument(Link *ENTRY) : NODE(ENTRY) {}
  EntryArgument(const EntryArgument &OTHER) : NODE(OTHER.NODE) {}
};

typedef struct EntryNode {
  struct EntryNode *PREV;
  struct EntryNode *NEXT;
  UnitModel VALUE;
} EntryNode;

typedef struct EntryNodeIt {
  EntryNode *n;
} EntryNodeIt;

// each destructor below looks for null again, so the calls are nested

extern "C" {
void RosterEraseEntries(EntryNodeIt *RET, s32 *COUNT, EntryNodeIt FIRST, EntryNodeIt LAST);

inline void clear3(LinkList *LIST) {
  if (LIST != NULL) {
#ifdef __MWERKS__
    // a copy constructed iterator keeps the original argument copies
    Link *END = &LIST->END;
    (*(EntryArgument (*)(LinkList *, EntryArgument, EntryArgument))&RosterEraseEntries)(LIST, EntryArgument(END->NEXT), EntryArgument(END));
#else
    EntryNodeIt RESULT;
    EntryNodeIt FIRST = {(EntryNode *)LIST->END.NEXT};
    EntryNodeIt LAST = {(EntryNode *)&LIST->END};
    RosterEraseEntries(&RESULT, (s32 *)&LIST->COUNT, FIRST, LAST);
#endif
  }
}
}

inline void clear2(LinkList *LIST) {
  if (LIST != NULL) {
    clear3(LIST);
  }
}

inline void clear1(LinkList *LIST) {
  if (LIST != NULL) {
    clear2(LIST);
  }
}

inline void destroy_arrow(VSlots3 *ARROW) {
  if (ARROW != NULL) {
    *(void **)ARROW = VTABLE_ADDRESS_8028E1BC(__vt__9V8029F5E0);
    ARROW->v2();
  }
}

extern "C" {
void *ListWindowDestroy(void *WINDOW, s16 DELETES);
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

#pragma push
#pragma force_active on
// the destructor of the support roster
void *RosterSupportDestroy(u8 *OBJECT, s16 DELETES) {
#ifdef __MWERKS__
  ModelMenuNative *WINDOW = (ModelMenuNative *)OBJECT;
  if (OBJECT != NULL) {
    WINDOW->BASE.BASE.VT = VTABLE_ADDRESS_8028E1BC(lbl_8029BA7C);
    if (OBJECT != NULL) {
      WINDOW->BASE.BASE.VT = VTABLE_ADDRESS_8028E1BC(__vt__12Ctor8016A5D8);
      destroy_arrow((VSlots3 *)(WINDOW->ARROWS[1]));
      destroy_arrow((VSlots3 *)(WINDOW->ARROWS[0]));
      clear1(&WINDOW->ENTRIES);
      ListWindowDestroy(OBJECT, 0);
    }
    if (DELETES > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
#else
  if (OBJECT != NULL) {
    SupportUnitWindow *WINDOW = reinterpret_cast<SupportUnitWindow *>(OBJECT);
    if (DELETES > 0) delete WINDOW;
    else WINDOW->~SupportUnitWindow();
  }
  return OBJECT;
#endif
}
#pragma pop
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file RosterSupportLayOut */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
static inline void move_window(V8029C298 *WINDOW, s16 X, s16 Y) {
  WINDOW->RIGHT = X + (s16)(WINDOW->RIGHT - WINDOW->LEFT);
  WINDOW->LEFT = X;
  WINDOW->BOTTOM = Y + (s16)(WINDOW->BOTTOM - WINDOW->TOP);
  WINDOW->TOP = Y;
}

static inline void shift_window(V8029C298 *WINDOW, s16 X, s16 Y) {
  move_window(WINDOW, WINDOW->LEFT + X, WINDOW->TOP + Y);
}

#pragma opt_propagation off
#pragma force_active on
// lays the support roster out over what the plain roster has set: the arrows and the scroll bar 0x20 further left, as the names go 0x20
// to the right
extern "C" void RosterSupportLayOut(Ctor8016A5D8 *WINDOW) {
  V8029B91C *SCROLLBAR;
  s16 MARGIN = WINDOW->MARGIN_Y;
  MARGIN += 8;
  WINDOW->MARGIN_Y = MARGIN;
  WINDOW->UP_ARROW.set_position(((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 1) - 0x20, 0, 0);
  WINDOW->DOWN_ARROW.set_position(((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 1) - 0x20, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP, 0);
  WINDOW->SCROLLBAR->STYLE = 0;
  SCROLLBAR = WINDOW->SCROLLBAR;
  shift_window(SCROLLBAR, -0x20, 0);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file RosterSetColumnWidthNop */
#pragma push
#pragma force_active on
// sets the width of a column, which all of these rosters ignore
void RosterSetColumnWidthNop(void) {

}
#pragma pop

/* tu file RosterGetColumnWidth */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// the width of a column
extern "C" s16 RosterGetColumnWidth(void *OBJECT) {
    Ctor8016A5D8 *WINDOW = (Ctor8016A5D8 *)OBJECT;
    return (s16) ((s16) (WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) / (s16) WINDOW->COLUMNS);
}
#pragma pop
PORT_C_BEGIN

/* tu file RosterSetRowCountNop */
#pragma push
#pragma force_active on
// sets how many rows are shown, which the rosters that count them themselves ignore
void RosterSetRowCountNop(void) {

}
#pragma pop

/* tu file RosterGetRowCount */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// how many rows are shown, as many as fit between the two margins
extern "C" s16 RosterGetRowCount(void *OBJECT) {
    Ctor8016A5D8 *WINDOW = (Ctor8016A5D8 *)OBJECT;
    return (s16) ((s32) ((s16) (WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP) - (WINDOW->MARGIN_Y * 2)) / (s16) WINDOW->ROW_HEIGHT);
}
#pragma pop
PORT_C_BEGIN

/* tu file RosterConvoyGetRowCount */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
// how many rows the roster with the convoy shows
extern "C" s16 RosterConvoyGetRowCount(void *OBJECT) {
  return ((V8029BAD0 *)OBJECT)->SHOWN_ROWS;
}
#pragma pop
PORT_C_BEGIN

/* tu file RosterConvoyDestroy */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma push
#pragma force_active on
// the destructor of the roster with the convoy
extern "C" void *RosterConvoyDestroy(u8 *OBJECT, s16 DELETES) {
#ifdef __MWERKS__
  ModelMenuNative *WINDOW = (ModelMenuNative *)OBJECT;
  if (OBJECT != NULL) {
    WINDOW->BASE.BASE.VT = STATIC_VTABLE(lbl_8029BAD0);
    if (OBJECT != NULL) {
      WINDOW->BASE.BASE.VT = VTABLE_ADDRESS_8028E1BC(__vt__12Ctor8016A5D8);
      destroy_arrow((VSlots3 *)(WINDOW->ARROWS[1]));
      destroy_arrow((VSlots3 *)(WINDOW->ARROWS[0]));
      clear1(&WINDOW->ENTRIES);
      ListWindowDestroy(OBJECT, 0);
    }
    if (DELETES > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
#else
  if (OBJECT != NULL) {
    V8029BAD0 *WINDOW = reinterpret_cast<V8029BAD0 *>(OBJECT);
    if (DELETES > 0) delete WINDOW;
    else WINDOW->~V8029BAD0();
  }
  return OBJECT;
#endif
}
#pragma pop
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file RosterConvoyLayOut */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
extern "C" void WindowRemoveChild(Ctor8016A5D8 *WINDOW, V8029B91C *CHILD);
extern "C" void *__nw__FUl(s32 SIZE);
extern "C" V8029B91C *ListScrollBarConstruct(void *BAR, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
extern "C" void WindowAddChild(Ctor8016A5D8 *WINDOW, V8029B91C *CHILD);
#endif

#pragma force_active on
// lays the roster with the convoy out: the content with room for the convoy row below it, the arrows, a new scroll bar at the right
extern "C" void RosterConvoyLayOut(V8029BAD0 *WINDOW) {
#ifdef __MWERKS__
    void *MEMORY;
    V8029B91C *BAR;
    V8029B91C *OLD;

    set_client_rect(WINDOW, 2, 8, (s16) (WINDOW->RIGHT - WINDOW->LEFT) - 2, (s16) (WINDOW->BOTTOM - WINDOW->TOP) - 0x26);
    WINDOW->UP_ARROW.POSITION.x = (s16) (WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 1;
    WINDOW->UP_ARROW.POSITION.y = 0;
    WINDOW->UP_ARROW.POSITION.z = 0;
    WINDOW->DOWN_ARROW.set_position((s16) (WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 1, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP, 0);
    OLD = WINDOW->SCROLLBAR;
    if (OLD != NULL) {
        WindowRemoveChild(WINDOW, OLD);
    }
    MEMORY = __nw__FUl(0x9C);
    BAR = (V8029B91C *)MEMORY;
    if (BAR != NULL) {
        BAR = ListScrollBarConstruct(MEMORY, (s16) (WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - 0xB, 0, 9, (s16) (WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP), WINDOW->DEPTH - 5);
    }
    WINDOW->SCROLLBAR = BAR;
    WINDOW->SCROLLBAR->STYLE = 1;
    WindowAddChild(WINDOW, WINDOW->SCROLLBAR);
#else
  WINDOW->V8029BAD0::V8();
#endif
}
#pragma pop
PORT_C_BEGIN

/* tu file RosterConvoySetRowCount */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
// sets how many rows the roster with the convoy shows
extern "C" void RosterConvoySetRowCount(void *OBJECT, s16 ROWS) {
  ((V8029BAD0 *)OBJECT)->SHOWN_ROWS = ROWS;
}
#pragma pop
PORT_C_BEGIN

/* tu file RosterOutfitDestroy */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma push
#pragma force_active on
// the destructor of the roster with the thinner frame
extern "C" void *RosterOutfitDestroy(u8 *OBJECT, s16 DELETES) {
#ifdef __MWERKS__
  ModelMenuNative *WINDOW = (ModelMenuNative *)OBJECT;
  if (OBJECT != NULL) {
    WINDOW->BASE.BASE.VT = lbl_8029BB24;
    if (OBJECT != NULL) {
      WINDOW->BASE.BASE.VT = VTABLE_ADDRESS_8028E1BC(__vt__12Ctor8016A5D8);
      destroy_arrow((VSlots3 *)(WINDOW->ARROWS[1]));
      destroy_arrow((VSlots3 *)(WINDOW->ARROWS[0]));
      clear1(&WINDOW->ENTRIES);
      ListWindowDestroy(OBJECT, 0);
    }
    if (DELETES > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
#else
  if (OBJECT != NULL) {
    Ctor8017B9D0 *WINDOW = reinterpret_cast<Ctor8017B9D0 *>(OBJECT);
    if (DELETES > 0) delete WINDOW;
    else WINDOW->~Ctor8017B9D0();
  }
  return OBJECT;
#endif
}
#pragma pop
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file RosterOutfitSetRowCount */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
// sets how many rows it shows
extern "C" void RosterOutfitSetRowCount(void *OBJECT, s16 ROWS) {
  ((Ctor8017B9D0 *)OBJECT)->SHOWN_ROWS = ROWS;
}
#pragma pop
PORT_C_BEGIN

/* tu file RosterOutfitGetRowCount */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
// how many rows it shows
extern "C" s16 RosterOutfitGetRowCount(void *OBJECT) {
  return ((Ctor8017B9D0 *)OBJECT)->SHOWN_ROWS;
}
#pragma pop
PORT_C_BEGIN

/* tu file RosterOutfitLayOut */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
static inline s16 content_width(V8029C298 *WINDOW) {
  return WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT;
}
static inline s16 content_height(V8029C298 *WINDOW) {
  return WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP;
}
static inline void set_margins(Ctor8016A5D8 *WINDOW, s16 X, s16 Y) {
  WINDOW->MARGIN_X = X;
  WINDOW->MARGIN_Y = Y;
}
#endif

#pragma force_active on
// lays it out: wider margins than the others, and its scroll bar on the frame
extern "C" void RosterOutfitLayOut(Ctor8017B9D0 *WINDOW) {
#ifdef __MWERKS__
  V8029B91C *BAR;

  set_client_rect(WINDOW, 0x20, 8, (s16)(WINDOW->RIGHT - WINDOW->LEFT) - 0x20, (s16)(WINDOW->BOTTOM - WINDOW->TOP) - 8);
  set_margins(WINDOW, 8, 0xC);
  if (WINDOW->SCROLLBAR != NULL) {
    WindowRemoveChild(WINDOW, WINDOW->SCROLLBAR);
  }
  BAR = (*(V8029B91C *(*)(u32))&__nw__FUl)(0x9C);
  if (BAR != NULL) {
    BAR = ListScrollBarConstruct(BAR, content_width(WINDOW) + 0x10, 0, 9, content_height(WINDOW), WINDOW->DEPTH - 5);
  }
  WINDOW->SCROLLBAR = BAR;
  WINDOW->SCROLLBAR->STYLE = 0;
  WindowAddChild(WINDOW, WINDOW->SCROLLBAR);
  WINDOW->UP_ARROW.set_position(content_width(WINDOW) >> 1, 0, 0);
  WINDOW->DOWN_ARROW.set_position(content_width(WINDOW) >> 1, content_height(WINDOW), 0);
#else
  WINDOW->Ctor8017B9D0::V8();
#endif
}
#pragma pop
PORT_C_BEGIN

/* tu file RosterDestroy */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma push
#pragma force_active on
// the destructor of the roster
extern "C" void *RosterDestroy(u8 *OBJECT, s16 DELETES) {
#ifdef __MWERKS__
  ModelMenuNative *WINDOW = (ModelMenuNative *)OBJECT;
  if (OBJECT != NULL) {
    WINDOW->BASE.BASE.VT = VTABLE_ADDRESS_8028E1BC(__vt__12Ctor8016A5D8);
    destroy_arrow((VSlots3 *)(WINDOW->ARROWS[1]));
    destroy_arrow((VSlots3 *)(WINDOW->ARROWS[0]));
    clear1(&WINDOW->ENTRIES);
    ListWindowDestroy(OBJECT, 0);
    if (DELETES > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
#else
  if (OBJECT != NULL) {
    Ctor8016A5D8 *WINDOW = reinterpret_cast<Ctor8016A5D8 *>(OBJECT);
    if (DELETES > 0) delete WINDOW;
    else WINDOW->~Ctor8016A5D8();
  }
  return OBJECT;
#endif
}
#pragma pop
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file RosterLayOut */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
// lays the roster out: the content, the arrows and a new scroll bar at the right
extern "C" void RosterLayOut(Ctor8016A5D8 *WINDOW) {
#ifdef __MWERKS__
    void *MEMORY;
    V8029B91C *BAR;
    V8029B91C *OLD;

    set_client_rect(WINDOW, 2, 8, (s16) (WINDOW->RIGHT - WINDOW->LEFT) - 2, (s16) (WINDOW->BOTTOM - WINDOW->TOP) - 8);
    WINDOW->UP_ARROW.POSITION.x = (s16) (WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 1;
    WINDOW->UP_ARROW.POSITION.y = 0;
    WINDOW->UP_ARROW.POSITION.z = 0;
    WINDOW->DOWN_ARROW.set_position((s16) (WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 1, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP, 0);
    OLD = WINDOW->SCROLLBAR;
    if (OLD != NULL) {
        WindowRemoveChild(WINDOW, OLD);
    }
    MEMORY = __nw__FUl(0x9C);
    BAR = (V8029B91C *)MEMORY;
    if (BAR != NULL) {
        BAR = ListScrollBarConstruct(MEMORY, (s16) (WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - 0xB, 0, 9, (s16) (WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP), WINDOW->DEPTH - 5);
    }
    WINDOW->SCROLLBAR = BAR;
    WINDOW->SCROLLBAR->STYLE = 1;
    WindowAddChild(WINDOW, WINDOW->SCROLLBAR);
#else
  WINDOW->Ctor8016A5D8::V8();
#endif
}
#pragma pop
PORT_C_BEGIN

/* tu file RosterEraseEntries */
#pragma push
#pragma force_active on
// takes the entries from FIRST to before LAST out of a list and frees them with their models, gives LAST back
void RosterEraseEntries(EntryNodeIt *RET, s32 *COUNT, EntryNodeIt FIRST, EntryNodeIt LAST) {
  EntryNode *LAST_TAKEN;
  EntryNode *ENTRY;
  UnitModel *VALUE;

  if (FIRST.n == LAST.n) {
    *RET = LAST;
    return;
  }
  LAST_TAKEN = LAST.n->PREV;
  FIRST.n->PREV->NEXT = LAST_TAKEN->NEXT;
  LAST_TAKEN->NEXT->PREV = FIRST.n->PREV;
  while (FIRST.n != LAST.n) {
    VALUE = &FIRST.n->VALUE;
    if (VALUE && VALUE->MODEL) {
      ActorDelete(VALUE->MODEL);
    }
    ENTRY = FIRST.n;
    FIRST.n = ENTRY->NEXT;
    __dl__FPv(ENTRY);
    (*COUNT)--;
  }
  *RET = LAST;
}
#pragma pop

/* tu file RosterInsertEntry */
#pragma push
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on
#ifdef __MWERKS__
extern "C" void abort(void);
extern "C" s32 fprintf(void *, const char *, ...);
extern u8 __files[];
inline void *operator new(PORT_SIZE_T, void *PLACE) {
  return PLACE;
}
struct NewUnitModel {
  Unit802BB9C4 *UNIT;
  GNode *MODEL;
  NewUnitModel(Unit802BB9C4 *SOURCE) : UNIT(SOURCE), MODEL(0) {
    if (MODEL != 0) ActorDelete(MODEL);
    MODEL = GActorCreate();
    MODEL->parent = (GNode *)&SOURCE->SPR;
    MODEL->flags |= 0x50028400;
    MODEL->ANIMATION = AnimLoad(UnitGetAnimPath(SOURCE, 0));
    ActorPrepare((Obj__34_8005EB40 *)MODEL);
  }
};
struct NewEntry : Link {
  NewUnitModel VALUE;
  void link_before(Link *POSITION) {
    POSITION->PREV->NEXT = this;
    PREV = POSITION->PREV;
    POSITION->PREV = this;
    NEXT = POSITION;
  }
};
// frees an entry whose value could not be made
struct Holder {
  void *LIST_END;
  NewEntry *ENTRY;
  Holder(void *END, NewEntry *ADDED) : LIST_END(END), ENTRY(ADDED) {}
  ~Holder() {
    if (ENTRY != 0) {
      __dl__FPv(ENTRY);
    }
  }
  NewEntry *release() {
    NewEntry *RELEASED = ENTRY;
    ENTRY = 0;
    return RELEASED;
  }
};
#pragma force_active on
extern "C" {
// puts a new entry for a unit before a position of a list
void RosterInsertEntry(Link **OUT, LinkList *LIST, Link **POSITION, Unit802BB9C4 *const *UNIT) {
  void *END = &LIST->END;
  NewEntry *MEMORY = (NewEntry *)(*(void *(*)(u32))&__nw__FUl)(0x10);
  if (MEMORY == 0) {
    fprintf(__files + 0xA0, "Memory allocation failure");
    abort();
  }
  {
    Holder HOLDER(END, MEMORY);
    new (&HOLDER.ENTRY->VALUE) NewUnitModel(*UNIT);
    {
      NewEntry *ADDED;
      (ADDED = HOLDER.release())->link_before(*POSITION);
      LIST->COUNT++;
      *OUT = ADDED;
    }
  }
}
#pragma force_active off
}
#endif
#pragma pop
PORT_C_BEGIN
#pragma pop
PORT_C_END
