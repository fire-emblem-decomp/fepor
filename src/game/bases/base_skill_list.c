#include "m2c/m2c_prelude.h"
#include "game/event/event_pad.h"
#include "game/unit/skill_ids.h"
#include "game/text/text_colors.h"
#include "game/save/system_record.h"
#include "game/bases/bases_work.h"
#include "game/native_vtbl.h"
#include "game/bases/base_skill_list_anim_work.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/bases/base_skill_window.h"
#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#endif
#include "game/proto/system_functions.h"
#include "game/proto/skill_set_find.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/bases_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/icon_sheet.h"
#include "game/proto/menu_frames.h"
#include "game/proto/skill_text.h"
#include "game/proto/bases_draw.h"
#include "game/proto/sound_manager.h"
#include "game/proto/text_color_get.h"
#include "game/proto/base_skill_list.h"
#pragma push
#pragma cplusplus on
#include "game/proto/system_functions.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/menu/ui_constructors.h"
#include "game/menu/window_record_view.h"
#include "game/bases/base_skill_window.h"
#include "game/menu/window_client_position.h"
#pragma pop

// the window of the base with the skills of a unit (V8029F56C), and what it shows when the unit learns one or loses one

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings before those of this file, in the original's order. the function itself is stripped
static void tu_pool_lbl_80282120(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "\223\372\226{\214\352";
  P[4] = "English";
  P[5] = "German";
  P[6] = "French";
  P[7] = "Spanish";
  P[8] = "Italian";
  P[9] = "Dutch";
  P[10] = "";
  P[11] = "D_";
  P[12] = "F_";
  P[13] = "S_";
  P[14] = "I_";
  P[15] = "_D";
  P[16] = "_F";
  P[17] = "_S";
  P[18] = "_I";
  P[19] = "-";
  P[20] = "C";
  P[21] = "B";
  P[22] = "A";
}
#pragma force_active on

PORT_C_BEGIN
void BaseSkillListAnimLearnKill(UnitSkillAnimProc *PROC);
void BaseSkillListAnimLearnInit(UnitSkillAnimProc *PROC);
void BaseSkillListAnimMakeRoom(UnitSkillAnimProc *PROC);
void BaseSkillListAnimAdd(UnitSkillAnimProc *PROC);
void BaseSkillListAnimShow(UnitSkillAnimProc *PROC);
void BaseSkillListAnimForgetKill(UnitSkillAnimProc *PROC);
void BaseSkillListAnimForgetInit(UnitSkillAnimProc *PROC);
void BaseSkillListAnimHide(UnitSkillAnimProc *PROC);
s32 BaseSkillListAnimIsFollowed(UnitSkillAnimProc *PROC);
void BaseSkillListAnimRemove(UnitSkillAnimProc *PROC);
void BaseSkillListAnimCloseGap(UnitSkillAnimProc *PROC);
PORT_C_END

// the labels of the script below
enum SkillAnimLabel {
  SKILL_ANIM_LEARN,
  SKILL_ANIM_LEARN_SHOW,
  SKILL_ANIM_LEARN_ROOM,
  SKILL_ANIM_FORGET,
  SKILL_ANIM_FORGET_HIDE,
  SKILL_ANIM_FORGET_CLOSE,
  SKILL_ANIM_END
};

PORT_SECTION(".data") ProcWord BASE_SKILL_LIST_ANIM_SCRIPT[37] = {
  0x00002003, (ProcWord)"BasesUnitSkillListAnimProc",
  0x0000100A,
  // SKILL_ANIM_LEARN. the skill goes right to its place when no other one has to make room
  0x00001001,
  0x00002004, (ProcWord)&BaseSkillListAnimLearnKill,
  0x0000200F, (ProcWord)&BaseSkillListAnimLearnInit,
  0x00012011, (ProcWord)&BaseSkillListAnimIsFollowed,
  // SKILL_ANIM_LEARN_ROOM
  0x00021001,
  0x0000201A, (ProcWord)&BaseSkillListAnimMakeRoom,
  // SKILL_ANIM_LEARN_SHOW
  0x00011001,
  0x0000200F, (ProcWord)&BaseSkillListAnimAdd,
  0x0000201A, (ProcWord)&BaseSkillListAnimShow,
  0x0006100C,
  // SKILL_ANIM_FORGET
  0x00031001,
  0x00002004, (ProcWord)&BaseSkillListAnimForgetKill,
  0x0000200F, (ProcWord)&BaseSkillListAnimForgetInit,
  // SKILL_ANIM_FORGET_HIDE
  0x00041001,
  0x0000201A, (ProcWord)&BaseSkillListAnimHide,
  0x00062011, (ProcWord)&BaseSkillListAnimIsFollowed,
  // SKILL_ANIM_FORGET_CLOSE
  0x00051001,
  0x0000200F, (ProcWord)&BaseSkillListAnimRemove,
  0x0000201A, (ProcWord)&BaseSkillListAnimCloseGap,
  0x0006100C,
  // SKILL_ANIM_END
  0x00061001,
  0x00000000
};

