#ifndef GAME_RECT_RECORD_H
#define GAME_RECT_RECORD_H
#include "game/gfx/texture_palette.h"
#include "game/system/proc_view.h"
#include "game/gxcolor.h"

// the pictures of the scenes, each a file "RID_" with a list of parts: sprites, texts, coloured areas and places for faces. the process
// E_Rect (T_80109490) moves, turns, fades and draws a picture

typedef enum RectPartType {
  PART_SPRITE = 1,
  // the scene of the talk window (drop_box.c)
  PART_SCENE,
  PART_TEXT,
  PART_FACES,
  PART_COLOR,
  // a sprite with a colour at each corner
  PART_SHADED
} RectPartType;

// how a picture with more than one part shows them
typedef enum RectMode {
  // all at once, the first on top
  RECT_ALL,
  // one after the other, and the same with a fade between them
  RECT_ONE,
  RECT_ONE_FADED
} RectMode;

typedef struct RectShape80109490 {
  // a RectPartType
  u8 TYPE;
  u8 SIZE;
  s8 DEPTH;
  u8 PAD3;
  // the table of the part's class on the console, its TYPE again on a host
  PORT_BE32(u32) DISPATCH;
} RectShape80109490;
PORT_BP32_TYPE(RectShape80109490)
PORT_BP32_TYPE(ResFixHdr)

typedef struct RectTable80109490 {
  PORT_BP32(char) NAME;
  u8 COUNT;
  // a RectMode
  u8 MODE;
  PORT_BE16(u16) DEPTH;
  PORT_BEF32 RATE;
  u8 ALPHA;
  u8 FACE_BRIGHTNESS;
  u8 OPENING;
  u8 PADF[5];
  PORT_BP32(RectShape80109490) ITEMS[1];
} RectTable80109490;

typedef struct RectSprite80109490 {
  RectShape80109490 SHAPE;
  PORT_BP32(char) NAME;
  PORT_BP32(ResFixHdr) TEXTURE;
  u8 FLAGS;
  u8 FRAME;
  u8 PALETTE;
  u8 ALPHA;
  PORT_BE16(s16) X0;
  PORT_BE16(s16) Y0;
  PORT_BE16(s16) X1;
  PORT_BE16(s16) Y1;
  PORT_BE16(u16) U0;
  PORT_BE16(u16) V0;
  PORT_BE16(u16) U1;
  PORT_BE16(u16) V1;
  GXColor COLORS[4];
} RectSprite80109490;

// the FLAGS of a sprite: its texture stays in memory, it is one cell of a texture with a palette, and it is loaded
#define SPRITE_KEPT 0x1
#define SPRITE_CELL 0x2
#define SPRITE_LOADED 0x80

typedef struct RectText80109490 {
  RectShape80109490 SHAPE;
  PORT_BP32(char) NAME;
  PORT_BE16(s16) X;
  PORT_BE16(s16) Y;
  u8 F10;
  u8 F11;
  u8 COLOR;
  u8 PAD13;
  s8 JUSTIFY;
  u8 PAD15[3];
} RectText80109490;

typedef struct RectSlot80109490 {
  PORT_BE16(s16) X;
  PORT_BE16(s16) Y;
  u8 FLAG;
  u8 PAD5;
  u8 C;
  u8 PAD7;
} RectSlot80109490;

typedef struct RectList80109490 {
  RectShape80109490 SHAPE;
  PORT_BE16(s16) COUNT;
  RectSlot80109490 ITEMS[1];
} RectList80109490;

typedef struct RectColor80109490 {
  RectShape80109490 SHAPE;
  PORT_BE16(s16) X;
  PORT_BE16(s16) Y;
  PORT_BE16(s16) W;
  PORT_BE16(s16) H;
  GXColor COLORS[4];
} RectColor80109490;

// a window of a conversation, one part of a scene (PART_SCENE). NAME is its frame and NEXT the background of the scene, both
// other pictures
typedef struct RectDesc80109490 {
  RectShape80109490 SHAPE;
  PORT_BP32(char) NAME;
  PORT_BP32(char) NEXT;
  PORT_BE32(s32) RECT_KEY;
  PORT_BE16(s16) X;
  PORT_BE16(s16) Y;
  PORT_BE16(s16) RECT_X;
  PORT_BE16(s16) RECT_Y;
  PORT_BE16(s16) WIDTH;
  s8 SIZE;
  s8 FONT;
  s8 LINE_HEIGHT;
  s8 LINE_COUNT;
  s8 STEP;
  u8 PLACE;
  u8 FADES;
  u8 FITS_TEXT;
  u8 PAD26[2];
} RectDesc80109490;

PORT_DISC_CHECK(sizeof(RectShape80109490) == 8 && PORT_OFFSET(RectTable80109490, ITEMS) == 0x14 &&
  sizeof(RectSprite80109490) == 0x34 && sizeof(RectText80109490) == 0x18 &&
  PORT_OFFSET(RectList80109490, ITEMS) == 0xA && sizeof(RectColor80109490) == 0x20 && sizeof(RectDesc80109490) == 0x28)

struct T_80109490;
typedef struct RectDebugWork80109490 {
  const char *NAME;
  struct T_80109490 *TARGET;
} RectDebugWork80109490;
PROC_VIEW(RectDebug80109490, RectDebugWork80109490)

typedef struct RectWork80109490 {
  RectTable80109490 *DATA;
  f32 MAX;
  f32 SPEED;
  f32 TIME;
  f32 X;
  f32 Y;
  f32 Z;
  f32 CX;
  f32 CY;
  f32 SX;
  f32 SY;
  f32 ANGLE;
  u8 ALPHA;
  u8 BLEND;
} RectWork80109490;
PROC_VIEW(T_80109490, RectWork80109490)

// the values of a picture that a script can read, set and move (RectGet, RectSet, RectSetCurve)
typedef enum RectField {
  RECT_FIELD_X,
  RECT_FIELD_Y,
  RECT_FIELD_Z,
  RECT_FIELD_CENTER_X,
  RECT_FIELD_CENTER_Y,
  RECT_FIELD_SCALE_X,
  RECT_FIELD_SCALE_Y,
  RECT_FIELD_SCALE,
  RECT_FIELD_ANGLE,
  RECT_FIELD_ALPHA,
  RECT_FIELD_BLEND
} RectField;
// leaves the value as it is
#define RECT_VALUE_KEEP 123456789

typedef struct RectTweenWork80109490 {
  T_80109490 *TARGET;
  u8 FIELD;
  u8 MODE;
  u8 PAD6[2];
  f32 TIME;
  f32 END;
  f32 FROM;
  f32 TO;
} RectTweenWork80109490;
PROC_VIEW(RectTween80109490, RectTweenWork80109490)

typedef struct RectFadeWork80109490 {
  T_80109490 *TARGET;
  s32 TIME;
  s32 END;
  s32 FROM;
  s32 TO;
} RectFadeWork80109490;
PROC_VIEW(RectFade80109490, RectFadeWork80109490)

#ifndef __MWERKS__
#ifdef __cplusplus
extern "C" {
#endif
void rect_part_open(RectShape80109490 *PART);
void rect_part_draw(RectShape80109490 *PART, s32 ALPHA);
void rect_part_close(RectShape80109490 *PART);
void RectInit(T_80109490 *RECT, void *NAME);
void TalkSceneOpen(RectDesc80109490 *PART);
#ifdef __cplusplus
}
#endif
#endif
#endif
