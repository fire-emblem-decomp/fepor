#include "m2c/m2c_prelude.h"

#include "game/unit/class_attribute.h"

// one of the two attributes of a class (ClassAttribute)
ClassAttribute800A8AE0 ClassGetAttribute(Unit802BB9C4Class *CLASS, s32 INDEX) {
  ClassAttribute800A8AE0 ATTRIBUTE;
  if (INDEX == 0) {
    ATTRIBUTE.VALUE = CLASS->ATTRIBUTE_HIGH;
  } else {
    ATTRIBUTE.VALUE = CLASS->ATTRIBUTE_LOW;
  }
  return ATTRIBUTE;
}
