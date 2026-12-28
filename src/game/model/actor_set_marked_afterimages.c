#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#include "game/proto/GActor.h"
#include "game/model/node.h"

// gives an actor COUNT afterimages of its marked meshes, in place of those it had
void ActorSetMarkedAfterimages(void *ACTOR, s32 COUNT) {
  if (ACTOR != 0) {
    ActorDeleteAfterimages((GNode *)ACTOR);
    ActorAddAfterimages((GNode *)ACTOR, COUNT, NODE_DEPTH_NOT_WRITTEN | NODE_MARKED_MESHES_ONLY);
  }
}
