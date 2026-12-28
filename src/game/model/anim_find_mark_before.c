#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#include "game/model/anim_marks.h"

// the last frame before BEFORE that has a mark, -1 for none
s32 AnimFindMarkBefore(Anim8006387C *ANIMATION, s32 BEFORE, u16 MARK) {
  Sub_80061930 *TABLE;
  AnimMarks *ENTRY;
  s32 FOUND;
  s32 i;
  s32 j;

  TABLE = marks_of(ANIMATION);
  if (TABLE == NULL) {
    return -1;
  }
  FOUND = -1;
  for (i = 0; i < TABLE->COUNT; i++) {
    ENTRY = marks_entry(TABLE, i);
    for (j = 0; j < ENTRY->COUNT; j++) {
      if (ENTRY->MARKS[j] == MARK) {
        if (ENTRY->FRAME < BEFORE) {
          if (FOUND < 0 || ENTRY->FRAME >= FOUND) {
            FOUND = ENTRY->FRAME;
          }
        }
      }
    }
  }
  return FOUND;
}