// the original passes the time a second time, as a word that Ease doesn't look at
#ifdef __MWERKS__
#define EASE_TIME(KIND, TIME, FROM, TO, NOW, LENGTH) (*(f32 (*)(s32, s32, f32, f32, f32, f32))&Ease)(KIND, TIME, FROM, TO, NOW, LENGTH)
#else
#define EASE_TIME(KIND, TIME, FROM, TO, NOW, LENGTH) Ease(KIND, FROM, TO, NOW, LENGTH)
#endif

// the unit loses a skill
void BaseSkillListForget(void *WINDOW, void *SKILL, void *PARENT) {
  UnitSkillAnimProc *PROC = PROC_VIEW_OF(UnitSkillAnimProc, ProcStartBlocking(BASE_SKILL_LIST_ANIM_SCRIPT, (Proc802B0BB8 *)PARENT));
  PROC->W.CONTROL = (SkillAnimControl *)WINDOW;
  PROC->W.SKILL = (SkillAnimEntry *)SKILL;
  ProcGoto(PROC_OF(PROC), SKILL_ANIM_FORGET);
}

// the unit learns a skill
void BaseSkillListLearn(void *WINDOW, void *SKILL, void *PARENT) {
  UnitSkillAnimProc *PROC = PROC_VIEW_OF(UnitSkillAnimProc, ProcStartBlocking(BASE_SKILL_LIST_ANIM_SCRIPT, (Proc802B0BB8 *)PARENT));
  PROC->W.CONTROL = (SkillAnimControl *)WINDOW;
  PROC->W.SKILL = (SkillAnimEntry *)SKILL;
  ProcGoto(PROC_OF(PROC), SKILL_ANIM_LEARN);
}

#pragma push
#pragma cplusplus on
extern "C" {
void BaseSkillListInputHidden(V8029F56C *WINDOW) {
  WINDOW->V6();
}

// the window has three parts: the skills of the class in a row at the top, then those that take no capacity, and below them the
// skills that can be taken away. the cursor goes over the last part only
static inline u8 is_class_skill(const V8029F56C *WINDOW, SkillAnimEntry *SKILL) {
  if (SKILL->ICON) {
    return UnitTstSkill(WINDOW->UNIT->CLASS->SKILL_BYTES, SKILL->ID);
  }
  return 0;
}

static inline u8 costs_nothing(SkillAnimEntry *SKILL) {
  u8 COSTS_NOTHING = 0;
  if (SKILL->ICON && !SKILL->COST) {
    COSTS_NOTHING = 1;
  }
  return COSTS_NOTHING;
}

static inline u8 is_free(SkillAnimEntry *SKILL) {
  if (SKILL->ICON) {
    return costs_nothing(SKILL);
  }
  return 0;
}

static inline s32 count_free(const V8029F56C *WINDOW) {
  s32 COUNT = 0;
  Unit802BB9C4 *UNIT = WINDOW->UNIT;
  s32 i;
  SkillAnimEntry *SKILL;

  for (i = 0; i < SKILL_COUNT; i++) {
    SKILL = (SkillAnimEntry *)SkillSetFind(UNIT->SKILLW, i);
    if (SKILL != NULL && SKILL->ICON != 0 && !is_class_skill(WINDOW, SKILL) && is_free(SKILL)) {
      COUNT++;
    }
  }
  return COUNT;
}

static inline u32 count_removable(const V8029F56C *WINDOW) {
  u32 COUNT = 0;
  Unit802BB9C4 *UNIT = WINDOW->UNIT;
  s32 i;
  SkillAnimEntry *SKILL;

  for (i = 0; i < SKILL_COUNT; i++) {
    SKILL = (SkillAnimEntry *)SkillSetFind(UNIT->SKILLW, i);
    if (SKILL != NULL && SKILL->ICON != 0 && !is_class_skill(WINDOW, SKILL) && !is_free(SKILL)) {
      COUNT++;
    }
  }
  return COUNT;
}

// up and down go around the ends of the list only when they are pressed again
#pragma push
#pragma use_lmw_stmw on
void BaseSkillListInput(V8029F56C *WINDOW) {
  u32 COUNT;
  s32 REPEATED;
  s32 PRESSED;
  s16 OLD;

  if (event_has_input()) {
    return;
  }
  OLD = WINDOW->ROW;
  REPEATED = PLAYER_PAD->trig;
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  COUNT = count_removable(WINDOW);
  if (COUNT == 0) {
    WINDOW->ROW = -1;
    return;
  }
  if (REPEATED & PAD_ANY_UP) {
    WINDOW->ROW--;
    if (WINDOW->ROW < 0) {
      if (REPEATED == PRESSED) {
        WINDOW->ROW = COUNT - 1;
      } else {
        WINDOW->ROW = 0;
      }
    }
  } else if (REPEATED & PAD_ANY_DOWN) {
    WINDOW->ROW++;
    if (WINDOW->ROW >= COUNT) {
      if (REPEATED == PRESSED) {
        WINDOW->ROW = 0;
      } else {
        WINDOW->ROW = COUNT - 1;
      }
    }
  }
  if (OLD != WINDOW->ROW) {
    SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
  }
}
#pragma pop

static inline u8 takes_input(BasesListProc *OWNER) {
  u8 TAKES = 0;
  if (!PROC_OF(OWNER)->HOLD && !PROC_OF(OWNER)->FREEZE) {
    TAKES = 1;
  }
  return TAKES;
}

static inline V8029F56C *top_window(BasesListProc *OWNER) {
  if (OWNER->W.LIST.COUNT) {
    return (V8029F56C *)((const LinkPtr *)OWNER->W.LIST.END.PREV)->VAL;
  }
  return 0;
}

// the pad works on this window, the last one of its owner
static inline u8 has_input(BasesListProc *OWNER, V8029F56C *WINDOW) {
  u8 HAS = 0;
  if (takes_input(OWNER) && top_window(OWNER) == WINDOW) {
    HAS = 1;
  }
  return HAS;
}

static inline void move_depth(f32 STEP) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(STEP);
  Gfx2DStateEnd();
}

