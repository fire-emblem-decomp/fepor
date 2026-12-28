#include "m2c/m2c_prelude.h"
#include "game/event/face_test_face.h"
#include "game/event/face_work.h"

// a on the row for the kind of mouth changes between normal and strong
s32 FaceTestMouthPick(void) {
  s32 FLAG = 2;
  if (lbl_80375750->W.FLAGS & 2) {
    FLAG = 0;
  }
  lbl_80375750->W.FLAGS &= ~0x202;
  lbl_80375750->W.FLAGS |= (u16)FLAG;
  return 0;
}
