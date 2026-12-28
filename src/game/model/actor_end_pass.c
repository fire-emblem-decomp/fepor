#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#include "game/proto/GCamera.h"
#include "game/model/node_record.h"
#include "game/gfx/camera_record.h"

// takes back what ActorBeginPass has changed
void ActorEndPass(GNode *NODE, s32 PASS) {
  s32 FLAGS;

  FLAGS = NODE->flags;
  if (FLAGS & NODE_CHANGES_CHIP) {
    if (FLAGS & NODE_HAS_CALLBACK) {
      NODE->RENDER_CALLBACK(NODE, 1);
    }
    CameraSetPass(PASS_CURRENT);
  }
}
