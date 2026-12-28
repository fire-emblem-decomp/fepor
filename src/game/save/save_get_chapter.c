#include "m2c/m2c_prelude.h"
#include "game/save/save_slot.h"
#include "game/proto/save_functions.h"

u8 SaveGetChapter(const SaveSlot801E4640 *SAVE) {
  return SAVE->CHAPTER;
}
