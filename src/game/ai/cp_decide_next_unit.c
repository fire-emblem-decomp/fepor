#include "m2c/m2c_prelude.h"
#include "game/map/map_grids.h"
#include "game/ai/cp_decide_work.h"
#include "game/proto/proc.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_action.h"
#include "game/proto/ai_functions.h"

#ifdef PORT_GAME_SDK
void *memset(void *, int, u32);
#endif

// takes the next unit that can act. after the first round the ones that found nothing to do get a second try
void CpDecideNextUnit(AiDecideProc *PROC) {
  Unit802BB9C4 *UNIT;
  u8 *MIND = (u8 *)&lbl_802F99A8;
  AiState803353C0 *STATE = &lbl_803353C0;
  Glb8033A708 *GLOBAL = &lbl_8033A708;

  while ((UNIT = *STATE->iter++) != NULL) {
    if (UNIT->GROUP->FACTION == GLOBAL->PHASE && !(UNIT->FLAGS & (UNIT_OFF_MAP | UNIT_CARRIED | UNIT_ACTED)) && (PROC->W.PASS == 0 || (UNIT->FLAGS2 & UNIT_AI_UNDECIDED))) {
      MindPickUnit((G802F99A8 *)MIND, (Unit802BB9C4 *)UNIT);
      CpDecideSetInPlace(&lbl_803353C0, UNIT);
      UNIT->FLAGS2 &= ~UNIT_AI_UNDECIDED;
      UNIT->ROUTE = STEP_END;
      lbl_803353C0.step = 0;
      memset(lbl_803353C0.state, 0, 0x10);
      lbl_803353C0.done = 0;
      break;
    }
  }
  if (UNIT == NULL) {
    switch (PROC->W.PASS++) {
    case 0:
      STATE->iter = lbl_803353C0.units;
      ProcGoto(PROC_OF(PROC), 0);
      break;
    default:
      ProcGoto(PROC_OF(PROC), 4);
      break;
    }
  }
}
