#ifndef GAME_EVENT_CAMERA_WORK_H
#define GAME_EVENT_CAMERA_WORK_H

#include "game/system/proc_view.h"
#include "game/vec3.h"

// what a key of the event camera moves: the point it looks at (SetEventCameraAt), or the yaw, the pitch and the
// distance (SetEventCameraRot)
#define CAMERA_KEY_FOCUS 0
#define CAMERA_KEY_VIEW 1

typedef struct CameraKey {
  u8 TYPE;
  // in ticks
  s32 TIME;
  union {
    Vec VECTOR;
    struct {
      struct { s32 X, Y; } XY;
      s32 Z;
    } WORDS;
  } POSITION;
} CameraKey;

typedef struct EventCameraWork {
  // the argument of StartEventCamera: 0 even, 1 slow at the start, 2 slow at the end, 3 both
  s32 EASING;
  s32 ELAPSED;
  s32 DURATION;
  u8 FINISHED;
  CameraKey *KEYS;
  u8 KEY_COUNT;
  // the keys of each type, once they are sorted
  u8 TRACK_COUNT[3];
  CameraKey *TRACK_START[3];
} EventCameraWork;

PROC_VIEW(EventCameraProc, EventCameraWork)

#endif
