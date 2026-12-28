#include "m2c/m2c_prelude.h"
#if !defined(__MWERKS__) && defined(PORT_GAME_SDK)
PORT_C_BEGIN
void *memcpy(void *, const void *, PORT_SIZE_T);
void *memset(void *, int, PORT_SIZE_T);
PORT_C_END
#endif
#include "game/proto/unit_tst_skill.h"
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/army.h"
#include "game/proto/map_route.h"
#include "game/system/database_tables.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#pragma force_active off

/* tu file MapGetSideRise */
#pragma push
#pragma fp_contract off

static inline f32 corner_height(Map802D49F8 *MAP, s8 X, s8 Y, s32 CORNER) {
  return MAP->TAIL.UNIT_TILES[X + (Y << 6)].V[CORNER] * MAP->TAIL.SCALE;
}

#pragma force_active on
// how far the ground of a tile rises towards one of its sides
f32 MapGetSideRise(Map802D49F8 *MAP, s8 X, s8 Y, s32 STEP) {

  switch (STEP) {
  case STEP_UP:
    return (corner_height(MAP, X, Y, 0) + corner_height(MAP, X, Y, 1)) / 2.0f - (corner_height(MAP, X, Y, 2) + corner_height(MAP, X, Y, 3)) / 2.0f;
  case STEP_DOWN:
    return (corner_height(MAP, X, Y, 2) + corner_height(MAP, X, Y, 3)) / 2.0f - (corner_height(MAP, X, Y, 0) + corner_height(MAP, X, Y, 1)) / 2.0f;
  case STEP_LEFT:
    return (corner_height(MAP, X, Y, 0) + corner_height(MAP, X, Y, 2)) / 2.0f - (corner_height(MAP, X, Y, 1) + corner_height(MAP, X, Y, 3)) / 2.0f;
  case STEP_RIGHT:
    return (corner_height(MAP, X, Y, 1) + corner_height(MAP, X, Y, 3)) / 2.0f - (corner_height(MAP, X, Y, 0) + corner_height(MAP, X, Y, 2)) / 2.0f;
  default:
    return 0.0f;
  }
}
#pragma pop

/* tu file MapCanStepTo */
#pragma push
#pragma opt_propagation off

static inline s32 absolute(s32 VALUE) {
  return VALUE < 0 ? -VALUE : VALUE;
}
static inline u8 is_set(u16 FLAGS, u8 BIT) { return (FLAGS & BIT) ? 1 : 0; }
#pragma force_active on
// 1 when a unit on foot can go from a tile to one beside it
s32 MapCanStepTo(Map802D49F8 *MAP, s8 X1, s8 Y1, s8 X2, s8 Y2) {
  u8 STEP;
  u16 SIDES;

  if (absolute(X1 - X2) + absolute(Y1 - Y2) != 1) {
    return 0;
  }
  SIDES = MAP->SIDES[X1 + Y1 * 64];
  if (X1 < X2) {
    STEP = STEP_RIGHT;
  } else if (X1 > X2) {
    STEP = STEP_LEFT;
  } else if (Y1 < Y2) {
    STEP = STEP_DOWN;
  } else if (Y1 > Y2) {
    STEP = STEP_UP;
  } else {
    STEP = STEP_END;
  }
  return is_set(SIDES, STEP) != 0;
}
#pragma pop

/* tu file MapRevealAround */
#pragma push
#pragma force_active on
// the player sees every tile around a place
void MapRevealAround(Map802D49F8 *MAP, s8 CENTRE_X, s8 CENTRE_Y, s8 RADIUS) {
  s8 Y;
  s8 X;

  for (Y = 0; Y < MAP->H; Y++) {
    for (X = 0; X < MAP->W; X++) {
      if (absolute(X - CENTRE_X) + absolute(Y - CENTRE_Y) <= RADIUS) {
        MAP->SIGHT[(Y << 6) + X] = 1;
      }
    }
  }
}
#pragma pop

/* tu file MapAddToDistancesAround */
#pragma push
#pragma use_lmw_stmw on

static inline s32 ABS(s32 VALUE) {
  return VALUE < 0 ? -VALUE : VALUE;
}

static inline s32 INDEX(s8 VALUE) { return VALUE; }

#pragma force_active on
// adds VALUE to the distance grid around a place, on the tiles where a unit can stop
void MapAddToDistancesAround(Map802D49F8 *MAP, s8 X, s8 Y, s8 RADIUS, s16 VALUE) {
  s8 X0;
  s8 Y0;
  s8 X1;
  s8 Y1;
  s8 NEAR_Y;
  s8 NEAR_X;

  X0 = X - RADIUS;
  if (X0 < 0) {
    X0 = 0;
  }
  Y0 = Y - RADIUS;
  if (Y0 < 0) {
    Y0 = 0;
  }
  X1 = X + RADIUS;
  if (X1 > MAP->W - 1) {
    X1 = MAP->W - 1;
  }
  Y1 = Y + RADIUS;
  if (Y1 > MAP->H - 1) {
    Y1 = MAP->H - 1;
  }
  for (NEAR_Y = Y0; NEAR_Y <= Y1; NEAR_Y++) {
    for (NEAR_X = X0; NEAR_X <= X1; NEAR_X++) {
      if (ABS(NEAR_X - X) + ABS(NEAR_Y - Y) <= RADIUS && MAP->NO_STOP[INDEX(NEAR_X) + INDEX(NEAR_Y) * 64] == 0) {
        MAP->TAIL.DIST[INDEX(NEAR_X) + INDEX(NEAR_Y) * 64] = VALUE + MAP->TAIL.DIST[INDEX(NEAR_X) + INDEX(NEAR_Y) * 64];
      }
    }
  }
}
#pragma pop

/* tu file MapRouteStopAtHidden */
#pragma push
/* tu file MapRouteStopAtHidden */
#pragma push
#pragma force_active on
// follows a route up to something the player did not know of and cuts it off there. returns 0 when the way is free,
// HIDDEN_ENEMY with the last tile before the enemy where a unit can stop, or HIDDEN_PITFALL with the tile of the pitfall,
// which a flier passes
s32 MapRouteStopAtHidden(Map802D49F8 *MAP, s8 *AT_X, s8 *AT_Y, u8 FLIES, u8 *ROUTE) {
    s8 LAST_X;
    s8 LAST_Y;
    u8 *LAST_STEP;
    s8 X;
    s8 Y;

    if (ROUTE == NULL) {
        ROUTE = MAP->TAIL.PATH;
    }
    LAST_X = *AT_X;
    LAST_STEP = ROUTE;
    LAST_Y = *AT_Y;
    for (;;) {
        switch (*ROUTE++) {
        case STEP_LEFT:
            (*AT_X)--;
            break;
        case STEP_RIGHT:
            (*AT_X)++;
            break;
        case STEP_DOWN:
            (*AT_Y)++;
            break;
        case STEP_UP:
            (*AT_Y)--;
            break;
        case STEP_END:
            goto done;
        }
        Y = *AT_Y;
        X = *AT_X;
        if (MAP->HIDDEN[X + (Y << 6)] & HIDDEN_ENEMY) {
            goto blocked;
        }
        if ((MAP->HIDDEN[X + (Y << 6)] & HIDDEN_PITFALL) && FLIES == 0) {
            goto stop;
        }
        if (MAP->NO_STOP[X + (Y << 6)] == 0) {
            LAST_X = X;
            LAST_Y = Y;
            LAST_STEP = ROUTE;
        }
    }
done:
    return 0;
blocked:
    *AT_X = LAST_X;
    *AT_Y = LAST_Y;
    *LAST_STEP = STEP_END;
    return HIDDEN_ENEMY;
stop:
    // rule: bytes the next path opcode is the stop terminator
    *(LAST_STEP + 1) = STEP_END;
    return HIDDEN_PITFALL;
}
#pragma pop
#pragma pop

