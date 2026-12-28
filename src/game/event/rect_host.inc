#include "m2c/m2c_prelude.h"
#include "game/event/rect_fade_script.h"
#include "game/event/rect_curve_script.h"
#include "game/event/rect_script.h"
#include "game/proto/text_draw.h"
#include "game/proto/event_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/Prim2D.h"
#include "game/event/rect_record.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/file_cache.h"
#include "game/proto/rect.h"
#include "game/proto/text_color_get.h"
#include "game/proto/weather_2d.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/port_wide.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/gfx/display_flags.h"
#include "game/event/talk_face_places.h"
#include "game/port_dc1.h"

// the host's half of rect.c, the pictures of the scenes. their files stay as they are on the disc, so every number is read
// through PORT_RD16 and its neighbours, and where the console keeps the table of a part's class there is the number of its type

extern "C" {
#ifdef PORT_GAME_SDK
int strcmp(const char *A, const char *B);
#endif

void RectSpriteOpen(char *SPRITE);
void RectSpriteClose(char *SPRITE);
}

#define SCREEN_WIDTH 608.0f
#define SCREEN_HEIGHT 448.0f

// set while the cinema frame (letterbox bars, the tutorial demonstration's header) draws
static bool RECT_CINEMA;
// set while a panning event picture moved to the wide frame draws
static bool RECT_PAN;
// what RectMatchName looks for and what it has found
static const char *RECT_LOOKUP_NAME;
static T_80109490 *RECT_LOOKUP_RESULT;

static f32 get_field(T_80109490 *RECT, u8 FIELD) {
  switch (FIELD) {
  case RECT_FIELD_X: return RECT->W.X;
  case RECT_FIELD_Y: return RECT->W.Y;
  case RECT_FIELD_Z: return RECT->W.Z;
  case RECT_FIELD_CENTER_X: return RECT->W.CX;
  case RECT_FIELD_CENTER_Y: return RECT->W.CY;
  case RECT_FIELD_SCALE_X: case RECT_FIELD_SCALE: return RECT->W.SX;
  case RECT_FIELD_SCALE_Y: return RECT->W.SY;
  case RECT_FIELD_ANGLE: return RECT->W.ANGLE;
  case RECT_FIELD_ALPHA: return RECT->W.ALPHA;
  case RECT_FIELD_BLEND: return RECT->W.BLEND;
  }
  return 0;
}

static void set_field(T_80109490 *RECT, u8 FIELD, f32 VALUE) {
  if (VALUE == (f32)RECT_VALUE_KEEP) return;
  switch (FIELD) {
  case RECT_FIELD_X: RECT->W.X = VALUE; break;
  case RECT_FIELD_Y: RECT->W.Y = VALUE; break;
  case RECT_FIELD_Z: RECT->W.Z = VALUE; break;
  case RECT_FIELD_CENTER_X: RECT->W.CX = VALUE; break;
  case RECT_FIELD_CENTER_Y: RECT->W.CY = VALUE; break;
  case RECT_FIELD_SCALE_X: RECT->W.SX = VALUE; break;
  case RECT_FIELD_SCALE_Y: RECT->W.SY = VALUE; break;
  case RECT_FIELD_SCALE: RECT->W.SX = RECT->W.SY = VALUE; break;
  case RECT_FIELD_ANGLE: RECT->W.ANGLE = VALUE; break;
  case RECT_FIELD_ALPHA: RECT->W.ALPHA = VALUE; break;
  case RECT_FIELD_BLEND: RECT->W.BLEND = VALUE; break;
  }
}

static RectShape80109490 *part_of(const RectTable80109490 *TABLE, s32 INDEX) {
  return PORT_BPTR(RectShape80109490, TABLE->ITEMS[INDEX]);
}

