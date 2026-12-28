#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions_apart.h"
#pragma use_lmw_stmw on

#include "game/map/map_grids.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#include "game/map/map_objects_list.h"
#pragma force_active off

#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *ARG0, s32 ARG1, s32 ARG2);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *ARG0, s32 ARG1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void AiMeasureMoves(Unit802BB9C4 *ARG0, s32 ARG1, s32 ARG2);
u8 AiMustKeepOffTile(s8 ARG0, s8 ARG1);
EvEntry80335B58 *MapObjectFind(void *LIST, s8 X, s8 Y, u8 TYPE);
void AiSetDecision(u8 ARG0, s8 ARG1, s8 ARG2, void *ARG3, s8 ARG4, s8 ARG5, s8 ARG6, u8 ARG7, u8 ARG8);

static inline Unit802BB9C4 *current_unit(void) {
  return lbl_802F99A8.UNIT;
}

static inline s16 *steps_to(s8 X, s8 Y) {
  return &lbl_802D49F8.MOVE_STEPS[X + Y * 64];
}

static inline s8 no_stop_at(s8 X, s8 Y) {
  return lbl_802D49F8.NO_STOP[X + Y * 64];
}

static inline u8 unit_at(s8 X, s8 Y) {
  return lbl_802D49F8.units[X + Y * 64];
}

static inline s16 distance_to(Map802D49F8 *MAP, s8 X, s8 Y) {
  return MAP->TAIL.DIST[X + Y * 64];
}

static inline s8 direction_x(u8 DIRECTION) {
  switch (DIRECTION) {
  case STEP_LEFT: return -1;
  case STEP_RIGHT: return 1;
  default: return 0;
  }
}

static inline s8 direction_y(u8 DIRECTION) {
  switch (DIRECTION) {
  case STEP_DOWN: return 1;
  case STEP_UP: return -1;
  default: return 0;
  }
}

static inline void push_rock(u8 MODE, s8 X, s8 Y, u8 DIRECTION) {
  AiSetDecision(MODE, X, Y, NULL, X + direction_x(DIRECTION), Y + direction_y(DIRECTION), -1, 0, 0);
}

static inline void take_if_nearer(s16 *STEPS, Map802D49F8 *MAP, s32 X, s32 Y, s16 *FEWEST, s8 *BEST_X, s8 *BEST_Y) {
  if (*STEPS >= 0 && no_stop_at(X, Y) == 0 && !AiMustKeepOffTile(X, Y) &&
      unit_at(X, Y) == 0 && MapObjectFind(&MAP_OBJECTS, (s8)X, (s8)Y, MAP_EVENT_ROCK) &&
      *STEPS < (*FEWEST)) {
    (*BEST_X) = (s8)X;
    (*BEST_Y) = (s8)Y;
    (*FEWEST) = distance_to(MAP, X, Y);
  }
}

static inline void stay_put(Map802D49F8 *MAP, Unit802BB9C4 *UNIT) {
  MapFillGrid(MAP, MAP_GRID_MOVE, -1);
  MapUseOwnGrid(MAP, MAP_GRID_MOVE);
  MAP->TAIL.DIST[UNIT->X + (UNIT->Y * 64)] = 0;
}

// goes to push a rock: the first of the listed places it can walk to, or without a list the nearest one. notes a failure
// when there is none
u8 AiPushListedRock(AiRoutePoint *PLACES, u8 MODE, void *ROW) {
  Map802D49F8 *MAP;
  s32 UNIT_X;
  Unit802BB9C4 *UNIT;
  s16 FEWEST;
  s8 BEST_X;
  s8 BEST_Y;
  s32 UNIT_Y;
  s8 MOVE;
  s32 X0;
  s32 Y0;
  s32 X1;
  s32 Y1;
  s32 Y;
  s32 X;
  s16 PLACE_X;
  s16 PLACE_Y;
  EvEntry80335B58 *ROCK;

  lbl_802F99A8.MODE = MODE;
  MAP = &lbl_802D49F8;
  UNIT = current_unit();
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    stay_put(MAP, UNIT);
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  FEWEST = 0x7FFF;
  if (PLACES != NULL) {
    for (; PORT_RD16(s16, PLACES->X) >= 0; PLACES++) {
      PLACE_X = PORT_RD16(s16, PLACES->X);
      PLACE_Y = PORT_RD16(s16, PLACES->Y);
      if (MapObjectFind(&MAP_OBJECTS, (s8)PLACE_X, (s8)PLACE_Y, MAP_EVENT_ROCK) && *steps_to(PLACE_X, PLACE_Y) >= 0) {
        BEST_X = (s8)PLACE_X;
        BEST_Y = (s8)PLACE_Y;
        FEWEST = distance_to(MAP, PLACE_X, PLACE_Y);
        break;
      }
    }
  } else {
    UNIT_X = UNIT->X;
    UNIT_Y = UNIT->Y;
    MOVE = UnitGetMove(UNIT);
    X0 = UNIT_X - MOVE;
    if (X0 < lbl_802D49F8.MIN_X) {
      X0 = lbl_802D49F8.MIN_X;
    }
    Y0 = UNIT_Y - MOVE;
    if (Y0 < lbl_802D49F8.MIN_Y) {
      Y0 = lbl_802D49F8.MIN_Y;
    }
    X1 = UNIT_X + MOVE;
    if (X1 > lbl_802D49F8.MAX_X - 1) {
      X1 = lbl_802D49F8.MAX_X - 1;
    }
    Y1 = UNIT_Y + MOVE;
    if (Y1 > lbl_802D49F8.MAX_Y - 1) {
      Y1 = lbl_802D49F8.MAX_Y - 1;
    }
    for (Y = Y0; Y <= Y1; Y++) {
      for (X = X0; X <= X1; X++) {
        take_if_nearer(&lbl_802D49F8.MOVE_STEPS[(s8)X + (s8)Y * 64], MAP, X, Y, &FEWEST, &BEST_X, &BEST_Y);
      }
    }
  }
  if (FEWEST != 0x7FFF) {
    ROCK = MapObjectFind(&MAP_OBJECTS, BEST_X, BEST_Y, MAP_EVENT_ROCK);

    push_rock(lbl_802F99A8.MODE, BEST_X, BEST_Y, ROCK->arg);
    lbl_803353C0.state[0] = AI_RESULT_NONE;
  } else {
    lbl_803353C0.state[0] = AI_RESULT_FAILED;
  }
  return (u8)lbl_803353C0.doneS;
}
