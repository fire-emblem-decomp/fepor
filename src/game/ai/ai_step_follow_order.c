#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/system/proc_record.h"
#include "game/proto/unit_stats.h"
#include "game/proto/ai_update_hurt.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#pragma force_active off
#include "game/ai/cp_decide_script.h"

extern char lbl_8027C47D[];
extern char CpDecideNextUnit[];
extern char CpDecideChoose[];
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_80298708[31] = {0x00002003, (ProcWord)&lbl_8027C47D, 0x0000200F, (ProcWord)&CpDecideInit, 0x00001001, 0x0000200F, (ProcWord)&CpDecideNextUnit, 0x0000200F, (ProcWord)&CpDecideListThreats, 0x0000201A, (ProcWord)&CpDecideFillDanger, 0x0000201A, (ProcWord)&CpDecideChoose, 0x00011001, 0x0000200F, (ProcWord)&CpDecidePerform, 0x00021001, 0x00032011, (ProcWord)&CpDecideCanMoveAgain, 0x0000200F, (ProcWord)&CpDecideListThreats, 0x0000201A, (ProcWord)&CpDecideFillDanger, 0x0000201A, (ProcWord)&CpDecideMoveAgain, 0x00031001, 0x0000200F, (ProcWord)&CpDecideEndUnit, 0x0000100C, 0x00041001, 0x00000000};
#pragma pop

/* tu file AiStepFollowOrder */
#pragma push
#pragma force_active on
// the only step of a turn under orders: what the unit does depends on the order its army has (ArmyGetOrderStep)
s32 AiStepFollowOrder(void *UNIT) {
  UnitBeforeOrderNop(UNIT);
  AiUpdateHurt(UNIT);
  switch (ArmyGetOrderStep(((Unit802BB9C4 *)UNIT)->ORDER_ARMY)) {
  case 1:
    AiOrderAttackHero(UNIT);
    break;
  case 2:
    AiOrderAttackAll(UNIT);
    break;
  case 3:
    AiOrderAttackBoss(UNIT);
    break;
  case 4:
    AiOrderMove(UNIT);
    break;
  case 5:
    AiOrderSafety(UNIT);
    break;
  case 6:
    AiOrderHeal(UNIT);
    break;
  case 7:
    AiOrderFollow(UNIT);
    break;
  case 0:
    AiOrderHalt(UNIT);
    break;
  }
  return 1;
}
#pragma pop
