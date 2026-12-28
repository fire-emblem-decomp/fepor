#include "m2c/m2c_prelude.h"
#include "game/system/ease_types.h"
#include "game/menu/popup_places.h"
#include "game/menu/cmd_plate_work.h"
#include "game/menu/notice_frame_work.h"
#include "game/menu/popup_work.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/gfx/icon_sheet_class.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gfx/fade_modes.h"
#include "game/gxcolor.h"
#include "game/item/item_ids.h"
#include "game/item/item_slot.h"
#include "game/port_wide.h"
#include "game/system/proc_commands.h"
#include "game/unit/skill_ids.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/unit_get_weight.h"
#include "game/proto/unit_can_use_or_consume.h"
#include "game/proto/map_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/stat_get_name.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
#include "game/proto/icon_sheet.h"
#include "game/proto/unit_status.h"
#include "game/proto/fade.h"
#include "game/proto/menu_frames.h"
#include "game/proto/item_draw.h"
#include "game/proto/popup.h"
#include "game/proto/arena.h"
#include "game/proto/report_box.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// small windows of the map: the note that slides in from below (E_Popup), the frames of moving light that point at something
// (E_NoticeFrame), what the target windows say about a unit, the messages about items and gold, and the plates with the names of
// the commands the player has picked (E_CmdPlate)

// the box behind a unit that is carried, by its army
static const GXColor CARRIED_PLAYER = {0x00, 0x06, 0x1E, 0xFF};
static const GXColor CARRIED_THIRD = {0x02, 0x1C, 0x00, 0xFF};
static const GXColor CARRIED_BROTHER = {0x1C, 0x1C, 0x00, 0xFF};

// the order of the strings, some belonged to functions that are gone
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "E_CmdPlate";
  P[29] = "E_TextBox";
  P[30] = "E_NoticeFrame";
  P[31] = "E_Popup";
  P[32] = "";
  P[33] = "#C06%s:#C01%2d#C04/%2d";
  P[34] = "MP_HP";
  P[35] = "#C06%s:#C01%2d";
  P[36] = "MP_WGT";
  P[37] = "#C06%s:";
  P[38] = "MP_COND";
  P[39] = "#P051";
  P[40] = "MP_MDEF";
  P[41] = "MP_HIT";
  P[42] = "#C06%s:#C01%2d \201\250 %2d";
  P[43] = "#C06%s:#C01%2d#C04/%2d#C01\201\250#C06%s:#C01%2d#C04/%2d";
  P[44] = "#P%03X";
  P[45] = "MNT_WLVUP";
  P[46] = "SFX_FF_ITEM_GET1";
  P[47] = "MUP_HP";
  P[48] = "MUP_STR";
  P[49] = "MUP_MPOW";
  P[50] = "MUP_TECH";
  P[51] = "MUP_QUICK";
  P[52] = "MUP_LUCK";
  P[53] = "MUP_DEF";
  P[54] = "MUP_MDEF";
  P[55] = "MUP_BUILD";
  P[56] = "MUP_IDO";
  P[57] = "%s%s#P%03X";
  P[58] = "MNT_TRDI";
  P[59] = "%d";
  P[60] = "MNT_GETG";
  P[61] = "MNT_ABNDI";
  P[62] = "SFX_FF_ITEM_LOST1";
  P[63] = "MNT_SENDI";
  P[64] = "MNT_STLI_E";
  P[65] = "MNT_STLI_P";
  P[66] = "MNT_GETI_E";
  P[67] = "MNT_GETI_P";
}

void NoticeLFrameDraw(NoticeLFrameProc *FRAME);
void DrawCarriedBox(s32 X, s32 Y, s32 ARMY);
extern ProcWord lbl_80293A88[];
extern ProcWord lbl_80293AB0[];
extern ProcWord lbl_80293ADC[];
extern ProcWord lbl_80293B08[];

/* tu file PopupOpen */
#pragma push
#ifdef PORT_GAME_SDK
char *strncpy(char *, const char *, u32);
#endif

#define POPUP_PLACES 4
#define POPUP_SLIDE_TICKS 16
#define POPUP_X 24.0f

// which of the four places over each other have a note
extern u8 POPUP_PLACES_TAKEN[4];

#pragma force_active on
// shows a note with the word new on the left side of the screen, for the event scripts. there is none when four are there
// already
void PopupOpen(void *MESSAGE, s32 UNUSED) {
  F4 PLACES;
  PopupProc *POPUP;

  POPUP = (PopupProc *)ProcStart(lbl_80293B08, (void *)PROC_PRIORITY_DEFAULT);
  strncpy(POPUP->W.MESSAGE, MessageGet(MESSAGE), sizeof(POPUP->W.MESSAGE));
  POPUP->W.WIDTH = TextWidth(POPUP->W.MESSAGE, -1, 1.0f) + 96;
  PLACES = POPUP_PLACES_Y;
  for (POPUP->W.INDEX = 0; POPUP->W.INDEX < POPUP_PLACES; POPUP->W.INDEX++) {
    if (POPUP_PLACES_TAKEN[POPUP->W.INDEX] == 0) {
      POPUP_PLACES_TAKEN[POPUP->W.INDEX] = 1;
      break;
    }
  }
  if ((s32)(u8)POPUP->W.INDEX == POPUP_PLACES) {
    ProcEnd(PROC_OF(POPUP));
    return;
  }
  // from below the screen
  POPUP->W.FROM = 448.0f;
  POPUP->W.TO = PLACES.v[POPUP->W.INDEX];
}
#pragma pop

/* tu file PopupSlide */
#pragma push
#pragma force_active on
// one tick of the slide, the script goes on at its end
void PopupSlide(PopupProc *POPUP) {
  POPUP->W.PHASE = (u8)((u8)POPUP->W.PHASE + (u8)POPUP->W.STEP);
  if ((s8)(u8)POPUP->W.PHASE == (s8)(u8)POPUP->W.END) {
    ProcWake(PROC_OF(POPUP));
  }
}
#pragma pop

/* tu file PopupSlideOut */
#pragma push
#pragma force_active on
// back down again
void PopupSlideOut(PopupProc *POPUP) {
  POPUP->W.PHASE = POPUP_SLIDE_TICKS;
  POPUP->W.END = 0;
  POPUP->W.STEP = -1;
}
#pragma pop

/* tu file PopupSlideIn */
#pragma push
#pragma force_active on
void PopupSlideIn(PopupProc *POPUP) {
  POPUP->W.PHASE = 0;
  POPUP->W.END = POPUP_SLIDE_TICKS;
  POPUP->W.STEP = 1;
}
#pragma pop

