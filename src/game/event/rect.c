#ifndef __MWERKS__
#include "rect_host.inc"
#else
#include "m2c/m2c_prelude.h"
#include "game/event/rect_fade_script.h"
#include "game/event/rect_curve_script.h"
#include "game/event/rect_script.h"
#include "game/event/rect_record.h"
#include "game/proto/proc.h"
#include "game/proto/rect.h"
#include "game/proto/ident_base.h"
#include "game/proto/file_cache.h"
#include "game/proto/text_color_get.h"
#include "game/proto/weather_2d.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/event/rect_search.h"
#include "game/gfx/display_flags.h"
#include "game/event/talk_face_places.h"
#include "game/event/rect_colors.h"
#pragma cplusplus on
#include "game/proto/rect.h"
#pragma force_active off

// the console's half of the pictures of the scenes, the host's is in rect_host.inc

// a part of a picture as the classes see it, the file has a word where they keep their table
struct RectPart {
  u8 TYPE;
  u8 SIZE;
  s8 DEPTH;
  u8 PAD3;
  virtual void init();
  virtual void draw(s32 ALPHA);
  virtual void release();
};
#define PART(TABLE, INDEX) ((RectPart *)(TABLE)->ITEMS[INDEX])

extern "C" {
void MapViewRelease(void);
void MapViewHold(void);
void *TalkGetBackground(char *NAME);
int strcmp(const char *A, const char *B);
void Gfx2DStateBegin(void);
void Gfx2DStateTransformAround(f32 X, f32 Y, f32 Z, f32 CENTER_X, f32 CENTER_Y, f32 SCALE_X, f32 SCALE_Y, f32 ANGLE);
void Gfx2DStateAlpha(u8 ALPHA);
void Gfx2DStateBrightness(u8 BLEND);
void Gfx2DStateEnd(void);
f32 Ease(u8 MODE, f32 FROM, f32 TO, f32 TIME, f32 END);
void Gfx2DStateTexture(Gfx2DWords8 *TEXTURE, u16 FLAGS);
void Gfx2DBeginDraw(u8 TYPE);
void Gfx2DSetCorners(f32 X0, f32 Y0, f32 X1, f32 Y1);
void Gfx2DSetOtherCorners(void);
void Gfx2DSetCornerColors(GXColor A, GXColor B, GXColor C, GXColor D);
void Gfx2DEndDraw(void);
char *MessageGet(void *KEY, s32 ALPHA);
void Gfx2DSetTextPosition(f32 X, f32 Y);
void Gfx2DSetDrawDepth(f32 DEPTH);
void Gfx2DSetGXColor(GXColor *COLOR);
void Gfx2DSetDrawAlpha(s32 ALPHA);
void Gfx2DSetShadow(u8 FLAG, f32 VALUE);
void Gfx2DSetOutline(u8 FLAG, f32 VALUE);
void Gfx2DSetText(char *TEXT);
s32 TextWidth(char *TEXT, s32 FONT, f32 SCALE);
void Gfx2DStatePalettePicture(void *TEXTURE, s32 PALETTE, s32 FRAME, s32 FLAGS);
void Gfx2DStatePicture(void *TEXTURE, s32 PALETTE, u16 FLAGS);
void Gfx2DSetPictureRect(f32 U0, f32 V0, f32 U1, f32 V1);
void RectMatchName(Proc802B0BB8 *PROC);
void RectInit(T_80109490 *RECT, void *NAME);
void RectColorDraw(RectColor80109490 *COLOR);
void RectFacesDraw(RectList80109490 *FACES);
void RectTextDraw(RectText80109490 *TEXT, s32 ALPHA);
void RectSpriteDrawColored(RectSprite80109490 *SPRITE, u8 ALPHA);
void RectSpriteDraw(RectSprite80109490 *SPRITE, u8 ALPHA);
extern char RectSpriteClose[];
extern char RectSpriteOpen[];
extern char RectPartOpenNop[];
extern char RectPartCloseNop[];
extern char RectPartDrawNop[];
extern void *RECT_COLOR_SLOTS[];
extern void *lbl_8029955C[];
extern void *RECT_FACES_SLOTS[];
extern void *RECT_TEXT_SLOTS[];
extern void *lbl_80299598[];
extern void *RECT_SPRITE_SLOTS[];
extern u8 RECT_SCENE_SLOTS[];

#pragma force_active on
#pragma push
#pragma opt_common_subs off
// the test of a picture: the stick moves it and the triggers scale it, start puts it back, left and right change the part it shows,
// and b leaves
void RectTestTick(RectDebug80109490 *PROC) {
  u32 HELD;
  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_KEY_B) {
    (*(void (*)(void *, void *))&ProcWake)(PROC, PLAYER_PAD);
  }
  PROC->W.TARGET->W.X -= PLAYER_PAD->status->stickX / 8.0f;
  PROC->W.TARGET->W.Y += PLAYER_PAD->status->stickY / 8.0f;
  PROC->W.TARGET->W.SX -= PLAYER_PAD->status->triggerLeft / 5000.0f;
  PROC->W.TARGET->W.SX += PLAYER_PAD->status->triggerRight / 5000.0f;
  if (PROC->W.TARGET->W.SX < 1.0f) {
    PROC->W.TARGET->W.SX = 1.0f;
  }
  PROC->W.TARGET->W.SY = PROC->W.TARGET->W.SX;
  HELD = PLAYER_PAD->held; if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_START) {
    PROC->W.TARGET->W.X = 64.0f;
    PROC->W.TARGET->W.Y = 64.0f;
    PROC->W.TARGET->W.SX = 1.0f;
    PROC->W.TARGET->W.SY = 1.0f;
  }
  if (PLAYER_PAD->trig & PAD_KEY_LEFT) {
    PROC->W.TARGET->W.TIME += PROC->W.TARGET->W.DATA->COUNT - 1;
    PROC->W.TARGET->W.TIME = (s32)PROC->W.TARGET->W.TIME % PROC->W.TARGET->W.DATA->COUNT;
  }
  if (PLAYER_PAD->trig & PAD_KEY_RIGHT) {
    PROC->W.TARGET->W.TIME += 1.0f;
    PROC->W.TARGET->W.TIME = (s32)PROC->W.TARGET->W.TIME % PROC->W.TARGET->W.DATA->COUNT;
  }
}
#pragma pop

