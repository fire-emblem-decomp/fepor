#ifndef GAME_MAP_PICTURE_WORK_H
#define GAME_MAP_PICTURE_WORK_H

#include "game/system/proc_view.h"

#include "game/gfx/camera_record.h"

typedef struct ProcessCameraWork {
  u8 PAD30[0x24];
  Cam80375590 *PREVIOUS;
  Cam80375590 *CAMERA;
} ProcessCameraWork;

PROC_VIEW(ProcessCameraProc, ProcessCameraWork)
PORT_LAYOUT(ProcessCameraWorkLayout,
  PORT_OFFSET(ProcessCameraProc, W.PREVIOUS) == 0x54 &&
  PORT_OFFSET(ProcessCameraProc, W.CAMERA) == 0x58)

#endif