/* tu file PopupEnd */
#pragma push
#pragma force_active on
void PopupEnd(PopupProc *POPUP) {
  POPUP_PLACES_TAKEN[POPUP->W.INDEX] = 0;
}
#pragma pop

/* tu file PopupDraw */
#pragma push
#pragma force_active on
void PopupDraw(PopupProc *POPUP) {
  f32 Y;
  u16 FLAGS;

  Y = Ease(EASE_OUT_4, POPUP->W.FROM, POPUP->W.TO, POPUP->W.PHASE, POPUP_SLIDE_TICKS);
  Gfx2DStateBegin();
  Gfx2DStateTransform(PORT_HUD_LEFT(POPUP_X), Y, 0.0f, 1.0f);
  Gfx2DStateEnd();
  DrawNewItemFrame(0, 0, POPUP->W.WIDTH);
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateEnd();
  TextQueueStyled(48, 14, TEXT_WHITE, 1, 0, POPUP->W.MESSAGE, 1.0f, 0.0f);
  // it doesn't outlive the scene
  FLAGS = FadeGetFlags();
  if ((FLAGS & (FADE_IS_BLACK | FADE_IS_WHITE)) && (FLAGS & FADE_DONE)) {
    ProcEnd(PROC_OF(POPUP));
  }
}
#pragma pop

/* tu file vm_DeleteNoticeFrame */
#pragma push
#pragma force_active on
// script call DeleteNoticeFrame
s32 vm_DeleteNoticeFrame(void) {
  ProcEndByName("E_NoticeFrame");
  return 0;
}
#pragma pop

/* tu file vm_CreateNoticeLFrame */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// script call CreateNoticeLFrame
s32 vm_CreateNoticeLFrame(s32 X, s32 Y, s32 LEFT_WIDTH, s32 RIGHT_WIDTH, s32 UPPER_HEIGHT, s32 LOWER_HEIGHT, s32 L_SHAPED) {
  Proc802B0BB8 *PROC;

  if (ProcFind(lbl_80293ADC) != NULL) {
    PROC = ProcFind(lbl_80293ADC);
  } else {
    PROC = ProcStart(lbl_80293ADC, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT);
  }
  ((NoticeLFrameProc *)PROC)->W.X = X;
  ((NoticeLFrameProc *)PROC)->W.Y = Y;
  ((NoticeLFrameProc *)PROC)->W.LEFT_WIDTH = LEFT_WIDTH;
  ((NoticeLFrameProc *)PROC)->W.RIGHT_WIDTH = RIGHT_WIDTH;
  ((NoticeLFrameProc *)PROC)->W.UPPER_HEIGHT = UPPER_HEIGHT;
  ((NoticeLFrameProc *)PROC)->W.LOWER_HEIGHT = LOWER_HEIGHT;
  ((NoticeLFrameProc *)PROC)->W.L_SHAPED = L_SHAPED != 0;
  return 0;
}
#pragma pop

/* tu file NoticeLFrameTick */
#pragma push
#pragma force_active on
void NoticeLFrameTick(NoticeLFrameProc *FRAME) {
  NoticeLFrameDraw(FRAME);
}
#pragma pop

/* tu file NoticeLFrameDraw */
#pragma push
#pragma use_lmw_stmw on
#ifdef PORT_GAME_SDK
int abs(int n);
#endif

// the light moves on by one colour with every tick
static inline GXColor frame_color(GXColor **COLORS, s32 COLOR) {
  return (*COLORS)[(COLOR - GameGetTicks()) & (NOTICE_COLORS - 1)];
}

// a horizontal line of COUNT pieces, each going from one colour to the next. X_END can lie to the left of X
static inline void draw_row(GXColor **COLORS, f32 X, f32 X_END, f32 Y, s32 COUNT, s32 COLOR) {
  s32 i;
  f32 STEP;

  COUNT = (abs)(COUNT);
  STEP = (X_END - X) / COUNT;
  for (i = 0; i < COUNT; i++) {
    Gfx2DBeginDraw(3);
    if (STEP >= 0.0f) {
      Gfx2DSetRect(X, Y, STEP, 2.0f);
      Gfx2DSetCornerColors(frame_color(COLORS, COLOR), frame_color(COLORS, COLOR + 1), frame_color(COLORS, COLOR),
        frame_color(COLORS, COLOR + 1));
    } else {
      Gfx2DSetRect(X + STEP, Y, -STEP, 2.0f);
      Gfx2DSetCornerColors(frame_color(COLORS, COLOR + 1), frame_color(COLORS, COLOR), frame_color(COLORS, COLOR + 1),
        frame_color(COLORS, COLOR));
    }
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
    X += STEP;
    COLOR++;
  }
}

// the same for a vertical line
static inline void draw_column(GXColor **COLORS, f32 Y, f32 Y_END, f32 X, s32 COUNT, s32 COLOR) {
  s32 i;
  f32 STEP;

  COUNT = (abs)(COUNT);
  STEP = (Y_END - Y) / COUNT;
  for (i = 0; i < COUNT; i++) {
    Gfx2DBeginDraw(3);
    if (STEP >= 0.0f) {
      Gfx2DSetRect(X, Y, 2.0f, STEP);
      Gfx2DSetCornerColors(frame_color(COLORS, COLOR), frame_color(COLORS, COLOR), frame_color(COLORS, COLOR + 1),
        frame_color(COLORS, COLOR + 1));
    } else {
      Gfx2DSetRect(X, Y + STEP, 2.0f, -STEP);
      Gfx2DSetCornerColors(frame_color(COLORS, COLOR + 1), frame_color(COLORS, COLOR + 1), frame_color(COLORS, COLOR),
        frame_color(COLORS, COLOR));
    }
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
    Y += STEP;
    COLOR++;
  }
}

