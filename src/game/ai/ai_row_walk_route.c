#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/proto/map_route.h"
#include "game/proto/ai_search.h"
#include "game/ai/ai_row_record.h"
#include "game/map/map_grids.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/ai_functions_apart.h"
#pragma use_lmw_stmw on

static inline s32 absolute(s32 VALUE) {
  if (VALUE < 0) return -VALUE;
  return VALUE;
}

typedef void (*QueryView)(s32, s32, Unit802BB9C4 *, s16, s16, u8, u16, u8, u8, s32);
typedef u8 *(*PathView)(Map802D49F8 *, u8 *, s32, s32, s32);
typedef void (*ActionView)(u8, s8, s8, s32, s8, s8, s32, s32, s32);

static inline s32 move_limit(AiEnt80375BA0 *ROW, Unit802BB9C4 *UNIT) {
  if ((s16)PORT_RD32(s32, ROW->xC) < 0) return UnitGetMove((Unit802BB9C4 *)UNIT);
  return (s16)PORT_RD32(s32, ROW->xC);
}

#pragma push
#pragma opt_dead_assignments off
// row 216: walks along a list of places and starts over after the last one. a place counts as passed from x4 tiles away, so
// one turn can go on to the next with what is left of the move. xC limits the move, below 0 is the unit's own. the whole
// way is written into the unit, which walks it later
void AiRowWalkRoute(Unit802BB9C4 *UNIT) {
    AiEnt80375BA0 *ROW;
    u8 *ROUTE;
    AiRoutePoint *POINTS;
    s16 MOVE_LEFT;
    s32 X;
    s32 Y;
    u8 MOVED;
    s16 POINT_X;
    s16 POINT_Y;
    s32 DISTANCE_X;
    s32 DISTANCE_Y;
    u16 INDEX;

    ROW = lbl_80375BA0;
    if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
        // rule: bytes the unit route buffer starts at S260
        ROUTE = (u8 *)&UNIT->ROUTE;
        POINTS = PORT_BPTR(void, ROW->x14.ptr);
        MOVE_LEFT = move_limit(ROW, UNIT);
        X = UNIT->X;
        Y = UNIT->Y;
        MOVED = 0;
        do {
            u32 CURRENT_INDEX = (u32)(u16)UNIT->UROUTE_POINT;
            POINT_X = PORT_RD16(s16, POINTS[(u16)CURRENT_INDEX].X);
            POINT_Y = PORT_RD16(s16, POINTS[(u16)CURRENT_INDEX].Y);
#ifdef __MWERKS__
            ((QueryView)AiMoveTowardFrom)(X, Y, UNIT, POINT_X, POINT_Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 1, 0, MOVE_LEFT);
#else
            AiMoveTowardFrom(X, Y, UNIT, POINT_X, POINT_Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 1, 0, MOVE_LEFT);
#endif
            if (lbl_803353C0.done == 0) {
                break;
            }
            {
                s32 LAST_X = X;
                s32 LAST_Y = Y;
                X = lbl_802F99A8.X;
                Y = lbl_802F99A8.Y;
                MOVED = 1;
                if ((s16)LAST_X == X && (s16)LAST_Y == Y) {
                    break;
                }
            }
#ifdef __MWERKS__
            ((PathView)MapRouteWrite)(&lbl_802D49F8, ROUTE, X, Y, 0x20);
#else
            MapRouteWrite(&lbl_802D49F8, ROUTE, X, Y, 0x20);
#endif
            // the next part of the way goes on where this one ends
            while (*ROUTE != STEP_END) {
                ROUTE++;
            }
            DISTANCE_Y = absolute(POINT_Y - Y);
            DISTANCE_X = absolute(POINT_X - X);
            if (DISTANCE_X + DISTANCE_Y > PORT_RD32(s32, ROW->x4)) {
                break;
            }
            INDEX = UNIT->UROUTE_POINT + 1;
            // the list ends with a place below 0
            if (PORT_RD16(s16, POINTS[INDEX].X) < 0) {
                INDEX = 0;
            }
            UNIT->UROUTE_POINT = INDEX;
            MOVE_LEFT -= lbl_802D49F8.MOVE_STEPS[X + Y * 64];
        } while (MOVE_LEFT > 0);
        if (MOVED) {
#ifdef __MWERKS__
            ((ActionView)AiSetDecision)(lbl_802F99A8.MODE, X, Y, 0, X, Y, -1, 0, 0);
#else
            AiSetDecision(lbl_802F99A8.MODE, X, Y, NULL, X, Y, -1, 0, 0);
#endif
        }
    }
    next_row(UNIT);
}
#pragma pop
