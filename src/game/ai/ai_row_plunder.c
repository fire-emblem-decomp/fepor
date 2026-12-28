#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/lesson.h"
#include "game/ai/ai_row_record.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

u8 AiFindVillage(void *arg0, s32 arg1, s16 *arg2, s16 *arg3);
void AiMoveToward(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void AiSetDecision(s32 arg0, u8 arg1, u8 arg2, sptr arg3, u8 arg4, u8 arg5, s32 arg6, s32 arg7, s32 arg8);

// row 204: a robber opens doors and chests with its keys, or destroys the nearest village. after xC turns of it the result
// says so
void AiRowPlunder(void *SELF) {
    Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
    s16 X;
    s16 Y;
    AiEnt80375BA0 *ROW;
    u16 TIMES;

    ROW = lbl_80375BA0;
    if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
        if (!AiOpenOrUseKeys(UNIT)) {
            if (UnitTstSkill(UNIT->SKILLS, SID_VILLAGEDESTROY) && AiFindVillage(SELF, 0, &X, &Y)) {
                AiMoveToward(SELF, X, Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 1, 0, -1);
                if (lbl_803353C0.done != 0 && X == lbl_802F99A8.X &&
                    Y == lbl_802F99A8.Y) {
                    AiSetDecision(MIND_DESTROY_VILLAGE, lbl_802F99A8.X, lbl_802F99A8.Y,
                                (sptr)lbl_802F99A8.TARGET, lbl_802F99A8.TARGET_X, lbl_802F99A8.TARGET_Y, -1, 0, 0);
                }
            } else {
                lbl_803353C0.state[0] = AI_RESULT_FAILED;
            }
        }
        if (PORT_RD32(s32, ROW->xC) != 0) {
            TIMES = ++UNIT->UTIMES_DONE;
            if (PORT_RD32(s32, ROW->xC) == TIMES) {
                lbl_803353C0.state[0] = AI_RESULT_COUNT_REACHED;
            }
        }
    }
    next_row(UNIT);
}
