#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/proto/text_draw.h"
#include "game/float_consts.h"
#include "game/native_vtbl.h"
#include "game/bases/bases_window_vtbl.h"
#include "game/menu/framed_menu_vtbl.h"
#include "game/bases/bag_vtables.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/game_new.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_frames.h"
#include "game/proto/tex_db.h"
#include "game/proto/sound_manager.h"
#include "game/strraw.h"
#include "game/bases/base_skill_list_anim_work.h"
#include "game/bases/bases_work.h"
#ifndef __MWERKS__
#include "game/menu/window_member_actions.h"
#include "game/bases/skill_list_window.h"
#endif
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/proto/icon_sheet.h"
#include "game/text/text_colors.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the numbers of this file, each named by its value
static const u32 lbl_80378970__raw = 0xBF800000;
#define K_MINUS_1 (*(const f32 *)&lbl_80378970__raw)
static const u32 lbl_80378974__raw = 0x3F800000;
#define K_1 (*(const f32 *)&lbl_80378974__raw)
static const u32 lbl_80378978__raw = 0x40000000;
#define K_2 (*(const f32 *)&lbl_80378978__raw)
static const u32 lbl_8037897C__raw = 0x00000000;
#define K_0 (*(const f32 *)&lbl_8037897C__raw)
static const u32 lbl_80378980__raw = 0x41000000;
#define K_8 (*(const f32 *)&lbl_80378980__raw)
static const u32 lbl_80378984__raw = 0xC2000000;
#define K_MINUS_32 (*(const f32 *)&lbl_80378984__raw)
static const u32 lbl_80378988__raw = 0x42000000;
#define K_32 (*(const f32 *)&lbl_80378988__raw)
static const u32 lbl_8037898C__raw = 0xC0000000;
#define K_MINUS_2 (*(const f32 *)&lbl_8037898C__raw)
static const u32 lbl_80378990__raw = 0x40400000;
#define K_3 (*(const f32 *)&lbl_80378990__raw)
static const u32 lbl_80378994__raw = 0x3FC00000;
#define K_1_5 (*(const f32 *)&lbl_80378994__raw)
static void tu_pool_lbl_8027FDE8(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "-";
  P[4] = "C";
  P[5] = "B";
  P[6] = "A";
  P[7] = "#E%s";
  P[8] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[9] = "basic_string::append results in string > max_size";
  P[10] = "basic_string::length error.  Resizing out of range\012";
  P[11] = "Memory allocation failure";
}

/* tu file SkillInfoDraw */
#pragma push
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#include "game/menu/window_record_view.h"
typedef StrRaw Str;
extern "C" {
void Gfx2DStateBegin(void);
void Gfx2DStateSetCall(sptr SETUP, void *ARGUMENT);
void Gfx2DCallSetClip(void *RECT, void *ARGUMENT);
void Gfx2DStateMoveDepth(f32 Z);
void Gfx2DStateTexture(void *TEXTURE, u16 FLAGS);
void Gfx2DStateEnd(void);
u8 *SkillGetInfo(void *SKILL);
u8 *FontNextLetter(u8 *TEXT);

void __dt__3StrFv(Str *STRING, s16 DELETES);
void Gfx2DStateClearCall(void);
}

static inline void clear_string(Str *STRING) {
#ifdef __MWERKS__
  STRING->cap = 0;
  STRING->size = 0;
  STRING->data = 0;
  STRING->cap = 0;
#else
  *STRING = Str{};
#endif
}

static inline void set_corners(Pt8014071C *START, Pt8014071C *END, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  START->X = LEFT;
  START->Y = TOP;
  END->X = RIGHT;
  END->Y = BOTTOM;
}

#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma force_active on
// draws the window with the name and the description of a skill
#ifdef __MWERKS__
extern "C" void SkillInfoDraw(register V8029B874 *WINDOW, BasesListProc *OWNER)
#else
extern "C" void SkillInfoDraw(V8029B874 *WINDOW, BasesListProc *OWNER)
#endif
{
  void *SKILL;
  s16 X;
  s16 Y;
  s16 OFFSET;
  u8 *TEXT;

  SKILL = WINDOW->SKILL;
  WINDOW->V10(OWNER);
  WINDOW->V3(OWNER);
#ifdef __MWERKS__
  set_corners(&WINDOW->CLIP_START, &WINDOW->CLIP_END, 0, 0, WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_START, &WINDOW->CLIP_START);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_END, &WINDOW->CLIP_END);
  Gfx2DStateBegin();
  Gfx2DStateSetCall((sptr)Gfx2DCallSetClip, &WINDOW->CLIP_START);
#else
  {
    const CtorSize START = WINDOW->client_position(CtorSize{0, 0});
    const CtorSize END = WINDOW->client_position(CtorSize{(s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT), (s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP)});
    set_corners(&WINDOW->CLIP_START, &WINDOW->CLIP_END, START.x, START.y, END.x, END.y);
  }
  Gfx2DStateBegin();
  port_gfx2d_clip(&WINDOW->CLIP_START);
#endif
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
#ifdef __MWERKS__
  asm { mr r11, WINDOW; mr WINDOW, r11 }
  asm { mr r10, WINDOW; mr WINDOW, r10 }
#endif
  X = WINDOW->MARGIN_X;
  Y = WINDOW->MARGIN_Y;
  WINDOW->V9(X, Y, SKILL);
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  // the description starts two lines below the name. a line of it goes up to the line break or the end
  OFFSET = (0x1A - TextLineHeight(-1, K_1)) >> 1;
  Y = Y + (OFFSET + TextLineHeight(-1, K_1) * 2);
  TEXT = SkillGetInfo(SKILL);
  for (;;) {
    Str LINE;
    u8 COMPLETE;
    clear_string(&LINE);
    COMPLETE = 0;
    while (!COMPLETE) {
      switch ((s8)*TEXT) {
      case '\n':
      case '\0':
        StrAppendFill((StrBytes *)&LINE, 1, 0);
        COMPLETE = 1;
        break;
      default: {
        u8 *NEXT_CHARACTER = FontNextLetter(TEXT);
        while (TEXT != NEXT_CHARACTER) {
          StrAppendFill((StrBytes *)&LINE, 1, (s8)*TEXT);
          TEXT++;
        }
        break;
      }
      }
    }
    TextQueue(X, Y, TEXT_WHITE, "#E%s", StrChars(&LINE));
    s32 CODE = *TEXT;
    // keep the byte in r3 through the signed terminator test.
    if ((u8)(u64)CODE == '\n') {
      Y += 0x1A;
      __dt__3StrFv(&LINE, -1);
    } else if ((s8)CODE == '\0') {
      __dt__3StrFv(&LINE, -1);
      break;
    } else {
      __dt__3StrFv(&LINE, -1);
    }
    TEXT++;
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}
#pragma pop

/* tu file SkillInfoDrawFrame */
#pragma push
#pragma cplusplus on
#include "game/proto/bases_draw.h"
#include "game/vslots.h"
#pragma force_active on
// draws its frame
extern "C" void SkillInfoDrawFrame(V8029C298 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  ItemHelpFrameDraw(0, 0, (s16)(WINDOW->RIGHT - WINDOW->LEFT), (s16)(WINDOW->BOTTOM - WINDOW->TOP), 0xB3, 0x10);
}
#pragma pop

/* tu file SkillInfoDrawSkill */
#pragma push
#pragma cplusplus on
#include "game/gxcolor.h"
extern "C" {
char *SkillGetName(void *SKILL);
#ifdef __MWERKS__
s32 *TextColorGet(u8 COLOR);
void Gfx2DSetGXColor(s32 *);
#else
GXColor *TextColorGet(u8 COLOR);
void Gfx2DSetGXColor(GXColor COLOR);
#endif
void Gfx2DSetShadow(u8 SHADOW, f32 DISTANCE);
void Gfx2DSetNumber(s32 X, s32 Y, s32 ALIGN, u8 SIGN, s32 NUMBER);
void Gfx2DEndDraw(void);
void Gfx2DBeginDraw(u8 KIND);
}
#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#endif
#include "game/system/database_tables.h"

