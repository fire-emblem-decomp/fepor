#include "m2c/m2c_prelude.h"
#include "game/ai/cp_decide_work.h"
#include "game/proto/proc.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_action.h"
#include "game/proto/ai_functions.h"
#include "game/system/game_settings.h"
#pragma use_lmw_stmw on
#include "game/unit/unit_record.h"
#ifndef __MWERKS__
PORT_C_ENTRY s32 AiStepFollowOrder(void *UNIT);
#endif
typedef struct { u8 pad[0x30]; u8 x30; } Proc;
#include "game/ai/ai_actions.h"

// decides what a unit does with its turn: goes through the steps of its table until one has decided. a unit with nothing to
// do is asked again after the others
void CpDecideChoose(AiDecideProc *PROC) {
  Unit802BB9C4 *UNIT;
  G802F99A8 *MIND;

  MIND = &lbl_802F99A8;
  UNIT = MIND->UNIT;

  PROC->W.ACTION_TABLE = 0;
  if (AiFollowsOrders(UNIT)) {
    PROC->W.ACTION_TABLE = 3;
  }
  while (lbl_802986A8[PROC->W.ACTION_TABLE][(u8)lbl_803353C0.stepS] != NULL) {
    lbl_803353C0.DANGER_LIMIT = 0xFFFF;
#ifdef __MWERKS__
    lbl_802986A8[PROC->W.ACTION_TABLE][(u8)lbl_803353C0.stepS](UNIT);
#else
    AiAction802986A8 ACTION = lbl_802986A8[PROC->W.ACTION_TABLE][(u8)lbl_803353C0.stepS];
    if (ACTION == (AiAction802986A8)AiStepTakeDefendTile) {
      AiStepTakeDefendTile(UNIT);
    } else if (ACTION == (AiAction802986A8)AiStepSeekHealing || ACTION == (AiAction802986A8)AiStepUseItems ||
               ACTION == (AiAction802986A8)AiStepFollowOrder) {
      ((s32 (*)(void *))ACTION)(UNIT);
    } else {
      ((s32 (*)(void))ACTION)();
    }
#endif
    if (lbl_803353C0.done != 0) break;
    lbl_803353C0.stepS++;
  }
  if (lbl_803353C0.done == 0 || (MIND->MODE == MIND_WAIT && MIND->X == UNIT->X && MIND->Y == UNIT->Y)) {
    UNIT->FLAGS2 |= UNIT_AI_UNDECIDED;
    MindTakeMoveBack(MIND);
    ProcGoto(PROC_OF(PROC), 0);
    return;
  }
  ProcWake(PROC_OF(PROC));
}
