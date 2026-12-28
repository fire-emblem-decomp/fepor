// finding and drawing the buildings of a map (Ent8037554C), used by the units from 0x800403F4 to 0x8004976C
#ifndef GAME_BUILDING_HELPERS_H
#define GAME_BUILDING_HELPERS_H

#include "game/map/map_record.h"
#include "game/map/map_grids.h"
#include "game/map/map_literals.h"

#ifdef PORT_GAME_SDK
void PSMTXRotRad(void *arg0, s32 arg1, f32 farg0);

void PSMTXConcat(void *, void *, void *);
void PSMTXScale(void *, f32, f32, f32);
void PSMTXTrans(void *, f32, f32, f32);
#endif

static inline Ent8037554C *map_building(Obj8037554C *MAP, s32 INDEX) {
  return &MAP->BUILDINGS[INDEX];
}

static inline u8 building_covers(Ent8037554C *BUILDING, s32 X, s32 Y) {
  if (X >= BUILDING->X0 && X <= BUILDING->X1 && Y >= BUILDING->Y0 && Y <= BUILDING->Y1) {
    return 1;
  }
  return 0;
}

// the building that covers a tile, with every bit of WANTED and none of UNWANTED in the FLAGS of its kind
static inline Ent8037554C *building_at(Obj8037554C *MAP, s32 X, s32 Y, u32 WANTED, u32 UNWANTED) {
  s32 i;
  for (i = MAP->COUNT - 1; i >= 0; i--) {
    u32 KIND = map_building(MAP, i)->INFO->FLAGS;
    if (KIND & UNWANTED) {
      continue;
    }
    if (WANTED != 0 && WANTED != (WANTED & KIND)) {
      continue;
    }
    if (building_covers(map_building(MAP, i), X, Y)) {
      return map_building(MAP, i);
    }
  }
  return NULL;
}

// the side number 0 to 3 as a STEP value
static inline u8 step_of_side(s32 SIDE) {
  switch (SIDE) {
  case 0:
    return STEP_LEFT;
  case 1:
    return STEP_RIGHT;
  case 2:
    return STEP_DOWN;
  case 3:
    return STEP_UP;
  }
  return STEP_END;
}

static inline s32 step_x(u8 STEP) {
  switch (STEP) {
  case STEP_LEFT:
    return -1;
  case STEP_RIGHT:
    return 1;
  }
  return 0;
}

static inline s32 step_y(u8 STEP) {
  switch (STEP) {
  case STEP_DOWN:
    return 1;
  case STEP_UP:
    return -1;
  }
  return 0;
}

// where a building stands. it turns around the middle of its tile, 5 units wide. RISE lifts it, and the ground of a battle
// has its middle at 0
static inline void set_building_matrix(Obj8037554C *MAP, Ent8037554C *BUILDING, f32 RISE, f32 SHIFT) {
  f32 RESULT[3][4];
  f32 SCALE[3][4];
  f32 TURN[3][4];
  f32 MOVE[3][4];
  f32 X;
  f32 Y;
  f32 Z;
  f32 ANGLE;

  X = (f32)BUILDING->X + SHIFT;
  Y = -(BUILDING->HEIGHT + RISE);
  Z = (f32)BUILDING->Z + SHIFT;
  ANGLE = BUILDING->ANGLE + SHIFT;
  if (MAP->MODE == MAP_BATTLE) {
    X -= (f32)(MAP->W / 2);
    Z -= (f32)(MAP->H / 2);
  }
  // -2.5, 0, a degree in radians, 2.5 and 5
  PSMTXTrans(MOVE, lbl_803771F8, lbl_803771F4, lbl_803771F8);
  PSMTXRotRad(TURN, 'Y', lbl_803771FC * ANGLE);
  PSMTXConcat(TURN, MOVE, TURN);
  PSMTXTrans(MOVE, lbl_80377200, lbl_803771F4, lbl_80377200);
  PSMTXConcat(MOVE, TURN, RESULT);
  PSMTXScale(SCALE, MAP->SCALE, MAP->SCALE, MAP->SCALE);
  PSMTXConcat(SCALE, RESULT, RESULT);
  PSMTXTrans(MOVE, lbl_80377204 * (X * MAP->SCALE), lbl_80377204 * (Y * MAP->SCALE), lbl_80377204 * (Z * MAP->SCALE));
  PSMTXConcat(MOVE, RESULT, RESULT);
  PSMTXConcat(MAP->MTX, RESULT, BUILDING->MTX);
}

#endif
