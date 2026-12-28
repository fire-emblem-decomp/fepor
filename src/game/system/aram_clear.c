#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/aram_blocks.h"

// forgets all files
void AramClear(void) {
  s32 i;
  Aram8033C270 *BLOCK;

  BLOCK = ARAM_BLOCKS;
  for (i = 0; i < ARAM_8033C270_COUNT; i++, BLOCK++) {
    BLOCK->SIZE = 0;
    BLOCK->FLAGS = 0;
  }
  free_everything();
}
