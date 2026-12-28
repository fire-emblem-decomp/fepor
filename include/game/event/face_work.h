#ifndef GAME_FACE_WORK_H
#define GAME_FACE_WORK_H

#include "game/system/proc_view.h"
#include "game/event/sprite.h"

typedef struct FaceWork {
  struct ResFixHdr *TEXTURE;
  SpriteInfo *INFO;
  f32 X;
  f32 Y;
  u8 SLOT;
  u8 BRIGHTNESS;
  u8 ALPHA;
  s8 PLACE;
  u8 PAD44[2];
  u16 FLAGS;
  f32 F48; // (inferred)
  f32 SCALE;
  Proc802B0BB8 *MOUTH;
  Proc802B0BB8 *EYES;
} FaceWork;

PROC_VIEW(FaceProc, FaceWork)

#endif
