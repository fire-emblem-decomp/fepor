#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#include "game/proto/GParticle.h"
#include "game/proto/GCamera.h"
#include "game/gfx/camera_record.h"
#include "game/model/node_record.h"

// has them drawn with the translucent things of the actor's layer
void ActorAddParticleDraw(void *ACTOR) {
    GNode *NODE = (GNode *)ACTOR;
    if (NODE->PARTICLES != NULL) {
        CameraAddDrawAt(PASS_TRANSLUCENT, NODE->LAYER, (void *) ParticlesDraw, (sptr) ACTOR);
    }
}
