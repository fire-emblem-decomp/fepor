// E_CCCam, the camera of a class change. it goes along the keys of xcam/class_chg.dbx
#ifndef GAME_CLASS_CHANGE_CAMERA_WORK_H
#define GAME_CLASS_CHANGE_CAMERA_WORK_H

#include "game/system/proc_view.h"

#include "game/vec3.h"
#ifdef __MWERKS__
typedef struct ResIface ResIface;
#else
struct Layout800E8D50;
struct Widget801CE440;
#endif

// where the camera is: the point it looks at, its angles in degrees and how far away it is
typedef union CameraPlace {
  struct {
    Vec AT;
    Vec ROTATION;
    f32 DISTANCE;
  } P;
  f32 VALUES[7];
} CameraPlace;

typedef struct CCCameraWork {
#ifdef __MWERKS__
  ResIface *RESOURCE;
  void *ANIMATION;
#else
  struct Layout800E8D50 *RESOURCE;
  struct Widget801CE440 *ANIMATION;
#endif
  // it is on its way between two keys. the ones before and after them bend the curve
  CameraPlace *BEFORE;
  CameraPlace *FROM;
  CameraPlace *TO;
  CameraPlace *AFTER;
  u16 KEY_INDEX;
  u16 KEY_COUNT;
  u16 DURATION;
  u16 ELAPSED;
} CCCameraWork;

PROC_VIEW(CCCameraProc, CCCameraWork)
PORT_LAYOUT(CCCameraWorkLayout,
  PORT_OFFSET(CCCameraProc, W.RESOURCE) == 0x30 &&
  PORT_OFFSET(CCCameraProc, W.ANIMATION) == 0x34 &&
  PORT_OFFSET(CCCameraProc, W.BEFORE) == 0x38 &&
  PORT_OFFSET(CCCameraProc, W.FROM) == 0x3c &&
  PORT_OFFSET(CCCameraProc, W.TO) == 0x40 &&
  PORT_OFFSET(CCCameraProc, W.AFTER) == 0x44 &&
  PORT_OFFSET(CCCameraProc, W.KEY_INDEX) == 0x48 &&
  PORT_OFFSET(CCCameraProc, W.KEY_COUNT) == 0x4a &&
  PORT_OFFSET(CCCameraProc, W.DURATION) == 0x4c &&
  PORT_OFFSET(CCCameraProc, W.ELAPSED) == 0x4e)

#endif