#define ROW_HEIGHT 32
#define LIST_X 139
// where the first row below the skills of the class is
#define LIST_Y 70

// what puts a line of text in the middle of a row
static inline s16 text_offset(void) {
  return (ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1;
}

// the hand, which goes half of the way to its row in every frame, and the glow behind the row
#pragma push
#pragma use_lmw_stmw on
void BaseSkillListDrawCursor(V8029F56C *WINDOW, BasesListProc *OWNER) {
  u8 HAS_INPUT;
  s16 Y;
  s16 ROW;

  WINDOW->V3(OWNER);
  ROW = WINDOW->selected_row();
  if (ROW < 0) {
    return;
  }
  Y = ((ROW + count_free(WINDOW)) * ROW_HEIGHT) + LIST_Y;
  if (WINDOW->CURSOR_X < 0 || WINDOW->CURSOR_Y < 0) {
    WINDOW->CURSOR_X = LIST_X;
    WINDOW->CURSOR_Y = Y;
  } else {
    WINDOW->CURSOR_X = (WINDOW->CURSOR_X + LIST_X + 1) >> 1;
    WINDOW->CURSOR_Y = (WINDOW->CURSOR_Y + Y + 1) >> 1;
  }
  if (WINDOW->HAS_CURSOR == 0) {
    return;
  }
  if (count_removable(WINDOW) == 0) {
    return;
  }
  HAS_INPUT = has_input(OWNER, WINDOW);
  move_depth(-2.0f);
  DrawMovingHand(WINDOW->CURSOR_X, WINDOW->CURSOR_Y + text_offset(), HAS_INPUT);
  move_depth(3.0f);
  DrawMenuGlow(0xD9, Y + 0x10, 0x9C, 0x18, 0x19, 0x4C, HAS_INPUT);
}
#pragma pop

#ifdef __MWERKS__
static inline void set_corners(Pt8014071C *START, Pt8014071C *END, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT) {
  START->X = X;
  START->Y = Y;
  END->X = WIDTH;
  END->Y = HEIGHT;
}
#else
static inline void set_corners(Rect16 *RECT, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT) {
  RECT->x0 = X;
  RECT->y0 = Y;
  RECT->x1 = WIDTH;
  RECT->y1 = HEIGHT;
}
#endif

// draws the skills, cut off at the edges of the window. when a skill comes or goes, those after it move by a row (SKILLS_MOVE) and it
// fades (SKILLS_FADE), both by PROGRESS
#pragma push
#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma opt_common_subs off
void BaseSkillListDraw(V8029F56C *WINDOW, BasesListProc *OWNER) {
  s32 CLASS_X;
  s32 CLASS_STEP;
  Unit802BB9C4 *UNIT;
  s16 Y;
  u8 HAS_INPUT;
  s32 MOVED_Y;
  s32 ALPHA;
  s32 MOVED;
  s32 HEADER_X;

  WINDOW->V14();
  HEADER_X = (s16)(((s16)(WINDOW->RIGHT - WINDOW->LEFT) - 0x108) >> 1);
  switch (WINDOW->HEADER) {
  case SKILLS_HEADER_PANEL:
    DrawUnitPanel(WINDOW->UNIT, HEADER_X, -0x62);
    break;
  case SKILLS_HEADER_NAME:
    DrawNamePlate(WINDOW->UNIT, HEADER_X, -0x26, 0);
    break;
  }
  WINDOW->V3(OWNER);
#ifdef __MWERKS__
  set_corners(&WINDOW->CLIP_START, &WINDOW->CLIP_END, 0, 0, WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_START, &WINDOW->CLIP_START);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_END, &WINDOW->CLIP_END);
#else
  set_corners(&WINDOW->CLIP, 0, 0, WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
  const CtorSize START = WINDOW->client_position(CtorSize{WINDOW->CLIP.x0, WINDOW->CLIP.y0});
  const CtorSize END = WINDOW->client_position(CtorSize{WINDOW->CLIP.x1, WINDOW->CLIP.y1});
  set_corners(&WINDOW->CLIP, START.x, START.y, END.x, END.y);
#endif
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
#ifdef __MWERKS__
  Gfx2DStateSetCall((Gfx2DStateCall)Gfx2DCallSetClip, &WINDOW->CLIP_START);
#else
  port_gfx2d_clip(&WINDOW->CLIP);
#endif
  Gfx2DStateEnd();
  UNIT = WINDOW->UNIT;
  HAS_INPUT = has_input(OWNER, WINDOW);
  // the skills of the class stand side by side, a bit closer in the european languages
  CLASS_X = 56;
  CLASS_STEP = 119;
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_ENGLISH:
  case LANGUAGE_GERMAN:
  case LANGUAGE_FRENCH:
  case LANGUAGE_SPANISH:
  case LANGUAGE_ITALIAN:
  case 7:
    CLASS_X = 72;
    CLASS_STEP = 109;
    break;
  case LANGUAGE_DUTCH:
    break;
  }
  {
    s32 i;
    SkillAnimEntry *SKILL;
    i = 0;
    do {
      SKILL = (SkillAnimEntry *)SkillSetFind((u32 *)UNIT->CLASS->SKILL_BYTES, i);
      if (SKILL != NULL && SKILL->ICON != 0) {
        WINDOW->V11(CLASS_X, 8, 0xFF, SKILL, HAS_INPUT, WINDOW->V10(SKILL));
        CLASS_X += CLASS_STEP;
      }
      i++;
    } while (i < SKILL_COUNT);
  }
  Y = LIST_Y;
  {
    SkillAnimEntry *SKILL;
    s32 i;
    i = 0;
    do {
      SKILL = (SkillAnimEntry *)SkillSetFind(UNIT->SKILLW, i);
      if (SKILL != NULL && SKILL->ICON != 0 && !is_class_skill(WINDOW, SKILL) && is_free(SKILL)) {
        WINDOW->V12(LIST_X, Y, 0xFF, SKILL, HAS_INPUT, WINDOW->V10(SKILL));
        Y += ROW_HEIGHT;
      }
      i++;
    } while (i < SKILL_COUNT);
  }
  ALPHA = 0xFF;
  MOVED = 0;
  switch (WINDOW->MOTION) {
  case SKILLS_MOVE:
    MOVED = 32.0f * WINDOW->PROGRESS;
    break;
  case SKILLS_FADE:
    MOVED = ROW_HEIGHT;
    ALPHA = 255.99f * WINDOW->PROGRESS;
    break;
  }
  MOVED_Y = (s16)Y + (u8)MOVED;
  {
    s32 i;
    SkillAnimEntry *SKILL;
    i = 0;
    do {
      SKILL = (SkillAnimEntry *)SkillSetFind(UNIT->SKILLW, i);
      if (SKILL != NULL && SKILL->ICON != 0 && !is_class_skill(WINDOW, SKILL) && !is_free(SKILL)) {
        switch (WINDOW->MOTION) {
        case SKILLS_MOVE:
          if (WINDOW->CHANGED->ID < SKILL->ID) {
            WINDOW->V13(LIST_X, (s16)MOVED_Y, 0xFF, SKILL, HAS_INPUT, WINDOW->V10(SKILL));
          } else {
            WINDOW->V13(LIST_X, Y, 0xFF, SKILL, HAS_INPUT, WINDOW->V10(SKILL));
          }
          break;
        case SKILLS_FADE:
          if (WINDOW->CHANGED->ID == SKILL->ID) {
            WINDOW->V13(LIST_X, Y, ALPHA, SKILL, HAS_INPUT, WINDOW->V10(SKILL));
          } else {
            WINDOW->V13(LIST_X, Y, 0xFF, SKILL, HAS_INPUT, WINDOW->V10(SKILL));
          }
          break;
        default:
          WINDOW->V13(LIST_X, Y, 0xFF, SKILL, HAS_INPUT, WINDOW->V10(SKILL));
          break;
        }
        MOVED_Y += ROW_HEIGHT;
        Y += ROW_HEIGHT;
      }
      i++;
    } while (i < SKILL_COUNT);
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}
#pragma pop

// draws the frame with the capacity that is taken, which counts up or down to its value by a fifth in every frame
void BaseSkillListDrawFrame(V8029F56C *WINDOW, BasesListProc *OWNER) {
  Unit802BB9C4 *UNIT;
  f32 TAKEN;

  UNIT = WINDOW->UNIT;
  TAKEN = SkillSetCapacity(UNIT->SKILLW) - SkillSetCapacity(UNIT->CLASS->SKILLW);
  if (TAKEN < WINDOW->CAPACITY) {
    WINDOW->CAPACITY = WINDOW->CAPACITY - 0.2f;
    if (WINDOW->CAPACITY < TAKEN) {
      WINDOW->CAPACITY = TAKEN;
    }
    SFXPlay("SFX_SYS_CAPACITY_DOWN1", 100);
  } else if (TAKEN > WINDOW->CAPACITY) {
    WINDOW->CAPACITY += 0.2f;
    if (WINDOW->CAPACITY > TAKEN) {
      WINDOW->CAPACITY = TAKEN;
    }
    SFXPlay("SFX_SYS_CAPACITY_UP1", 100);
  }
  WINDOW->V2(OWNER);
  SkillsFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, WINDOW->CAPACITY, UNIT->CLASS->CAPACITY, 0xCC, 0x10);
}

