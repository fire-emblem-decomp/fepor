#include "m2c/m2c_prelude.h"
#include "game/map/bless_work.h"
#include "game/proto/proc.h"
#include "game/map/mind_record.h"
#include "game/proto/unit_action.h"

// the label at which the script ends
#define BLESS_LABEL_END 99

static inline Unit802BB9C4 *unit_at(BlessProc *PROC, s32 INDEX) {
  if (PROC->W.COUNT >= 12) {
    return 0;
  }
  return PROC->W.UNITS[INDEX];
}

static inline u8 kind_at(BlessProc *PROC, s32 INDEX) {
  if (PROC->W.COUNT >= 12) {
    return 0;
  }
  return PROC->W.KINDS[INDEX];
}

// the next unit gives its blessing or its boon
void BlessNext(BlessProc *PROC) {
  s16 INDEX;

  INDEX = PROC->W.INDEX++;
  if (unit_at(PROC, INDEX) == 0) {
    ProcGoto(PROC_OF(PROC), BLESS_LABEL_END);
    return;
  }
  MindPickUnit(&lbl_802F99A8, unit_at(PROC, INDEX));
  switch (kind_at(PROC, INDEX)) {
  case BLESS_HEALS:
    BlessingStart((void **)&lbl_802F99A8, PROC);
    break;
  case BLESS_CURES:
    BoonStart((void **)&lbl_802F99A8, PROC);
    break;
  }
}
