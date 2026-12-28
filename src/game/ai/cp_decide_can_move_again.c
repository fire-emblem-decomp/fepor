#include "m2c/m2c_prelude.h"
#include "game/ai/cp_decide_work.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_action.h"
#include "game/proto/ai_update_hurt.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions.h"
#include "game/ai/ai_actions.h"

static inline Unit802BB9C4 *acting_unit(G802F99A8 *MIND) { return (Unit802BB9C4 *)MIND->UNIT; }

// 1 when the unit can still move after its action. one that went off to be healed stays
s32 CpDecideCanMoveAgain(u8 *PROC) {
    Unit802BB9C4 *UNIT;
    G802F99A8 *MIND;

    MIND = &lbl_802F99A8;
    UNIT = acting_unit(MIND);
    if (UNIT->HP == 0) {
        return 0;
    }
    AiUpdateHurt(UNIT);
    if ((UNIT->FLAGS2 & UNIT_AI_HURT) && AiSeeksHealing(UNIT) && lbl_802986A8[((AiDecideProc *)PROC)->W.ACTION_TABLE][(u8)lbl_803353C0.stepS] == (AiAction802986A8)AiStepSeekHealing) {
        return 0;
    }
    if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
        return 0;
    }
    if (lbl_8033A708.PHASE != UNIT->GROUP->FACTION) {
        return 0;
    }
    return MindCanMoveAgain(MIND);
}