void RectTestEnd(void) {
  MapViewRelease();
}

// the test begins, its picture stands still
void RectTestBegin(void *OBJECT) {
  RectDebug80109490 *PROC = (RectDebug80109490 *)OBJECT;
  PROC->W.TARGET = (T_80109490 *)RectOpen((sptr)PROC->W.NAME, PROC);
  PROC->W.TARGET->W.SPEED = 0.0f;
  PROC->W.TARGET->W.TIME = 0.0f;
  MapViewHold();
}

static inline void preload_sprites(RectTable80109490 *TABLE) {
  s32 i;
  for (i = 0; i < TABLE->COUNT; i++) {
    switch (TABLE->ITEMS[i]->TYPE) {
    case PART_SPRITE:
      CachePreload(((RectSprite80109490 *)TABLE->ITEMS[i])->NAME);
      break;
    }
  }
}

// script call RectPreLoad
void vm_RectPreLoad(char *NAME) {
  RectTable80109490 *TABLE = (RectTable80109490 *)IdentFind2(NAME);
  preload_sprites(TABLE);
}

// takes a picture away by its name, or all of them. "TBG" is the background of a conversation
void RectKill(char *NAME) {
  void *RECT;
  if (NAME == NULL) {
    ProcEndScript(RECT_SCRIPT);
    return;
  }
  if (NAME[0] == 'T' && NAME[1] == 'B' && NAME[2] == 'G' && NAME[3] == '\0') {
    RECT = TalkGetBackground(NAME);
  } else {
    RECT_FOUND = 0;
    RECT_SEARCHED_NAME = NAME;
    ProcForEachOfScript(RECT_SCRIPT, RectMatchName);
    RECT = RECT_FOUND;
  }
  if (RECT != NULL) {
    ProcEnd((Proc802B0BB8 *)RECT);
  }
}

// the process of a picture that is shown, NULL without one of that name
sptr RectFind(char *NAME) {
  if (NAME[0] == 'T' && NAME[1] == 'B' && NAME[2] == 'G' && NAME[3] == 0) {
    return (sptr)TalkGetBackground(NAME);
  }
  RECT_FOUND = 0;
  RECT_SEARCHED_NAME = NAME;
  ProcForEachOfScript(RECT_SCRIPT, RectMatchName);
  return (sptr)RECT_FOUND;
}

void RectMatchName(Proc802B0BB8 *PROC) {
  if (strcmp(((T_80109490 *)PROC)->W.DATA->NAME, (const char *)RECT_SEARCHED_NAME) == 0) {
    RECT_FOUND = PROC;
  }
}

// shows a picture, under PARENT or on its own
void *RectOpen(sptr NAME, void *PARENT) {
  void *RECT;
  RECT = ProcStart(RECT_SCRIPT, (Proc802B0BB8 *)(PARENT ? PARENT : (void *)3));
  RectInit((T_80109490 *)RECT, (void *)NAME);
  return RECT;
}

static inline void release_parts(RectTable80109490 *TABLE) {
  s32 i = 0;
  while (i < TABLE->COUNT) {
    PART(TABLE, i)->release();
    i++;
  }
}

