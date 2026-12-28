#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions_apart.h"
#include "game/ai/ai_row_record.h"
#include "game/map/map_grids.h"
#include "game/ai/ai_state.h"
#include "game/proto/ai_functions.h"

u8 AiFindEventTile(Unit802BB9C4 *arg0, s32 arg1, s32 arg2, s16 *arg3, s16 *arg4);
u8 AiFindTileBesideEvent(Unit802BB9C4 *u, u32 flags, s32 val, s16 *ox, s16 *oy);
void AiMoveToward(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);

// row 209: walks to the nearest tile with the event xC of the chapter script, or with x10 to one beside it. if it won't get
// there this turn it may sing, steal or fight where it stops
void AiRowWalkToEvent(Unit802BB9C4 *UNIT) {
    Map802D49F8 *MAP = &lbl_802D49F8;
    AiEnt80375BA0 *ROW = lbl_80375BA0;
    s32 EVENT;
    u8 FOUND;
    s16 STEPS;
    s16 X;
    s16 Y;

    if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
        EVENT = PORT_RD32(s32, ROW->xC);
        if (PORT_RD32(s32, ROW->x10) == 0) {
            FOUND = AiFindEventTile(UNIT, 0, EVENT, &X, &Y);
        } else {
            FOUND = AiFindTileBesideEvent((Unit802BB9C4 *)UNIT, 0, EVENT, &X, &Y);
        }
        if (FOUND) {
            STEPS = MAP->PATH_STEPS[(s8)X + (s8)Y * 64];
            if (STEPS <= UnitGetMove(UNIT)) {
                lbl_803353C0.state[PORT_RD32(s32, ROW->x4)] = AI_RESULT_ARRIVED;
            }
            AiMoveToward(UNIT, X, Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 0, 0, -1);
            if (lbl_803353C0.state[PORT_RD32(s32, ROW->x4)] != AI_RESULT_ARRIVED) {
                AiActOnWayToEvent((Unit802BB9C4 *)UNIT, EVENT);
            }
        } else {
            lbl_803353C0.state[PORT_RD32(s32, ROW->x4)] = AI_RESULT_FAILED;
        }
    }
    next_row(UNIT);
}