#pragma force_active on
// the frame with a corner missing, two parts of 32 colours that both begin at a corner of the whole
void NoticeLFrameDraw(NoticeLFrameProc *FRAME) {
  GXColor **COLORS = &FRAME->W.COLORS;

  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 20.0f, 1.0f);
  Gfx2DStateTexture(NULL, 0);
  Gfx2DStateEnd();
  if (FRAME->W.L_SHAPED) {
    // right and down along the steps
    draw_row(COLORS, FRAME->W.X, FRAME->W.X + FRAME->W.LEFT_WIDTH, FRAME->W.Y, 5, 0);
    draw_column(COLORS, FRAME->W.Y, FRAME->W.Y + FRAME->W.UPPER_HEIGHT, FRAME->W.X + FRAME->W.LEFT_WIDTH, 11, 5);
    draw_row(COLORS, FRAME->W.X + FRAME->W.LEFT_WIDTH, FRAME->W.X + FRAME->W.LEFT_WIDTH + FRAME->W.RIGHT_WIDTH,
      FRAME->W.Y + FRAME->W.UPPER_HEIGHT, 11, 16);
    draw_column(COLORS, FRAME->W.Y + FRAME->W.UPPER_HEIGHT, FRAME->W.Y + FRAME->W.UPPER_HEIGHT + FRAME->W.LOWER_HEIGHT,
      FRAME->W.X + FRAME->W.LEFT_WIDTH + FRAME->W.RIGHT_WIDTH, 5, 27);
    // left and up along the two whole sides
    draw_row(COLORS, FRAME->W.X + FRAME->W.LEFT_WIDTH + FRAME->W.RIGHT_WIDTH, FRAME->W.X,
      FRAME->W.Y + FRAME->W.UPPER_HEIGHT + FRAME->W.LOWER_HEIGHT, 16, 0);
    draw_column(COLORS, FRAME->W.Y + FRAME->W.UPPER_HEIGHT + FRAME->W.LOWER_HEIGHT, FRAME->W.Y, FRAME->W.X, 16, 16);
  } else {
    draw_row(COLORS, FRAME->W.X, FRAME->W.X + FRAME->W.LEFT_WIDTH + FRAME->W.RIGHT_WIDTH, FRAME->W.Y, 16, 0);
    draw_column(COLORS, FRAME->W.Y, FRAME->W.Y + FRAME->W.UPPER_HEIGHT + FRAME->W.LOWER_HEIGHT,
      FRAME->W.X + FRAME->W.LEFT_WIDTH + FRAME->W.RIGHT_WIDTH, 16, 16);
    draw_row(COLORS, FRAME->W.X + FRAME->W.LEFT_WIDTH + FRAME->W.RIGHT_WIDTH, FRAME->W.X + FRAME->W.LEFT_WIDTH,
      FRAME->W.Y + FRAME->W.UPPER_HEIGHT + FRAME->W.LOWER_HEIGHT, 5, 0);
    draw_column(COLORS, FRAME->W.Y + FRAME->W.UPPER_HEIGHT + FRAME->W.LOWER_HEIGHT, FRAME->W.Y + FRAME->W.UPPER_HEIGHT,
      FRAME->W.X + FRAME->W.LEFT_WIDTH, 11, 5);
    draw_row(COLORS, FRAME->W.X + FRAME->W.LEFT_WIDTH, FRAME->W.X, FRAME->W.Y + FRAME->W.UPPER_HEIGHT, 11, 16);
    draw_column(COLORS, FRAME->W.Y + FRAME->W.UPPER_HEIGHT, FRAME->W.Y, FRAME->W.X, 5, 27);
  }
}
#pragma pop

/* tu file vm_CreateNoticeFrame */
#pragma push
#pragma force_active on
// script call CreateNoticeFrame
s32 vm_CreateNoticeFrame(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT) {
  Proc802B0BB8 *PROC;

  if (ProcFind(lbl_80293AB0) != NULL) {
    PROC = ProcFind(lbl_80293AB0);
  } else {
    PROC = ProcStart(lbl_80293AB0, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT);
  }
  ((NoticeFrameProc *)PROC)->W.X = X;
  ((NoticeFrameProc *)PROC)->W.Y = Y;
  ((NoticeFrameProc *)PROC)->W.WIDTH = WIDTH;
  ((NoticeFrameProc *)PROC)->W.HEIGHT = HEIGHT;
  return 0;
}
#pragma pop

/* tu file NoticeFrameTick */
#pragma push
#pragma force_active on
void NoticeFrameTick(NoticeFrameProc *FRAME) {
  NoticeFrameDraw(FRAME);
}
#pragma pop

/* tu file NoticeFrameDraw */
#pragma push
#pragma use_lmw_stmw on
static inline void draw_corner(GXColor **COLORS, f32 X, f32 Y, s32 COLOR) {
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, 2.0f, 2.0f);
  Gfx2DSetGXColor(frame_color(COLORS, COLOR));
  Gfx2DEndDraw();
}

#pragma force_active on
// the rectangle: four sides of 15 pieces and a square in each corner
void NoticeFrameDraw(NoticeFrameProc *FRAME) {
  GXColor **COLORS = &FRAME->W.COLORS;
  f32 LEFT;
  f32 TOP;
  f32 RIGHT;
  f32 BOTTOM;

  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 20.0f, 1.0f);
  Gfx2DStateTexture(NULL, 0);
  Gfx2DStateEnd();
  LEFT = FRAME->W.X;
  TOP = FRAME->W.Y;
  RIGHT = FRAME->W.X + FRAME->W.WIDTH;
  BOTTOM = FRAME->W.Y + FRAME->W.HEIGHT;
  draw_row(COLORS, 2.0f + LEFT, RIGHT, TOP, 15, 1);
  draw_column(COLORS, 2.0f + TOP, BOTTOM, RIGHT, 15, 17);
  draw_row(COLORS, RIGHT, 2.0f + LEFT, BOTTOM, 15, 1);
  draw_column(COLORS, BOTTOM, 2.0f + TOP, LEFT, 15, 17);
  draw_corner(COLORS, 1.0f + LEFT, 1.0f + TOP, 0);
  draw_corner(COLORS, RIGHT - 1.0f, 1.0f + TOP, 16);
  draw_corner(COLORS, RIGHT - 1.0f, BOTTOM - 1.0f, 0);
  draw_corner(COLORS, 1.0f + LEFT, BOTTOM - 1.0f, 16);
}
#pragma pop

/* tu file NoticeFrameEnd */
#pragma push
#pragma force_active on
void NoticeFrameEnd(NoticeFrameProc *FRAME) {
  ArenaFree((u8 *)FRAME->W.COLORS);
  FRAME->W.COLORS = NULL;
}
#pragma pop

/* tu file NoticeFrameInit */
#pragma push
static inline void copy_color(GXColor *TO, GXColor *FROM) {
  TO->r = FROM->r;
  TO->g = FROM->g;
  TO->b = FROM->b;
  TO->a = FROM->a;
}