// the test of a picture: the stick moves it and the triggers scale it, start puts it back, left and right change the part it shows,
// and b leaves
extern "C" void RectTestTick(RectDebug80109490 *PROC) {
  T_80109490 *RECT = PROC->W.TARGET;
  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_KEY_B) ProcWake((Proc802B0BB8 *)PROC);
  RECT->W.X -= PLAYER_PAD->status->stickX * 0.125f;
  RECT->W.Y += PLAYER_PAD->status->stickY * 0.125f;
  RECT->W.SX -= PLAYER_PAD->status->triggerLeft / 5000.0f;
  RECT->W.SX += PLAYER_PAD->status->triggerRight / 5000.0f;
  if (RECT->W.SX < 1.0f) RECT->W.SX = 1.0f;
  RECT->W.SY = RECT->W.SX;
  u32 HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_START) {
    RECT->W.X = RECT->W.Y = 64.0f;
    RECT->W.SX = RECT->W.SY = 1.0f;
  }
  if (PLAYER_PAD->trig & PAD_KEY_LEFT) {
    RECT->W.TIME += RECT->W.DATA->COUNT - 1;
    RECT->W.TIME = (s32)RECT->W.TIME % RECT->W.DATA->COUNT;
  }
  if (PLAYER_PAD->trig & PAD_KEY_RIGHT) {
    RECT->W.TIME += 1.0f;
    RECT->W.TIME = (s32)RECT->W.TIME % RECT->W.DATA->COUNT;
  }
}

extern "C" void RectTestEnd(void) { MapViewRelease(NULL); }

// the test begins, its picture stands still
extern "C" void RectTestBegin(void *OBJECT) {
  RectDebug80109490 *PROC = (RectDebug80109490 *)OBJECT;
  PROC->W.TARGET = (T_80109490 *)RectOpen((sptr)PROC->W.NAME, PROC);
  PROC->W.TARGET->W.SPEED = PROC->W.TARGET->W.TIME = 0;
  MapViewHold(0);
}

// script call RectPreLoad
extern "C" void vm_RectPreLoad(char *NAME) {
  RectTable80109490 *TABLE = (RectTable80109490 *)IdentFind2(NAME);
  for (s32 i = 0; i < TABLE->COUNT; i++) {
    RectShape80109490 *PART = part_of(TABLE, i);
    if (PART->TYPE == PART_SPRITE) CachePreload(PORT_BPTR(char, ((RectSprite80109490 *)PART)->NAME));
  }
}

extern "C" void RectMatchName(Proc802B0BB8 *PROC) {
  T_80109490 *RECT = view_of<T_80109490>(PROC);
  if (strcmp(PORT_BPTR(char, RECT->W.DATA->NAME), RECT_LOOKUP_NAME) == 0) RECT_LOOKUP_RESULT = RECT;
}

// the process of a picture that is shown, NULL without one of that name. "TBG" is the background of a conversation
extern "C" sptr RectFind(const char *NAME) {
  if (strcmp(NAME, "TBG") == 0) return (sptr)TalkGetBackground(NULL);
  RECT_LOOKUP_RESULT = NULL;
  RECT_LOOKUP_NAME = NAME;
  ProcForEachOfScript(RECT_SCRIPT, RectMatchName);
  return (sptr)RECT_LOOKUP_RESULT;
}

// takes a picture away by its name, or all of them
extern "C" void RectKill(char *NAME) {
  if (NAME == NULL) { ProcEndScript(RECT_SCRIPT); return; }
  void *RECT = (void *)RectFind(NAME);
  if (RECT != NULL) ProcEnd((Proc802B0BB8 *)RECT);
}

// shows a picture, under PARENT or on its own
extern "C" void *RectOpen(sptr NAME, void *PARENT) {
  T_80109490 *RECT = view_of<T_80109490>(ProcStart(RECT_SCRIPT, (Proc802B0BB8 *)(PARENT ? PARENT : (void *)3)));
  RectInit(RECT, (void *)NAME);
  return RECT;
}

extern "C" void RectKillPicture(T_80109490 *RECT) {
  for (s32 i = 0; i < RECT->W.DATA->COUNT; i++) rect_part_close(part_of(RECT->W.DATA, i));
}

