#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#pragma push
#pragma cplusplus on
#ifdef __MWERKS__
extern "C" {
#endif
#include "game/widget/scene_widget_record.h"
#ifdef __MWERKS__
}
#endif
#pragma pop
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#ifdef PORT_AURORA
#include <new>
#else
#include <cstring>
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif
#include "game/proto/scene_widget.h"
#include "game/proto/GCamera.h"
#include "game/proto/widget.h"

#include "game/vec3.h"

// the widgets with a place in the scene, actors and cameras (scene_widget_record.h): their setters, and the moves from here to there. TIMING of
// a move is the speed, what a tick adds to it, and the speed at which that ends. MOVE_TICKS only counts once the speed stays the same

#ifdef PORT_GAME_SDK
f32 PSVECDistance(Vec *, Vec *);
void PSVECNormalize(Vec *, Vec *);
void PSVECScale(Vec *, Vec *, f32);
void PSVECSubtract(Vec *, Vec *, Vec *);
void PSMTX44MultVec(void *, Vec *, Vec *);
#endif

static inline void add_to(SceneVec3 *SUM, f32 X, f32 Y, f32 Z) {
  SUM->x += X;
  SUM->y += Y;
  SUM->z += Z;
}

static inline void set_vector(Vec *VECTOR, f32 X, f32 Y, f32 Z) {
  VECTOR->x = X;
  VECTOR->y = Y;
  VECTOR->z = Z;
}

// a tick of a move
PORT_C_ENTRY void SceneWidgetMoveOn(SceneWidget800DC430 *SCENE) {
  if (SCENE->MOVE_TICKS != 0) {
    SCENE->VELOCITY.x += SCENE->ACCELERATION.x;
    SCENE->VELOCITY.y += SCENE->ACCELERATION.y;
    SCENE->VELOCITY.z += SCENE->ACCELERATION.z;
    add_to(&SCENE->POSITION, SCENE->VELOCITY.x, SCENE->VELOCITY.y, SCENE->VELOCITY.z);
    SCENE->TIMING.x += SCENE->TIMING.y;
    if (SCENE->TIMING.x >= SCENE->TIMING.z) {
      SCENE->TIMING.x = SCENE->TIMING.z;
      SCENE->ACCELERATION.x = SCENE->ACCELERATION.y = SCENE->ACCELERATION.z = SCENE->TIMING.y = 0.0f;
    }
    if (0.0f == SCENE->TIMING.y) {
      SCENE->MOVE_TICKS--;
    }
    if (SCENE->MOVE_TICKS <= 0) {
      SCENE->MOVE_TICKS = 0;
    }
  }
}

PORT_C_ENTRY s32 SceneWidgetIsMoving(SceneWidget800DC430 *SCENE) {
  return SCENE->MOVE_TICKS != 0;
}

// moves to TARGET in this many ticks, at one speed
PORT_C_ENTRY void SceneWidgetMoveInTicks(SceneWidget800DC430 *SCENE, const SceneVec3 *TARGET, s32 TICKS) {
  Vec FROM;
  Vec TO;
  Vec WAY;
  f32 DISTANCE;

  SCENE->MOVE_TARGET.x = TARGET->x;
  SCENE->MOVE_TARGET.y = TARGET->y;
  SCENE->MOVE_TARGET.z = TARGET->z;
  FROM.x = SCENE->POSITION.x;
  FROM.y = SCENE->POSITION.y;
  FROM.z = SCENE->POSITION.z;
  TO.x = SCENE->MOVE_TARGET.x;
  TO.y = SCENE->MOVE_TARGET.y;
  TO.z = SCENE->MOVE_TARGET.z;
  DISTANCE = PSVECDistance(&TO, &FROM);
  if (!(DISTANCE < 0.1f)) {
    PSVECSubtract(&TO, &FROM, &WAY);
    PSVECNormalize(&WAY, &WAY);
    PSVECScale(&WAY, &WAY, DISTANCE / (f32)TICKS);
    SCENE->VELOCITY.x = WAY.x;
    SCENE->VELOCITY.y = WAY.y;
    SCENE->VELOCITY.z = WAY.z;
    SCENE->ACCELERATION.x = SCENE->ACCELERATION.y = SCENE->ACCELERATION.z = 0.0f;
    SCENE->MOVE_TICKS = TICKS;
    SCENE->TIMING.x = SCENE->TIMING.y = SCENE->TIMING.z = 0.0f;
  }
}

