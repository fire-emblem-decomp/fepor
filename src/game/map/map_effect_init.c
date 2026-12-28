#include "m2c/m2c_prelude.h"
#include "game/map/map_effect_work.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_ids.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/map_battle_log.h"

#ifdef PORT_GAME_SDK
char *strcpy(char *TO, const char *FROM);
#endif

static inline Unit802BB9C4 *unit_of(Battle8033AEACSide **SIDE) {
  return *SIDE != NULL ? (*SIDE)->original : NULL;
}

// sets up an effect on the map after its process has started: takes the next strike of the battle, whose hp change now, and the two
// units. it ends at once when the player sees neither of them. CALLBACK can be 0, and without EFFECT it is the one of the item
void MapEffectInit(MapEffectProc *PROC, sptr CALLBACK, const char *EFFECT) {
  u8 IS_SEEN;

  PROC->W.FLAGS = 0;
  PROC->W.CALLBACK = (void (*)(void *))CALLBACK;
  FightersInit();
  PROC->W.LOG_INDEX = BattleLogNextStrike();
  StrikeApplyHp(PROC->W.LOG_INDEX);
  PROC->W.ATTACKER = &BattleGetAttacker()->SIDE;
  PROC->W.DEFENDER = &BattleGetTarget()->SIDE;
  PROC->W.ATTACKER_UNIT = unit_of(PROC->W.ATTACKER);
  PROC->W.DEFENDER_UNIT = unit_of(PROC->W.DEFENDER);
  if (PROC->W.ATTACKER_UNIT != NULL) {
    UnitSetLight((sptr)PROC->W.ATTACKER_UNIT, 0, 1);
  }
  if (PROC->W.DEFENDER_UNIT != NULL) {
    UnitSetLight((sptr)PROC->W.DEFENDER_UNIT, 0, 1);
  }
  if (EFFECT != NULL) {
    strcpy(PROC->W.NAME, EFFECT);
  } else {
    PROC->W.NAME[0] = 0;
  }
  IS_SEEN = 0;
  if (PROC->W.ATTACKER_UNIT != NULL && PROC->W.ATTACKER_UNIT->GROUP->FACTION != FACTION_ENEMY) {
    IS_SEEN = 1;
  } else {
    if (PROC->W.ATTACKER_UNIT != NULL && lbl_802D49F8.SIGHT[PROC->W.ATTACKER_UNIT->X + (PROC->W.ATTACKER_UNIT->Y << 6)] != 0) {
      IS_SEEN = 1;
    }
    if (PROC->W.DEFENDER_UNIT != NULL && lbl_802D49F8.SIGHT[PROC->W.DEFENDER_UNIT->X + (PROC->W.DEFENDER_UNIT->Y << 6)] != 0) {
      IS_SEEN = 1;
    }
  }
  if (!IS_SEEN) {
    ProcGoto(PROC_OF(PROC), 0x63);
  }
}
