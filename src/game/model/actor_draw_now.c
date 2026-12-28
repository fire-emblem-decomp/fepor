#include "m2c/m2c_prelude.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/proto/model_functions.h"
#include "game/proto/actor_draw_pass.h"
#include "game/model/node_names.h"
#include "game/gfx/camera_record.h"

// draws an actor and those behind it at once, without the lists of the camera
void ActorDrawNow(sptr NODE) {
  ActorDrawPass(PASS_CURRENT, (GNode *)NODE);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_80069E24(void *ARGUMENT) {
  ActorDrawNow((sptr)ARGUMENT);
}
#endif