// the original passes the whole word
#ifdef __MWERKS__
#define TEXT_COLOR(COLOR) (*(GXColor *(*)(s32))&TextColorGet)(COLOR)
#else
#define TEXT_COLOR(COLOR) TextColorGet(COLOR)
#endif

// draws a skill that can be taken away: icon, name and capacity
#pragma push
#pragma use_lmw_stmw on
void BaseSkillListDrawOwnSkill(V8029F56C *WINDOW, s32 X, s32 Y, u8 ALPHA, SkillAnimEntry *SKILL, s32 HAS_INPUT, u8 IS_SET) {
  s16 OFFSET;
  s16 LEFT;
  s16 TOP;
  s32 TEXT_Y;
  s32 COLOR;

  COLOR = !!IS_SET;
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateAlpha(ALPHA);
  Gfx2DStateEnd();
  OFFSET = text_offset();
  TextQueue((LEFT = X) + 0x20, TEXT_Y = (TOP = Y) - (-OFFSET), COLOR, "#E%s", SkillGetName(SKILL));
  Gfx2DBeginDraw(6);
  Gfx2DSetGXColor(*TEXT_COLOR(COLOR));
  Gfx2DSetShadow(1, 2.0f);
  Gfx2DSetNumber(LEFT + 0x8C, TEXT_Y, 0, 0, SKILL->COST);
  Gfx2DEndDraw();
  IconSheetDraw(lbl_802FA830, LEFT, TOP, SKILL->ICON);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}
