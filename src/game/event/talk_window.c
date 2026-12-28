#include "m2c/m2c_prelude.h"
#include "game/system/ease_types.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/port_wide.h"
#include "game/event/rect_record.h"
#include "game/event/talk_window_scripts.h"
#ifdef __MWERKS__
extern char lbl_8027E138[];
#define SOUND_BUTTON (lbl_8027E138 + 0x3D) // "SFX_SYS_MSG_OK1"
#else
#include "game/event/talk_window_strings.h"
#define SOUND_BUTTON (lbl_8027E169 + 12)
#endif
#include "game/event/face_work.h"
#include "game/event/talk_scroll_work.h"
#include "game/event/talk_key_wait_work.h"
#include "game/event/talk_window_fade_work.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/event/talk_state.h"
#include "game/proto/event_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/face.h"
#include "game/proto/rect.h"
#include "game/proto/talk_log.h"
#include "game/proto/talk_window.h"
#include "game/proto/sound_manager.h"
#pragma force_active off

#ifdef PORT_GAME_SDK
M2C_UNK GXSetScissor(s16 LEFT, s16 TOP, s16 WIDTH, s16 HEIGHT);
#endif

static inline void clear_cell(TalkCell *CELL) {
  CELL->TEXT[0] = 0;
  CELL->CURSOR = CELL->TEXT;
}

// an empty window
static inline void clear_window(TalkWindowProc *WINDOW) {
  s32 i;
  for (i = 0; i < WINDOW->W.LINE_COUNT; i++) {
    if (WINDOW->W.CELLS[i] != NULL) {
      clear_cell(WINDOW->W.CELLS[i]);
    }
  }
  WINDOW->W.FIRST = 0;
  WINDOW->W.LAST = 0;
  WINDOW->W.OFFSET_Y = 0;
}

// the line at the top is gone, its place is free for a new one at the bottom
static inline void drop_first_line(TalkWindowProc *WINDOW) {
  clear_cell(WINDOW->W.CELLS[WINDOW->W.FIRST % WINDOW->W.LINE_COUNT]);
  WINDOW->W.FIRST++;
  WINDOW->W.OFFSET_Y = 0;
}

#pragma force_active on

// one tick of a window that opens or closes
PORT_C_ENTRY void TalkWindowFadeUpdate(TalkFadeProc *FADE) {
  TalkCheckSkip(TALK_STATE);
  FADE->W.TIME++;
  if (FADE->W.TIME > FADE->W.DURATION || (lbl_803753B0 & EVENT_SILENT)) {
    ProcWake(PROC_OF(FADE));
    if (FADE->W.TO == 0) {
      clear_window(FADE->W.WINDOW);
    }
  } else {
    FADE->W.WINDOW->W.ALPHA = Ease(0, FADE->W.FROM, FADE->W.TO, FADE->W.TIME, FADE->W.DURATION);
  }
}

// $K in a text: the talk waits for a button, with the picture of the window
void TalkKeyWaitOpen(TalkWindowProc *WINDOW, void *TALK, u8 EMPTIES) {
  TalkKeyWaitProc *WAIT;
  s16 X;
  s16 Y;
  T_80109490 *RECT;

  if (lbl_803753B0 & EVENT_SILENT) {
    return;
  }
  WAIT = PROC_VIEW_OF(TalkKeyWaitProc, ProcStartBlocking(TALK_KEY_WAIT_SCRIPT, (Proc802B0BB8 *)TALK));
  Y = WINDOW->W.RECT_Y;
  X = WINDOW->W.RECT_X;
  WAIT->W.RECT_NAME = PORT_GADDR(const char *, WINDOW->W.RECT_KEY);
  WAIT->W.X = X;
  WAIT->W.Y = Y;
  if (WAIT->W.RECT_NAME != NULL) {
    WAIT->W.RECT = (struct T_80109490 *)RectOpen((sptr)WAIT->W.RECT_NAME, 0);
    RECT = WAIT->W.RECT;
    RECT->W.X = X;
    RECT->W.Y = Y;
    RectFadeIn((u8 *)WAIT->W.RECT, 8);
  }
}

