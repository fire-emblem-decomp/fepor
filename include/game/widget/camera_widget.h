#ifndef GAME_CAMERA_WIDGET_H
#define GAME_CAMERA_WIDGET_H

#include "game/widget/scene_widget_record.h"
#include "game/widget/interp_functions.h"

struct Cam80375590;
struct Widget801CE440;

// the Camera widget of a layout (address-based name), which looks at TARGET plus OFFSET. the keys of the layout file it reads:
//
// enable: ENABLED, whether the picture is taken by it. a layout has one that is on
//
// entityClass: NAME, and entityName to entityName2 are NAMES. with INDEX they pick a widget it looks at, FOUND
//
// dest, offs and dist: TARGET, OFFSET and DISTANCE
//
// attract: ORBIT, it stays DISTANCE away from what it looks at, in the direction of its rotation
//
// eyeCenter: POINT_FORWARD, it stays where it is and looks along its rotation
//
// zoom: ZOOM, which nothing uses. accele and speed are read and dropped

// the members the class adds to the scene widget, one list for the host class and the struct
#define WIDGET800E9CB0_OWN \
  u8 ENABLED; \
  u8 PADAD[3]; \
  StrRaw NAME; \
  StrRaw NAMES[3]; \
  s32 INDEX; \
  SceneVec3 TARGET; \
  SceneVec3 OFFSET; \
  u8 ORBIT; \
  u8 POINT_FORWARD; \
  u8 PADFE[2]; \
  f32 ZOOM; \
  f32 DISTANCE; \
  f32 SHAKE_AMPLITUDE; \
  f32 SHAKE_STEP; \
  f32 SHAKE_DELTA; \
  f32 SHAKE_PHASE; \
  f32 SHAKE_X; \
  f32 SHAKE_Y; \
  s32 SHAKE_FRAMES; \
  u8 SHAKE_VERTICAL; \
  u8 PAD125[3]; \
  struct Cam80375590 *CAMERA; \
  SceneWidget800DC430 *FOUND; \
  u8 PAD130[4]; \
  Interp800DF95C OFFSET_INTERP; \
  Interp800DF95C ROTATION_INTERP; \
  Interp800DF95C UNUSED_INTERP; \
  Interp800DF95C DISTANCE_INTERP; \
  struct Widget801CE440 *ANIMATION;

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Widget800E9CB0 : SceneWidget800DC430 {
  Widget800E9CB0(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Widget800E9CB0();
  virtual void v1();
  virtual void v2();
  virtual void v6(void *CONTEXT);
  virtual void v14(const SceneVec3 *TARGET, f32 RATE, f32 ACCELERATION);
  WIDGET800E9CB0_OWN
};
PORT_CPP_END
#else
// the scene members are also named directly, the union overlays them on BASE. the widget base members stay behind BASE,
// the class has its own NAME
typedef struct Widget800E9CB0 {
#ifdef __cplusplus
  SceneWidget800DC430 BASE;
#else
  union {
    SceneWidget800DC430 BASE;
    struct { u8 PAD0[PORT_OFFSET(SceneWidget800DC430, PAD44)]; SCENEWIDGET800DC430_OWN };
  };
#endif
  WIDGET800E9CB0_OWN
} Widget800E9CB0;
#endif

// the scene widget base of a camera widget: a member in the C layout, an implicit upcast in the C++ class
#if !defined(__MWERKS__) && defined(__cplusplus)
#define WIDGET_SCENE(W) (W)
#else
#define WIDGET_SCENE(W) (&(W)->BASE)
#endif

#ifdef __MWERKS__

PORT_LAYOUT(Widget800E9CB0SizeCheck, sizeof(Widget800E9CB0) == 0x2B8)
PORT_LAYOUT(Widget800E9CB0NamesCheck, PORT_OFFSET(Widget800E9CB0, NAMES) == 0xBC)
// the scene members named directly sit on the scene base (mwcc c++ mode has no anonymous structs, so c mode only)
#ifndef __cplusplus
PORT_LAYOUT(Widget800E9CB0FlatOffsets,
  PORT_OFFSET(Widget800E9CB0, MOVE_TARGET) == 0x78 &&
  PORT_OFFSET(Widget800E9CB0, VELOCITY) == 0x84 &&
  PORT_OFFSET(Widget800E9CB0, MOVE_TICKS) == 0x9c &&
  PORT_OFFSET(Widget800E9CB0, TARGET) == 0xe4)
#endif
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
Widget800E9CB0 *SceneCameraConstruct(Widget800E9CB0 *CAMERA, struct ResIface *LAYOUT, void *ENTRY);
PORT_C_END
#endif

#endif
