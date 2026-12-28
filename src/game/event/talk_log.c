#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gxcolor.h"
#include "game/port_wide.h"
#include "game/gfx/scroll_bar.h"
#include "game/text/text_colors.h"
#include "game/event/talk_log_ring.h"
#include "game/map/game_state.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/gfx/gfx2d_queue.h"
#ifndef __MWERKS__
#include "game/system/database_tables.h"
#endif
#include "game/proto/menu_and_prompt_slots.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/face.h"
#include "game/proto/talk_log.h"
#include "game/proto/chapter_files.h"
#include "game/proto/text_color_get.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the strings in the order the original has them
static void tu_pool_lbl_8027E100(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
}

PORT_C_BEGIN
#ifdef __MWERKS__
void *BMGetChapterData(void *STATE);
void *__nw__FUl(s32 SIZE);
void ListBarDraw(void *BAR);
#endif
#ifdef PORT_GAME_SDK
s32 sprintf(char *DEST, const char *FORMAT, ...);
char *strrchr(const char *TEXT, int LETTER);
void GXSetScissor(u32 LEFT, u32 TOP, u32 WIDTH, u32 HEIGHT);
#endif

// how many lines show, and how high they are
#define SHOWN_LINES 15
#define LINE_HEIGHT 25
#define PAGE_HEIGHT (SHOWN_LINES * LINE_HEIGHT)
#define FASTEST 12

void TalkLogKill(void);
void TalkLogInit(void);
void TalkLogUpdate(Proc802B0BB8 *PROC);
void TalkLogTickDraw(void);
void TalkLogDraw(TalkLog *LOG);
void TalkLogClip(void);

#pragma force_active on

// the log on the screen
PORT_SECTION(".data") ProcWord TALK_LOG_SCRIPT[14] = {
  0x00002003, (ProcWord)"E_LogV",
  0x54911001,
  0x00002005, (ProcWord)&TalkLogTickDraw,
  0x00002004, (ProcWord)&TalkLogKill,
  0x0000200F, (ProcWord)&TalkLogInit,
  0x0002100A,
  0x0000201A, (ProcWord)&TalkLogUpdate,
  0x0000100B,
  0x00000000
};

// COLUMN is a local of the caller without a value
static inline void put_letter(char LETTER, s32 COLUMN) {
  if (!(lbl_803753B0 & TALK_NOT_LOGGED)) {
    TALK_LOG.LINE_IS_NEW = 0;
    COLUMN = TALK_LOG.COLUMN;
    if (COLUMN <= TALK_LOG_COLUMNS - 2) {
      TALK_LOG.LINES[TALK_LOG_ROW(TALK_LOG.LINE)][COLUMN] = LETTER;
      TALK_LOG.COLUMN++;
      TALK_LOG.LINES[TALK_LOG_ROW(TALK_LOG.LINE)][TALK_LOG.COLUMN] = 0;
    }
  }
}

static inline void end_line(void) {
  if (TALK_LOG.LINE_IS_NEW == 0) {
    TALK_LOG.LINES[TALK_LOG_ROW(TALK_LOG.LINE)][TALK_LOG.COLUMN] = 0;
    TALK_LOG.COLUMN = 0;
    TALK_LOG.LINE++;
    TALK_LOG.LINES[TALK_LOG_ROW(TALK_LOG.LINE)][0] = 0;
    TALK_LOG.LINE_IS_NEW = 1;
  }
}

static inline void put_text(char *TEXT, s32 COLUMN) {
  if (lbl_803753B0 & TALK_NOT_LOGGED) return;
  while (*TEXT) put_letter(*TEXT++, COLUMN);
}

// writes the title of the chapter into the log
void TalkLogAddChapter(void) {
  char TITLE[0x58];
  s32 COLUMN;
  sprintf(TITLE, "-F*=== %s ===", ChapterTitle(BMGetChapterData(&lbl_8033A708)));
  put_letter(' ', COLUMN);
  end_line();
  put_text(TITLE, COLUMN);
}

static inline s32 smaller(s32 FIRST, s32 SECOND) { return FIRST < SECOND ? FIRST : SECOND; }

static inline void set_up_view(void) {
  TutorialScrollBar *BAR;

  TALK_LOG.ALPHA = 0;
  TALK_LOG.ALPHA_STEP = 32;
  TALK_LOG.SPEED = 0;
  TALK_LOG.DIRECTION = 0;
  TALK_LOG.SCROLL = 0;
  TALK_LOG.SCROLL_END = (smaller(TALK_LOG.LINE, TALK_LOG_LINES) - SHOWN_LINES) * LINE_HEIGHT;
  if (TALK_LOG.SCROLL_END < 0) {
    TALK_LOG.SCROLL_END = 0;
  }
  if (TALK_LOG.SCROLL_END != 0) {
    BAR = (TutorialScrollBar *)__nw__FUl(sizeof(TutorialScrollBar));
    if (BAR != NULL) {
      BAR = ListBarConstruct(BAR);
    }
    TALK_LOG.SCROLL_BAR = BAR;
    ListBarSetPlace(BAR, 576, 54, 372);
    ListBarSetDepth(TALK_LOG.SCROLL_BAR, 16.0f);
    ListBarSetTotal(TALK_LOG.SCROLL_BAR, TALK_LOG.SCROLL_END + PAGE_HEIGHT);
    ListBarSetVisible(TALK_LOG.SCROLL_BAR, PAGE_HEIGHT);
  } else {
    TALK_LOG.SCROLL_BAR = NULL;
  }
}