// from red to a light orange and back
static inline void fill_colors(NoticeFrameProc *FRAME, GXColor *COLORS) {
  s32 i;

  FRAME->W.COLORS = COLORS;
  for (i = 0; i < NOTICE_COLORS / 2; i++) {
    FRAME->W.COLORS[i].r = 0xFF;
    FRAME->W.COLORS[i].g = i * 14;
    FRAME->W.COLORS[i].b = i * 8;
    FRAME->W.COLORS[i].a = 0xFF;
    copy_color(&FRAME->W.COLORS[NOTICE_COLORS - 1 - i], &FRAME->W.COLORS[i]);
  }
}

#pragma force_active on
void NoticeFrameInit(NoticeFrameProc *FRAME) {
  fill_colors(FRAME, ArenaAlloc(NOTICE_COLORS * sizeof(GXColor), "", 0));
}
#pragma pop

/* tu file DrawInstructions */
#pragma push
#pragma use_lmw_stmw on
static inline s32 half(s32 VALUE) {
  return VALUE / 2;
}

static inline void draw_line(s32 X, s32 Y, s32 COLOR, char *LINE) {
  X = (s16)X;
  TextQueue(X, (s16)Y, COLOR, LINE);
}

#pragma force_active on
// a parchment with three lines in its middle, which say what to pick from the list beside it. a KEY can be NULL
void DrawInstructions(s32 X, s32 Y, char *KEY1, char *KEY2, char *KEY3) {
  s32 WIDTH;
  char *LINE;
  s32 SPACE;

  WIDTH = DrawParchment(X, Y);
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
  if (KEY1 != NULL) {
    LINE = MessageGet(KEY1);
    SPACE = WIDTH - TextWidth(LINE, -1, 1.0f);
    draw_line(X + half(SPACE), Y + 30, TEXT_BLACK, LINE);
  }
  if (KEY2 != NULL) {
    LINE = MessageGet(KEY2);
    SPACE = WIDTH - TextWidth(LINE, -1, 1.0f);
    draw_line(X + half(SPACE), Y + 60, TEXT_BROWN, LINE);
  }
  if (KEY3 != NULL) {
    KEY3 = MessageGet(KEY3);
    SPACE = WIDTH - TextWidth(KEY3, -1, 1.0f);
    draw_line(X + half(SPACE), Y + 84, TEXT_BROWN, KEY3);
  }
}
#pragma pop

// what the window beside the map says about the unit under the cursor while the player picks a target: the plate with its name
// and below it a panel with lines like "hp: 18/20"
#define WINDOW_ALPHA 0xB3
#define ITEMS_ALPHA 0x9A
#define LEFT_X 16
#define RIGHT_X 134

// one line with the short name of a value, which comes from the messages
static inline void draw_value(s32 X, s32 Y, char *KEY, s32 VALUE) {
  TextQueueStyled(X, Y, TEXT_WHITE, 1, 0, "#C06%s:#C01%2d", 1.0f, 0.0f, MessageGet(KEY), VALUE);
}

static inline void draw_hp(s32 Y, s32 HP, s32 MAX_HP) {
  TextQueueStyled(LEFT_X, Y, TEXT_WHITE, 1, 0, "#C06%s:#C01%2d#C04/%2d", 1.0f, 0.0f, MessageGet("MP_HP"), (s8)HP, MAX_HP);
}

static inline void draw_label(s32 X, s32 Y, char *KEY) {
  TextQueueStyled(X, Y, TEXT_WHITE, 1, 0, "#C06%s:", 1.0f, 0.0f, MessageGet(KEY));
}

// the icons of the states a unit is in, poison and the others, stand in a row behind their label
#define STATES_X 72
#define STATE_WIDTH 26

/* tu file TargetWindowDrawPair */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
// a unit that carries another one, and that one below it
void TargetWindowDrawPair(Unit802BB9C4 *UNIT) {
  s32 HP2;
  s32 HP;
  s32 VALUE;
  s32 NAME_X;
  s32 X2;
  s32 X;
  s32 i;

  DrawNamePlate(UNIT, 0, 0, 0);
  WindowDrawPanel(WINDOW_ALPHA, 0.0f, 32.0f, 224.0f, 184.0f, UNIT->GROUP->FACTION);
  DrawMoveDepth(-1.0f);
  DrawUseText();
  HP = UNIT->UHP;
  VALUE = UnitGetMaxHP(UNIT);
  draw_hp(44, HP, VALUE);
  VALUE = UnitGetWeight(UNIT);
  draw_value(RIGHT_X, 44, "MP_WGT", VALUE);
  draw_label(LEFT_X, 72, "MP_COND");
  for (i = 0, X = STATES_X; i < UnitStatesGetCount(&UNIT->ST); X += STATE_WIDTH, i++) {
    IconSheetDraw(lbl_802FA7E8, X, 74, UnitStatesGetIcon(&UNIT->ST, i));
  }
  UNIT = UNIT->LINK;
  DrawCarriedBox(9, 104, UNIT->GROUP->FACTION);
  DrawMoveDepth(-1.0f);
  DrawUseText();
  NAME_X = (207 - TextWidth(PersonGetName(UNIT->PERSON), -1, 1.0f)) / 2;
  TextQueue(NAME_X + 9, 108, TEXT_WHITE, PersonGetName(UNIT->PERSON));
  TextQueue(NAME_X - 15, 108, TEXT_WHITE, "#P051");
  HP2 = UNIT->UHP;
  VALUE = UnitGetMaxHP(UNIT);
  draw_hp(144, HP2, VALUE);
  VALUE = UnitGetWeight(UNIT);
  draw_value(RIGHT_X, 144, "MP_WGT", VALUE);
  draw_label(LEFT_X, 172, "MP_COND");
  for (i = 0, X2 = STATES_X; i < UnitStatesGetCount(&UNIT->ST); X2 += STATE_WIDTH, i++) {
    IconSheetDraw(lbl_802FA7E8, X2, 174, UnitStatesGetIcon(&UNIT->ST, i));
  }
}
#pragma pop

