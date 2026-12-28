#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#include "game/proto/GParticle.h"
#include "game/model/node_record.h"

// draws the particles of an actor at once, if it has any
void ActorDrawParticles(void *ACTOR) {
    if (((GNode *)ACTOR)->PARTICLES != NULL) {
        ParticlesDraw(ACTOR);
    }
}