/* tu file MapRouteClear */
#pragma push
#pragma force_active on
// an empty route
u8 *MapRouteClear(u8 *MAP) {
  u8 *ROUTE = ((Map802D49F8 *)MAP)->TAIL.PATH;
  *ROUTE = STEP_END;
  return ROUTE;
}
#pragma pop

/* tu file MapRouteGet */
#pragma push
#pragma force_active on
// the last route
sptr MapRouteGet(sptr MAP) {
  return (sptr)((Map802D49F8 *)MAP)->TAIL.PATH;
}
#pragma pop

/* tu file MapRouteMakeTo */
#pragma push
typedef struct Map__7 Map__7;
typedef u8 *(*WORD_VIEW)(Map__7 *, u8 *, s32, s32, s32);

#pragma force_active on
// writes the way to a tile into the map's route, from the distances of the last search
u8 *MapRouteMakeTo(u8 *SELF, s32 X, s32 Y) {
  Map802D49F8 *MAP = (Map802D49F8 *)SELF;
  MAP->ROUTE_MADE = 1;
#ifdef __MWERKS__
  return ((WORD_VIEW)&MapRouteWrite)((Map__7 *)MAP, MAP->TAIL.PATH, X, Y, sizeof(MAP->TAIL.PATH));
#else
  return MapRouteWrite(MAP, MAP->TAIL.PATH, (s8)X, (s8)Y, sizeof(MAP->TAIL.PATH));
#endif
}
#pragma pop

/* tu file MapRouteWrite */
#pragma push
#pragma use_lmw_stmw on

PORT_C_BEGIN
extern u8 lbl_80375058[8];
PORT_C_END

// the steps that lead to a tile and the distances of the tiles they come from
typedef struct {
    u8 STEPS[4];
    u16 DISTANCES[4];
} PathFrame;

static inline void reverse(u8 *FIRST, u8 *LAST, u8 *TEMP) {
    if (FIRST != LAST) {
        while (FIRST < --LAST) {
            *TEMP = *FIRST;
            *FIRST++ = *LAST;
            *LAST = *TEMP;
        }
    }
}

#pragma force_active on
// writes the way to a tile as a list of steps. it goes back from the tile along the shortest distances, picks one at random
// where several are equal, and turns the list around at the end
u8 *MapRouteWrite(Map802D49F8 *MAP, u8 *ROUTE, s8 X, s8 Y, s32 SIZE) {
    PathFrame WAYS;
    u8 *START;
    u16 SHORTEST;
    u8 COUNT;
    u8 STEP;
    s32 i;
    u8 TEMP;

    START = ROUTE;
    while (MAP->TAIL.DIST[INDEX(X) + (INDEX(Y) << 6)] != 0) {
        if (MAP->TAIL.FLIES != 0) {
            i = (s8) (INDEX(X) + 1) + (INDEX(Y) << 6);
            WAYS.DISTANCES[0] = (MAP->SIDES[i] & (STEP_LEFT << 4)) ? 0xFFFF : (u16) MAP->TAIL.DIST[i];
            i = (s8) (INDEX(X) - 1) + (INDEX(Y) << 6);
            if (MAP->SIDES[i] & (STEP_RIGHT << 4)) {
                WAYS.DISTANCES[1] = 0xFFFF;
            } else {
                WAYS.DISTANCES[1] = MAP->TAIL.DIST[i];
            }
            i = INDEX(X) + ((s8) (INDEX(Y) + 1) << 6);
            if (MAP->SIDES[i] & (STEP_UP << 4)) {
                WAYS.DISTANCES[3] = 0xFFFF;
            } else {
                WAYS.DISTANCES[3] = MAP->TAIL.DIST[i];
            }
            i = INDEX(X) + ((s8) (INDEX(Y) - 1) << 6);
            if (MAP->SIDES[i] & (STEP_DOWN << 4)) {
                WAYS.DISTANCES[2] = 0xFFFF;
            } else {
                WAYS.DISTANCES[2] = MAP->TAIL.DIST[i];
            }
        } else {
            i = (s8) (INDEX(X) + 1) + (INDEX(Y) << 6);
            WAYS.DISTANCES[0] = (MAP->SIDES[i] & STEP_LEFT) ? (u16) MAP->TAIL.DIST[i] : 0xFFFF;
            i = (s8) (INDEX(X) - 1) + (INDEX(Y) << 6);
            if (MAP->SIDES[i] & STEP_RIGHT) {
                WAYS.DISTANCES[1] = MAP->TAIL.DIST[i];
            } else {
                WAYS.DISTANCES[1] = 0xFFFF;
            }
            i = INDEX(X) + ((s8) (INDEX(Y) + 1) << 6);
            if (MAP->SIDES[i] & STEP_UP) {
                WAYS.DISTANCES[3] = MAP->TAIL.DIST[i];
            } else {
                WAYS.DISTANCES[3] = 0xFFFF;
            }
            i = INDEX(X) + ((s8) (INDEX(Y) - 1) << 6);
            if (MAP->SIDES[i] & STEP_DOWN) {
                WAYS.DISTANCES[2] = MAP->TAIL.DIST[i];
            } else {
                WAYS.DISTANCES[2] = 0xFFFF;
            }
        }
        SHORTEST = 0xFFFF;
        COUNT = 0;
        for (i = 0; i < 4; i++) {
            if (SHORTEST > WAYS.DISTANCES[i]) {
                SHORTEST = WAYS.DISTANCES[i];
            }
        }
        for (i = 0; i < 4; i++) {
            if (SHORTEST == WAYS.DISTANCES[i]) {
                WAYS.STEPS[COUNT++] = lbl_80375058[i];
            }
        }
        switch (COUNT) {
        case 1:
            STEP = WAYS.STEPS[0];
            break;
        case 2:
        case 3:
        case 4:
            STEP = WAYS.STEPS[GetRnd(COUNT)];
            break;
        }
        *ROUTE++ = STEP;
        switch (STEP) {
        case STEP_LEFT:
            X++;
            break;
        case STEP_RIGHT:
            X--;
            break;
        case STEP_UP:
            Y++;
            break;
        case STEP_DOWN:
            Y--;
            break;
        }
    }
    reverse(START, ROUTE, &TEMP);
    *ROUTE = STEP_END;
    return START;
}
#pragma pop

/* tu file MapMarkWeaponRange */
#pragma push
// the flags of a side a weapon can't pass, and of one that is no hindrance to it
#define STOPS_WEAPON(STEP) ((STEP) * 0x1010)
#define LETS_WEAPON(STEP) ((STEP) * 0x101)

