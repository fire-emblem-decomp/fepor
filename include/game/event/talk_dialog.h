// how the functions of a conversation (E_Talk) take its parts away and find its speaker. for the units that do
#ifndef GAME_TALK_DIALOG_H
#define GAME_TALK_DIALOG_H

#include "game/event/talk_work.h"
#include "game/proto/event_functions.h"
#include "game/proto/face.h"
#include "game/proto/rect.h"

#define TALK_PLACES 4

// the faces that don't speak are darker by this much
#define SILENT_FACE_SHADE 0x4D

static inline void close_windows(TalkDialogProc *TALK) {
  s32 i;
  for (i = 0; i < TALK_PLACES; i++) {
    if (TALK->W.WINS[i] != NULL) {
      TalkWindowFreeLines(TALK->W.WINS[i]);
      TALK->W.WINS[i] = NULL;
    }
  }
}

static inline void close_faces(TalkDialogProc *TALK) {
  s32 i;
  for (i = 0; i < TALK_PLACES; i++) {
    if (TALK->W.FACES[i] != NULL) {
      FaceClose(TALK->W.FACES[i]);
      TALK->W.FACES[i] = NULL;
    }
  }
}

// the number of the face at the place that speaks, -1 without one
static inline s8 speaker_index(TalkDialogProc *TALK) {
  s32 i;
  s32 PLACE = TALK->W.SPEAKER;
  if (PLACE < 0) {
    return -1;
  }
  for (i = 0; i < TALK_PLACES; i++) {
    if (TALK->W.FACES[i] != NULL && TALK->W.FACES[i]->W.PLACE == PLACE) {
      return i;
    }
  }
  return -1;
}

static inline FaceProc *speaker_face(TalkDialogProc *TALK) {
  s8 INDEX = speaker_index(TALK);
  if (INDEX < 0) {
    return NULL;
  }
  return TALK->W.FACES[INDEX];
}

// how bright the faces are, the file of the background can say so
static inline u8 face_brightness(TalkDialogProc *TALK) {
  if (TALK->W.BACKGROUND != NULL && RectGetFaceBrightness(TALK->W.BACKGROUND) && RectGetFaceBrightness(TALK->W.BACKGROUND) != 0xFF) {
    return RectGetFaceBrightness(TALK->W.BACKGROUND);
  }
  return 0xFF;
}

#endif
