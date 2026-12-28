#include "m2c/m2c_prelude.h"
#include "game/system/cache_flags.h"
#include "game/menu/report_work.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/sound/sound_slots.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/file_cache.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#include "game/proto/report_box.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active on

#ifdef PORT_GAME_SDK
char *strcpy(char *TO, const char *FROM);
void *memcpy(void *TO, const void *FROM, u32 SIZE);
#endif

// the box that tells what a unit got, with one or two lines of text and a sound

// STYLE
#define REPORT_BOX 0
// the text on a ribbon, always one line
#define REPORT_RIBBON 1

typedef struct ReportData {
  s32 STATE;
  s32 TIMER;
  ResFixHdr *TEXTURE;
  // of the longer line
  s32 WIDTH;
  char NAME[0x80];
  char *SOUND;
  char LINE1[0x80];
  char LINE2[0x80];
  s32 LINES;
  s8 STYLE;
} ReportData;

// the pictures of window/report.tpl. the edges are stretched
typedef enum ReportPicture {
  PICTURE_TOP_LEFT,
  PICTURE_TOP_RIGHT,
  PICTURE_BOTTOM_LEFT,
  PICTURE_BOTTOM_RIGHT,
  PICTURE_EDGE_ACROSS,
  PICTURE_EDGE_DOWN,
  PICTURE_RIBBON
} ReportPicture;

void ReportEnd(ReportProc *PROC);
void ReportWait(u8 *OBJECT);
void ReportDraw(ReportData *REPORT, s32 LINES, f32 WIDTH);
void ReportWaitForPictures(ReportProc *PROC);
void ReportBegin(void *OBJECT);

PORT_SECTION(".data") ProcWord ReportScript[12] = {
  0x00002003, (ProcWord)"E_Report",
  0x0000201A, (ProcWord)&ReportBegin,
  0x0000201A, (ProcWord)&ReportWaitForPictures,
  0x0000201A, (ProcWord)&ReportWait,
  0x0000200F, (ProcWord)&ReportEnd,
  0x00000000, 0x00000000};

// opens the box, PARENT waits until it is gone
void ReportOpen(const char *TEXT, const char *SOUND, Proc802B0BB8 *PARENT, u8 STYLE) {
  ReportProc *PROC = PROC_VIEW_OF(ReportProc, ProcStartBlocking(ReportScript, PARENT));
  ReportData *REPORT;

  PROC->W.DATA = ArenaAlloc(sizeof(*REPORT), "", 0);
  REPORT = PROC->W.DATA;
  strcpy(REPORT->NAME, TEXT);
  REPORT->SOUND = (char *)SOUND;
  REPORT->STYLE = STYLE;
}

void ReportEnd(ReportProc *PROC) {
  u8 *REPORT = (u8 *)PROC->W.DATA;
  CacheReleasePath("window/report.tpl");
  ArenaFree(REPORT);
}

// shows the box for two seconds, or until a or b after the first third of a second
void ReportWait(u8 *OBJECT) {
  ReportData *REPORT = ((ReportProc *)OBJECT)->W.DATA;
  u32 PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  REPORT->TIMER++;
  if (REPORT->TIMER >= 120 || (REPORT->TIMER >= 20 && ((PRESSED & PAD_KEY_A) || (PRESSED & PAD_KEY_B)))) {
    if (REPORT->SOUND) {
      s32 SLOT = SFXFind(REPORT->SOUND);
      if (SLOT != -1) {
        SoundStop(&SFX_SLOTS[(u8)SLOT], 500);
      }
    }
    ProcWake((Proc802B0BB8 *)OBJECT);
  }
  ReportDraw(REPORT, REPORT->LINES, REPORT->WIDTH + 52);
}

#pragma push
#pragma opt_common_subs off
#pragma opt_lifetimes off
static inline void set_sum(f32 *SUM, f32 RIGHT, f32 LEFT) { *SUM = LEFT + RIGHT; }

// the corners of the box in their picture, the lower ones are taller
static inline f32 corner_w(void) { return 26.0f; }
static inline f32 upper_h(void) { return 16.0f; }
static inline f32 lower_h(void) { return 18.0f; }
// how thick the edges are
static inline f32 edge_size(void) { return 8.0f; }

