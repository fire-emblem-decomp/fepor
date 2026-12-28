#include "m2c/m2c_prelude.h"
#include "game/proto/ident_base.h"
#include "game/map/game_state.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_tst_skill.h"

static inline u8 can_promote(Unit802BB9C4 *UNIT) {
  if (UnitTstSkill(UNIT->SKILLS, SID_HIGHER)) return 0;
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) return 0;
  if (UnitTstSkill(UNIT->SKILLS, SID_EVENTCC)) return 0;
  if ((PORT_PTR(char, UNIT->CLASS->COUNTERPART) ? IdentFind(PORT_PTR(char, UNIT->CLASS->COUNTERPART)) : NULL) == NULL) return 0;
  if (UNIT->SLEVEL < 10) return 0;
  return 1;
}

static inline s32 total_exp(Unit802BB9C4 *UNIT) { return UnitGetExp(UNIT) + (UNIT->SLEVEL - 1) * 100; }
static inline s32 total_exp_2(Unit802BB9C4 *UNIT) { s32 EXP = UnitGetExp(UNIT); return EXP + (UNIT->SLEVEL - 1) * 100; }
static inline s32 exp_cap(Unit802BB9C4 *UNIT) {
  s32 CAP = 1900;
  if (can_promote(UNIT)) CAP = 2000;
  return CAP;
}

// the most experience the unit can still gain at once, 0 to 100. it runs out at level 20, or one level later for a unit that
// can promote
u8 UnitGetExpRoom(Unit802BB9C4 *UNIT) {
  s32 LEFT;

  if (lbl_8033A708.OPT.F.TRIAL_MAP) return 0;
  if (UNIT->GROUP->FACTION != FACTION_PLAYER && UNIT->GROUP->FACTION != FACTION_ABSENT) return 0;
  if (UNIT->HP == 0) return 0;
  if (UnitGetExp(UNIT) == EXP_NONE) return 0;
  LEFT = exp_cap(UNIT);
  LEFT -= total_exp_2(UNIT);
  if (LEFT > 100) LEFT = 100;
  if (LEFT < 0) LEFT = 0;
  return LEFT;
}
