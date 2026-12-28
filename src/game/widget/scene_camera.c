#include "m2c/m2c_prelude.h"
#include "game/widget/camera_widget_vtbl.h"
#include "game/proto/scene_actor_functions.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/widget/camera_widget.h"
#ifndef __MWERKS__
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#include "game/gfx/camera_record.h"
#include "game/widget/tex_db_record.h"
#include "game/widget/res_iface.h"
#include "game/str_lifecycle.h"
#endif
#include "game/proto/scene_camera.h"
#include "game/proto/GCamera.h"
#pragma force_active off
extern const f32 lbl_8037830C;
extern const f32 lbl_80378310;
extern const f32 lbl_80378314;
extern const f32 lbl_80378318;
extern const f32 lbl_8037831C;

/* tu file SceneCameraEndShake */
#pragma push
#pragma force_active on
// lets a shake that has no end fade away over a second
void SceneCameraEndShake(void *CAMERA, f32 POWER) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  WIDGET->SHAKE_DELTA = (f32) (lbl_8037830C * POWER);
  WIDGET->SHAKE_FRAMES = 60;
}
#pragma pop

/* tu file SceneCameraShake */
#pragma push
#pragma force_active on
// shakes the camera and gets weaker until it stops. with -1 TICKS it goes on, and no other shake replaces it
void SceneCameraShake(void *CAMERA, s32 TICKS, s32 VERTICAL, f32 POWER, f32 SPEED) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  s32 FRAMES;

  FRAMES = TICKS;
  if ((s32) WIDGET->SHAKE_FRAMES <= 999) {
    WIDGET->SHAKE_AMPLITUDE = (f32) (lbl_80378310 * POWER);
    if (FRAMES != -1) {
      WIDGET->SHAKE_DELTA = (f32) (lbl_8037830C * POWER);
    } else {
      FRAMES = 9999999;
      WIDGET->SHAKE_DELTA = 0.0f;
    }
    WIDGET->SHAKE_STEP = SPEED;
    WIDGET->SHAKE_FRAMES = FRAMES;
    WIDGET->SHAKE_VERTICAL = VERTICAL;
  }
}
#pragma pop

/* tu file SceneCameraShakeUpdate */
#pragma push
#ifdef PORT_GAME_SDK
double sin(double);
#endif

#pragma force_active on
// the shake of this tick
PORT_C_ENTRY void SceneCameraShakeUpdate(void *CAMERA) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  if (WIDGET->SHAKE_FRAMES > 0) {
    if (WIDGET->SHAKE_VERTICAL != 0) {
      WIDGET->SHAKE_Y = WIDGET->SHAKE_AMPLITUDE * (f32)sin(WIDGET->SHAKE_PHASE);
      WIDGET->SHAKE_X = 0.0f;
    } else {
      WIDGET->SHAKE_X = WIDGET->SHAKE_AMPLITUDE * (f32)sin(WIDGET->SHAKE_PHASE);
      WIDGET->SHAKE_Y = 0.0f;
    }
    WIDGET->SHAKE_PHASE += WIDGET->SHAKE_STEP;
    WIDGET->SHAKE_AMPLITUDE += WIDGET->SHAKE_DELTA;
    if (WIDGET->SHAKE_AMPLITUDE < 0.0f) {
      WIDGET->SHAKE_AMPLITUDE = 0.0f;
    }
    WIDGET->SHAKE_FRAMES--;
  }
}
#pragma pop

/* tu file SceneCameraGetAnimation */
#pragma push
#pragma force_active on
// the animation that moves it
void *SceneCameraGetAnimation(void *OBJECT) {
  return ((Widget800E9CB0 *)OBJECT)->ANIMATION;
}
#pragma pop

/* tu file SceneCameraSetAnimation */
#pragma push
#pragma force_active on
void SceneCameraSetAnimation(void *OBJECT, sptr ANIMATION) {
  ((Widget800E9CB0 *)OBJECT)->ANIMATION = (struct Widget801CE440 *)ANIMATION;
}
#pragma pop

