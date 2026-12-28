#include "m2c/m2c_prelude.h"
#include "game/map/stone_hits_work.h"
#include "game/proto/unit_functions.h"
#include "game/proto/proc.h"
#include "game/battle/battle_record.h"

// the label at which the script ends without a gain
#define STONE_LABEL_END 100

// a unit of the player gets the best experience of all the targets, once
void StoneGiveExp(StoneProc *PROC) {
  Unit802BB9C4 *UNIT = PROC->W.UNIT;
  if (UNIT->GROUP->FACTION != FACTION_PLAYER) {
    ProcGoto(PROC_OF(PROC), STONE_LABEL_END);
  } else {
    BattleGiveExp(&lbl_8033AEAC, (sptr)UNIT, PROC->W.EXP, (sptr)PROC, 1);
  }
}
