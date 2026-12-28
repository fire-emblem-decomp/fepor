#include "m2c/m2c_prelude.h"
#include "game/event/place_name_scripts.h"
#include "game/gfx/texture_palette.h"
#include "game/event/place_name_work.h"
#include "game/system/proc_record.h"
#include "game/system/game_flags.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/menu/xinfo_texture.h"
#include "game/event/place_name_to_hide.h"
#include "game/gfx/display_flags.h"
#include "game/gxcolor.h"
#include "game/port_fast_waits.h"
#include "game/text/text_colors.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/place_name.h"
#ifdef __MWERKS__
s32 TextWidth(char *TEXT, s32 FONT, f32 SCALE);
void TextQueueStyled(s32 X, s32 Y, u8 COLOR, s32 SHADOW, s32 OUTLINE, char *FORMAT, f32 SCALE, f32 SLANT, ...);
#else
#include "game/proto/text_draw.h"
#endif
#pragma force_active off

// the names of places and other texts an event shows over the scene (E_Timei). times come in milliseconds

// the picture set
#define TUTORIAL_PLATE 0x1F
#define PLATE_LEFT 0x3D
#define PLATE_MIDDLE 0x3E
#define PLATE_RIGHT 0x3F
#define MAP_PLATE_LEFT 0x40
#define MAP_PLATE_MIDDLE 0x41
#define MAP_PLATE_RIGHT 0x42

#define ALL_MESSAGES -1

PORT_C_BEGIN
extern const GXColor lbl_80379720;
extern const GXColor lbl_80379724;
void PlaceNameStartFadeOut(Proc802B0BB8 *P, sptr STATE);
f32 Ease(s32 TYPE, f32 FROM, f32 TO, f32 TIME, f32 LENGTH);
extern GXColor lbl_8037AA08;
extern GXColor lbl_8037AA0C;
PORT_C_END

static inline u8 is_50_hz(void) {
  return (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) && !(lbl_80376554 & DISPLAY_PAL_60);
}

static inline f32 ms_per_tick(void) {
  u8 IS_50 = 0;
  if ((lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) && !(lbl_80376554 & DISPLAY_PAL_60)) {
    IS_50 = 1;
  }
  if (IS_50) {
    return 20.0f;
  }
  return 16.666666f;
}

#pragma use_lmw_stmw on
#pragma push
#pragma opt_propagation off
// takes all messages off
void PlaceNameHideAll(s32 FADE_OUT) {
  f32 TICK;
  PLACE_NAME_TO_HIDE.ID = ALL_MESSAGES;
  TICK = ms_per_tick();
  PLACE_NAME_TO_HIDE.FADE_OUT = FADE_OUT / TICK;
  ProcForEachOfScript2(PlaceNameScript, PlaceNameStartFadeOut, (sptr)&PLACE_NAME_TO_HIDE);
}

// takes the one with a number off
void PlaceNameHide(s8 NUMBER, s32 FADE_OUT) {
  f32 TICK;
  PLACE_NAME_TO_HIDE.ID = NUMBER;
  TICK = ms_per_tick();
  PLACE_NAME_TO_HIDE.FADE_OUT = FADE_OUT / TICK;
  ProcForEachOfScript2(PlaceNameScript, PlaceNameStartFadeOut, (sptr)&PLACE_NAME_TO_HIDE);
}

void PlaceNameStartFadeOut(Proc802B0BB8 *P, sptr STATE) {
  TimedMessageProc *PROC = PROC_VIEW_OF(TimedMessageProc, P);
  const S80376530 *WANTED = (const S80376530 *)STATE;
  if (PROC->W.ID == WANTED->ID || WANTED->ID == ALL_MESSAGES) {
    PROC->W.STATE = MESSAGE_FADES_OUT;
    PROC->W.FADE_OUT = WANTED->FADE_OUT;
  }
}

// shows a message on the world map until it is taken off
void PlaceNameShowHoldOnMap(s32 NUMBER, s32 X, s32 Y, s32 WIDTH, sptr KEY, s32 FADE_IN, Proc802B0BB8 *PARENT) {
  TimedMessageProc *PROC;
  f32 TICK;
  PROC = (TimedMessageProc *)ProcStart(PlaceNameScript, PARENT);
  PROC->W.X = X;
  PROC->W.Y = Y;
  PROC->W.WIDTH = WIDTH;
  PROC->W.MESSAGE_KEY = (const char *)KEY;
  PROC->W.ID = NUMBER;
  TICK = ms_per_tick();
  PROC->W.FADE_IN = FADE_IN / TICK;
  PROC->W.HOLD = -1;
  PROC->W.FADE_OUT = 0;
  PROC->W.ON_WORLD_MAP = 1;
  PROC->W.STYLE = MESSAGE_FROM_LEFT;
}