// a weapon goes on to the next tile: 1 for the tile, 1 more over a side that is closed to walkers, 2 more out of a door
static inline void spread_weapon(Map802D49F8 *MAP, s32 DX, s32 DY, u16 STOPPED, u16 OPEN, u8 STEP, u8 *FROM_Y, u32 *SIDES, s16 **DISTANCES, s32 *BYTE_OFFSET) {
  u8 X;
  s32 TO_X;
  s32 TO_Y;
  s32 FROM_INDEX;
  u16 COST;
  s32 TO_INDEX;

  X = (*FROM_Y = MAP->TAIL.CUR->Y, MAP->TAIL.CUR->UX);
  TO_X = X + DX;
  TO_Y = (*FROM_Y) + DY;
  FROM_INDEX = (s8)X + ((s8)(*FROM_Y) * 64);
  (*SIDES) = MAP->SIDES[FROM_INDEX];

  if (!((*SIDES) & STOPPED)) {
    *DISTANCES = MAP->TAIL.DIST;
    COST = (*DISTANCES)[FROM_INDEX] + 1;
    if (!((*SIDES) & OPEN)) {
      COST += 1;
    } else if (MAP->terrain[FROM_INDEX] == TERRAIN_DOOR) {
      COST += 2;
    }
    TO_INDEX = (s8)TO_X + ((s8)TO_Y * 64);
    *BYTE_OFFSET = (u32)TO_INDEX * 2;
    if (COST < (u16)*(s16 *)((u8 *)*DISTANCES + *BYTE_OFFSET) && COST <= MAP->TAIL.LIMIT) {
      MAP->TAIL.NEXT->UX = TO_X;
      MAP->TAIL.NEXT->Y = TO_Y;
      MAP->TAIL.NEXT->DIR = STEP;
      MAP->TAIL.NEXT->COST = COST;
      MAP->TAIL.NEXT++;
      MAP->TAIL.COUNT++;
      *(s16 *)((u8 *)MAP->TAIL.DIST + *BYTE_OFFSET) = COST;
      if (COST >= MAP->TAIL.MIN_RANGE) {
        MAP->REACH[TO_INDEX] = 1;
      }
    }
  }
}

// the same for a step to the side
static inline void spread_weapon_sideways(Map802D49F8 *MAP, s32 DX, s32 DY, u16 STOPPED, u16 OPEN, u8 STEP, u32 *SIDES, s16 **DISTANCES, s32 *BYTE_OFFSET) {
  Map802D49F8Ent *CURRENT;
  u8 X;
  s32 TO_Y;
  s32 FROM_INDEX;
  u8 FROM_Y;
  s32 TO_X;
  u16 COST;
  s32 TO_INDEX;

  FROM_Y = MAP->TAIL.CUR->Y;
  CURRENT = MAP->TAIL.CUR;
  X = CURRENT->UX;
  TO_X = X + DX;
  TO_Y = FROM_Y;
  TO_Y = TO_Y + DY;
  FROM_INDEX = (s8)X;
  FROM_INDEX = FROM_INDEX + ((s8)FROM_Y * 64);
  (*SIDES) = MAP->SIDES[FROM_INDEX];

  if (!((*SIDES) & STOPPED)) {
    *DISTANCES = MAP->TAIL.DIST;
    COST = (*DISTANCES)[FROM_INDEX] + 1;
    if (!((*SIDES) & OPEN)) {
      COST += 1;
    } else if (MAP->terrain[(s8)X + ((s8)FROM_Y * 64)] == TERRAIN_DOOR) {
      COST += 2;
    }
    TO_INDEX = (s8)TO_X + ((s8)TO_Y * 64);
    *BYTE_OFFSET = (u32)TO_INDEX * 2;
    if (COST < (u16)*(s16 *)((u8 *)*DISTANCES + *BYTE_OFFSET) && COST <= MAP->TAIL.LIMIT) {
      MAP->TAIL.NEXT->UX = TO_X;
      MAP->TAIL.NEXT->Y = TO_Y;
      MAP->TAIL.NEXT->DIR = STEP;
      MAP->TAIL.NEXT->COST = COST;
      MAP->TAIL.NEXT++;
      MAP->TAIL.COUNT++;
      *(s16 *)((u8 *)MAP->TAIL.DIST + *BYTE_OFFSET) = COST;
      if (COST >= MAP->TAIL.MIN_RANGE) {
        MAP->REACH[TO_INDEX] = 1;
      }
    }
  }
}

#pragma force_active on
// marks in the reach grid the tiles a weapon hits from a place. it spreads from tile to tile like a move, so walls and
// doors make the way longer, and tiles nearer than MIN_RANGE stay out
void MapMarkWeaponRange(Map802D49F8 *SELF, s8 X, s8 Y, u8 MIN_RANGE, u8 MAX_RANGE) {

  s8 FROM_X = X;
  Map802D49F8 *MAP = SELF;
  s8 FROM_Y = Y;
  u8 QUEUE_Y;
  u32 SIDES0;
  s16 * DISTANCES0;
  s32 OFFSET0;
  u32 SIDES1;
  s16 * DISTANCES1;
  s32 OFFSET1;
  u32 SIDES2;
  s16 * DISTANCES2;
  s32 OFFSET2;
  u32 SIDES3;
  s16 * DISTANCES3;
  s32 OFFSET3;
  u32 SIDES4;
  s16 * DISTANCES4;
  s32 OFFSET4;
  u32 SIDES5;
  s16 * DISTANCES5;
  s32 OFFSET5;
  u32 SIDES6;
  s16 * DISTANCES6;
  s32 OFFSET6;
  u32 SIDES7;
  s16 * DISTANCES7;
  s32 OFFSET7;
  u32 SIDES8;
  s16 * DISTANCES8;
  s32 OFFSET8;
  u32 SIDES9;
  s16 * DISTANCES9;
  s32 OFFSET9;
  u32 SIDES10;
  s16 * DISTANCES10;
  s32 OFFSET10;
  u32 SIDES11;
  s16 * DISTANCES11;
  s32 OFFSET11;
  u32 SIDES12;
  s16 * DISTANCES12;
  s32 OFFSET12;
  u32 SIDES13;
  s16 * DISTANCES13;
  s32 OFFSET13;
  u32 SIDES14;
  s16 * DISTANCES14;
  s32 OFFSET14;
  u32 SIDES15;
  s16 * DISTANCES15;
  s32 OFFSET15;

  MAP->TAIL.IDX = 0;
  MAP->TAIL.LIMIT = MAX_RANGE;
  MAP->TAIL.CUR = MAP->TAIL.BUF[0];
  MAP->TAIL.NEXT = MAP->TAIL.BUF[1];
  MAP->TAIL.MIN_RANGE = MIN_RANGE;
  MAP->TAIL.NEXT->UX = FROM_X;
  *(s8 *)&MAP->TAIL.NEXT->Y = FROM_Y;
  MAP->TAIL.NEXT->DIR = STEP_START;
  MAP->TAIL.NEXT->COST = 0;
  MAP->TAIL.NEXT++;
  MAP->TAIL.NEXT->DIR = STEP_END;
#ifdef __MWERKS__
  (*(void (*)(Map802D49F8 *MAP, u32 GRID, s32 VALUE))&MapFillGrid)(MAP, MAP_GRID_CURRENT, -1);
#else
  MapFillGrid(MAP, MAP_GRID_CURRENT, 0xFFFF);
#endif
  MAP->TAIL.DIST[FROM_X + (FROM_Y * 64)] = 0;
  for (;;) {
    // the queues change places, the search ends when the last round added nothing
    MAP->TAIL.NEXT = MAP->TAIL.BUF[MAP->TAIL.IDX];
    MAP->TAIL.IDX ^= 1;
    MAP->TAIL.CUR = MAP->TAIL.BUF[MAP->TAIL.IDX];
    MAP->TAIL.COUNT = 0;
    if (MAP->TAIL.CUR->DIR == STEP_END) {
      break;
    }
    while (MAP->TAIL.CUR->DIR != STEP_END) {
      switch (MAP->TAIL.CUR->DIR) {
      case STEP_START:
        spread_weapon(MAP, 0, -1, STOPS_WEAPON(STEP_UP), LETS_WEAPON(STEP_UP), STEP_UP, &QUEUE_Y, &SIDES0, &DISTANCES0, &OFFSET0);
        spread_weapon(MAP, 0, 1, STOPS_WEAPON(STEP_DOWN), LETS_WEAPON(STEP_DOWN), STEP_DOWN, &QUEUE_Y, &SIDES1, &DISTANCES1, &OFFSET1);
        spread_weapon_sideways(MAP, -1, 0, STOPS_WEAPON(STEP_LEFT), LETS_WEAPON(STEP_LEFT), STEP_LEFT, &SIDES2, &DISTANCES2, &OFFSET2);
        spread_weapon_sideways(MAP, 1, 0, STOPS_WEAPON(STEP_RIGHT), LETS_WEAPON(STEP_RIGHT), STEP_RIGHT, &SIDES3, &DISTANCES3, &OFFSET3);
        break;
      case STEP_UP:
        spread_weapon(MAP, 0, -1, STOPS_WEAPON(STEP_UP), LETS_WEAPON(STEP_UP), STEP_UP, &QUEUE_Y, &SIDES4, &DISTANCES4, &OFFSET4);
        spread_weapon_sideways(MAP, -1, 0, STOPS_WEAPON(STEP_LEFT), LETS_WEAPON(STEP_LEFT), STEP_LEFT, &SIDES5, &DISTANCES5, &OFFSET5);
        spread_weapon_sideways(MAP, 1, 0, STOPS_WEAPON(STEP_RIGHT), LETS_WEAPON(STEP_RIGHT), STEP_RIGHT, &SIDES6, &DISTANCES6, &OFFSET6);
        break;
      case STEP_DOWN:
        spread_weapon(MAP, 0, 1, STOPS_WEAPON(STEP_DOWN), LETS_WEAPON(STEP_DOWN), STEP_DOWN, &QUEUE_Y, &SIDES7, &DISTANCES7, &OFFSET7);
        spread_weapon_sideways(MAP, -1, 0, STOPS_WEAPON(STEP_LEFT), LETS_WEAPON(STEP_LEFT), STEP_LEFT, &SIDES8, &DISTANCES8, &OFFSET8);
        spread_weapon_sideways(MAP, 1, 0, STOPS_WEAPON(STEP_RIGHT), LETS_WEAPON(STEP_RIGHT), STEP_RIGHT, &SIDES9, &DISTANCES9, &OFFSET9);
        break;
      case STEP_LEFT:
        spread_weapon(MAP, 0, -1, STOPS_WEAPON(STEP_UP), LETS_WEAPON(STEP_UP), STEP_UP, &QUEUE_Y, &SIDES10, &DISTANCES10, &OFFSET10);
        spread_weapon(MAP, 0, 1, STOPS_WEAPON(STEP_DOWN), LETS_WEAPON(STEP_DOWN), STEP_DOWN, &QUEUE_Y, &SIDES11, &DISTANCES11, &OFFSET11);
        spread_weapon_sideways(MAP, -1, 0, STOPS_WEAPON(STEP_LEFT), LETS_WEAPON(STEP_LEFT), STEP_LEFT, &SIDES12, &DISTANCES12, &OFFSET12);
        break;
      case STEP_RIGHT:
        spread_weapon(MAP, 0, -1, STOPS_WEAPON(STEP_UP), LETS_WEAPON(STEP_UP), STEP_UP, &QUEUE_Y, &SIDES13, &DISTANCES13, &OFFSET13);
        spread_weapon(MAP, 0, 1, STOPS_WEAPON(STEP_DOWN), LETS_WEAPON(STEP_DOWN), STEP_DOWN, &QUEUE_Y, &SIDES14, &DISTANCES14, &OFFSET14);
        spread_weapon_sideways(MAP, 1, 0, STOPS_WEAPON(STEP_RIGHT), LETS_WEAPON(STEP_RIGHT), STEP_RIGHT, &SIDES15, &DISTANCES15, &OFFSET15);
        break;
      }
      MAP->TAIL.NEXT->DIR = STEP_END;
      MAP->TAIL.CUR++;
    }
  }
}
#pragma pop

