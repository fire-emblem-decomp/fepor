#ifndef GAME_CLASS_ATTRIBUTE_H
#define GAME_CLASS_ATTRIBUTE_H

#include "game/unit/unit_record.h"

// what a class is, as its icon in the unit window shows it. the names are the words for them at 0x802775B0
typedef enum ClassAttribute {
  ATTRIBUTE_NONE,
  ATTRIBUTE_ARMOR,
  ATTRIBUTE_HORSE,
  ATTRIBUTE_PEGASUS,
  ATTRIBUTE_WYVERN,
  // "load"
  ATTRIBUTE_LOAD,
  ATTRIBUTE_BEAST,
  ATTRIBUTE_DRAGON,
  ATTRIBUTE_BIRD
} ClassAttribute;

typedef struct {
  u8 VALUE;
} ClassAttribute800A8AE0;

PORT_C_BEGIN
ClassAttribute800A8AE0 ClassGetAttribute(Unit802BB9C4Class *CLASS, s32 INDEX);
PORT_C_END

#endif
