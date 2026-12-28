#include "m2c/m2c_prelude.h"
#include "game/proto/GShape.h"
#include "game/proto/model_functions.h"
#include "game/model/node_record.h"
#include "game/gfx/camera_record.h"

// draws only the depth of the solid parts of an actor (NODE_DEPTH_FIRST). when its colours follow, half transparent, its own far
// side doesn't show through
void ActorDrawOpaqueDepth(void *arg0) {
  GNode *NODE = (GNode *)arg0;
  s32 FLAGS;
  u8 ALPHA;

  ALPHA = NODE->col.a;
  FLAGS = NODE->flags;
  if (ALPHA != 0) {
    NODE->flags = (s32) (FLAGS & ~(NODE_DEPTH_MODE | NODE_WRITES_ALPHA | NODE_TRANSLUCENT));
    NODE->flags = (s32) (NODE->flags | NODE_DEPTH_WRITTEN | (NODE_DEPTH_ONLY | NODE_NO_TEXTURES));
    NODE->col.a = 0xFFU;
    ShapeListDraw(arg0, PASS_OPAQUE);
    NODE->col.a = ALPHA;
    NODE->flags = FLAGS;
  }
}
