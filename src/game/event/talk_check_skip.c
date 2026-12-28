#include "m2c/m2c_prelude.h"
#include "game/event/face_name_script.h"
#include "game/event/face_name_work.h"
#include "game/proto/proc.h"
#include "game/proto/event_functions.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"

PORT_C_BEGIN
extern char lbl_8027E0C0[];
#ifdef __MWERKS__
#define FACE_FADER (lbl_8027E0C0 + 0x34) // "E_FaceFader"
#else
extern char lbl_8027E0D4[];
#define FACE_FADER (lbl_8027E0D4 + 0x20)
#endif
PORT_C_END

// the name of a speaker is coming or going
static inline u8 label_fades(void) {
  DialogLabelProc *LABEL;
  if (lbl_803753B0 & EVENT_SILENT) {
    return 0;
  }
  LABEL = PROC_VIEW_OF(DialogLabelProc, ProcFind(FACE_NAME_SCRIPT));
  if (LABEL == NULL) {
    return 0;
  }
  if (LABEL->W.ALPHA == 0 || LABEL->W.ALPHA == 0xFF) {
    return 0;
  }
  return 1;
}

// b skips the talk, but not in its first steps and not while a face or a name fades
void TalkCheckSkip(u16 *STATE) {
  u32 HELD;

  if (STATE[0] & TALK_NO_SKIP) {
    return;
  }
  HELD = PLAYER_PAD->held;
  if (!(HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_B)) {
    return;
  }
  if (ProcFindByName(FACE_FADER) != NULL) {
    return;
  }
  if (!label_fades() && STATE[1] >= 3) {
    STATE[0] |= TALK_SKIP_ASKED;
  }
}
