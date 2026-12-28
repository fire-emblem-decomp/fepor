#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_search.h"
#include "game/ai/ai_row_record.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

static inline s32 absolute(s32 VALUE) { if (VALUE < 0) VALUE = -(s32)VALUE; return VALUE; }

// row 200: walks to the tile xC, x10 and has arrived within x4 tiles of it
void AiRowWalkToTile(Unit802BB9C4 *UNIT) {
    AiEnt80375BA0 *ROW;
    s16 X;
    s16 Y;

    ROW = lbl_80375BA0;
    if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
        X = PORT_RD32(s32, ROW->xC);
        Y = PORT_RD32(s32, ROW->x10);
        AiMoveToward(UNIT, X, Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 1, 0, -1);
        if (lbl_803353C0.done != 0) {
            s32 END_X = lbl_802F99A8.X;
            s32 END_Y = lbl_802F99A8.Y;
            s32 DISTANCE_Y = absolute(Y - END_Y);
            s32 DISTANCE_X = absolute(X - END_X);
            if (DISTANCE_X + DISTANCE_Y <= PORT_RD32(s32, ROW->x4)) {
                lbl_803353C0.state[0] = AI_RESULT_ARRIVED;
            }
        }
    }
    next_row(UNIT);
}