// one tick of the wait. z opens the log
void TalkKeyWaitUpdate(TalkKeyWaitProc *WAIT) {
  u32 HELD;
  TalkCheckSkip(TALK_STATE);
  if (TalkPageAsked() || (TALK_STATE[0] & TALK_SKIP_ASKED)) {
    SFXPlay(SOUND_BUTTON, 100);
    if (WAIT->W.RECT_NAME != NULL) {
      RectFadeOutDelete((u8 *)WAIT->W.RECT, 8);
    }
    ProcWake(PROC_OF(WAIT));
    TALK_STATE[0] &= ~TALK_PAGE_ASKED;
    return;
  }
  HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_Z) {
    TalkLogOpen(WAIT);
  }
}

// empties the window: all its lines scroll out
void TalkWindowEmpty(TalkWindowProc *WINDOW, void *TALK) {
  s32 LINES;
  TalkAdvanceProc *SCROLL;

  TALK_STATE[0] &= ~TALK_PAGE_ASKED;
  if (lbl_803753B0 & EVENT_SILENT) {
    clear_window(WINDOW);
    return;
  }
  LINES = WINDOW->W.LAST + 1 - WINDOW->W.FIRST;
  if (LINES != 0) {
    if (LINES > 4) {
      LINES = 4;
    }
    SCROLL = PROC_VIEW_OF(TalkAdvanceProc, ProcStartBlocking(TALK_SCROLL_SCRIPT, (Proc802B0BB8 *)TALK));
    SCROLL->W.DURATION = LINES * WINDOW->W.STEP;
    SCROLL->W.DISTANCE = WINDOW->W.LINE_HEIGHT * LINES;
    SCROLL->W.WINDOW = WINDOW;
    PROC_OF(SCROLL)->TIMER = SCROLL->W.DURATION;
    SCROLL->W.RESET_ALL = 1;
  }
}

// scrolls the window by a line
void TalkWindowScroll(TalkWindowProc *WINDOW, void *TALK) {
  TalkAdvanceProc *SCROLL;
  if (lbl_803753B0 & EVENT_SILENT) {
    drop_first_line(WINDOW);
    return;
  }
  SCROLL = PROC_VIEW_OF(TalkAdvanceProc, ProcStartBlocking(TALK_SCROLL_SCRIPT, (Proc802B0BB8 *)TALK));
  SCROLL->W.DURATION = WINDOW->W.STEP;
  SCROLL->W.DISTANCE = WINDOW->W.LINE_HEIGHT;
  SCROLL->W.WINDOW = WINDOW;
  PROC_OF(SCROLL)->TIMER = SCROLL->W.DURATION;
  SCROLL->W.RESET_ALL = 0;
}

static inline void end_scroll(TalkAdvanceProc *SCROLL) {
  if (SCROLL->W.RESET_ALL != 0) {
    clear_window(SCROLL->W.WINDOW);
  } else {
    drop_first_line(SCROLL->W.WINDOW);
  }
}

// the end of a scroll
PORT_C_ENTRY void TalkScrollEnd(TalkAdvanceProc *SCROLL) {
  end_scroll(SCROLL);
}

// one tick of a scroll
PORT_C_ENTRY void TalkScrollUpdate(TalkAdvanceProc *SCROLL) {
  TalkCheckSkip(TALK_STATE);
  if ((lbl_803753B0 & EVENT_SILENT) || (TALK_STATE[0] & TALK_FAST)) {
    end_scroll(SCROLL);
    ProcEnd(PROC_OF(SCROLL));
    return;
  }
  SCROLL->W.WINDOW->W.OFFSET_Y = Ease(0, SCROLL->W.DISTANCE, 0.0f, PROC_OF(SCROLL)->TIMER, SCROLL->W.DURATION);
}

// opens a window of a talk, TalkWindowInit sets it up
void *TalkWindowOpen(void *TALK) {
  return ProcStart(TALK_WINDOW_SCRIPT, (Proc802B0BB8 *)TALK);
}

