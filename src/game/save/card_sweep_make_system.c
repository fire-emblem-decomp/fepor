#include "m2c/m2c_prelude.h"
#include "game/save/card_block.h"
#include "game/save/card_manager.h"
#include "game/proto/save_functions.h"
#include "game/proto/card_jobs.h"

// a step of E_SweepSeq: the card has no system record, so its first block gets an empty one
void CardSweepMakeSystem(struct Proc802B0BB8 *PROC) {
  SaveSlot801E4640 *BLOCK = &((CardFile801E6198 *)MEMORY_CARD.BASE)->CHAPTERS[0];

  make_empty_block(BLOCK);
  MCWrite(BLOCK, CARD_SECTOR, (u8 *)BLOCK - MEMORY_CARD.BASE, -1, (sptr)PROC);
}