/* tu file MapGetStepCost */
#pragma push
static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

#pragma force_active on
// what a step onto a tile costs in the search that is set up, 0x7FFE when a unit there blocks the way
s16 MapGetStepCost(Map802D49F8 *MAP, s8 X, s8 Y) {
  u8 *COLUMN = (u8 *)MAP + X;
  u8 ID;
  s16 COST;
  COST = MAP->TAIL.TERRAIN_COST_U[COLUMN[(Y * 64) + 0x100d]];
  ID = COLUMN[(Y * 64) + 0xd];
  if (ID != 0) {
    Unit802BB9C4 *UNIT = unit_by_id(ID);
    if (MAP->TAIL.BLOCKS[UNIT->GROUP->FACTION] != 0) return 0x7ffe;
  }
  return COST;
}
#pragma pop

/* tu file MapMeasureSteps */
#pragma push
static inline Unit802BB9C4 *unit_by_id__11(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

static inline s32 here(Map802D49F8 *MAP) {
  return (s8)MAP->TAIL.CUR->X + ((s8)MAP->TAIL.CUR->Y * 64);
}

static inline u16 sides_here(Map802D49F8 *MAP) {
  return MAP->SIDES[here(MAP)];
}

static inline s32 cost_here(Map802D49F8 *MAP) {
  return MAP->TAIL.DIST[here(MAP)];
}

static inline s32 neighbor_row(Map802D49F8 *MAP, s32 STEP_Y) {
  return MAP->TAIL.CUR->Y + STEP_Y;
}

// goes on to the next tile when nobody blocks it and this is the shortest way there so far
static inline void spread_move(Map802D49F8 *MAP, u8 STEP, s8 COLUMN, s32 ROW, s16 COST_SO_FAR, int TO_X, s32 TO_Y) {
  s32 TO_INDEX;
  u8 ID;
  u16 COST;
  ID = MAP->units[COLUMN + ROW];
  COST = MAP->TAIL.TERRAIN_COST_U[MAP->terrain[COLUMN + ROW]] + COST_SO_FAR;
  if (ID != 0 && MAP->TAIL.BLOCKS[unit_by_id__11(ID)->GROUP->FACTION] != 0) {
    return;
  }
  TO_INDEX = COLUMN + ROW;
  if (COST < (u16)MAP->TAIL.DIST[TO_INDEX] && COST <= MAP->TAIL.LIMIT) {
    MAP->TAIL.NEXT->X = TO_X;
    MAP->TAIL.NEXT->Y = TO_Y;
    MAP->TAIL.NEXT->DIR = STEP;
    MAP->TAIL.NEXT->COST = COST;
    MAP->TAIL.NEXT++;
    MAP->TAIL.COUNT++;
    MAP->TAIL.DIST[TO_INDEX] = COST;
  }
}

// the steps of a search, a macro each because the compiler keeps the values of each kind in its own place
#define VERTICAL(DX, DY, STEP) { \
  s8 UP_COLUMN; \
  s32 TO_Y; \
  FROM_X = MAP->TAIL.CUR->X; \
  TO_Y = neighbor_row(MAP, (DY)); \
  UP_COLUMN = FROM_X + (DX); \
  COST_SO_FAR = cost_here(MAP); \
  ROW = (s8)TO_Y * 64; \
  spread_move(MAP, (STEP), UP_COLUMN, ROW, COST_SO_FAR, FROM_X + (DX), TO_Y); \
}

#define DOWNWARD(DX, DY, STEP) { \
  s32 TO_Y; \
  FROM_X = MAP->TAIL.CUR->X; \
  TO_Y = neighbor_row(MAP, (DY)); \
  COLUMN = (s8)(FROM_X + (DX)); \
  COST_SO_FAR = MAP->TAIL.DIST[here(MAP)]; \
  ROW = (s8)TO_Y * 64; \
  spread_move(MAP, (STEP), COLUMN, ROW, COST_SO_FAR, FROM_X + (DX), TO_Y); \
}