#pragma pop

// a skill that has no number behind it
static inline void draw_skill(V8029F56C *WINDOW, s32 X, s32 Y, u8 ALPHA, SkillAnimEntry *SKILL, u8 IS_SET, s32 SET_COLOR) {
  char *NAME;
  s16 OFFSET;
  s16 LEFT;
  s16 TOP;
  s32 COLOR = TEXT_GREY;

  if (IS_SET) {
    COLOR = SET_COLOR;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateAlpha(ALPHA);
  Gfx2DStateEnd();
  OFFSET = text_offset();
  NAME = SkillGetName(SKILL);
  LEFT = X;
  TOP = Y;
  TextQueue(LEFT + 0x20, TOP + OFFSET, COLOR & 0xFF, "#E%s", NAME);
  IconSheetDraw(lbl_802FA830, LEFT, TOP, SKILL->ICON);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}

#pragma push
#pragma use_lmw_stmw on
// a skill that takes no capacity
void BaseSkillListDrawFreeSkill(V8029F56C *WINDOW, s32 X, s32 Y, u8 ALPHA, SkillAnimEntry *SKILL, s32 HAS_INPUT, u8 IS_SET) {
  draw_skill(WINDOW, X, Y, ALPHA, SKILL, IS_SET, TEXT_FREE_SKILL);
}

// a skill of the class
void BaseSkillListDrawClassSkill(V8029F56C *WINDOW, s32 X, s32 Y, u8 ALPHA, SkillAnimEntry *SKILL, s32 HAS_INPUT, u8 IS_SET) {
  draw_skill(WINDOW, X, Y, ALPHA, SKILL, IS_SET, TEXT_CLASS_SKILL);
}
#pragma pop

s32 BaseSkillListIsSet(s32 WINDOW, s32 SKILL) {
  return SKILL != 0;
}

// the skill the cursor is on
#pragma push
#pragma use_lmw_stmw on
SkillAnimEntry *BaseSkillListSelectedSkill(V8029F56C *WINDOW) {
  Unit802BB9C4 *UNIT;
  s16 ROW;
  s32 i;
  SkillAnimEntry *SKILL;

  if (count_removable(WINDOW) == 0 || (s16)WINDOW->ROW < 0) {
    return 0;
  }
  UNIT = WINDOW->UNIT;
  ROW = 0;
  for (i = 0; i < SKILL_COUNT; i++) {
    SKILL = (SkillAnimEntry *)SkillSetFind(UNIT->SKILLW, i);
    if (SKILL != NULL && SKILL->ICON != 0 && !is_class_skill(WINDOW, SKILL) && !is_free(SKILL)) {
      if (ROW++ == WINDOW->ROW) {
        return SKILL;
      }
    }
  }
  return 0;
}
#pragma pop
}