// moves to TARGET with this speed, or with an acceleration up to it. the ticks don't allow for the slow start, so such a move ends too far
PORT_C_ENTRY void SceneWidgetMoveTo(SceneWidget800DC430 *SCENE, const SceneVec3 *TARGET, f32 SPEED, f32 ACCELERATION) {
  Vec FROM;
  Vec TO;
  Vec WAY;
  Vec STEP;
  f32 DISTANCE;

  SCENE->MOVE_TARGET.x = TARGET->x;
  SCENE->MOVE_TARGET.y = TARGET->y;
  SCENE->MOVE_TARGET.z = TARGET->z;
  FROM.x = SCENE->POSITION.x;
  FROM.y = SCENE->POSITION.y;
  FROM.z = SCENE->POSITION.z;
  TO.x = SCENE->MOVE_TARGET.x;
  TO.y = SCENE->MOVE_TARGET.y;
  TO.z = SCENE->MOVE_TARGET.z;
  DISTANCE = PSVECDistance(&TO, &FROM);
  if (DISTANCE < 0.1f) {
    SCENE->VELOCITY.x = 0.0f;
    SCENE->VELOCITY.y = 0.0f;
    SCENE->VELOCITY.z = 0.0f;
    SCENE->ACCELERATION.x = 0.0f;
    SCENE->ACCELERATION.y = 0.0f;
    SCENE->ACCELERATION.z = 0.0f;
    return;
  }
  PSVECSubtract(&TO, &FROM, &WAY);
  PSVECNormalize(&WAY, &WAY);
  if (0.0f == ACCELERATION) {
    PSVECScale(&WAY, &STEP, SPEED);
    SCENE->VELOCITY.x = STEP.x;
    SCENE->VELOCITY.y = STEP.y;
    SCENE->VELOCITY.z = STEP.z;
    SCENE->ACCELERATION.x = SCENE->ACCELERATION.y = SCENE->ACCELERATION.z = 0.0f;
    SCENE->TIMING.x = SCENE->TIMING.y = SCENE->TIMING.z = 0.0f;
    SCENE->MOVE_TICKS = DISTANCE / SPEED;
    return;
  }
  SCENE->VELOCITY.x = 0.0f;
  SCENE->VELOCITY.y = 0.0f;
  SCENE->VELOCITY.z = 0.0f;
  PSVECScale(&WAY, &STEP, ACCELERATION);
  SCENE->ACCELERATION.x = STEP.x;
  SCENE->ACCELERATION.y = STEP.y;
  SCENE->ACCELERATION.z = STEP.z;
  SCENE->TIMING.x = 0.0f;
  SCENE->TIMING.y = ACCELERATION;
  SCENE->TIMING.z = SPEED;
  SCENE->MOVE_TICKS = DISTANCE / SPEED;
}

void SceneWidgetShift(void *OBJECT, f32 X, f32 Y, f32 Z) {
  add_to(&((SceneWidget800DC430 *)OBJECT)->POSITION, X, Y, Z);
}

PORT_C_ENTRY void SceneWidgetSetScale(void *OBJECT, f32 X, f32 Y, f32 Z) {
  SceneWidget800DC430 *SCENE = (SceneWidget800DC430 *)OBJECT;
  SCENE->SCALE.x = X;
  SCENE->SCALE.y = Y;
  SCENE->SCALE.z = Z;
}