/* tu file SceneCameraMoves */
#pragma push
#pragma force_active on
// whether it is still on its way to a new view
u8 SceneCameraMoves(void *CAMERA) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  if (((s32) WIDGET->OFFSET_INTERP.TICKS_LEFT != 0) || ((s32) WIDGET->ROTATION_INTERP.TICKS_LEFT != 0) || ((s32) WIDGET->DISTANCE_INTERP.TICKS_LEFT != 0)) {
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file SceneCameraMoveTo */
#pragma push
PORT_C_BEGIN
void InterpMoveTo(Interp800DF95C *STATE, f32 X, f32 Y, f32 Z, s32 FRAMES);
void CopyVec2(void *STATE, f32 *X, f32 *Y, f32 Z);
PORT_C_END

#pragma force_active on
// sends it to a new view over some ticks. an offset of 0, 0, 0 keeps the one it has
PORT_C_ENTRY void SceneCameraMoveTo(Widget800E9CB0 *WIDGET, const Vec *OFFSET, const Vec *ROTATION, s32 FRAMES, f32 DISTANCE) {
  SceneWidget800DC430 *SCENE = WIDGET_SCENE(WIDGET);
  if (OFFSET->x != 0.0f || OFFSET->y != 0.0f || OFFSET->z != 0.0f) {
    InterpMoveTo(&WIDGET->OFFSET_INTERP, OFFSET->x, OFFSET->y, OFFSET->z, FRAMES);
  }
  InterpMoveTo(&WIDGET->ROTATION_INTERP, ROTATION->x, ROTATION->y, ROTATION->z, FRAMES);
  InterpMoveTo(&WIDGET->DISTANCE_INTERP, DISTANCE, 0.0f, 0.0f, FRAMES);
  CopyVec2(&WIDGET->OFFSET_INTERP, &WIDGET->OFFSET.x, &WIDGET->OFFSET.y, WIDGET->OFFSET.z);
  CopyVec2(&WIDGET->ROTATION_INTERP, &SCENE->ROTATION.x, &SCENE->ROTATION.y, SCENE->ROTATION.z);
  CopyFloat(&WIDGET->DISTANCE_INTERP.NOW.x, &WIDGET->DISTANCE);
}
#pragma pop

/* tu file SceneCameraMoveOn */
#pragma push
#pragma force_active on
// its movement of this tick: what it looks at, then the offset, the rotation and the distance
PORT_C_ENTRY void SceneCameraMoveOn(Widget800E9CB0 *WIDGET) {
  SceneWidget800DC430 *SCENE = WIDGET_SCENE(WIDGET);
  s32 REMAINING;

  if (SCENE->MOVE_TICKS != 0) {
    WIDGET->TARGET.x = WIDGET->TARGET.x + SCENE->VELOCITY.x;
    WIDGET->TARGET.y = WIDGET->TARGET.y + SCENE->VELOCITY.y;
    WIDGET->TARGET.z = WIDGET->TARGET.z + SCENE->VELOCITY.z;
    REMAINING = SCENE->MOVE_TICKS - 1;
    SCENE->MOVE_TICKS = REMAINING;
    if (REMAINING <= 0) {
      WIDGET->TARGET.x = SCENE->MOVE_TARGET.x;
      WIDGET->TARGET.y = SCENE->MOVE_TARGET.y;
      WIDGET->TARGET.z = SCENE->MOVE_TARGET.z;
      SCENE->MOVE_TICKS = 0;
    }
  }
  if (WIDGET->OFFSET_INTERP.TICKS_LEFT != 0) {
    InterpUpdate(&WIDGET->OFFSET_INTERP);
    CopyVec2(&WIDGET->OFFSET_INTERP, &WIDGET->OFFSET.x, &WIDGET->OFFSET.y, WIDGET->OFFSET.z);
  }
  if (WIDGET->ROTATION_INTERP.TICKS_LEFT != 0) {
    InterpUpdate(&WIDGET->ROTATION_INTERP);
    CopyVec2(&WIDGET->ROTATION_INTERP, &SCENE->ROTATION.x, &SCENE->ROTATION.y, SCENE->ROTATION.z);
  }
  if (WIDGET->DISTANCE_INTERP.TICKS_LEFT != 0) {
    InterpUpdate(&WIDGET->DISTANCE_INTERP);
    CopyFloat(&WIDGET->DISTANCE_INTERP.NOW.x, &WIDGET->DISTANCE);
  }
}
#pragma pop

/* tu file SceneCameraMoveTargetTo */
#pragma push
#include "game/vec3.h"
#ifdef PORT_GAME_SDK
f32 PSVECDistance(const Vec *A, const Vec *B);
void PSVECNormalize(const Vec *SOURCE, Vec *DEST);
void PSVECScale(const Vec *SOURCE, Vec *DEST, f32 FACTOR);
void PSVECSubtract(const Vec *A, const Vec *B, Vec *DEST);
#endif

#pragma force_active on
// moves what it looks at to a point, SPEED for each tick. closer than one step it doesn't move at all
PORT_C_ENTRY void SceneCameraMoveTargetTo(Widget800E9CB0 *CAMERA, const Vec *POINT, f32 SPEED) {
    Vec FROM;
    Vec TO;
    Vec STEP;
    f32 DISTANCE;

    CAMERA->MOVE_TARGET.x = POINT->x;
    CAMERA->MOVE_TARGET.y = POINT->y;
    CAMERA->MOVE_TARGET.z = POINT->z;
    FROM.x = CAMERA->TARGET.x;
    FROM.y = CAMERA->TARGET.y;
    FROM.z = CAMERA->TARGET.z;
    TO.x = CAMERA->MOVE_TARGET.x;
    TO.y = CAMERA->MOVE_TARGET.y;
    TO.z = CAMERA->MOVE_TARGET.z;
    DISTANCE = PSVECDistance(&TO, &FROM);
    if (DISTANCE < SPEED) {
        CAMERA->MOVE_TICKS = 0;
        return;
    }
    PSVECSubtract(&TO, &FROM, &STEP);
    PSVECNormalize(&STEP, &STEP);
    PSVECScale(&STEP, &STEP, SPEED);
    CAMERA->VELOCITY.x = STEP.x;
    CAMERA->VELOCITY.y = STEP.y;
    CAMERA->VELOCITY.z = STEP.z;
    CAMERA->MOVE_TICKS = DISTANCE / SPEED;
}
#pragma pop

/* tu file SceneCameraGetTargetWidget */
#pragma push
#pragma cplusplus on
#include "game/proto/str_chars.h"

#ifdef __MWERKS__
struct Str {
  u32 a;
  u32 b;
  u32 c;
  Str() {
    b = 0;
    a = 0;
    c = 0;
    b = 0;
  }
};

struct SceneLayout {
  u8 PAD0[0x10];
  virtual void v0();
  virtual void v1();
  virtual s32 find(const char *CLASS, const char *NAME);
};

struct CameraNames {
  SceneLayout *LAYOUT;
  u8 PAD4[0xAC];
  Str NAME;
  Str NAMES[1];
  u8 PADC8[0xE0 - 0xC8];
  s32 INDEX;
};

extern "C" {
void *StrAssign(void *DEST, void *SOURCE, u32 START, u32 LENGTH);
#include "game/proto/str_chars.h"
void __dt__3StrFv(Str *STRING, s32 FLAGS);

#pragma push
#pragma force_active on
// the widget its names pick, the one it looks at
void *SceneCameraGetTargetWidget(CameraNames *CAMERA) {
  Str WANTED;
  sptr FOUND;

  StrAssign(&WANTED, &CAMERA->NAMES[CAMERA->INDEX], 0, -1);
  FOUND = CAMERA->LAYOUT->find(StrChars(&CAMERA->NAME), StrChars(&WANTED));
  __dt__3StrFv(&WANTED, -1);
  return (void *)FOUND;
}
#pragma pop
}
#else
PORT_C_ENTRY void *SceneCameraGetTargetWidget(void *OBJECT) {
  Widget800E9CB0 *WIDGET = static_cast<Widget800E9CB0 *>(OBJECT);
  if (static_cast<u32>(WIDGET->INDEX) >= sizeof(WIDGET->NAMES) / sizeof(WIDGET->NAMES[0])) {
    return NULL;
  }
  return WIDGET->RES->v2(
      WIDGET->NAME.data != NULL ? WIDGET->NAME.data : "",
      WIDGET->NAMES[WIDGET->INDEX].data != NULL ? WIDGET->NAMES[WIDGET->INDEX].data : "");
}
#endif
#pragma pop

/* tu file SceneCameraSelectTarget */
#pragma push
#pragma force_active on
// which of its three names counts
void SceneCameraSelectTarget(void *CAMERA, s32 INDEX) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  WIDGET->INDEX = INDEX;
}
#pragma pop

