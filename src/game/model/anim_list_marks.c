#include "m2c/m2c_prelude.h"
#include "game/model/anim_marks.h"

// writes every mark of an animation to a list and gives how many there are
s32 AnimListMarks(Anim8006387C *ANIMATION, u16 *OUT) {
  Sub_80061930 *TABLE;
  s32 COUNT;
  s32 i;
  s32 j;
  AnimMarks *ENTRY;

  TABLE = marks_of(ANIMATION);
  if (TABLE == NULL) {
    return 0;
  }
  COUNT = 0;
  for (i = 0; i < TABLE->COUNT; i++) {
    ENTRY = marks_entry(TABLE, i);
    for (j = 0; j < ENTRY->COUNT; j++) {
      *OUT++ = ENTRY->MARKS[j];
      COUNT++;
    }
  }
  return COUNT;
}