#define HORIZONTAL(DX, DY, STEP) { \
  s32 TO_Y; \
  int TO_X; \
  FROM_X = MAP->TAIL.CUR->X; \
  SIDE_COLUMN = FROM_X + (DX); \
  TO_X = FROM_X + (DX); \
  TO_Y = neighbor_row(MAP, (DY)); \
  COST_SO_FAR = MAP->TAIL.DIST[here(MAP)]; \
  ROW = (s8)TO_Y * 64; \
  spread_move(MAP, (STEP), SIDE_COLUMN, ROW, COST_SO_FAR, TO_X, TO_Y); \
}

#pragma use_lmw_stmw on
#pragma force_active on
// the steps from a place to every tile within LIMIT, into the grid TAIL.DIST points to. the terrain costs, who blocks the
// way and whether the mover flies have to be set up first (MapSetClassCosts, MapSetBlockingArmies)
void MapMeasureSteps(Map802D49F8 *MAP, s8 START_X, s8 START_Y, u16 LIMIT, u8 FLIES_THROUGH, u8 WALKS_THROUGH) {

  s8 SIDE_COLUMN;
  u16 SIDES;
  Map802D49F8Ent *SECOND;
  s32 COLUMN;
  u8 FROM_X;
  s32 ROW;
  s16 COST_SO_FAR;

  MAP->TAIL.IDX = 0;
  MAP->TAIL.LIMIT = LIMIT;
  SECOND = MAP->TAIL.BUF[1];
  MAP->TAIL.CUR = MAP->TAIL.BUF[0];
  MAP->TAIL.NEXT = SECOND;
  MAP->TAIL.NEXT->X = START_X;
  MAP->TAIL.NEXT->Y = START_Y;
  MAP->TAIL.NEXT->DIR = STEP_START;
  MAP->TAIL.NEXT->COST = 0;
  MAP->TAIL.NEXT++;
  MAP->TAIL.NEXT->DIR = STEP_END;
  (*(void (*)(Map802D49F8 *SELF, u32 GRID, s32 VALUE))&MapFillGrid)(MAP, MAP_GRID_CURRENT, -1);
  MAP->ROUTE_MADE = 0;
  MAP->TAIL.DIST[START_X + (START_Y * 64)] = 0;
  if (!WALKS_THROUGH || !FLIES_THROUGH) {
    MAP->TAIL.PASSES = 0;
    if (WALKS_THROUGH) {
      MAP->TAIL.PASSES |= 1;
    }
    if (FLIES_THROUGH) {
      MAP->TAIL.PASSES |= 2;
    }
  }
  for (;;) {
    MAP->TAIL.NEXT = MAP->TAIL.BUF[MAP->TAIL.IDX];
    MAP->TAIL.IDX ^= 1;
    MAP->TAIL.CUR = MAP->TAIL.BUF[MAP->TAIL.IDX];
    MAP->TAIL.COUNT = 0;
    if (MAP->TAIL.CUR->DIR == STEP_END) {
      break;
    }
    while (MAP->TAIL.CUR->DIR != STEP_END) {
      SIDES = sides_here(MAP);
      // a flier passes every side that is not closed to it
      if (MAP->TAIL.FLIES) {
        SIDES = (u16)(SIDES ^ 0xF0) >> 4;
      }
      // no step goes straight back
      switch (MAP->TAIL.CUR->DIR) {
      case STEP_START:
        if (SIDES & STEP_UP) VERTICAL(0, -1, STEP_UP);
        if (SIDES & STEP_DOWN) DOWNWARD(0, 1, STEP_DOWN);
        if (SIDES & STEP_LEFT) HORIZONTAL(-1, 0, STEP_LEFT);
        if (SIDES & STEP_RIGHT) HORIZONTAL(1, 0, STEP_RIGHT);
        break;
      case STEP_UP:
        if (SIDES & STEP_UP) VERTICAL(0, -1, STEP_UP);
        if (SIDES & STEP_LEFT) HORIZONTAL(-1, 0, STEP_LEFT);
        if (SIDES & STEP_RIGHT) HORIZONTAL(1, 0, STEP_RIGHT);
        break;
      case STEP_DOWN:
        if (SIDES & STEP_DOWN) VERTICAL(0, 1, STEP_DOWN);
        if (SIDES & STEP_LEFT) HORIZONTAL(-1, 0, STEP_LEFT);
        if (SIDES & STEP_RIGHT) HORIZONTAL(1, 0, STEP_RIGHT);
        break;
      case STEP_LEFT:
        if (SIDES & STEP_UP) VERTICAL(0, -1, STEP_UP);
        if (SIDES & STEP_DOWN) DOWNWARD(0, 1, STEP_DOWN);
        if (SIDES & STEP_LEFT) HORIZONTAL(-1, 0, STEP_LEFT);
        break;
      case STEP_RIGHT:
        if (SIDES & STEP_UP) VERTICAL(0, -1, STEP_UP);
        if (SIDES & STEP_DOWN) DOWNWARD(0, 1, STEP_DOWN);
        if (SIDES & STEP_RIGHT) HORIZONTAL(1, 0, STEP_RIGHT);
        break;
      }
      MAP->TAIL.NEXT->DIR = STEP_END;
      MAP->TAIL.CUR++;
    }
  }
}
#pragma pop

/* tu file MapSetBlockingArmies */
#pragma push
#pragma force_active on
// the armies that block the way for one: its enemies, and nobody without an army
void MapSetBlockingArmies(Map802D49F8 *MAP, Unit802BB9C4Group *ARMY) {
  if (ARMY == NULL) {
    MAP->TAIL.BLOCKS[FACTION_PLAYER] = 0;
    MAP->TAIL.BLOCKS[FACTION_ENEMY] = 0;
    MAP->TAIL.BLOCKS[FACTION_THIRD] = 0;
    MAP->TAIL.BLOCKS[FACTION_BROTHER] = 0;
    return;
  }
  switch (ARMY->FACTION) {
  case FACTION_PLAYER:
  case FACTION_THIRD:
  case FACTION_BROTHER:
    MAP->TAIL.BLOCKS[FACTION_PLAYER] = 0;
    MAP->TAIL.BLOCKS[FACTION_ENEMY] = 1;
    MAP->TAIL.BLOCKS[FACTION_THIRD] = 0;
    MAP->TAIL.BLOCKS[FACTION_BROTHER] = 0;
    break;
  case FACTION_ENEMY:
    MAP->TAIL.BLOCKS[FACTION_PLAYER] = 1;
    MAP->TAIL.BLOCKS[FACTION_ENEMY] = 0;
    MAP->TAIL.BLOCKS[FACTION_THIRD] = 1;
    MAP->TAIL.BLOCKS[FACTION_BROTHER] = 1;
    break;
  }
}
#pragma pop

/* tu file MapSetTerrainCost */
#pragma push
#pragma force_active on
// changes what one terrain costs, below 0 nothing gets over it
void MapSetTerrainCost(Map802D49F8 *MAP, s32 TERRAIN, s8 COST) {
  MAP->TAIL.TERRAIN_COST[TERRAIN] = COST;
  if (COST < 0) {
    MAP->TAIL.TERRAIN_COST[TERRAIN] = 0x7ffe;
  }
}
#pragma pop

/* tu file MapSetClassCosts */
#pragma push
// a row of TerrainData. its stats go on with a cost for each kind of movement, below 0 where that can't go
typedef struct {
  u8 pad[8];
  PORT_BP32(s8) STATS;
} Ent__14;

