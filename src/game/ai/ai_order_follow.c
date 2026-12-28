#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/event_runner.h"
#include "game/proto/ai_search.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

static inline s8 mind_x(void) { return lbl_802F99A8.X; }
static inline s8 mind_y(void) { return lbl_802F99A8.Y; }
// walks after ike and escapes from the tile the army was sent to when it gets there
u8 AiOrderFollow(Unit802BB9C4 *UNIT) {
    Unit802BB9C4 *HERO;
    s32 Y;
    s32 X;
    s8 HERO_X;
    s8 HERO_Y;

    HERO = ArmyGetOrderHero(UNIT->ORDER_ARMY);
    if (HERO->FLAGS & UNIT_OFF_MAP) {
        lbl_803353C0.state[0] = AI_RESULT_DEAD;
        return 0;
    }
    if (HERO->FLAGS & UNIT_CARRIED) {
        lbl_803353C0.state[0] = AI_RESULT_CARRIED;
    }
    HERO_X = HERO->X;
    HERO_Y = HERO->Y;
    if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
        return 0;
    }
    X = HERO_X;
    Y = HERO_Y;
    AiMoveToward(UNIT, X, Y, MIND_WAIT, 0xFFFF, 1, 0, -1);
    if (lbl_803353C0.done == 0) {
        AiFlyToward(UNIT, X, Y, MIND_WAIT, 0xFFFF, 1, 0, -1);
    }
    if (lbl_803353C0.done != 0) {
        if ((s8)ArmyGetOrderX(UNIT->ORDER_ARMY) == mind_x()) {
            if ((s8)ArmyGetOrderY(UNIT->ORDER_ARMY) == mind_y()) {
                if (EventHasPoke(MIND_ESCAPE, mind_x(), mind_y())) {
                    lbl_802F99A8.MODE = MIND_ESCAPE;
                }
            }
        }
    }
    return 1;
}
