#include "m2c/m2c_prelude.h"
#include "game/unit/disp_load_whole_work.h"
#include "game/proto/proc.h"
#include "game/proto/army.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_lookup.h"

static inline u8 all_ready(u8 *WANTED) {
  s32 ID;
  for (ID = 1; ID <= UNIT_IDS; ID++) {
    Unit802BB9C4 *UNIT = unit_by_id(ID);
    if (UNIT->PERSON && WANTED[UNIT->GROUP->FACTION] && !UnitModelIsReady(UNIT)) return 0;
  }
  return 1;
}

// waits until the files of every model are there, for 18,000 ticks at most
void UnitsModelLoadWait(DispLoadWholeProc *PROC) {
  u8 WANTED[0x10];
  PROC->W.ELAPSED++;
  FactionMaskForQuery(FACTIONS_ALL, WANTED);
  if (all_ready(WANTED) || PROC->W.ELAPSED > 18000) {
    ProcWake(PROC_OF(PROC));
  }
}
