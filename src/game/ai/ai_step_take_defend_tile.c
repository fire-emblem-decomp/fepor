#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/ai_search.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/ai/ai_state.h"
#pragma use_lmw_stmw on

#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#ifdef __MWERKS__
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);
#elif defined(__cplusplus)
PORT_C_ENTRY bool AiMustKeepOffTile(s8 arg0, s8 arg1);
#else
PORT_C_ENTRY _Bool AiMustKeepOffTile(s8 arg0, s8 arg1);
#endif

static inline u8 is_goal(s8 X, s8 Y) {
    return lbl_802D49F8.TAIL.DIST[Y * 64 + X] >= 0 && lbl_802D49F8.NO_STOP[(Y << 6) + X] == 0 && !AiMustKeepOffTile(X, Y) &&
           lbl_802D49F8.units[(Y << 6) + X] == 0 && lbl_802D49F8.terrain[(Y << 6) + X] == TERRAIN_DEFEND;
}

// a step of a unit's turn, before all others: an enemy of the player goes to a tile the player has to defend when it can
// get to one this turn
s32 AiStepTakeDefendTile(Unit802BB9C4 *UNIT) {
    s16 GOAL_X;
    s16 GOAL_Y;
    s32 UNIT_X;
    s32 UNIT_Y;
    s8 MOVE;
    s32 X0;
    s32 Y0;
    s32 X1;
    s32 Y1;
    s32 Y;
    s32 X;

    if (lbl_803353C0.flags & AI_IDLE) {
        return 1;
    }
    if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
        return 1;
    }
    if (FactionGetRelation(FACTION_PLAYER, lbl_8033A708.PHASE) != RELATION_HOSTILE) {
        return 1;
    }
    GOAL_X = -1;
    GOAL_Y = -1;
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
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
            if (lbl_802D49F8.TAIL.DIST[(s8)Y * 64 + (s8)X] >= 0 && lbl_802D49F8.NO_STOP[((s8)Y << 6) + (s8)X] == 0 &&
                !AiMustKeepOffTile(X, Y) && lbl_802D49F8.units[((s8)Y << 6) + (s8)X] == 0 &&
                lbl_802D49F8.terrain[((s8)Y << 6) + (s8)X] == TERRAIN_DEFEND) {
                GOAL_X = X;
                GOAL_Y = Y;
                break;
            }
        }
    }
    if (GOAL_X >= 0) {
        AiChooseTileToward(UNIT, GOAL_X, GOAL_Y, MIND_WAIT, 0xFFFF, 0, 0, -1);
    }
    return 1;
}
