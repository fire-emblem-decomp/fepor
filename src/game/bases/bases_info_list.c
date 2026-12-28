#include "m2c/m2c_prelude.h"
#include "game/float_consts.h"
#include "game/model/node_record.h"
#include "game/bases/bases_work.h"
#include "game/window_and_item_vtbl.h"
#include "game/native_vtbl.h"
#include "game/unit/unit_record.h"
#include "game/system/game_flags.h"
#include "game/system/pad_record.h"
#include "game/game_new.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gxcolor.h"
#include "game/list_link.h"
#include "game/mtx.h"
#include "game/port_wide.h"
#include "game/proto/text_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/model_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/Prim2D.h"
#include "game/proto/text_draw.h"
#include "game/proto/id_get_kind.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/GActor.h"
#include "game/proto/GAnim.h"
#include "game/proto/menu_frames.h"
#include "game/proto/event_runner.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bases_info_list.h"
#pragma cplusplus on
#include "game/bases/info_list_window.h"
#include "game/proto/bases_functions.h"
#include "game/proto/bases_info_list.h"
#include "game/menu/window_client_position.h"
#include "game/menu/window_member_actions.h"
#include "game/menu/window_scrollbar.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the list of the base conversations, Ctor801C41B4 in info_list_window.h. bases_info.c has the screen around it

// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[5] = "MH_INFO_SELUNIT";
  P[6] = "Memory allocation failure";
}

extern "C" {
void InformationFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);
void LineDraw(s16 X1, s16 Y1, s16 X2, s16 Y2, s32 FLAGS, GXColor *COLOR);
void StarsDraw(s16 X, s16 Y, s32 COUNT, s32 FLAGS);
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *BLOCK);
#endif
#ifdef PORT_GAME_SDK
void PSMTXRotRad(Mtx MATRIX, char AXIS, f32 ANGLE);
void PSMTXConcat(Mtx LEFT, Mtx RIGHT, Mtx RESULT);
void PSMTXScaleApply(Mtx SOURCE, Mtx RESULT, f32 X, f32 Y, f32 Z);
void PSMTXTransApply(Mtx SOURCE, Mtx RESULT, f32 X, f32 Y, f32 Z);
#endif
// how much of a row it slides in a frame, 0.25
extern const f32 lbl_803799E8;
#define SLIDE_STEP lbl_803799E8
void InfoListClearDepth(void);
}

// the model of a conversation that was heard is grey, that is done by functions on its materials
#define ENTRY_MODEL_FLAGS (NODE_DEPTH_WRITTEN | NODE_NO_CALLBACKS | NODE_WRITES_ALPHA | NODE_UNLIT)

// while an event plays the pad belongs to its script
static inline u8 is_event_running(void) {
  s32 FLAGS = lbl_803753B0;
  u8 TAKEN = 0;
  if ((FLAGS & EVENT_SUSPENDED) && !(FLAGS & EVENT_PLAYER_PAD)) {
    TAKEN = 1;
  }
  return TAKEN;
}

// moves the hand with the directions held. a press at either end goes on at the other one, a held direction stops there
static inline void move_cursor(Ctor801C41B4 *LIST, s16 SHOWN, s16 COUNT, s16 ROW, s16 *BEFORE) {
  s32 PRESSED;
  s32 HELD;
  s32 REPEATED;
  Pad802F9918 *BUTTONS;

  if (!is_event_running()) {
    *BEFORE = LIST->SELECTED;
    BUTTONS = PLAYER_PAD;
    HELD = BUTTONS->held;
    PRESSED = HELD & (BUTTONS->prev ^ HELD);
    REPEATED = BUTTONS->trig;
    if ((s16)LIST->SLIDE == 0) {
      if (REPEATED & PAD_ANY_UP) {
        if (ROW == 0) {
          if (REPEATED == PRESSED) {
            s32 HIDDEN;
            s32 LAST = COUNT - 1;
            HIDDEN = COUNT - SHOWN;
            LIST->SELECTED = *BEFORE + LAST;
            LIST->TOP_ROW = HIDDEN > 0 ? HIDDEN : 0;
            if (LIST->SELECTED > LAST) {
              LIST->SELECTED = LAST;
            }
          }
        } else {
          LIST->SELECTED = *BEFORE - 1;
          s16 NEXT = LIST->SELECTED;
          if (NEXT > 0) {
            s16 TOP_ROW = LIST->TOP_ROW;
            if (NEXT - TOP_ROW == 0) {
              LIST->TOP_ROW = TOP_ROW - 1;
              LIST->SLIDE = -LIST->ROW_HEIGHT;
            }
          }
        }
        if (*BEFORE != LIST->SELECTED) {
          LIST->UP_ARROW.JUMP_TICK = 1;
          LIST->UP_ARROW.JUMPS = 1;
        }
      } else if (REPEATED & PAD_ANY_DOWN) {
        s32 HERE = ROW;
        s32 LAST = COUNT - 1;
        if (HERE == LAST) {
          if (REPEATED == PRESSED) {
            LIST->SELECTED = *BEFORE - LAST;
            LIST->TOP_ROW = 0;
          }
        } else {
          LIST->SELECTED = *BEFORE + 1;
          if (LIST->SELECTED > LAST) {
            LIST->SELECTED = LAST;
          }
          if (LIST->SELECTED < LAST && SHOWN - 1 == LIST->SELECTED - LIST->TOP_ROW) {
            LIST->TOP_ROW = LIST->TOP_ROW + 1;
            LIST->SLIDE = LIST->ROW_HEIGHT;
          }
        }
        if (*BEFORE != LIST->SELECTED) {
          LIST->DOWN_ARROW.JUMP_TICK = 1;
          LIST->DOWN_ARROW.JUMPS = 1;
        }
      }
    }
    if (*BEFORE != LIST->SELECTED) {
      SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
    }
  }
}

