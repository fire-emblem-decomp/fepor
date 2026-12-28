#include "m2c/m2c_prelude.h"
#include "game/save/card_file.h"
#include "game/proto/save_functions.h"
#include "game/proto/proc.h"
#pragma force_active off

// the second half is always true
#define COUNTS(SAVE) (has_system(SAVE) && serial_of(SAVE) <= SAVE_SERIAL_LIMIT)

static inline u8 any_system(CardMgr *CARD) {
  SaveSlot801E4640 *SAVE;
  s32 i;
  s32 j;

  for (i = 0; i < SAVE_BLOCKS; i++) {
    SAVE = save_block(CARD, i);
    if (COUNTS(SAVE)) {
      return 1;
    }
  }
  for (j = 0; j < SUSPEND_BLOCKS; j++) {
    SAVE = suspend_block(CARD, j);
    if (COUNTS(SAVE)) {
      return 1;
    }
  }
  return 0;
}

// a step of E_SweepSeq: without a system record on the card it goes on where an empty one is made
void CardSweepCheckSystem(void *PROC) {
  if (!any_system(&MEMORY_CARD)) {
    ProcGoto(PROC, 2);
  }
}