#pragma use_lmw_stmw on
#pragma force_active on
// draws the icon, the name and the cost of a skill
extern "C" void SkillInfoDrawSkill(V8029B874 *WINDOW, s32 X, s32 Y, Tbl80375488 *SKILL) {
  s16 LEFT;
  s16 TOP;
  s16 OFFSET;
  s32 TEXT_Y;
#ifdef __MWERKS__
  s32 COLOR;
#endif
  char *NAME;

  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  OFFSET = (0x1A - TextLineHeight(-1, K_1)) >> 1;
  NAME = SkillGetName(SKILL);
  LEFT = X;
  TOP = Y;
  TEXT_Y = TOP + OFFSET;
  TextQueue(LEFT + 0x20, TEXT_Y, TEXT_WHITE, "#E%s", NAME);
  Gfx2DBeginDraw(6);
#ifdef __MWERKS__
  COLOR = *TextColorGet(TEXT_WHITE);
  Gfx2DSetGXColor(&COLOR);
#else
  Gfx2DSetGXColor(*TextColorGet(TEXT_WHITE));
#endif
  Gfx2DSetShadow(1, K_2);
  Gfx2DSetNumber(LEFT + (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - WINDOW->MARGIN_X * 2, TEXT_Y, 0, 0, SKILL->COST);
  Gfx2DEndDraw();
  IconSheetDraw(lbl_802FA830, LEFT, TOP, SKILL->ICON);
}
#pragma pop

/* tu file LearnableListDrawFrame */
#pragma push
#pragma cplusplus on

#include "game/menu/win_bounds.h"

extern "C" {
#pragma push
#pragma force_active on
// the list of the skills a unit can learn
void LearnableListDrawFrame(WinBox *WINDOW) {
  WINDOW->v2();
  SkillListFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xB3, 0x10);
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LearnableListDrawSkill */
#pragma push
#pragma cplusplus on
#include "game/unit/unit_record.h"
#include "game/bases/skill_list_window.h"
extern "C" s32 UnitGetTakenCapacity(Unit802BB9C4 *UNIT);

#pragma use_lmw_stmw on
#pragma force_active on
// draws a row of that list: the icon, the name and the cost, grey when it can't be picked. the number alone is grey when the
// unit has too little capacity left for it
extern "C" void LearnableListDrawSkill(EducationItemList *WINDOW, s32 X, s32 Y, s32 Z, Tbl80375488 *SKILL, u8 CAN_PICK) {
  register s32 TEXT_Y;
  s16 LEFT;
  s16 TOP;
  u8 COLOR;
  register s32 OFFSET;
  s32 COST;
  s32 CAPACITY;
  u8 NUMBER_COLOR;
  char *NAME;
  Unit802BB9C4 *UNIT;

  COLOR = CAN_PICK != 0;
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  OFFSET = (0x20 - TextLineHeight(-1, K_1)) >> 1;
  // keep the shift and narrowing in separate allocation webs
#ifdef __MWERKS__
  asm { extsh TEXT_Y, OFFSET }
#else
  TEXT_Y = (s16)OFFSET;
#endif
  NAME = SkillGetName(SKILL);
  LEFT = X;
  TOP = Y;
  TEXT_Y = TOP + TEXT_Y;
#ifdef __MWERKS__
  (*(void (*)(s16 X, s16 Y, u8 COLOR, const char *FORMAT, ...))&(*(void (*)(s16 X, s16 Y, u8 COLOR, const char *FORMAT, ...))&TextQueue))(LEFT + 0x20, TEXT_Y, COLOR, "#E%s", NAME);
#else
  TextQueue(LEFT + 0x20, TEXT_Y, COLOR, "#E%s", NAME);
#endif
  UNIT = WINDOW->UNIT;
  NUMBER_COLOR = COLOR;
  if (CAN_PICK) {
    COST = SKILL->COST;
    CAPACITY = UNIT->CLASS->CAPACITY;
    if (COST > CAPACITY - (u16)UnitGetTakenCapacity(UNIT)) {
      NUMBER_COLOR = TEXT_GREY;
    }
  }
  Gfx2DBeginDraw(6);
  {
#ifdef __MWERKS__
    s32 RGBA = *TextColorGet(NUMBER_COLOR);
    Gfx2DSetGXColor(&RGBA);
#else
    Gfx2DSetGXColor(*TextColorGet(NUMBER_COLOR));
#endif
  }
  Gfx2DSetShadow(1, K_2);
  Gfx2DSetNumber(LEFT + (s16)((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) / WINDOW->COLUMNS) - WINDOW->MARGIN_X * 2 - 0x18, TEXT_Y, 0, 0, SKILL->COST);
  Gfx2DEndDraw();
  IconSheetDraw(lbl_802FA830, LEFT, TOP, SKILL->ICON);
}
#pragma pop

/* tu file LearnableListCanPick */
#pragma push
#pragma cplusplus on

extern "C" u8 UnitTstSkill(void *arg0, u8 arg1);

#pragma force_active on
// whether a skill in the list can be picked, by default when the unit doesn't have it yet
extern "C" s32 LearnableListCanPick(EducationItemList *WINDOW, SkillAnimEntry *ENTRY) {
  u8 (*FILTER)(void *, s32) = WINDOW->ALLOWS;
  if (FILTER != NULL) {
    return FILTER(ENTRY, WINDOW->ALLOWS_ARGUMENT) != 0;
  }
  return UnitTstSkill(WINDOW->UNIT->SKILLS, ENTRY->ID) != 0 ? 0 : 1;
}
#pragma pop

/* tu file SkillListInput */
#pragma push
#pragma cplusplus on
#ifdef __MWERKS__

#include "game/menu/vslots8.h"

struct Node {
  Node *PREV;
  Node *NEXT;
  VSlots8 *ITEM;
};

PORT_C_BEGIN
extern const ItemFn lbl_8029B868;
PORT_C_END

template <class F> inline F for_each_node(Node *FIRST, Node *LAST, F ACTION) {
  for (; FIRST != LAST; FIRST = FIRST->NEXT) {
    ACTION.operator()(FIRST->ITEM);
  }
  return ACTION;
}

struct Owner {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  u8 PAD4[0x3C];
  Node END;
};

#pragma push
#pragma force_active on
// the input of the list: its cursor, then the input of its children with the same flags
extern "C" void SkillListInput(Owner *WINDOW, s32 FLAGS) {
  WINDOW->v6();
  Binder ACTION(lbl_8029B868, FLAGS);
  Node *END = &WINDOW->END;
  for_each_node(END->NEXT, END, ACTION);
}
#pragma pop

#pragma push
#pragma force_active off
static void SEED_80378980(f32 *P) {
  P[0] = K_0;
  P[1] = K_8;
}
#pragma pop
#else

void Ctor801C189C::input_with_flags(s32 FLAGS) {
  V6();
  port_apply_window_action(ELEMENTS, WindowInputAction(FLAGS));
}

PORT_C_ENTRY void SkillListInput(Ctor801C189C *WINDOW, s32 FLAGS) {
  WINDOW->input_with_flags(FLAGS);
}

#endif
#pragma pop

/* tu file SkillListMoveCursor */
#pragma push
#pragma cplusplus on
#include "game/list_link.h"
#pragma force_active off

#include "game/menu/window_scrollbar.h"
#pragma always_inline on
// left and right move inside a row, up and down slide the rows along when the cursor comes to the first or the last one shown,
// and the arrow on that side jumps. it goes around at every edge, but only with a new press
static inline void step(Ctor801C189C *WINDOW, s16 COLUMNS, s16 COUNT, s16 ROW, s16 ROWS, s16 COLUMN, s16 SHOWN, s16 BEFORE) {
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
        if (WINDOW->SELECTED > COLUMNS - 1) {
          if ((s16) (WINDOW->SELECTED / COLUMNS) - WINDOW->TOP_ROW == 0) {
            WINDOW->TOP_ROW--;
            WINDOW->SLIDE = K_MINUS_32;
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
        if ((s16) (WINDOW->SELECTED / COLUMNS) < ROWS - 1) {
          if (SHOWN - 1 == (s16) (WINDOW->SELECTED / COLUMNS) - WINDOW->TOP_ROW) {
            WINDOW->TOP_ROW++;
            WINDOW->SLIDE = K_32;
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

// while an event plays the pad belongs to its script
static inline u8 event_has_input(void) {
  u8 HAS = 0;
  if ((lbl_803753B0 & 0x10) && !(lbl_803753B0 & 0x20)) HAS = 1;
  return HAS;
}

#ifdef __MWERKS__
static inline const s16 &selected_entry(const Ctor801C189C *WINDOW) { return WINDOW->SELECTED; }
static inline s32 columns_of(Ctor801C189C *WINDOW) { return WINDOW->COLUMNS; }
static inline s16 top_row(const Ctor801C189C *WINDOW) { return WINDOW->TOP_ROW; }

#pragma opt_lifetimes off
#pragma push
#pragma force_active on
// moves the cursor of the list, and the scroll bar with it
extern "C" void SkillListMoveCursor(Ctor801C189C *WINDOW) {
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
  ScrollBarMove(WINDOW->SCROLLBAR, top_row(WINDOW) * 32 - (s32) WINDOW->SLIDE);
}
#pragma pop
#else
s16 Ctor801C189C::visible_rows() const {
  return ((s16)(CLIENT_BOTTOM - CLIENT_TOP) - MARGIN_Y * 2) / 32;
}

// LearnableListGetRowCount, slot 10 of the skill list's own table: only the top margin counts, so a sixth row fits
s16 EducationItemList::visible_rows() const {
  return ((s16)(CLIENT_BOTTOM - CLIENT_TOP) - MARGIN_Y) / 32;
}

void Ctor801C189C::V6() {
  const s16 COUNT = ENTRIES.COUNT;
  if (COLUMNS > 0 && !event_has_input()) {
    const s16 ROWS = (COUNT + COLUMNS - 1) / COLUMNS;
    const s16 SHOWN = visible_rows();
    const s16 BEFORE = SELECTED;
    step(this, COLUMNS, COUNT, SELECTED / COLUMNS, ROWS, SELECTED % COLUMNS, SHOWN < ROWS ? SHOWN : ROWS, BEFORE);
    if (BEFORE != SELECTED) SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
  }
  if (SCROLLBAR) SCROLLBAR->move(TOP_ROW * 32 - (s32)SLIDE);
}

PORT_C_ENTRY void SkillListMoveCursor(Ctor801C189C *WINDOW) {
  WINDOW->V6();
}
#endif
#pragma pop

/* tu file SkillListDrawCursor */
#pragma push
#pragma cplusplus on
#ifdef __MWERKS__
struct Receiver801368F0 { virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); };
typedef void (Receiver801368F0::*Method801368F0)(void *);
PORT_C_BEGIN
extern Method801368F0 lbl_8029B85C;
PORT_C_END
typedef LinkVal<Receiver801368F0 *> Node801368F0;
typedef LinkValHead<Receiver801368F0 *> ChildList801368F0;
struct Apply801368F0 {
  Method801368F0 METHOD;
  void *ARGUMENT;
  Apply801368F0(Method801368F0 M, void *A) : METHOD(M), ARGUMENT(A) {}
  void operator()(Receiver801368F0 *OBJECT) { (OBJECT->*METHOD)(ARGUMENT); }
};
static inline void each(Node801368F0 *FIRST, Node801368F0 *LAST, Apply801368F0 ACTION) {
  for (; FIRST != LAST; FIRST = FIRST->NEXT) ACTION(FIRST->VAL);
}
#pragma use_lmw_stmw on

static inline u8 takes_input(BasesListProc *OWNER) {
  u8 TAKES = 0;
  if (PROC_OF(OWNER)->HOLD == 0 && PROC_OF(OWNER)->FREEZE == 0) TAKES = 1;
  return TAKES;
}
// the pad works on this window, the last one of its owner
static inline u8 has_input(BasesListProc *OWNER, Ctor801C189C *WINDOW) {
  u8 HAS = 0;
  if (takes_input(OWNER) != 0) {
    void *TOP;
    const LinkList *LIST = &OWNER->W.LIST;
    if (LIST->COUNT != 0) TOP = ((LinkPtr *)LIST->END.PREV)->VAL; else TOP = NULL;
    if (TOP == WINDOW) HAS = 1;
  }
  return HAS;
}
#pragma opt_common_subs off
static inline s32 cell_width(Ctor801C189C *WINDOW) {
  return (s16)((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) / WINDOW->COLUMNS);
}
#pragma push
#pragma force_active on
// draws the cursor of the list and the panel behind its row, then what its children draw on top
extern "C" void SkillListDrawCursor(Ctor801C189C *WINDOW, BasesListProc *OWNER) {
  s16 CURSOR_X;
  s32 WIDTH;
  s16 X;
  s16 Y;
  s32 LEFT;
  s32 TOP;
  WINDOW->V3(OWNER);
  CURSOR_X = WINDOW->CURSOR_X;
  WIDTH = cell_width(WINDOW);
  LEFT = WIDTH * (s16) (WINDOW->SELECTED % WINDOW->COLUMNS);
  LEFT += WINDOW->MARGIN_X;
  X = LEFT;
  TOP = (s16) ((s16) (WINDOW->SELECTED / WINDOW->COLUMNS) - WINDOW->TOP_ROW) * 32;
  Y = TOP + WINDOW->MARGIN_Y;
  if ((CURSOR_X < 0) || (WINDOW->CURSOR_Y < 0)) {
    WINDOW->CURSOR_X = X;
    WINDOW->CURSOR_Y = Y;
  } else {
    WINDOW->CURSOR_X = (s16) ((s32) (CURSOR_X + X + 1) >> 1);
    WINDOW->CURSOR_Y = (s16) ((s32) (WINDOW->CURSOR_Y + Y + 1) >> 1);
  }
  if ((WINDOW->SHOW_CURSOR != 0) && (WINDOW->ENTRIES.COUNT != 0U)) {
    u8 ACTIVE = has_input(OWNER, WINDOW);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_2);
    Gfx2DStateEnd();
    DrawMovingHand((s32) WINDOW->CURSOR_X, WINDOW->CURSOR_Y + (s16) ((s32) (0x20 - TextLineHeight(-1, K_1)) >> 1), ACTIVE);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_3);
    Gfx2DStateEnd();
    DrawMenuGlow((WIDTH >> 1) + (X - WINDOW->MARGIN_X), Y + 0x10, (s32) WIDTH, 0x18, 0x19U, 0x4CU, ACTIVE);
  }
  Apply801368F0 ACTION(lbl_8029B85C, OWNER);
  each(((ChildList801368F0 *)WINDOW->F3C)->NEXT, (Node801368F0 *)&((ChildList801368F0 *)WINDOW->F3C)->PREV, ACTION);
}
#pragma pop
#else

static bool window_has_input(BasesListProc *OWNER, const V8029C298 *WINDOW) {
  if (OWNER == NULL || (PROC_OF(OWNER))->HOLD || (PROC_OF(OWNER))->FREEZE) return false;
  const LinkList &LIST = OWNER->W.LIST;
  return LIST.COUNT != 0 && reinterpret_cast<const LinkPtr *>(LIST.END.PREV)->VAL == WINDOW;
}

void Ctor801C189C::V5(BasesListProc *OWNER) {
  V3(OWNER);
  if (COLUMNS > 0) {
    const s32 WIDTH = (s16)(CLIENT_RIGHT - CLIENT_LEFT) / COLUMNS;
    const s16 X = WIDTH * (SELECTED % COLUMNS) + MARGIN_X;
    const s16 Y = (SELECTED / COLUMNS - TOP_ROW) * 32 + MARGIN_Y;
    if (CURSOR_X < 0 || CURSOR_Y < 0) {
      CURSOR_X = X;
      CURSOR_Y = Y;
    } else {
      CURSOR_X = (CURSOR_X + X + 1) >> 1;
      CURSOR_Y = (CURSOR_Y + Y + 1) >> 1;
    }
    if (SHOW_CURSOR && ENTRIES.COUNT != 0) {
      const u8 ACTIVE = window_has_input(OWNER, this);
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(K_MINUS_2);
      Gfx2DStateEnd();
      DrawMovingHand(CURSOR_X, CURSOR_Y + ((0x20 - TextLineHeight(-1, K_1)) >> 1), ACTIVE);
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(K_3);
      Gfx2DStateEnd();
      DrawMenuGlow((WIDTH >> 1) + X - MARGIN_X, Y + 0x10, WIDTH, 0x18, 0x19U, 0x4CU, ACTIVE);
    }
  }
  port_apply_window_action(ELEMENTS, WindowUpdateAction(OWNER));
}

PORT_C_ENTRY void SkillListDrawCursor(Ctor801C189C *WINDOW, BasesListProc *OWNER) {
  WINDOW->V5(OWNER);
}

#endif
#pragma pop

/* tu file SkillListDraw */
#pragma push
#pragma cplusplus on
#ifdef __MWERKS__
#pragma use_lmw_stmw on
#pragma force_active off
typedef Pt8014071C Point;
struct Rect {
  Point MIN; Point MAX;
  void set(s16 X0, s16 Y0, s16 X1, s16 Y1) {
    MIN.X = X0; MIN.Y = Y0; MAX.X = X1; MAX.Y = Y1;
  }
};
// the drawing slot of a child window, called through a pointer to it
typedef void (Ctor801C189C::*DrawSlot)(BasesListProc *);
struct ChildNode { ChildNode *PREV; ChildNode *NEXT; void *VALUE; };
struct ChildList { u32 COUNT; Link END; };
struct MemFun {
  DrawSlot SLOT;
  MemFun(DrawSlot S) : SLOT(S) {}
  void operator()(Ctor801C189C *CHILD, BasesListProc *OWNER) const { (CHILD->*SLOT)(OWNER); }
};
struct Bind {
  MemFun ACTION;
  BasesListProc *OWNER;
  Bind(const MemFun &A, BasesListProc *const &O) : ACTION(A), OWNER(O) {}
  void operator()(Ctor801C189C *const &CHILD) const { ACTION(CHILD, OWNER); }
};
static inline Bind for_each_child(ChildNode *FIRST, const ChildNode *LAST, Bind ACTION) {
  for (; FIRST != LAST; FIRST = FIRST->NEXT) {
    ACTION((Ctor801C189C *)FIRST->VALUE);
  }
  return ACTION;
}
extern "C" {
extern DrawSlot lbl_8029B850;
}
#define EPSILON (__float_epsilon[0])

#pragma push
#pragma opt_common_subs off
extern "C" {
static inline s16 sign(s16 VALUE) {
  if (VALUE < 0) return -1;
  return VALUE > 0;
}
// while the rows slide one more is drawn, above for a slide down and below for one up
static inline s32 last_row(s16 END, s16 DIRECTION) { return DIRECTION < 0 ? END + 1 : END; }
static inline s32 first_row(s16 DIRECTION) { return DIRECTION > 0 ? -1 : 0; }
struct EntryIterator {
  ChildNode *NODE;
  EntryIterator() {}
  EntryIterator(ChildNode *N) : NODE(N) {}
  EntryIterator &operator++() { NODE = NODE->NEXT; return *this; }
  EntryIterator &operator--() { NODE = NODE->PREV; return *this; }
  void *&operator*() const { return NODE->VALUE; }
};
static inline void advance(EntryIterator &ENTRY, s16 COUNT) {
  if (COUNT >= 0) {
    for (; COUNT > 0; --COUNT) ++ENTRY;
  } else {
    for (; COUNT < 0; ++COUNT) --ENTRY;
  }
}
// eight pixels a tick
static inline void slide_on(Ctor801C189C *WINDOW, f32 SLIDE) {
  f32 NEXT;
  if (SLIDE < K_0) {
    NEXT = WINDOW->SLIDE + K_8;
    WINDOW->SLIDE = NEXT;
    if (NEXT >= -EPSILON) WINDOW->SLIDE = K_0;
  } else if (SLIDE > K_0) {
    NEXT = WINDOW->SLIDE - K_8;
    WINDOW->SLIDE = NEXT;
    if (NEXT <= EPSILON) WINDOW->SLIDE = K_0;
  }
}
static inline s16 width_of_cell(const Ctor801C189C *WINDOW, s16 COLUMNS) { s16 WIDTH = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) / COLUMNS; return WIDTH; }
static inline bool below_last(int LAST, s16 TOP) { return TOP < LAST; }
static inline s32 column_count(const Ctor801C189C *WINDOW) { return WINDOW->COLUMNS; }
static inline s16 first_shown(const Ctor801C189C *WINDOW) { return WINDOW->TOP_ROW; }
static inline f32 slide_left(const Ctor801C189C *WINDOW) { return WINDOW->SLIDE; }
#pragma push
#pragma force_active on
// draws the list: its frame, the rows cut off at its edges, the two arrows, the scroll bar and its children
void SkillListDraw(Ctor801C189C *WINDOW, BasesListProc *OWNER) {
  s16 WIDTH;
  s16 SLIDE_STEP;
  s32 DIRECTION;
  f32 SLIDE;
  s32 CELL_X;
  s32 CELL_Y;
  EntryIterator ENTRY;
  u32 IN_ROW;
  s32 LAST_COLUMN;
  s32 OFFSET;
  s16 INDEX;
  s16 ROW;
  s16 LAST_ROW;
  s16 Y;
  s16 COLUMN;
  s16 X;
  s16 COLUMNS;
  s16 ROWS;
  Point * MIN;
  Point * MAX;
  WINDOW->draw_frame();
  WINDOW->V3(OWNER);
  MIN = &((Rect *)WINDOW->CLIP)->MIN;
  ((Rect *)WINDOW->CLIP)->set(0, 0, (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT), (s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP));
  WindowToScreen(window_record(WINDOW), MIN, MIN);
  MAX = &((Rect *)WINDOW->CLIP)->MAX;
  WindowToScreen(window_record(WINDOW), MAX, MAX);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateSetCall((sptr)Gfx2DCallSetClip, WINDOW->CLIP);
  Gfx2DStateEnd();
  COLUMNS = column_count(WINDOW);
  ROWS = WINDOW->visible_rows();
  SLIDE = slide_left(WINDOW);
  SLIDE_STEP = (s16) SLIDE;
  INDEX = column_count(WINDOW) * first_shown(WINDOW);
  WIDTH = width_of_cell(WINDOW, column_count(WINDOW));
  slide_on(WINDOW, SLIDE);
  DIRECTION = sign(SLIDE_STEP);
  if ((DIRECTION > 0) && ((INDEX - COLUMNS) >= 0)) {
    INDEX -= COLUMNS;
  }
  ENTRY = EntryIterator((ChildNode *)WINDOW->ENTRIES.END.NEXT);
  advance(ENTRY, INDEX);
  ROW = first_row(DIRECTION);
  LAST_ROW = last_row(ROWS, DIRECTION);
  OFFSET = SLIDE_STEP;
  CELL_Y = OFFSET + ROW * 32;
  for (; ROW < LAST_ROW; CELL_Y += 32, ++ROW) {
    COLUMN = 0;
    CELL_X = 0;
    Y = CELL_Y + WINDOW->MARGIN_Y;
    for (; COLUMN < COLUMNS; ++COLUMN, ++INDEX, CELL_X += WIDTH, ++ENTRY) {
      if ((u32)INDEX >= WINDOW->ENTRIES.COUNT) goto DONE;
      X = CELL_X + WINDOW->MARGIN_X;
      WINDOW->draw_item(X, Y, -1, *ENTRY, WINDOW->can_pick(*ENTRY));
    }
  }
DONE:
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_2);
  Gfx2DStateEnd();
  IN_ROW = COLUMNS;
  LAST_COLUMN = IN_ROW - 1;
  s16 ROW_COUNT = (LAST_COLUMN + WINDOW->ENTRIES.COUNT) / (u32)IN_ROW;
  WINDOW->UP_ARROW.SHOWN = WINDOW->TOP_ROW > 0;
  WINDOW->DOWN_ARROW.SHOWN = below_last(ROW_COUNT - WINDOW->visible_rows(), first_shown(WINDOW));
  WINDOW->UP_ARROW.draw_arrow(0x10);
  WINDOW->DOWN_ARROW.draw_arrow(0x10);
  WINDOW->SCROLLBAR->set(((LAST_COLUMN + WINDOW->ENTRIES.COUNT) / (u32)IN_ROW) * 32,
    ROWS * 32, WINDOW->TOP_ROW * 32 - OFFSET);
  Bind ACTION(MemFun(lbl_8029B850), OWNER);
  for_each_child((ChildNode *)((ChildList *)WINDOW->F3C)->END.NEXT, (const ChildNode *)&((ChildList *)WINDOW->F3C)->END, ACTION);
}
#pragma pop
}
#pragma pop
#else

void Ctor801C189C::draw_frame(BasesListProc *OWNER) {
  V2(OWNER);
  AllSkillsFrameDraw(0, 0, RIGHT - LEFT, BOTTOM - TOP, 0xB3, 0x10);
}

void EducationItemList::draw_frame(BasesListProc *OWNER) {
  V2(OWNER);
  SkillListFrameDraw(0, 0, RIGHT - LEFT, BOTTOM - TOP, 0xB3, 0x10);
}

void Ctor801C189C::draw_item(s16 X, s16 Y, u8 *SKILL) {
  const u8 CAN_PICK = ALLOWS ? ALLOWS(SKILL, ALLOWS_ARGUMENT) != 0 : ((const SkillAnimEntry *)SKILL)->ICON != 0;
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  TextQueue(X + 0x20, Y + 4, CAN_PICK, "#E%s", SkillGetName(SKILL));
  Gfx2DBeginDraw(6);
  Gfx2DSetGXColor(*TextColorGet(CAN_PICK));
  Gfx2DSetShadow(1, K_2);
  Gfx2DSetNumber(X + 0x20, Y + 8, 0, 0, ((const SkillAnimEntry *)SKILL)->COST);
  Gfx2DEndDraw();
  IconSheetDraw(lbl_802FA830, X, Y, ((const SkillAnimEntry *)SKILL)->ICON);
}

void EducationItemList::draw_item(s16 X, s16 Y, u8 *SKILL) {
  const u8 CAN_PICK = ALLOWS ? ALLOWS(SKILL, ALLOWS_ARGUMENT) != 0 :
    UNIT != NULL && !UnitTstSkill(UNIT->SKILLS, ((const SkillAnimEntry *)SKILL)->ID);
  const u8 COST = ((const SkillAnimEntry *)SKILL)->COST;
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  const s16 TEXT_Y = Y + ((0x20 - TextLineHeight(-1, K_1)) >> 1);
  TextQueue(X + 0x20, TEXT_Y, CAN_PICK, "#E%s", SkillGetName(SKILL));
  const u8 COLOR = CAN_PICK && UNIT != NULL && COST <= UNIT->CLASS->CAPACITY - (u16)UnitGetTakenCapacity(UNIT);
  Gfx2DBeginDraw(6);
  Gfx2DSetGXColor(*TextColorGet(COLOR));
  Gfx2DSetShadow(1, K_2);
  Gfx2DSetNumber(X + (s16)(CLIENT_RIGHT - CLIENT_LEFT) / COLUMNS - MARGIN_X * 2 - 0x18, TEXT_Y, 0, 0, COST);
  Gfx2DEndDraw();
  IconSheetDraw(lbl_802FA830, X, Y, ((const SkillAnimEntry *)SKILL)->ICON);
}

void Ctor801C189C::V4(BasesListProc *OWNER) {
  draw_frame(OWNER);
  V3(OWNER);
  const CtorSize START = client_position(CtorSize());
  CtorSize SIZE;
  SIZE.x = CLIENT_RIGHT - CLIENT_LEFT;
  SIZE.y = CLIENT_BOTTOM - CLIENT_TOP;
  const CtorSize END_CORNER = client_position(SIZE);
  CLIP = Rect16{START.x, START.y, END_CORNER.x, END_CORNER.y};
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  port_gfx2d_clip(&CLIP);
  Gfx2DStateEnd();
  const s16 OFFSET = SLIDE;
  if (SLIDE < K_0) {
    SLIDE += K_8;
    if (SLIDE >= -__float_epsilon[0]) SLIDE = K_0;
  } else if (SLIDE > K_0) {
    SLIDE -= K_8;
    if (SLIDE <= __float_epsilon[0]) SLIDE = K_0;
  }
  const s16 ROWS = visible_rows();
  const s16 WIDTH = COLUMNS > 0 ? (s16)(CLIENT_RIGHT - CLIENT_LEFT) / COLUMNS : 0;
  const s16 FIRST_ROW = OFFSET > 0 ? -1 : 0;
  const s32 FIRST = (TOP_ROW + (TOP_ROW > 0 ? FIRST_ROW : 0)) * COLUMNS;
  const s32 LIMIT = FIRST + (ROWS + (OFFSET < 0) - FIRST_ROW) * COLUMNS;
  Link *END = &ENTRIES.END;
  Link *NODE = END->NEXT;
  s32 INDEX = 0;
  while (NODE != END && INDEX < FIRST) {
    NODE = NODE->NEXT;
    ++INDEX;
  }
  for (; COLUMNS > 0 && NODE != END && INDEX < LIMIT; NODE = NODE->NEXT, ++INDEX) {
    const s16 X = INDEX % COLUMNS * WIDTH + MARGIN_X;
    const s16 Y = ((INDEX - FIRST) / COLUMNS + FIRST_ROW) * 32 + MARGIN_Y + OFFSET;
    draw_item(X, Y, static_cast<u8 *>(reinterpret_cast<LinkPtr *>(NODE)->VAL));
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_2);
  Gfx2DStateEnd();
  const s16 ALL_ROWS = COLUMNS > 0 ? (ENTRIES.COUNT + COLUMNS - 1) / COLUMNS : 0;
  UP_ARROW.SHOWN = TOP_ROW > 0;
  DOWN_ARROW.SHOWN = TOP_ROW < ALL_ROWS - ROWS;
  UP_ARROW.draw_arrow(0x10, false);
  DOWN_ARROW.draw_arrow(0x10, false);
  if (SCROLLBAR) SCROLLBAR->set_range(ALL_ROWS * 32, ROWS * 32, TOP_ROW * 32 - OFFSET);
  port_apply_window_action(ELEMENTS, WindowDrawAction(OWNER));
}

PORT_C_ENTRY void SkillListDraw(Ctor801C189C *WINDOW, BasesListProc *OWNER) {
  WINDOW->V4(OWNER);
}

#endif
#pragma pop

/* tu file AllSkillsListDrawFrame */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// draws the frame of the list of all skills
void AllSkillsListDrawFrame(WinBox *WINDOW) {
  WINDOW->v2();
  AllSkillsFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xB3, 0x10);
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file SkillListDrawSkill */
#pragma push
#include "game/menu/window_record.h"

#pragma use_lmw_stmw on
#pragma force_active on
// draws a row of the list of all skills: the icon, the name and the cost over it, grey when it can't be picked
PORT_C_ENTRY void SkillListDrawSkill(Win8029C298 *WINDOW, s32 X, s32 Y, s32 Z, u8 *SKILL, u8 CAN_PICK) {
  s16 TOP;
  s32 TEXT_X;
  s16 LEFT;
#ifdef __MWERKS__
  s32 RGBA;
#endif
  u8 COLOR;
  char *NAME;

  COLOR = CAN_PICK != 0;
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  NAME = SkillGetName(SKILL);
  LEFT = X;
  TOP = Y;
  TEXT_X = LEFT + 0x20;
#ifdef __MWERKS__
  (*(void (*)(s16, s16, u8, const char *, ...))&(*(void (*)(s16, s16, u8, const char *, ...))&TextQueue))(TEXT_X, TOP + 4, COLOR, "#E%s", NAME);
#else
  TextQueue(TEXT_X, TOP + 4, COLOR, "#E%s", NAME);
#endif
  Gfx2DBeginDraw(6);
#ifdef __MWERKS__
  RGBA = *TextColorGet(COLOR);
  Gfx2DSetGXColor(&RGBA);
#else
  Gfx2DSetGXColor(*TextColorGet(COLOR));
#endif
  Gfx2DSetShadow(1, K_2);
  Gfx2DSetNumber(TEXT_X, TOP + 8, 0, 0, ((const SkillAnimEntry *)SKILL)->COST);
  Gfx2DEndDraw();
  IconSheetDraw(lbl_802FA830, LEFT, TOP, ((const SkillAnimEntry *)SKILL)->ICON);
}
#pragma pop

/* tu file SkillListCanPick */
#pragma push
#pragma cplusplus on

#pragma force_active on
// whether an entry can be picked, by default when it is a skill the player sees
extern "C" s32 SkillListCanPick(Ctor801C189C *WINDOW, SkillAnimEntry *ENTRY) {
  u8 (*FILTER)(void *, s32) = WINDOW->ALLOWS;
  if (FILTER != NULL) {
    return FILTER(ENTRY, WINDOW->ALLOWS_ARGUMENT) != 0;
  }
  return ENTRY->ICON != 0;
}
#pragma pop

/* tu file SkillListSelected */
#pragma push
#pragma cplusplus on

struct EntryIt {
  LinkPtr *NODE;
  EntryIt &operator++() { NODE = NODE->NEXT; return *this; }
  EntryIt &operator--() { NODE = NODE->PREV; return *this; }
  void *&operator*() const { return NODE->VAL; }
};

// msl-style advance; the redundant (s16) cast on the field gives the lha/extsh. copy
template <class I, class D> inline void advance_by(I &IT, D COUNT) {
  if (COUNT >= 0) {
    for (; COUNT > 0; --COUNT) ++IT;
  } else {
    for (; COUNT < 0; ++COUNT) --IT;
  }
}

extern "C" {
#pragma push
#pragma force_active on
// the entry the cursor is on
void *SkillListSelected(Ctor801C189C *WINDOW) {
  if (WINDOW->ENTRIES.COUNT == 0) return 0;
  EntryIt ENTRY;
  ENTRY.NODE = (LinkPtr *)WINDOW->ENTRIES.END.NEXT;
  advance_by(ENTRY, (s16)WINDOW->SELECTED);
  return *ENTRY;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file SkillListCursorPosition */
#pragma push
#pragma cplusplus on
static inline s16 grid_columns(const Ctor801C189C *WINDOW) { return WINDOW->COLUMNS; }
static inline s16 grid_selected(const Ctor801C189C *WINDOW) { return WINDOW->SELECTED; }
#pragma force_active on
// where the help window points to on the screen, the row the cursor is on
extern "C" void SkillListCursorPosition(Pos__10 *OUT, const Ctor801C189C *WINDOW) {
#ifdef __MWERKS__
  Pt8014071C ON_SCREEN;
  Pt8014071C POINT;
#endif
  s16 COLUMNS = grid_columns(WINDOW);
  s16 SELECTED = grid_selected(WINDOW);
  s16 ROW = SELECTED / COLUMNS;
  s16 COLUMN = SELECTED % COLUMNS;
  s16 WIDTH = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) / COLUMNS;
#ifdef __MWERKS__
  s32 TOP = (s16)(ROW - WINDOW->TOP_ROW) << 5;
  POINT.Y = TOP + WINDOW->MARGIN_Y;
  s32 LEFT = WIDTH * COLUMN;
  POINT.X = LEFT + WINDOW->MARGIN_X;
  *OUT = *WindowToScreen(window_record(WINDOW), &ON_SCREEN, &POINT);
#else
  const CtorSize POINT = WINDOW->client_position(CtorSize{(s16)(WIDTH * COLUMN + WINDOW->MARGIN_X),
    (s16)((ROW - WINDOW->TOP_ROW) * 32 + WINDOW->MARGIN_Y)});
  *OUT = Pos__10(POINT.x, POINT.y);
#endif
}
#pragma pop

/* tu file SkillInfoDestroy */
#pragma push
#ifdef __MWERKS__
void __dl__FPv(void *OBJ);
#endif

// inlined base-class destructor chain, each with its own null check
inline void dtor_base2(void **OBJ) {
  if (OBJ != NULL) {
    *OBJ = __vt__9V80299D84;
  }
}

inline void dtor_base1(void **OBJ) {
  if (OBJ != NULL) {
    *OBJ = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
    dtor_base2(OBJ);
  }
}

#pragma force_active on
// the destructor of the window with a skill's description
void **SkillInfoDestroy(void **WINDOW, s16 DELETES) {
  if (WINDOW != NULL) {
    *WINDOW = __vt__9V8029B874;
    dtor_base1(WINDOW);
    if (DELETES > 0) {
      __dl__FPv(WINDOW);
    }
  }
  return WINDOW;
}
#pragma pop

/* tu file SkillInfoLayOut */
#pragma push
#pragma force_active on
// the content of that window starts 5 to the right and 12 down
void SkillInfoLayOut(WinBounds *WINDOW) {
  s16 BOTTOM = (s16)(WINDOW->BOTTOM - WINDOW->TOP) - 0xC;
  s16 RIGHT = (s16)(WINDOW->RIGHT - WINDOW->LEFT) - 5;
  WINDOW->CLIENT_LEFT = 5;
  WINDOW->CLIENT_TOP = 0xC;
  WINDOW->CLIENT_RIGHT = RIGHT;
  WINDOW->CLIENT_BOTTOM = BOTTOM;
}
#pragma pop

/* tu file SkillListGetRowCount */
#pragma push
#pragma cplusplus on

#pragma force_active on
// how many rows of 32 the list of all skills shows
extern "C" s16 SkillListGetRowCount(void *OBJECT) {
    Ctor801C189C *WINDOW = (Ctor801C189C *)OBJECT;
    return ((s16) (WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP) - (WINDOW->MARGIN_Y * 2)) / 32;
}
#pragma pop

/* tu file LearnableListDestroy */
#pragma push
#pragma cplusplus on

typedef LinkIt<Link> Iter;

// each destructor below looks for null again, so the calls are nested

PORT_MW_C_BEGIN
inline void clear3(LinkList *LIST) {
#ifdef __MWERKS__
  extern Iter ListEraseRange();
#endif
  if (LIST != NULL) {
    Link *END = &LIST->END;
#ifdef __MWERKS__
    (*(Iter (*)(LinkList *, Iter, Iter))&(*(Iter (*)(LinkList *, Iter, Iter))&ListEraseRange))(LIST, Iter(END->NEXT), Iter(END));
#else
    ListEraseRange(LIST, END->NEXT, END);
#endif
  }
}
PORT_MW_C_END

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

struct Obj;
extern "C" {
Obj *ListWindowDestroy(Obj *WINDOW, s16 DELETES);

#pragma push
#pragma force_active on
// the destructor of the list of the skills a unit can learn
void *LearnableListDestroy(u8 *OBJECT, s16 DELETES) {
  Ctor801C189C *WINDOW = (Ctor801C189C *)OBJECT;
  if (OBJECT != NULL) {
    *(void **)OBJECT = lbl_8029B8A8;
    if (OBJECT != NULL) {
      *(void **)OBJECT = VTABLE_ADDRESS8028EBB8(__vt__12Ctor801C189C);
      destroy_arrow((VSlots3 *)&WINDOW->DOWN_ARROW);
      destroy_arrow((VSlots3 *)&WINDOW->UP_ARROW);
      clear1((LinkList *)&WINDOW->ENTRIES);
      ListWindowDestroy((Obj *)OBJECT, 0);
    }
    if (DELETES > 0) {
      (*(void (*)(void *))&(*(void (*)(void *))&__dl__FPv))(OBJECT);
    }
  }
  return OBJECT;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LearnableListLayOut */
#pragma push
#pragma cplusplus on
#ifdef __MWERKS__
static inline void set_content(Ctor801C189C *WINDOW, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  WINDOW->CLIENT_LEFT = LEFT;
  WINDOW->CLIENT_TOP = TOP;
  WINDOW->CLIENT_RIGHT = RIGHT;
  WINDOW->CLIENT_BOTTOM = BOTTOM;
}

extern "C" {
void WindowRemoveChild(Ctor801C189C *WINDOW, V8029B91C *CHILD);
void *__nw__FUl(u32 SIZE);
void WindowAddChild(Ctor801C189C *WINDOW, V8029B91C *CHILD);
}

#pragma push
#pragma force_active on
// lays the list of the skills a unit can learn out: the content, an arrow in the middle of the top and the bottom edge, and a new scroll bar
extern "C" void LearnableListLayOut(Ctor801C189C *WINDOW) {
  extern void *ListScrollBarConstruct(void *BAR, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
  void *BAR;
  set_content(WINDOW, 3, 0xC, (s16)(WINDOW->RIGHT - WINDOW->LEFT) - 3, (s16)(WINDOW->BOTTOM - WINDOW->TOP) - 0xC);
  WINDOW->UP_ARROW.set_position((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 1, 0, 0);
  WINDOW->DOWN_ARROW.set_position((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 1, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP, 0);
  if (WINDOW->SCROLLBAR != NULL) WindowRemoveChild(WINDOW, WINDOW->SCROLLBAR);
  BAR = __nw__FUl(0x9C);
  if (BAR != NULL) BAR = ListScrollBarConstruct(BAR, (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - 0x10, 0, 9, (s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP) - 0x10, WINDOW->DEPTH - 5);
  WINDOW->SCROLLBAR = (V8029B91C *)BAR;
  WINDOW->SCROLLBAR->STYLE = 2;
  WindowAddChild(WINDOW, WINDOW->SCROLLBAR);
  WINDOW->MARGIN_X = 0x18;
  WINDOW->MARGIN_Y = 8;
}
#else
void EducationItemList::V8() {
  CLIENT_LEFT = 3;
  CLIENT_TOP = 0xC;
  CLIENT_RIGHT = (s16)(RIGHT - LEFT) - CLIENT_LEFT;
  CLIENT_BOTTOM = (s16)(BOTTOM - TOP) - CLIENT_TOP;
  const s16 WIDTH = CLIENT_RIGHT - CLIENT_LEFT;
  const s16 HEIGHT = CLIENT_BOTTOM - CLIENT_TOP;
  UP_ARROW.set_position(WIDTH >> 1, 0, 0);
  DOWN_ARROW.set_position(WIDTH >> 1, HEIGHT, 0);
  SCROLLBAR = replace_window_scrollbar(*this, SCROLLBAR, WIDTH - 0x10, HEIGHT - 0x10, 2);
  MARGIN_X = 0x18;
  MARGIN_Y = 8;
}
#pragma push
#pragma force_active on
PORT_C_ENTRY void LearnableListLayOut(EducationItemList *WINDOW) {
  WINDOW->EducationItemList::V8();
}
#endif
#pragma pop
#pragma pop

/* tu file LearnableListGetRowCount */
#pragma push
#pragma cplusplus on

#pragma force_active on
// how many rows the list of the skills a unit can learn shows, one more than fits between two margins
extern "C" s16 LearnableListGetRowCount(void *OBJECT) {
    Ctor801C189C *WINDOW = (Ctor801C189C *)OBJECT;
    return ((s16) (WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP) - WINDOW->MARGIN_Y) / 32;
}
#pragma pop

/* tu file SkillListDestroy */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the destructor of the list of all skills
void *SkillListDestroy(u8 *OBJECT, s16 DELETES) {
  Ctor801C189C *WINDOW = (Ctor801C189C *)OBJECT;
  if (OBJECT != NULL) {
    *(void **)OBJECT = VTABLE_ADDRESS8028EBB8(__vt__12Ctor801C189C);
    destroy_arrow((VSlots3 *)&WINDOW->DOWN_ARROW);
    destroy_arrow((VSlots3 *)&WINDOW->UP_ARROW);
    clear1((LinkList *)&WINDOW->ENTRIES);
    ListWindowDestroy((Obj *)OBJECT, 0);
    if (DELETES > 0) {
      (*(void (*)(void *))&(*(void (*)(void *))&__dl__FPv))(OBJECT);
    }
  }
  return OBJECT;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file SkillListLayOut */
#pragma push
#pragma cplusplus on
#ifdef __MWERKS__
#pragma push
#pragma force_active on
// lays the list of all skills out the same way, with less room at the sides
extern "C" void SkillListLayOut(Ctor801C189C *WINDOW) {
  extern V8029B91C *ListScrollBarConstruct(void *BAR, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
    void *STORAGE;
    V8029B91C *BAR;
    V8029B91C *OLD;

    set_content(WINDOW, 2, 0xC, (s16) (WINDOW->RIGHT - WINDOW->LEFT) - 2, (s16) (WINDOW->BOTTOM - WINDOW->TOP) - 0xC);
    WINDOW->UP_ARROW.set_position((s16) (WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 1, 0, 0);
    WINDOW->DOWN_ARROW.set_position((s16) (WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) >> 1, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP, 0);
    OLD = WINDOW->SCROLLBAR;
    if (OLD != NULL) {
        WindowRemoveChild(WINDOW, OLD);
    }
    STORAGE = __nw__FUl(0x9C);
    BAR = (V8029B91C *)STORAGE;
    if (BAR != NULL) {
        BAR = ListScrollBarConstruct(STORAGE, (s16) (WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - 0xB, 0, 9, (s16) (WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP), WINDOW->DEPTH - 5);
    }
    WINDOW->SCROLLBAR = BAR;
    WINDOW->SCROLLBAR->STYLE = 1;
    WindowAddChild(WINDOW, WINDOW->SCROLLBAR);
}
#else
#pragma push
#pragma force_active on
PORT_C_ENTRY void SkillListLayOut(Ctor801C189C *WINDOW) {
  WINDOW->Ctor801C189C::V8();
}
#endif
#pragma pop
#pragma pop

/* tu file ListScrollBarConstruct */
/* tu file __ct__9V8029B91CFllllll */
/* tu file ScrollArrowGetHeight */
/* tu file ScrollArrowGetTileWidth */
/* tu file ScrollArrowGetTileHeight */
/* tu file ScrollBarArrowDestroy */
/* tu file ScrollArrowDestroy */
/* tu file ScrollBarArrowGetPicture */
/* tu file ScrollBarArrowGetTileWidth */
/* tu file ScrollBarArrowGetTileHeight */
/* tu file ScrollArrowGetWidth */
/* tu file ScrollArrowJumpDistance */
/* tu file ListEraseRange */
/* tu file UnitPanelDraw */
#pragma push
#ifdef __MWERKS__
/* tu file ListScrollBarConstruct */
#pragma push
#pragma cplusplus on
extern "C" {
V8029B91C *__ct__9V8029B91CFllllll();
}

#pragma force_active on
// the constructor of the scroll bar a list has at its side. the content leaves one and a half times an arrow free at both ends,
// where the arrows stand
extern "C" void *ListScrollBarConstruct(V8029B91C *BAR, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER) {
  s16 BOTTOM;
  s16 TOP;
  s16 CENTER;
  s16 HALF_ARROW;

  (*(V8029B91C *(*)(V8029B91C *BAR, s32 ORIENTATION, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER))&(*(V8029B91C *(*)(V8029B91C *BAR, s32 ORIENTATION, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER))&(*(V8029B91C *(*)())&__ct__9V8029B91CFllllll)))(BAR, 1, X, Y, WIDTH, HEIGHT, LAYER);
  *(void **)BAR = STATIC_VTABLE(lbl_8029C218);
  BOTTOM = HEIGHT - K_1_5 * BAR->LAST.V7();
  TOP = K_1_5 * BAR->FIRST.V7();
  BAR->CLIENT_LEFT = 0;
  BAR->CLIENT_TOP = TOP;
  BAR->CLIENT_RIGHT = WIDTH;
  BAR->CLIENT_BOTTOM = BOTTOM;
  CENTER = ((s16)(BAR->CLIENT_RIGHT - BAR->CLIENT_LEFT) + 1) >> 1;
  HALF_ARROW = BAR->LAST.V7() >> 1;
  BAR->FIRST.set_position(CENTER, -HALF_ARROW, 0);
  BAR->LAST.set_position(CENTER, HALF_ARROW + (s16)(BAR->CLIENT_BOTTOM - BAR->CLIENT_TOP), 0);
  return BAR;
}
#pragma pop

#endif

/* tu file __ct__9V8029B91CFllllll */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
// where an arrow points to
enum ArrowDirection { ARROW_LEFT, ARROW_RIGHT, ARROW_UP, ARROW_DOWN };
// a scroll bar lies on its side when ORIENTATION is 0
#ifdef __MWERKS__
V8029B91C::V8029B91C(s32 BAR_ORIENTATION, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER)
  : V8029C298(X, Y, WIDTH, HEIGHT, LAYER, K_1), TOTAL(0), VISIBLE(0), SCROLL(0),
    ORIENTATION(BAR_ORIENTATION), STYLE(0),
    FIRST(BAR_ORIENTATION == 0 ? ARROW_LEFT : ARROW_UP, K_1, K_0),
    LAST(BAR_ORIENTATION == 0 ? ARROW_RIGHT : ARROW_DOWN, K_1, K_0) {
}
#else

V8029B91C::V8029B91C(s32 ORIENTATION, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER)
  : V8029C298(X, Y, WIDTH, HEIGHT, LAYER, K_1), TOTAL(0), VISIBLE(0), SCROLL(0),
    ORIENTATION(ORIENTATION), STYLE(0),
    FIRST(ORIENTATION == 0 ? ARROW_LEFT : ARROW_UP, K_1, K_0),
    LAST(ORIENTATION == 0 ? ARROW_RIGHT : ARROW_DOWN, K_1, K_0) {
  FIRST.JUMPS = 0;
  LAST.JUMPS = 0;
}

V8029B91C::~V8029B91C() = default;
#endif
#pragma pop

/* tu file ScrollArrowGetHeight */
#pragma push
#pragma cplusplus on
// an arrow of a scroll bar by its console layout, the host has no slots for the size
struct ArrowView {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual s16 v4() const;
  virtual s16 v5() const;
  u8 PAD4[4];
  s32 DIRECTION;
  u8 PADC[0xC];
  f32 SCALE;
};
extern "C" {
#pragma push
#pragma force_active on
// the height of an arrow. the picture points to the left, so its sides change places for one up or down
s32 ScrollArrowGetHeight(const ArrowView *ARROW) {
  s16 SIZE;

  switch (ARROW->DIRECTION) {
  case ARROW_LEFT:
  case ARROW_RIGHT:
    SIZE = ARROW->v5();
    break;
  case ARROW_UP:
  case ARROW_DOWN:
    SIZE = ARROW->v4();
    break;
  }
  return ARROW->SCALE * SIZE;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ScrollArrowGetTileWidth */
#pragma push
#pragma force_active on
s32 ScrollArrowGetTileWidth(void) {
    return 0x10;
}
#pragma pop

/* tu file ScrollArrowGetTileHeight */
#pragma push
#pragma force_active on
s32 ScrollArrowGetTileHeight(void) {
    return 0x20;
}
#pragma pop

/* tu file ScrollBarArrowDestroy */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// the destructor of a scroll bar's arrow
VSlots3 *ScrollBarArrowDestroy(VSlots3 *ARROW, s32 DELETES) {
  if (ARROW) {
    *(void **)ARROW = STATIC_VTABLE(__vt__9V8029B8E8);
    if (ARROW) {
      *(void **)ARROW = VTABLE_ADDRESS_8028E1BC(__vt__9V8029F5E0);
      ARROW->v2();
    }
    if ((s16)DELETES > 0) (*(void (*)(void *))&(*(void (*)(void *))&__dl__FPv))(ARROW);
  }
  return ARROW;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ScrollArrowDestroy */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the destructor of an arrow
VSlots3 *ScrollArrowDestroy(VSlots3 *ARROW, s16 DELETES) {
  if (ARROW != NULL) {
    *(void **)ARROW = VTABLE_ADDRESS_8028E1BC(__vt__9V8029F5E0);
    ARROW->v2();
    if (DELETES > 0) {
      (*(void (*)(void *))&(*(void (*)(void *))&__dl__FPv))(ARROW);
    }
  }
  return ARROW;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ScrollBarArrowGetPicture */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ScrollBarArrowGetPicture(void) {
    return 1;
}
#pragma pop

/* tu file ScrollBarArrowGetTileWidth */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ScrollBarArrowGetTileWidth(void) {
    return 8;
}
#pragma pop

/* tu file ScrollBarArrowGetTileHeight */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ScrollBarArrowGetTileHeight(void) {
    return 0x10;
}
#pragma pop

/* tu file ScrollArrowGetWidth */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// the width of an arrow
s32 ScrollArrowGetWidth(const ArrowView *ARROW) {
  s16 SIZE;

  switch (ARROW->DIRECTION) {
  case ARROW_LEFT:
  case ARROW_RIGHT:
    SIZE = ARROW->v4();
    break;
  case ARROW_UP:
  case ARROW_DOWN:
    SIZE = ARROW->v5();
    break;
  }
  return ARROW->SCALE * SIZE;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ScrollArrowJumpDistance */
#pragma push
#pragma force_active on
// how far it jumps, in pixels
s32 ScrollArrowJumpDistance(void) {
    return 6;
}
#pragma pop

/* tu file ListEraseRange */
#pragma push
#ifdef __MWERKS__
typedef struct {
  Link *NODE;
} NodeIt;

#pragma push
#pragma force_active on
// takes the nodes from FIRST up to LAST out of a list and deletes them. what they hold stays
void ListEraseRange(NodeIt *RESULT, LinkList *LIST, NodeIt FIRST, NodeIt LAST) {
  Link *NODE;
  Link *END;
  if (FIRST.NODE == LAST.NODE) {
    *RESULT = LAST;
    return;
  }
  END = LAST.NODE->PREV;
  FIRST.NODE->PREV->NEXT = END->NEXT;
  END->NEXT->PREV = FIRST.NODE->PREV;
  while (FIRST.NODE != LAST.NODE) {
    NODE = FIRST.NODE;
    FIRST.NODE = NODE->NEXT;
    (*(void (*)(void *))&(*(void (*)(void *))&__dl__FPv))(NODE);
    LIST->COUNT--;
  }
  *RESULT = LAST;
}
#else
#pragma push
#pragma force_active on
PORT_C_ENTRY Link *ListEraseRange(LinkList *LIST, Link *FIRST, Link *LAST) {
  if (FIRST != LAST) {
    Link *PREV = FIRST->PREV;
    PREV->NEXT = LAST;
    LAST->PREV = PREV;
    while (FIRST != LAST) {
      Link *NODE = FIRST;
      FIRST = NODE->NEXT;
      __dl__FPv(NODE);
      LIST->COUNT--;
    }
  }
  return LAST;
}
#endif
#pragma pop
#pragma pop

/* tu file UnitPanelDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// draws the window that shows a unit
void UnitPanelDraw(V8029B990 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  DrawUnitPanel(WINDOW->UNIT, 0, 0);
}
#pragma pop
#pragma force_active off
}
#pragma pop
#pragma pop