/* tu file TargetWindowDrawHitRate */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
// the target of a staff that can miss, with its resistance and the HIT_RATE
void TargetWindowDrawHitRate(Unit802BB9C4 *UNIT, s32 HIT_RATE) {
  s32 VALUE;
  s32 HP;
  s32 X;
  s32 i;

  DrawNamePlate(UNIT, 0, 0, 0);
  WindowDrawPanel(WINDOW_ALPHA, 0.0f, 32.0f, 224.0f, 108.0f, UNIT->GROUP->FACTION);
  DrawMoveDepth(-1.0f);
  DrawUseText();
  HP = UNIT->UHP;
  VALUE = UnitGetMaxHP(UNIT);
  draw_hp(44, HP, VALUE);
  VALUE = UnitGetMdef(UNIT);
  draw_value(LEFT_X, 72, "MP_MDEF", VALUE);
  draw_value(RIGHT_X, 72, "MP_HIT", HIT_RATE);
  draw_label(LEFT_X, 100, "MP_COND");
  for (i = 0, X = STATES_X; i < UnitStatesGetCount(&UNIT->ST); X += STATE_WIDTH, i++) {
    IconSheetDraw(lbl_802FA7E8, X, 102, UnitStatesGetIcon(&UNIT->ST, i));
  }
}
#pragma pop

/* tu file TargetWindowDrawStat */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// the target of a ward staff: one of its stats now and with GAIN on it
void TargetWindowDrawStat(Unit802BB9C4 *UNIT, s32 STAT, s32 GAIN) {
  s32 AFTER;
  s32 NOW;

  DrawNamePlate(UNIT, 0, 0, 0);
  WindowDrawPanel(WINDOW_ALPHA, 0.0f, 32.0f, 224.0f, 80.0f, UNIT->GROUP->FACTION);
  DrawMoveDepth(-1.0f);
  DrawUseText();
  NOW = UNIT->UHP;
  AFTER = UnitGetMaxHP(UNIT);
  draw_hp(44, NOW, AFTER);
  AFTER = UnitGetStat(UNIT, STAT);
  NOW = UnitGetStat(UNIT, STAT);
  TextQueueStyled(LEFT_X, 72, TEXT_WHITE, 1, 0, "#C06%s:#C01%2d \201\250 %2d", 1.0f, 0.0f, StatGetName(STAT), NOW, GAIN + AFTER);
}
#pragma pop

/* tu file TargetWindowDrawWeapons */
#pragma push
#ifdef __MWERKS__
// ItemCanRepair gives a word, and the original doesn't cut it down to a byte here
#define DRAW_WITH_WORD(SLOT, ACTIVE, X, Y) (*(void (*)(ItemSlot *, s32, s32, s32))&DrawItem)((SLOT), (ACTIVE), (X), (Y))
#else
#define DRAW_WITH_WORD(SLOT, ACTIVE, X, Y) DrawItem((SLOT), (ACTIVE), (X), (Y))
#endif

#define ITEMS_X 28
#define ITEMS_Y 44
#define ITEM_HEIGHT 28

#pragma force_active on
// the target of a hammerne staff: its four weapons, in grey what the staff can't mend
void TargetWindowDrawWeapons(Unit802BB9C4 *UNIT) {
  s32 Y;
  ItemSlot *SLOT;
  s32 i;
  s32 CAN_REPAIR;

  DrawNamePlate(UNIT, 0, 0, 1);
  DrawArmyItemsPanel(0, 32, 264, 136, UNIT->GROUP->FACTION, ITEMS_ALPHA);
  Y = ITEMS_Y;
  DrawMoveDepth(-1.0f);
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    CAN_REPAIR = ItemCanRepair(SLOT);
    DRAW_WITH_WORD(SLOT, CAN_REPAIR, ITEMS_X, Y);
    Y += ITEM_HEIGHT;
  }
}
#pragma pop

/* tu file TargetWindowDrawStealable */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// all a unit carries, weapons and staves above and items below. ACTIVE has a 0 for each slot that is drawn in grey
static inline void draw_all_items(Unit802BB9C4 *UNIT, u8 *ACTIVE) {
  u8 *NEXT;
  s32 Y;
  s32 i;

  DrawMoveDepth(-1.0f);
  NEXT = ACTIVE;
  Y = ITEMS_Y;
  for (i = 0; i < 4; i++) {
    DrawItem(UnitGetItem(UNIT, i), *NEXT, ITEMS_X, Y);
    Y += ITEM_HEIGHT;
    NEXT += 1;
  }
  Y += 24;
  i = 0;
  do {
    // rule: bytes the eight bytes are four for the weapons and four for the items
    DrawItem(&UNIT->ITEMS[4] + i, ACTIVE[4], ITEMS_X, Y);
    Y += ITEM_HEIGHT;
    i += 1;
    ACTIVE += 1;
  } while (i < 4);
}

// what the THIEF can steal from a unit
void TargetWindowDrawStealable(Unit802BB9C4 *UNIT, Unit802BB9C4 *THIEF) {
  u8 CAN_STEAL[8];
  u8 *FIRST;
  s32 i;
  u8 *NEXT;

  DrawNamePlate(UNIT, 0, 0, 1);
  DrawArmyItemsPanel(0, 32, 264, 272, UNIT->GROUP->FACTION, ITEMS_ALPHA);
  FIRST = CAN_STEAL;
  i = 0;
  NEXT = FIRST;
  do {
    ItemSlot *SLOT = UnitGetItemChecked(UNIT, i);
    if (SLOT->ITEM != NULL) {
      *NEXT = UnitCanSteal(THIEF, SLOT);
    }
    i += 1;
    NEXT += 1;
  } while (i < 8);
  draw_all_items(UNIT, FIRST);
}
#pragma pop

/* tu file TargetWindowDrawItems */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// the unit to trade with, in grey what it can't use itself
void TargetWindowDrawItems(Unit802BB9C4 *UNIT) {
  u8 CAN_USE[8];
  u8 *FIRST;
  s32 i;
  u8 *NEXT;

  DrawNamePlate(UNIT, 0, 0, 1);
  DrawArmyItemsPanel(0, 32, 264, 272, UNIT->GROUP->FACTION, ITEMS_ALPHA);
  FIRST = CAN_USE;
  i = 0;
  NEXT = FIRST;
  do {
    ItemSlot *SLOT = UnitGetItemChecked(UNIT, i);
    if (SLOT->ITEM != NULL) {
      *NEXT = UnitCanUseOrConsume(UNIT, SLOT->ITEM);
    }
    i += 1;
    NEXT += 1;
  } while (i < 8);
  draw_all_items(UNIT, FIRST);
}
#pragma pop

