#include "m2c/m2c_prelude.h"
#include "game/system/cache_flags.h"
#include "game/gfx/texture_palette.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/map/achievements_work.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/map/achievements_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/game_new.h"
#include "game/gxcolor.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/menu_backdrop.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#include "game/proto/text_color_get.h"
#include "game/proto/memory_card.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the bonus experience of a chapter, E_ArchieveDisp: a list of what the player has achieved, with the numbers counting up

// the strings before those of this file, in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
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
}

#pragma force_active on
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *BLOCK);
#endif

extern s32 lbl_80376508;
extern s8 lbl_8037650C;

// PHASE
#define PHASE_START 0
#define PHASE_FIRST_LINE 1
#define PHASE_ALL_SHOWN 6

// how much a number grows on a tick
#define COUNT_STEP 7

// the pictures of window/achieve.cms
typedef enum AchievementsPicture {
  PICTURE_FRAME,
  PICTURE_TITLE,
  PICTURE_TOTAL,
  // the french words are longer
  PICTURE_FRAME_FRENCH
} AchievementsPicture;

void AchievementsEnd(void *OBJECT);
void AchievementsCount(void *OBJECT);
void AchievementsDraw(void *OBJECT);
void AchievementsDrawList(AchievementsState *ACHIEVEMENTS, f32 X, f32 Y);
void AchievementsWaitForPictures(void *OBJECT);
void AchievementsBegin(void *OBJECT);

#define LABEL_END 99

PORT_SECTION(".data") ProcWord AchievementsScript[24] = {
  0x00002003, (ProcWord)"E_ArchieveDisp",
  0x00012102, 0x00000000,
  0x0001100A,
  0x0000200F, (ProcWord)&AchievementsBegin,
  0x0000201A, (ProcWord)&AchievementsWaitForPictures,
  0x0000200F, (ProcWord)&MenuBackdropOpen,
  0x00022102, 0x0000012C,
  0x00001104,
  0x0000201A, (ProcWord)&AchievementsCount,
  0x00032102, 0x0000012C,
  0x00001104,
  // LABEL_END
  0x00631001,
  0x0000200F, (ProcWord)&AchievementsEnd,
  0x00000000, 0x00000000};

// adds the bonus experience of the chapter to what the player has, and shows the list, which can be turned off
void AchievementsOpen(void *PARENT) {
  AchievementsState *STATE;
  AchievementsProc *PROC;
  void *TABLE;
  TABLE = __nw__FUl(sizeof(Tbl80376504));
  AchievementsConstruct(TABLE, lbl_8033A708.BEXP);
  AchievementsCollect(TABLE);
  lbl_8033A708.REPO_SCORE = AchievementsGetSum(TABLE);
  lbl_8033A708.BEXP = AchievementsGetTotal(TABLE);
  if (lbl_8033A708.OPT.F.ARCHIVES_OFF != 1 && SystemIsFinished(&SYSTEM_RECORD) != 0) {
    PROC = PROC_VIEW_OF(AchievementsProc, ProcStartBlocking(AchievementsScript, PARENT));
    PROC->W.STATE = (AchievementsState *)ArenaAlloc(sizeof(AchievementsState), "", 0);
    PROC->W.DRAW = NULL;
    STATE = PROC->W.STATE;
    STATE->PICTURES = NULL;
    STATE->TABLE = (Tbl80376504 *)TABLE;
  }
}

void AchievementsEnd(void *OBJECT) {
  AchievementsProc *PROC = (AchievementsProc *)OBJECT;
  AchievementsState *STATE = PROC->W.STATE;

  __dl__FPv(STATE->TABLE);
  if (PROC->W.DRAW != NULL) {
    ProcEnd(PROC->W.DRAW);
  }
  if (STATE->PICTURES != NULL) {
    TexturesReleaseSlot(&STATE->PICTURES);
  }
  ArenaFree((u8 *)STATE);
}

