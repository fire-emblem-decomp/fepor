#include "m2c/m2c_prelude.h"
#include "game/model/node.h"
#include "game/proto/model_functions.h"
#include "game/gxcolor.h"

// the colour of the first afterimage
void ActorSetAfterimageColor(u8 *ACTOR, GXColor COLOR) {
  GNode *NODE = (GNode *)ACTOR;
  NODE->base.r = COLOR.r;
  NODE->base.g = COLOR.g;
  NODE->base.b = COLOR.b;
  NODE->base.a = COLOR.a;
}
