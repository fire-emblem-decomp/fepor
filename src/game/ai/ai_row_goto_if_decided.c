#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/proto/ident_base.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_state.h"

static inline void set_step(Unit802BB9C4 *UNIT, u8 STEP) {
    if (lbl_80375B9C == 0) {
        UNIT->ATTACK_STEP = STEP;
    } else {
        UNIT->MOVE_STEP = STEP;
    }
}

// row 6: jumps to label x10 when something is decided and x4 is set, or when nothing is and x4 is 0
void AiRowGotoIfDecided(Unit802BB9C4 *UNIT) {
    u8 STEP;
    s32 LABEL;
    AiEnt80375BA0 *ROW;

    if ((u32)(PORT_RD32(s32, lbl_80375BA0->x4) != 0) == (u32)(lbl_803353C0.done != 0)) {
        STEP = 0;
        LABEL = PORT_RD32(s32, lbl_80375BA0->x10);
        if (lbl_80375B9C == 0) {
            ROW = IdentFind(UNIT->ATTACK_BEHAVIOUR);
        } else {
            ROW = IdentFind(UNIT->MOVE_BEHAVIOUR);
        }
        if (LABEL != 0) {
            while (PORT_RD32(s32, ROW->KIND) != 0 || PORT_RD32(s32, ROW->xC) != LABEL) {
                ROW++;
                STEP++;
            }
            set_step(UNIT, STEP);
            return;
        }
        set_step(UNIT, 0);
        return;
    }
    next_row(UNIT);
}