/* tu file TargetWindowDrawHeal */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma force_active on
// the target of a healing staff, its hp now and with HEAL on them
void TargetWindowDrawHeal(Unit802BB9C4 *UNIT, s32 HEAL) {
  s32 AFTER;
  s32 HP;
  s32 X;
  s32 i;

  DrawNamePlate(UNIT, 0, 0, 0);
  WindowDrawPanel(WINDOW_ALPHA, 0.0f, 32.0f, 224.0f, 80.0f, UNIT->GROUP->FACTION);
  DrawMoveDepth(-1.0f);
  DrawUseText();
  AFTER = HEAL + (s8)UNIT->UHP;
  if (AFTER > UnitGetMaxHP(UNIT)) {
    AFTER = UnitGetMaxHP(UNIT);
  }
  HP = UNIT->UHP;
  TextQueueStyled(LEFT_X, 44, TEXT_WHITE, 1, 0, "#C06%s:#C01%2d#C04/%2d#C01\201\250#C06%s:#C01%2d#C04/%2d", 1.0f, 0.0f,
    MessageGet("MP_HP"), (s8)HP, UnitGetMaxHP(UNIT), MessageGet("MP_HP"), AFTER, UnitGetMaxHP(UNIT));
  draw_label(LEFT_X, 72, "MP_COND");
  for (i = 0, X = STATES_X; i < UnitStatesGetCount(&UNIT->ST); X += STATE_WIDTH, i++) {
    IconSheetDraw(lbl_802FA7E8, X, 74, UnitStatesGetIcon(&UNIT->ST, i));
  }
}
#pragma pop

/* tu file TargetWindowDrawUnit */
#pragma push
#pragma force_active on
// a unit that is shoved, rescued, handed over or carries someone
void TargetWindowDrawUnit(Unit802BB9C4 *UNIT) {
  s32 VALUE;
  s32 HP;
  s32 i;
  s32 X;

  DrawNamePlate(UNIT, 0, 0, 0);
  WindowDrawPanel(WINDOW_ALPHA, 0.0f, 32.0f, 224.0f, 80.0f, UNIT->GROUP->FACTION);
  DrawMoveDepth(-1.0f);
  DrawUseText();
  HP = UNIT->UHP;
  VALUE = UnitGetMaxHP(UNIT);
  draw_hp(44, HP, VALUE);
  VALUE = UnitGetWeight(UNIT);
  draw_value(RIGHT_X, 44, "MP_WGT", VALUE);
  draw_label(LEFT_X, 72, "MP_COND");
  for (i = 0, X = STATES_X; i < UnitStatesGetCount(&UNIT->ST); X += STATE_WIDTH, i++) {
    IconSheetDraw(lbl_802FA7E8, X, 74, UnitStatesGetIcon(&UNIT->ST, i));
  }
}
#pragma pop

/* tu file DrawCarriedBox */
#pragma push
static inline void copy_box_color(GXColor *TO, GXColor FROM) {
  TO->r = FROM.r;
  TO->g = FROM.g;
  TO->b = FROM.b;
  TO->a = FROM.a;
}

static inline void draw_edge(s32 X, s32 Y, f32 WIDTH, f32 HEIGHT) {
  Gfx2DBeginDraw(4);
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0x4D);
  Gfx2DEndDraw();
}

#pragma force_active on
// the dark box for the unit that is carried, in the colour of its army, with thin lines around it. an enemy has no colour here,
// because only friends carry each other
void DrawCarriedBox(s32 X, s32 Y, s32 ARMY) {
  GXColor COLOR;

  switch (ARMY) {
  case FACTION_PLAYER:
    copy_box_color(&COLOR, CARRIED_PLAYER);
    break;
  case FACTION_THIRD:
    copy_box_color(&COLOR, CARRIED_THIRD);
    break;
  case FACTION_BROTHER:
    copy_box_color(&COLOR, CARRIED_BROTHER);
    break;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, 207.0f, 97.0f);
  Gfx2DSetGXColor(COLOR);
  Gfx2DEndDraw();
  draw_edge(X - 3, Y, 213.0f, 0.0f);
  draw_edge(X - 3, Y + 98, 213.0f, 0.0f);
  draw_edge(X, Y - 3, 0.0f, 103.0f);
  draw_edge(X + 208, Y - 3, 0.0f, 103.0f);
}
#pragma pop

/* tu file SayWeaponLevelUp */
#pragma push
#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
#endif

#define ICON_CODE_LENGTH 16
// "#P" and a number is an icon in a text, counted from 0 where the sheet counts from 1
static inline void add_kind_icon(char *TEXT, char *CODE, s32 KIND) {
  sprintf(CODE, "#P%03X", (u16)IconOfWeaponKind(lbl_802FA7E8, KIND, 0) - 1);
  strcat(TEXT, CODE);
}

#pragma opt_common_subs off
#pragma force_active on
// "weapon level up" with the icons of up to four kinds of weapon, -1 for none
void SayWeaponLevelUp(s32 KIND1, Proc802B0BB8 *PARENT, s32 KIND2, s32 KIND3, s32 KIND4) {
  char ICONS[72];
  char CODE4[ICON_CODE_LENGTH];
  char CODE3[ICON_CODE_LENGTH];
  char CODE2[ICON_CODE_LENGTH];
  char CODE1[ICON_CODE_LENGTH];

  ICONS[0] = 0;
  add_kind_icon(ICONS, CODE4, KIND1);
  if ((s8)KIND2 >= 0) {
    add_kind_icon(ICONS, CODE3, KIND2);
  }
  if ((s8)KIND3 >= 0) {
    add_kind_icon(ICONS, CODE2, KIND3);
  }
  if ((s8)KIND4 >= 0) {
    add_kind_icon(ICONS, CODE1, KIND4);
  }
  MessageSetVariable(0, ICONS);
  ReportOpen(MessageGet("MNT_WLVUP"), "SFX_FF_ITEM_GET1", PARENT, 1);
}
#pragma pop

/* tu file SayStatRaised */
#pragma push
#pragma force_active on
// "strength raised" and so on, for the first stat that the item adds to
void SayStatRaised(const ItemRec *ITEM, Proc802B0BB8 *PARENT) {
  char *KEY;

  KEY = (char *)ITEM;
  if ((s8)ITEM->BONUS[STAT_HP] != 0) {
    KEY = "MUP_HP";
  } else if ((s8)ITEM->BONUS[STAT_STRENGTH] != 0) {
    KEY = "MUP_STR";
  } else if ((s8)ITEM->BONUS[STAT_MAGIC] != 0) {
    KEY = "MUP_MPOW";
  } else if ((s8)ITEM->BONUS[STAT_SKILL] != 0) {
    KEY = "MUP_TECH";
  } else if ((s8)ITEM->BONUS[STAT_SPEED] != 0) {
    KEY = "MUP_QUICK";
  } else if ((s8)ITEM->BONUS[STAT_LUCK] != 0) {
    KEY = "MUP_LUCK";
  } else if ((s8)ITEM->BONUS[STAT_DEFENSE] != 0) {
    KEY = "MUP_DEF";
  } else if ((s8)ITEM->BONUS[STAT_RESISTANCE] != 0) {
    KEY = "MUP_MDEF";
  } else if ((s8)ITEM->BONUS[ITEM_BONUS_BUILD] != 0) {
    KEY = "MUP_BUILD";
  } else if ((s8)ITEM->BONUS[ITEM_BONUS_MOVE] != 0) {
    KEY = "MUP_IDO";
  }
  ReportOpen(MessageGet(KEY), "SFX_FF_ITEM_GET1", PARENT, 1);
}
#pragma pop