/* tu file SceneCameraPointsForward */
#pragma push
#pragma force_active on
// whether it stays where it is and looks along its rotation
u8 SceneCameraPointsForward(void *CAMERA) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  return WIDGET->POINT_FORWARD;
}
#pragma pop

/* tu file SceneCameraSetOffset */
#pragma push
#pragma force_active on
void SceneCameraSetOffset(void *CAMERA, f32 X, f32 Y, f32 Z) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  WIDGET->OFFSET.x = X;
  WIDGET->OFFSET.y = Y;
  WIDGET->OFFSET.z = Z;
}
#pragma pop

/* tu file SceneCameraGetOffset */
#pragma push
#pragma force_active on
void SceneCameraGetOffset(void *OUT, void *CAMERA) {
  SceneVec3 *OFFSET = (SceneVec3 *)OUT;
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  OFFSET->x = (f32) WIDGET->OFFSET.x;
  OFFSET->y = (f32) WIDGET->OFFSET.y;
  OFFSET->z = (f32) WIDGET->OFFSET.z;
}
#pragma pop

/* tu file SceneCameraSetDistance */
#pragma push
PORT_C_BEGIN
void InterpSet(void *STATE, f32 X, f32 Y, f32 Z);
PORT_C_END

#pragma force_active on
// sets its distance at once
void SceneCameraSetDistance(u8 *CAMERA, f32 DISTANCE) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  WIDGET->DISTANCE = DISTANCE;
  InterpSet(&WIDGET->DISTANCE_INTERP, DISTANCE, 0.0f, 0.0f);
}
#pragma pop

/* tu file SceneCameraGetDistance */
#pragma push
#pragma force_active on
f32 SceneCameraGetDistance(void *CAMERA) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  return WIDGET->DISTANCE;
}
#pragma pop

/* tu file SceneCameraSetTarget */
#pragma push
// plain C member-wise copy: in C++ the struct assignment defers the function to the end of a merged tu
#pragma force_active on
PORT_C_ENTRY void SceneCameraSetTarget(Widget800E9CB0 *CAMERA, const SceneVec3 *POINT, s32 UNUSED) {
  CAMERA->TARGET.x = POINT->x;
  CAMERA->TARGET.y = POINT->y;
  CAMERA->TARGET.z = POINT->z;
}
#pragma pop