// shows the log
void TalkLogOpen(void *PARENT) {
  if (!(lbl_803753B0 & TALK_NOT_LOGGED)) {
    ProcStartBlocking(TALK_LOG_SCRIPT, (Proc802B0BB8 *)PARENT);
    set_up_view();
  }
}

PORT_C_END

#pragma push
#pragma cplusplus on
#ifdef __MWERKS__
struct ScrollBar {
  u8 BYTES[0x2C];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual ~ScrollBar();
};
#endif

#pragma force_active on
extern "C" {
void TalkLogKill(void) {
  if (TALK_LOG.SCROLL_BAR != 0) {
#ifdef __MWERKS__
    delete (ScrollBar *)TALK_LOG.SCROLL_BAR;
#else
    port_scrollbar_delete(TALK_LOG.SCROLL_BAR);
#endif
  }
  TALK_LOG.SCROLL_BAR = 0;
}
#pragma force_active off
}
#pragma pop

PORT_C_BEGIN
void TalkLogInit(void) {
  set_up_view();
}

static inline s8 get_speed(const TalkLog *LOG) { return LOG->SPEED; }

// up and down scroll, faster as long as they are held
static inline u8 speed_up(void) {
  u8 HELD;

  HELD = 0;
  if ((PLAYER_PAD->held & PAD_ANY_UP) && (TALK_LOG.DIRECTION > 0 || get_speed(&TALK_LOG) == 0)) {
    TALK_LOG.DIRECTION = 1;
    HELD = 1;
    TALK_LOG.SPEED++;
  }
  if ((PLAYER_PAD->held & PAD_ANY_DOWN) && (TALK_LOG.DIRECTION < 0 || get_speed(&TALK_LOG) == 0)) {
    TALK_LOG.DIRECTION = -1;
    HELD = 1;
    TALK_LOG.SPEED++;
  }
  return HELD;
}

#pragma push
#pragma opt_dead_assignments off
// one tick of the log. b and z close it
void TalkLogUpdate(Proc802B0BB8 *PROC) {
  u8 HELD;

  HELD = speed_up();
  if (!HELD) {
    TALK_LOG.SPEED--;
  }
  if (TALK_LOG.SPEED > FASTEST) {
    TALK_LOG.SPEED = FASTEST;
  }
  if (TALK_LOG.SPEED < 0) {
    TALK_LOG.SPEED = 0;
  }
  TALK_LOG.SCROLL += TALK_LOG.SPEED * TALK_LOG.DIRECTION;
  if (TALK_LOG.SCROLL > TALK_LOG.SCROLL_END) {
    TALK_LOG.SCROLL = TALK_LOG.SCROLL_END;
    TALK_LOG.SPEED = 0;
  }
  if (TALK_LOG.SCROLL < 0) {
    TALK_LOG.SCROLL = 0;
    TALK_LOG.SPEED = 0;
  }
  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & (PAD_KEY_B | PAD_KEY_Z)) {
    TALK_LOG.ALPHA_STEP = -32;
    PROC->TIMER = 8;
    ProcWake(PROC);
    return;
  }
  if (lbl_803753B0 & EVENT_SILENT) {
    ProcEnd(PROC);
  }
}
#pragma pop

void TalkLogTickDraw(void) {
  TalkLogDraw(&TALK_LOG);
}

#pragma push
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
// draws the log over a dark field, the newest line at the bottom. names have their colour and stand in front of the other lines
void TalkLogDraw(TalkLog *LOG) {
  s32 i;
  LOG->ALPHA += LOG->ALPHA_STEP;
  if (LOG->ALPHA > 0xFF) {
    LOG->ALPHA = 0xFF;
  }
  if (LOG->ALPHA < 0) {
    LOG->ALPHA = 0;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 17.0f, 1.0f);
  Gfx2DStateTexture(0, 0x10);
  Gfx2DStateAlpha(LOG->ALPHA);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorners(16.0f, 43.0f, 592.0f, 434.0f);
  Gfx2DSetColor(0, 0, 0, 200);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 16.0f, 1.0f);
  Gfx2DStateTexture(0, 0x13);
#ifdef __MWERKS__
  Gfx2DStateSetCall((Gfx2DStateCall)TalkLogClip, 0);
#else
  port_gfx2d_state_action(port_gfx2d_80122880, NULL);
