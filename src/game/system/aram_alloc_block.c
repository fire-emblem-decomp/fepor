#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/aram_files.h"
#include "game/system/aram_blocks.h"

// takes a block out of its list and gives back the new first one
static inline Aram8033C270 *unlink_block(Aram8033C270 *LIST, Aram8033C270 *BLOCK) {
  if (BLOCK->NEXT != NULL) {
    BLOCK->NEXT->PREV = BLOCK->PREV;
  }
  if (BLOCK->PREV != NULL) {
    BLOCK->PREV->NEXT = BLOCK->NEXT;
    return LIST;
  }
  return BLOCK->NEXT;
}

// puts a block into a list in the order of the addresses
static inline Aram8033C270 *link_block(Aram8033C270 *LIST, Aram8033C270 *BLOCK) {
  Aram8033C270 *PREV;
  Aram8033C270 *NEXT;

  NEXT = LIST;
  PREV = NULL;
  while (NEXT != NULL) {
    if ((PREV != NULL && BLOCK->ADDRESS <= PREV->ADDRESS) || (NEXT != NULL && NEXT->ADDRESS <= BLOCK->ADDRESS)) {
      PREV = NEXT;
      NEXT = NEXT->NEXT;
    } else {
      break;
    }
  }
  BLOCK->NEXT = NEXT;
  BLOCK->PREV = PREV;
  if (NEXT != NULL) {
    NEXT->PREV = BLOCK;
  }
  if (PREV != NULL) {
    PREV->NEXT = BLOCK;
  }
  if (PREV != NULL) {
    return LIST;
  }
  return BLOCK;
}

// a block for a file, cut from the smallest free one it fits in
Aram8033C270 *AramAllocBlock(u32 SIZE) {
  Aram8033C270 *BEST;
  Aram8033C270 *BLOCK;
  u32 BEST_SIZE;
  u32 REST;
  u32 BLOCK_SIZE;

  BEST_SIZE = 0x7FFFFFFF;
  BEST = NULL;
  for (BLOCK = ARAM_FREE; BLOCK != NULL; BLOCK = BLOCK->NEXT) {
    BLOCK_SIZE = BLOCK->SIZE;
    if ((s32)BLOCK_SIZE >= (s32)SIZE && BLOCK_SIZE <= BEST_SIZE) {
      BEST_SIZE = BLOCK_SIZE;
      BEST = BLOCK;
    }
  }
  if (BEST == NULL) {
    AramReconstruct();
    // half of the memory is free now. a file that needs more takes the place of the first ones behind it
    for (;;) {
      Aram8033C270 *FIRST;
      if (ARAM_FREE->SIZE >= SIZE) {
        break;
      }
      FIRST = ARAM_USED;
      ARAM_USED = unlink_block(FIRST, FIRST);
      ARAM_FREE = AramFreeBlock(ARAM_FREE, FIRST);
    }
    BEST = ARAM_FREE;
  }
  REST = BEST->SIZE - SIZE;
  if (REST < 0x20) {
    ARAM_FREE = unlink_block(ARAM_FREE, BEST);
  } else {
    Aram8033C270 *NEW;
    BEST->SIZE = SIZE;
    NEW = unused_block();
    NEW->SIZE = REST;
    NEW->ADDRESS = BEST->ADDRESS + SIZE;
    NEW->PREV = BEST->PREV;
    NEW->NEXT = BEST->NEXT;
    if (NEW->NEXT != NULL) {
      NEW->NEXT->PREV = NEW;
    }
    if (NEW->PREV != NULL) {
      NEW->PREV->NEXT = NEW;
    } else {
      ARAM_FREE = NEW;
    }
  }
  ARAM_USED = link_block(ARAM_USED, BEST);
  return BEST;
}
