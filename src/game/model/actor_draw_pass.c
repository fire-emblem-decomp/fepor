#include "m2c/m2c_prelude.h"
#include "game/proto/actor_draw_pass.h"
#include "game/proto/model_functions.h"
#include "game/proto/GActor.h"
#include "game/model/node_names.h"
#include "game/model/model_record.h"
#include "game/gfx/camera_record.h"

#include "game/proto/GShape.h"

#pragma force_active off

/* tu file ActorDrawPass */
#pragma push
#pragma use_lmw_stmw on

#ifdef __MWERKS__
#pragma always_inline on
#pragma inline_depth(3)

PORT_WEAK void ActorDrawOpaque(GNode *NODE) {
  ShapeListDraw((Obj803755A0 *)NODE, PASS_OPAQUE);
}

PORT_WEAK void ActorDrawCutout(GNode *NODE) {
  ShapeListDraw((Obj803755A0 *)NODE, PASS_CUTOUT);
}

PORT_WEAK void ActorDrawTranslucent(GNode *NODE) {
  ShapeListDraw((Obj803755A0 *)NODE, PASS_TRANSLUCENT);
}
#else
#endif

#pragma force_active on
// draws the parts of an actor that belong to a pass, or all of them, and the same for the ones behind it first
void ActorDrawPass(s32 PASS, GNode *NODE) {
  Model8006CFD0 *MODEL;

  if (NODE->next != NULL) {
    ActorDrawPass(PASS, NODE->next);
  }
  MODEL = ActorGetModel(NODE);
  if (NODE->col.a != 0) {
    switch (PASS) {
    case PASS_OPAQUE:
      if (PORT_PTR(Mesh803755A4, MODEL->lists[PASS_OPAQUE]) != NULL) {
        ActorDrawOpaque(NODE);
      }
      break;
    case PASS_CUTOUT:
      if (PORT_PTR(Mesh803755A4, MODEL->lists[PASS_CUTOUT]) != NULL) {
        ActorDrawCutout(NODE);
      }
      break;
    case PASS_TRANSLUCENT:
      if (PORT_PTR(Mesh803755A4, MODEL->lists[PASS_TRANSLUCENT]) != NULL) {
        ActorDrawTranslucent(NODE);
      }
      if (NODE->PARTICLES != NULL) {
        ActorDrawParticles(NODE);
      }
      break;
    default:
      if (PORT_PTR(Mesh803755A4, MODEL->lists[PASS_OPAQUE]) != NULL) {
        ActorDrawOpaque(NODE);
      }
      if (PORT_PTR(Mesh803755A4, MODEL->lists[PASS_CUTOUT]) != NULL) {
        ActorDrawCutout(NODE);
      }
      if (PORT_PTR(Mesh803755A4, MODEL->lists[PASS_TRANSLUCENT]) != NULL) {
        ActorDrawTranslucent(NODE);
      }
      if (NODE->PARTICLES != NULL) {
        ActorDrawParticles(NODE);
      }
      break;
    }
  }
}
#pragma pop
