#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#include "game/proto/GShape.h"
#include "game/gfx/camera_record.h"

void ActorDrawOpaque(Obj803755A0 *NODE) {
  ShapeListDraw(NODE, PASS_OPAQUE);
}
