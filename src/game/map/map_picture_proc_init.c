#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_look_literals.h"
#include "game/map/map_pool.h"
#include "game/map/map_literals.h"

#include "game/map/map_strings.h"
#ifndef __MWERKS__
#include "game/gfx/camera_record.h"
#endif
#include "game/map/map_picture_work.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/GCamera.h"
#include "game/proto/arena.h"
#pragma opt_propagation off
#pragma opt_common_subs off

#ifdef PORT_GAME_SDK
void C_MTXPerspective(void *, f32, f32, f32, f32);
#endif

#include "game/vec3.h"

#include "game/map/map_vector_table.h"
#include "game/gfx/display_flags.h"

extern const f32 lbl_80377244;
extern const f32 lbl_80377248;
extern const f32 lbl_8037724C;
extern const f32 lbl_80377250;
extern const f32 lbl_80377254;
extern const f32 lbl_80377258;

static inline void setVec(Vec *TO, Vec FROM) {
  TO->x = FROM.x;
  TO->y = FROM.y;
  TO->z = FROM.z;
}

// a camera of its own for the picture of the map
void MapPictureProcInit(u8 *PROC) {
  f32 PROJECTION[4][4];
  Anchor80273350 *VECTORS;
  Cam80375590 *CAMERA;
  const s32 CAPACITY = 0x400;

  VECTORS = VECTORS_80273350;
  ((ProcessCameraProc *)PROC)->W.PREVIOUS = CameraGet();
  CAMERA = ArenaAllocForFile(-(s32)sizeof(*CAMERA), MAP_STRING(EMPTY), 0);
  CameraSet((sptr)CAMERA);
  CAMERA->flags = 2;
  CameraSetScissor(0, 0, 0x260, 0x1C0);
  CameraSetViewport(lbl_803771F4, lbl_803771F4, lbl_80377244, lbl_80377248);
  CameraSetDepth(lbl_80377220, lbl_8037724C);
  C_MTXPerspective(PROJECTION, lbl_80377250, CAMERA->VIEWPORT[2] / CAMERA->VIEWPORT[3], CAMERA->NEAREST, CAMERA->FURTHEST);
  CameraSetProjection(PROJECTION, 1);
  setVec(&CAMERA->pos, VECTOR_80273350(VECTORS, 5));
  setVec(&CAMERA->at, VECTOR_80273350(VECTORS, 6));
  setVec(&CAMERA->up, VECTOR_80273350(VECTORS, 7));
  CAMERA->fF8 = lbl_80377254;
  CAMERA->fFC.x = lbl_803771F4;
  CAMERA->fFC.y = lbl_803771F4;
  CAMERA->fFC.z = lbl_803771F4;
  CAMERA->FIELD_OF_VIEW = lbl_80377250;
  CAMERA->aspect = lbl_80377258;
  CameraLookAt(&CAMERA->pos, &CAMERA->up, &CAMERA->at);
  CAMERA->pool = ArenaAllocForFile(-CAPACITY * (s32)sizeof(*CAMERA->pool), MAP_STRING(EMPTY), 0);
  CAMERA->max = CAPACITY;
  CameraClearDrawLists(CAMERA);
  ((ProcessCameraProc *)PROC)->W.CAMERA = CAMERA;
  lbl_80376554 |= 8;
}