// the size of the first part when it is a sprite
static void get_size(T_80109490 *RECT, f32 *WIDTH, f32 *HEIGHT) {
  RectShape80109490 *PART = part_of(RECT->W.DATA, 0);
  *WIDTH = *HEIGHT = 0;
  if (PART->TYPE == PART_SPRITE) {
    RectSprite80109490 *SPRITE = (RectSprite80109490 *)PART;
    *WIDTH = PORT_RD16(u16, SPRITE->U1) - PORT_RD16(u16, SPRITE->U0);
    *HEIGHT = PORT_RD16(u16, SPRITE->V1) - PORT_RD16(u16, SPRITE->V0);
  }
}

// an event picture wider or taller than the 4:3 frame, which scripts pan, is moved at draw time only (see
// fepor_wide_pan)
static bool move_pan(T_80109490 *RECT, f32 *X, f32 *Y, f32 *SCALE_X, f32 *SCALE_Y) {
  const RectShape80109490 *PART = part_of(RECT->W.DATA, 0);
  if (PART->TYPE != PART_SPRITE || RECT->W.ANGLE != 0) return false;
  const RectSprite80109490 *SPRITE = (const RectSprite80109490 *)PART;
  const char *NAME = PORT_BPTR(char, SPRITE->NAME);
  if (NAME[0] != 's' || NAME[1] != '/' || PORT_RD16(s16, SPRITE->X0) != 0 || PORT_RD16(s16, SPRITE->Y0) != 0) return false;
  f32 WIDTH, HEIGHT;
  get_size(RECT, &WIDTH, &HEIGHT);
  return (WIDTH > SCREEN_WIDTH || HEIGHT > SCREEN_HEIGHT) &&
    PORT_WIDE_PAN_TRANSFORM(NAME, WIDTH, HEIGHT, RECT->W.CX, RECT->W.CY, X, Y, SCALE_X, SCALE_Y) != 0;
}

