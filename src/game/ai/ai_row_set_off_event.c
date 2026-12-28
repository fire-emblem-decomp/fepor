#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions.h"
#include "game/ai/ai_row_record.h"
#include "game/map/mind_record.h"
#include "game/map/target_list.h"
#include "game/ai/ai_state.h"
#pragma use_lmw_stmw on

s8 *KouhoListGetCurrent(void *arg0);

// row 5: sets off the event xC of the chapter script on the tile the unit ends its move on, or with x10 on one beside it
void AiRowSetOffEvent(u8 *SELF) {
    Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
    AiEnt80375BA0 *ROW;
    s32 EVENT;
    s32 X;
    s32 Y;
    s32 EVENT_Y;

    ROW = lbl_80375BA0;
    X = lbl_802F99A8.X;
    Y = lbl_802F99A8.Y;
    EVENT = PORT_RD32(s32, ROW->xC);
    if ((u8)AiTileHasEvent(X, Y, EVENT, PORT_RD32(s32, ROW->x10) != 0)) {
        EVENT_Y = Y;
        if (PORT_RD32(s32, ROW->x10) != 0) {
            X = KouhoListGetCurrent(&lbl_802F99C0)[0];
            EVENT_Y = KouhoListGetCurrent(&lbl_802F99C0)[1];
        }
        AiSetDecisionAtTile(EVENT, (sptr)SELF, X, EVENT_Y, -1, 0, 0);
    } else {
        lbl_803353C0.state[PORT_RD32(s32, ROW->x4)] = AI_RESULT_FAILED;
    }
    next_row(UNIT);
}
