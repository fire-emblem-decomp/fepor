#include "m2c/m2c_prelude.h"
#include "game/battle/weapon_triangle.h"
#include "game/battle/battle_record.h"
#include "game/item/item_ids.h"
#include "game/item/item_record.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/battle_functions.h"
#include "game/proto/item.h"
#include "game/proto/battle_log_events.h"

void BattleLogBeginBlock(void *LOG, s32 BLOCK);

static inline u8 rank_kind(ItemSlot *SLOT) {
  return SLOT->ITEM ? SLOT->ITEM->KIND : ITEM_KIND_NONE;
}
static inline u8 rank_kind_of(Battle8033AEACSide *SIDE) {
  return SIDE->HELD.ITEM ? SIDE->HELD.ITEM->KIND : ITEM_KIND_NONE;
}

// the weapon triangle: hit and power bonuses for both sides by the kinds of their weapons. a weapon that turns the triangle
// around flips all four values
static inline void weapon_triangle(Battle8033AEACSide *ATTACKER, Battle8033AEACSide *DEFENDER) {
  Tri802A1368 *ROW = lbl_802A1368;
  ATTACKER->TRIANGLE_POWER = 0;
  ATTACKER->TRIANGLE_HIT = 0;
  DEFENDER->TRIANGLE_POWER = 0;
  DEFENDER->TRIANGLE_HIT = 0;
  if (ATTACKER->HELD.ITEM == NULL) return;
  if (DEFENDER->HELD.ITEM == NULL) return;
  for (; ROW->a >= 0; ROW++) {
    if (rank_kind(&ATTACKER->HELD) == ROW->a && rank_kind(&DEFENDER->HELD) == ROW->b) {
      ATTACKER->TRIANGLE_POWER = ROW->d;
      ATTACKER->TRIANGLE_HIT = ROW->c;
    }
    if (rank_kind(&DEFENDER->HELD) == ROW->a && rank_kind(&ATTACKER->HELD) == ROW->b) {
      DEFENDER->TRIANGLE_POWER = ROW->d;
      DEFENDER->TRIANGLE_HIT = ROW->c;
    }
  }
  if (*ItemGetFlags(&ATTACKER->HELD) & ITEM_REVATR) {
    ATTACKER->TRIANGLE_HIT *= -1;
    ATTACKER->TRIANGLE_POWER *= -1;
    DEFENDER->TRIANGLE_HIT *= -1;
    DEFENDER->TRIANGLE_POWER *= -1;
  }
  if (*ItemGetFlags(&DEFENDER->HELD) & ITEM_REVATR) {
    DEFENDER->TRIANGLE_HIT *= -1;
    DEFENDER->TRIANGLE_POWER *= -1;
    ATTACKER->TRIANGLE_HIT *= -1;
    ATTACKER->TRIANGLE_POWER *= -1;
  }
}

// logs the values of a side that changed since the last time. the six events follow each other
static inline void log_changes(Battle8033AEAC *BATTLE, Battle8033AEACSide *SIDE, s32 FIRST_EVENT) {
  if (SIDE->LOGGED_MAX_HP != UnitGetMaxHP(&SIDE->unit)) BattleLogAdd(&BATTLE->log, FIRST_EVENT, UnitGetMaxHP(&SIDE->unit));
  if (SIDE->LOGGED_HP != SIDE->unit.HP) BattleLogAdd(&BATTLE->log, FIRST_EVENT + 1, SIDE->unit.HP);
  if (SIDE->LOGGED_ATTACK != SIDE->attack) BattleLogAdd(&BATTLE->log, FIRST_EVENT + 2, SIDE->attack);
  if (SIDE->LOGGED_DEFENSE != SIDE->defense) BattleLogAdd(&BATTLE->log, FIRST_EVENT + 3, SIDE->defense);
  if (SIDE->LOGGED_HIT != SIDE->hit) BattleLogAdd(&BATTLE->log, FIRST_EVENT + 4, SIDE->hit);
  if (SIDE->LOGGED_CRITICAL != SIDE->CRITICAL_RATE) BattleLogAdd(&BATTLE->log, FIRST_EVENT + 5, SIDE->CRITICAL_RATE);
}

// works out both sides' battle values before a strike: weapon triangle, own stats, supports, then the rates against each
// other and the skills that change them. parity leaves supports out
void BattleUpdateValues(Battle8033AEAC *BATTLE, Battle8033AEACSide *STRIKER, Battle8033AEACSide *TARGET, u8 QUIET) {
  if (!(BATTLE->flags & BATTLE_ONE_SIDE)) {
    weapon_triangle(STRIKER, TARGET);
  }
  BattleSideSetValues(STRIKER, TARGET);
  if (!(BATTLE->flags & BATTLE_ONE_SIDE)) {
    BattleSideSetValues(TARGET, STRIKER);
  }
  if (!UnitTstSkill(STRIKER->unit.SKILLS, SID_FAIRNESS)) {
    BattleSideAddSupport(STRIKER);
    if (!(BATTLE->flags & BATTLE_ONE_SIDE)) {
      BattleSideAddSupport(TARGET);
    }
  }
  if (!(BATTLE->flags & BATTLE_ONE_SIDE)) {
    BattleSideSetRates(STRIKER, TARGET);
    BattleSideSetRates(TARGET, STRIKER);
    BattleSideAdjustRates(STRIKER, TARGET);
    BattleSideAdjustRates(TARGET, STRIKER);
    BattleSideLimitRates(STRIKER);
    BattleSideLimitRates(TARGET);
  }
  if (lbl_8033AEAC.flags & BATTLE_MAP_OBJECT) {
    STRIKER->hit = 100;
    STRIKER->CRITICAL_RATE = 0;
  }
  if (!QUIET) {
    BattleLogBeginBlock(&BATTLE->log, EV_BLOCK_VALUES);
    log_changes(BATTLE, STRIKER, EV_STRIKER_MAX_HP);
    if (!(BATTLE->flags & BATTLE_ONE_SIDE)) {
      log_changes(BATTLE, TARGET, EV_OTHER_MAX_HP);
      BattleSideNoteLogged(TARGET);
    }
    BattleSideNoteLogged(STRIKER);
    BattleLogEndBlock(&BATTLE->log);
  }
}
