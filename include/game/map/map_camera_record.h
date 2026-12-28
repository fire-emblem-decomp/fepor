// the map camera behind lbl_80375464 (address-based name): a yaw, a pitch and a distance from a focus point. the
// TARGET_ members are where the player or a script wants it and the others follow them each frame through WEIGHT (v3).
// the focus follows TARGET_FOCUS the same way, OFFSET moves the look-at point (map quakes, the triggers) and PULL takes
// it to the middle of the map the further the camera is away. PROJECTED_MIN and PROJECTED_MAX are the screen bounds of
// a quad the camera projects (x and y are used, z is copied unset). the four subclasses, by the names they give (v0):
// the game camera, the debug camera, the camera of the day and the event camera. c++ units see the class and c units a
// record with the same members. mwcc puts the vptr after the members and msvc before them, so the record's VPTR slot
// moves too
#ifndef GAME_MAP_CAMERA_RECORD_H
#define GAME_MAP_CAMERA_RECORD_H

#include "game/map/map_camera_pointer.h"
#include "game/gfx/camera_record.h"
#include "game/vec3.h"

struct V8028E0F4 {
#if !defined(__cplusplus) && !defined(__MWERKS__)
  void *VPTR;
#endif
  Cam80375590 *CAMERA;
  f32 TARGET_YAW, TARGET_PITCH, TARGET_DISTANCE;
  f32 YAW, PITCH, DISTANCE;
  s32 UNUSED;
  // the step of the distance the L button goes through, 0 to 3
  s32 ZOOM;
  s8 UNUSED24;
  u8 pad25[3];
  Vec PROJECTED_MIN, PROJECTED_MAX;
  Vec FOCUS, TARGET_FOCUS;
  Vec OFFSET;
  Vec PULL;
  f32 WEIGHT;
#ifdef __cplusplus
  virtual char *v0() = 0;  // its name, for the debug display
  virtual void v1() = 0;  // the player's input
  virtual f32 v2(s32 ZOOM, f32 UNUSED) = 0;  // the distance of a step
  virtual void v3();  // a tick
};
#else
#ifdef __MWERKS__
  void *VPTR;
#endif
};
#endif

PORT_LAYOUT(V8028E0F4_member_check,
  (PORT_OFFSET(V8028E0F4, YAW) - PORT_OFFSET(V8028E0F4, TARGET_YAW) == 0xC &&
  PORT_OFFSET(V8028E0F4, ZOOM) - PORT_OFFSET(V8028E0F4, TARGET_YAW) == 0x1C &&
  PORT_OFFSET(V8028E0F4, PROJECTED_MIN) - PORT_OFFSET(V8028E0F4, TARGET_YAW) == 0x24 &&
  PORT_OFFSET(V8028E0F4, PROJECTED_MAX) - PORT_OFFSET(V8028E0F4, TARGET_YAW) == 0x30 &&
  PORT_OFFSET(V8028E0F4, FOCUS) - PORT_OFFSET(V8028E0F4, TARGET_YAW) == 0x3C &&
  PORT_OFFSET(V8028E0F4, TARGET_FOCUS) - PORT_OFFSET(V8028E0F4, TARGET_YAW) == 0x48 &&
  PORT_OFFSET(V8028E0F4, OFFSET) - PORT_OFFSET(V8028E0F4, TARGET_YAW) == 0x54 &&
  PORT_OFFSET(V8028E0F4, WEIGHT) - PORT_OFFSET(V8028E0F4, TARGET_YAW) == 0x6C &&
  sizeof(V8028E0F4) == 2 * sizeof(void *) + 0x70))

#ifdef __MWERKS__
PORT_LAYOUT(V8028E0F4_native_check,
  (PORT_OFFSET(V8028E0F4, TARGET_YAW) == 4 && PORT_OFFSET(V8028E0F4, WEIGHT) == 0x70 &&
  sizeof(V8028E0F4) == 0x78))
#endif

#endif
