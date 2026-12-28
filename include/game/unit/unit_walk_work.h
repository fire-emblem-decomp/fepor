#ifndef GAME_UNIT_WALK_WORK_H
#define GAME_UNIT_WALK_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"

// the FLAGS of a walk. the low four bits are the step the unit faces like at the end
#define WALK_FACING 0xF
#define WALK_APPEARS 0x10
#define WALK_VANISHES 0x20
// the cursor of the map goes along
#define WALK_CURSOR 0x40
// an event script moves the unit
#define WALK_SCRIPT 0x80
// slowly, with the second animation
#define WALK_SLOW 0x100
// nobody steps aside
#define WALK_THROUGH 0x200
#define WALK_FLIES 0x8000

// a tile on the way: how high the unit is there, and the ground
typedef struct UnitWalkPoint {
  s32 INDEX;
  f32 HEIGHT;
  f32 RAW_HEIGHT;
} UnitWalkPoint;

typedef struct UnitWalkWork {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4Spr *SPRITE;
  f32 STEP_DURATION;
  f32 STEP_TIME;
  s8 X0;
  s8 Y0;
  s8 X1;
  s8 Y1;
  f32 H0;
  f32 H1;
  f32 DISTANCE;
  u8 ALPHA0;
  u8 ALPHA1;
  u16 FLAGS;
  u8 *DIRS;
  u8 STEP;
  u8 LEN;
  u8 LAST;
  u8 PAD5B[0xF];
  s8 SOUND;
  u8 PAD6B[0x1];
  UnitWalkPoint *PTS;
} UnitWalkWork;

PROC_VIEW(UnitWalkProc, UnitWalkWork)
#endif