/* tu file SceneCameraIsOn */
#pragma push
#pragma force_active on
u8 SceneCameraIsOn(void *CAMERA) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  return WIDGET->ENABLED;
}
#pragma pop

/* tu file SceneCameraTurnOff */
#pragma push
#pragma force_active on
void SceneCameraTurnOff(void *CAMERA) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  WIDGET->ENABLED = 0;
}
#pragma pop

/* tu file SceneCameraTurnOn */
#pragma push
#pragma force_active on
void SceneCameraTurnOn(void *CAMERA) {
  Widget800E9CB0 *WIDGET = (Widget800E9CB0 *)CAMERA;
  WIDGET->ENABLED = 1;
}
#pragma pop

/* tu file SceneCameraApply */
#pragma push
#pragma cplusplus on

#include "game/mtx.h"

#ifdef __MWERKS__
struct Point {
  f32 x, y, z;
  Point &operator=(const Point &OTHER) { x = OTHER.x; y = OTHER.y; z = OTHER.z; return *this; }
};

#include "game/strraw.h"

struct SceneItem;

struct WidgetFinder {
  u8 PAD0[0x10];
  virtual void v0();
  virtual void v1();
  virtual SceneItem *find(char *CLASS, char *NAME);
};

struct SceneItem {
  u8 PAD0[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual Point position();
};

struct ViewCamera {
  u8 PAD0[0xD4];
  Point EYE;
  Point TARGET;
  Point UP;
};

// the camera widget again, with a vector class whose assignment shows in the code
struct CameraWidget {
  WidgetFinder *LAYOUT;
  u8 PAD4[0x48 - 4];
  Point POSITION;
  f32 ROTATION_X;
  f32 ROTATION_Y;
  u8 PAD5C[4];
  Point DIRECTION;
  u8 PAD6C[0xAC - 0x6C];
  u8 ENABLED;
  u8 PADAD[3];
  StrRaw NAME;
  StrRaw NAMES[3];
  s32 INDEX;
  Point TARGET;
  Point OFFSET;
  u8 ORBIT;
  u8 POINT_FORWARD;
  u8 PADFE[0x104 - 0xFE];
  f32 DISTANCE;
  u8 PAD108[0x118 - 0x108];
  f32 SHAKE_X;
  f32 SHAKE_Y;
  u8 PAD120[0x128 - 0x120];
  ViewCamera *CAMERA;
  SceneItem *FOUND;
};

extern "C" {
#ifdef PORT_GAME_SDK
void PSMTXRotRad(Mtx MATRIX, s32 AXIS, f32 ANGLE);
#endif
s32 StrCompare(const StrRaw *STRING, u32 START, u32 LENGTH, const char *TEXT, u32 TEXT_LENGTH);
#ifdef PORT_GAME_SDK
void PSMTXMultVec(Mtx MATRIX, Point *SOURCE, Point *DEST);
void PSVECAdd(Point *A, Point *B, Point *SUM);
u32 strlen(const char *TEXT);
#endif
extern char lbl_8027B718[];

static inline s32 compare(const StrRaw *STRING, const char *TEXT) {
  u32 LENGTH = strlen(TEXT);
  return StrCompare(STRING, 0, STRING->size, TEXT, LENGTH);
}

#pragma push
#pragma force_active on
// hands its view to the camera of the scene, when it is the one that is on
void SceneCameraApply(CameraWidget *CAMERA) {
  Mtx FORWARD_X;
  Mtx FORWARD_Y;
  Mtx ORBIT_X;
  Mtx ORBIT_Y;
  StrRaw WANTED;
#ifdef PORT_AURORA
  Vec EYE;
  Vec FORWARD;
  Vec BACK;
  Vec CENTRE;
#else
  Point EYE;
  Point FORWARD;
  Point BACK;
  Point CENTRE;
#endif

  WANTED.cap = 0;
  WANTED.size = 0;
  WANTED.data = 0;
  WANTED.cap = 0;
  if (CAMERA->ENABLED == 0) {
    (*(void (*)(StrRaw *STRING, s32 FLAGS))&(*(void (*)(StrRaw *STRING, s32 FLAGS))&__dt__3StrFv))(&WANTED, -1);
    return;
  }
  if (CAMERA->POINT_FORWARD != 0) {
    // it looks at the point one step ahead
    EYE.x = CAMERA->POSITION.x;
    EYE.y = CAMERA->POSITION.y;
    EYE.z = CAMERA->POSITION.z;
    FORWARD.x = 0.0f;
    FORWARD.y = 0.0f;
    FORWARD.z = lbl_80378314;
    PSMTXRotRad(FORWARD_X, 'X', lbl_80378318 * CAMERA->ROTATION_X);
    PSMTXRotRad(FORWARD_Y, 'Y', lbl_80378318 * CAMERA->ROTATION_Y);
    PSMTXMultVec(FORWARD_X, &FORWARD, &FORWARD);
    PSMTXMultVec(FORWARD_Y, &FORWARD, &FORWARD);
    CAMERA->DIRECTION.x = FORWARD.x;
    CAMERA->DIRECTION.y = FORWARD.y;
    CAMERA->DIRECTION.z = FORWARD.z;
    PSVECAdd(&EYE, &FORWARD, &FORWARD);
    CAMERA->TARGET.x = FORWARD.x;
    CAMERA->TARGET.y = FORWARD.y;
    CAMERA->TARGET.z = FORWARD.z;
  } else {
    // it follows the widget its names pick
    if (compare(&CAMERA->NAME, lbl_8027B718) != 0 && compare(&CAMERA->NAMES[0], lbl_8027B718) != 0) {
      StrAssign(&WANTED, &CAMERA->NAMES[CAMERA->INDEX], 0, -1);
      CAMERA->FOUND = CAMERA->LAYOUT->find(StrChars(&CAMERA->NAME), StrChars(&WANTED));
      if (CAMERA->FOUND != 0) {
        CAMERA->TARGET = CAMERA->FOUND->position();
      }
    } else {
      CAMERA->FOUND = 0;
    }
    if (CAMERA->ORBIT != 0) {
      BACK.x = 0.0f;
      BACK.y = 0.0f;
      BACK.z = -CAMERA->DISTANCE;
      CENTRE.x = CAMERA->TARGET.x + CAMERA->OFFSET.x;
      CENTRE.y = CAMERA->TARGET.y + CAMERA->OFFSET.y;
      CENTRE.z = CAMERA->TARGET.z + CAMERA->OFFSET.z;
      PSMTXRotRad(ORBIT_X, 'X', lbl_80378318 * CAMERA->ROTATION_X);
      PSMTXRotRad(ORBIT_Y, 'Y', lbl_80378318 * CAMERA->ROTATION_Y);
      PSMTXMultVec(ORBIT_X, &BACK, &BACK);
      PSMTXMultVec(ORBIT_Y, &BACK, &BACK);
      PSVECAdd(&BACK, &CENTRE, &BACK);
      CAMERA->POSITION.x = BACK.x;
      CAMERA->POSITION.y = BACK.y;
      CAMERA->POSITION.z = BACK.z;
    }
  }
  CAMERA->CAMERA->TARGET.x = CAMERA->SHAKE_X + (CAMERA->TARGET.x + CAMERA->OFFSET.x);
  CAMERA->CAMERA->TARGET.y = CAMERA->SHAKE_Y + (CAMERA->TARGET.y + CAMERA->OFFSET.y);
  CAMERA->CAMERA->TARGET.z = CAMERA->TARGET.z + CAMERA->OFFSET.z;
  CAMERA->CAMERA->UP.x = 0.0f;
  CAMERA->CAMERA->UP.y = lbl_8037831C;
  CAMERA->CAMERA->UP.z = 0.0f;
  CAMERA->CAMERA->EYE.x = CAMERA->POSITION.x + CAMERA->SHAKE_X;
  CAMERA->CAMERA->EYE.y = CAMERA->POSITION.y + CAMERA->SHAKE_Y;
  CAMERA->CAMERA->EYE.z = CAMERA->POSITION.z;
  CameraLookAt(&CAMERA->CAMERA->EYE, &CAMERA->CAMERA->UP, &CAMERA->CAMERA->TARGET);
  (*(void (*)(StrRaw *STRING, s32 FLAGS))&(*(void (*)(StrRaw *STRING, s32 FLAGS))&__dt__3StrFv))(&WANTED, -1);
}
#pragma pop
}
#else
PORT_C_BEGIN
#ifdef PORT_GAME_SDK
void PSMTXRotRad(Mtx MATRIX, s32 AXIS, f32 ANGLE);
void PSMTXMultVec(Mtx MATRIX, const Vec *SOURCE, Vec *DESTINATION);
#endif
PORT_C_END

PORT_C_ENTRY void SceneCameraApply(Widget800E9CB0 *WIDGET) {
  if (WIDGET->ENABLED == 0) {
    return;
  }
  SceneVec3 *POSITION = &WIDGET->POSITION;
  const SceneVec3 *ROTATION = &WIDGET->ROTATION;
  Mtx ROTATE_X;
  Mtx ROTATE_Y;
  PSMTXRotRad(ROTATE_X, 'X', lbl_80378318 * ROTATION->x);
  PSMTXRotRad(ROTATE_Y, 'Y', lbl_80378318 * ROTATION->y);
  if (WIDGET->POINT_FORWARD != 0) {
    Vec DIRECTION = {0.0f, 0.0f, lbl_80378314};
    PSMTXMultVec(ROTATE_X, &DIRECTION, &DIRECTION);
    PSMTXMultVec(ROTATE_Y, &DIRECTION, &DIRECTION);
    WIDGET->DIRECTION = {DIRECTION.x, DIRECTION.y, DIRECTION.z};
    WIDGET->TARGET = {POSITION->x + DIRECTION.x, POSITION->y + DIRECTION.y, POSITION->z + DIRECTION.z};
  } else {
    WIDGET->FOUND = NULL;
    if (WIDGET->NAME.size != 0 && WIDGET->NAMES[0].size != 0) {
      WIDGET->FOUND = static_cast<SceneWidget800DC430 *>(SceneCameraGetTargetWidget(WIDGET));
      if (WIDGET->FOUND != NULL) {
        WIDGET->TARGET = WIDGET->FOUND->v13();
      }
    }
    if (WIDGET->ORBIT != 0) {
      Vec DELTA = {0.0f, 0.0f, -WIDGET->DISTANCE};
      PSMTXMultVec(ROTATE_X, &DELTA, &DELTA);
      PSMTXMultVec(ROTATE_Y, &DELTA, &DELTA);
      *POSITION = {WIDGET->TARGET.x + WIDGET->OFFSET.x + DELTA.x,
                   WIDGET->TARGET.y + WIDGET->OFFSET.y + DELTA.y,
                   WIDGET->TARGET.z + WIDGET->OFFSET.z + DELTA.z};
    }
  }
  Cam80375590 *CAMERA = WIDGET->CAMERA;
  CAMERA->at = {WIDGET->SHAKE_X + (WIDGET->TARGET.x + WIDGET->OFFSET.x),
                WIDGET->SHAKE_Y + (WIDGET->TARGET.y + WIDGET->OFFSET.y),
                WIDGET->TARGET.z + WIDGET->OFFSET.z};
  CAMERA->up = {0.0f, lbl_8037831C, 0.0f};
  CAMERA->pos = {POSITION->x + WIDGET->SHAKE_X, POSITION->y + WIDGET->SHAKE_Y, POSITION->z};
  CameraLookAt(&CAMERA->pos, &CAMERA->up, &CAMERA->at);
}
#endif
#pragma pop

/* tu file SceneCameraUpdate */
#pragma push
#pragma cplusplus on

#ifdef __MWERKS__
struct CameraSlots {
  u8 PAD0[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void move();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void shake();
};

extern "C" {
#pragma push
#pragma force_active on
// a tick of the camera, only the one that is on moves
void SceneCameraUpdate(CameraSlots *CAMERA) {
  CAMERA->shake();
  if (((Widget800E9CB0 *)CAMERA)->ENABLED != 0) {
    CAMERA->move();
  }
}
#pragma pop
}
#else
PORT_C_ENTRY void SceneCameraUpdate(Widget800E9CB0 *WIDGET) {
  SceneCameraShakeUpdate(WIDGET);
  if (WIDGET->ENABLED != 0) {
    SceneCameraMoveOn(WIDGET);
  }
}
#endif
#pragma pop

/* tu file SceneCameraConstruct */
#pragma push
#pragma cplusplus on

#include "game/vec3.h"
#ifdef __MWERKS__
typedef struct { u8 PAD[1]; } Alloc;
typedef union {
  char TEXT[0x20];
  s32 NUMBER;
  f32 FLOAT;
  Vec VECTOR;
} KeyValue;

struct Str__22;

struct NewCamera {
  u8 PAD0[0x28];
  s32 LAYER;
  u8 PAD2C[0x40 - 0x2C];
  void *VT;
  u8 PAD44[0x54 - 0x44];
  f32 ROTATION_X;
  f32 ROTATION_Y;
  f32 ROTATION_Z;
  u8 PAD60[0xAC - 0x60];
  u8 ENABLED;
  u8 PADAD[3];
  StrRaw NAME;
  StrRaw NAMES[3];
  s32 INDEX;
  Vec TARGET;
  Vec OFFSET;
  u8 ORBIT;
  u8 POINT_FORWARD;
  u8 PADFE[2];
  f32 ZOOM;
  f32 DISTANCE;
  f32 SHAKE_AMPLITUDE;
  f32 SHAKE_STEP;
  f32 SHAKE_DELTA;
  f32 SHAKE_PHASE;
  f32 SHAKE_X;
  f32 SHAKE_Y;
  s32 SHAKE_FRAMES;
  u8 SHAKE_VERTICAL;
  u8 PAD125[3];
  void *CAMERA;
  u8 PAD12C[0x134 - 0x12C];
  Interp800DF95C OFFSET_INTERP;
  Interp800DF95C ROTATION_INTERP;
  Interp800DF95C UNUSED_INTERP;
  Interp800DF95C DISTANCE_INTERP;
  s32 ANIMATION;
};

extern "C" {
void *SceneWidgetCreateFromConfig(void *WIDGET, void *LAYOUT, void *ENTRY);
void __ct__3StrFv(void *STRING);
void __ct__3StrFPCcRC5Alloc(Str__22 *STRING, char *TEXT, Alloc *ALLOCATOR);
KeyValue TexDbFind(void *ENTRY, const Str__22 &KEY);
StrRaw *StrAssignChars(StrRaw *STRING, char *TEXT, u32 LENGTH);
#ifdef __MWERKS__
void *CameraGet(void);
#endif
void __construct_array(void *ARRAY, void *CONSTRUCTOR, void *DESTRUCTOR, u32 SIZE, u32 COUNT);
}

struct Str__22 {
  u8 BYTES[0xC];
  Str__22(char *TEXT) { Alloc ALLOCATOR; __ct__3StrFPCcRC5Alloc(this, TEXT, &ALLOCATOR); }
  ~Str__22() { (*(void (*)(void *STRING, s32 FLAGS))&(*(void (*)(void *STRING, s32 FLAGS))&__dt__3StrFv))(this, -1); }
};

static inline StrRaw *assign(StrRaw *STRING, const char *TEXT) {
  return StrAssignChars(STRING, (char *) TEXT, strlen(TEXT));
}

#pragma push
#pragma force_active on
// the constructor. the keys are parts of lbl_8027B718, their names are at the record
extern "C" NewCamera *SceneCameraConstruct(NewCamera *CAMERA, void *LAYOUT, void *ENTRY) {
  KeyValue VALUE;

  SceneWidgetCreateFromConfig(CAMERA, LAYOUT, ENTRY);
  CAMERA->VT = VTABLE_ADDRESS8028EBB8(lbl_80298260);
  CAMERA->NAME.size = 0;
  CAMERA->NAME.cap = 0;
  CAMERA->NAME.data = 0;
  CAMERA->NAME.cap = 0;
  __construct_array(CAMERA->NAMES, __ct__3StrFv, (*(void (*)(void *STRING, s32 FLAGS))&(*(void (*)(void *STRING, s32 FLAGS))&__dt__3StrFv)), 0xC, 3);
  CAMERA->TARGET.z = 0.0f;
  CAMERA->TARGET.y = 0.0f;
  CAMERA->TARGET.x = 0.0f;
  CAMERA->OFFSET.z = 0.0f;
  CAMERA->OFFSET.y = 0.0f;
  CAMERA->OFFSET.x = 0.0f;
  InterpInit(&CAMERA->OFFSET_INTERP);
  InterpInit(&CAMERA->ROTATION_INTERP);
  InterpInit(&CAMERA->UNUSED_INTERP);
  InterpInit(&CAMERA->DISTANCE_INTERP);
  CAMERA->LAYER = 0x1000;
  CAMERA->ENABLED = TexDbFind(ENTRY, Str__22(lbl_8027B718 + 1)).NUMBER != 0;
  assign(&CAMERA->NAME, TexDbFind(ENTRY, Str__22(lbl_8027B718 + 8)).TEXT);
  assign(&CAMERA->NAMES[0], TexDbFind(ENTRY, Str__22(lbl_8027B718 + 0x14)).TEXT);
  assign(&CAMERA->NAMES[1], TexDbFind(ENTRY, Str__22(lbl_8027B718 + 0x1F)).TEXT);
  assign(&CAMERA->NAMES[2], TexDbFind(ENTRY, Str__22(lbl_8027B718 + 0x2B)).TEXT);
  CAMERA->INDEX = 0;
  VALUE = TexDbFind(ENTRY, Str__22(lbl_8027B718 + 0x37));
  CAMERA->TARGET.x = VALUE.VECTOR.x;
  CAMERA->TARGET.y = VALUE.VECTOR.y;
  CAMERA->TARGET.z = VALUE.VECTOR.z;
  VALUE = TexDbFind(ENTRY, Str__22(lbl_8027B718 + 0x3C));
  CAMERA->OFFSET.x = VALUE.VECTOR.x;
  CAMERA->OFFSET.y = VALUE.VECTOR.y;
  CAMERA->OFFSET.z = VALUE.VECTOR.z;
  CAMERA->ORBIT = TexDbFind(ENTRY, Str__22(lbl_8027B718 + 0x41)).NUMBER != 0;
  CAMERA->POINT_FORWARD = TexDbFind(ENTRY, Str__22(lbl_8027B718 + 0x49)).NUMBER != 0;
  CAMERA->ZOOM = TexDbFind(ENTRY, Str__22(lbl_8027B718 + 0x53)).FLOAT;
  CAMERA->DISTANCE = TexDbFind(ENTRY, Str__22(lbl_8027B718 + 0x58)).FLOAT;
  TexDbFind(ENTRY, Str__22(lbl_8027B718 + 0x5D));
  TexDbFind(ENTRY, Str__22(lbl_8027B718 + 0x64));
  CAMERA->SHAKE_AMPLITUDE = 0.0f;
  CAMERA->SHAKE_DELTA = 0.0f;
  CAMERA->SHAKE_STEP = 0.0f;
  CAMERA->SHAKE_PHASE = 0.0f;
  CAMERA->SHAKE_X = 0.0f;
  CAMERA->SHAKE_Y = 0.0f;
  CAMERA->SHAKE_FRAMES = 0;
  CAMERA->SHAKE_VERTICAL = 0;
  if (0.0f == CAMERA->ZOOM) {
    CAMERA->ZOOM = lbl_8037831C;
  }
  CAMERA->CAMERA = CameraGet();
  InterpSet(&CAMERA->OFFSET_INTERP, CAMERA->OFFSET.x, CAMERA->OFFSET.y, CAMERA->OFFSET.z);
  InterpSet(&CAMERA->ROTATION_INTERP, CAMERA->ROTATION_X, CAMERA->ROTATION_Y, CAMERA->ROTATION_Z);
  InterpSet(&CAMERA->DISTANCE_INTERP, CAMERA->DISTANCE, 0.0f, 0.0f);
  CAMERA->ANIMATION = 0;
  return CAMERA;
}
#else
PORT_C_BEGIN
extern char lbl_8027B718[];
PORT_C_END

Widget800E9CB0::Widget800E9CB0(ResIface *SOURCE, Rec800C9A50 *DB)
  : SceneWidget800DC430(SOURCE, DB), ENABLED(0), NAME(), NAMES(), INDEX(0), TARGET(),
    ORBIT(0), POINT_FORWARD(0), ZOOM(0), DISTANCE(0), SHAKE_AMPLITUDE(0), SHAKE_STEP(0), SHAKE_DELTA(0),
    SHAKE_PHASE(0), SHAKE_X(0), SHAKE_Y(0), SHAKE_FRAMES(0), SHAKE_VERTICAL(0), CAMERA(NULL), FOUND(NULL),
    OFFSET_INTERP(), ROTATION_INTERP(), UNUSED_INTERP(), DISTANCE_INTERP(), ANIMATION(NULL) {
  LAYER = 0x1000;
  ENABLED = port_texdb_value(DB, lbl_8027B718 + 1).i != 0;
  port_str_init(&NAME, port_texdb_value(DB, lbl_8027B718 + 8).s);
  const u8 NAME_OFFSETS[] = {0x14, 0x1F, 0x2B};
  for (unsigned i = 0; i < sizeof(NAME_OFFSETS) / sizeof(NAME_OFFSETS[0]); ++i) {
    port_str_init(&NAMES[i], port_texdb_value(DB, lbl_8027B718 + NAME_OFFSETS[i]).s);
  }
  const CfgVal TARGET_VALUE = port_texdb_value(DB, lbl_8027B718 + 0x37);
  TARGET = {TARGET_VALUE.fs[0], TARGET_VALUE.fs[1], TARGET_VALUE.fs[2]};
  const CfgVal OFFSET_VALUE = port_texdb_value(DB, lbl_8027B718 + 0x3C);
  OFFSET = {OFFSET_VALUE.fs[0], OFFSET_VALUE.fs[1], OFFSET_VALUE.fs[2]};
  ORBIT = port_texdb_value(DB, lbl_8027B718 + 0x41).i != 0;
  POINT_FORWARD = port_texdb_value(DB, lbl_8027B718 + 0x49).i != 0;
  ZOOM = port_texdb_value(DB, lbl_8027B718 + 0x53).f;
  DISTANCE = port_texdb_value(DB, lbl_8027B718 + 0x58).f;
  port_texdb_value(DB, lbl_8027B718 + 0x5D);
  port_texdb_value(DB, lbl_8027B718 + 0x64);
  if (ZOOM == 0.0f) {
    ZOOM = lbl_8037831C;
  }
  CAMERA = CameraGet();
  InterpInit(&OFFSET_INTERP);
  InterpInit(&ROTATION_INTERP);
  InterpInit(&UNUSED_INTERP);
  InterpInit(&DISTANCE_INTERP);
  InterpSet(&OFFSET_INTERP, OFFSET.x, OFFSET.y, OFFSET.z);
  const SceneVec3 *ANGLES = &ROTATION;
  InterpSet(&ROTATION_INTERP, ANGLES->x, ANGLES->y, ANGLES->z);
  InterpSet(&DISTANCE_INTERP, DISTANCE, 0.0f, 0.0f);
}

Widget800E9CB0::~Widget800E9CB0() {
  for (s32 i = 3; i > 0; --i) port_str_destroy(&NAMES[i - 1], -1);
  port_str_destroy(&NAME, -1);
}

void Widget800E9CB0::v1() {
  SceneCameraUpdate(this);
}

void Widget800E9CB0::v2() {
  SceneCameraApply(this);
}

void Widget800E9CB0::v6(void *) {
  SceneCameraMoveOn(this);
}

void Widget800E9CB0::v14(const SceneVec3 *TARGET, f32 RATE, f32) {
  const Vec POSITION = {TARGET->x, TARGET->y, TARGET->z};
  SceneCameraMoveTargetTo(this, &POSITION, RATE);
}

PORT_C_ENTRY Widget800E9CB0 *SceneCameraConstruct(Widget800E9CB0 *WIDGET, ResIface *SOURCE, void *CONFIG) {
  return ::new (WIDGET) Widget800E9CB0(SOURCE, static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
#pragma pop
#pragma pop

PORT_SECTION(".sdata2") const f32 lbl_8037830C = -0.0599999987f;
PORT_SECTION(".sdata2") const f32 lbl_80378310 = 1.79999995f;
PORT_SECTION(".sdata2") const f32 lbl_80378314 = -1.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378318 = 0.0174532924f;
PORT_SECTION(".sdata2") const f32 lbl_8037831C = 1.0f;

#include "game/proto/camera_widget_slots.h"