// counts one line after the other up, with a sound on every fourth tick. a or b shows everything at once, then it ends the list
void AchievementsCount(void *OBJECT) {
  AchievementsState *STATE = ((AchievementsProc *)OBJECT)->W.STATE;
  Tbl80376504 *TABLE = STATE->TABLE;
  u32 PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  s32 i;
  s32 LINE;

  // a static of the function in the original
  if (!lbl_8037650C) {
    lbl_80376508 = 0;
    lbl_8037650C = 1;
  }
  switch (STATE->PHASE) {
  case PHASE_START:
    STATE->PHASE = PHASE_FIRST_LINE;
    STATE->TICKS = 0;
    lbl_80376508 = 0;
    break;
  case PHASE_FIRST_LINE:
  case PHASE_FIRST_LINE + 1:
  case PHASE_FIRST_LINE + 2:
  case PHASE_FIRST_LINE + 3:
  case PHASE_FIRST_LINE + 4:
    if (TABLE->N == 0) {
      STATE->PHASE = PHASE_ALL_SHOWN;
      STATE->TICKS = 0;
      break;
    }
    if ((PRESSED & PAD_KEY_A) || (PRESSED & PAD_KEY_B)) {
      for (i = 0; i < TABLE->N; i++) {
        STATE->VALUES[i] = TABLE->vals[i];
      }
      STATE->TOTAL = AchievementsGetSum(TABLE);
      STATE->BONUS = AchievementsGetTotal(TABLE);
      STATE->PHASE = PHASE_ALL_SHOWN;
      break;
    }
    LINE = STATE->PHASE - PHASE_FIRST_LINE;
    if (STATE->VALUES[LINE] >= TABLE->vals[LINE]) {
      // ten ticks until the next line
      STATE->VALUES[LINE] = TABLE->vals[LINE];
      STATE->TICKS++;
      if (STATE->TICKS >= 10) {
        if (LINE < TABLE->N - 1) {
          STATE->PHASE++;
          STATE->TICKS = 0;
          lbl_80376508 = 0;
        } else {
          STATE->PHASE = PHASE_ALL_SHOWN;
          STATE->TICKS = 0;
        }
      }
    } else {
      STATE->VALUES[LINE] += COUNT_STEP;
      STATE->TOTAL += COUNT_STEP;
      if (STATE->TOTAL > AchievementsGetSum(TABLE)) {
        STATE->TOTAL = AchievementsGetSum(TABLE);
      }
      STATE->BONUS += COUNT_STEP;
      if (STATE->BONUS > AchievementsGetTotal(TABLE)) {
        STATE->BONUS = AchievementsGetTotal(TABLE);
      }
      if (lbl_80376508 == 0) {
        SFXPlay("SFX_SYS_EVT_EXP_UP1", 100);
      }
      lbl_80376508++;
      lbl_80376508 %= 4;
    }
    break;
  case PHASE_ALL_SHOWN:
    if ((PRESSED & PAD_KEY_A) || (PRESSED & PAD_KEY_B)) {
      ProcWake((Proc802B0BB8 *)OBJECT);
    }
    break;
  }
}

static inline void move_depth(f32 DEPTH) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(DEPTH);
  Gfx2DStateEnd();
}

static inline void set_no_picture(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
}

static inline void draw_picture(AchievementsState *STATE, s32 PICTURE, f32 X, f32 Y, u8 ALPHA) {
  ResFixA *IMAGE = PORT_PTR(ResFixA, TexturesGet(STATE->PICTURES, PICTURE)->a);
  f32 HEIGHT = IMAGE->height;
  f32 WIDTH = IMAGE->width;
  GXColor COLOR = *TextColorGet(1);
  u16 TEXTURE_W;
  u16 TEXTURE_H;
  IMAGE = PORT_PTR(ResFixA, TexturesGet(STATE->PICTURES, PICTURE)->a);
  TEXTURE_W = IMAGE->width;
  TEXTURE_H = IMAGE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(STATE->PICTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(0.0f);
  Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, TEXTURE_W, TEXTURE_H);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

static inline void draw_centered(char *TEXT) {
  f32 WIDTH = TextWidth(TEXT, -1, 1.0f);
  TextQueueStyled(304.0f - 0.5f * WIDTH, 32, 2, 0, 0, TEXT, 1.0f, 0.0f);
}

// the bar with all the bonus experience
static inline void draw_total(AchievementsState *STATE) {
  f32 X;
  draw_picture(STATE, PICTURE_TOTAL, 304.0f, 332.0f, 0xCD);
  move_depth(-1.0f);
  set_no_picture();
  if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
    X = 344.0f;
  } else {
    X = 328.0f;
  }
  TextQueueStyled(X, 350, 25, 1, 0, MessageGet("Ms_ach_soukei"), 1.0f, 0.0f);
  TextQueueStyled(382, 344, 6, 1, 0, "%6d", 1.5f, 0.0f, STATE->BONUS);
  X = 496.0f;
  if (SYSTEM_RECORD.lang != LANGUAGE_JAPANESE) {
    X -= 12.0f;
  }
  TextQueueStyled(X, 344, 25, 1, 1, MessageGet("MESS_SHOPINFO_BEXP"), 1.5f, 0.0f);
}

