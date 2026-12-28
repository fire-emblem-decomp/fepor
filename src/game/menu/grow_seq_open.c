#include "m2c/m2c_prelude.h"
#include "game/menu/grow_seq_script.h"
#include "game/proto/menu_functions.h"
#include "game/proto/proc.h"
#include "game/battle/battle_record.h"

#define FLAGS lbl_8033AEAC.flags

// a level was gained. a unit that is to change its class shows that instead
static inline u8 gained_level(void) {
  if ((FLAGS & BATTLE_CLASS_CHANGE_DUE) >> 4) {
    return 0;
  }
  if (FLAGS & BATTLE_LEVEL_UP) {
    return 1;
  }
  return 0;
}

static inline u8 has_news(void) {
  if (gained_level()) {
    return 1;
  }
  if (FLAGS & BATTLE_EXP_GAINED) {
    return 1;
  }
  if (FLAGS & BATTLE_CLASS_CHANGE_DUE) {
    return 1;
  }
  return 0;
}

// shows experience, level up and class change after a fight on the map. returns 0 when there is nothing to show
s32 GrowSeqOpen(uptr PARENT) {
  if (!has_news()) {
    return 0;
  }
  if (PARENT == 0) {
    ProcStart(lbl_802A1C64, (void *)3);
  } else {
    ProcStartBlocking(lbl_802A1C64, (void *)PARENT);
  }
  return 1;
}