static inline void move_scroll_bar(Ctor801C41B4 *LIST, s16 TOP_ROW) {
#ifdef __MWERKS__
  ScrollBarMove(LIST->SCROLLBAR, LIST->ROW_HEIGHT * TOP_ROW - (s32)LIST->SLIDE);
#else
  if (LIST->SCROLLBAR != NULL) {
    LIST->SCROLLBAR->move(LIST->ROW_HEIGHT * TOP_ROW - (s32)LIST->SLIDE);
  }
#endif
}

static inline s16 selected_row(const Ctor801C41B4 *LIST) { return LIST->SELECTED; }
static inline s16 row_height(const Ctor801C41B4 *LIST) { return LIST->ROW_HEIGHT; }
static inline s16 margin_x(const Ctor801C41B4 *LIST) { return LIST->MARGIN_X; }
static inline s16 top_row(const Ctor801C41B4 *LIST) { return LIST->TOP_ROW; }

static inline s16 halfway(s16 FROM, s16 TO) {
  return (FROM + TO + 1) >> 1;
}

// how far below the top of a row its text is
static inline s16 text_offset(s16 HEIGHT) {
  return (HEIGHT - TextLineHeight(-1, 1.0f)) >> 1;
}

static inline u8 is_running(BasesListProc *PROC) {
  u8 RUNS = 0;
  if (PROC_OF(PROC)->HOLD == 0 && PROC_OF(PROC)->FREEZE == 0) {
    RUNS = 1;
  }
  return RUNS;
}

static inline Ctor801C41B4 *window_on_top(BasesListProc *PROC) {
  if (PROC->W.LIST.COUNT != 0) {
    return (Ctor801C41B4 *)((LinkPtr *)PROC->W.LIST.END.PREV)->VAL;
  }
  return 0;
}

static inline u8 has_input(BasesListProc *PROC, Ctor801C41B4 *WINDOW) {
  u8 HAS = 0;
  if (is_running(PROC) && window_on_top(PROC) == WINDOW) HAS = 1;
  return HAS;
}

