#include "m2c/m2c_prelude.h"
#include "game/save/save_slot.h"
#include "game/proto/save_functions.h"

// the save file a suspend was made from
u8 SaveGetSuspendedFile(const SaveSlot801E4640 *SAVE) {
  return SAVE->SUSPENDED_FILE;
}