/* tu file SayItemReceived */
#pragma push
#pragma use_lmw_stmw on
#ifdef PORT_GAME_SDK
s32 snprintf(char *buf, u32 n, const char *fmt, ...);
#endif

#define MESSAGE_LENGTH 0x80
// the number of the first item in the "#P" codes
#define ITEM_ICON_CODES 0x60

static inline u8 item_icon(ItemSlot *SLOT) {
  if (SLOT->ITEM != NULL) {
    return SLOT->ITEM->ICON;
  }
  return 0;
}

#pragma force_active on
// "received", for an item handed over by another unit. the messages have a second form for a female unit
void SayItemReceived(ItemSlot *SLOT, Proc802B0BB8 *PARENT, Unit802BB9C4 *UNIT) {
  char ITEM_TEXT[MESSAGE_LENGTH];
  u8 ICON;

  ICON = item_icon(SLOT);
  snprintf(ITEM_TEXT, MESSAGE_LENGTH, "%s%s#P%03X", ItemSlotGetArticle(SLOT, 0), ItemSlotGetName(SLOT), ICON + ITEM_ICON_CODES);
  MessageSetVariable(0, ITEM_TEXT);
  ReportOpen(MessageGetFor("MNT_TRDI", UnitTstSkill(UNIT->SKILLS, SID_FEMALE)), NULL, PARENT, 0);
}
#pragma pop

/* tu file SayGoldGot */
#pragma push
#pragma force_active on
void SayGoldGot(s32 GOLD, Proc802B0BB8 *PARENT, sptr UNUSED) {
  char NUMBER[MESSAGE_LENGTH];

  snprintf(NUMBER, MESSAGE_LENGTH, "%d", GOLD);
  MessageSetVariable(0, NUMBER);
  ReportOpen(MessageGet("MNT_GETG"), "SFX_FF_ITEM_GET1", PARENT, 0);
}
#pragma pop

// a message with an item in it, its article, its name and its icon
static inline void say_item(char *KEY, char *SOUND, ItemSlot *SLOT, Proc802B0BB8 *PARENT, Unit802BB9C4 *UNIT) {
  char ITEM_TEXT[MESSAGE_LENGTH];

  snprintf(ITEM_TEXT, MESSAGE_LENGTH, "%s%s#P%03X", ItemSlotGetArticle(SLOT, 0), ItemSlotGetName(SLOT), item_icon(SLOT) + ITEM_ICON_CODES);
  MessageSetVariable(0, ITEM_TEXT);
  ReportOpen(MessageGetFor(KEY, UnitTstSkill(UNIT->SKILLS, SID_FEMALE)), SOUND, PARENT, 0);
}

/* tu file SayItemStolenByEnemy */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// "enemy stole"
void SayItemStolenByEnemy(ItemSlot *SLOT, Proc802B0BB8 *PARENT, Unit802BB9C4 *UNIT) {
  say_item("MNT_STLI_E", "SFX_FF_ITEM_LOST1", SLOT, PARENT, UNIT);
}
#pragma pop

/* tu file SayItemStolen */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// "you stole"
void SayItemStolen(ItemSlot *SLOT, Proc802B0BB8 *PARENT, Unit802BB9C4 *UNIT) {
  say_item("MNT_STLI_P", "SFX_FF_ITEM_GET1", SLOT, PARENT, UNIT);
}
#pragma pop

/* tu file SayItemGotByEnemy */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// "enemy swiped", for what an enemy finds in a chest
void SayItemGotByEnemy(ItemSlot *SLOT, Proc802B0BB8 *PARENT, Unit802BB9C4 *UNIT) {
  say_item("MNT_GETI_E", "SFX_FF_ITEM_LOST1", SLOT, PARENT, UNIT);
}
#pragma pop

/* tu file SayItemGot */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// "you got"
void SayItemGot(ItemSlot *SLOT, Proc802B0BB8 *PARENT, Unit802BB9C4 *UNIT) {
  say_item("MNT_GETI_P", "SFX_FF_ITEM_GET1", SLOT, PARENT, UNIT);
}
#pragma pop

/* tu file CommandPlatesClear */
#pragma push
// the plates with the names of the commands picked so far, from top to bottom ("item", "vulnerary")
extern struct CmdPlateProc *COMMAND_PLATES[8];
extern s32 COMMAND_PLATE_COUNT;

#pragma force_active on
// takes all plates away at once
void CommandPlatesClear(void) {
  COMMAND_PLATE_COUNT = 0;
  COMMAND_PLATES[0] = NULL;
  COMMAND_PLATES[1] = NULL;
  COMMAND_PLATES[2] = NULL;
  COMMAND_PLATES[3] = NULL;
  COMMAND_PLATES[4] = NULL;
  COMMAND_PLATES[5] = NULL;
  COMMAND_PLATES[6] = NULL;
  COMMAND_PLATES[7] = NULL;
  ProcEndScript(lbl_80293A88);
}
#pragma pop

/* tu file CommandPlatesCloseInTurn */
#pragma push
#pragma force_active on
// lets the plates slide out one after the other, the last one first. nothing calls it
void CommandPlatesCloseInTurn(void) {
  s16 TICKS;
  s32 i;

  if (COMMAND_PLATE_COUNT == 0) {
    return;
  }
  TICKS = 20;
  for (i = COMMAND_PLATE_COUNT - 1; i >= 0; i--) {
    PROC_OF(COMMAND_PLATES[i])->TIMER = TICKS;
    TICKS += 4;
  }
  COMMAND_PLATE_COUNT = 0;
}
#pragma pop

