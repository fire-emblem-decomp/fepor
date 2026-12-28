#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#include "game/ai/steal_target_predicate.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_object_find.h"
#include "game/proto/unit_functions.h"
#include "game/map/map_grids.h"
#include "game/map/mind_record.h"
#include "game/map/target_list.h"
#include "game/ai/ai_state.h"
#include "game/map/map_objects_list.h"
#pragma use_lmw_stmw on
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/kouho_selector.h"
#pragma cplusplus on
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#ifndef __MWERKS__
#include "game/map/visitor.h"
#include "game/ai/ai_rock_visitor.h"
#endif
extern "C" {

#ifdef __MWERKS__
typedef struct Visitor {
  void *VT;
  StealTargetPredicate CALLBACK;
} Visitor;
typedef Visitor RangeVisitor;
#else
struct RangeVisitor : Visitor {
  Cb80298698 STATE;
  void visit(void *TARGET) override {
    AiRockVisitUnit(&STATE, static_cast<u8 *>(TARGET));
  }
};
#endif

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
#ifdef __MWERKS__
EvEntry80335B58 *MapObjectFind(void *LIST, s8 X, s8 Y, u8 TYPE);
#endif

void AiMarkPath(s32 ARG0, s32 ARG1, void *ARG2, s32 ARG3, u16 ARG4);
void MapVisitReachedUnits(Visitor *CB, s8 MIN);

typedef void (*StoreCommandWords)(s32, s8, s8, s32, s8, s8, s32, s32, s32);
extern void *lbl_80298698[];

struct BestScore {
  s32 VALUE;
  BestScore() : VALUE((s32)0x80000000u) {}
};

struct SearchSubject {
  Unit802BB9C4 *UNIT;
  SearchSubject(G802F99A8 *STATE) : UNIT(STATE->UNIT) {}
};

static inline s32 direction_x(u8 DIRECTION) {
  switch (DIRECTION) {
  case STEP_LEFT:
    return -1;
  case STEP_RIGHT:
    return 1;
  }
  return 0;
}

static inline void read_direction_y(u8 DIRECTION, s32 *OUT) {
  switch (DIRECTION) {
  case STEP_DOWN:
    *OUT = 1;
    return;
  case STEP_UP:
    *OUT = -1;
    return;
  }
  *OUT = 0;
}

static inline s32 direction_y(u8 DIRECTION) {
  switch (DIRECTION) {
  case STEP_DOWN:
    return 1;
  case STEP_UP:
    return -1;
  }
  return 0;
}

static inline u8 mode_of(G802F99A8 *MIND) { return MIND->MODE; }

// goes to push a rock at the enemy: the one with the most targets less friends on its path, and only when that is more than
// none
u8 AiPushRockAtTarget(StealTargetPredicate FILTER, u8 MODE) {
  s32 UNIT_Y;
  Map802D49F8 *MAP;
  u8 ROCK_X;
  u8 ROCK_Y;
  s32 UNIT_X;
  G802F99A8 *MIND;
  s8 MOVE;
  s32 X0;
  s32 Y0;
  s32 SCORE;
  u8 BEST_X;
  u8 BEST_Y;
  s32 ROW_OFFSET;
  u8 *ROW_BASE;
  EvEntry80335B58 *ROCK;
  RangeVisitor COLLECTOR;
  s16 START_X;
  s32 AT_X;
  s32 AT_Y;
  s32 DY;
  s32 X1;
  s32 Y1;
  s32 ROW;
  s32 COLUMN;
  s32 i;
  s32 X;
  s32 Y;

  MIND = &lbl_802F99A8;
  MAP = &lbl_802D49F8;
  MIND->MODE = MODE;
  SearchSubject SUBJECT(MIND);
  if ((lbl_803353C0.flagsS & AI_IN_PLACE) || (SUBJECT.UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[SUBJECT.UNIT->X + (SUBJECT.UNIT->Y << 6)] = 0;
  } else {
    AiMeasureMoves(SUBJECT.UNIT, MAP_GRID_MOVE, -1);
  }
  UNIT_X = SUBJECT.UNIT->X;
  UNIT_Y = SUBJECT.UNIT->Y;
  BestScore BEST;
  MOVE = UnitGetMove(SUBJECT.UNIT);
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
  for (ROW = Y0; ROW <= Y1; ROW++) {
    ROW_OFFSET = (s32)(s8)ROW * 64;
    ROW_BASE = (u8 *)&lbl_802D49F8 + ROW_OFFSET;
    for (COLUMN = X0; COLUMN <= X1; COLUMN++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)COLUMN + ROW_OFFSET] >= 0 && *(s8 *)(ROW_BASE + (s8)COLUMN + 0xE18E) == 0 && !AiMustKeepOffTile(COLUMN, ROW) &&
          *(u8 *)(ROW_BASE + (s8)COLUMN + 0xD) == 0 && MapObjectFind(&MAP_OBJECTS, COLUMN, ROW, MAP_EVENT_ROCK)) {
        ROCK = MapObjectFind(&MAP_OBJECTS, (s16)COLUMN, (s16)ROW, MAP_EVENT_ROCK);
#ifdef __MWERKS__
        COLLECTOR.CALLBACK = FILTER;
        COLLECTOR.VT = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
        COLLECTOR.VT = lbl_80298698;
#else
        COLLECTOR.STATE.check = FILTER;
#endif
        AT_X = ROCK->x;
        AT_Y = ROCK->y;
        s64 DELTA = direction_x(ROCK->arg);
        START_X = AT_X + (s32)DELTA;
        read_direction_y(ROCK->arg, &DY);
        // marks the path of the rock and lists the units on it that the filter wants or that are friends
        KouhoListClear(&lbl_802F99C0);
        MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
        MapFillGrid(&lbl_802D49F8, MAP_GRID_COST, -1);
        AiMarkPath(START_X, (s16)(AT_Y + DY), (void *)MapObjectGetRockRoute(ROCK), MAP_GRID_COST, 0xFF);
        MapVisitReachedUnits(&COLLECTOR, 0);
        if (lbl_802F99C0.count != 0) {
          ROCK_X = COLUMN;
          ROCK_Y = ROW;
          SCORE = 0;
          for (i = 0; i < lbl_802F99C0.count; i++) {
            if ((u8)ForceGetRelation(SUBJECT.UNIT->GROUP, KouhoGetUnit(KouhoListGet(&lbl_802F99C0, i))->GROUP) == RELATION_HOSTILE) {
              SCORE++;
            } else {
              SCORE--;
            }
          }
          if (SCORE > 0 && SCORE > BEST.VALUE) {
            BEST_X = ROCK_X;
            BEST_Y = ROCK_Y;
            BEST.VALUE = SCORE;
          }
        }
      }
    }
  }
  if (BEST.VALUE != 0x80000000) {
    X = BEST_X;
    Y = BEST_Y;
    ROCK = MapObjectFind(&MAP_OBJECTS, X, Y, MAP_EVENT_ROCK);
#ifdef __MWERKS__
    ((StoreCommandWords)&AiSetDecision)(mode_of(MIND), X, Y, 0, X + direction_x(ROCK->arg), Y + direction_y(ROCK->arg), -1, 0, 0);
#else
    AiSetDecision(mode_of(MIND), X, Y, NULL, X + direction_x(ROCK->arg), Y + direction_y(ROCK->arg), -1, 0, 0);
#endif
  }
  return (u8)lbl_803353C0.doneS;
}
}
