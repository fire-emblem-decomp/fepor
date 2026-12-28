#include "m2c/m2c_prelude.h"
#include "game/proto/ai_walk.h"
#include "game/proto/ai_functions.h"
#include "game/system/proc_record.h"
#include "game/ai/cp_perform_work.h"
#include "game/proto/unit_action.h"
#pragma force_active off
void CpPerformAct(Proc802B0BB8 *arg0);
#include "game/ai/cp_perform_script.h"
#include "game/map/mind_record.h"

extern char lbl_8027C53F[];
void AiWalkShowUnit(MapAction80298838Proc *arg0);
void AiWalkStart(MapAction80298838Proc *arg0);
extern char lbl_8027C54C[];
PORT_C_ENTRY s32 EventRunArea(Proc802B0BB8 *arg0);
PORT_C_ENTRY s32 EventRunTaiki(void *A);
PORT_C_ENTRY s32 EventRunGameover(Proc802B0BB8 *arg0);
PORT_C_ENTRY s32 EventRunComplete(void *arg0);
PORT_C_ENTRY s32 EventCheckChapterEnd(void);
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_80298838[33] = {0x00002003, (ProcWord)&lbl_8027C53F, 0x0000200F, (ProcWord)&AiWalkShowUnit, 0x00001206, 0x0000200F, (ProcWord)&AiWalkStart, 0x0000100A, 0x0000200F, (ProcWord)&AiWalkShowTarget, 0x0000200F, (ProcWord)&CpPerformAct, 0x0000100A, 0x0000201A, (ProcWord)&CpPerformWait, 0x0000200F, (ProcWord)&CpPerformFinish, 0x0000200F, (ProcWord)&CpPerformReequip, 0x00002025, (ProcWord)&lbl_8027C54C, 0x00002012, (ProcWord)&EventRunArea, 0x00002012, (ProcWord)&EventRunTaiki, 0x00002012, (ProcWord)&EventRunGameover, 0x00002012, (ProcWord)&EventRunComplete, 0x00002012, (ProcWord)&EventCheckChapterEnd, 0x0000100A, 0x00000000};
#pragma pop

/* tu file CpPerformAct */
#pragma push
#pragma force_active on
// plays the action, unless the unit only waits
void CpPerformAct(Proc802B0BB8 *PROC) {
  G802F99A8 *MIND = &lbl_802F99A8;
  PROC_VIEW_OF(MapAction80298838Proc, PROC)->W.CHECK = NULL;
  switch (MIND->MODE) {
  case MIND_NONE:
  case MIND_WAIT:
  case MIND_NOTHING_TRADED:
    break;
  case MIND_USE: case MIND_OPEN: case MIND_OPEN_DOOR: case MIND_OPEN_CHEST: case MIND_ESCAPE: case MIND_ATTACK: case MIND_STAFF: case MIND_STEAL:
  case MIND_CHANT: case MIND_SHOVE: case MIND_SMITE: case MIND_GAMBLE: case 22: case 23: case 24: case MIND_RESCUE:
  case MIND_DROP: case MIND_GIVE: case MIND_TAKE: case MIND_VORTEX: case MIND_ROAR: case 31: case MIND_REINFORCE: case MIND_BLESSING:
  case MIND_BOON: case MIND_AMBUSHED: case MIND_DESTROY_VILLAGE: case MIND_BREAK: case MIND_LEAVE:
    MindDoAction(MIND, PROC);
    break;
  default:
    MindDoAction(MIND, PROC);
    break;
  }
}
#pragma pop