// draws a picture, each tick
extern "C" void RectDrawPicture(T_80109490 *RECT) {
  RectTable80109490 *TABLE = RECT->W.DATA;
  RECT->W.TIME += RECT->W.SPEED;
  if (RECT->W.TIME >= RECT->W.MAX) RECT->W.TIME -= RECT->W.MAX;
  Gfx2DStateBegin();
  f32 X = RECT->W.X, Y = RECT->W.Y, SCALE_X = RECT->W.SX, SCALE_Y = RECT->W.SY;
  RECT_PAN = move_pan(RECT, &X, &Y, &SCALE_X, &SCALE_Y);
  Gfx2DStateTransformAround(X, Y, RECT->W.Z + PORT_RD16(u16, TABLE->DEPTH), RECT->W.CX, RECT->W.CY, SCALE_X, SCALE_Y, RECT->W.ANGLE);
  Gfx2DStateAlpha(RECT->W.ALPHA);
  Gfx2DStateBrightness(RECT->W.BLEND);
  Gfx2DStateEnd();
  RECT_CINEMA = strcmp(PORT_BPTR(char, TABLE->NAME), "RID_CINE") == 0;
  if (TABLE->MODE == RECT_ALL) {
    for (s32 i = TABLE->COUNT - 1; i >= 0; i--) rect_part_draw(part_of(TABLE, i), 0xFF);
  } else if (TABLE->MODE == RECT_ONE_FADED) {
    s32 INDEX = RECT->W.TIME;
    s32 NEXT = (INDEX + 1) % TABLE->COUNT;
    f32 SHARE = 255.990005f * (RECT->W.TIME - INDEX);
    if (SHARE != 0) rect_part_draw(part_of(TABLE, NEXT), SHARE);
    rect_part_draw(part_of(TABLE, INDEX), 0xFF);
  } else if (TABLE->MODE == RECT_ONE) {
    rect_part_draw(part_of(TABLE, (s32)RECT->W.TIME), 0xFF);
  }
  RECT_PAN = false;
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

// moves a value of a picture from FROM to TO in TICKS milliseconds, with the curve MODE (Ease). at once while a scene is skipped
extern "C" void RectSetCurve(T_80109490 *RECT, s32 FIELD, s32 MODE, f32 FROM, f32 TO, f32 TICKS) {
  if (lbl_803753B0 & EVENT_SKIPPED) { set_field(RECT, FIELD, TO); return; }
  if (FROM == TO) { set_field(RECT, FIELD, FROM); return; }
  RectTween80109490 *TWEEN = view_of<RectTween80109490>(ProcStart(lbl_8029933C, (Proc802B0BB8 *)RECT));
  TWEEN->W.TARGET = view_of<T_80109490>(((Proc802B0BB8 *)TWEEN)->PARENT);
  TWEEN->W.FIELD = FIELD;
  TWEEN->W.MODE = MODE;
  TWEEN->W.FROM = FROM == (f32)RECT_VALUE_KEEP ? get_field(TWEEN->W.TARGET, FIELD) : FROM;
  TWEEN->W.TO = TO;
  TWEEN->W.END = (s32)TICKS;
  TWEEN->W.TIME = 0;
  set_field(RECT, FIELD, FROM);
}

// the move ends, also when it is cut short
extern "C" void RectCurveEnd(RectTween80109490 *TWEEN) { set_field(TWEEN->W.TARGET, TWEEN->W.FIELD, TWEEN->W.TO); }

// a tick of the move, the time goes on in milliseconds: 20 when the picture changes 50 times a second
extern "C" void RectCurveTick(RectTween80109490 *TWEEN) {
  TWEEN->W.TIME += (lbl_80376554 & 0x60000) && !(lbl_80376554 & 0x40000) ? 20.0f : 16.666666f;
  if (TWEEN->W.TIME >= TWEEN->W.END) {
    TWEEN->W.TIME = TWEEN->W.END;
    ProcWake((Proc802B0BB8 *)TWEEN);
  }
  set_field(TWEEN->W.TARGET, TWEEN->W.FIELD, Ease(TWEEN->W.MODE, TWEEN->W.FROM, TWEEN->W.TO, TWEEN->W.TIME, TWEEN->W.END));
}

// a value of a picture (RectField)
extern "C" f32 RectGet(T_80109490 *RECT, u8 FIELD) { return get_field(RECT, FIELD); }
extern "C" void RectSet(T_80109490 *RECT, u8 FIELD, f32 VALUE) { set_field(RECT, FIELD, VALUE); }

// the next eight read and change the picture's file itself: which effect it opens with, how bright the faces of a
// talk are on it, its blend and how many parts it goes through in a second
extern "C" void RectSetOpening(void *RECT, u8 EFFECT) { ((T_80109490 *)RECT)->W.DATA->OPENING = EFFECT; }
extern "C" u8 RectGetOpening(void *RECT) { return ((T_80109490 *)RECT)->W.DATA->OPENING; }
extern "C" void RectSetFaceBrightness(void *RECT, u8 VALUE) { ((T_80109490 *)RECT)->W.DATA->FACE_BRIGHTNESS = VALUE; }
extern "C" u8 RectGetFaceBrightness(void *RECT) { return ((T_80109490 *)RECT)->W.DATA->FACE_BRIGHTNESS; }
extern "C" void RectSetBlend(void *RECT, u8 BLEND) {
  ((T_80109490 *)RECT)->W.DATA->ALPHA = BLEND;
  ((T_80109490 *)RECT)->W.BLEND = (BLEND >> 1) + 1;
}
extern "C" u8 RectGetBlend(void *RECT) { return ((T_80109490 *)RECT)->W.DATA->ALPHA; }
extern "C" void RectSetRate(T_80109490 *RECT, f32 RATE) {
  union { f32 VALUE; u32 WORD; } BITS;
  BITS.VALUE = RATE;
  port_put_be32(&RECT->W.DATA->RATE, BITS.WORD);
  RECT->W.MAX = RECT->W.DATA->COUNT;
  RECT->W.SPEED = RECT->W.MAX / (60.0f * PORT_RDF32(RECT->W.DATA->RATE));
}
extern "C" f32 RectGetRate(void *RECT) { return PORT_RDF32(((T_80109490 *)RECT)->W.DATA->RATE); }

// ENDS: the process of the picture goes on in its script when the fade is over, which ends it
static void start_fade(u8 *OBJECT, u8 TICKS, s32 FROM, s32 TO, bool ENDS) {
  T_80109490 *RECT = (T_80109490 *)OBJECT;
  RectFade80109490 *FADE = view_of<RectFade80109490>(ProcStart(RECT_FADE_SCRIPT, (Proc802B0BB8 *)RECT));
  FADE->W.TARGET = RECT;
  FADE->W.TIME = 0;
  FADE->W.END = TICKS;
  FADE->W.FROM = FROM;
  FADE->W.TO = TO;
  if (ENDS) ((Proc802B0BB8 *)RECT)->TIMER = TICKS;
}

// fades a picture out and ends it
extern "C" void RectFadeOutDelete(u8 *RECT, s32 TICKS) { start_fade(RECT, TICKS, ((T_80109490 *)RECT)->W.ALPHA, 0, true); }
// fades it out, it stays there
extern "C" void RectFadeOut(u8 *RECT, u8 TICKS) { start_fade(RECT, TICKS, ((T_80109490 *)RECT)->W.ALPHA, 0, false); }
extern "C" void RectFadeIn(u8 *RECT, u8 TICKS) {
  start_fade(RECT, TICKS, 0, 0xFF, false);
  ((T_80109490 *)RECT)->W.ALPHA = 0;
}

extern "C" void RectFadeTick(void *OBJECT) {
  RectFade80109490 *FADE = (RectFade80109490 *)OBJECT;
  FADE->W.TIME++;
  FADE->W.TARGET->W.ALPHA = (s8)Ease(0, FADE->W.FROM, FADE->W.TO, FADE->W.TIME, FADE->W.END);
  if (FADE->W.TIME >= FADE->W.END) ProcWake((Proc802B0BB8 *)FADE);
}

// puts a picture into a corner, to an edge or in the middle of the screen. the places are those of the number keys, 1 is bottom left
extern "C" void RectAdjustBoundary(u8 *OBJECT, u32 PLACE) {
  T_80109490 *RECT = (T_80109490 *)OBJECT;
  f32 WIDTH, HEIGHT;
  get_size(RECT, &WIDTH, &HEIGHT);
  f32 REST_X = SCREEN_WIDTH - WIDTH, REST_Y = SCREEN_HEIGHT - HEIGHT;
  switch (PLACE) {
  case 1: RECT->W.X = 0; RECT->W.Y = REST_Y; break;
  case 2: RECT->W.X = REST_X * 0.5f; RECT->W.Y = REST_Y; break;
  case 3: RECT->W.X = REST_X; RECT->W.Y = REST_Y; break;
  case 4: RECT->W.X = 0; RECT->W.Y = REST_Y * 0.5f; break;
  case 5: RECT->W.X = REST_X * 0.5f; RECT->W.Y = REST_Y * 0.5f; break;
  case 6: RECT->W.X = REST_X; RECT->W.Y = REST_Y * 0.5f; break;
  case 7: RECT->W.X = 0; RECT->W.Y = 0; break;
  case 8: RECT->W.X = REST_X * 0.5f; RECT->W.Y = 0; break;
  case 9: RECT->W.X = REST_X; RECT->W.Y = 0; break;
  }
}

// a picture turns and grows around the middle of its first part
extern "C" void RectCenter(void *OBJECT) {
  T_80109490 *RECT = (T_80109490 *)OBJECT;
  get_size(RECT, &RECT->W.CX, &RECT->W.CY);
  RECT->W.CX *= 0.5f;
  RECT->W.CY *= 0.5f;
}

// loads the picture of a process and sets its values to the start
extern "C" void RectInit(T_80109490 *RECT, void *NAME) {
  RECT->W.X = RECT->W.Y = RECT->W.Z = RECT->W.CX = RECT->W.CY = RECT->W.ANGLE = RECT->W.TIME = 0;
  RECT->W.SX = RECT->W.SY = 1;
  RECT->W.ALPHA = 0xFF;
  RECT->W.BLEND = 0x80;
  RECT->W.DATA = (RectTable80109490 *)IdentFind2((const char *)NAME);
  RectTable80109490 *TABLE = RECT->W.DATA;
  for (s32 i = 0; i < TABLE->COUNT; i++) rect_part_open(part_of(TABLE, i));
  switch (TABLE->OPENING) {
  case 1: SnowStart(RECT); break;
  case 2: DriftingLightsStart(RECT); break;
  case 3: SandStart(RECT, -1.0f); break;
  case 4: SandStartLight((uptr)RECT, -1.0f); break;
  }
  RectCenter(RECT);
  if (TABLE->ALPHA != 0 && TABLE->ALPHA != 0xFF) RECT->W.BLEND = (TABLE->ALPHA >> 1) + 1;
  if (TABLE->COUNT == 1 || PORT_RDF32(TABLE->RATE) == 0) {
    RECT->W.MAX = 1;
    RECT->W.SPEED = 0;
  } else {
    RECT->W.MAX = TABLE->COUNT;
    RECT->W.SPEED = RECT->W.MAX / (60.0f * PORT_RDF32(TABLE->RATE));
  }
}

// a coloured area, with a colour at each corner
extern "C" void RectColorDraw(RectColor80109490 *AREA) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(3);
  Gfx2DSetCorners(PORT_RD16(s16, AREA->X), PORT_RD16(s16, AREA->Y), PORT_RD16(s16, AREA->W), PORT_RD16(s16, AREA->H));
  Gfx2DSetOtherCorners();
  Gfx2DSetCornerColors(AREA->COLORS[0], AREA->COLORS[1], AREA->COLORS[2], AREA->COLORS[3]);
  Gfx2DEndDraw();
}