/* tu file CommandPlatesClose */
#pragma push
#pragma force_active on
// lets all plates slide out
void CommandPlatesClose(void) {
  while (COMMAND_PLATE_COUNT != 0) {
    if (COMMAND_PLATE_COUNT != 0) {
      ProcWake(PROC_OF(COMMAND_PLATES[--COMMAND_PLATE_COUNT]));
    }
  }
}
#pragma pop

/* tu file CommandPlateCloseLast */
#pragma push
#pragma force_active on
// lets the last plate slide out
void CommandPlateCloseLast(void) {
  if (COMMAND_PLATE_COUNT != 0) {
    COMMAND_PLATE_COUNT--;
    ProcWake(PROC_OF(COMMAND_PLATES[COMMAND_PLATE_COUNT]));
  }
}
#pragma pop

/* tu file CommandPlateOpen */
#pragma push
#define PLATE_TICKS 8
// a plate waits here on the right, and x is where it stands
#define PLATE_OUTSIDE_X 500.0f
#define PLATE_X 432.0f
#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
char *strcpy(char *, const char *);
#endif

#pragma force_active on
// adds a plate below the others, unless the last one has the same NAME. the z of a plate's place is its alpha
void CommandPlateOpen(char *NAME) {
  CmdPlateProc *PLATE;
  s32 INDEX;
  s32 Y;

  if (COMMAND_PLATE_COUNT > 0 && strcmp(COMMAND_PLATES[COMMAND_PLATE_COUNT - 1]->W.NAME, NAME) == 0) {
    return;
  }
  PLATE = PROC_VIEW_OF(CmdPlateProc, ProcStart(lbl_80293A88, (Proc802B0BB8 *)PROC_PRIORITY_LOW));
  COMMAND_PLATES[COMMAND_PLATE_COUNT++] = PLATE;
  INDEX = COMMAND_PLATE_COUNT - 1;
  strcpy(PLATE->W.NAME, NAME);
  Y = INDEX * 31 + 24;
  PLATE->W.FROM.x = PLATE_OUTSIDE_X;
  PLATE->W.FROM.y = Y;
  PLATE->W.FROM.z = 0.0f;
  PLATE->W.TO.x = PLATE_X;
  PLATE->W.TO.y = Y;
  PLATE->W.TO.z = 255.0f;
  PLATE->W.TICK = 0;
  PLATE->W.DURATION = PLATE_TICKS;
  PLATE->W.MODE = EASE_OUT_4;
  PLATE->W.INDEX = INDEX;
}
#pragma pop

/* tu file CommandPlateSlideOut */
#pragma push
static inline void set_place(Vec *PLACE, f32 X, f32 Y, f32 ALPHA) {
  PLACE->x = X;
  PLACE->y = Y;
  PLACE->z = ALPHA;
}

#pragma force_active on
// from where it is back to the outside
void CommandPlateSlideOut(CmdPlateProc *PLATE) {
  set_place(&PLATE->W.FROM, PLATE->W.POSITION.x, PLATE->W.POSITION.y, PLATE->W.POSITION.z);
  set_place(&PLATE->W.TO, PLATE_OUTSIDE_X, PLATE->W.POSITION.y, 0.0f);
  PLATE->W.TICK = 0;
  PLATE->W.DURATION = PLATE_TICKS;
  PLATE->W.MODE = EASE_IN_4;
}
#pragma pop

/* tu file CommandPlateTick */
#pragma push
#pragma force_active on
void CommandPlateTick(CmdPlateProc *PLATE) {
  if (PLATE->W.TICK <= PLATE->W.DURATION) {
    PLATE->W.POSITION.x = Ease(PLATE->W.MODE, PLATE->W.FROM.x, PLATE->W.TO.x, PLATE->W.TICK, PLATE->W.DURATION);
    PLATE->W.POSITION.y = Ease(PLATE->W.MODE, PLATE->W.FROM.y, PLATE->W.TO.y, PLATE->W.TICK, PLATE->W.DURATION);
    PLATE->W.POSITION.z = Ease(EASE_LINEAR, PLATE->W.FROM.z, PLATE->W.TO.z, PLATE->W.TICK, PLATE->W.DURATION);
    PLATE->W.TICK++;
  }
  if ((u8)MapViewIsShown()) {
    DrawCommandPlate(PORT_HUD_RIGHT(PLATE->W.POSITION.x), PLATE->W.POSITION.y, PLATE->W.POSITION.z, PLATE->W.INDEX, PLATE->W.NAME);
    Gfx2DStateReset();
  }
}
#pragma pop

#pragma push
#pragma force_active on
// the plate comes in from the right, stays, and goes out again when CommandPlateCloseLast or CommandPlatesClose wakes it. its timer
// (CommandPlatesCloseInTurn) lets it go too
PORT_SECTION(".data") ProcWord lbl_80293A88[10] = {
  0x00002003, (ProcWord)"E_CmdPlate",
  0x0000201A, (ProcWord)&CommandPlateTick,
  0x0000200F, (ProcWord)&CommandPlateSlideOut,
  0x0008101B,
  0x0000201A, (ProcWord)&CommandPlateTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80293AB0[11] = {
  0x00002003, (ProcWord)"E_NoticeFrame",
  0x00001008,
  0x00002004, (ProcWord)&NoticeFrameEnd,
  0x0000200F, (ProcWord)&NoticeFrameInit,
  0x0000100A,
  0x0000201A, (ProcWord)&NoticeFrameTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80293ADC[11] = {
  0x00002003, (ProcWord)"E_NoticeFrame",
  0x00001008,
  0x00002004, (ProcWord)&NoticeFrameEnd,
  0x0000200F, (ProcWord)&NoticeFrameInit,
  0x0000100A,
  0x0000201A, (ProcWord)&NoticeLFrameTick,
  0x00000000
};
// up in 16 ticks, three seconds in its place, and down again
PORT_SECTION(".data") ProcWord lbl_80293B08[18] = {
  0x00002003, (ProcWord)"E_Popup",
  0x00002004, (ProcWord)&PopupEnd,
  0x00002005, (ProcWord)&PopupDraw,
  0x0000200F, (ProcWord)&PopupSlideIn,
  0x0000201A, (ProcWord)&PopupSlide,
  0x00B4101B,
  0x0000100B,
  0x0000200F, (ProcWord)&PopupSlideOut,
  0x0000201A, (ProcWord)&PopupSlide,
  0x00000000,
  0x00000000
};
PORT_SECTION(".rodata") F4 POPUP_PLACES_Y = {{375.0f, 325.0f, 275.0f, 225.0f}};
#pragma pop