PORT_C_ENTRY void SceneWidgetSetDirection(void *OBJECT, f32 X, f32 Y, f32 Z) {
  SceneWidget800DC430 *SCENE = (SceneWidget800DC430 *)OBJECT;
  SCENE->DIRECTION.x = X;
  SCENE->DIRECTION.y = Y;
  SCENE->DIRECTION.z = Z;
}

PORT_C_ENTRY void SceneWidgetSetRotation(void *OBJECT, f32 X, f32 Y, f32 Z) {
  SceneWidget800DC430 *SCENE = (SceneWidget800DC430 *)OBJECT;
  SCENE->ROTATION.x = X;
  SCENE->ROTATION.y = Y;
  SCENE->ROTATION.z = Z;
}

PORT_C_ENTRY void SceneWidgetSetPositionVector(void *OBJECT, void *VECTOR) {
  SceneWidget800DC430 *SCENE = (SceneWidget800DC430 *)OBJECT;
#ifdef __MWERKS__
  const SceneVec3 *POSITION = (const SceneVec3 *)VECTOR;
#else
  SceneVec3 INPUT;
  memcpy(&INPUT, VECTOR, sizeof(INPUT));
  const SceneVec3 *POSITION = &INPUT;
#endif
  SCENE->POSITION.x = POSITION->x;
  SCENE->POSITION.y = POSITION->y;
  SCENE->POSITION.z = POSITION->z;
}

PORT_C_ENTRY void SceneWidgetSetPosition(void *OBJECT, f32 X, f32 Y, f32 Z) {
  SceneWidget800DC430 *SCENE = (SceneWidget800DC430 *)OBJECT;
  SCENE->POSITION.x = X;
  SCENE->POSITION.y = Y;
  SCENE->POSITION.z = Z;
}

// its position as the camera sees it
void SceneWidgetGetViewPosition(Vec *RESULT, u8 *OBJECT) {
  Vec PLACE;
  f32 Z;
  f32 Y;
  const SceneVec3 *POSITION = &((const SceneWidget800DC430 *)OBJECT)->POSITION;
  PLACE.x = POSITION->x;
  PLACE.y = POSITION->y;
  PLACE.z = POSITION->z;
#ifdef PORT_AURORA
  PSMTXMultVec(*CameraGetView(), &PLACE, &PLACE);
#else
  PSMTX44MultVec(*CameraGetView(), &PLACE, &PLACE);
#endif
  Y = PLACE.y;
  Z = PLACE.z;
  RESULT->x = PLACE.x;
  RESULT->y = Y;
  RESULT->z = Z;
}

// and on the screen, from -1 to 1
void SceneWidgetGetScreenPosition(Vec *RESULT, u8 *OBJECT) {
  Vec PLACE;
  f32 Z;
  f32 Y;
  const SceneVec3 *POSITION = &((const SceneWidget800DC430 *)OBJECT)->POSITION;
  PLACE.x = POSITION->x;
  PLACE.y = POSITION->y;
  PLACE.z = POSITION->z;
#ifdef PORT_AURORA
  C_MTX44MultVec(*CameraGetViewProjection(), &PLACE, &PLACE);
#else
  PSMTX44MultVec(*CameraGetViewProjection(), &PLACE, &PLACE);
#endif
  Y = PLACE.y;
  Z = PLACE.z;
  RESULT->x = PLACE.x;
  RESULT->y = Y;
  RESULT->z = Z;
}

#pragma push
#pragma cplusplus on
#include "game/proto/scene_widget.h"
#include "game/proto/widget.h"

struct SceneVector {
  f32 X, Y, Z;
  SceneVector() {}
  SceneVector(f32 A, f32 B, f32 C) {
    X = A;
    Y = B;
    Z = C;
  }
};

