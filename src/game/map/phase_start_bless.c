#include "m2c/m2c_prelude.h"
#include "game/map/bless_script.h"
#ifdef __MWERKS__
#define STR_IID_LIVE (lbl_80277B38 + 0x101)
#define STR_IID_REST (lbl_80277B38 + 0x10A)
#else
#include "game/system/process_name_strings.h"
#define STR_IID_LIVE (lbl_80277C31 + 8)
#define STR_IID_REST (lbl_80277C31 + 17)
#endif
#include "game/map/bless_work.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/map_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/proc.h"
#include "game/proto/army.h"
#include "game/unit/unit_record.h"
#include "game/map/target_list.h"

extern char lbl_80277B38[];

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

// notes a unit when the list has somebody it can help
static inline void add_unit(BlessProc *PROC, Unit802BB9C4 *UNIT, u8 KIND) {
  if (lbl_802F99C0.count != 0) {
    if (PROC->W.COUNT != 11) {
      PROC->W.UNITS[PROC->W.COUNT] = UNIT;
      PROC->W.KINDS[PROC->W.COUNT] = KIND;
      PROC->W.COUNT++;
    }
  }
}

#pragma opt_loop_invariants off
// at the start of a phase: looks for units with blessing or boon and shows what they do. blessing reaches as far as the staff heal and
// boon as far as restore. returns 0 when there is nothing to show
s32 PhaseStartBless(sptr PARENT) {
  u8 FACTIONS[8];
  BlessProc *PROC;
  s32 ID;
  Unit802BB9C4 *UNIT;

  PROC = (struct BlessProc *)ProcStartBlocking(BLESS_SCRIPT, (void *)PARENT);
  PROC->W.COUNT = 0;
  PROC->W.INDEX = 0;
  {
    int i;
    for (i = 0; i < 12; i++) {
      PROC->W.UNITS[i] = NULL;
      PROC->W.KINDS[i] = 0;
    }
  }
  FactionMaskForQuery(FACTIONS_OF_PHASE, FACTIONS);
  for (ID = 1; ID <= 0x9F; ID++) {
    UNIT = unit_by_id(ID);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0 && !(UNIT->FLAGS & UNIT_CARRIED) && !UNIT->ST.SLEEP &&
        !UNIT->ST.PARALYSE) {
      if (UnitTstSkill(UNIT->SKILLS, SID_SKYBLESSING)) {
        CollectHealTargets(UNIT, ItemGetByIID(STR_IID_LIVE));
        add_unit(PROC, UNIT, BLESS_HEALS);
      }
      if (UnitTstSkill(UNIT->SKILLS, SID_EARTHBLESSING)) {
        CollectRestTargets(UNIT, ItemGetByIID(STR_IID_REST));
        add_unit(PROC, UNIT, BLESS_CURES);
      }
    }
  }
  if (PROC->W.COUNT == 0) {
    ProcEnd(PROC_OF(PROC));
    return 0;
  }
  return 1;
}
