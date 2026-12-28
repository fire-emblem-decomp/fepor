// the actors of a layout (address-based name), "Actor" in its file: a model with its motions, a shadow, an afterimage and a flash
#ifndef GAME_ACTOR_RECORD_H
#define GAME_ACTOR_RECORD_H
#include "game/strraw.h"
#include "game/model/node.h"
#include "game/widget/scene_widget_record.h"

// at FRAME of the motion MOTION something with the name NAME happens
typedef struct {
  StrRaw NAME;
  StrRaw MOTION;
  s32 FRAME;
} ActorTag800E5ABC;

#ifdef __MWERKS__
#define ACTOR800E68A4_FAC_T void *
#else
#define ACTOR800E68A4_FAC_T struct ResIface *
#endif
// the members the class adds to the scene widget, one list for the host class, the struct and the flattened views
#define ACTOR800E68A4_OWN \
  ACTOR800E68A4_FAC_T FAC;          /* the layout */ \
  StrRaw MODEL_NAME;                       /* 0xB0 the name of its model */ \
  StrRaw MOTION;                    /* the motion that was started last */ \
  s32 MOTION_TICKS;                 /* how long that is, and where it is */ \
  s32 MOTION_TICK; \
  u8 PLAYING; \
  u8 LOOPS; \
  u8 FD2; \
  u8 HAS_SHADOW;                           /* 0xD3 whether it has a shadow */ \
  u8 PADD4[0xDC - 0xD4]; \
  struct Widget800DE674 *RESOURCE;  /* 0xDC its model, NULL when the layout has none of that name */ \
  GNode *NODE;                      /* 0xE0 what is drawn */ \
  GNode *SHADOW; \
  void *TRAIL;                      /* the afterimage */ \
  struct Actor800E68A4 *HOLDER;     /* another actor that holds it, and at which of its joints */ \
  s32 HOLDER_JOINT; \
  u32 TAG_CAPACITY;                 /* the vector of its tags */ \
  u32 TAG_COUNT; \
  ActorTag800E5ABC *TAGS; \
  ActorTag800E5ABC *CURRENT_TAG;    /* the one of the motion that plays */ \
  f32 FADE_STEP;                    /* what is added to FADE every tick, which goes from 0 to 1 */ \
  f32 FADE; \
  f32 FLASH_SHADE;                  /* how bright it is while FLASH_TICKS run, 128 is as usual */ \
  f32 FLASH_STEP; \
  s32 FLASH_TICKS;

// the scene widget members named directly, for the structs of the records built on the actor under mwcc. the widget
// base members stay behind WIDGET
#define ACTOR800E68A4_ALL \
  union { SceneWidget800DC430 SCENE; struct { Widget800DFFEC WIDGET; SCENEWIDGET800DC430_OWN }; }; \
  ACTOR800E68A4_OWN

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Actor800E68A4 : SceneWidget800DC430 {
  Actor800E68A4(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  Actor800E68A4(ResIface *SOURCE, const StrRaw &KIND, const StrRaw &LABEL, const StrRaw &MODEL, const StrRaw &LAYER_LABEL);
  virtual ~Actor800E68A4();
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3(void *CONTEXT);
  virtual void v18();
  ACTOR800E68A4_OWN
};
PORT_CPP_END
#else
typedef struct Actor800E68A4 {
  ACTOR800E68A4_ALL
} Actor800E68A4;
#endif

#ifdef __MWERKS__
PORT_LAYOUT(Actor800E68A4ModelMembers,
  PORT_OFFSET(Actor800E68A4, RESOURCE) == 0xDC && PORT_OFFSET(Actor800E68A4, NODE) == 0xE0 &&
  PORT_OFFSET(Actor800E68A4, SHADOW) == 0xE4 && PORT_OFFSET(Actor800E68A4, HOLDER) == 0xEC &&
  PORT_OFFSET(Actor800E68A4, HOLDER_JOINT) == 0xF0)
PORT_LAYOUT(Actor800E68A4SizeCheck, sizeof(Actor800E68A4) == 0x118)
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
Actor800E68A4 *ActorWidgetCreateNamed(Actor800E68A4 *ACTOR, struct ResIface *RES, const StrRaw *CLASS, const StrRaw *NAME, const StrRaw *MODEL, const StrRaw *LAYER);
void port_actor_initial_motion(Actor800E68A4 *ACTOR, const char *MOTION, f32 SPEED, u8 LOOP);
PORT_C_END
PORT_C_ENTRY u8 ActorWidgetHasMark(Actor800E68A4 *ACTOR, s32 KEY);
PORT_C_ENTRY Actor800E68A4 *ActorWidgetCreate(Actor800E68A4 *ACTOR, struct ResIface *RES, void *CONFIG);
PORT_C_ENTRY s32 ActorWidgetSetTag(Actor800E68A4 *ACTOR, const StrRaw *NAME, const StrRaw *MOTION, s32 FRAME);
#endif
#endif