static inline void move_depth(f32 DEPTH) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(DEPTH);
  Gfx2DStateEnd();
}

static inline void set_picture(ReportData *REPORT, s32 PICTURE) {
  Gfx2DStateBegin();
  Gfx2DStatePicture(REPORT->TEXTURE, PICTURE, 0x11);
  Gfx2DStateEnd();
}

static inline void set_no_picture(u16 MODE) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, MODE);
  Gfx2DStateEnd();
}

static inline void end_piece(void) {
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

#pragma opt_propagation off
void ReportDraw(ReportData *REPORT, s32 LINES, f32 WIDTH) {
  f32 RIGHT_X;
  f32 END;
  f32 END_Y;
  f32 LEFT_W;
  f32 UPPER_H;
  f32 BOTTOM;
  f32 RIGHT_END;
  f32 EDGE_W;
  f32 EDGE_H;
  f32 INNER_X;
  f32 RIGHT;
  f32 X;
  f32 Y;
  s32 TEXT_X;
  f32 TEXT_Y;
  // of the box first, then the width of the text
  u16 SIZE;

  if (REPORT->STYLE == REPORT_BOX) {
    X = 304.0f - 0.5f * WIDTH;
    if (LINES == 2) {
      Y = 186.0f;
      SIZE = 80;
    } else {
      Y = 198.0f;
      SIZE = 50;
    }
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, 8.0f, 1.0f);
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateEnd();

    // the dark ground
    set_no_picture(0x12);
    Gfx2DBeginDraw(1);
    INNER_X = 1.0f + X;
    Gfx2DSetRect(INNER_X, 1.0f + Y, WIDTH - 2.0f, SIZE - 2);
    Gfx2DSetOtherCorners();
    Gfx2DSetColor(0, 0, 0x2C, 0xB3);
    Gfx2DEndDraw();
    move_depth(-1.0f);

    // the corners
    set_picture(REPORT, PICTURE_TOP_LEFT);
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
    Gfx2DSetCorner2(X + corner_w(), Y + upper_h(), corner_w(), upper_h());
    end_piece();
    set_picture(REPORT, PICTURE_TOP_RIGHT);
    Gfx2DBeginDraw(1);
    RIGHT = X + WIDTH;
    RIGHT_X = RIGHT - corner_w();
    Gfx2DSetCorner1(RIGHT_X, Y, 0.0f, 0.0f);
    RIGHT_END = RIGHT_X + corner_w();
    Gfx2DSetCorner2(RIGHT_END, Y + upper_h(), corner_w(), upper_h());
    end_piece();
    set_picture(REPORT, PICTURE_BOTTOM_LEFT);
    Gfx2DBeginDraw(1);
    BOTTOM = Y + SIZE;
    END = BOTTOM - lower_h();
    Gfx2DSetCorner1(X, END, 0.0f, 0.0f);
    END_Y = END + lower_h();
    Gfx2DSetCorner2(X + corner_w(), END_Y, corner_w(), lower_h());
    end_piece();
    set_picture(REPORT, PICTURE_BOTTOM_RIGHT);
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(RIGHT_X, END, 0.0f, 0.0f);
    Gfx2DSetCorner2(RIGHT_END, END_Y, corner_w(), lower_h());
    end_piece();

    // the upper and the lower edge
    set_picture(REPORT, PICTURE_EDGE_ACROSS);
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(X + corner_w(), Y, 0.0f, 0.0f);
    EDGE_W = WIDTH - corner_w() - corner_w();
    LEFT_W = corner_w();
    set_sum(&END, EDGE_W, X + LEFT_W);
    Gfx2DSetCorner2(END, Y + edge_size(), EDGE_W, edge_size());
    end_piece();
    set_picture(REPORT, PICTURE_EDGE_ACROSS);
    Gfx2DBeginDraw(1);
    END_Y = BOTTOM - 4.0f;
    LEFT_W = corner_w();
    Gfx2DSetCorner1(X + LEFT_W, END_Y, 0.0f, 0.0f);
    Gfx2DSetCorner2(END, END_Y + edge_size(), EDGE_W, edge_size());
    end_piece();

    // the left and the right edge
    set_picture(REPORT, PICTURE_EDGE_DOWN);
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(INNER_X, Y + upper_h(), 0.0f, 0.0f);
    EDGE_H = SIZE - upper_h() - lower_h();
    UPPER_H = upper_h();
    set_sum(&END_Y, EDGE_H, Y + UPPER_H);
    Gfx2DSetCorner2(INNER_X + edge_size(), END_Y, edge_size(), EDGE_H);
    end_piece();
    set_picture(REPORT, PICTURE_EDGE_DOWN);
    Gfx2DBeginDraw(1);
    END = RIGHT - 5.0f;
    Gfx2DSetCorner1(END, Y + upper_h(), 0.0f, 0.0f);
    Gfx2DSetCorner2(END + edge_size(), END_Y, edge_size(), EDGE_H);
    end_piece();

    // the text, the second line starts below the first
    move_depth(-1.0f);
    set_no_picture(0x13);
    if (LINES == 1) {
      SIZE = TextWidth(REPORT->LINE1, -1, 1.0f);
      TextQueueStyled(304 - SIZE / 2, 12.0f + Y, 1, 1, 0, "%s", 1.0f, 0.0f, REPORT->LINE1);
    } else {
      SIZE = TextWidth(REPORT->LINE1, -1, 1.0f);
      TEXT_X = 304 - SIZE / 2;
      TextQueueStyled(TEXT_X, 14.0f + Y, 1, 1, 0, "%s", 1.0f, 0.0f, REPORT->LINE1);
      TextWidth(REPORT->LINE2, -1, 1.0f);
      TextQueueStyled(TEXT_X, 40.0f + Y, 1, 1, 0, "%s", 1.0f, 0.0f, REPORT->LINE2);
    }
    move_depth(2.0f);
    return;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 8.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  set_picture(REPORT, PICTURE_RIBBON);
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(168.0f, 198.0f, 0.0f, 0.0f);
  Gfx2DSetCorner2(448.0f, 262.0f, 280.0f, 64.0f);
  Gfx2DSetDrawAlpha(0xFF);
  Gfx2DEndDraw();
  move_depth(-1.0f);
  set_no_picture(0x13);
  SIZE = TextWidth(REPORT->LINE1, -1, 1.0f);
  TEXT_Y = 216.0f;
  TextQueueStyled(304 - SIZE / 2, TEXT_Y, 2, 0, 0, "%s", 1.0f, 0.0f, REPORT->LINE1);
  move_depth(1.0f);
}
#pragma pop

#pragma push
#pragma opt_common_subs off
// waits for the pictures
void ReportWaitForPictures(ReportProc *PROC) {
  ReportData *REPORT = PROC->W.DATA;
  if (CacheGetFlags("window/report.tpl") & CACHE_READY) {
    TexturesLoadSlot(&REPORT->TEXTURE, "window/report.tpl");
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
// plays the sound and cuts the text into its lines
void ReportBegin(void *OBJECT) {
  ReportData *REPORT;
  char *TEXT;
  s32 i;
  s32 WIDTH1;
  s32 WIDTH2;

  if (OBJECT != NULL) {
    REPORT = ((ReportProc *)OBJECT)->W.DATA;
    REPORT->STATE = 0;
    REPORT->TIMER = 0;
    CachePreload("window/report.tpl");
    if (REPORT->SOUND != NULL) {
      SFXPlay(REPORT->SOUND, 100);
    }
    REPORT->LINES = 1;
    strcpy(REPORT->LINE1, REPORT->NAME);
    for (TEXT = REPORT->NAME, i = 0; *TEXT != 0; TEXT++, i++) {
      if (*TEXT == '\n') {
        memcpy(REPORT->LINE1, REPORT->NAME, i);
        REPORT->LINE1[i] = 0;
        strcpy(REPORT->LINE2, TEXT + 1);
        REPORT->LINES = 2;
      }
    }
    WIDTH1 = TextWidth(REPORT->LINE1, -1, 1.0f);
    if (REPORT->LINES == 2) {
      WIDTH2 = TextWidth(REPORT->LINE2, -1, 1.0f);
    } else {
      WIDTH2 = 0;
    }
    if (WIDTH1 > WIDTH2) {
      REPORT->WIDTH = WIDTH1;
    } else {
      REPORT->WIDTH = WIDTH2;
    }
    ProcWake(OBJECT);
  }
}
#pragma pop