// notes the places for the faces of a conversation
extern "C" void RectFacesDraw(RectList80109490 *FACES) {
  s8 PLACE = 0;
  for (s32 i = 0; i < PORT_RD16(s16, FACES->COUNT); i++) {
    if (FACES->ITEMS[i].FLAG == 0) {
      TALK_FACE_PLACES[PLACE].X = PORT_RD16(s16, FACES->ITEMS[i].X);
      TALK_FACE_PLACES[PLACE].Y = PORT_RD16(s16, FACES->ITEMS[i].Y);
      TALK_FACE_PLACES[PLACE].FLAGS = FACES->ITEMS[i].C;
      PLACE++;
    }
  }
}

// a line of text, on the left, the middle or the right of its place
extern "C" void RectTextDraw(RectText80109490 *TEXT, s32 ALPHA) {
  char *MESSAGE = MessageGet(PORT_BPTR(char, TEXT->NAME));
  f32 X = 0;
  switch (TEXT->JUSTIFY) {
  case -1: X = PORT_RD16(s16, TEXT->X); break;
  case 0: X = PORT_RD16(s16, TEXT->X) - TextWidth(MESSAGE, -1, 1.0f) / 2; break;
  case 1: X = PORT_RD16(s16, TEXT->X) - TextWidth(MESSAGE, -1, 1.0f); break;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, PORT_RD16(s16, TEXT->Y));
  Gfx2DSetDrawDepth(TEXT->SHAPE.DEPTH);
  Gfx2DSetGXColor(*TextColorGet(TEXT->COLOR));
  Gfx2DSetDrawAlpha(ALPHA);
  Gfx2DSetShadow(TEXT->F10, 2.0f);
  Gfx2DSetOutline(TEXT->F11, 1.0f);
  Gfx2DSetText(MESSAGE);
  Gfx2DEndDraw();
}

