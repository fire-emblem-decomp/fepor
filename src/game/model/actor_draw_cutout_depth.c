#include "m2c/m2c_prelude.h"
#include "game/model/node_record.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/model_functions.h"
#include "game/proto/GShape.h"
#include "game/gfx/camera_record.h"
#include "game/gx_ids.h"

// the same for the parts with holes in them, which leave their holes open for what is behind
void ActorDrawCutoutDepth(u8 *arg0) {
  u32 FLAGS;
  u8 ALPHA;
  GNode *NODE = (GNode *)arg0;

  ALPHA = NODE->col.a;
  FLAGS = NODE->flags;
  if (ALPHA != 0) {
    NODE->flags = FLAGS & ~(NODE_DEPTH_MODE | NODE_WRITES_ALPHA | NODE_TRANSLUCENT);
    NODE->flags |= NODE_DEPTH_WRITTEN | NODE_DEPTH_ONLY;
    NODE->col.a = 0xff;
    GXCacheZCompLoc(0);
    GXCacheAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    ShapeListDraw((Obj803755A0 *)arg0, PASS_CUTOUT);
    NODE->col.a = ALPHA;
    NODE->flags = FLAGS;
  }
}
