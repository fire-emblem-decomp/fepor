#ifndef GAME_SCE_VIEWER_WORK_H
#define GAME_SCE_VIEWER_WORK_H

#include "game/system/proc_view.h"
#include "game/event/face_work.h"

typedef struct SceneViewerWork {
  s32 CURRENT;
  s32 SELECTED;
  s32 COUNT;
  char **NAMES;
  u8 MENU_HIDDEN;
  u8 PREVIEW_ACTIVE;
  u8 PAD42[2];
  FaceProc *LEFT;
  FaceProc *RIGHT;
  s16 HUD_TIMER;
} SceneViewerWork;

PROC_VIEW(SceneViewerProc, SceneViewerWork)

#endif