// a sprite, plain or with a colour at each corner. one without a size gets that of its place in the texture. the place of a plain one can
// be mirrored, the size it gets from that isn't
static void draw_sprite(RectSprite80109490 *SPRITE, u8 ALPHA, bool HAS_COLORS) {
  if (!HAS_COLORS && !(SPRITE->FLAGS & SPRITE_LOADED)) RectSpriteOpen((char *)SPRITE);
  ResFixHdr *TEXTURE = PORT_BPTR(ResFixHdr, SPRITE->TEXTURE);
  Gfx2DStateBegin();
  if (SPRITE->FLAGS & SPRITE_CELL) Gfx2DStatePalettePicture(TEXTURE, SPRITE->PALETTE, SPRITE->FRAME, 0x11);
  else Gfx2DStatePicture(TEXTURE, SPRITE->PALETTE, 0x11);
  PORT_WIDE_PICTURE(&Gfx2DQueue->st.a, PORT_BPTR(char, SPRITE->NAME));
  if (RECT_PAN) PORT_WIDE_PAN_PICTURE(&Gfx2DQueue->st.a);
  Gfx2DStateEnd();
  s32 WIDTH = PORT_RD16(u16, SPRITE->U1) - PORT_RD16(u16, SPRITE->U0);
  s32 HEIGHT = PORT_RD16(u16, SPRITE->V1) - PORT_RD16(u16, SPRITE->V0);
  if (!HAS_COLORS) {
    WIDTH = (s16)WIDTH;
    HEIGHT = (s16)HEIGHT;
    WIDTH = WIDTH < 0 ? (s16)-WIDTH : WIDTH;
    HEIGHT = HEIGHT < 0 ? (s16)-HEIGHT : HEIGHT;
  }
  if (PORT_RD16(s16, SPRITE->X1) == PORT_RD16(s16, SPRITE->X0)) PORT_WR16(s16, SPRITE->X1, PORT_RD16(s16, SPRITE->X0) + WIDTH);
  if (PORT_RD16(s16, SPRITE->Y1) == PORT_RD16(s16, SPRITE->Y0)) PORT_WR16(s16, SPRITE->Y1, PORT_RD16(s16, SPRITE->Y0) + HEIGHT);
  if (ALPHA == 0xFF) ALPHA = SPRITE->ALPHA;
  const Gfx2DRec *LAST = Gfx2DQueue->head ? Gfx2DQueue->head->rec : NULL;
  Gfx2DBeginDraw(HAS_COLORS ? 3 : 1);
  s32 X0 = PORT_RD16(s16, SPRITE->X0);
  s32 X1 = PORT_RD16(s16, SPRITE->X1);
  // the header's rule lines are one column of texture stretched to the 4:3 frame's edge, so they go on to the wide edge
  if (RECT_CINEMA && PORT_RD16(u16, SPRITE->U0) == PORT_RD16(u16, SPRITE->U1)) {
    if (X0 == 0 && PORT_2D_LEFT_INT(0) != 0) { X0 = PORT_2D_LEFT_INT(0); PORT_WIDE_COUNT(FEPOR_WIDE_RULE_LINE); }
    if (X1 == 608 && PORT_2D_RIGHT_INT(608) != 608) { X1 = PORT_2D_RIGHT_INT(608); PORT_WIDE_COUNT(FEPOR_WIDE_RULE_LINE); }
  }
  Gfx2DSetCorners(X0, PORT_RD16(s16, SPRITE->Y0), X1, PORT_RD16(s16, SPRITE->Y1));
  Gfx2DSetPictureRect(PORT_RD16(u16, SPRITE->U0), PORT_RD16(u16, SPRITE->V0), PORT_RD16(u16, SPRITE->U1), PORT_RD16(u16, SPRITE->V1));
  if (HAS_COLORS) {
    GXColor CORNERS[4];
    for (s32 i = 0; i < 4; i++) {
      CORNERS[i] = SPRITE->COLORS[i];
      CORNERS[i].a = (ALPHA * CORNERS[i].a) >> 8;
    }
    Gfx2DSetOtherCorners();
    Gfx2DSetCornerColors(CORNERS[0], CORNERS[1], CORNERS[2], CORNERS[3]);
    const Gfx2DRec *QUAD = Gfx2DQueue->head->rec;
    port_dc1_shape(QUAD != LAST && QUAD->type == 3 && QUAD->quad.v[2].x == QUAD->quad.v[1].x);
  } else Gfx2DSetDrawAlpha(ALPHA);
  Gfx2DEndDraw();
}

