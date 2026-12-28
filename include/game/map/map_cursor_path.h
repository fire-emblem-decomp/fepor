#ifndef GAME_MAP_CURSOR_PATH_H
#define GAME_MAP_CURSOR_PATH_H

#include "game/mtx.h"
#include "game/quat.h"

// the way of the unit that is about to move, as the player draws it with the cursor: its tiles, how far the unit could go on from
// each, the picture for each (PathPicture) and the number of the last one
typedef struct {
  s8 X[0x40];
  s8 Y[0x40];
  s8 STEPS_LEFT[0x40];
  u8 PICTURE[0x40];
  s8 LAST;
} PathState803352B8;

PORT_LAYOUT(PathState803352B8Layout,
  PORT_OFFSET(PathState803352B8, Y) == 0x40 &&
  PORT_OFFSET(PathState803352B8, STEPS_LEFT) == 0x80 &&
  PORT_OFFSET(PathState803352B8, PICTURE) == 0xC0 &&
  PORT_OFFSET(PathState803352B8, LAST) == 0x100)

#ifdef __MWERKS__
// a GNode without its last 8 bytes, the markers stand 0xA0 bytes apart
typedef struct {
  u32 flags;
  void *parent;
  u8 PAD8[8];
  Mtx m10;
  void *SKELETON;
  void *ANIMATION;
  void *MODEL;
  void *TEXTURES;
  u8 PAD50[8];
  f32 FRAME;
  u8 PAD5C[0x98 - 0x5C];
} PathModel80334C58;
#else
#include "game/model/node_record.h"
typedef GNode PathModel80334C58;
#endif
typedef struct {
  f32 RESET_X;
  f32 RESET_Y;
  PathModel80334C58 MODEL;
} PathMarker80334C58;
// the cursor on the map: the four brackets at the corners of its tile (E[0] to E[3]), the arrow above it (E[4]) and the brackets again
// for the parts that something hides (E[5] on). each bracket has its height, and in Q the slope of the ground it turns to
typedef struct {
  PathMarker80334C58 E[9];
  u8 P5A0[0x40];
  f32 X;
  f32 Y;
  f32 H[4];
  Quaternion Q[4];
  s32 LAST_TICK; // when it was drawn last, it glides from there if that was the tick before
  u8 DIGITAL;    // moved with the cross, from tile to tile
  u8 P63D[0x1F];
  s8 IS_DRAWN;
} PathCursor80334C58;

#ifdef __MWERKS__
PORT_LAYOUT(PathCursor80334C58SizeCheck, sizeof(PathCursor80334C58) == 0x660)
#else
PORT_LAYOUT(PathCursor80334C58SizeCheck,
  sizeof(PathCursor80334C58) == 0x660 + 9 * (sizeof(GNode) - 0x98))
#endif

PORT_C_BEGIN
extern PathCursor80334C58 MapCursor;
extern PathState803352B8 MapPath;
PORT_C_END
#endif
