#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#include "game/proto/GShape.h"
#include "game/gfx/camera_record.h"

// draws the parts of an actor that belong to a pass, for the lists of the camera
void ActorDrawTranslucent(Obj803755A0 *NODE) {
  ShapeListDraw(NODE, PASS_TRANSLUCENT);
}