// where the row of the cursor is on the screen, for the help
#pragma push
#pragma use_lmw_stmw on
PORT_MW_C Pos__10 BaseSkillListGetHelpPlace(const V8029F56C *WINDOW) {
  s16 ROW = WINDOW->ROW;
  s32 FREE = count_free(WINDOW);
  return window_client_position(WINDOW, LIST_X, ((ROW + FREE) * ROW_HEIGHT) + LIST_Y);
}
#pragma pop

extern "C" {
// the unit or its skills have changed: keeps the cursor on the list
#pragma push
#pragma use_lmw_stmw on
void BaseSkillListClampCursor(V8029F56C *WINDOW) {
  s16 COUNT = count_removable(WINDOW);
  if (COUNT == 0) {
    WINDOW->ROW = -1;
  } else {
    WINDOW->ROW = WINDOW->ROW < COUNT ? WINDOW->ROW : COUNT - 1;
    if (WINDOW->ROW < 0) WINDOW->ROW = 0;
  }
}

// how many skills can be taken away
u32 BaseSkillListCountRemovable(const V8029F56C *WINDOW) {
  Unit802BB9C4 *UNIT;
  s32 COUNT;
  s32 i;
  SkillAnimEntry *SKILL;

  UNIT = WINDOW->UNIT;
  COUNT = 0;
  for (i = 0; i < SKILL_COUNT; i++) {
    SKILL = (SkillAnimEntry *)SkillSetFind(UNIT->SKILLW, i);
    if (SKILL != NULL && SKILL->ICON != 0 && !is_class_skill(WINDOW, SKILL) && !is_free(SKILL)) {
      COUNT++;
    }
  }
  return COUNT;
}
#pragma pop

// how many skills the unit has besides those of its class
s32 BaseSkillListCountOwn(const void *WINDOW) {
  Unit802BB9C4 *UNIT;
  s32 COUNT;
  s32 i;
  SkillAnimEntry *SKILL;

  UNIT = ((const V8029F56C *)WINDOW)->UNIT;
  COUNT = 0;
  for (i = 0; i < SKILL_COUNT; i++) {
    SKILL = (SkillAnimEntry *)SkillSetFind(UNIT->SKILLW, i);
    if (SKILL != NULL && SKILL->ICON != 0) {
      if (!is_class_skill((const V8029F56C *)WINDOW, SKILL)) {
        COUNT++;
      }
    }
  }
  return COUNT;
}

// the process starts with the list as it is and ends with the skill added or taken away, also when it is cut short
#define SKILL_ANIM_TICKS 32.0f
#define SKILL_ANIM_EASE 5

// only the other skills count that aren't those of the class
static inline u8 is_own_skill(SkillAnimControl *WINDOW, SkillAnimEntry *SKILL) {
  if (!SKILL->ICON) {
    return 0;
  }
  if (is_class_skill(WINDOW, SKILL)) {
    return 0;
  }
  return UnitTstSkill(WINDOW->UNIT->SKILLW, SKILL->ID);
}

// whether a skill stands behind this one and has to move
static inline u8 is_followed(UnitSkillAnimProc *PROC, Unit802BB9C4 *UNIT) {
  s32 i;
  SkillAnimEntry *OTHER;
  for (i = 0; i < SKILL_COUNT; i++) {
    OTHER = (SkillAnimEntry *)SkillSetFind(UNIT->SKILLW, i);
    if (OTHER != NULL && OTHER->ICON != 0 && is_own_skill(PROC->W.CONTROL, OTHER) && PROC->W.SKILL->ID < OTHER->ID) {
      return 1;
    }
  }
  return 0;
}

static inline void learn_skill(Unit802BB9C4 *UNIT, u8 ID) {
  SkillSetAdd(UNIT->SKILLW, ID);
}

static inline void forget_skill(Unit802BB9C4 *UNIT, u8 ID) {
  UnitClrSkill(UNIT->SKILLW, ID);
}

void BaseSkillListAnimLearnKill(UnitSkillAnimProc *PROC) {
  learn_skill(PROC->W.CONTROL->UNIT, PROC->W.SKILL->ID);
  PROC->W.CONTROL->HAS_CURSOR = 0;
  PROC->W.CONTROL->MOTION = SKILLS_REST;
}

#pragma push
#pragma use_lmw_stmw on
void BaseSkillListAnimLearnInit(UnitSkillAnimProc *PROC) {
  PROC->W.TIMER = 0;
  PROC->W.CONTROL->CHANGED = PROC->W.SKILL;
  PROC->W.CONTROL->PROGRESS = 0.0f;
  if (is_followed(PROC, PROC->W.CONTROL->UNIT)) {
    PROC->W.CONTROL->MOTION = SKILLS_MOVE;
  } else {
    PROC->W.CONTROL->MOTION = SKILLS_FADE;
  }
}
#pragma pop

// makes room for it
void BaseSkillListAnimMakeRoom(UnitSkillAnimProc *PROC) {
  if (++PROC->W.TIMER >= 32) {
    PROC->W.TIMER = 0;
    PROC->W.CONTROL->MOTION = SKILLS_FADE;
    PROC->W.CONTROL->PROGRESS = 0.0f;
    SkillSetAdd(PROC->W.CONTROL->UNIT->SKILLW, PROC->W.SKILL->ID);
    ProcWake(PROC_OF(PROC));
    return;
  }
  PROC->W.CONTROL->PROGRESS = Ease(SKILL_ANIM_EASE, 0.0f, 1.0f, PROC->W.TIMER, SKILL_ANIM_TICKS);
}

void BaseSkillListAnimAdd(UnitSkillAnimProc *PROC) {
  learn_skill(PROC->W.CONTROL->UNIT, PROC->W.SKILL->ID);
}

// shows it
void BaseSkillListAnimShow(UnitSkillAnimProc *PROC) {
  s32 TIMER;
  s32 TIME;

  TIMER = PROC->W.TIMER + 1;
  PROC->W.TIMER = TIMER;
  if (TIMER >= 32) {
    PROC->W.TIMER = 0;
    PROC->W.CONTROL->MOTION = SKILLS_REST;
    ProcWake(PROC_OF(PROC));
    return;
  }
  TIME = PROC->W.TIMER;
  PROC->W.CONTROL->PROGRESS = EASE_TIME(SKILL_ANIM_EASE, TIME, 0.0f, 1.0f, (f32)TIME, SKILL_ANIM_TICKS);
}

void BaseSkillListAnimForgetKill(UnitSkillAnimProc *PROC) {
  forget_skill(PROC->W.CONTROL->UNIT, PROC->W.SKILL->ID);
  PROC->W.CONTROL->HAS_CURSOR = 0;
  PROC->W.CONTROL->MOTION = SKILLS_REST;
}

void BaseSkillListAnimForgetInit(UnitSkillAnimProc *PROC) {
  f32 SHOWN;
  PROC->W.TIMER = 0;
  SHOWN = 1.0f;
  PROC->W.CONTROL->MOTION = SKILLS_FADE;
  PROC->W.CONTROL->CHANGED = PROC->W.SKILL;
  PROC->W.CONTROL->PROGRESS = SHOWN;
}

// hides it
void BaseSkillListAnimHide(UnitSkillAnimProc *PROC) {
  if (++PROC->W.TIMER >= 32) {
    PROC->W.TIMER = 0;
    PROC->W.CONTROL->MOTION = SKILLS_MOVE;
    PROC->W.CONTROL->PROGRESS = 1.0f;
    UnitClrSkill(PROC->W.CONTROL->UNIT->SKILLW, PROC->W.SKILL->ID);
    ProcWake(PROC_OF(PROC));
    return;
  }
  PROC->W.CONTROL->PROGRESS = Ease(SKILL_ANIM_EASE, 1.0f, 0.0f, PROC->W.TIMER, SKILL_ANIM_TICKS);
}

#pragma push
#pragma use_lmw_stmw on
s32 BaseSkillListAnimIsFollowed(UnitSkillAnimProc *PROC) {
  Unit802BB9C4 *UNIT;
  SkillAnimEntry *OTHER;
  s32 i;

  UNIT = PROC->W.CONTROL->UNIT;
  for (i = 0; i < SKILL_COUNT; i++) {
    OTHER = (SkillAnimEntry *)SkillSetFind(UNIT->SKILLW, i);
    if (OTHER != NULL && OTHER->ICON) {
      if (is_own_skill(PROC->W.CONTROL, OTHER) && PROC->W.SKILL->ID < OTHER->ID) {
        return 1;
      }
    }
  }
  return 0;
}
#pragma pop

void BaseSkillListAnimRemove(UnitSkillAnimProc *PROC) {
  forget_skill(PROC->W.CONTROL->UNIT, PROC->W.SKILL->ID);
}

// the others move up
void BaseSkillListAnimCloseGap(UnitSkillAnimProc *PROC) {
  s32 TIMER;
  s32 TIME;

  TIMER = PROC->W.TIMER + 1;
  PROC->W.TIMER = TIMER;
  if (TIMER >= 32) {
    PROC->W.TIMER = 0;
    PROC->W.CONTROL->MOTION = SKILLS_REST;
    ProcWake(PROC_OF(PROC));
    return;
  }
  TIME = PROC->W.TIMER;
  PROC->W.CONTROL->PROGRESS = EASE_TIME(SKILL_ANIM_EASE, TIME, 1.0f, 0.0f, (f32)TIME, SKILL_ANIM_TICKS);
}

}
#pragma pop

