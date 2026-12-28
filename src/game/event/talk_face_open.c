#include "m2c/m2c_prelude.h"
#include "game/event/face_work.h"
#include "game/event/talk_load_face_work.h"
#include "game/event/sprite.h"
#include "game/proto/event_functions.h"
#include "game/proto/talk_face_name.h"
#include "game/system/game_flags.h"
#include "game/event/talk_dialog.h"

#ifdef __MWERKS__
// whether the id is one of a large portrait, "fid_l_"
static inline u8 is_large(const char *FID) {
  u8 LARGE = 0;
  // rule: bytes the l stands between two underscores
  if ((s8)FID[3] == (s8)FID[5] && (s32)FID[4] == 'L') {
    LARGE = 1;
  }
  return LARGE;
}

static inline void set_speaker(TalkDialogProc *TALK, s8 PLACE) {
  if ((s8)TALK->W.SPEAKER_U != PLACE) {
    TALK->W.LAST_SPEAKER_U = TALK->W.SPEAKER_U;
    TALK->W.SPEAKER_U = PLACE;
    FaceNameClose();
  }
}

// the file of a face is loaded: the face opens at the place that speaks
void TalkFaceOpen(DeferredFaceProc *PROC) {
  TalkDialogProc *TALK = (TalkDialogProc *)(PROC_OF(PROC))->PARENT;
  s32 i;
  void *FID = PROC->W.NAME;

  for (i = 0; i < TALK_PLACES; i++) {
    if (TALK->W.FACES[i] == NULL) {
      if (lbl_803753B0 & EVENT_SILENT) {
        TALK->W.FACE_FLAGS = 0x180;
      }
      if (!is_large(PORT_BPTR(char, ((SpriteInfo *)FaceGetData(FID))->ID))) {
        TALK->W.FACE_FLAGS |= 0x4000;
      }
      TALK->W.FACES[i] = (FaceProc *)FaceOpen(FID, 0, 0, TALK->W.FACE_FLAGS, TALK);
      TALK->W.FACE_FLAGS = 0x82;
      TALK->W.FACES[i]->W.BRIGHTNESS = face_brightness(TALK) - SILENT_FACE_SHADE;
      ((void (*)(void *FACE, u8 PLACE))FaceSetPlace)(TALK->W.FACES[i], TALK->W.SPEAKER_U);
      if (!(lbl_803753B0 & EVENT_SILENT)) {
        FaceFadeIn(TALK->W.FACES[i], TALK);
      }
      set_speaker(TALK, TALK->W.SPEAKER_U);
      return;
    }
  }
}
#else
PORT_C_ENTRY void TalkFaceOpen(DeferredFaceProc *PROC) {
  struct TalkDialogProc *DIALOG = (struct TalkDialogProc *)(PROC_OF(PROC))->PARENT;
  port_talk_spawn_face(DIALOG, PROC->W.NAME);
}
#endif