#include "game/widget/scene_widget_literals.h"
extern "C" {
#ifdef PORT_GAME_SDK
void PSMTXRotRad(f32 (*)[4], s32, f32);
void PSMTXMultVec(f32 (*)[4], SceneVector *, SceneVector *);
#endif

// turns DIRECTION to where the widget looks now, by its angle around the upright axis
SceneVector SceneWidgetUpdateDirection(SceneWidget800DC430 *SCENE) {
  SceneVector AHEAD;
  f32 TURN[3][4];
  AHEAD.X = 0.0f;
  AHEAD.Y = 0.0f;
  AHEAD.Z = lbl_80378210;
  PSMTXRotRad(TURN, 'Y', lbl_80378214 * SCENE->ROTATION.y);
#ifdef PORT_AURORA
  Vec DIRECTION = {AHEAD.X, AHEAD.Y, AHEAD.Z};
  PSMTXMultVec(TURN, &DIRECTION, &DIRECTION);
  AHEAD.X = DIRECTION.x;
  AHEAD.Y = DIRECTION.y;
  AHEAD.Z = DIRECTION.z;
#else
  PSMTXMultVec(TURN, &AHEAD, &AHEAD);
#endif
  SCENE->DIRECTION.x = AHEAD.X;
  SCENE->DIRECTION.y = AHEAD.Y;
  SCENE->DIRECTION.z = AHEAD.Z;
  return SceneVector(SCENE->DIRECTION.x, SCENE->DIRECTION.y, SCENE->DIRECTION.z);
}
}
#pragma pop

void SceneWidgetGetDirection(Vec *RESULT, u8 *OBJECT) {
  const SceneWidget800DC430 *SCENE = (const SceneWidget800DC430 *)OBJECT;
  set_vector(RESULT, SCENE->DIRECTION.x, SCENE->DIRECTION.y, SCENE->DIRECTION.z);
}

void SceneWidgetGetRotation(Vec *RESULT, u8 *OBJECT) {
  const SceneWidget800DC430 *SCENE = (const SceneWidget800DC430 *)OBJECT;
  set_vector(RESULT, SCENE->ROTATION.x, SCENE->ROTATION.y, SCENE->ROTATION.z);
}

// its position on the ground
PORT_C_ENTRY void SceneWidgetGetGroundPosition(Vec *RESULT, u8 *OBJECT) {
  const SceneWidget800DC430 *SCENE = (const SceneWidget800DC430 *)OBJECT;
  set_vector(RESULT, SCENE->POSITION.x, 0.0f, SCENE->POSITION.z);
}

// the same, but an actor has another function here (slot 12) that takes the point from its model
PORT_C_ENTRY void SceneWidgetGetStandPoint(Vec *RESULT, u8 *OBJECT) {
  const SceneWidget800DC430 *SCENE = (const SceneWidget800DC430 *)OBJECT;
  set_vector(RESULT, SCENE->POSITION.x, 0.0f, SCENE->POSITION.z);
}

void SceneWidgetGetPosition(Vec *RESULT, u8 *OBJECT) {
  const SceneWidget800DC430 *SCENE = (const SceneWidget800DC430 *)OBJECT;
  set_vector(RESULT, SCENE->POSITION.x, SCENE->POSITION.y, SCENE->POSITION.z);
}

#pragma push
#pragma cplusplus on
#include "game/widget/texdb_class_views.h"
PORT_C_BEGIN
extern char SCENE_WIDGET_STRINGS[];
PORT_C_END
#define POS_KEY SCENE_WIDGET_STRINGS // "pos"
#define ROT_KEY (SCENE_WIDGET_STRINGS + 4) // "rot"
#define SCALE_KEY (SCENE_WIDGET_STRINGS + 8) // "scale"