static inline s16 terrain_cost(Ent__14 *TERRAIN, Unit802BB9C4Class *JOB) {
  s16 RESULT = 0x7FFF;
  s8 COST = PORT_BPTR(s8, TERRAIN->STATS)[JOB->MOVE_TYPE + 8];
  if (COST >= 0) RESULT = COST;
  return RESULT;
}

#pragma force_active on
// sets up what each terrain costs a class. without a class every tile costs 1, as for a flier
void MapSetClassCosts(Map802D49F8 *MAP, Unit802BB9C4Class *JOB) {
  Ent__14 *TERRAIN;
  u32 i;

  TERRAIN = (Ent__14 *)TerrainGet(0);
  if (JOB == NULL) {
    for (i = 1; (s32)i < TERRAIN_ROWS; i++) {
      MAP->TAIL.TERRAIN_COST[i] = 1;
    }
    MAP->TAIL.TERRAIN_COST[0] = 0x7FFF;
    MAP->TAIL.FLIES = 1;
    return;
  }
  for (i = 0; i < TERRAIN_ROWS; i++) {
    MAP->TAIL.TERRAIN_COST[i] = terrain_cost(&TERRAIN[i], JOB);
  }
  MAP->TAIL.FLIES = UnitTstSkill(JOB->SKILL_BYTES, SID_FLY) != 0;
}
#pragma pop

/* tu file MapUpdateUnits */
#pragma push
// abs is a macro, an inline would compile to the branchless form
#pragma cplusplus on
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"
#pragma force_active off