PORT_C_BEGIN
s32 PlainWindowFindChildNone(void);
#include "game/menu/window_slots.h"
PORT_C_END
PORT_SECTION(".data") void *__vt__9V8029F56C[17] = {
  NULL, NULL, &BaseSkillListDelete, &PlainWindowFindChildNone, &WindowSetOrigin, &WindowSetClientOrigin, &BaseSkillListDraw, &BaseSkillListDrawCursor, &BaseSkillListInput, &BaseSkillListInputHidden,
  &BaseSkillListLayOut, &BaseSkillListGetHelpPlace, &BaseSkillListIsSet, &BaseSkillListDrawClassSkill, &BaseSkillListDrawFreeSkill, &BaseSkillListDrawOwnSkill, &BaseSkillListDrawFrame
};

#ifndef __MWERKS__
Pos__10 V8029F56C::V9() const {
  return BaseSkillListGetHelpPlace(this);
}

void V8029F56C::V6() {
  BaseSkillListInput(this);
}

void V8029F56C::V7(BasesListProc *) {
  V6();
}

void V8029F56C::V4(BasesListProc *OWNER) {
  BaseSkillListDraw(this, OWNER);
}

void V8029F56C::V5(BasesListProc *OWNER) {
  BaseSkillListDrawCursor(this, OWNER);
}

s32 V8029F56C::V10(SkillAnimEntry *SKILL) {
  return SKILL != NULL;
}

void V8029F56C::V11(s32 X, s32 Y, s32 ALPHA, SkillAnimEntry *SKILL, u8 SELECTED, s32 COLOR) {
  BaseSkillListDrawClassSkill(this, X, Y, ALPHA, SKILL, SELECTED, COLOR);
}

void V8029F56C::V12(s32 X, s16 Y, s32 ALPHA, SkillAnimEntry *SKILL, u8 SELECTED, s32 COLOR) {
  BaseSkillListDrawFreeSkill(this, X, Y, ALPHA, SKILL, SELECTED, COLOR);
}

void V8029F56C::V13(s32 X, s16 Y, s32 ALPHA, SkillAnimEntry *SKILL, u8 SELECTED, s32 COLOR) {
  BaseSkillListDrawOwnSkill(this, X, Y, ALPHA, SKILL, SELECTED, COLOR);
}

void V8029F56C::V14() {
  BaseSkillListDrawFrame(this, 0);
}
#endif
