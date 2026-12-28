#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/aram_blocks.h"

#ifdef PORT_GAME_SDK
u32 ARAlloc(s32 SIZE);
void ARQInit(void);
s32 ARQCheckInit(void);
#endif

// takes the memory for the files, 4 mb when no size is given
void AramInit(s32 SIZE) {
  u32 i;
  Aram8033C270 *BLOCK;

  if (ARQCheckInit() == 0) {
    ARQInit();
  }
  BLOCK = ARAM_BLOCKS;
  for (i = ARAM_8033C270_COUNT; i != 0; i--) {
    BLOCK->SIZE = 0;
    BLOCK->FLAGS = 0;
    BLOCK++;
  }
  if (SIZE == 0) {
    SIZE = 0x400000;
  }
  ARAM_BASE = ARAlloc(SIZE);
  ARAM_SIZE = SIZE;
  free_everything();
}
