#include "m2c/m2c_prelude.h"
#include "game/proto/arena.h"

typedef struct {
  void *p;
  s32 n;
} Buf;

extern s32 lbl_80375100;
extern u8 lbl_80376AD0[8];

// get_temporary_buffer: room for COUNT widgets, or for half as many until the heap has it
void WidgetSortGetBuffer(Buf *RESULT, s32 COUNT) {
  void *BLOCK = NULL;
  s32 SIZE = lbl_80375100;

  while (COUNT > 0) {
    BLOCK = ArenaAllocTagged(COUNT * 4, lbl_80376AD0);
    if (BLOCK != NULL) {
      SIZE = COUNT;
      break;
    }
    COUNT /= 2;
  }
  RESULT->p = BLOCK;
  RESULT->n = SIZE;
}
