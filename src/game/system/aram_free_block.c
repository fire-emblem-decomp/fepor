#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions_apart.h"
#include "game/system/aram_blocks.h"

// puts a block into the free list in the order of the addresses, and joins it with its neighbours. gives back the new first block.
// joined with the one before it, that one ends with a size of 0, so both are lost until AramReconstruct builds the lists again
Aram8033C270 *AramFreeBlock(Aram8033C270 *LIST, Aram8033C270 *BLOCK) {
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
    if (BLOCK->ADDRESS + BLOCK->SIZE == NEXT->ADDRESS) {
      BLOCK->SIZE = BLOCK->SIZE + NEXT->SIZE;
      NEXT->SIZE = 0;
      NEXT->FLAGS = 0;
      NEXT = NEXT->NEXT;
      BLOCK->NEXT = NEXT;
      if (NEXT != NULL) {
        NEXT->PREV = BLOCK;
      }
    }
  }
  if (PREV != NULL) {
    PREV->NEXT = BLOCK;
    if (PREV->ADDRESS + PREV->SIZE == BLOCK->ADDRESS) {
      PREV->SIZE += BLOCK->SIZE;
      PREV->SIZE = 0;
      PREV->FLAGS = 0;
      PREV->NEXT = NEXT;
      if (NEXT != NULL) {
        NEXT->PREV = PREV;
      }
    }
    return LIST;
  }
  return BLOCK;
}