static inline s16 ticks_of(s32 MILLISECONDS) {
  f32 TICK = is_50_hz() ? 20.0f : 16.666666f;
  return PORT_HOLD_TICKS((f32)MILLISECONDS / TICK);
}

// shows one on the world map for a time
void PlaceNameShowOnMap(s16 X, s16 Y, s16 WIDTH, sptr KEY, s32 FADE_IN, s32 HOLD, s32 FADE_OUT, Proc802B0BB8 *PARENT) {
  TimedMessageProc *PROC = (TimedMessageProc *)ProcStart(PlaceNameScript, PARENT);
  PROC->W.X = X;
  PROC->W.Y = Y;
  PROC->W.WIDTH = WIDTH;
  PROC->W.MESSAGE_KEY = (const char *)KEY;
  PROC->W.ID = -1;
  PROC->W.FADE_IN = ticks_of(FADE_IN);
  PROC->W.HOLD = ticks_of(HOLD);
  PROC->W.FADE_OUT = ticks_of(FADE_OUT);
  PROC->W.ON_WORLD_MAP = 1;
  PROC->W.STYLE = MESSAGE_FROM_LEFT;
}

// shows one over a scene until it is taken off
void PlaceNameShowHold(s8 NUMBER, s16 X, s16 Y, sptr KEY, s32 FADE_IN, Proc802B0BB8 *PARENT) {
  TimedMessageProc *PROC;
  f32 TICK;

  PROC = (TimedMessageProc *)ProcStart(PlaceNameScript, PARENT);
  PROC->W.X = X;
  PROC->W.Y = Y;
  PROC->W.MESSAGE_KEY = (const char *)KEY;
  PROC->W.ID = NUMBER;
  TICK = ms_per_tick();
  PROC->W.FADE_IN = FADE_IN / TICK;
  PROC->W.HOLD = -1;
  PROC->W.FADE_OUT = 0;
  PROC->W.ON_WORLD_MAP = 0;
  PROC->W.STYLE = MESSAGE_FROM_LEFT;
}

// shows one over a scene for a time
void PlaceNameShow(s16 X, s16 Y, s32 STYLE, sptr KEY, s32 FADE_IN, s32 HOLD, s32 FADE_OUT, Proc802B0BB8 *PARENT) {
  TimedMessageProc *PROC = (TimedMessageProc *)ProcStart(PlaceNameScript, PARENT);
  PROC->W.X = X;
  PROC->W.Y = Y;
  PROC->W.MESSAGE_KEY = (const char *)KEY;
  PROC->W.ID = -1;
  PROC->W.FADE_IN = ticks_of(FADE_IN);
  PROC->W.HOLD = ticks_of(HOLD);
  PROC->W.FADE_OUT = ticks_of(FADE_OUT);
  PROC->W.ON_WORLD_MAP = 0;
  PROC->W.STYLE = STYLE;
}

// shows one on the dark plate of the tutorial. it doesn't belong to the event
void PlaceNameShowTutorial(s16 X, s16 Y, sptr KEY, s32 FADE, s32 HOLD, Proc802B0BB8 *PARENT) {
  TimedMessageProc *PROC = (TimedMessageProc *)ProcStart(PlaceNameTutorialScript, (Proc802B0BB8 *)3);
  PROC->W.X = X;
  PROC->W.Y = Y;
  PROC->W.MESSAGE_KEY = (const char *)KEY;
  PROC->W.FADE_IN = ticks_of(FADE);
  PROC->W.HOLD = ticks_of(HOLD);
  PROC->W.FADE_OUT = ticks_of(FADE);
  PROC->W.STYLE = MESSAGE_FROM_LEFT;
}
#pragma pop

static inline void set_alpha(u8 ALPHA) {
  Gfx2DStateBegin();
  Gfx2DStateAlpha(ALPHA);
  Gfx2DStateEnd();
}

