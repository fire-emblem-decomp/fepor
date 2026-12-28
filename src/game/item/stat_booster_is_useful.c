#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/proto/unit_get_def.h"
#include "game/proto/unit_get_luck.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/unit_get_quick.h"
#include "game/proto/unit_get_str.h"
#include "game/proto/unit_get_tech.h"
#pragma cplusplus on
#pragma use_lmw_stmw on
struct ModifiedStats;
struct Stats {
  s64 F0;
  s8 F1, F2, F3, F4, F5, F6, F7;
  Stats(void *SELF) {
    F0 = (((Unit802BB9C4 *)(SELF))->UHP);
    F1 = UnitGetStr((Unit802BB9C4 *)SELF);
    F2 = UnitGetMpow((Unit802BB9C4 *)SELF);
    F3 = UnitGetTech((Unit802BB9C4 *)SELF);
    F4 = UnitGetQuick((Unit802BB9C4 *)SELF);
    F5 = UnitGetLuck((Unit802BB9C4 *)SELF);
    F6 = UnitGetDef((Unit802BB9C4 *)SELF);
    F7 = UnitGetMdef((Unit802BB9C4 *)SELF);
  }
  u8 SAME(const ModifiedStats &OTHER) const;
};
struct ModifiedStats {
  s32 F0, F1, F2, F3, F4, F5, F6, F7;
  ModifiedStats(const Stats &BASE) {
    F0 = (s8)BASE.F0;
    F1 = BASE.F1;
    F2 = BASE.F2;
    F3 = BASE.F3;
    F4 = BASE.F4;
    F5 = BASE.F5;
    F6 = BASE.F6;
    F7 = BASE.F7;
  }
  void ADD(const ItemRec *BONUSES) {
    F0 += BONUSES->BONUS[0];
    F1 += BONUSES->BONUS[1];
    F2 += BONUSES->BONUS[2];
    F3 += BONUSES->BONUS[3];
    F4 += BONUSES->BONUS[4];
    F5 += BONUSES->BONUS[5];
    F6 += BONUSES->BONUS[6];
    F7 += BONUSES->BONUS[7];
  }
};
inline u8 Stats::SAME(const ModifiedStats &OTHER) const {
  if ((s8)F0 != (s8)OTHER.F0) return 0;
  if (F1 != (s8)OTHER.F1) return 0;
  if (F2 != (s8)OTHER.F2) return 0;
  if (F4 != (s8)OTHER.F4) return 0;
  if (F3 != (s8)OTHER.F3) return 0;
  if (F5 != (s8)OTHER.F5) return 0;
  if (F6 != (s8)OTHER.F6) return 0;
  if (F7 != (s8)OTHER.F7) return 0;
  return 1;
}
static inline u8 STAT_VALUES_EQUAL(void *SELF, const ItemRec *BONUSES) {
  Stats BASE(SELF);
  ModifiedStats MODIFIED(BASE);
  MODIFIED.ADD(BONUSES);
  return BASE.SAME(MODIFIED);
}

#pragma cplusplus off
s32 StatBoosterIsUseful(void *SELF, u8 *BONUSES) {
  return !STAT_VALUES_EQUAL(SELF, (const ItemRec *)BONUSES);
}
