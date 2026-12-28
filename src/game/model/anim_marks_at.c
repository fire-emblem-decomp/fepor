#include "m2c/m2c_prelude.h"
#include "game/model/anim_marks.h"

static inline AnimMarks *entry(Sub_80061930 *TABLE, s32 NUMBER) {
  return (AnimMarks *)((PORT_PTR(u16, TABLE->TABLE)[NUMBER] == CURVE_NONE) ? 0 : (uptr)TABLE + PORT_PTR(u16, TABLE->TABLE)[NUMBER]);
}

// the marks of a frame, NULL for none
void *AnimMarksAt(Anim8006387C *ANIMATION, s32 FRAME) {
  Sub_80061930 *TABLE = marks_of(ANIMATION);
  s32 i;
  AnimMarks *ENTRY;
  if (TABLE == NULL) return NULL;
  for (i = 0; i < TABLE->COUNT; i++) {
    ENTRY = entry(TABLE, i);
    if (ENTRY->FRAME == FRAME) return ENTRY;
  }
  return NULL;
}
