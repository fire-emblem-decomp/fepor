#include "m2c/m2c_prelude.h"
#include "game/save/card_block.h"
#include "game/proto/save_functions.h"

// the first block of the file a card gets
void CardMakeFirstBlock(SaveSlot801E4640 *BLOCK) {
  make_empty_block(BLOCK);
}