#endif
  Gfx2DStateEnd();
  for (i = 0; i < SHOWN_LINES + 1; i++) {
    s32 LINE = LOG->LINE - i - LOG->SCROLL / LINE_HEIGHT;
    char *TEXT;
    s32 Y;
    if (LINE < 0) {
      break;
    }
    TEXT = LOG->LINES[TALK_LOG_ROW(LINE)];
    Y = LOG->SCROLL % LINE_HEIGHT + (401 - i * LINE_HEIGHT);
    if (TEXT[0] == '-' && TEXT[1] == 'F') {
      char NAME[0x24];
      Gfx2DBeginDraw(6);
      Gfx2DSetTextPosition(48.0f, Y);
      Gfx2DSetGXColor(*TextColorGet(TEXT_LOG_NAME));
      sprintf(NAME, "%s", strrchr(TEXT, '*') + 1);
      Gfx2DSetText(NAME);
      Gfx2DEndDraw();
    } else {
      s32 RISE = 0;
      // "#F01", another font
#ifdef __MWERKS__
      if (*(u32 *)TEXT == 0x23463031) {
#else
      if (TEXT[0] == '#' && TEXT[1] == 'F' && TEXT[2] == '0' && TEXT[3] == '1') {
#endif
        RISE = -4;
      }
      Gfx2DBeginDraw(7);
      Gfx2DSetTextPosition(72.0f, Y + RISE);
      Gfx2DSetText(TEXT);
      Gfx2DEndDraw();
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  if (LOG->SCROLL_BAR != NULL) {
    ListBarSetPosition(LOG->SCROLL_BAR, LOG->SCROLL_END - LOG->SCROLL);
    ListBarDraw(LOG->SCROLL_BAR);
  }
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}
#pragma pop

// cuts the lines off at the dark field
void TalkLogClip(void) {
  PORT_SCISSOR_2D(0, 51, 608, PAGE_HEIGHT);
}

#ifndef __MWERKS__
void port_gfx2d_80122880(void *ARGUMENT) {
  (void)ARGUMENT;
  TalkLogClip();
}
#endif

static inline void add_letter(TalkLog *LOG, u8 LETTER) {
  s32 COLUMN;
  if (lbl_803753B0 & TALK_NOT_LOGGED) {
    return;
  }
  LOG->LINE_IS_NEW = 0;
  COLUMN = LOG->COLUMN;
  if (COLUMN > TALK_LOG_COLUMNS - 2) {
    return;
  }
  LOG->LINES[TALK_LOG_ROW(LOG->LINE)][COLUMN] = LETTER;
  LOG->COLUMN++;
  LOG->LINES[TALK_LOG_ROW(LOG->LINE)][LOG->COLUMN] = 0;
}

static inline void add_text(TalkLog *LOG, const char *TEXT) {
  if (lbl_803753B0 & TALK_NOT_LOGGED) {
    return;
  }
  while (*TEXT) {
    add_letter(LOG, *TEXT++);
  }
}

static inline void add_mark(TalkLog *LOG, const char *TEXT, u32 *LETTER, s32 *COLUMN) {
  if (lbl_803753B0 & TALK_NOT_LOGGED) {
    return;
  }
  while (*TEXT) {
    *LETTER = *(const u8 *)TEXT++;
    if (lbl_803753B0 & TALK_NOT_LOGGED) {
      continue;
    }
    LOG->LINE_IS_NEW = 0;
    *COLUMN = LOG->COLUMN;
    if (*COLUMN > TALK_LOG_COLUMNS - 2) {
      continue;
    }
    LOG->LINES[TALK_LOG_ROW(LOG->LINE)][*COLUMN] = *LETTER;
    LOG->COLUMN++;
    LOG->LINES[TALK_LOG_ROW(LOG->LINE)][LOG->COLUMN] = 0;
  }
}

static inline void end_log_line(TalkLog *LOG) {
  if (LOG->LINE_IS_NEW) {
    return;
  }
  LOG->LINES[TALK_LOG_ROW(LOG->LINE)][LOG->COLUMN] = 0;
  LOG->COLUMN = 0;
  LOG->LINE++;
  LOG->LINES[TALK_LOG_ROW(LOG->LINE)][LOG->COLUMN] = 0;
  LOG->LINE_IS_NEW = 1;
}

// writes the name of the speaker into the log when it is another one than before, by the key of the face. the guide has an empty name
void TalkLogSetSpeaker(TalkLog *LOG, char *SPEAKER) {
  u32 LETTER;
  s32 COLUMN;
  if (SPEAKER == LOG->SPEAKER) {
    return;
  }
  LOG->SPEAKER = SPEAKER;
  if (SPEAKER == NULL) {
    return;
  }
  if (*SPEAKER == 'G') {
    add_mark(LOG, "-F*\201@", &LETTER, &COLUMN);
    end_log_line(LOG);
  } else {
    add_mark(LOG, "-F*", &LETTER, &COLUMN);
    add_text(LOG, FaceGetName(SPEAKER));
    end_log_line(LOG);
  }
}
PORT_C_END
#pragma force_active off
