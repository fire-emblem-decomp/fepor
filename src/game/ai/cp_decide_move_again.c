#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/proc.h"
#include "game/proto/unit_action.h"
#include "game/proto/ai_search.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#pragma opt_propagation off

static inline u8 find_safe_tile(G802F99A8 *MIND, s16 *X, s16 *Y) { return AiFindSafeTileWithMove(MIND->UNIT, X, Y, MIND->MOVE_LEFT); }
// lets a unit that can move on after its action go to the safest tile left
void CpDecideMoveAgain(void *PROC) {
  s16 X;
  s16 Y;
  void *UNIT = lbl_802F99A8.UNIT;
  G802F99A8 *MIND = &lbl_802F99A8;
  if (find_safe_tile(MIND, &X, &Y)) {
    lbl_803353C0.done = 0;
    MindAllowSecondMove(MIND);
    MindStartSecondMove(MIND);
    AiMoveToward(UNIT, X, Y, MIND_WAIT, 0xFFFF, 0, 0, -1);
    if (lbl_803353C0.done != 0) {
      CpPerformOpen(PROC);
    }
  }
  ProcWake(PROC);
}