extern "C" {
#include "game/map/map_look.h"

static inline Unit802BB9C4 *unit_by_id__15(u8 ID) {
    return ID ? &lbl_802BB9C4[ID - 1] : (Unit802BB9C4 *) 0;
}

static inline u8 has_fog(void) {
    return (lbl_80375529 == 1 || lbl_80375529 == 2) ? 1 : 0;
}

static inline u8 in_sight(Map802D49F8 *MAP, s32 X, s32 Y) {
    return MAP->SIGHT[X + (Y << 6)];
}
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

extern "C" {
static inline void light_up(Map802D49F8 *MAP, s8 CENTRE_X, s8 CENTRE_Y, s8 RADIUS) {
    s8 Y;
    s8 X;

    for (Y = 0; Y < MAP->H; Y++) {
        for (X = 0; X < MAP->W; X++) {
            if (ABS(X - CENTRE_X) + ABS(Y - CENTRE_Y) <= RADIUS) {
                MAP->SIGHT[(Y << 6) + X] = 1;
            }
        }
    }
}

#pragma push
#pragma force_active on
// draws up the map after every change: what the player sees, where the units stand and what stays hidden. in the fog an
// enemy out of sight is taken off the unit grid, but not in the enemy's own phase, where it still blocks the way
void MapUpdateUnits(Map802D49F8 *MAP) {

    u8 FRIENDS[8];
    u8 ENEMIES[8];
    u8 ENEMIES_ACTING[8];
    s32 i;
    u32 ID;
    Unit802BB9C4 *UNIT;
    bool FOG;

    FOG = has_fog();
    MapFillGrid(MAP, MAP_GRID_UNITS, 0);
    MapFillGrid(MAP, MAP_GRID_SIGHT, !FOG);
    MapFillGrid(MAP, MAP_GRID_HIDDEN, 0);
    FactionMaskSet(1, 0, 1, 1, 0, 0, 0, 0, FRIENDS);
    for (i = 0x9F; i >= 1; i--) {
        UNIT = unit_by_id__15(i);
        if (UNIT->PERSON != NULL && FRIENDS[UNIT->GROUP->FACTION] && !(UNIT->FLAGS & (UNIT_BEATEN | UNIT_OFF_MAP | UNIT_IN_FOG | UNIT_CARRIED))) {
            MAP->units[UNIT->X + (UNIT->Y << 6)] = UNIT->ID;
            light_up(MAP, UNIT->X, UNIT->Y, UnitGetSight(UNIT));
        }
    }
    if (lbl_8033A708.PHASE != FACTION_ENEMY) {
        FactionMaskSet(0, 1, 0, 0, 0, 0, 0, 0, ENEMIES);
        for (ID = 0x9F; ID != 0; ID--) {
            UNIT = unit_by_id__15(ID);
            if (UNIT->PERSON != NULL && ENEMIES[UNIT->GROUP->FACTION] && !(UNIT->FLAGS & (UNIT_BEATEN | UNIT_OFF_MAP | UNIT_CARRIED))) {
                if (in_sight(MAP, UNIT->X, UNIT->Y)) {
                    MAP->units[UNIT->X + (UNIT->Y << 6)] = UNIT->ID;
                    if (UNIT->FLAGS & UNIT_IN_FOG) {
                        UNIT->FLAGS &= ~UNIT_IN_FOG;
                        UNIT->FLAGS |= UNIT_SIGHT_CHANGED;
                    }
                } else {
                    MAP->HIDDEN[UNIT->X + (UNIT->Y << 6)] |= HIDDEN_ENEMY;
                    if (!(UNIT->FLAGS & UNIT_IN_FOG)) {
                        UNIT->FLAGS |= UNIT_SIGHT_CHANGED | UNIT_IN_FOG;
                    }
                }
            }
        }
    } else {
        FactionMaskSet(0, 1, 0, 0, 0, 0, 0, 0, ENEMIES_ACTING);
        for (ID = 0x9F; ID != 0; ID--) {
            UNIT = unit_by_id__15(ID);
            if (UNIT->PERSON != NULL && ENEMIES_ACTING[UNIT->GROUP->FACTION] && !(UNIT->FLAGS & UNIT_CARRIED)) {
                if (in_sight(MAP, UNIT->X, UNIT->Y)) {
                    UNIT->FLAGS &= ~UNIT_IN_FOG;
                } else {
                    UNIT->FLAGS |= UNIT_IN_FOG;
                }
                MAP->units[UNIT->X + (UNIT->Y << 6)] = UNIT->ID;
            }
        }
    }
    MapObjectsMark();
    MapUpdateThreat(MAP);
}
#pragma pop
}
#pragma pop

/* tu file MapFillGrid */
#pragma push
static inline void fill8(void *GRID, u8 VALUE, u32 SIZE) {
  u32 PATTERN = VALUE;
  PATTERN += ((u32)VALUE << 24) + ((u32)VALUE << 16) + ((u32)VALUE << 8);
  MemFillWords2(GRID, PATTERN, SIZE);
}

static inline void fill16(void *GRID, u16 VALUE, u32 SIZE) {
  u32 PATTERN = VALUE;
  PATTERN += VALUE * 0x10000u;
  MemFillWords2(GRID, PATTERN, SIZE);
}

#pragma force_active on
#ifdef __MWERKS__
// fills one grid of the map with a value. the two distance grids get it in the row before the first one as well
void MapFillGrid(Map802D49F8 *MAP, u32 GRID, u16 VALUE) {
  extern u32 MapGridFillWord(u16 v);
  switch (GRID) {
  case MAP_GRID_UNITS:
    fill8(MAP->units, VALUE, 0x1000);
    break;
  case MAP_GRID_TERRAIN:
    fill8(MAP->terrain, VALUE, 0x1000);
    break;
  case MAP_GRID_SIGHT:
    fill8(MAP->SIGHT, VALUE, 0x1000);
    break;
  case MAP_GRID_HIDDEN:
    fill8(MAP->HIDDEN, VALUE, 0x1000);
    break;
  case MAP_GRID_MOVE:
    fill16(MAP->PAD_608E, VALUE, 0x2080);
    break;
  case MAP_GRID_COST:
    fill16(MAP->PAD_810E, VALUE, 0x2080);
    break;
  case MAP_GRID_CURRENT:
    if (MAP->TAIL.DIST == MAP->MOVE_STEPS) {
      MemFillWords2(MAP->PAD_608E, MapGridFillWord(VALUE), 0x2080);
    } else if (MAP->TAIL.DIST == MAP->PATH_STEPS) {
      MemFillWords2(MAP->PAD_810E, MapGridFillWord(VALUE), 0x2080);
    } else {
      fill16(MAP->TAIL.DIST, VALUE, 0x2000);
    }
    break;
  case MAP_GRID_DANGER:
    fill16(MAP->danger, VALUE, 0x2000);
    break;
  case MAP_GRID_REACH:
    fill16(MAP->REACH, VALUE, 0x2000);
    break;
  case MAP_GRID_THREAT:
    fill16(MAP->TAIL.THREAT, VALUE, 0x2000);
    break;
  }
}
#else
static void fill_halfwords(void *STORAGE, u16 VALUE, u32 COUNT) {
  u8 *BYTES = (u8 *)STORAGE;
  for (u32 i = 0; i < COUNT; ++i) {
    memcpy(BYTES + i * sizeof(VALUE), &VALUE, sizeof(VALUE));
  }
}

void MapFillGrid(Map802D49F8 *MAP, u32 GRID, u16 VALUE) {
  switch (GRID) {
    case MAP_GRID_UNITS:
      memset(MAP->units, (u8)VALUE, sizeof(MAP->units));
      break;
    case MAP_GRID_TERRAIN:
      memset(MAP->terrain, (u8)VALUE, sizeof(MAP->terrain));
      break;
    case MAP_GRID_SIGHT:
      memset(MAP->SIGHT, (u8)VALUE, sizeof(MAP->SIGHT));
      break;
    case MAP_GRID_HIDDEN:
      memset(MAP->HIDDEN, (u8)VALUE, sizeof(MAP->HIDDEN));
      break;
    case MAP_GRID_MOVE:
      fill_halfwords((u8 *)MAP + PORT_OFFSET(Map802D49F8, PAD_608E), VALUE,
        (sizeof(MAP->PAD_608E) + sizeof(MAP->MOVE_STEPS)) / 2);
      break;
    case MAP_GRID_COST:
      fill_halfwords((u8 *)MAP + PORT_OFFSET(Map802D49F8, PAD_810E), VALUE,
        (sizeof(MAP->PAD_810E) + sizeof(MAP->PATH_STEPS)) / 2);
      break;
    case MAP_GRID_DANGER:
      fill_halfwords(MAP->danger, VALUE, 64 * 64);
      break;
    case MAP_GRID_REACH:
      fill_halfwords(MAP->REACH, VALUE, 64 * 64);
      break;
    case MAP_GRID_THREAT:
      fill_halfwords(MAP->TAIL.THREAT, VALUE, 64 * 64);
      break;
    case MAP_GRID_CURRENT:
      if (MAP->TAIL.DIST == MAP->MOVE_STEPS) {
        MapFillGrid(MAP, MAP_GRID_MOVE, VALUE);
      } else if (MAP->TAIL.DIST == MAP->PATH_STEPS) {
        MapFillGrid(MAP, MAP_GRID_COST, VALUE);
      } else if (MAP->TAIL.DIST != NULL) {
        fill_halfwords(MAP->TAIL.DIST, VALUE, 64 * 64);
      }
      break;
  }
}
#endif
#pragma pop

/* tu file MapGridFillWord */
/* tu file MapGetDistanceGridSize */
/* tu file MapUseDistanceGrid */
/* tu file MapUseOwnGrid */
/* tu file MapGetCursorCornerHeight */
/* tu file MapGetCursorHeight */
/* tu file MapGetCornerHeight */
/* tu file MapGetHeight */
/* tu file MapCloseSteepSides */
#pragma push
#pragma force_active on

/* tu file MapGridFillWord */
#pragma push
// a word with the same halfword twice, to fill two at once
u32 MapGridFillWord(u16 VALUE) {
  u32 PATTERN;
  PATTERN = VALUE;
  PATTERN += VALUE << 16;
  return PATTERN;
}
#pragma pop

/* tu file MapGetDistanceGridSize */
#pragma push
// the bytes a distance grid takes
s32 MapGetDistanceGridSize(void *MAP) {
    return 0x2000;
}
#pragma pop

/* tu file MapUseDistanceGrid */
#pragma push
// the searches write into a grid of the caller
void MapUseDistanceGrid(Map802D49F8 *MAP, s16 *DISTANCE) {
  MAP->TAIL.DIST = DISTANCE;
}
#pragma pop

/* tu file MapUseOwnGrid */
#pragma push
// the searches write into one of the map's own grids
void MapUseOwnGrid(Map802D49F8 *MAP, s32 GRID) {
  switch (GRID) {
    case MAP_GRID_MOVE:
      MAP->TAIL.DIST = MAP->MOVE_STEPS;
      break;
    case MAP_GRID_COST:
      MAP->TAIL.DIST = MAP->PATH_STEPS;
      break;
  }
}
#pragma pop

/* tu file MapGetCursorCornerHeight */
#pragma push
// the height of a corner of a tile, as the cursor lies on it
f32 MapGetCursorCornerHeight(Map802D49F8 *MAP, s8 X, s8 Y, u8 CORNER) {
  return MAP->TAIL.CURSOR_HEIGHT[(X + (Y << 6)) * 4 + CORNER] * MAP->TAIL.SCALE;
}
#pragma pop

/* tu file MapGetCursorHeight */
#pragma push
#include "game/vec3.h"
#ifdef PORT_GAME_SDK
void PSVECCrossProduct(const Vec *a, const Vec *b, Vec *axb);
#endif

#include "game/map/terrain_vectors.h"

// an edge of the ground with its real height
static inline Vec edge_to(const Vec *SOURCE, f32 HEIGHT, f32 BASE) {
    Vec EDGE = *SOURCE;
    EDGE.z = HEIGHT - BASE;
    return EDGE;
}

// the height of the ground the cursor lies on, at any place. a tile is two triangles, each a plane through three of its
// corners
f32 MapGetCursorHeight(Map802D49F8 *MAP, f32 AT_X, f32 AT_Y) {
    s32 X = AT_X;
    s32 Y = AT_Y;
    const TerrainVectors80271A78 *EDGES = &lbl_80271A78;
    f32 SCALE;
    f32 BASE;
    Vec FAR_EDGE;
    Vec FAR_EDGE2;
    Vec NEAR_EDGE;
    Vec NEAR_EDGE2;
    f32 PLANE;

    if (AT_Y + (AT_X - (s8) X) - (s8) Y > (1.0f)) {
        SCALE = MAP->TAIL.SCALE;
        BASE = MAP->TAIL.CURSOR_TILES[(s8) X + ((s8) Y * 64)].V[3] * SCALE;
        FAR_EDGE = edge_to(&EDGES->a1, MAP->TAIL.CURSOR_TILES[(s8) X + ((s8) Y * 64)].V[2] * SCALE, BASE);
        FAR_EDGE2 = edge_to(&EDGES->b1, MAP->TAIL.CURSOR_TILES[(s8) X + ((s8) Y * 64)].V[1] * SCALE, BASE);
        PSVECCrossProduct(&FAR_EDGE, &FAR_EDGE2, &FAR_EDGE);
        PLANE = -(FAR_EDGE.x * ((s8) X + 1) + FAR_EDGE.y * ((s8) Y + 1) + FAR_EDGE.z * BASE);
        return -(PLANE + (FAR_EDGE.x * AT_X + FAR_EDGE.y * AT_Y)) / FAR_EDGE.z;
    }
    SCALE = MAP->TAIL.SCALE;
    BASE = MAP->TAIL.CURSOR_TILES[(s8) X + ((s8) Y * 64)].V[0] * SCALE;
    NEAR_EDGE = edge_to(&EDGES->a2, MAP->TAIL.CURSOR_TILES[(s8) X + ((s8) Y * 64)].V[1] * SCALE, BASE);
    NEAR_EDGE2 = edge_to(&EDGES->b2, MAP->TAIL.CURSOR_TILES[(s8) X + ((s8) Y * 64)].V[2] * SCALE, BASE);
    PSVECCrossProduct(&NEAR_EDGE, &NEAR_EDGE2, &NEAR_EDGE);
    PLANE = -(NEAR_EDGE.x * (s8) X + NEAR_EDGE.y * (s8) Y + NEAR_EDGE.z * BASE);
    return -(PLANE + (NEAR_EDGE.x * AT_X + NEAR_EDGE.y * AT_Y)) / NEAR_EDGE.z;
}
#pragma pop

/* tu file MapGetCornerHeight */
#pragma push
// the height of a corner of a tile, as units stand on it
f32 MapGetCornerHeight(Map802D49F8 *MAP, s8 X, s8 Y, u8 CORNER) {
  return MAP->TAIL.UNIT_HEIGHT[CORNER + (X + Y * 64) * 4] * MAP->TAIL.SCALE;
}
#pragma pop

/* tu file MapGetHeight */
#pragma push
// the height of the ground units stand on, at any place. see MapGetCursorHeight
f32 MapGetHeight(Map802D49F8 *MAP, f32 AT_X, f32 AT_Y) {
    s32 X = AT_X;
    s32 Y = AT_Y;
    const TerrainVectors80271A78 *EDGES = &lbl_80271A78;
    f32 SCALE;
    f32 BASE;
    Vec FAR_EDGE;
    Vec FAR_EDGE2;
    Vec NEAR_EDGE;
    Vec NEAR_EDGE2;
    f32 PLANE;

    if (AT_Y + (AT_X - (s8) X) - (s8) Y > (1.0f)) {
        BASE = MAP->TAIL.UNIT_TILES[(s8) X + ((s8) Y * 64)].V[3] * (SCALE = MAP->TAIL.SCALE);
        FAR_EDGE = edge_to(&EDGES->c1, MAP->TAIL.UNIT_TILES[(s8) X + ((s8) Y * 64)].V[2] * SCALE, BASE);
        FAR_EDGE2 = edge_to(&EDGES->d1, MAP->TAIL.UNIT_TILES[(s8) X + ((s8) Y * 64)].V[1] * SCALE, BASE);
        PSVECCrossProduct(&FAR_EDGE, &FAR_EDGE2, &FAR_EDGE);
        PLANE = -(FAR_EDGE.x * ((s8) X + 1) + FAR_EDGE.y * ((s8) Y + 1) + FAR_EDGE.z * BASE);
        return -(PLANE + (FAR_EDGE.x * AT_X + FAR_EDGE.y * AT_Y)) / FAR_EDGE.z;
    }
    BASE = MAP->TAIL.UNIT_TILES[(s8) X + ((s8) Y * 64)].V[0] * (SCALE = MAP->TAIL.SCALE);
    NEAR_EDGE = edge_to(&EDGES->c2, MAP->TAIL.UNIT_TILES[(s8) X + ((s8) Y * 64)].V[1] * SCALE, BASE);
    NEAR_EDGE2 = edge_to(&EDGES->d2, MAP->TAIL.UNIT_TILES[(s8) X + ((s8) Y * 64)].V[2] * SCALE, BASE);
    PSVECCrossProduct(&NEAR_EDGE, &NEAR_EDGE2, &NEAR_EDGE);
    PLANE = -(NEAR_EDGE.x * (s8) X + NEAR_EDGE.y * (s8) Y + NEAR_EDGE.z * BASE);
    return -(PLANE + (NEAR_EDGE.x * AT_X + NEAR_EDGE.y * AT_Y)) / NEAR_EDGE.z;
}
#pragma pop

/* tu file MapCloseSteepSides */
#pragma push
#pragma use_lmw_stmw on

// closes the sides of tiles that don't meet at the same height. two corners may be up to 0.2 apart
void MapCloseSteepSides(Map802D49F8 *MAP) {
  u16 *CELL;
  u16 SIDES;
  s32 Y;
  Map802D49F8Tile *TILE;
  Map802D49F8Tile *UP;
  Map802D49F8Tile *DOWN;
  Map802D49F8Tile *LEFT;
  Map802D49F8Tile *RIGHT;
  s32 X;
  f32 DROP;

  for (Y = 0; Y < lbl_802D49F8.H; Y++) {
    TILE = &MAP->TAIL.UNIT_TILES[Y * 64];
    UP = TILE - 64;
    DOWN = TILE + 64;
    LEFT = TILE - 1;
    RIGHT = TILE + 1;
    for (X = 0; X < lbl_802D49F8.W; X++, TILE++, UP++, DOWN++, LEFT++, RIGHT++) {
      CELL = &lbl_802D49F8.SIDES[(s8) X + ((s8) Y * 64)];
      SIDES = *CELL;
      if (SIDES & STEP_UP) {
        f32 SCALE = MAP->TAIL.SCALE;
        DROP = SCALE * (f32) (TILE->V[0] - UP->V[2]);
        if (!(DROP * DROP < 0.0400000028312206268310546875f)) {
          goto close_up;
        }
        DROP = SCALE * (f32) (TILE->V[1] - UP->V[3]);
        if (!(DROP * DROP < 0.0400000028312206268310546875f)) {
        close_up:
          SIDES &= ~STEP_UP;
        }
      }
      if (SIDES & STEP_DOWN) {
        f32 SCALE = MAP->TAIL.SCALE;
        DROP = SCALE * (f32) (TILE->V[2] - DOWN->V[0]);
        if (!(DROP * DROP < 0.0400000028312206268310546875f)) {
          goto close_down;
        }
        DROP = SCALE * (f32) (TILE->V[3] - DOWN->V[1]);
        if (!(DROP * DROP < 0.0400000028312206268310546875f)) {
        close_down:
          SIDES &= ~STEP_DOWN;
        }
      }
      if (SIDES & STEP_LEFT) {
        f32 SCALE = MAP->TAIL.SCALE;
        DROP = SCALE * (f32) (TILE->V[0] - LEFT->V[1]);
        if (!(DROP * DROP < 0.0400000028312206268310546875f)) {
          goto close_left;
        }
        DROP = SCALE * (f32) (TILE->V[2] - LEFT->V[3]);
        if (!(DROP * DROP < 0.0400000028312206268310546875f)) {
        close_left:
          SIDES &= 0xFFFF & ~STEP_LEFT;
        }
      }
      if (SIDES & STEP_RIGHT) {
        f32 SCALE = MAP->TAIL.SCALE;
        DROP = SCALE * (f32) (TILE->V[1] - RIGHT->V[0]);
        if (!(DROP * DROP < 0.0400000028312206268310546875f)) {
          goto close_right;
        }
        DROP = SCALE * (f32) (TILE->V[3] - RIGHT->V[2]);
        if (!(DROP * DROP < 0.0400000028312206268310546875f)) {
        close_right:
          SIDES &= ~STEP_RIGHT;
        }
      }
      *CELL = SIDES;
    }
  }
}
#pragma pop
#pragma pop
