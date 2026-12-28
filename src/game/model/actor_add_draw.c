#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#include "game/proto/GActor.h"
#include "game/proto/GCamera.h"
#include "game/model/model_record.h"
#include "game/gfx/camera_record.h"

#pragma use_lmw_stmw on
// puts an actor and those behind it into the lists of the camera, each of its parts into the pass it belongs to
void ActorAddDraw(void *arg0) {
  GNode *NODE = arg0;
  s32 FLAGS;
  s32 PASS_OF[3];
  u8 LAYER;
  Model8006CFD0 *MODEL;
  void *NEXT;

  NEXT = NODE->next;
  if (NEXT != NULL) {
    ActorAddDraw(NEXT);
  }
  MODEL = (Model8006CFD0 *)ActorGetModel(arg0);
  if ((u8) NODE->col.a != 0) {
    FLAGS = NODE->flags;
    LAYER = NODE->LAYER;
    PASS_OF[PASS_OPAQUE] = PASS_OPAQUE;
    PASS_OF[PASS_CUTOUT] = PASS_CUTOUT;
    PASS_OF[PASS_TRANSLUCENT] = PASS_TRANSLUCENT;
    if (FLAGS & (NODE_ALL_TRANSLUCENT | NODE_ALL_CUTOUT | NODE_ALL_OPAQUE | NODE_TRANSLUCENT)) {
      if (FLAGS & NODE_ALL_OPAQUE) {
        PASS_OF[0] = PASS_OF[1] = PASS_OF[2] = PASS_OPAQUE;
      }
      if (FLAGS & NODE_ALL_CUTOUT) {
        PASS_OF[0] = PASS_OF[1] = PASS_OF[2] = PASS_CUTOUT;
      }
      if (FLAGS & (NODE_ALL_TRANSLUCENT | NODE_TRANSLUCENT)) {
        PASS_OF[0] = PASS_OF[1] = PASS_OF[2] = PASS_TRANSLUCENT;
      }
    }
    if ((FLAGS & NODE_TRANSLUCENT) && ((u32) ((FLAGS & NODE_DEPTH_MODE) - NODE_DEPTH_FIRST) == 0U)) {
      if (PORT_PTR(Mesh803755A4, MODEL->lists[PASS_OPAQUE]) != NULL) {
        CameraAddDrawAt(PASS_TRANSLUCENT, (s32) LAYER, ActorDrawOpaqueDepth, (sptr) arg0);
      }
      if (PORT_PTR(Mesh803755A4, MODEL->lists[PASS_CUTOUT]) != NULL) {
        CameraAddDrawAt(PASS_TRANSLUCENT, (s32) LAYER, ActorDrawCutoutDepth, (sptr) arg0);
      }
    }
    if (PORT_PTR(Mesh803755A4, MODEL->lists[PASS_OPAQUE]) != NULL) {
      CameraAddDrawAt(PASS_OF[PASS_OPAQUE], (s32) LAYER, ActorDrawOpaque, (sptr) arg0);
    }
    if (PORT_PTR(Mesh803755A4, MODEL->lists[PASS_CUTOUT]) != NULL) {
      CameraAddDrawAt(PASS_OF[PASS_CUTOUT], (s32) LAYER, ActorDrawCutout, (sptr) arg0);
    }
    if (PORT_PTR(Mesh803755A4, MODEL->lists[PASS_TRANSLUCENT]) != NULL) {
      CameraAddDrawAt(PASS_OF[PASS_TRANSLUCENT], (s32) LAYER, ActorDrawTranslucent, (sptr) arg0);
    }
    if (NODE->PARTICLES != NULL) {
      ActorAddParticleDraw(arg0);
    }
  }
}