#pragma use_lmw_stmw on
extern "C" {
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
// the input of the list, V6 of its class
void InfoListMoveCursor(Ctor801C41B4 *LIST) {
  s16 SHOWN;
  s16 COUNT;
  s16 BEFORE;
  s16 ROW;

  SHOWN = LIST->V12();
  COUNT = LIST->ENTRIES.COUNT;
  if (SHOWN > COUNT) {
    SHOWN = COUNT;
  }
  ROW = selected_row(LIST);
  move_cursor(LIST, SHOWN, COUNT, ROW, &BEFORE);
  move_scroll_bar(LIST, LIST->TOP_ROW);
}
#pragma pop

// draws the hand, which goes half of the way to its row in every frame, and the light panel behind the row. V5 of its class
void InfoListDrawCursor(Ctor801C41B4 *LIST, BasesListProc *OWNER) {
  f32 DEPTH;
  Mtx *MATRIX;
  s16 WIDTH;
  s16 HEIGHT;
  u8 HAS_INPUT;
  s16 X;
  s16 Y;

  LIST->V3(OWNER);
  MATRIX = (Mtx *)Gfx2DGetMatrix(&DEPTH);
  PSMTXTransApply(*MATRIX, *MATRIX, 0.0f, 0.0f, -50.0f);
  WIDTH = LIST->V10();
  HEIGHT = row_height(LIST);
  X = LIST->MARGIN_X - 0x20;
  { int TOP = HEIGHT * (s16)(LIST->SELECTED - LIST->TOP_ROW); Y = TOP + LIST->MARGIN_Y; }
  if (LIST->CURSOR_X < 0 || LIST->CURSOR_Y < 0) {
    LIST->CURSOR_X = X;
    LIST->CURSOR_Y = Y;
  } else {
    LIST->CURSOR_X = halfway(LIST->CURSOR_X, X);
    LIST->CURSOR_Y = halfway(LIST->CURSOR_Y, Y);
  }
  if (LIST->SHOW_CURSOR != 0 && LIST->ENTRIES.COUNT != 0) {
    HAS_INPUT = has_input(OWNER, LIST);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-2.0f);
    Gfx2DStateEnd();
    DrawMovingHand(LIST->CURSOR_X, LIST->CURSOR_Y + text_offset(row_height(LIST)), HAS_INPUT);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(3.0f);
    Gfx2DStateEnd();
    DrawMenuGlow(X - LIST->MARGIN_X + 0x20 + (WIDTH >> 1), Y + (HEIGHT >> 1), WIDTH, 0x18, 0x19, 0x33, HAS_INPUT);
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
}

// what comes between begin and end of a drawing state, or of a drawing, as a call of the queue
static inline void clip_to_content(Ctor801C41B4 *LIST) {
#ifdef __MWERKS__
  Gfx2DStateSetCall((Gfx2DStateCall)Gfx2DCallSetClip, &LIST->CLIP_START);
#else
  port_gfx2d_clip(&LIST->CLIP_START);
#endif
}

static inline void queue_model(GNode *MODEL) {
#ifdef __MWERKS__
  (*(void (*)(void (*)(sptr), void *))&Gfx2DSetCall)(ActorDrawNow, MODEL);
#else
  port_gfx2d_draw_action(port_gfx2d_80069E24, MODEL);
#endif
}

#ifdef __MWERKS__
// what draws the children of the window, the scroll bar
struct Child {
  virtual void v0();
};
typedef void (Child::*ChildDraw)(BasesListProc *);
struct ChildNode { Link LINKS; Child *CHILD; };
extern "C" ChildDraw lbl_802A3BF8;

struct CallMethod {
  ChildDraw METHOD;
  CallMethod(ChildDraw M) : METHOD(M) {}
  void operator()(Child *CHILD, BasesListProc *OWNER) const { (CHILD->*METHOD)(OWNER); }
};

struct CallWithOwner {
  CallMethod CALL;
  BasesListProc *OWNER;
  CallWithOwner(const CallMethod &C, BasesListProc *const &O) : CALL(C), OWNER(O) {}
  void operator()(Child *const &CHILD) const { CALL(CHILD, OWNER); }
};

static inline CallWithOwner for_each_child(const Link *FIRST, const Link *LAST, CallWithOwner ACTION) {
  for (; FIRST != LAST; FIRST = FIRST->NEXT) {
    ACTION(((const ChildNode *)FIRST)->CHILD);
  }
  return ACTION;
}
#endif

static inline void set_clip(Ctor801C41B4 *LIST, s16 WIDTH, s16 HEIGHT) {
  LIST->CLIP_START.X = 0;
  LIST->CLIP_START.Y = 0;
  LIST->CLIP_END.X = WIDTH;
  LIST->CLIP_END.Y = HEIGHT;
}

static inline s32 sign(s16 VALUE) {
  if (VALUE < 0) {
    return -1;
  }
  return VALUE > 0;
}

struct EntryIterator {
  Link *NODE;
  EntryIterator(Link *FIRST) : NODE(FIRST) {}
  EntryIterator &operator++() { NODE = NODE->NEXT; return *this; }
  EntryIterator &operator--() { NODE = NODE->PREV; return *this; }
  InformationEntryData &operator*() const { return ((InformationEntry *)NODE)->DATA; }
  InformationEntryData *operator->() const { return &((InformationEntry *)NODE)->DATA; }
};

static inline void advance(EntryIterator &ENTRY, s16 COUNT) {
  if (COUNT >= 0) {
    for (; COUNT > 0; COUNT--) {
      ++ENTRY;
    }
    return;
  }
  for (; COUNT < 0; COUNT++) {
    --ENTRY;
  }
}

static inline f32 slide_left(const Ctor801C41B4 *LIST) { return LIST->SLIDE; }
static inline bool is_above(int LAST_TOP, s16 TOP_ROW) { return TOP_ROW < LAST_TOP; }
static inline int row_y(const Ctor801C41B4 *LIST, int Y, s16 SLIDE) { Y += LIST->MARGIN_Y; return SLIDE + Y; }

extern "C" {
// draws the list: the frame, the texts, the models over them, and then the arrows and the scroll bar. a row takes four frames to
// slide away, and while it does one more is drawn at that end. V4 of its class
void InfoListDraw(Ctor801C41B4 *LIST, BasesListProc *OWNER) {
  int COUNT;
  s16 TEXT_X;
  s16 INDEX;
  s16 MODEL_INDEX;
  GNode *MODEL;
  s16 SLIDE;
  s16 i;
  s16 Y;
  s16 j;
  s16 END;
  s16 MODEL_X;
  s16 HEIGHT;
  s16 DIRECTION;
  s16 MODEL_END;
  s16 SHOWN;

  f32 LEFT_TO_GO;
  Mtx VIEW;
  Mtx TURN;

  LIST->V14(OWNER);
  LIST->V3(OWNER);
  set_clip(LIST, LIST->CLIENT_RIGHT - LIST->CLIENT_LEFT, LIST->CLIENT_BOTTOM - LIST->CLIENT_TOP);
  window_client_point(LIST, &LIST->CLIP_START);
  window_client_point(LIST, &LIST->CLIP_END);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  clip_to_content(LIST);
  Gfx2DStateEnd();
  SHOWN = LIST->V12();
  INDEX = top_row(LIST);
  LIST->V10();
  LEFT_TO_GO = slide_left(LIST);
  HEIGHT = row_height(LIST);
  SLIDE = LEFT_TO_GO;
  if (LEFT_TO_GO < 0.0f) {
    LEFT_TO_GO = HEIGHT * SLIDE_STEP + LIST->SLIDE;
    LIST->SLIDE = LEFT_TO_GO;
    if (LEFT_TO_GO >= -__float_epsilon[0]) {
      LIST->SLIDE = 0.0f;
    }
  } else if (LEFT_TO_GO > 0.0f) {
    LEFT_TO_GO = LIST->SLIDE - HEIGHT * SLIDE_STEP;
    LIST->SLIDE = LEFT_TO_GO;
    if (LEFT_TO_GO <= __float_epsilon[0]) {
      LIST->SLIDE = 0.0f;
    }
  }
  DIRECTION = sign(SLIDE);

  // the texts
  if (DIRECTION > 0 && INDEX >= 0) {
    INDEX--;
  }
  EntryIterator ENTRY(LIST->ENTRIES.END.NEXT);
  advance(ENTRY, INDEX);
  TEXT_X = margin_x(LIST);
  i = DIRECTION > 0 ? -1 : 0;
  END = DIRECTION < 0 ? SHOWN + 1 : SHOWN;
  for (; i < END; i++, INDEX++) {
    if ((u32)INDEX >= LIST->ENTRIES.COUNT) {
      break;
    }
    LIST->V13(TEXT_X, row_y(LIST, i * HEIGHT, SLIDE), &*ENTRY);
    ++ENTRY;
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  LIST->V3(OWNER);

  // the models, turned 30 degrees to the side and seen from 30 degrees above, at two and a half times the size on the map
  MODEL_INDEX = LIST->TOP_ROW;
  if (DIRECTION > 0 && MODEL_INDEX >= 0) {
    MODEL_INDEX--;
  }
  EntryIterator MODEL_ENTRY(LIST->ENTRIES.END.NEXT);
  advance(MODEL_ENTRY, MODEL_INDEX);
  MODEL_X = LIST->MARGIN_X - 0x10;
  PSMTXRotRad(TURN, 'y', -0.52359879f);
  PSMTXRotRad(VIEW, 'x', 3.66519141f);
  PSMTXConcat(VIEW, TURN, VIEW);
  PSMTXScaleApply(VIEW, VIEW, 2.5f, 2.5f, 2.5f);
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 0.1f + LIST->DEPTH, 1.0f);
  Gfx2DStateTexture(0, 0x410);
  Gfx2DStateAlpha(0xFF);
  if ((s16)LIST->SLIDE != 0) {
    clip_to_content(LIST);
  }
  Gfx2DStateEnd();
  Gfx2DBeginDraw(0xB);
#ifdef __MWERKS__
  Gfx2DSetCall((sptr)InfoListClearDepth, NULL);
#else
  port_gfx2d_draw_action(port_gfx2d_801D5EC0, NULL);
#endif
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-0.1f);
  Gfx2DStateEnd();
  j = DIRECTION > 0 ? -1 : 0;
  MODEL_END = DIRECTION < 0 ? SHOWN + 1 : SHOWN;
  for (; j < MODEL_END; j++, MODEL_INDEX++) {
    if ((u32)MODEL_INDEX >= LIST->ENTRIES.COUNT) {
      break;
    }
    MODEL = MODEL_ENTRY->SPRITE;
    Y = row_y(LIST, j * HEIGHT, SLIDE) + LIST->ROW_HEIGHT;
    if (MODEL) {
      Vec SHIFT;
      f32 SCREEN_X = MODEL_X + LIST->LEFT;
      f32 SCREEN_Y = Y + LIST->TOP;
      UnitGetModelShift(MODEL_ENTRY->UNIT, &SHIFT, 2.5f);
      SCREEN_X += SHIFT.x;
      SCREEN_Y += SHIFT.y;
      PSMTXTransApply(VIEW, MODEL->m10, SCREEN_X, SCREEN_Y, LIST->DEPTH);
      if ((u8)EventBaseTalkSeen(MODEL_ENTRY->INDEX)) {
        MODEL->flags &= ~NODE_NO_CALLBACKS;
      } else {
        MODEL->flags |= NODE_NO_CALLBACKS;
      }
      ActorSetColor(MODEL, 0x80, 0x80, 0x80);
      ActorSetAlpha(MODEL, 0xFF);
      ActorSetOpaqueAlpha(MODEL, 0xFF);
      ActorAdvance(MODEL);
      ActorUpdate(MODEL);
      Gfx2DBeginDraw(0xB);
      queue_model(MODEL);
      Gfx2DEndDraw();
    }
    ++MODEL_ENTRY;
  }
  UnitOutlinesDrawFlat(LIST->DEPTH - 1);
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();

  LIST->V3(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-3.0f);
  Gfx2DStateEnd();
  COUNT = (s16)LIST->ENTRIES.COUNT;
  LIST->UP_ARROW.SHOWN = LIST->TOP_ROW > 0;
  LIST->DOWN_ARROW.SHOWN = is_above(COUNT - LIST->V12(), top_row(LIST));
  LIST->UP_ARROW.draw_arrow(0x10);
  LIST->DOWN_ARROW.draw_arrow(0x10);
#ifdef __MWERKS__
  LIST->SCROLLBAR->set(COUNT * HEIGHT, SHOWN * HEIGHT, HEIGHT * LIST->TOP_ROW - SLIDE);
  CallWithOwner DRAW(CallMethod(lbl_802A3BF8), OWNER);
  const Link *CHILDREN = &((LinkList *)LIST->F3C)->END;
  for_each_child(CHILDREN->NEXT, CHILDREN, DRAW);
#else
  if (LIST->SCROLLBAR != NULL) {
    LIST->SCROLLBAR->set_range(COUNT * HEIGHT, SHOWN * HEIGHT, HEIGHT * LIST->TOP_ROW - SLIDE);
  }
  port_apply_window_action(LIST->ELEMENTS, WindowDrawAction(OWNER));
#endif
}

// V14 of its class
void InfoListDrawFrame(Ctor801C41B4 *LIST, BasesListProc *OWNER) {
  LIST->V2(OWNER);
  InformationFrameDraw(0, 0, LIST->RIGHT - LIST->LEFT, LIST->BOTTOM - LIST->TOP, 0xFF, 0x10);
}

#pragma push
// FLAG tests == 0 so the srwi writes the named bool and its web is coloured after the height load. Y + 6 + HH keeps the
// add before the addi and OFF lets both draw arguments share Y + OFF. opt_propagation off is required
#pragma opt_propagation off
// draws a row: the name of the unit or the title, the stars at the right and a thin line below. V13 of its class
void InfoListDrawEntry(Ctor801C41B4 *LIST, s16 ARG_X, s16 ARG_Y, InformationEntryData *ENTRY) {
  s16 Y;
  s16 X;
  s16 OFFSET;
  s16 LEFT;
  bool IS_NEW;
  char *TEXT;
  s16 WIDTH;
  s16 LINE_Y;
  GXColor COLOR;

  Gfx2DStateBegin();
  Gfx2DStateTexture(0, LIST->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  OFFSET = (row_height(LIST) - TextLineHeight(-1, 1.0f)) >> 1;
  IS_NEW = (u8)EventBaseTalkSeen(ENTRY->INDEX) == 0;
  if (ENTRY->UNIT != NULL) {
    TEXT = (char *)PersonGetName(ENTRY->UNIT->PERSON);
  } else {
    TEXT = MessageGet(EventBaseTalkTitle(ENTRY->INDEX));
  }
  Y = ARG_Y;
  // white, or grey for one that was heard
  TextQueue(ARG_X, Y + OFFSET, IS_NEW, TEXT);
  WIDTH = LIST->V10() - LIST->MARGIN_X - 0x10;
  X = ARG_X;
  LEFT = X - 0x10;
  LINE_Y = TextLineHeight(-1, 1.0f) + ((row_height(LIST) - TextLineHeight(-1, 1.0f)) >> 1);
  COLOR.r = 0xFF;
  COLOR.g = 0xFF;
  COLOR.b = 0xFF;
  COLOR.a = 0x33;
  LineDraw(LEFT, (s16)(Y + LINE_Y), (s16)(LEFT + WIDTH), (s16)(Y + LINE_Y), 0x10, &COLOR);
  StarsDraw(X + 0xC0, Y + 6 + OFFSET, EventBaseTalkStars(ENTRY->INDEX), 0x10);
}
#pragma pop
}

static inline InformationEntryData *entry_at(const Ctor801C41B4 *LIST, s32 INDEX) {
  EntryIterator ENTRY(LIST->ENTRIES.END.NEXT);
  advance(ENTRY, INDEX);
  return &*ENTRY;
}

// the host looks at the row as well
#ifdef __MWERKS__
#define NOTHING_SELECTED(LIST) ((LIST)->ENTRIES.COUNT == 0)
#else
#define NOTHING_SELECTED(LIST) ((LIST)->ENTRIES.at((LIST)->SELECTED) == NULL)
#endif

extern "C" {
// whether the conversation under the hand was heard already
s32 InfoListSelectedSeen(const Ctor801C41B4 *LIST) {
  if (NOTHING_SELECTED(LIST)) {
    return 0;
  }
  return EventBaseTalkSeen(entry_at(LIST, LIST->SELECTED)->INDEX);
}

// its number
s32 InfoListSelected(const Ctor801C41B4 *LIST) {
  if (NOTHING_SELECTED(LIST)) {
    return 0;
  }
  return entry_at(LIST, LIST->SELECTED)->INDEX;
}

// the text of its row
char *InfoListSelectedName(const Ctor801C41B4 *LIST) {
  InformationEntryData *ENTRY;
  if (NOTHING_SELECTED(LIST)) {
    return 0;
  }
  ENTRY = entry_at(LIST, LIST->SELECTED);
  if (ENTRY->UNIT != NULL) {
    return (char *)PersonGetName(ENTRY->UNIT->PERSON);
  }
  return MessageGet(EventBaseTalkTitle(ENTRY->INDEX));
}
}

static inline s32 plus_margin(s32 Y, const Ctor801C41B4 *LIST) { return Y + LIST->MARGIN_Y; }

extern "C" {
#pragma push
#pragma opt_propagation off
// where the help window points to, on the screen. V9 of its class
void InfoListGetHelpPlace(InformationSelectionPoint *PLACE, const Ctor801C41B4 *LIST) {
#ifdef __MWERKS__
  Pt8014071C ON_SCREEN;
  Pt8014071C CORNER;
  s32 ROW;
  s32 Y;
  LIST->V10();
  ROW = (s16)(LIST->SELECTED - LIST->TOP_ROW);
  Y = plus_margin(LIST->ROW_HEIGHT * ROW, LIST);
  CORNER.X = LIST->MARGIN_X;
  CORNER.Y = Y;
  *PLACE = *WindowToScreen(window_record(LIST), &ON_SCREEN, &CORNER);
#else
  const CtorSize POINT = LIST->V9();
  PLACE->v[0] = POINT.x;
  PLACE->v[1] = POINT.y;
#endif
}
#pragma pop

// its help, the same for all rows
char *InfoListGetHelp(void *) {
  return "MH_INFO_SELUNIT";
}
}

// the hand stays where it was if it can, with the rows around it
static inline void select_row(Ctor801C41B4 *LIST, u32 COUNT, s16 SELECTED) {
  s16 SHOWN;
  { u32 LAST = COUNT - 1; if ((u32)SELECTED > LAST) SELECTED = LAST; }
  if (SELECTED < 0) SELECTED = 0;
  SHOWN = LIST->V12();
  if (COUNT <= SHOWN) {
    LIST->SELECTED = SELECTED;
    LIST->TOP_ROW = 0;
  } else if (COUNT - LIST->TOP_ROW < SHOWN) {
    LIST->SELECTED = SELECTED;
    LIST->TOP_ROW = COUNT - SHOWN;
  } else if (LIST->TOP_ROW < SELECTED && SELECTED - LIST->TOP_ROW < SHOWN - 1) {
    LIST->SELECTED = SELECTED;
  } else if (SELECTED == 0) {
    LIST->TOP_ROW = SELECTED;
    LIST->SELECTED = SELECTED;
  } else {
    LIST->SELECTED = SELECTED;
    LIST->TOP_ROW = SELECTED - 1;
  }
}

#ifdef __MWERKS__
struct EntryPosition {
  Link *NODE;
  EntryPosition() {}
  EntryPosition(Link *P) : NODE(P) {}
};

// an entry as the original's class. a copy makes a model of its own
struct TalkEntry : InformationEntryData {
  TalkEntry(s32 NUMBER) { INDEX = NUMBER; SPRITE = 0; UNIT = 0; }
  TalkEntry(const InformationEntryData &OTHER, Unit802BB9C4 **SHOWN) {
    *SHOWN = OTHER.UNIT;
    INDEX = OTHER.INDEX;
    SPRITE = 0;
    UNIT = 0;
    if (*SHOWN != 0) {
      set_unit(*SHOWN);
    }
  }
  ~TalkEntry() {
    if (SPRITE) ActorDelete(SPRITE);
  }
  void set_unit(Unit802BB9C4 *SHOWN) {
    if (SPRITE != 0) {
      ActorDelete(SPRITE);
    }
    SPRITE = GActorCreate();
    SPRITE->parent = (GNode *)&SHOWN->SPR;
    SPRITE->flags |= ENTRY_MODEL_FLAGS;
    SPRITE->ANIMATION = AnimLoad(UnitGetAnimPath(SHOWN, 0));
    UNIT = SHOWN;
    SPRITE->f90 = (sptr)SHOWN;
    ActorPrepare(SPRITE);
  }
};

extern "C" {
void InfoEntriesErase(EntryPosition *NEXT, Member6C *ENTRIES, const EntryPosition &FIRST, const EntryPosition &LAST);
void InfoEntriesInsert(EntryPosition *INSERTED, Member6C *ENTRIES, const EntryPosition &POSITION, const InformationEntryData *SOURCE);
}

static inline void clear(Member6C *ENTRIES, Link *END) {
  EntryPosition NEXT;
  InfoEntriesErase(&NEXT, ENTRIES, EntryPosition(ENTRIES->END.NEXT), EntryPosition(END));
}

static inline void append(Member6C *ENTRIES, Link *END, const InformationEntryData &ENTRY) {
  EntryPosition INSERTED;
  InfoEntriesInsert(&INSERTED, ENTRIES, EntryPosition(END), &ENTRY);
}
#else
// a node with a copy of the unit's map model
static inline GNode *new_model(Unit802BB9C4 *UNIT) {
  GNode *MODEL = GActorCreate();
  if (MODEL != NULL) {
    MODEL->parent = &UNIT->SPR.NODE;
    MODEL->flags |= ENTRY_MODEL_FLAGS;
    MODEL->ANIMATION = AnimLoad(UnitGetAnimPath(UNIT, 0));
    MODEL->f90 = (sptr)UNIT;
    port_gnode_prepare(MODEL);
  }
  return MODEL;
}
#endif

extern "C" {
// makes the list again, with the conversations that are there now. a title that is the id of a person gets the unit
void InfoListFill(Ctor801C41B4 *LIST) {
  s32 COUNT;
  s16 SELECTED;
#ifdef __MWERKS__
  Link *END;
#endif
  int i;
  Unit802BB9C4 *UNIT;
  char *TITLE;
  u32 SIZE;

  SELECTED = selected_row(LIST);
#ifdef __MWERKS__
  END = &LIST->ENTRIES.END;
  clear(&LIST->ENTRIES, END);
  COUNT = EventCountBaseTalks();
  for (i = 0; i < COUNT; i++) {
    if (EventBaseTalkIsThere(i)) {
      TalkEntry ENTRY(i);
      TITLE = EventBaseTalkTitle(i);
      UNIT = 0;
      switch ((u8)IdGetKind(TITLE)) {
      case 5:
        break;
      case 1:
        UNIT = UnitGetByPID(TITLE);
        break;
      }
      if (UNIT) {
        ENTRY.set_unit(UNIT);
      }
      append(&LIST->ENTRIES, END, ENTRY);
    }
  }
#else
  LIST->ENTRIES.clear();
  COUNT = EventCountBaseTalks();
  for (i = 0; i < COUNT; i++) {
    if (!EventBaseTalkIsThere(i)) continue;
    InformationEntry *ENTRY = new InformationEntry{{}, {i, NULL, NULL}};
    TITLE = EventBaseTalkTitle(i);
    if (IdGetKind(TITLE) == 1) {
      UNIT = UnitGetByPID(TITLE);
      ENTRY->DATA.UNIT = UNIT;
      if (UNIT != NULL) {
        ENTRY->DATA.SPRITE = new_model(UNIT);
      }
    }
    LIST->ENTRIES.append(ENTRY);
  }
#endif
  SIZE = LIST->ENTRIES.COUNT;
  select_row(LIST, SIZE, SELECTED);
}

// the destructor of an entry
void *InfoEntryDestroy(void *OBJECT, s16 FLAGS) {
  InformationEntryData *ENTRY = (InformationEntryData *)OBJECT;
  if (ENTRY != NULL) {
    if (ENTRY->SPRITE != NULL) {
      ActorDelete(ENTRY->SPRITE);
    }
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}

// clears the depth of the whole screen for the models
void InfoListClearDepth(void) {
  GfxFillAlpha(PORT_2D_LEFT_INT(0), 0, PORT_SCREEN_W(0x260), 0x1C0, 0);
}

#ifndef __MWERKS__
void port_gfx2d_801D5EC0(void *) {
  InfoListClearDepth();
}
#endif
}

#ifdef __MWERKS__
// the destructors of the entries' list, one inside the other
static inline void destroy_nodes(Member6C *ENTRIES) {
  if (ENTRIES != NULL) {
    Link *END = &ENTRIES->END;
    (*(LinkIt<Link> (*)(Member6C *, LinkIt<Link>, LinkIt<Link>))&InfoEntriesErase)(ENTRIES, LinkIt<Link>(END->NEXT), LinkIt<Link>(END));
  }
}

static inline void destroy_base(Member6C *ENTRIES) {
  if (ENTRIES != NULL) {
    destroy_nodes(ENTRIES);
  }
}

static inline void destroy_entries(Member6C *ENTRIES) {
  if (ENTRIES != NULL) {
    destroy_base(ENTRIES);
  }
}

static inline void destroy_arrow(V8029F5E0 *ARROW) {
  if (ARROW != NULL) {
    *(void **)ARROW = VTABLE_ADDRESS_8028E1BC(__vt__9V8029F5E0);
    ARROW->V2();
  }
}

#endif

extern "C" {
// the destructor of the list
void *InfoListDestroy(Ctor801C41B4 *LIST, s16 FLAGS) {
#ifdef __MWERKS__
  if (LIST != NULL) {
    *(void **)LIST = __vt__12Ctor801C41B4;
    destroy_arrow(&LIST->DOWN_ARROW);
    destroy_arrow(&LIST->UP_ARROW);
    destroy_entries(&LIST->ENTRIES);
    ListWindowDestroy((Win8029C270 *)LIST, 0);
    if (FLAGS > 0) {
      __dl__FPv(LIST);
    }
  }
#else
  if (FLAGS > 0) delete LIST;
  else if (LIST != NULL) LIST->~Ctor801C41B4();
#endif
  return LIST;
}

// V10 of its class: the width of a row
s16 InfoListEntryWidth(Ctor801C41B4 *LIST) {
  return (s16)(LIST->CLIENT_RIGHT - LIST->CLIENT_LEFT);
}

void InfoListSetRows(Ctor801C41B4 *LIST, s16 ROWS) {
  LIST->SHOWN_ROWS = ROWS;
}

s16 InfoListGetRows(Ctor801C41B4 *LIST) {
  return LIST->SHOWN_ROWS;
}
}

#ifndef __MWERKS__
Member6C::~Member6C() { clear(); }

void Member6C::clear() {
  Link *LINK = END.NEXT;
  while (LINK != &END) {
    InformationEntry *ENTRY = reinterpret_cast<InformationEntry *>(LINK);
    LINK = LINK->NEXT;
    if (ENTRY->DATA.SPRITE != NULL) ActorDelete(ENTRY->DATA.SPRITE);
    delete ENTRY;
  }
  COUNT = 0;
  END.PREV = END.NEXT = &END;
}

void Member6C::append(InformationEntry *ENTRY) {
  ENTRY->LINK.PREV = END.PREV;
  ENTRY->LINK.NEXT = &END;
  END.PREV->NEXT = &ENTRY->LINK;
  END.PREV = &ENTRY->LINK;
  COUNT++;
}

const InformationEntry *Member6C::at(s16 INDEX) const {
  if (INDEX < 0 || (u32)INDEX >= COUNT) return NULL;
  const Link *LINK = END.NEXT;
  for (s16 i = 0; i < INDEX; i++) LINK = LINK->NEXT;
  return reinterpret_cast<const InformationEntry *>(LINK);
}

Ctor801C41B4::~Ctor801C41B4() {}
void Ctor801C41B4::V4(BasesListProc *OWNER) { InfoListDraw(this, OWNER); }
void Ctor801C41B4::V5(BasesListProc *OWNER) { InfoListDrawCursor(this, OWNER); }
void Ctor801C41B4::V6() { InfoListMoveCursor(this); }
void Ctor801C41B4::V7(BasesListProc *) { V6(); }

void Ctor801C41B4::V8() { InfoListLayOut(this); }

CtorSize Ctor801C41B4::V9() const {
  V10();
  const s16 ROW = SELECTED - TOP_ROW;
  const s16 Y = ROW_HEIGHT * ROW + MARGIN_Y;
  CtorSize POSITION = {MARGIN_X, Y};
  return client_position(POSITION);
}

s16 Ctor801C41B4::V10() const { return CLIENT_RIGHT - CLIENT_LEFT; }
void Ctor801C41B4::V11(s16 VALUE) { SHOWN_ROWS = VALUE; }
s16 Ctor801C41B4::V12() { return SHOWN_ROWS; }
void Ctor801C41B4::V13(s16 X, s16 Y, InformationEntryData *ENTRY) { InfoListDrawEntry(this, X, Y, ENTRY); }
void Ctor801C41B4::V14(BasesListProc *OWNER) { InfoListDrawFrame(this, OWNER); }
#endif

#ifdef __MWERKS__
extern "C" {
void abort(void);
s32 fprintf(void *STREAM, const char *FORMAT, ...);
#include <ansi_files.h>
}

inline void *operator new(PORT_SIZE_T, void *PLACE) {
  return PLACE;
}

struct EntryNode {
  EntryNode *PREV;
  EntryNode *NEXT;
  InformationEntryData ENTRY;
  void link_before(EntryNode *POSITION) {
    POSITION->PREV->NEXT = this;
    PREV = POSITION->PREV;
    POSITION->PREV = this;
    NEXT = POSITION;
  }
};

// frees the node again if the copy fails
struct NodeHolder {
  void *OWNER;
  EntryNode *NODE;
  NodeHolder(void *OWNER_, EntryNode *NODE_) : OWNER(OWNER_), NODE(NODE_) {}
  ~NodeHolder() {
    if (NODE != 0) {
      __dl__FPv(NODE);
    }
  }
  EntryNode *release() {
    EntryNode *RESULT = NODE;
    NODE = 0;
    return RESULT;
  }
};

extern "C" {
// inserts a copy of an entry in front of POSITION
void InfoEntriesInsert(EntryPosition *INSERTED, Member6C *ENTRIES, const EntryPosition &POSITION, const InformationEntryData *SOURCE) {
  void *END = &ENTRIES->END;
  Unit802BB9C4 *SHOWN;
  EntryNode *BLOCK = (EntryNode *)__nw__FUl(0x14);
  if (BLOCK == 0) {
    fprintf(&__files._stderr, "Memory allocation failure");
    abort();
  }
  {
    NodeHolder HOLDER(END, BLOCK);
    new (&HOLDER.NODE->ENTRY) TalkEntry(*SOURCE, &SHOWN);
    {
      EntryNode *NODE;
      (NODE = HOLDER.release())->link_before((EntryNode *)POSITION.NODE);
      ENTRIES->COUNT++;
      INSERTED->NODE = (Link *)NODE;
    }
  }
}
}
#endif
