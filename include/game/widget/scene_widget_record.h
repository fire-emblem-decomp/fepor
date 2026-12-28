#ifndef GAME_SCENE_WIDGET_RECORD_H
#define GAME_SCENE_WIDGET_RECORD_H

#include "game/widget/widget_record.h"

// the widgets with a place in the scene, which the actors, the cameras and the effects are made from (address-based name)
typedef struct { f32 x, y, z; } SceneVec3;

// the members the class adds to the widget base, one list for the host class, the struct and the flattened views
#define SCENEWIDGET800DC430_OWN \
  u8 PAD44[4]; \
  SceneVec3 POSITION; \
  SceneVec3 ROTATION;     /* angles around the three axes, in degrees */ \
  SceneVec3 DIRECTION;    /* where it looks, from ROTATION.y */ \
  SceneVec3 SCALE; \
  SceneVec3 MOVE_TARGET;  /* a move from here to there, see SceneWidgetMoveTo */ \
  SceneVec3 VELOCITY; \
  SceneVec3 ACCELERATION; \
  s32 MOVE_TICKS;         /* what is left of the move, 0 while it stands */ \
  SceneVec3 TIMING;       /* its speed, what a tick adds to that, and the speed at which that ends */

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct SceneWidget800DC430 : Widget800DFFEC {
  SceneWidget800DC430(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  SceneWidget800DC430(ResIface *SOURCE, const StrRaw &KIND, const StrRaw &LABEL, const StrRaw &LAYER_LABEL);
  virtual void v6(void *CONTEXT);  // moves on by its speed
  virtual void v7(f32 X, f32 Y, f32 Z);  // position
  virtual void v8(const SceneVec3 *VALUE);  // position
  virtual void v9(f32 X, f32 Y, f32 Z);  // rotation
  virtual void v10(f32 X, f32 Y, f32 Z);  // direction
  virtual void v11(f32 X, f32 Y, f32 Z);  // scale
  virtual SceneVec3 v12(u8 FULL);  // the point on the ground it stands on, the actors take it from their model
  virtual SceneVec3 v13();  // its position on the ground
  virtual void v14(const SceneVec3 *TARGET, f32 RATE, f32 ACCELERATION);  // moves to TARGET with a speed
  virtual void v15(const SceneVec3 *TARGET, s32 FRAMES);  // moves to TARGET in FRAMES ticks
  virtual s32 v16();  // whether it is moving
  virtual void v17();
  SCENEWIDGET800DC430_OWN
};
PORT_CPP_END
#else
// the base members are also named directly, the union overlays them on WIDGET
typedef struct SceneWidget800DC430 {
#ifdef __cplusplus
  Widget800DFFEC WIDGET;
#else
  union {
    Widget800DFFEC WIDGET;
    struct { WIDGET800DFFEC_OWN };
  };
#endif
  SCENEWIDGET800DC430_OWN
} SceneWidget800DC430;
#endif

#ifndef __MWERKS__
struct ResIface;
PORT_C_ENTRY void SceneWidgetMoveTo(SceneWidget800DC430 *SCENE, const SceneVec3 *TARGET, f32 RATE, f32 ACCELERATION);
PORT_C_ENTRY void port_scene_init(SceneWidget800DC430 *SCENE, struct ResIface *RES, struct Rec800C9A50 *CONFIG);
#endif

#ifdef __MWERKS__
PORT_LAYOUT(SceneWidget800DC430MemberOffsets,
  PORT_OFFSET(SceneWidget800DC430, POSITION) == 0x48 &&
  PORT_OFFSET(SceneWidget800DC430, ROTATION) == 0x54 &&
  PORT_OFFSET(SceneWidget800DC430, SCALE) == 0x6c)
// the base members named directly sit on the base (mwcc c++ mode has no anonymous structs, so c mode only)
#ifndef __cplusplus
PORT_LAYOUT(SceneWidget800DC430FlatOffsets,
  PORT_OFFSET(SceneWidget800DC430, RES) == 0x0 &&
  PORT_OFFSET(SceneWidget800DC430, VT) == 0x40 &&
  PORT_OFFSET(SceneWidget800DC430, MOVE_TARGET) == 0x78 &&
  PORT_OFFSET(SceneWidget800DC430, MOVE_TICKS) == 0x9c)
#endif
#endif

#endif