#ifndef __MWERKS__
SceneWidget800DC430::SceneWidget800DC430(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Widget800DFFEC(SOURCE, CONFIG), POSITION(), ROTATION(), DIRECTION(),
    SCALE(), MOVE_TARGET(), VELOCITY(), ACCELERATION(), MOVE_TICKS(0), TIMING() {
  const CfgVal POS = port_texdb_value(CONFIG, POS_KEY);
  POSITION = {POS.fs[0], POS.fs[1], POS.fs[2]};
  const CfgVal ROT = port_texdb_value(CONFIG, ROT_KEY);
  ROTATION = {ROT.fs[0], ROT.fs[1], ROT.fs[2]};
  const CfgVal SCALE_VALUE = port_texdb_value(CONFIG, SCALE_KEY);
  if (SCALE_VALUE.w[0] == 0 && SCALE_VALUE.w[1] == 0 && SCALE_VALUE.w[2] == 0) {
    SCALE = {lbl_80378210, lbl_80378210, lbl_80378210};
  } else {
    SCALE = {SCALE_VALUE.fs[0], SCALE_VALUE.fs[1], SCALE_VALUE.fs[2]};
  }
}

SceneWidget800DC430::SceneWidget800DC430(ResIface *SOURCE, const StrRaw &KIND, const StrRaw &LABEL, const StrRaw &LAYER_LABEL)
  : Widget800DFFEC(SOURCE, KIND, LABEL, LAYER_LABEL), POSITION(), ROTATION(), DIRECTION(),
    MOVE_TARGET(), VELOCITY(), ACCELERATION(), MOVE_TICKS(0), TIMING() {
  SCALE = {lbl_80378210, lbl_80378210, lbl_80378210};
}

PORT_C_ENTRY void port_scene_init(SceneWidget800DC430 *SCENE, ResIface *RES, Rec800C9A50 *CONFIG) {
  ::new (SCENE) SceneWidget800DC430(RES, CONFIG);
}

#endif

// makes the widget from its entry in a layout file, "scale" is 1 when the entry doesn't have it
#ifdef __MWERKS__
extern "C" SceneWidget800DC430 *SceneWidgetCreateFromConfig(SceneWidget800DC430 *SCENE, void *SOURCE, void *CONFIG) {
  CfgVal VALUE;

  WidgetCreateFromConfig(&SCENE->WIDGET, (struct ResIface *)SOURCE, CONFIG);
  SCENE->WIDGET.VT = STATIC_VTABLE(SCENE_WIDGET_VTABLE);
  SCENE->MOVE_TARGET.x = SCENE->MOVE_TARGET.y = SCENE->MOVE_TARGET.z = 0.0f;
  SCENE->VELOCITY.x = SCENE->VELOCITY.y = SCENE->VELOCITY.z = 0.0f;
  SCENE->ACCELERATION.x = SCENE->ACCELERATION.y = SCENE->ACCELERATION.z = 0.0f;
  VALUE = TexDbFind(CONFIG, Str(POS_KEY));
  SCENE->POSITION.x = VALUE.fs[0];
  SCENE->POSITION.y = VALUE.fs[1];
  SCENE->POSITION.z = VALUE.fs[2];
  VALUE = TexDbFind(CONFIG, Str(ROT_KEY));
  SCENE->ROTATION.x = VALUE.fs[0];
  SCENE->ROTATION.y = VALUE.fs[1];
  SCENE->ROTATION.z = VALUE.fs[2];
  SCENE->MOVE_TICKS = 0;
  VALUE = TexDbFind(CONFIG, Str(SCALE_KEY));
  if (VALUE.w[0] == 0 && VALUE.w[1] == 0 && VALUE.w[2] == 0) {
    SCENE->SCALE.x = SCENE->SCALE.y = SCENE->SCALE.z = lbl_80378210;
  } else {
    SCENE->SCALE.x = VALUE.fs[0];
    SCENE->SCALE.y = VALUE.fs[1];
    SCENE->SCALE.z = VALUE.fs[2];
  }
  return SCENE;
}
#else
PORT_C_ENTRY void *SceneWidgetCreateFromConfig(void *OBJECT, void *RES, void *CONFIG) {
  port_scene_init(static_cast<SceneWidget800DC430 *>(OBJECT), static_cast<ResIface *>(RES), static_cast<Rec800C9A50 *>(CONFIG));
  return OBJECT;
}
#endif
#pragma pop

struct ResIface;
struct StrRaw;
PORT_C_BEGIN
Widget800DFFEC *WidgetCreate(Widget800DFFEC *, struct ResIface *, const struct StrRaw *, const struct StrRaw *, const struct StrRaw *);
PORT_C_END

// makes one without an entry, with a class, a name and a layer
#ifdef __MWERKS__
void *SceneWidgetCreate(void *OBJECT, sptr SOURCE, sptr KIND, sptr LABEL, sptr LAYER_LABEL) {
  SceneWidget800DC430 *SCENE = (SceneWidget800DC430 *)OBJECT;
  WidgetCreate(&SCENE->WIDGET, (struct ResIface *)SOURCE, (const struct StrRaw *)KIND, (const struct StrRaw *)LABEL,
    (const struct StrRaw *)LAYER_LABEL);
  SCENE->WIDGET.VT = STATIC_VTABLE(SCENE_WIDGET_VTABLE);
  SCENE->MOVE_TARGET.x = SCENE->MOVE_TARGET.y = SCENE->MOVE_TARGET.z = 0.0f;
  SCENE->VELOCITY.x = SCENE->VELOCITY.y = SCENE->VELOCITY.z = 0.0f;
  SCENE->ACCELERATION.x = SCENE->ACCELERATION.y = SCENE->ACCELERATION.z = 0.0f;
  SCENE->POSITION.x = SCENE->POSITION.y = SCENE->POSITION.z = 0.0f;
  SCENE->ROTATION.x = SCENE->ROTATION.y = SCENE->ROTATION.z = 0.0f;
  SCENE->SCALE.x = SCENE->SCALE.y = SCENE->SCALE.z = lbl_80378210;
  SCENE->MOVE_TICKS = 0;
  return OBJECT;
}
#else
PORT_C_ENTRY void *SceneWidgetCreate(void *OBJECT, sptr SOURCE, sptr KIND, sptr LABEL, sptr LAYER_LABEL) {
  return ::new (OBJECT) SceneWidget800DC430((ResIface *)SOURCE, *(const StrRaw *)KIND,
    *(const StrRaw *)LABEL, *(const StrRaw *)LAYER_LABEL);
}

void SceneWidget800DC430::v6(void *) {
  SceneWidgetMoveOn(this);
}

void SceneWidget800DC430::v7(f32 X, f32 Y, f32 Z) {
  POSITION = {X, Y, Z};
}

void SceneWidget800DC430::v8(const SceneVec3 *VALUE) {
  POSITION = *VALUE;
}

void SceneWidget800DC430::v9(f32 X, f32 Y, f32 Z) {
  ROTATION = {X, Y, Z};
}

void SceneWidget800DC430::v10(f32 X, f32 Y, f32 Z) {
  DIRECTION = {X, Y, Z};
}

void SceneWidget800DC430::v11(f32 X, f32 Y, f32 Z) {
  SCALE = {X, Y, Z};
}

SceneVec3 SceneWidget800DC430::v12(u8) {
  return SceneVec3{POSITION.x, 0.0f, POSITION.z};
}

SceneVec3 SceneWidget800DC430::v13() {
  return SceneVec3{POSITION.x, 0.0f, POSITION.z};
}

void SceneWidget800DC430::v14(const SceneVec3 *TARGET, f32 SPEED, f32 ACCELERATION) {
  SceneWidgetMoveTo(this, TARGET, SPEED, ACCELERATION);
}

void SceneWidget800DC430::v15(const SceneVec3 *TARGET, s32 TICKS) {
  SceneWidgetMoveInTicks(this, TARGET, TICKS);
}

s32 SceneWidget800DC430::v16() {
  return MOVE_TICKS != 0;
}

void SceneWidget800DC430::v17() {}
#endif