static inline void move_to_front(void) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-0.1f);
  Gfx2DStateEnd();
}

static inline void set_text_state(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
}

// draws the message of the tutorial: black, half transparent and with an end that fades out
void PlaceNameDrawTutorial(TimedMessageProc *PROC) {
  ResFixHdr *TEXTURE;
  ResFixA *IMAGE;
  u16 WIDTH;
  u16 HEIGHT;
  s32 TEXT_X;
  s32 TEXT_Y;

  TEXTURE = lbl_803757BC;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 9.0f, 1.0f);
  Gfx2DStateAlpha(PROC->W.ALPHA);
  Gfx2DStateEnd();
  IMAGE = PORT_PTR(ResFixA, TexturesGet(TEXTURE, TUTORIAL_PLATE)->a);
  WIDTH = IMAGE->width;
  HEIGHT = IMAGE->height - 4;
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(PROC->W.X, PROC->W.Y, WIDTH, HEIGHT);
  Gfx2DSetColor(0, 0, 0, 0xA0);
  Gfx2DEndDraw();
  Gfx2DBeginDraw(3);
  Gfx2DSetRect(PROC->W.X + WIDTH, PROC->W.Y, 32.0f, HEIGHT);
  Gfx2DSetOtherCorners();
  Gfx2DSetCornerColors(lbl_80379720, lbl_8037AA08, lbl_80379724, lbl_8037AA0C);
  Gfx2DEndDraw();
  move_to_front();
  {
    f32 TEXT_WIDTH = TextWidth(MessageGet(PROC->W.MESSAGE_KEY), -1, 1.0f);
    TEXT_X = (f32)(PROC->W.X + 78) - 0.5f * TEXT_WIDTH;
  }
  TEXT_Y = PROC->W.Y;
  set_text_state();
  TextQueueStyled(TEXT_X, TEXT_Y, 0xD, 0, 0, MessageGet(PROC->W.MESSAGE_KEY), 1.0f, 0.0f);
  set_alpha(0xFF);
}

// fades a message in, holds it and fades it out. an event that is skipped takes it off at once or lets it fade
void PlaceNameUpdate(TimedMessageProc *PROC) {
  s16 HOLD;

  HOLD = PROC->W.HOLD;
  if (HOLD != -1) {
    if (lbl_803753B0 & 1) {
      ProcWake(PROC_OF(PROC));
      return;
    }
    if (lbl_803753B0 & 2) {
      PROC->W.STATE = MESSAGE_FADES_OUT;
      PROC->W.ELAPSED = 0;
      return;
    }
  }
  switch (PROC->W.STATE) {
  case MESSAGE_FADES_IN:
    PROC->W.ELAPSED++;
    PROC->W.ALPHA = Ease(0, 0.0f, 255.0f, PROC->W.ELAPSED, PROC->W.FADE_IN);
    if (PROC->W.ELAPSED >= PROC->W.FADE_IN) {
      PROC->W.STATE = MESSAGE_HOLDS;
      PROC->W.ELAPSED = 0;
    }
    break;
  case MESSAGE_HOLDS:
    if (HOLD != -1) {
      PROC->W.ELAPSED++;
      if (PROC->W.ELAPSED >= PROC->W.HOLD) {
        PROC->W.STATE = MESSAGE_FADES_OUT;
        PROC->W.ELAPSED = 0;
      }
    }
    break;
  case MESSAGE_FADES_OUT:
    PROC->W.ELAPSED++;
    PROC->W.ALPHA = Ease(0, 255.0f, 0.0f, PROC->W.ELAPSED, PROC->W.FADE_OUT);
    if (PROC->W.ELAPSED >= PROC->W.FADE_OUT) {
      ProcWake(PROC_OF(PROC));
    }
    break;
  }
}

void PlaceNameBegin(TimedMessageProc *PROC) {
  if (PROC != NULL) {
    PROC->W.STATE = MESSAGE_FADES_IN;
    PROC->W.ELAPSED = 0;
    if (PROC->W.STYLE == MESSAGE_FROM_RIGHT) {
      PROC->W.X -= TextWidth(MessageGet(PROC->W.MESSAGE_KEY), -1, 1.0f);
    }
    ProcWake(PROC_OF(PROC));
  }
}

