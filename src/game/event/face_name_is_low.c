#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

extern u8 FACE_NAME_IS_LOW;

// whether the name of a speaker stands on a lower background. nothing sets it
u8 FaceNameIsLow(void) {
  return FACE_NAME_IS_LOW;
}