// whether the next line needs a scroll
u8 TalkWindowIsFull(TalkWindowProc *WINDOW) {
  return WINDOW->W.LAST - WINDOW->W.FIRST >= WINDOW->W.LINE_COUNT;
}

// a new line. the two counters go back together before they get too large for a byte
void TalkWindowNewLine(TalkWindowProc *WINDOW) {
  u8 LAST;

  WINDOW->W.LAST = WINDOW->W.LAST + 1;
  LAST = WINDOW->W.LAST;
  if ((s8)LAST > 0x60) {
    WINDOW->W.LAST = LAST - 0x40;
    WINDOW->W.FIRST = WINDOW->W.FIRST - 0x40;
  }
}

// writes a letter
void TalkWindowAddLetter(TalkWindowProc *WINDOW, char LETTER) {
  TalkCell *CELL = WINDOW->W.CELLS[WINDOW->W.LAST % WINDOW->W.LINE_COUNT];
  *CELL->CURSOR++ = LETTER;
  *CELL->CURSOR = 0;
}

// cuts the lines off at the window while they scroll
void TalkWindowClip(void *STATE, void *ARGUMENT) {
  s16 *SCISSOR = (s16 *)ARGUMENT;
  PORT_SCISSOR_2D(SCISSOR[0], SCISSOR[1], SCISSOR[2], SCISSOR[3]);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_801235C4(void *ARGUMENT) {
  TalkWindowClip(NULL, ARGUMENT);
}
#endif

static inline void set_rect(s16 *RECT, s16 X, s16 Y, s16 RIGHT, s16 BOTTOM) {
  RECT[0] = X;
  RECT[1] = Y;
  RECT[2] = RIGHT;
  RECT[3] = BOTTOM;
}

// draws the lines of a window. it is as bright as the face at its place, and so is its frame
void TalkWindowDraw(TalkWindowProc *WINDOW) {
  s32 i;
  u8 *FACE;

  if (WINDOW->W.SLOT >= 0) {
    FACE = FaceGetByPlace(WINDOW->W.SLOT);
    if (FACE != NULL) {
      WINDOW->W.BRIGHTNESS = ((const FaceProc *)FACE)->W.BRIGHTNESS;
    }
  }
  if (WINDOW->W.RECT != NULL) {
    WINDOW->W.RECT->W.ALPHA = WINDOW->W.ALPHA;
    WINDOW->W.RECT->W.BLEND = (u32)WINDOW->W.BRIGHTNESS >> 1;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 61.0f, 1.0f);
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateAlpha(WINDOW->W.ALPHA);
  if (WINDOW->W.OFFSET_Y != 0) {
#ifdef __MWERKS__
    Gfx2DStateSetCall(TalkWindowClip, &WINDOW->W.SCISSOR[0]);
#else
    port_gfx2d_state_action(port_gfx2d_801235C4, &WINDOW->W.SCISSOR[0]);
#endif
    set_rect(&WINDOW->W.SCISSOR[0], WINDOW->W.X, WINDOW->W.Y, WINDOW->W.X + WINDOW->W.WIDTH, WINDOW->W.Y + WINDOW->W.HEIGHT);
  }
  Gfx2DStateEnd();
  for (i = 0; i < WINDOW->W.LINE_COUNT; i++) {
    Gfx2DBeginDraw(7);
    Gfx2DSetTextPosition(WINDOW->W.X, WINDOW->W.Y + i * WINDOW->W.LINE_HEIGHT - WINDOW->W.OFFSET_Y);
    Gfx2DSetShadow(WINDOW->W.SIZE, 2.0f);
    Gfx2DSetOutline(WINDOW->W.FONT, 1.0f);
    Gfx2DSetColor(WINDOW->W.BRIGHTNESS, WINDOW->W.BRIGHTNESS, WINDOW->W.BRIGHTNESS, 0xFF);
    Gfx2DSetText(WINDOW->W.CELLS[(WINDOW->W.FIRST + i) % WINDOW->W.LINE_COUNT]->TEXT);
    Gfx2DEndDraw();
  }
  Gfx2DStateReset();
}
