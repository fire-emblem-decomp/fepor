#include "m2c/m2c_prelude.h"
#include "game/proto/GActor.h"
#include "game/proto/model_functions.h"
#include "game/model/node.h"
#pragma use_lmw_stmw on

// deletes the afterimages of an actor, from the last one on
void ActorDeleteAfterimages(GNode *NODE) {
  if (NODE != NULL) {
    ActorDeleteAfterimages(NODE->next);
    if (NODE->flags & (NODE_AFTERIMAGE | NODE_MARKED_MESHES_ONLY)) ActorDelete(NODE);
  }
}
