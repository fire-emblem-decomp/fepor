#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"
void EventRunPoke(void *PARENT, u8 MIND, u8 X, u8 Y);

// what a key does at the end of the move: it sets off the event of the lock and loses a use
s32 KeyEffectApply(void *PROC) {
  G802F99A8 *MIND = &lbl_802F99A8;
  EventRunPoke(PROC, MIND->MODE, MIND->TARGET_X, MIND->TARGET_Y);
  MIND = &lbl_802F99A8;
  if (MIND->SSLOT < 0) {
    return 1;
  }
  UnitSpendItemUse(MIND->UNIT, MIND->SSLOT);
  lbl_8033AEAC.flags |= 0x2000;
  return 1;
}
