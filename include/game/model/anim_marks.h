#ifndef GAME_ANIM_MARKS_H
#define GAME_ANIM_MARKS_H
#include "game/model/anim_file.h"

// the table of an animation's marks, one entry for each frame that has some
static inline Sub_80061930 *marks_of(Anim8006387C *ANIMATION) {
  if (ANIMATION == NULL) {
    return NULL;
  }
  if (PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS) != NULL) {
    return PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->evt);
  }
  return NULL;
}

static inline AnimMarks *marks_entry(Sub_80061930 *TABLE, s32 NUMBER) {
  u16 OFFSET = PORT_PTR(u16, TABLE->TABLE)[NUMBER];
  return (AnimMarks *)((OFFSET == CURVE_NONE) ? 0 : (uptr)TABLE + OFFSET);
}

#endif
