#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/ai_attack_choice.h"
#include "game/proto/ai_search.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_state.h"

// row 100: attacks the person x14, or with x10 any enemy but that one
void AiRowAttackPerson(void *SELF) {
    Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
    AiEnt80375BA0 *ROW = lbl_80375BA0;
    StealTargetPredicate FILTER;

    if (GetRnd(100) <= PORT_RD32(s32, ROW->x4)) {
        FILTER = PORT_RD32(s32, ROW->x10) != 0 ? AiTargetIsOtherPerson : AiTargetIsRowPerson;
        if (PORT_RD32(s32, ROW->x10) != 0) {
            AiAttackBest(FILTER, MIND_ATTACK);
        } else if ((u8)AiPersonIsOnMap(PORT_BPTR(char, ROW->x14.name)) == 1) {
            if (UnitGetByPID(PORT_BPTR(char, ROW->x14.name))->FLAGS & UNIT_CARRIED) {
                lbl_803353C0.state[0] = AI_RESULT_CARRIED;
            } else {
                AiAttackBest(FILTER, MIND_ATTACK);
            }
        } else {
            lbl_803353C0.state[0] = AI_RESULT_DEAD;
        }
    }
    next_row(UNIT);
}