extern "C" void RectSpriteDrawColored(RectSprite80109490 *SPRITE, u8 ALPHA) { draw_sprite(SPRITE, ALPHA, true); }
extern "C" void RectSpriteDraw(RectSprite80109490 *SPRITE, u8 ALPHA) { draw_sprite(SPRITE, ALPHA, false); }

// what a kind of part does when the picture opens, how it is drawn and what it does at the end
typedef struct PartKind {
  void (*OPEN)(RectShape80109490 *PART);
  void (*DRAW)(RectShape80109490 *PART, s32 ALPHA);
  void (*CLOSE)(RectShape80109490 *PART);
  u8 SIZE;
} PartKind;

static void do_nothing(RectShape80109490 *) {}
static void draw_nothing(RectShape80109490 *, s32) {}
static void open_sprite(RectShape80109490 *PART) { RectSpriteOpen((char *)PART); }
static void close_sprite(RectShape80109490 *PART) { RectSpriteClose((char *)PART); }
static void open_scene(RectShape80109490 *PART) { TalkSceneOpen((RectDesc80109490 *)PART); }
static void open_faces(RectShape80109490 *PART) { RectFacesDraw((RectList80109490 *)PART); }
static void draw_plain_sprite(RectShape80109490 *PART, s32 ALPHA) { RectSpriteDraw((RectSprite80109490 *)PART, ALPHA); }
static void draw_text_part(RectShape80109490 *PART, s32 ALPHA) { RectTextDraw((RectText80109490 *)PART, ALPHA); }
static void draw_color_part(RectShape80109490 *PART, s32) { RectColorDraw((RectColor80109490 *)PART); }
static void draw_shaded_sprite(RectShape80109490 *PART, s32 ALPHA) { RectSpriteDrawColored((RectSprite80109490 *)PART, ALPHA); }