void RectKillPicture(T_80109490 *RECT) {
  release_parts(RECT->W.DATA);
}

static inline void draw_all(RectTable80109490 *TABLE) {
  s32 i;
  for (i = TABLE->COUNT - 1; i >= 0; i--) {
    PART(TABLE, i)->draw(0xFF);
  }
}

// draws a picture, each tick
void RectDrawPicture(T_80109490 *RECT) {
  RectTable80109490 *TABLE;
  f32 TIME;
  s32 INDEX;
  f32 SHARE;
  s32 NEXT;

  RECT->W.TIME += RECT->W.SPEED;
  if (RECT->W.TIME >= RECT->W.MAX) {
    RECT->W.TIME -= RECT->W.MAX;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransformAround(RECT->W.X, RECT->W.Y, RECT->W.Z + RECT->W.DATA->DEPTH, RECT->W.CX, RECT->W.CY, RECT->W.SX, RECT->W.SY, RECT->W.ANGLE);
  Gfx2DStateAlpha(RECT->W.ALPHA);
  Gfx2DStateBrightness(RECT->W.BLEND);
  Gfx2DStateEnd();
  TABLE = RECT->W.DATA;
  TIME = RECT->W.TIME;
  if (TABLE->MODE == RECT_ALL) {
    draw_all(TABLE);
  } else if (TABLE->MODE == RECT_ONE_FADED) {
    INDEX = TIME;
    NEXT = (INDEX + 1) % TABLE->COUNT;
    SHARE = 255.99f * (TIME - INDEX);
    if (SHARE) {
      PART(TABLE, NEXT)->draw(SHARE);
    }
    PART(TABLE, INDEX)->draw(0xFF);
  } else if (TABLE->MODE == RECT_ONE) {
    PART(TABLE, (s32)TIME)->draw(0xFF);
  }
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

// the functions of each kind of part: what it does when the picture opens, how it is drawn and what it does at the end. the same
// function does nothing in several of them
PORT_SECTION(".data") void *RECT_COLOR_SLOTS[5] = {
  NULL, NULL, (void *)&RectPartOpenNop, (void *)&RectColorDraw, (void *)&RectPartCloseNop};

static inline void set_field(T_80109490 *RECT, u8 FIELD, f32 VALUE) {
  if ((f32)RECT_VALUE_KEEP != VALUE) {
    switch (FIELD) {
    case RECT_FIELD_X:
      RECT->W.X = VALUE;
      break;
    case RECT_FIELD_Y:
      RECT->W.Y = VALUE;
      break;
    case RECT_FIELD_Z:
      RECT->W.Z = VALUE;
      break;
    case RECT_FIELD_CENTER_X:
      RECT->W.CX = VALUE;
      break;
    case RECT_FIELD_CENTER_Y:
      RECT->W.CY = VALUE;
      break;
    case RECT_FIELD_SCALE_X:
      RECT->W.SX = VALUE;
      break;
    case RECT_FIELD_SCALE_Y:
      RECT->W.SY = VALUE;
      break;
    case RECT_FIELD_SCALE:
      RECT->W.SX = VALUE;
      RECT->W.SY = VALUE;
      break;
    case RECT_FIELD_ANGLE:
      RECT->W.ANGLE = VALUE;
      break;
    case RECT_FIELD_ALPHA:
      RECT->W.ALPHA = VALUE;
      break;
    case RECT_FIELD_BLEND:
      RECT->W.BLEND = VALUE;
      break;
    }
  }
}

static inline f32 get_field(T_80109490 *RECT, u8 FIELD) {
  switch (FIELD) {
  case RECT_FIELD_X:
    return RECT->W.X;
  case RECT_FIELD_Y:
    return RECT->W.Y;
  case RECT_FIELD_Z:
    return RECT->W.Z;
  case RECT_FIELD_CENTER_X:
    return RECT->W.CX;
  case RECT_FIELD_CENTER_Y:
    return RECT->W.CY;
  case RECT_FIELD_SCALE_X:
  case RECT_FIELD_SCALE:
    return RECT->W.SX;
  case RECT_FIELD_SCALE_Y:
    return RECT->W.SY;
  case RECT_FIELD_ANGLE:
    return RECT->W.ANGLE;
  case RECT_FIELD_ALPHA:
    return RECT->W.ALPHA;
  case RECT_FIELD_BLEND:
    return RECT->W.BLEND;
  }
  return 0.0f;
}

// moves a value of a picture from FROM to TO in TICKS milliseconds, with the curve MODE (Ease). at once while a scene is skipped
void RectSetCurve(T_80109490 *RECT, s32 FIELD, s32 MODE, f32 FROM, f32 TO, f32 TICKS) {
  RectTween80109490 *TWEEN;

  if (lbl_803753B0 & 1) {
    set_field(RECT, FIELD, TO);
    return;
  }
  if (FROM == TO) {
    set_field(RECT, FIELD, FROM);
    return;
  }
  TWEEN = (RectTween80109490 *)ProcStart(lbl_8029933C, PROC_OF(RECT));
  TWEEN->W.TARGET = (T_80109490 *)((Proc802B0BB8 *)TWEEN)->PARENT;
  TWEEN->W.FIELD = FIELD;
  TWEEN->W.MODE = MODE;
  if ((f32)RECT_VALUE_KEEP == FROM) {
    TWEEN->W.FROM = get_field(TWEEN->W.TARGET, FIELD);
  } else {
    TWEEN->W.FROM = FROM;
  }
  TWEEN->W.TO = TO;
  TWEEN->W.END = (s32)TICKS;
  TWEEN->W.TIME = 0.0f;
  set_field(RECT, FIELD, FROM);
}

// the move ends, also when it is cut short
void RectCurveEnd(RectTween80109490 *TWEEN) {
  set_field(TWEEN->W.TARGET, TWEEN->W.FIELD, TWEEN->W.TO);
}

// whether the picture changes 50 times a second, as on a pal tv, instead of 60
static inline u8 is_50_hz(void) {
  u8 SLOW = 0;
  if ((lbl_80376554 & 0x60000) && !(lbl_80376554 & 0x40000)) {
    SLOW = 1;
  }
  return SLOW;
}

// a tick of the move, the time goes on in milliseconds
void RectCurveTick(RectTween80109490 *TWEEN) {
  TWEEN->W.TIME += is_50_hz() ? 20.0f : 16.666666f;
  if (TWEEN->W.TIME >= TWEEN->W.END) {
    TWEEN->W.TIME = TWEEN->W.END;
    ProcWake((Proc802B0BB8 *)TWEEN);
  }
  set_field(TWEEN->W.TARGET, TWEEN->W.FIELD, Ease(TWEEN->W.MODE, TWEEN->W.FROM, TWEEN->W.TO, TWEEN->W.TIME, TWEEN->W.END));
}

// a value of a picture (RectField)
f32 RectGet(T_80109490 *RECT, u8 FIELD) {
  return get_field(RECT, FIELD);
}

void RectSet(T_80109490 *RECT, u8 FIELD, f32 VALUE) {
  set_field(RECT, FIELD, VALUE);
}

// the next eight read and change the picture's file itself: which effect it opens with, how bright the faces of a
// talk are on it, its blend and how many parts it goes through in a second
void RectSetOpening(void *RECT, u8 EFFECT) {
  ((T_80109490 *)RECT)->W.DATA->OPENING = EFFECT;
}

u8 RectGetOpening(void *RECT) {
  return ((T_80109490 *)RECT)->W.DATA->OPENING;
}

void RectSetFaceBrightness(void *RECT, u8 VALUE) {
  ((T_80109490 *)RECT)->W.DATA->FACE_BRIGHTNESS = VALUE;
}

u8 RectGetFaceBrightness(void *RECT) {
  return ((T_80109490 *)RECT)->W.DATA->FACE_BRIGHTNESS;
}

void RectSetBlend(void *RECT, u8 BLEND) {
  ((T_80109490 *)RECT)->W.DATA->ALPHA = BLEND;
  ((T_80109490 *)RECT)->W.BLEND = (s8)(((BLEND >> 1U) & 0x7F) + 1);
}

u8 RectGetBlend(void *RECT) {
  return ((T_80109490 *)RECT)->W.DATA->ALPHA;
}

void RectSetRate(T_80109490 *RECT, f32 RATE) {
  RECT->W.DATA->RATE = RATE;
  RECT->W.MAX = RECT->W.DATA->COUNT;
  RECT->W.SPEED = RECT->W.MAX / (60.0f * RECT->W.DATA->RATE);
}

f32 RectGetRate(void *RECT) {
  return ((T_80109490 *)RECT)->W.DATA->RATE;
}

// fades a picture out and ends it
void RectFadeOutDelete(u8 *RECT, s32 TICKS) {
  RectFade80109490 *FADE = PROC_VIEW_OF(RectFade80109490, ProcStart(RECT_FADE_SCRIPT, (Proc802B0BB8 *)RECT));
  u8 END = TICKS;
  FADE->W.TARGET = (T_80109490 *)RECT;
  FADE->W.TIME = 0;
  FADE->W.END = END;
  FADE->W.FROM = ((T_80109490 *)RECT)->W.ALPHA;
  FADE->W.TO = 0;
  ((Proc802B0BB8 *)RECT)->TIMER = END;
}

// fades it out, it stays there
void RectFadeOut(u8 *RECT, u8 TICKS) {
  RectFade80109490 *FADE;

  FADE = PROC_VIEW_OF(RectFade80109490, ProcStart(RECT_FADE_SCRIPT, (Proc802B0BB8 *)RECT));
  FADE->W.TARGET = (T_80109490 *)RECT;
  FADE->W.TIME = 0;
  FADE->W.END = TICKS;
  FADE->W.FROM = ((T_80109490 *)RECT)->W.ALPHA;
  FADE->W.TO = 0;
}

void RectFadeIn(u8 *RECT, u8 TICKS) {
  RectFade80109490 *FADE = PROC_VIEW_OF(RectFade80109490, ProcStart(RECT_FADE_SCRIPT, (Proc802B0BB8 *)RECT));
  FADE->W.TARGET = (T_80109490 *)RECT;
  FADE->W.TIME = 0;
  FADE->W.END = TICKS;
  FADE->W.FROM = 0;
  FADE->W.TO = 0xFF;
  ((T_80109490 *)RECT)->W.ALPHA = 0;
}

void RectFadeTick(RectFade80109490 *FADE) {
  T_80109490 *RECT;

  RECT = FADE->W.TARGET;
  FADE->W.TIME = (s32)(FADE->W.TIME + 1);
  RECT->W.ALPHA = (s8)Ease(0, (f32)FADE->W.FROM, (f32)FADE->W.TO, (f32)FADE->W.TIME, (f32)FADE->W.END);
  if ((s32)FADE->W.TIME >= (s32)FADE->W.END) {
    ProcWake(PROC_OF(FADE));
  }
}

#define SCREEN_WIDTH 608.0f
#define SCREEN_HEIGHT 448.0f

#pragma push
#pragma opt_common_subs off
// puts a picture into a corner, to an edge or in the middle of the screen. the places are those of the number keys, 1 is bottom left
void RectAdjustBoundary(u8 *OBJECT, u32 PLACE) {
  f32 WIDTH;
  f32 HEIGHT;
  f32 REST_X;
  f32 REST_Y;
  f32 HALF_X;
  f32 HALF_Y;
  RectSprite80109490 *SPRITE;

  WIDTH = HEIGHT = 0.0f;
  SPRITE = (RectSprite80109490 *)((T_80109490 *)OBJECT)->W.DATA->ITEMS[0];
  switch (SPRITE->SHAPE.TYPE) {
  case PART_SPRITE:
    WIDTH = SPRITE->U1 - SPRITE->U0;
    HEIGHT = SPRITE->V1 - SPRITE->V0;
    break;
  }
  REST_X = SCREEN_WIDTH - WIDTH;
  REST_Y = SCREEN_HEIGHT - HEIGHT;
  HALF_X = REST_X / 2.0f;
  HALF_Y = REST_Y / 2.0f;
  switch (PLACE) {
  case 1:
    ((T_80109490 *)OBJECT)->W.X = 0.0f;
    ((T_80109490 *)OBJECT)->W.Y = REST_Y;
    break;
  case 2:
    ((T_80109490 *)OBJECT)->W.X = HALF_X;
    ((T_80109490 *)OBJECT)->W.Y = REST_Y;
    break;
  case 3:
    ((T_80109490 *)OBJECT)->W.X = REST_X;
    ((T_80109490 *)OBJECT)->W.Y = REST_Y;
    break;
  case 4:
    ((T_80109490 *)OBJECT)->W.X = 0.0f;
    ((T_80109490 *)OBJECT)->W.Y = HALF_Y;
    break;
  case 5:
    ((T_80109490 *)OBJECT)->W.X = HALF_X;
    ((T_80109490 *)OBJECT)->W.Y = HALF_Y;
    break;
  case 6:
    ((T_80109490 *)OBJECT)->W.X = REST_X;
    ((T_80109490 *)OBJECT)->W.Y = HALF_Y;
    break;
  case 7:
    ((T_80109490 *)OBJECT)->W.X = 0.0f;
    ((T_80109490 *)OBJECT)->W.Y = 0.0f;
    break;
  case 8:
    ((T_80109490 *)OBJECT)->W.X = HALF_X;
    ((T_80109490 *)OBJECT)->W.Y = 0.0f;
    break;
  case 9:
    ((T_80109490 *)OBJECT)->W.X = REST_X;
    ((T_80109490 *)OBJECT)->W.Y = 0.0f;
    break;
  }
}
#pragma pop

PORT_SECTION(".data") void *lbl_8029955C[5] = {
  NULL, NULL, (void *)&RectPartOpenNop, (void *)&RectPartDrawNop, (void *)&RectPartCloseNop};

// a picture turns and grows around the middle of its first part
static inline void center_picture(T_80109490 *RECT) {
  RectTable80109490 *TABLE = RECT->W.DATA;
  RectSprite80109490 *SPRITE;
  RECT->W.CX = RECT->W.CY = 0.0f;
  SPRITE = (RectSprite80109490 *)TABLE->ITEMS[0];
  switch (SPRITE->SHAPE.TYPE) {
  case PART_SPRITE:
    RECT->W.CX = (s32)(SPRITE->U1 - SPRITE->U0);
    RECT->W.CY = (s32)(SPRITE->V1 - SPRITE->V0);
    break;
  }
  RECT->W.CX *= 0.5f;
  RECT->W.CY *= 0.5f;
}

void RectCenter(void *RECT) {
  center_picture((T_80109490 *)RECT);
}

// makes a part of a loaded picture an object of its class: the table of the base class, then its own
#define PART_TABLE(PART) (*(void **)&(PART)->DISPATCH)
static inline RectShape80109490 *make_part(RectShape80109490 *PART, void *TABLE) {
  if (PART) {
    PART_TABLE(PART) = lbl_8029955C;
    PART_TABLE(PART) = TABLE;
  }
  return PART;
}

static inline RectShape80109490 *make_shaded_part(RectShape80109490 *PART) {
  if (PART) {
    PART_TABLE(PART) = lbl_8029955C;
    PART_TABLE(PART) = RECT_SPRITE_SLOTS;
    PART_TABLE(PART) = lbl_80299598;
  }
  return PART;
}

static inline void make_parts(RectTable80109490 *TABLE) {
  s32 i;
  RectShape80109490 *SHAPE;
  u8 TYPE;

  for (i = 0; i < TABLE->COUNT; i++) {
    SHAPE = TABLE->ITEMS[i];
    TYPE = SHAPE->TYPE;
    switch (TYPE) {
    case PART_SPRITE: SHAPE = make_part(SHAPE, RECT_SPRITE_SLOTS); SHAPE->TYPE = TYPE; SHAPE->SIZE = 0x24; break;
    case PART_SCENE: SHAPE = make_part(SHAPE, RECT_SCENE_SLOTS); SHAPE->TYPE = TYPE; SHAPE->SIZE = sizeof(RectDesc80109490); break;
    case PART_TEXT: SHAPE = make_part(SHAPE, RECT_TEXT_SLOTS); SHAPE->TYPE = TYPE; SHAPE->SIZE = sizeof(RectText80109490); break;
    case PART_FACES: SHAPE = make_part(SHAPE, RECT_FACES_SLOTS); SHAPE->TYPE = TYPE; SHAPE->SIZE = 0x14; break;
    case PART_COLOR: SHAPE = make_part(SHAPE, RECT_COLOR_SLOTS); SHAPE->TYPE = TYPE; SHAPE->SIZE = sizeof(RectColor80109490); break;
    case PART_SHADED: SHAPE = make_shaded_part(SHAPE); SHAPE->TYPE = TYPE; SHAPE->SIZE = sizeof(RectSprite80109490); break;
    }
    PART(TABLE, i)->init();
  }
}

// loads the picture of a process and sets its values to the start
void RectInit(T_80109490 *RECT, void *NAME) {
  RECT->W.X = RECT->W.Y = RECT->W.Z = 0.0f;
  RECT->W.CX = RECT->W.CY = 0.0f;
  RECT->W.SX = RECT->W.SY = 1.0f;
  RECT->W.ANGLE = 0.0f;
  RECT->W.ALPHA = 0xFF;
  RECT->W.BLEND = 0x80;
  RECT->W.DATA = (RectTable80109490 *)IdentFind2((const char *)NAME);
  make_parts(RECT->W.DATA);
  switch (RECT->W.DATA->OPENING) {
  case 1: SnowStart(RECT); break;
  case 2: DriftingLightsStart(RECT); break;
  case 3: SandStart(RECT, -1.0f); break;
  case 4: SandStartLight((uptr)RECT, -1.0f); break;
  }
  center_picture(RECT);
  if (RECT->W.DATA->ALPHA != 0 && RECT->W.DATA->ALPHA != 0xFF) {
    RECT->W.BLEND = (RECT->W.DATA->ALPHA >> 1) + 1;
  }
  RECT->W.TIME = 0.0f;
  if (RECT->W.DATA->COUNT == 1 || 0.0f == RECT->W.DATA->RATE) {
    RECT->W.MAX = 1.0f;
    RECT->W.SPEED = 0.0f;
  } else {
    RECT->W.MAX = RECT->W.DATA->COUNT;
    RECT->W.SPEED = RECT->W.MAX / (60.0f * RECT->W.DATA->RATE);
  }
}

typedef struct ColorWord {
  u32 RGBA;
} ColorWord;

// a coloured area, with a colour at each corner
void RectColorDraw(RectColor80109490 *AREA) {
  ColorWord CORNERS[4];

  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(3);
  Gfx2DSetCorners(AREA->X, AREA->Y, AREA->W, AREA->H);
  Gfx2DSetOtherCorners();
  CORNERS[0].RGBA = (AREA->COLORS[0].r << 24) + (AREA->COLORS[0].g << 16) + (AREA->COLORS[0].b << 8) + AREA->COLORS[0].a;
  CORNERS[1].RGBA = (AREA->COLORS[1].r << 24) + (AREA->COLORS[1].g << 16) + (AREA->COLORS[1].b << 8) + AREA->COLORS[1].a;
  CORNERS[2].RGBA = (AREA->COLORS[2].r << 24) + (AREA->COLORS[2].g << 16) + (AREA->COLORS[2].b << 8) + AREA->COLORS[2].a;
  CORNERS[3].RGBA = (AREA->COLORS[3].r << 24) + (AREA->COLORS[3].g << 16) + (AREA->COLORS[3].b << 8) + AREA->COLORS[3].a;
  ((void (*)(ColorWord, ColorWord, ColorWord, ColorWord))Gfx2DSetCornerColors)(CORNERS[0], CORNERS[1], CORNERS[2], CORNERS[3]);
  Gfx2DEndDraw();
}

static inline void set_face_place(s8 PLACE, s16 X, s16 Y, s16 FLAGS) {
  TALK_FACE_PLACES[PLACE].X = X;
  TALK_FACE_PLACES[PLACE].Y = Y;
  TALK_FACE_PLACES[PLACE].FLAGS = FLAGS;
}

// notes the places for the faces of a conversation
void RectFacesDraw(RectList80109490 *FACES) {
  s8 PLACE = 0;
  s32 i;
  for (i = 0; i < FACES->COUNT; i++) {
    switch (FACES->ITEMS[i].FLAG) {
    case 0:
      set_face_place(PLACE++, FACES->ITEMS[i].X, FACES->ITEMS[i].Y, FACES->ITEMS[i].C);
      break;
    }
  }
}

// a line of text, on the left, the middle or the right of its place
void RectTextDraw(RectText80109490 *TEXT, s32 ALPHA) {
  GXColor COLOR;
  f32 X;
  char *MESSAGE;

  X = 0.0f;
  MESSAGE = MessageGet(TEXT->NAME, ALPHA);
  switch (TEXT->JUSTIFY) {
  case -1:
    X = TEXT->X;
    break;
  case 0:
    X = TEXT->X - TextWidth(MESSAGE, -1, 1.0f) / 2;
    break;
  case 1:
    X = TEXT->X - TextWidth(MESSAGE, -1, 1.0f);
    break;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, TEXT->Y);
  Gfx2DSetDrawDepth(TEXT->SHAPE.DEPTH);
  COLOR = *TextColorGet(TEXT->COLOR);
  Gfx2DSetGXColor(&COLOR);
  Gfx2DSetDrawAlpha(ALPHA);
  Gfx2DSetShadow(TEXT->F10, 2.0f);
  Gfx2DSetOutline(TEXT->F11, 1.0f);
  Gfx2DSetText(MESSAGE);
  Gfx2DEndDraw();
}

static inline void use_texture(RectSprite80109490 *SPRITE) {
  Gfx2DStateBegin();
  if (SPRITE->FLAGS & SPRITE_CELL) {
    Gfx2DStatePalettePicture(SPRITE->TEXTURE, SPRITE->PALETTE, SPRITE->FRAME, 0x11);
  } else {
    Gfx2DStatePicture(SPRITE->TEXTURE, SPRITE->PALETTE, 0x11);
  }
  Gfx2DStateEnd();
}

// a sprite with a colour at each corner. one without a size gets that of its place in the texture
#pragma use_lmw_stmw on
void RectSpriteDrawColored(RectSprite80109490 *SPRITE, u8 ALPHA) {
  u8 OPACITY;
  GXColor TOP_LEFT;
  GXColor TOP_RIGHT;
  GXColor BOTTOM_RIGHT;
  GXColor BOTTOM_LEFT;

  use_texture(SPRITE);
  if (SPRITE->X1 == SPRITE->X0) {
    SPRITE->X1 = SPRITE->X0 + SPRITE->U1 - SPRITE->U0;
  }
  if (SPRITE->Y1 == SPRITE->Y0) {
    SPRITE->Y1 = SPRITE->Y0 + SPRITE->V1 - SPRITE->V0;
  }
  OPACITY = ALPHA;
  if (ALPHA == 0xFF) {
    OPACITY = SPRITE->ALPHA;
  }
  TOP_LEFT = lbl_8037A9D8;
  TOP_LEFT.r = SPRITE->COLORS[0].r;
  TOP_LEFT.g = SPRITE->COLORS[0].g;
  TOP_LEFT.b = SPRITE->COLORS[0].b;
  TOP_LEFT.a = (OPACITY * SPRITE->COLORS[0].a) >> 8;
  TOP_RIGHT = lbl_8037A9DC;
  TOP_RIGHT.r = SPRITE->COLORS[1].r;
  TOP_RIGHT.g = SPRITE->COLORS[1].g;
  TOP_RIGHT.b = SPRITE->COLORS[1].b;
  TOP_RIGHT.a = (OPACITY * SPRITE->COLORS[1].a) >> 8;
  BOTTOM_RIGHT = lbl_8037A9E0;
  BOTTOM_RIGHT.r = SPRITE->COLORS[2].r;
  BOTTOM_RIGHT.g = SPRITE->COLORS[2].g;
  BOTTOM_RIGHT.b = SPRITE->COLORS[2].b;
  BOTTOM_RIGHT.a = (OPACITY * SPRITE->COLORS[2].a) >> 8;
  BOTTOM_LEFT = lbl_8037A9E4;
  BOTTOM_LEFT.r = SPRITE->COLORS[3].r;
  BOTTOM_LEFT.g = SPRITE->COLORS[3].g;
  BOTTOM_LEFT.b = SPRITE->COLORS[3].b;
  BOTTOM_LEFT.a = (OPACITY * SPRITE->COLORS[3].a) >> 8;
  Gfx2DBeginDraw(3);
  Gfx2DSetCorners(SPRITE->X0, SPRITE->Y0, SPRITE->X1, SPRITE->Y1);
  Gfx2DSetPictureRect(SPRITE->U0, SPRITE->V0, SPRITE->U1, SPRITE->V1);
  Gfx2DSetOtherCorners();
  Gfx2DSetCornerColors(TOP_LEFT, TOP_RIGHT, BOTTOM_RIGHT, BOTTOM_LEFT);
  Gfx2DEndDraw();
}
#pragma use_lmw_stmw reset

// a sprite. its place in the texture can be mirrored, the size it gets from that isn't
void RectSpriteDraw(RectSprite80109490 *SPRITE, u8 ALPHA) {
  s16 WIDTH;
  s16 HEIGHT;

  if (!(SPRITE->FLAGS & SPRITE_LOADED)) {
    ((RectPart *)SPRITE)->init();
  }
  Gfx2DStateBegin();
  if (SPRITE->FLAGS & SPRITE_CELL) {
    Gfx2DStatePalettePicture(SPRITE->TEXTURE, SPRITE->PALETTE, SPRITE->FRAME, 0x11);
  } else {
    Gfx2DStatePicture(SPRITE->TEXTURE, SPRITE->PALETTE, 0x11);
  }
  Gfx2DStateEnd();
  WIDTH = SPRITE->U1 - SPRITE->U0;
  if (WIDTH < 0) {
    WIDTH = -WIDTH;
  }
  HEIGHT = SPRITE->V1 - SPRITE->V0;
  if (HEIGHT < 0) {
    HEIGHT = -HEIGHT;
  }
  if (SPRITE->X1 == SPRITE->X0) {
    SPRITE->X1 = SPRITE->X0 + WIDTH;
  }
  if (SPRITE->Y1 == SPRITE->Y0) {
    SPRITE->Y1 = SPRITE->Y0 + HEIGHT;
  }
  if (ALPHA == 0xFF) {
    ALPHA = SPRITE->ALPHA;
  }
  Gfx2DBeginDraw(1);
  Gfx2DSetCorners(SPRITE->X0, SPRITE->Y0, SPRITE->X1, SPRITE->Y1);
  Gfx2DSetPictureRect(SPRITE->U0, SPRITE->V0, SPRITE->U1, SPRITE->V1);
  ((void (*)(u8))Gfx2DSetDrawAlpha)(ALPHA);
  Gfx2DEndDraw();
}

PORT_SECTION(".data") void *RECT_FACES_SLOTS[5] = {
  NULL, NULL, (void *)&RectFacesDraw, (void *)&RectPartDrawNop, (void *)&RectPartCloseNop};
PORT_SECTION(".data") void *RECT_TEXT_SLOTS[5] = {
  NULL, NULL, (void *)&RectPartOpenNop, (void *)&RectTextDraw, (void *)&RectPartCloseNop};
PORT_SECTION(".data") void *lbl_80299598[5] = {
  NULL, NULL, (void *)&RectSpriteOpen, (void *)&RectSpriteDrawColored, (void *)&RectSpriteClose};
PORT_SECTION(".data") void *RECT_SPRITE_SLOTS[5] = {
  NULL, NULL, (void *)&RectSpriteOpen, (void *)&RectSpriteDraw, (void *)&RectSpriteClose};
#pragma force_active off
}

#endif