// draws the title on its band, the list, and the total below
void AchievementsDraw(void *OBJECT) {
  AchievementsState *STATE;

  STATE = ((AchievementsProc *)OBJECT)->W.STATE;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 30.0f, 1.0f);
  Gfx2DStateEnd();
  move_depth(-1.0f);

  // the band has one half in the picture, the left one is its mirror
  Gfx2DStateBegin();
  Gfx2DStatePicture(STATE->PICTURES, PICTURE_TITLE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(304.0f, 18.0f, 0.0f, 0.0f);
  Gfx2DSetCorner2(608.0f, 74.0f, 304.0f, 56.0f);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(0.0f, 18.0f, 304.0f, 0.0f);
  Gfx2DSetCorner2(304.0f, 74.0f, 0.0f, 56.0f);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  move_depth(-1.0f);
  set_no_picture();
  draw_centered(MessageGet("Ms_ach_title"));
  move_depth(2.0f);

  AchievementsDrawList(STATE, 64.0f, 90.0f);

  move_depth(-1.0f);
  draw_total(STATE);
  move_depth(2.0f);
}

#pragma use_lmw_stmw on
#pragma opt_loop_invariants off

// draws the list at x and y, with the sum of the chapter below
void AchievementsDrawList(AchievementsState *ACHIEVEMENTS, f32 X, f32 Y) {
  f32 LINE_Y;
  f32 TOTAL_X;
  f32 TOTAL_Y;
  AchievementsState *STATE = ACHIEVEMENTS;
  s32 i;
  f32 NAME_X;
  f32 VALUE_X;

  move_depth(-1.0f);
  if (SYSTEM_RECORD.lang == LANGUAGE_FRENCH) {
    draw_picture(ACHIEVEMENTS, PICTURE_FRAME_FRENCH, X, Y, 0xFF);
  }
  draw_picture(ACHIEVEMENTS, PICTURE_FRAME, X, Y, 0xFF);
  move_depth(-1.0f);
  LINE_Y = 16.0f + Y;
  NAME_X = 40.0f + X;
  VALUE_X = 350.0f + X;
  for (i = 0; i < STATE->TABLE->N; i++) {
    f32 TEXT_Y = LINE_Y + i * 32;
    set_no_picture();
    TextQueueStyled(NAME_X, TEXT_Y, 1, 1, 0, AchievementsGetText(STATE->TABLE, i), 1.0f, 0.0f);
    TextQueueStyled(VALUE_X, TEXT_Y, 6, 1, 0, "%6d", 1.0f, 0.0f, STATE->VALUES[i]);
  }
  TOTAL_X = 284.0f + X;
  if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
    TOTAL_X += 10.0f;
  }
  if ((u8)(s8)SYSTEM_RECORD.lang == LANGUAGE_FRENCH) {
    TOTAL_X -= 48.0f;
  }
  TextQueueStyled(TOTAL_X, TOTAL_Y = 186.0f + Y, 25, 0, 1, MessageGet("Ms_ach_goukei"), 1.0f, 0.0f);
  TextQueueStyled(VALUE_X, TOTAL_Y, 6, 1, 0, "%6d", 1.0f, 0.0f, STATE->TOTAL);
  LINE_Y = 434.0f + X;
  if (SYSTEM_RECORD.lang != LANGUAGE_JAPANESE) {
    LINE_Y -= 12.0f;
  }
  TextQueueStyled(LINE_Y, TOTAL_Y, 25, 0, 1, MessageGet("MESS_SHOPINFO_BEXP"), 1.0f, 0.0f);
  move_depth(2.0f);
}
#pragma opt_loop_invariants reset
#pragma use_lmw_stmw reset

#pragma push
#pragma opt_common_subs off
// waits for the pictures
void AchievementsWaitForPictures(void *OBJECT) {
  AchievementsProc *PROC = (AchievementsProc *)OBJECT;
  AchievementsState *STATE = PROC->W.STATE;
  if (CacheGetFlags("window/achieve.cms") & CACHE_READY) {
    TexturesLoadSlot(&STATE->PICTURES, "window/achieve.cms");
    PROC->W.DRAW = (Proc802B0BB8 *)AutoCall((void *)AchievementsDraw, (sptr)OBJECT);
    ProcWake(OBJECT);
  }
}
#pragma pop

void AchievementsBegin(void *OBJECT) {
  AchievementsState *STATE = ((AchievementsProc *)OBJECT)->W.STATE;

  SoundStopAll(1000);
  // the chapter has no achievements at all
  if ((sptr)STATE->TABLE->f220 == 0) {
    ProcGoto((Proc802B0BB8 *)OBJECT, LABEL_END);
    return;
  }
  STATE->PHASE = PHASE_START;
  STATE->TICKS = 0;
  STATE->VALUES[0] = 0;
  STATE->VALUES[1] = 0;
  STATE->VALUES[2] = 0;
  STATE->VALUES[3] = 0;
  STATE->VALUES[4] = 0;
  STATE->TOTAL = 0;
  STATE->BONUS = AchievementsGetTotal(STATE->TABLE) - AchievementsGetSum(STATE->TABLE);
  CachePreload("window/achieve.cms");
}