// by RectPartType
static const PartKind PART_KINDS[] = {
  {do_nothing, draw_nothing, do_nothing, 0},
  {open_sprite, draw_plain_sprite, close_sprite, 0x24},
  {open_scene, draw_nothing, do_nothing, 0x28},
  {do_nothing, draw_text_part, do_nothing, 0x18},
  {open_faces, draw_nothing, do_nothing, 0x14},
  {do_nothing, draw_color_part, do_nothing, 0x20},
  {open_sprite, draw_shaded_sprite, close_sprite, 0x34}
};

extern "C" void rect_part_open(RectShape80109490 *PART) {
  if (PART->TYPE > 0 && PART->TYPE < sizeof(PART_KINDS) / sizeof(PART_KINDS[0])) {
    PORT_WR32(u32, PART->DISPATCH, PART->TYPE);
    PART->SIZE = PART_KINDS[PART->TYPE].SIZE;
    PART_KINDS[PART->TYPE].OPEN(PART);
  }
}

extern "C" void rect_part_draw(RectShape80109490 *PART, s32 ALPHA) {
  u32 KIND = PORT_RD32(u32, PART->DISPATCH);
  if (KIND > 0 && KIND < sizeof(PART_KINDS) / sizeof(PART_KINDS[0])) PART_KINDS[KIND].DRAW(PART, ALPHA);
}

extern "C" void rect_part_close(RectShape80109490 *PART) {
  u32 KIND = PORT_RD32(u32, PART->DISPATCH);
  if (KIND > 0 && KIND < sizeof(PART_KINDS) / sizeof(PART_KINDS[0])) PART_KINDS[KIND].CLOSE(PART);
}