static inline void set_picture(ResFixHdr *TEXTURE, s32 PICTURE) {
  Gfx2DStateBegin();
  Gfx2DStatePicture(TEXTURE, PICTURE, 0x11);
  Gfx2DStateEnd();
}

static inline void end_piece(void) {
  Gfx2DSetOtherCorners();
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
  Gfx2DEndDraw();
}

// the middle of both plates, 16 pixels as often as they are needed
static inline void draw_middle(TimedMessageProc *PROC, s16 X) {
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, PROC->W.Y + 2, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + 16, PROC->W.Y + 34, 16.0f, 32.0f);
  end_piece();
}

static inline void draw_message_text(TimedMessageProc *PROC, s32 X, s16 Y) {
  set_text_state();
  TextQueueStyled(X, Y, TEXT_BLACK, 0, 0, MessageGet(PROC->W.MESSAGE_KEY), 1.0f, 0.0f);
}

// draws a message on its plate, which is as wide as the text needs
void PlaceNameDraw(TimedMessageProc *PROC) {
  ResFixHdr *TEXTURE;
  f32 TEXT_WIDTH;

  TEXTURE = lbl_803757BC;
  TEXT_WIDTH = TextWidth(MessageGet(PROC->W.MESSAGE_KEY), -1, 1.0f);
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 930.0f, 1.0f);
  Gfx2DStateAlpha(PROC->W.ALPHA);
  Gfx2DStateEnd();
  if (PROC->W.ON_WORLD_MAP == 0) {
    s32 PIECES;
    s32 i;
    u32 WIDTH;
    s16 X;
    s32 TEXT_X;
    s16 TEXT_Y;

    X = PROC->W.X;
    set_picture(TEXTURE, PLATE_LEFT);
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(X, PROC->W.Y, 0.0f, 0.0f);
    Gfx2DSetCorner2(X + 26, PROC->W.Y + 40, 26.0f, 40.0f);
    end_piece();
    X += 26;
    set_picture(TEXTURE, PLATE_MIDDLE);
    WIDTH = (u16)(((u16)TEXT_WIDTH - 1) / 16 * 16 + 16);
    PIECES = WIDTH / 16;
    for (i = 0; i < PIECES; i++, X += 16) {
      draw_middle(PROC, X);
    }
    set_picture(TEXTURE, PLATE_RIGHT);
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(X, PROC->W.Y - 1, 6.0f, 0.0f);
    Gfx2DSetCorner2(X + 26, PROC->W.Y + 39, 32.0f, 40.0f);
    end_piece();
    move_to_front();
    TEXT_X = PROC->W.X + (WIDTH >> 1);
    TEXT_X = (f32)(TEXT_X + 26) - 0.5f * TEXT_WIDTH;
    TEXT_Y = PROC->W.Y + 2;
    draw_message_text(PROC, TEXT_X, TEXT_Y);
  }
  if (PROC->W.ON_WORLD_MAP == 1) {
    u32 WIDTH;
    s32 i;
    s32 PIECES;
    s16 X;
    s32 TEXT_X;
    s16 TEXT_Y;

    X = PROC->W.X;
    WIDTH = (((u16)TEXT_WIDTH - 1) / 16 * 16 + 48 + PROC->W.WIDTH) & 0xFFFF;
    set_picture(TEXTURE, MAP_PLATE_LEFT);
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(X, PROC->W.Y + 2, 0.0f, 0.0f);
    Gfx2DSetCorner2(X + 26, PROC->W.Y + 42, 26.0f, 40.0f);
    end_piece();
    X += 26;
    set_picture(TEXTURE, MAP_PLATE_MIDDLE);
    PIECES = (u16)WIDTH / 16;
    for (i = 0; i < PIECES; i++, X += 16) {
      draw_middle(PROC, X);
    }
    set_picture(TEXTURE, MAP_PLATE_RIGHT);
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(X, PROC->W.Y + 2, 0.0f, 0.0f);
    Gfx2DSetCorner2(X + 40, PROC->W.Y + 42, 40.0f, 40.0f);
    end_piece();
    move_to_front();
    TEXT_X = PROC->W.X + (WIDTH >> 1);
    TEXT_X = (f32)(TEXT_X + 40) - 0.5f * TEXT_WIDTH;
    TEXT_Y = PROC->W.Y + 1;
    draw_message_text(PROC, TEXT_X, TEXT_Y);
  }
  set_alpha(0xFF);
}
