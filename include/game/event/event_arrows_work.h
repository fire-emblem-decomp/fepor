#ifndef GAME_EVENT_ARROWS_WORK_H
#define GAME_EVENT_ARROWS_WORK_H

#include "game/system/proc_view.h"

#include "game/gxcolor.h"
#include "game/vec3.h"

#define EVENT_ARROWS 8
#define EVENT_ARROW_POINTS 32
// steps of the curve between two points
#define EVENT_ARROW_STEPS 16

// an arrow that an event draws over the map, from point to point. times are in ticks
typedef struct EventArrow {
  GXColor COLOR;
  // the cursor of the map goes with the tip
  u8 MOVES_CURSOR;
  u8 PAD5;
  // counts up from 1 while the arrow fades out
  s16 FADE_TICKS;
  u8 POINT_COUNT;
  u8 PAD9;
  // how much of the curve shows
  s16 CURVE_COUNT;
  // where the tip is, 1.5 for the middle between the second and the third point
  f32 TIP;
  // the time the tip is at, where it came from and where it goes to, and the ticks since then
  f32 TIME;
  f32 START;
  f32 TARGET;
  f32 ELAPSED;
  // when the tip gets to each point
  s32 TIMES[EVENT_ARROW_POINTS];
  Vec POINTS[EVENT_ARROW_POINTS];
  // the points of the curve, and the direction across it at each
  Vec CURVE[514];
  Vec NORMALS[514];
} EventArrow;

PORT_LAYOUT(EventArrowSize, sizeof(EventArrow) == 0x3250)
#ifndef __MWERKS__
PORT_DISC_CHECK(sizeof(EventArrow) == 0x3250 &&
  PORT_OFFSET(EventArrow, CURVE) == 0x220 &&
  PORT_OFFSET(EventArrow, NORMALS) == 0x1A38)
#endif

typedef struct EventArrowWork {
  EventArrow *ARROWS;
} EventArrowWork;

PROC_VIEW(EventArrowProc, EventArrowWork)

#endif
