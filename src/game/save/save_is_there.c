#include "m2c/m2c_prelude.h"
#include "game/save/save_slot.h"
#include "game/proto/save_functions.h"

// is there a save in the block
s32 SaveIsThere(void *BLOCK) {
  const SaveSlot801E4640 *SAVE = (const SaveSlot801E4640 *)BLOCK;

  if (PORT_RD32(u32, SAVE->MAGIC) != SAVE_MAGIC) {
    return 0;
  }
  return PORT_RD32(u32, SAVE->SAVE_VERSION) == SAVE_FORMAT;
}
